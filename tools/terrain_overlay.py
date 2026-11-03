#!/usr/bin/env python3
"""Lay the hidden terrain map over a screenshot of the map screen.

    python3 tools/terrain_overlay.py [P.1] [screenshots/map-screen.png] [decoded/terrain-overlay.png]

The terrain map is P.1 (248,70)-(639,199); island_at reads it in the same
local coordinates as port_map, which is at screen (248,11). The screenshot is
Hatari's 640 x 400 (each ST row doubled). Writes the overlay at 3x (islands as
drawn in white, terrain land black, shoal red, water blue) and prints how the
two agree.
"""
import os
import struct
import sys
import zlib

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
W, H = 392, 130
GRID_ROWS, GRID_COLS = {0, 32, 64, 96, 128}, {90, 160, 230, 300, 370}


def read_png(path):
    """8-bit palette or RGB PNG -> (width, bytes per pixel, rows)."""
    d = open(path, "rb").read()
    i, idat = 8, b""
    while i < len(d):
        n, t = struct.unpack(">I4s", d[i:i + 8])
        c = d[i + 8:i + 8 + n]
        i += 12 + n
        if t == b"IHDR":
            w, h, depth, ctype = struct.unpack(">IIBB", c[:10])
        elif t == b"IDAT":
            idat += c
    assert depth == 8, "only 8-bit PNGs"
    bpp = {0: 1, 2: 3, 3: 1, 6: 4}[ctype]
    raw, stride, rows, prev, p = zlib.decompress(idat), w * bpp, [], bytearray(w * bpp), 0
    for _ in range(h):
        f, line = raw[p], bytearray(raw[p + 1:p + 1 + stride])
        p += 1 + stride
        for x in range(stride):
            a = line[x - bpp] if x >= bpp else 0
            b, c = prev[x], prev[x - bpp] if x >= bpp else 0
            if f == 1:
                line[x] = (line[x] + a) & 255
            elif f == 2:
                line[x] = (line[x] + b) & 255
            elif f == 3:
                line[x] = (line[x] + (a + b) // 2) & 255
            elif f == 4:
                pa, pb, pc = abs(b - c), abs(a - c), abs(a + b - 2 * c)
                line[x] = (line[x] + (a if pa <= pb and pa <= pc else b if pb <= pc else c)) & 255
        rows.append(bytes(line))
        prev = line
    return w, bpp, rows


def write_png(path, w, h, rows):
    def chunk(t, d):
        return struct.pack(">I", len(d)) + t + d + struct.pack(">I", zlib.crc32(t + d))
    raw = b"".join(b"\0" + bytes(r) for r in rows)
    open(path, "wb").write(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", w, h, 8, 2, 0, 0, 0))
                           + chunk(b"IDAT", zlib.compress(raw)) + chunk(b"IEND", b""))


def main():
    args = sys.argv[1:] + [None] * 3
    neo = open(args[0] or os.path.join(ROOT, "extracted", "GATO", "P.1"), "rb").read()[128:]
    _, bpp, shot = read_png(args[1] or os.path.join(ROOT, "screenshots", "map-screen.png"))
    out = args[2] or os.path.join(ROOT, "decoded", "terrain-overlay.png")

    def terrain(x, y):
        # medium resolution, two interleaved bit planes; pixel 0 = land, 2 = shoal (VDI 0 and 3)
        o, bit = (70 + y) * 160 + ((248 + x) // 16) * 4, 15 - (248 + x) % 16
        w0, w1 = struct.unpack_from(">HH", neo, o)
        return ((w0 >> bit) & 1) | (((w1 >> bit) & 1) << 1)

    def drawn(x, y):
        # anything but the blue sea inside the chart's water, grid lines excluded
        if y in GRID_ROWS or x in GRID_COLS or not (20 < x < 370 and 0 < y < 129):
            return False
        return shot[2 * (11 + y)][(248 + x) * bpp] != 1

    island = {(x, y) for x in range(W) for y in range(H) if drawn(x, y)}
    land = {(x, y) for x in range(21, 370) for y in range(1, 129) if terrain(x, y) == 0}
    shoal = {(x, y) for x in range(21, 370) for y in range(1, 129) if terrain(x, y) == 2}

    def gap(p):
        for r in range(15):
            for dx in range(-r, r + 1):
                for dy in ((-r, r) if abs(dx) != r else range(-r, r + 1)):
                    if (p[0] + dx, p[1] + dy) in island:
                        return r
        return None

    on_terrain = sum(1 for p in island if p in land or p in shoal)
    print("drawn island pixels on land or shoal: %d of %d (the rest are the track and the pointer)"
          % (on_terrain, len(island)))
    print("land pixels under a drawn island: %d of %d" % (sum(1 for p in land if p in island), len(land)))
    widths = {}
    for p in shoal:
        g = gap(p)
        widths[g] = widths.get(g, 0) + 1
    print("shoal pixels by distance from the drawn coast:", sorted(widths.items(), key=lambda kv: kv[0] or 99))

    rows = []
    for y in range(H):
        row = []
        for x in range(W):
            t = terrain(x, y)
            col = (255, 255, 255) if (x, y) in island else (30, 30, 30) if t == 0 else \
                (238, 0, 34) if t == 2 else (68, 102, 170)
            row += list(col) * 3
        rows += [row] * 3
    write_png(out, W * 3, H * 3, rows)
    print("wrote", out)


if __name__ == "__main__":
    main()
