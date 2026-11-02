#!/usr/bin/env python3
"""Decode Gato (Atari ST, 1986) data files. See FORMATS.md.

    python3 tools/gato_dump.py extracted/GATO out/

Writes ships.csv, missions.csv, one SVG per vector picture in shapes/,
and prints the NEOchrome trailer animations.
"""
import csv
import os
import struct
import sys

SHIP_REC = 38
MISSION_REC = 2200
MISSION_HEADER = 264
SHIP_SLOT = 242
# type byte at +36 of a SHIPLIST record
TYPE_NAMES = {2: "PT Boat", 3: "Destroyer", 4: "Troop Carrier", 5: "Tanker", 6: "Freighter"}
# class byte at +232 of a ship slot
CLASS_NAMES = ["PT Boat", "Destroyer", "Freighter", "Troop Carrier", "Tanker", "Sub Tender"]
CATEGORY = {1: "Destroy", 2: "Rescue", 3: "Mine"}
# GAMEn: blocks written in this order by the save routine
SAVE_BLOCKS = [("state", 3658), ("block_1baa8", 52), ("block_1ba80", 40), ("block_1ccc3", 11),
               ("block_1bb04", 17), ("names_used", 178), ("clock", 26)]
STATE_HEADER = 0x4BC   # mission header (264 bytes) inside the state block
STATE_SHIPS = 0x5C8    # ship slot 0; mission ships are slots 1..8


def ships(path):
    d = open(path, "rb").read()
    for off in range(0, len(d), SHIP_REC):   # 89 whole records
        r = d[off:off + SHIP_REC]
        tons = struct.unpack(">I", r[0:4])[0]
        name = r[6:18].split(b"\0")[0].decode("latin-1")
        kind = r[36]
        yield {"index": off // SHIP_REC, "name": name, "tons": tons,
               "type": kind, "type_name": TYPE_NAMES.get(kind, "")}


def header(h):
    """Decode a 264-byte mission header."""
    return {"orders": h[:h.index(b"\0")].decode("latin-1"), "required": h[0x100],
            "done": h[0x101], "category": CATEGORY.get(h[0x102], h[0x102]),
            "quadrant": h[0x104], "hours": h[0x105], "ships": h[0x106]}


def slot(s):
    """Decode the fields known in a 242-byte ship slot."""
    c = s[232]
    return {"class": CLASS_NAMES[c] if c < len(CLASS_NAMES) else c,
            "name_index": struct.unpack(">I", s[234:238])[0]}


def missions(path):
    d = open(path, "rb").read()
    for n in range(len(d) // MISSION_REC):
        r = d[n * MISSION_REC:(n + 1) * MISSION_REC]
        h = header(r[:MISSION_HEADER])
        ships = [slot(r[MISSION_HEADER + i * SHIP_SLOT:MISSION_HEADER + (i + 1) * SHIP_SLOT])
                 for i in range(h["ships"])]
        h["classes"] = " / ".join(s["class"] for s in ships)
        h["mission"] = n + 1
        yield h


def save(path, names):
    """Summarise a GAMEn save file, or return None for an empty slot."""
    d = open(path, "rb").read()
    blocks, off = {}, 0
    for name, size in SAVE_BLOCKS:
        blocks[name] = d[off:off + size]
        off += size
    st = blocks["state"]
    h = header(st[STATE_HEADER:STATE_HEADER + MISSION_HEADER])
    if not h["orders"]:
        return None
    ships = []
    for i in range(1, h["ships"] + 1):
        s = slot(st[STATE_SHIPS + i * SHIP_SLOT:STATE_SHIPS + (i + 1) * SHIP_SLOT])
        ships.append("%s (%s)" % (names[s["name_index"]], s["class"]))
    s32 = lambda b, o: struct.unpack(">i", b[o:o + 4])[0]
    sub = {"depth": s32(st, 0x3A4), "battery": s32(st, 0x426), "fuel": s32(st, 0x446),
           "oxygen": s32(st, 0x466), "detection": s32(blocks["block_1baa8"], 4),
           "damage": s32(blocks["block_1ba80"], 0), "clock": s32(blocks["clock"], 0)}
    return h, ships, sub


def metafile(data):
    """Split a headerless little-endian GEM metafile stream into pictures.

    Each picture ends with FFFF FFFF in SHIPS.GEP (what unpack_picture splits on)
    and with a single FFFF in C1.GEX/C2.GEX."""
    w = struct.unpack("<%dH" % (len(data) // 2), data[:len(data) // 2 * 2])
    pics, cur, i = [], [], 0
    while i + 4 <= len(w):
        op, npts, nint, tag = w[i:i + 4]
        if op == 0xFFFF:
            pics.append(cur)
            cur = []
            i += 2 if w[i + 1] == 0xFFFF else 1
            continue
        pts = [v - 0x10000 if v & 0x8000 else v for v in w[i + 4:i + 4 + 2 * npts]]
        ints = list(w[i + 4 + 2 * npts:i + 4 + 2 * npts + nint])
        cur.append((op, tag, pts, ints))
        i += 4 + 2 * npts + nint
    if cur:
        pics.append(cur)
    return pics


def svg(pic):
    xs = [x for op, _, p, _ in pic if op in (6, 9, 11) for x in p[0::2]]
    ys = [y for op, _, p, _ in pic if op in (6, 9, 11) for y in p[1::2]]
    if not xs:
        return None
    x0, y0, x1, y1 = min(xs), min(ys), max(xs), max(ys)
    pad = (x1 - x0) // 20 + 1
    sw = max(1, (x1 - x0) // 300)
    out = []
    for op, _, p, _ in pic:
        pts = " ".join("%d,%d" % (p[j], p[j + 1]) for j in range(0, len(p), 2))
        if op == 6:
            out.append('<polyline points="%s" fill="none" stroke="black" stroke-width="%d"/>' % (pts, sw))
        elif op == 9:
            out.append('<polygon points="%s" fill="#8896a8" stroke="black" stroke-width="%d"/>' % (pts, sw))
        elif op == 11 and len(p) >= 4:
            out.append('<rect x="%d" y="%d" width="%d" height="%d" fill="#8896a8"/>'
                       % (min(p[0], p[2]), min(p[1], p[3]), abs(p[2] - p[0]), abs(p[3] - p[1])))
    vb = "%d %d %d %d" % (x0 - pad, y0 - pad, x1 - x0 + 2 * pad, y1 - y0 + 2 * pad)
    return ('<svg xmlns="http://www.w3.org/2000/svg" viewBox="%s" width="600">'
            '<rect x="%d" y="%d" width="100%%" height="100%%" fill="white"/>%s</svg>'
            % (vb, x0 - pad, y0 - pad, "".join(out)))


def neo_trailer(path):
    """Chunks after the 32128-byte NEOchrome body: [u32 length][payload]..."""
    d = open(path, "rb").read()[32128:]
    i, chunks = 0, []
    while i + 4 <= len(d):
        n = struct.unpack(">I", d[i:i + 4])[0]
        chunks.append(d[i + 4:i + 4 + n])
        i += 4 + n
    return chunks


def main(src, dst):
    os.makedirs(os.path.join(dst, "shapes"), exist_ok=True)
    with open(os.path.join(dst, "ships.csv"), "w", newline="") as f:
        w = csv.DictWriter(f, ["index", "name", "tons", "type", "type_name"])
        w.writeheader()
        w.writerows(ships(os.path.join(src, "SHIPLIST")))
    with open(os.path.join(dst, "missions.csv"), "w", newline="") as f:
        cols = ["mission", "required", "done", "category", "quadrant", "hours", "ships", "classes", "orders"]
        w = csv.DictWriter(f, cols)
        w.writeheader()
        w.writerows(missions(os.path.join(src, "M")))
    names = [s["name"] for s in ships(os.path.join(src, "SHIPLIST"))]
    for n in range(6):
        r = save(os.path.join(src, "GAME%d" % n), names)
        if r is None:
            print("GAME%d: empty" % n)
        else:
            h, sh, sub = r
            print("GAME%d: %s, quadrant %d, %d h: %s" % (n, h["category"], h["quadrant"], h["hours"], ", ".join(sh)))
            print("       sub: " + ", ".join("%s %d" % kv for kv in sub.items()))
    for name in ("SHIPS.GEP", "C1.GEX", "C2.GEX"):
        for k, pic in enumerate(metafile(open(os.path.join(src, name), "rb").read())):
            s = svg(pic)
            if s:
                with open(os.path.join(dst, "shapes", "%s_%02d.svg" % (name.replace(".", "_"), k)), "w") as f:
                    f.write(s)
    for name in ("T.0", "1.1", "P.1"):
        chunks = neo_trailer(os.path.join(src, name))
        for c in chunks[1:]:
            frames, mode = struct.unpack(">HH", c[:4])
            print("%s: %d palette frames, mode %d, delay %d" % (name, frames, mode, struct.unpack(">H", c[4:6])[0]))


if __name__ == "__main__":
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    main(sys.argv[1], sys.argv[2])
