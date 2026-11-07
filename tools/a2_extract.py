#!/usr/bin/env python3
"""List and extract the files of an Apple II 5.25" disk image (.dsk, 140 KB, DOS 3.3 sector order).

    python3 -I tools/a2_extract.py IMAGE.dsk [OUTDIR]

Without OUTDIR it only lists the catalog. With OUTDIR it writes every file there, plus OUTDIR/files.txt.

The file system is detected from the image:

* Apple Pascal (UCSD p-System), as on the Apple II Gato disk: 512-byte blocks, directory in blocks 2-5. The
  volume entry (26 bytes) is first block u16, block after the directory u16, kind u16, name (length byte +
  7 chars), blocks on the volume u16, file count u16, date and padding; then one 26-byte entry per file: first
  block u16, block after the file u16, kind u16 (2 code, 3 text, 5 data...), name (length byte + 15 chars),
  bytes used in the last block u16, date u16 (month 4 bits, day 5 bits, year-1900 7 bits). All little-endian.
  Files are contiguous runs of blocks.
* ProDOS: volume directory from block 2, seedling/sapling/tree files (forks of extended files are skipped).
* DOS 3.3: VTOC at track 17 sector 0, catalog chain, track/sector lists.

Pascal and ProDOS blocks are made of two 256-byte sectors. In a DOS-order .dsk, block b is on track b // 8 and its
halves are DOS logical sectors BLOCK_SECTORS[b % 8] (the ProDOS/Pascal interleave). DOS 3.3 sectors are read
directly at (track * 16 + sector) * 256.

Pascal text files (kind 3) are written as they are (a 1 KB header page, then pages of DLE-compressed lines) and,
also, decoded as NAME.txt: DLE (0x10) n means n - 32 spaces, CR ends a line, NULs pad each 1 KB page.
"""
import os
import sys

BLOCK_SECTORS = [(0, 14), (13, 12), (11, 10), (9, 8), (7, 6), (5, 4), (3, 2), (1, 15)]
PASCAL_KINDS = {0: "none", 1: "bad", 2: "code", 3: "text", 4: "info", 5: "data", 6: "graf", 7: "foto", 8: "secdir"}


def sector(img, t, s):
    o = (t * 16 + s) * 256
    return img[o:o + 256]


def block(img, b):
    t = b // 8
    s1, s2 = BLOCK_SECTORS[b % 8]
    return sector(img, t, s1) + sector(img, t, s2)


def u16(b, o):
    return b[o] | b[o + 1] << 8


def pascal_text(data):
    out = bytearray()
    for page in range(1024, len(data), 1024):  # first 1 KB is the editor's header page
        p = data[page:page + 1024]
        i = 0
        while i < len(p):
            c = p[i]
            if c == 0:
                break  # rest of the page is padding
            if c == 0x10 and i + 1 < len(p):
                out += b" " * max(0, p[i + 1] - 32)
                i += 2
                continue
            out += b"\n" if c == 0x0D else bytes([c])
            i += 1
    return bytes(out)


def pascal_dir(img):
    d = b"".join(block(img, b) for b in range(2, 6))
    if not (d[0] == 0 and d[1] == 0 and 1 <= d[6] <= 7):
        return None
    vol = d[7:7 + d[6]].decode("latin-1")
    nfiles = u16(d, 16)
    files = []
    for i in range(1, nfiles + 1):
        e = d[i * 26:(i + 1) * 26]
        first, nxt, kind = u16(e, 0), u16(e, 2), u16(e, 4) & 0x0F
        name = e[7:7 + e[6]].decode("latin-1")
        last, date = u16(e, 22), u16(e, 24)
        nblk = nxt - first
        size = (nblk - 1) * 512 + last if nblk else 0
        data = b"".join(block(img, b) for b in range(first, nxt))[:size]
        ymd = (1900 + (date >> 9), date & 15, (date >> 4) & 31) if date else None
        files.append(dict(name=name, kind=PASCAL_KINDS.get(kind, str(kind)), first=first, blocks=nblk, size=size,
                          date="%04d-%02d-%02d" % ymd if ymd else "", data=data))
    return "Apple Pascal", vol, files


def prodos_dir(img):
    b = block(img, 2)
    if b[4] >> 4 != 0xF:
        return None
    vol = b[5:5 + (b[4] & 15)].decode("latin-1")
    files = []

    def read_file(st, key, eof):
        if st == 1:
            data = block(img, key)
        elif st == 2:
            ix = block(img, key)
            data = b"".join(block(img, ix[i] | ix[256 + i] << 8) if ix[i] | ix[256 + i] else bytes(512)
                            for i in range(256))
        elif st == 3:
            mi = block(img, key)
            data = b""
            for j in range(128):
                k = mi[j] | mi[256 + j] << 8
                if k:
                    data += read_file(2, k, 1 << 17)
                else:
                    data += bytes(1 << 17)
        else:
            return b""
        return data[:eof]

    def walk(bn, path):
        first = True
        while bn:
            blk = block(img, bn)
            for i in range(13):
                if first and i == 0:
                    continue
                e = blk[4 + i * 39:4 + (i + 1) * 39]
                st = e[0] >> 4
                if st == 0:
                    continue
                name = path + e[1:1 + (e[0] & 15)].decode("latin-1")
                key, eof = u16(e, 17), e[21] | e[22] << 8 | e[23] << 16
                if st == 0xD:
                    walk(key, name + "/")
                    continue
                data = read_file(st, key, eof)
                files.append(dict(name=name, kind="%02X" % e[16], first=key, blocks=u16(e, 19), size=eof,
                                  date="", data=data))
            first = False
            bn = u16(blk, 2)

    walk(2, "")
    return "ProDOS", vol, files


def dos33_dir(img):
    vtoc = sector(img, 17, 0)
    if vtoc[3] != 3 or vtoc[0x34] != 35:
        return None
    files = []
    t, s = vtoc[1], vtoc[2]
    while t:
        c = sector(img, t, s)
        for i in range(7):
            e = c[0x0B + i * 35:0x0B + (i + 1) * 35]
            if e[0] in (0, 0xFF):
                continue
            name = bytes(x & 0x7F for x in e[3:33]).decode("latin-1").rstrip()
            data, tt, ts = b"", e[0], e[1]
            while tt:
                tsl = sector(img, tt, ts)
                for j in range(122):
                    dt, ds = tsl[0x0C + 2 * j], tsl[0x0D + 2 * j]
                    if dt:
                        data += sector(img, dt, ds)
                tt, ts = tsl[1], tsl[2]
            files.append(dict(name=name, kind="%02X" % (e[2] & 0x7F), first=e[0], blocks=u16(e, 33), size=len(data),
                              date="", data=data))
        t, s = c[1], c[2]
    return "DOS 3.3", "%d" % vtoc[6], files


def main():
    img = open(sys.argv[1], "rb").read()
    assert len(img) == 143360, "expected a 140 KB .dsk"
    for probe in (pascal_dir, prodos_dir, dos33_dir):
        r = probe(img)
        if r:
            break
    else:
        sys.exit("no known file system")
    fs, vol, files = r
    lines = ["%s volume %s, %d files" % (fs, vol, len(files)),
             "%-18s %-5s %6s %6s %7s  %s" % ("name", "kind", "block", "blocks", "bytes", "date")]
    for f in files:
        lines.append("%-18s %-5s %6d %6d %7d  %s" % (f["name"], f["kind"], f["first"], f["blocks"], f["size"], f["date"]))
    print("\n".join(lines))
    if len(sys.argv) > 2:
        out = sys.argv[2]
        os.makedirs(out, exist_ok=True)
        for f in files:
            safe = f["name"].replace("/", "_")
            with open(os.path.join(out, safe), "wb") as fh:
                fh.write(f["data"])
            if f["kind"] == "text":
                with open(os.path.join(out, safe + ".txt"), "wb") as fh:
                    fh.write(pascal_text(f["data"]))
        with open(os.path.join(out, "files.txt"), "w") as fh:
            fh.write("\n".join(lines) + "\n")


if __name__ == "__main__":
    main()
