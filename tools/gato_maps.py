#!/usr/bin/env python3
"""Draw every mission's enemy routes on Gato's 20-quadrant map, as SVG.

    python3 tools/gato_maps.py extracted/GATO decoded/maps

The map is 5 x 4 quadrants of 50,000 units. X grows east and Y grows south,
and the game numbers the quadrants (3 - Y // 50000) * 5 + X // 50000 + 1
(mission_tick, 0x86D0 in GATO.PRG), so quadrant 1 is the bottom-left
(south-west) corner. The maps are drawn with north up, as on the game's
patrol area chart.
"""
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import gato_dump  # noqa: E402

Q = 50000
W, H = 5 * Q, 4 * Q
SUB_START = (91500, 114000)
COLOURS = {"PT Boat": "#d9534f", "Destroyer": "#8e44ad", "Freighter": "#2e86c1",
           "Troop Carrier": "#e67e22", "Tanker": "#27ae60"}
S = 0.002  # map units to SVG pixels: 500 x 400


def quadrant(x, y):
    return (3 - y // Q) * 5 + x // Q + 1


def px(x, y):
    return x * S, y * S


def routes(record):
    h = gato_dump.header(record[:gato_dump.MISSION_HEADER])
    out = []
    for i in range(h["ships"]):
        o = gato_dump.MISSION_HEADER + i * gato_dump.SHIP_SLOT
        s = record[o:o + gato_dump.SHIP_SLOT]
        n = s[32]
        xs = struct.unpack(">%di" % n, s[38:38 + 4 * n])
        ys = struct.unpack(">%di" % n, s[122:122 + 4 * n])
        out.append((gato_dump.slot(s)["class"], list(zip(xs, ys))))
    return h, out


def svg(n, h, rs):
    e = ['<rect width="500" height="400" fill="#eaf2f8"/>']
    tq = h["quadrant"]
    for q in range(1, 21):
        c, r = (q - 1) % 5, 3 - (q - 1) // 5
        fill = "#f9e79f" if q == tq else "none"
        e.append('<rect x="%d" y="%d" width="100" height="100" fill="%s" stroke="#aab7c4"/>' % (c * 100, r * 100, fill))
        e.append('<text x="%d" y="%d" font-size="11" fill="#7b8a97">%d</text>' % (c * 100 + 4, r * 100 + 13, q))
    for cls, pts in rs:
        p = " ".join("%.1f,%.1f" % px(x, y) for x, y in pts)
        e.append('<polyline points="%s" fill="none" stroke="%s" stroke-width="2"/>' % (p, COLOURS.get(cls, "#555")))
        x0, y0 = px(*pts[0])
        e.append('<circle cx="%.1f" cy="%.1f" r="3.5" fill="%s"/>' % (x0, y0, COLOURS.get(cls, "#555")))
    sx, sy = px(*SUB_START)
    e.append('<path d="M%.1f %.1f l6 6 l-12 0 z" fill="#111"/>' % (sx, sy - 6))
    limit = "time limit %d" % h["hours"] if h["hours"] >= 15 else "no time limit"
    title = "Mission %d: %s, quadrant %d, %s" % (n, h["category"], tq, limit)
    return ('<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 -24 500 424" width="500" '
            'font-family="sans-serif"><text x="0" y="-8" font-size="14">%s</text>%s</svg>' % (title, "".join(e)))


def main(src, dst):
    os.makedirs(dst, exist_ok=True)
    d = open(os.path.join(src, "M"), "rb").read()
    for n in range(len(d) // gato_dump.MISSION_REC):
        h, rs = routes(d[n * gato_dump.MISSION_REC:(n + 1) * gato_dump.MISSION_REC])
        with open(os.path.join(dst, "mission%02d.svg" % (n + 1)), "w") as f:
            f.write(svg(n + 1, h, rs))
        starts = sorted({quadrant(*pts[0]) for _, pts in rs})
        print("mission %2d: target q%-2d ships start in %s" % (n + 1, h["quadrant"], starts))


if __name__ == "__main__":
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    main(sys.argv[1], sys.argv[2])
