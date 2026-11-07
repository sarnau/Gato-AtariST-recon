#!/usr/bin/env python3
"""Render the C64 Gato picture files as PNG (hi-res bitmap, 320 x 200).

Usage: python3 -I tools/c64_gfx.py SRC_DIR DST_DIR

Layouts (load address from the PRG header):
  GATO 1   $5C00  screen RAM (1,024) then bitmap at $6000 (8,000): VIC bank 1,
                  $D018 = $78, as the boot program sets it
  T        $A000  bitmap (8,000 + 192 pad) then screen RAM at $C000 (1,000 + 72)
  SCREEN5  $A000  the same, then $C400-$CBFF (sprite blocks, see c64 NOTES.md)
  L1       $E000  the first 3,833 bytes of a bitmap (the logo, top 12 rows);
                  no colours of its own, drawn white on black
Each screen byte gives the colours of one 8 x 8 cell: high nibble for set
bits, low nibble for clear bits.
"""
import os
import struct
import sys
import zlib

# Pepto's PAL palette
PAL = [(0, 0, 0), (255, 255, 255), (104, 55, 43), (112, 164, 178),
       (111, 61, 134), (88, 141, 67), (53, 40, 121), (184, 199, 111),
       (111, 79, 37), (67, 57, 0), (154, 103, 89), (68, 68, 68),
       (108, 108, 108), (154, 210, 132), (108, 94, 181), (149, 149, 149)]


def write_png(path, w, h, rgb):
    raw = bytearray()
    for y in range(h):
        raw.append(0)
        raw += rgb[y * w * 3:(y + 1) * w * 3]

    def chunk(t, d):
        return struct.pack(">I", len(d)) + t + d + struct.pack(">I", zlib.crc32(t + d))
    open(path, "wb").write(b"\x89PNG\r\n\x1a\n"
                           + chunk(b"IHDR", struct.pack(">IIBBBBB", w, h, 8, 2, 0, 0, 0))
                           + chunk(b"IDAT", zlib.compress(bytes(raw), 9)) + chunk(b"IEND", b""))


def hires(bitmap, screen, rows=25):
    w, h = 320, rows * 8
    rgb = bytearray(w * h * 3)
    for cy in range(rows):
        for cx in range(40):
            cell = cy * 40 + cx
            col = screen[cell] if screen is not None and cell < len(screen) else 0x10
            fg, bg = PAL[col >> 4], PAL[col & 15]
            for r in range(8):
                o = cell * 8 + r
                b = bitmap[o] if o < len(bitmap) else 0
                for bit in range(8):
                    c = fg if b & (0x80 >> bit) else bg
                    p = ((cy * 8 + r) * w + cx * 8 + bit) * 3
                    rgb[p:p + 3] = bytes(c)
    return w, h, rgb


def load(path):
    d = open(path, "rb").read()
    return d[0] | d[1] << 8, d[2:]


def main():
    src, dst = sys.argv[1], sys.argv[2]
    os.makedirs(dst, exist_ok=True)
    jobs = [("GATO 1.prg", 0x5C00, 0x6000, 0x5C00, 25),
            ("T.prg", 0xA000, 0xA000, 0xC000, 25),
            ("SCREEN5.prg", 0xA000, 0xA000, 0xC000, 25),
            ("L1.prg", 0xE000, 0xE000, None, 12)]
    for fn, la_exp, bm, sc, rows in jobs:
        la, d = load(os.path.join(src, fn))
        assert la == la_exp, (fn, hex(la))
        bitmap = d[bm - la:bm - la + 8000]
        screen = d[sc - la:sc - la + 1000] if sc is not None else None
        w, h, rgb = hires(bitmap, screen, rows)
        out = os.path.join(dst, fn.replace(".prg", "").replace(" ", "_") + ".png")
        write_png(out, w, h, rgb)
        print(out)


if __name__ == "__main__":
    main()
