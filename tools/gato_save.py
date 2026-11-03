#!/usr/bin/env python3
"""View or edit a Gato saved game (GAME0..GAME5). See FORMATS.md.

    python3 tools/gato_save.py extracted/GATO/GAME3                  show it
    python3 tools/gato_save.py GAME3 --set fuel=400000 oxygen=100160 -o GAME3.new

Only the fields listed in FIELDS can be set. Everything else is copied
byte for byte, so an edit touches only the bytes of the fields named.
"""
import argparse
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import gato_dump  # noqa: E402

SIZE = 3982

# name: (file offset, struct format, description)
FIELDS = {
    "mines":       (0x0F2, ">B", "mines carried"),
    "torpedoes":   (0x1D2, ">i", "torpedoes remaining, one is taken per launch"),
    "depth":       (0x3A4, ">i", "depth in hundredths of a foot, 0 = surfaced"),
    "heading":     (0x3F0, ">i", "heading x 100"),
    "periscope":   (0x40E, ">B", "periscope raised"),
    "view":        (0x40F, ">b", "view direction, quarter turns from the bow"),
    "battery":     (0x426, ">i", "battery charge, 1000000 = full"),
    "battery_low": (0x42E, ">i", "battery warning level"),
    "fuel":        (0x446, ">i", "fuel, 400000 = full"),
    "fuel_low":    (0x44E, ">i", "fuel warning level"),
    "oxygen":      (0x466, ">i", "oxygen, about 100000 = full"),
    "x":           (0x476, ">i", "sub X in map units"),
    "y":           (0x47A, ">i", "sub Y in map units"),
    "engine":      (0x4A6, ">B", "propulsion, 0 = electric, 1 = off, 2 = diesels"),
    "power_flash": (0x4A9, ">B", "power_flash.count, 1 while the diesels charge the battery"),
    "detection":   (0xE4E, ">i", "detection level, > 9000 = detected"),
    "level":       (0xE6C, ">B", "level 0-9 from Select Level"),
    "fuel_leak":   (0xE79, ">B", "fuel leaking"),
    "battery_dmg": (0xE7A, ">B", "battery damaged"),
    "rudder_dmg":  (0xE7C, ">B", "rudder damaged"),
    "planes_dmg":  (0xE7D, ">B", "dive planes damaged"),
    "hull_damage": (0xE7E, ">i", "hull damage level"),
    "torpedo_speed": (0xEAC, ">B", "torpedo run time, x 1350 (not in any dialog)"),
    "ship_turn":   (0xEB1, ">B", "Ship Settings turn rate, 1-3"),
    "cruise_speed": (0xEB2, ">B", "Ship Settings cruise speed, 8/10/24"),
    "clock":       (0xF74, ">i", "mission clock, screen frames (3600 per time-limit unit)"),
}


def get(d, name):
    off, fmt, _ = FIELDS[name]
    return struct.unpack(fmt, d[off:off + struct.calcsize(fmt)])[0]


def put(d, name, value):
    off, fmt, _ = FIELDS[name]
    d[off:off + struct.calcsize(fmt)] = struct.pack(fmt, value)


def show(d, names):
    h = gato_dump.header(d[gato_dump.STATE_HEADER:gato_dump.STATE_HEADER + gato_dump.MISSION_HEADER])
    if not h["orders"]:
        print("mission:  none (no orders yet)")
    else:
        limit = "limit %d min" % h["hours"] if h["hours"] >= 15 else "no time limit"
        print("mission:  %s, quadrant %d, %s (clock %d frames = %.1f min at 60 Hz)"
              % (h["category"], h["quadrant"], limit, get(d, "clock"), get(d, "clock") / 3600))
        print("orders:   %s" % h["orders"])
    for i in range(1, (h["ships"] if h["orders"] else 0) + 1):
        o = gato_dump.STATE_SHIPS + i * gato_dump.SHIP_SLOT
        s = gato_dump.slot(d[o:o + gato_dump.SHIP_SLOT])
        x, y = struct.unpack(">ii", d[o + 202:o + 210])
        print("ship %d:   %-14s %-13s at %7d,%7d" % (i, names[s["name_index"]], s["class"], x, y))
    for n, (_, _, desc) in FIELDS.items():
        print("  %-12s %10d   %s" % (n, get(d, n), desc))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("save")
    ap.add_argument("--set", nargs="+", default=[], metavar="FIELD=VALUE")
    ap.add_argument("-o", "--output", help="where to write the edited save (required with --set)")
    a = ap.parse_args()
    d = bytearray(open(a.save, "rb").read())
    if len(d) != SIZE:
        sys.exit("%s: %d bytes, a save is %d" % (a.save, len(d), SIZE))
    shiplist = os.path.join(os.path.dirname(a.save) or ".", "SHIPLIST")
    names = [s["name"] for s in gato_dump.ships(shiplist)] if os.path.exists(shiplist) else ["#%d" % i for i in range(89)]
    if not a.set:
        show(d, names)
        return
    if not a.output:
        sys.exit("--set needs -o; the original is never overwritten")
    for kv in a.set:
        k, _, v = kv.partition("=")
        if k not in FIELDS:
            sys.exit("unknown field %s; known: %s" % (k, ", ".join(FIELDS)))
        put(d, k, int(v, 0))
    open(a.output, "wb").write(d)
    print("wrote %s" % a.output)


if __name__ == "__main__":
    main()
