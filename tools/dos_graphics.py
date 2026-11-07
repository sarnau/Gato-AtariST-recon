#!/usr/bin/env python3
"""Render the MS-DOS version's ship pictures and mission routes as SVG.

    python3 tools/dos_graphics.py [other-versions/dos/files/GATO] [other-versions/dos/artwork]

The DOS Gato is a compiled IBM BASIC program, and its data files are text (CR LF lines):

- OBX1, OBX3-OBX8: 16 GW-BASIC DRAW strings each, one picture per line (a ^Z ends the file): one object
  seen from 16 directions, 22.5 degrees apart (inferred from the shapes: the ships are bow-on in pictures 1
  and 9 and broadside in 5 and 13). OBX1 is an island's skyline, OBX3-OBX8 six ships, as many as the classes
  with the tender. The commands used are U D L R E F G H with an optional count, the
  prefixes B (move without drawing) and N (draw, then return), and C (colour). Each string is drawn from its
  own starting point. The DOS screen's pixels are taller than wide (640 x 200 on a 4:3 screen), so y is
  stretched by 2.4 here.
- COURXX1-COURXX10 (11-20 are copies): 25 rows of 7 numbers. Column 0 is the sub tender, columns 1-6 the
  enemy ships. Rows 1-2 and 3-4 are the X and Y of waypoints 1 and 2; rows 0, 5, 8, 11, 14, 17, 20 and 23
  hold a speed per column (knots, sometimes with a decimal point) and are each followed by the X and Y rows
  of the next waypoint, so a route has up to 8 waypoints; 0, 0 marks an unused one. Row 24 holds three
  numbers whose meaning is not known. Coordinates are the ST's map units / 10 with Y running north, so the
  maps convert them with X * 10 and 200,000 - Y * 10 and draw them on the ST's terrain.
- ORDXX1-ORDXX10: the orders, as text.
"""
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import gato_mission_docs as g  # noqa: E402

DIRS = {"U": (0, -1), "D": (0, 1), "L": (-1, 0), "R": (1, 0), "E": (1, -1), "F": (1, 1), "G": (-1, 1), "H": (-1, -1)}
YSCALE = 2.4


def lines(path):
    return [l for l in open(path, "rb").read().decode("latin-1").replace("\r", "").split("\n")
            if l.strip() and l.strip() != "\x1a"]


def draw_segments(s):
    """GW-BASIC DRAW string -> list of ((x0, y0), (x1, y1)) segments, starting at (0, 0)."""
    x = y = 0
    segs = []
    i = 0
    blank = back = False
    while i < len(s):
        c = s[i].upper()
        i += 1
        if c == "B":
            blank = True
            continue
        if c == "N":
            back = True
            continue
        m = re.match(r"[0-9.]*", s[i:])
        num = m.group(0)
        i += len(num)
        if c in DIRS:
            n = float(num) if num else 1
            dx, dy = DIRS[c]
            nx, ny = x + dx * n, y + dy * n
            if not blank:
                segs.append(((x, y), (nx, ny)))
            if not back:
                x, y = nx, ny
        elif c == "M":
            m2 = re.match(r"([+-]?)([0-9]+),([+-]?)([0-9]+)", s[i - len(num):])
            if m2:
                i = i - len(num) + len(m2.group(0))
                ax, ay = int(m2.group(2)), int(m2.group(4))
                nx = x + (ax if m2.group(1) == "+" else -ax) if m2.group(1) else ax
                ny = y + (ay if m2.group(3) == "+" else -ay) if m2.group(3) else ay
                if not blank:
                    segs.append(((x, y), (nx, ny)))
                if not back:
                    x, y = nx, ny
        # C (colour), A, S, P, T and anything else: no drawing
        blank = back = False
    return segs


def obx_svg(path):
    pics = [draw_segments(l.strip()) for l in lines(path)]
    out, y0, width = [], 10, 0
    for k, segs in enumerate(pics):
        if not segs:
            continue
        xs = [p[0] for s in segs for p in s]
        ys = [p[1] * YSCALE for s in segs for p in s]
        minx, miny, maxy = min(xs), min(ys), max(ys)
        out.append('<text x="0" y="%.1f" font-size="9" fill="#666">%d</text>' % (y0 + (maxy - miny) / 2 + 3, k + 1))
        d = " ".join("M%.1f %.1f L%.1f %.1f" % (a[0] - minx + 24, a[1] * YSCALE - miny + y0,
                                               b[0] - minx + 24, b[1] * YSCALE - miny + y0) for a, b in segs)
        out.append('<path d="%s" stroke="#111" stroke-width="1" fill="none" stroke-linecap="square"/>' % d)
        width = max(width, max(xs) - minx + 34)
        y0 += maxy - miny + 12
    return ('<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 %d %d" width="%d" font-family="sans-serif">'
            '<rect width="100%%" height="100%%" fill="#fff"/>%s</svg>\n' % (width, y0, width, "".join(out)))


def course(path):
    rows = [[float(v) for v in l.split()] for l in lines(path)]
    xrows = [1, 3, 6, 9, 12, 15, 18, 21]
    routes = []
    for col in range(7):
        pts = []
        for r in xrows:
            x, y = rows[r][col], rows[r + 1][col]
            if x or y:
                pts.append((x * 10, 200000 - y * 10))
        routes.append(pts)
    return routes, rows[24]


def mission_svg(n, routes, cells, orders_first):
    S = g.S
    e = ['<rect x="0" y="0" width="500" height="400" fill="#dbe9f4"/>']
    for q in range(1, 21):
        x0, y0 = g.quadrant_origin(q)
        if q in g.ALLIED:
            e.append('<rect x="%g" y="%g" width="100" height="100" fill="#d5f5e3"/>' % (x0 * S, y0 * S))
    for (x, y, run), kind in g.terrain_runs(cells):
        rx, ry, rw, rh = g.cell_rect(x, y)
        e.append('<rect x="%.2f" y="%.2f" width="%.2f" height="%.2f" fill="%s"/>'
                 % (rx * S, ry * S, rw * run * S + 0.05, rh * S + 0.4, "#5d4e37" if kind == "land" else "#e6b0aa"))
    for q in range(1, 21):
        x0, y0 = g.quadrant_origin(q)
        e.append('<rect x="%g" y="%g" width="100" height="100" fill="none" stroke="#7f8c8d" stroke-width="0.6"/>'
                 % (x0 * S, y0 * S))
        e.append('<text x="%g" y="%g" font-size="11" fill="#566573">%d</text>' % (x0 * S + 4, y0 * S + 13, q))
    for col, pts in enumerate(routes):
        if not pts:
            continue
        colour = "#117a65" if col == 0 else "#c0392b"
        dash = ' stroke-dasharray="4 3"' if col == 0 else ""
        e.append('<polyline points="%s" fill="none" stroke="%s" stroke-width="1.8"%s marker-mid="url(#a%d)"/>' % (
            " ".join("%.1f,%.1f" % (x * S, y * S) for x, y in pts), colour, dash, 0 if col == 0 else 1))
        if col:
            x0, y0 = pts[0][0] * S, pts[0][1] * S
            e.append('<circle cx="%.1f" cy="%.1f" r="5" fill="%s" stroke="#fff"/>' % (x0, y0, colour))
            e.append('<text x="%.1f" y="%.1f" font-size="7" fill="#fff" text-anchor="middle" font-weight="bold">%d'
                     '</text>' % (x0, y0 + 2.5, col))
    defs = ''.join('<marker id="a%d" viewBox="0 0 6 6" refX="3" refY="3" markerWidth="5" markerHeight="5" '
                   'orient="auto"><path d="M0 0 L6 3 L0 6 z" fill="%s"/></marker>' % (k, c)
                   for k, c in ((0, "#117a65"), (1, "#c0392b")))
    return ('<svg xmlns="http://www.w3.org/2000/svg" viewBox="-2 -2 504 404" width="504" font-family="sans-serif">'
            '<defs>%s</defs>%s</svg>\n' % (defs, "".join(e)))


def main():
    src = sys.argv[1] if len(sys.argv) > 1 else os.path.join(ROOT, "other-versions", "dos", "files", "GATO")
    dst = sys.argv[2] if len(sys.argv) > 2 else os.path.join(ROOT, "other-versions", "dos", "artwork")
    os.makedirs(dst, exist_ok=True)
    md = ["# MS-DOS Gato: pictures and missions\n",
          "Rendered by `tools/dos_graphics.py` from the files in `other-versions/dos/files/GATO/`; the formats are "
          "described in the tool and in [formats/other-versions.md](../../../formats/other-versions.md).\n",
          "## Ship pictures\n",
          "Each `OBX` file holds 16 GW-BASIC `DRAW` strings: one object seen from 16 directions, 22.5° apart "
          "(the ships are bow-on in 1 and 9, broadside in 5 and 13). `OBX1` is an island's skyline, `OBX3`–`OBX8` "
          "are six ships, as many as the classes with the tender; the files don't say which is which. There is "
          "no `OBX2`. Y is stretched by 2.4 for the DOS screen's tall pixels.\n"]
    for name in sorted(f for f in os.listdir(src) if f.startswith("OBX")):
        with open(os.path.join(dst, name + ".svg"), "w") as f:
            f.write(obx_svg(os.path.join(src, name)))
        md.append("### %s\n\n![%s](%s.svg)\n" % (name, name, name))
    cells = g.terrain_map(os.path.join(ROOT, "extracted", "GATO", "P.1"))
    md += ["## Missions\n",
           "The ten missions of `COURXX1`–`10` and `ORDXX1`–`10` (11–20 are copies), drawn on the ST's map: the DOS "
           "coordinates × 10, with Y turned over. Red: the six enemy ships, numbered by column; green dashed: "
           "column 0, the sub tender. The files give no ship classes.\n"]
    for n in range(1, 11):
        routes, last = course(os.path.join(src, "COURXX%d" % n))
        orders = " ".join(" ".join(lines(os.path.join(src, "ORDXX%d" % n))).split()).lstrip("@ ").strip()
        with open(os.path.join(dst, "mission%02d.svg" % n), "w") as f:
            f.write(mission_svg(n, routes, cells, orders))
        md.append("### Mission %d\n\n> %s\n\n![DOS mission %d](mission%02d.svg)\n\nLast row: %s.\n" % (
            n, orders, n, n, " ".join("%g" % v for v in last)))
    open(os.path.join(dst, "README.md"), "w").write("\n".join(md))
    print("wrote", dst)


if __name__ == "__main__":
    main()
