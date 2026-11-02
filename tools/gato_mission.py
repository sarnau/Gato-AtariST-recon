#!/usr/bin/env python3
"""List, export or edit the missions in Gato's mission file M. See FORMATS.md.

    python3 tools/gato_mission.py extracted/GATO/M                          list all 20
    python3 tools/gato_mission.py M --mission 6 --export m6.json            one mission as JSON
    python3 tools/gato_mission.py M --mission 6 --import m6.json -o M.new   write it back

The JSON holds only what the game reads from M: the orders, the header
fields and, per ship, its class and route. Names, speed, the armed flag and
hit points are filled in by the game when the mission starts, so they are
not in the file. Every byte the JSON doesn't describe is copied unchanged,
and the original file is never overwritten.
"""
import argparse
import json
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import gato_dump  # noqa: E402

REC, HDR, SLOT = gato_dump.MISSION_REC, gato_dump.MISSION_HEADER, gato_dump.SHIP_SLOT
MAX_SHIPS = 8
MAX_POINTS = 20         # 21 entries per coordinate array, entry 0 unused
MAP_W, MAP_H = 250000, 200000
CATEGORY = {v: k for k, v in gato_dump.CATEGORY.items()}
CLASS = {name: i for i, name in enumerate(gato_dump.CLASS_NAMES)}


def export(r):
    h = gato_dump.header(r[:HDR])
    ships = []
    for i in range(h["ships"]):
        s = r[HDR + i * SLOT:HDR + (i + 1) * SLOT]
        n = s[32]
        xs = struct.unpack(">%di" % n, s[38:38 + 4 * n])
        ys = struct.unpack(">%di" % n, s[122:122 + 4 * n])
        ships.append({"class": gato_dump.slot(s)["class"], "route": [list(p) for p in zip(xs, ys)]})
    return {"orders": h["orders"], "category": h["category"], "required": h["required"],
            "quadrant": h["quadrant"], "hours": h["hours"], "accomplished": h["done"], "ships": ships}


def check(m):
    errs = []
    if len(m["orders"].encode("latin-1")) > 255:
        errs.append("orders are longer than 255 bytes")
    if m["category"] not in CATEGORY:
        errs.append("category must be one of %s" % ", ".join(CATEGORY))
    if not 1 <= m["quadrant"] <= 20:
        errs.append("quadrant must be 1-20")
    for k in ("required", "hours", "accomplished"):
        if not 0 <= m[k] <= 255:
            errs.append("%s must be 0-255" % k)
    if not 1 <= len(m["ships"]) <= MAX_SHIPS:
        errs.append("a mission has 1-%d ships" % MAX_SHIPS)
    for i, s in enumerate(m["ships"], 1):
        if s["class"] not in CLASS:
            errs.append("ship %d: class must be one of %s" % (i, ", ".join(CLASS)))
        if not 2 <= len(s["route"]) <= MAX_POINTS:
            errs.append("ship %d: a route has 2-%d waypoints" % (i, MAX_POINTS))
        for x, y in s["route"]:
            if not (0 <= x < MAP_W and 0 <= y < MAP_H):
                errs.append("ship %d: waypoint %d,%d is off the map (0-%d, 0-%d)" % (i, x, y, MAP_W - 1, MAP_H - 1))
    return errs


def apply(r, m):
    """Write mission m into the 2,200-byte record r (a bytearray)."""
    old_m = export(bytes(r))
    if m["orders"] != old_m["orders"]:
        orders = m["orders"].encode("latin-1")
        r[0:0x100] = orders + bytes(0x100 - len(orders))
    r[0x100], r[0x101], r[0x102] = m["required"], m["accomplished"], CATEGORY[m["category"]]
    r[0x104], r[0x105], r[0x106] = m["quadrant"], m["hours"], len(m["ships"])
    # a slot beyond the old ship count holds junk, so start it from ship 1's slot
    template = bytes(r[HDR:HDR + SLOT])
    old = old_m["ships"]
    for i, s in enumerate(m["ships"]):
        o = HDR + i * SLOT
        if i >= len(old):
            r[o:o + SLOT] = template
        r[o + 232] = CLASS[s["class"]]
        # unused waypoint entries hold leftovers; keep them unless the route changed
        if i < len(old) and [list(p) for p in s["route"]] == old[i]["route"]:
            continue
        n = len(s["route"])
        xs = [x for x, _ in s["route"]] + [0] * (MAX_POINTS - n)
        ys = [y for _, y in s["route"]] + [0] * (MAX_POINTS - n)
        r[o + 32] = n
        r[o + 38:o + 118] = struct.pack(">20i", *xs)
        r[o + 122:o + 202] = struct.pack(">20i", *ys)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("file", help="the mission file M")
    ap.add_argument("--mission", type=int, help="mission number, 1-20")
    ap.add_argument("--export", metavar="JSON", help="write the mission as JSON ('-' for stdout)")
    ap.add_argument("--import", dest="imp", metavar="JSON", help="replace the mission with this JSON")
    ap.add_argument("-o", "--output", help="where to write the edited file (required with --import)")
    a = ap.parse_args()
    d = bytearray(open(a.file, "rb").read())
    count = len(d) // REC

    if a.mission is None:
        for n, h in enumerate(gato_dump.missions(a.file), 1):
            print("%2d  %-7s  need %d  quadrant %2d  %-6s  %s"
                  % (n, h["category"], h["required"], h["quadrant"],
                     "%d h" % h["hours"] if h["hours"] >= 15 else "-", h["classes"]))
        return
    if not 1 <= a.mission <= count:
        sys.exit("mission must be 1-%d" % count)
    r = d[(a.mission - 1) * REC:a.mission * REC]

    if a.imp:
        if not a.output:
            sys.exit("--import needs -o; the original is never overwritten")
        if os.path.abspath(a.output) == os.path.abspath(a.file):
            sys.exit("-o must name a new file, not %s" % a.file)
        m = json.load(open(a.imp))
        errs = check(m)
        if errs:
            sys.exit("\n".join(errs))
        apply(r, m)
        d[(a.mission - 1) * REC:a.mission * REC] = r
        open(a.output, "wb").write(d)
        print("wrote %s" % a.output)
        return

    text = json.dumps(export(bytes(r)), indent=1)
    if a.export and a.export != "-":
        open(a.export, "w").write(text + "\n")
        print("wrote %s" % a.export)
    else:
        print(text)


if __name__ == "__main__":
    main()
