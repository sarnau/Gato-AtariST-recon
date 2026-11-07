#!/usr/bin/env python3
"""Extract the artwork of the Macintosh version of Gato as PNG files.

    python3 tools/mac_artwork.py [other-versions/mac/extracted] [other-versions/mac/artwork]

Reads the files tools/moof_extract.py wrote: the application's resource fork (`Finder.rsrc`; the game is
installed as the disk's Finder), the `System` resource fork for its bitmap fonts, and `StartupScreen.data`.
Writes one PNG per PICT resource (PICT_<id>_<name>.png), per ICON (ICON_<id>.png), the startup screen, and a
README.md that shows them all.

The pictures are QuickDraw version 1 PICTs. The renderer covers what they use: the clip region, the pen and
fill patterns, lines (Line, LineFrom, ShortLine, ShortLineFrom), frameRect, paintRect-style fillRect and
fillSameRect, framePoly, fillPoly, fillRgn, BitsRect and PackBitsRect (srcCopy), and text (LongText, DHText,
DVText, DHDVText with txFont, txFace bold and txSize), drawn with the System file's FONT resources (Chicago 12,
Geneva 9 and 12, Monaco 12; other sizes use the nearest). Patterns are drawn in patCopy mode: black where the
pattern has a 1 bit, white where it has a 0, aligned to the picture's frame as on the screen.
"""
import os
import struct
import sys
import zlib

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BLACK = bytes([0xFF] * 8)


def resources(path):
    """(type, id) -> (name, data) for a resource fork."""
    r = open(path, "rb").read()
    doff, moff, _, mlen = struct.unpack(">IIII", r[:16])
    m = r[moff:moff + mlen]
    tl_off, nl_off = struct.unpack(">HH", m[24:28])
    tl = m[tl_off:]
    out = {}
    for i in range(struct.unpack(">H", tl[:2])[0] + 1):
        t, cnt, ref = struct.unpack(">4sHH", tl[2 + 8 * i:10 + 8 * i])
        for k in range(cnt + 1):
            rid, noff, ao = struct.unpack(">hhI", tl[ref + 12 * k:ref + 12 * k + 8])
            off = ao & 0xFFFFFF
            size = struct.unpack(">I", r[doff + off:doff + off + 4])[0]
            name = ""
            if noff != -1:
                n = m[nl_off + noff]
                name = m[nl_off + noff + 1:nl_off + noff + 1 + n].decode("mac_roman")
            out[(t.decode("mac_roman"), rid)] = (name, r[doff + off + 4:doff + off + 4 + size])
    return out


def write_png(path, w, h, pixels):
    """pixels: bytearray of w*h, 1 = black."""
    raw = bytearray()
    for y in range(h):
        raw.append(0)
        row = pixels[y * w:(y + 1) * w]
        raw += bytes(0 if p else 255 for p in row)

    def chunk(t, d):
        return struct.pack(">I", len(d)) + t + d + struct.pack(">I", zlib.crc32(t + d))
    open(path, "wb").write(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", w, h, 8, 0, 0, 0, 0))
                           + chunk(b"IDAT", zlib.compress(bytes(raw), 9)) + chunk(b"IEND", b""))


class Font:
    def __init__(self, d):
        (self.ftype, self.first, self.last, self.widmax, self.kernmax, self.ndescent, self.frw, self.frh,
         self.owtloc, self.ascent, self.descent, self.leading, self.rowwords) = struct.unpack(">13h", d[:26])
        self.image = d[26:26 + self.rowwords * 2 * self.frh]
        n = self.last - self.first + 3
        lt = 26 + self.rowwords * 2 * self.frh
        self.loc = struct.unpack(">%dH" % n, d[lt:lt + 2 * n])
        ow = 16 + self.owtloc * 2
        k = min(n, (len(d) - ow) // 2)                      # the last entry may be missing
        self.ow = struct.unpack(">%dh" % k, d[ow:ow + 2 * k]) + (-1,) * (n - k)

    def glyph(self, c):
        k = c - self.first if self.first <= c <= self.last else self.last - self.first + 1
        if self.ow[k] == -1:
            k = self.last - self.first + 1
        return self.loc[k], self.loc[k + 1], (self.ow[k] >> 8) & 0xFF, self.ow[k] & 0xFF

    def bit(self, x, y):
        return (self.image[y * self.rowwords * 2 + (x >> 3)] >> (7 - (x & 7))) & 1


class Canvas:
    def __init__(self, frame, fonts):
        self.top, self.left, bottom, right = frame
        self.w, self.h = right - self.left, bottom - self.top
        self.px = bytearray(self.w * self.h)
        self.clip = (self.top, self.left, bottom, right)
        self.pnpat = BLACK
        self.fillpat = BLACK
        self.pen = (0, 0)                    # (v, h)
        self.fonts = fonts
        self.font, self.face, self.size = 0, 0, 12
        self.last_rect = None

    def plot(self, v, h, pat):
        t, l, b, r = self.clip
        if t <= v < b and l <= h < r:
            y, x = v - self.top, h - self.left
            if 0 <= y < self.h and 0 <= x < self.w:
                self.px[y * self.w + x] = (pat[v & 7] >> (7 - (h & 7))) & 1

    def line(self, a, b):
        (v0, h0), (v1, h1) = a, b
        dv, dh = abs(v1 - v0), abs(h1 - h0)
        sv, sh = (1 if v1 > v0 else -1), (1 if h1 > h0 else -1)
        err = dh - dv
        while True:
            self.plot(v0, h0, self.pnpat)
            if (v0, h0) == (v1, h1):
                break
            e2 = 2 * err
            if e2 > -dv:
                err -= dv
                h0 += sh
            if e2 < dh:
                err += dh
                v0 += sv
        self.pen = b

    def frame_rect(self, r):
        t, l, b, rr = r
        for h in range(l, rr):
            self.plot(t, h, self.pnpat)
            self.plot(b - 1, h, self.pnpat)
        for v in range(t, b):
            self.plot(v, l, self.pnpat)
            self.plot(v, rr - 1, self.pnpat)

    def fill_rect(self, r, pat):
        t, l, b, rr = r
        for v in range(t, b):
            for h in range(l, rr):
                self.plot(v, h, pat)

    def fill_spans(self, spans, pat):
        for v, a, b in spans:
            for h in range(a, b):
                self.plot(v, h, pat)

    @staticmethod
    def poly_spans(pts):
        """Even-odd spans of a polygon, sampling each row and column at the pixel's top-left corner."""
        vs = [p[0] for p in pts]
        out = []
        for v in range(min(vs), max(vs)):
            xs = []
            for (v0, h0), (v1, h1) in zip(pts, pts[1:] + pts[:1]):
                if (v0 <= v < v1) or (v1 <= v < v0):
                    xs.append(h0 + (v - v0) * (h1 - h0) / (v1 - v0))
            xs.sort()
            for a, b in zip(xs[0::2], xs[1::2]):
                out.append((v, int(round(a)), int(round(b))))
        return out

    @staticmethod
    def region_spans(d):
        size = struct.unpack(">H", d[:2])[0]
        t, l, b, r = struct.unpack(">4h", d[2:10])
        if size == 10:
            return [(v, l, r) for v in range(t, b)]
        p, cur, rows = 10, set(), []
        while p + 2 <= size:
            v = struct.unpack(">h", d[p:p + 2])[0]
            p += 2
            if v == 0x7FFF:
                break
            xs = []
            while True:
                x = struct.unpack(">h", d[p:p + 2])[0]
                p += 2
                if x == 0x7FFF:
                    break
                xs.append(x)
            rows.append((v, xs))
        out = []
        for i, (v, xs) in enumerate(rows):
            cur ^= set(xs)
            nxt = rows[i + 1][0] if i + 1 < len(rows) else v
            s = sorted(cur)
            for vv in range(v, nxt):
                for a, b2 in zip(s[0::2], s[1::2]):
                    out.append((vv, a, b2))
        return out

    def text(self, s):
        f = self.pick_font()
        v, h = self.pen
        for c in s:
            if c == 13:                          # a return in the string: the picture moves on with DVText
                continue
            loc0, loc1, off, width = f.glyph(c)
            x0 = h + f.kernmax + off
            for gy in range(f.frh):
                for gx in range(loc1 - loc0):
                    if f.bit(loc0 + gx, gy):
                        for dx in ((0, 1) if self.face & 1 else (0,)):
                            self.plot(v - f.ascent + gy, x0 + gx + dx, BLACK)
            h += width + (1 if self.face & 1 else 0)
        self.pen = (v, h)

    def pick_font(self):
        family = 3 if self.font == 1 else self.font            # the application font is Geneva
        options = sorted(((fam, size) for fam, size in self.fonts), key=lambda fs: (fs[0] != family,
                                                                                   abs(fs[1] - self.size)))
        if family == 0 and (0, 12) in self.fonts:
            return self.fonts[(0, 12)]
        return self.fonts[options[0]]


def render(pic, fonts):
    frame = struct.unpack(">4h", pic[2:10])
    c = Canvas(frame, fonts)
    p = 12
    textloc = (0, 0)
    rect = lambda q: struct.unpack(">4h", pic[q:q + 8])
    while p < len(pic):
        op = pic[p]
        p += 1
        if op == 0xFF:
            break
        if op == 0x00 or op == 0x1C or op == 0x1E:
            continue
        if op == 0x11:
            p += 1
        elif op == 0x01:
            n = struct.unpack(">H", pic[p:p + 2])[0]
            c.clip = rect(p + 2)
            p += n
        elif op == 0x03:
            c.font = struct.unpack(">h", pic[p:p + 2])[0]
            p += 2
        elif op == 0x04:
            c.face = pic[p]
            p += 1
        elif op == 0x0D:
            c.size = struct.unpack(">h", pic[p:p + 2])[0]
            p += 2
        elif op in (0x05, 0x08):
            p += 2
        elif op in (0x06, 0x07, 0x0B, 0x0C, 0x0E, 0x0F, 0x21):
            if op == 0x21:
                c.line(c.pen, struct.unpack(">2h", pic[p:p + 4]))
            p += 4
        elif op == 0x09:
            c.pnpat = pic[p:p + 8]
            p += 8
        elif op == 0x0A:
            c.fillpat = pic[p:p + 8]
            p += 8
        elif op in (0x02, 0x10):
            p += 8
        elif op == 0x20:
            v0, h0, v1, h1 = struct.unpack(">4h", pic[p:p + 8])
            c.line((v0, h0), (v1, h1))
            p += 8
        elif op == 0x22:
            v, h = struct.unpack(">2h", pic[p:p + 4])
            dh, dv = struct.unpack(">2b", pic[p + 4:p + 6])
            c.line((v, h), (v + dv, h + dh))
            p += 6
        elif op == 0x23:
            dh, dv = struct.unpack(">2b", pic[p:p + 2])
            v, h = c.pen
            c.line((v, h), (v + dv, h + dh))
            p += 2
        elif 0x30 <= op <= 0x34:
            r = rect(p)
            c.last_rect = r
            p += 8
            if op == 0x30:
                c.frame_rect(r)
            elif op in (0x31, 0x34):
                c.fill_rect(r, c.pnpat if op == 0x31 else c.fillpat)
            elif op == 0x32:
                c.fill_rect(r, bytes(8))
        elif 0x38 <= op <= 0x3C:
            r = c.last_rect
            if op == 0x38:
                c.frame_rect(r)
            elif op in (0x39, 0x3C):
                c.fill_rect(r, c.pnpat if op == 0x39 else c.fillpat)
            elif op == 0x3A:
                c.fill_rect(r, bytes(8))
        elif 0x70 <= op <= 0x74:
            n = struct.unpack(">H", pic[p:p + 2])[0]
            k = (n - 10) // 4
            pts = [struct.unpack(">2h", pic[p + 10 + 4 * i:p + 14 + 4 * i]) for i in range(k)]
            if op == 0x70:
                for a, b in zip(pts, pts[1:]):
                    c.line(a, b)
            else:
                c.fill_spans(Canvas.poly_spans(pts), {0x71: c.pnpat, 0x72: bytes(8), 0x74: c.fillpat}.get(op, c.fillpat))
            p += n
        elif 0x80 <= op <= 0x84:
            n = struct.unpack(">H", pic[p:p + 2])[0]
            spans = Canvas.region_spans(pic[p:p + n])
            if op in (0x81, 0x84):
                c.fill_spans(spans, c.pnpat if op == 0x81 else c.fillpat)
            elif op == 0x82:
                c.fill_spans(spans, bytes(8))
            p += n
        elif op in (0x90, 0x98):
            rowbytes = struct.unpack(">H", pic[p:p + 2])[0] & 0x7FFF
            bt, bl, bb, br = struct.unpack(">4h", pic[p + 2:p + 10])
            st, sl, sb, sr = struct.unpack(">4h", pic[p + 10:p + 18])
            dt, dl, db, dr = struct.unpack(">4h", pic[p + 18:p + 26])
            p += 28
            rows = []
            for _ in range(bb - bt):
                if op == 0x90:
                    rows.append(pic[p:p + rowbytes])
                    p += rowbytes
                    continue
                if rowbytes > 250:
                    n = struct.unpack(">H", pic[p:p + 2])[0]
                    p += 2
                else:
                    n = pic[p]
                    p += 1
                packed, row, q = pic[p:p + n], bytearray(), 0
                p += n
                while q < len(packed):
                    k = packed[q]
                    q += 1
                    if k < 128:
                        row += packed[q:q + k + 1]
                        q += k + 1
                    elif k > 128:
                        row += bytes([packed[q]]) * (257 - k)
                        q += 1
                rows.append(bytes(row))
            for v in range(db - dt):
                sv = st - bt + v * (sb - st) // (db - dt)
                for h in range(dr - dl):
                    sh = sl - bl + h * (sr - sl) // (dr - dl)
                    bit = (rows[sv][sh >> 3] >> (7 - (sh & 7))) & 1
                    c.plot(dt + v, dl + h, BLACK if bit else bytes(8))
        # Text: LongText gives the origin of the string; DHText, DVText and DHDVText move the origin of the
        # previous string (not the pen after it) by dh and dv, unsigned bytes.
        elif op == 0x28:
            textloc = struct.unpack(">2h", pic[p:p + 4])
            n = pic[p + 4]
            c.pen = textloc
            c.text(pic[p + 5:p + 5 + n])
            p += 5 + n
        elif op in (0x29, 0x2A):
            d = pic[p]
            n = pic[p + 1]
            v, h = textloc
            textloc = (v, h + d) if op == 0x29 else (v + d, h)
            c.pen = textloc
            c.text(pic[p + 2:p + 2 + n])
            p += 2 + n
        elif op == 0x2B:
            dh, dv = pic[p], pic[p + 1]
            n = pic[p + 2]
            v, h = textloc
            textloc = (v + dv, h + dh)
            c.pen = textloc
            c.text(pic[p + 3:p + 3 + n])
            p += 3 + n
        elif op == 0xA0:
            p += 2
        elif op == 0xA1:
            n = struct.unpack(">H", pic[p + 2:p + 4])[0]
            p += 4 + n
        else:
            raise ValueError("opcode 0x%02X at %d not handled" % (op, p - 1))
    return c


def safe(name):
    return "".join(ch if ch.isalnum() or ch in "-_" else "_" for ch in name).strip("_")


def main():
    src = sys.argv[1] if len(sys.argv) > 1 else os.path.join(ROOT, "other-versions", "mac", "extracted")
    dst = sys.argv[2] if len(sys.argv) > 2 else os.path.join(ROOT, "other-versions", "mac", "artwork")
    os.makedirs(dst, exist_ok=True)
    system = resources(os.path.join(src, "System.rsrc"))
    fonts = {(rid // 128, rid % 128): Font(d) for (t, rid), (_, d) in system.items()
             if t == "FONT" and rid % 128 and len(d) > 26}
    app = resources(os.path.join(src, "Finder.rsrc"))
    rows = []
    for (t, rid), (name, d) in sorted(app.items()):
        if t == "PICT":
            c = render(d, fonts)
            fn = "PICT_%d%s.png" % (rid, "_" + safe(name) if name else "")
            write_png(os.path.join(dst, fn), c.w, c.h, c.px)
            rows.append((t, rid, name, fn, c.w, c.h))
        elif t == "ICON":
            px = bytearray((d[y * 4 + x // 8] >> (7 - x % 8)) & 1 for y in range(32) for x in range(32))
            fn = "ICON_%d.png" % rid
            write_png(os.path.join(dst, fn), 32, 32, px)
            rows.append((t, rid, name, fn, 32, 32))
    scr = open(os.path.join(src, "StartupScreen.data"), "rb").read()
    px = bytearray((scr[y * 64 + x // 8] >> (7 - x % 8)) & 1 for y in range(342) for x in range(512))
    write_png(os.path.join(dst, "StartupScreen.png"), 512, 342, px)
    lines = ["# Macintosh Gato v1.3: artwork\n",
             "Every picture and icon in the Macintosh version's application, and its startup screen, rendered by "
             "`tools/mac_artwork.py` from the disk in `other-versions/mac/` (see "
             "[formats/other-versions.md](../../../formats/other-versions.md)).\n",
             "## Startup screen\n", "`StartupScreen`, a raw 512 × 342 one-bit screen.\n",
             "![StartupScreen](StartupScreen.png)\n", "## Pictures and icons\n",
             "| Resource | Name | Size | Picture |", "|---|---|---|---|"]
    for t, rid, name, fn, w, h in rows:
        lines.append("| %s %d | %s | %d × %d | ![%s %d](%s) |" % (t, rid, name, w, h, t, rid, fn))
    open(os.path.join(dst, "README.md"), "w").write("\n".join(lines) + "\n")
    print("wrote %d pictures and icons and the startup screen to %s" % (len(rows), dst))


if __name__ == "__main__":
    main()
