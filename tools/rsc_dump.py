#!/usr/bin/env python3
"""List the object trees of a GEM resource file (.RSC), with object index,
type, flags and text, so dialog items can be matched to the code using them.

    python3 tools/rsc_dump.py extracted/GATO/GATORSC.RSC
"""
import struct
import sys

TYPES = {20: "BOX", 21: "TEXT", 22: "BOXTEXT", 23: "IMAGE", 24: "PROGDEF", 25: "IBOX",
         26: "BUTTON", 27: "BOXCHAR", 28: "STRING", 29: "FTEXT", 30: "FBOXTEXT",
         31: "ICON", 32: "TITLE"}
FLAGS = ["SELECTABLE", "DEFAULT", "EXIT", "EDITABLE", "RBUTTON", "LASTOB", "TOUCHEXIT", "HIDETREE"]
STATES = ["SELECTED", "CROSSED", "CHECKED", "DISABLED", "OUTLINED", "SHADOWED"]


def cstr(d, off):
    end = d.index(b"\0", off)
    return d[off:end].decode("latin-1")


def main(path):
    d = open(path, "rb").read()
    h = struct.unpack(">18H", d[:36])
    obj, ted, trindex, ntree = h[1], h[2], h[9], h[11]
    print("version %d, %d objects, %d trees, %d tedinfos, %d free strings, size %d"
          % (h[0], h[10], ntree, h[12], h[15], h[17]))
    roots = struct.unpack(">%dI" % ntree, d[trindex:trindex + 4 * ntree])
    for t, root in enumerate(roots):
        print("\ntree %d" % t)
        i = 0
        while True:
            o = root + 24 * i
            nxt, head, tail, typ, flags, state, spec, x, y, w, hh = struct.unpack(">hhhHHHIhhhh", d[o:o + 24])
            kind = TYPES.get(typ & 0xFF, str(typ))
            text = ""
            if kind in ("STRING", "BUTTON", "TITLE"):
                text = cstr(d, spec)
            elif kind in ("TEXT", "BOXTEXT", "FTEXT", "FBOXTEXT"):
                text = cstr(d, struct.unpack(">I", d[spec:spec + 4])[0])
            fl = ",".join(n for b, n in enumerate(FLAGS) if flags & (1 << b) and n != "LASTOB")
            st = ",".join(n for b, n in enumerate(STATES) if state & (1 << b))
            print("  %3d %-8s %-28s %s %s" % (i, kind, repr(text) if text else "", fl, st))
            if flags & 0x20:
                break
            i += 1


if __name__ == "__main__":
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    main(sys.argv[1])
