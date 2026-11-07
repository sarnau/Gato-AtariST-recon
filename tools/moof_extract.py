#!/usr/bin/env python3
"""Turn an Applesauce MOOF image of a 400K Macintosh GCR floppy into a disk image, and list or extract the files of
its MFS file system.

    python3 tools/moof_extract.py IMAGE.moof OUTDIR

Writes OUTDIR/disk.img (800 blocks of 512 bytes, in block order) and, for every file, OUTDIR/<name>.data and
OUTDIR/<name>.rsrc with its forks, plus OUTDIR/files.txt with type, creator and fork sizes.

MOOF (Applesauce): an 8-byte signature and a CRC, then chunks: INFO, TMAP (track and side -> TRKS entry), TRKS
(160 entries of start block, block count, bit count; the bit streams in 512-byte blocks of the file, most
significant bit first). A 400K disk has 80 tracks on one side, 12 sectors on tracks 0-15, then 11, 10, 9 and 8
sectors per 16 tracks. Each sector is an address field (D5 AA 96) and a data field (D5 AA AD) of 699 GCR nibbles
holding 12 tag bytes and 512 data bytes with the Sony driver's three-byte rolling checksum.
"""
import os
import struct
import sys

GCR = [0x96, 0x97, 0x9A, 0x9B, 0x9D, 0x9E, 0x9F, 0xA6, 0xA7, 0xAB, 0xAC, 0xAD, 0xAE, 0xAF, 0xB2, 0xB3,
       0xB4, 0xB5, 0xB6, 0xB7, 0xB9, 0xBA, 0xBB, 0xBC, 0xBD, 0xBE, 0xBF, 0xCB, 0xCD, 0xCE, 0xCF, 0xD3,
       0xD6, 0xD7, 0xD9, 0xDA, 0xDB, 0xDC, 0xDD, 0xDE, 0xDF, 0xE5, 0xE6, 0xE7, 0xE9, 0xEA, 0xEB, 0xEC,
       0xED, 0xEE, 0xEF, 0xF2, 0xF3, 0xF4, 0xF5, 0xF6, 0xF7, 0xF9, 0xFA, 0xFB, 0xFC, 0xFD, 0xFE, 0xFF]
UNGCR = {b: i for i, b in enumerate(GCR)}


def sectors_per_track(track):
    return 12 - track // 16


def chunks(d):
    assert d[:8] == b"MOOF\xff\n\r\n", "not a MOOF file"
    o, out = 12, {}
    while o + 8 <= len(d):
        cid, n = d[o:o + 4], struct.unpack("<I", d[o + 4:o + 8])[0]
        out[cid.decode()] = (o + 8, d[o + 8:o + 8 + n])
        o += 8 + n
    return out


def nibbles(d, start_block, bit_count):
    """The track's bit stream as disk bytes (a byte is complete when its top bit is set), read twice round
    so that a sector across the index is whole."""
    data = d[start_block * 512:]
    out, cur = [], 0
    for k in range(bit_count * 2):
        i = k % bit_count
        bit = (data[i >> 3] >> (7 - (i & 7))) & 1
        cur = (cur << 1) | bit
        if cur & 0x80:
            out.append(cur)
            cur = 0
    return bytes(out)


def decode_data(vals):
    """699 six-bit values (after the sector number) -> 524 bytes, checking the three checksum bytes."""
    b1, b2, b3 = [], [], []
    p = 0
    for i in range(175):
        w4, w1, w2 = vals[p], vals[p + 1], vals[p + 2]
        p += 3
        w3 = 0
        if i != 174:
            w3 = vals[p]
            p += 1
        b1.append((w1 & 0x3F) | ((w4 << 2) & 0xC0))
        b2.append((w2 & 0x3F) | ((w4 << 4) & 0xC0))
        b3.append((w3 & 0x3F) | ((w4 << 6) & 0xC0))
    out = bytearray()
    c1 = c2 = c3 = 0
    count = 0
    while True:
        c1 = (c1 & 0xFF) << 1
        if c1 & 0x100:
            c1 += 1
        val = (b1[count] ^ c1) & 0xFF
        c3 += val
        if c1 & 0x100:
            c3 += 1
            c1 &= 0xFF
        out.append(val)
        val = (b2[count] ^ c3) & 0xFF
        c2 += val
        if c3 > 0xFF:
            c2 += 1
            c3 &= 0xFF
        out.append(val)
        if len(out) == 524:
            break
        val = (b3[count] ^ c2) & 0xFF
        c1 += val
        if c2 > 0xFF:
            c1 += 1
            c2 &= 0xFF
        out.append(val)
        count += 1
    # the checksum: four more values after the 699, c4 (the top two bits of c1, c2 and c3) first
    c4 = ((c1 & 0xC0) >> 6) | ((c2 & 0xC0) >> 4) | ((c3 & 0xC0) >> 2)
    ok = tuple(vals[699:703]) == (c4 & 0x3F, c3 & 0x3F, c2 & 0x3F, c1 & 0x3F)
    return bytes(out), ok


def read_track(nib, track):
    """Sector number -> 524 bytes, for the sectors of this track whose checksum is right."""
    found = {}
    i = 0
    while True:
        i = nib.find(b"\xD5\xAA\x96", i)
        if i < 0 or i + 3 + 5 > len(nib):
            break
        try:
            t, s, side, fmt, chk = (UNGCR[x] for x in nib[i + 3:i + 8])
        except KeyError:
            i += 3
            continue
        if (t ^ s ^ side ^ fmt) != chk or (t | ((side & 1) << 6)) != track:
            i += 3
            continue
        j = nib.find(b"\xD5\xAA\xAD", i + 8, i + 8 + 64)
        if j < 0 or j + 4 + 703 > len(nib):
            i += 3
            continue
        try:
            vals = [UNGCR[x] for x in nib[j + 3:j + 4 + 703]]
        except KeyError:
            i += 3
            continue
        if vals[0] == s and s not in found:
            data, ok = decode_data(vals[1:])
            if ok:
                found[s] = data
        i = j + 4
    return found


def disk_image(d):
    ch = chunks(d)
    tmap = ch["TMAP"][1]
    trks = ch["TRKS"][1]
    blocks, tags, bad = [], [], []
    for track in range(80):
        idx = tmap[track * 2]
        n = sectors_per_track(track)
        if idx == 0xFF:
            bad.append((track, "no track"))
            sectors = {}
        else:
            start, count, bits = struct.unpack("<HHI", trks[idx * 8:idx * 8 + 8])
            sectors = read_track(nibbles(d, start, bits), track)
        for s in range(n):
            if s in sectors:
                tags.append(sectors[s][:12])
                blocks.append(sectors[s][12:])
            else:
                bad.append((track, s))
                tags.append(bytes(12))
                blocks.append(bytes(512))
    return b"".join(blocks), bad


def mfs_files(img):
    """The MFS volume: (volume name, [(name, type, creator, flags, data, rsrc)])."""
    mdb = img[1024:1024 + 64]
    sig, crdate, lsbkup, attrs, nfiles, dirst, blen, nmalblks, alblksiz, clpsiz, alblst, nxtfnum, freeabs = \
        struct.unpack(">HIIHHHHHIIHIH", mdb[:36])
    assert sig == 0xD2D7, "not an MFS volume (signature %04x)" % sig
    vname = mdb[37:37 + mdb[36]].decode("mac_roman")
    # the block map follows the MDB: 12-bit entries, one per allocation block from 2
    bm = img[1024 + 64:1024 + 64 + (nmalblks * 12 + 7) // 8]

    def nxt(b):
        k = (b - 2) * 12
        v = (bm[k // 8] << 8) | bm[k // 8 + 1]
        return (v >> 4) & 0xFFF if k % 8 == 0 else v & 0xFFF

    def fork(start, length):
        out = bytearray()
        b = start
        while b not in (0, 1) and len(out) < length:
            off = alblst * 512 + (b - 2) * alblksiz
            out += img[off:off + alblksiz]
            b = nxt(b)
        return bytes(out[:length])

    files = []
    p = dirst * 512
    end = (dirst + blen) * 512
    while p < end:
        blk_end = (p // 512 + 1) * 512
        while p + 51 <= blk_end:
            flags = img[p]
            if not flags & 0x80:
                break
            typ, creator = img[p + 2:p + 6], img[p + 6:p + 10]
            fl_stblk, fl_lglen, _, fl_rstblk, fl_rlglen = struct.unpack(">HIIHI", img[p + 22:p + 38])
            nlen = img[p + 50]
            name = img[p + 51:p + 51 + nlen].decode("mac_roman")
            files.append((name, typ.decode("mac_roman"), creator.decode("mac_roman"), flags,
                          fork(fl_stblk, fl_lglen), fork(fl_rstblk, fl_rlglen)))
            p += 51 + nlen
            p += p & 1
        p = blk_end
    return vname, files


def main(src, dst):
    d = open(src, "rb").read()
    img, bad = disk_image(d)
    os.makedirs(dst, exist_ok=True)
    open(os.path.join(dst, "disk.img"), "wb").write(img)
    print("blocks %d, unreadable sectors: %s" % (len(img) // 512, bad or "none"))
    vname, files = mfs_files(img)
    lines = ["volume %r, %d files" % (vname, len(files))]
    for name, typ, creator, flags, data, rsrc in files:
        safe = name.replace("/", ":")
        if data:
            open(os.path.join(dst, safe + ".data"), "wb").write(data)
        if rsrc:
            open(os.path.join(dst, safe + ".rsrc"), "wb").write(rsrc)
        lines.append("%-24s %s %s data %7d rsrc %7d" % (name, typ, creator, len(data), len(rsrc)))
    open(os.path.join(dst, "files.txt"), "w").write("\n".join(lines) + "\n")
    print("\n".join(lines))


if __name__ == "__main__":
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    main(sys.argv[1], sys.argv[2])
