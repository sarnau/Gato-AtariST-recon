#!/usr/bin/env python3
"""Detokenise a Commodore BASIC V2 program (C64 PRG file, load address kept).

Usage: python3 -I tools/c64_basic.py FILE.prg [...]

Reads the files as data only. Characters outside printable ASCII are shown as
{$xx}; PETSCII control codes get their usual names ({clr}, {rvs on} ...).
"""
import sys

TOKENS = ["END", "FOR", "NEXT", "DATA", "INPUT#", "INPUT", "DIM", "READ",
          "LET", "GOTO", "RUN", "IF", "RESTORE", "GOSUB", "RETURN", "REM",
          "STOP", "ON", "WAIT", "LOAD", "SAVE", "VERIFY", "DEF", "POKE",
          "PRINT#", "PRINT", "CONT", "LIST", "CLR", "CMD", "SYS", "OPEN",
          "CLOSE", "GET", "NEW", "TAB(", "TO", "FN", "SPC(", "THEN", "NOT",
          "STEP", "+", "-", "*", "/", "^", "AND", "OR", ">", "=", "<", "SGN",
          "INT", "ABS", "USR", "FRE", "POS", "SQR", "RND", "LOG", "EXP", "COS",
          "SIN", "TAN", "ATN", "PEEK", "LEN", "STR$", "VAL", "ASC", "CHR$",
          "LEFT$", "RIGHT$", "MID$", "GO"]          # 0x80 .. 0xCB

CTRL = {0x05: "wht", 0x0d: "cr", 0x0e: "lower", 0x11: "down", 0x12: "rvs on",
        0x13: "home", 0x14: "del", 0x1c: "red", 0x1d: "right", 0x1e: "grn",
        0x1f: "blu", 0x81: "orng", 0x8e: "upper", 0x90: "blk", 0x91: "up",
        0x92: "rvs off", 0x93: "clr", 0x95: "brn", 0x96: "lred", 0x97: "gry1",
        0x98: "gry2", 0x99: "lgrn", 0x9a: "lblu", 0x9b: "gry3", 0x9c: "pur",
        0x9d: "left", 0x9e: "yel", 0x9f: "cyn", 0xa0: "shift space"}


def ch(b):
    if 0x20 <= b < 0x60 and b != 0x5c:
        return chr(b)
    if b == 0x5c:
        return "{pound}"
    if b in CTRL:
        return "{%s}" % CTRL[b]
    if 0xc1 <= b <= 0xda:          # shifted letters: graphics/upper-case
        return "{S%s}" % chr(b - 0x80)
    return "{$%02x}" % b


def detokenise(data, base=None):
    load = data[0] | data[1] << 8
    mem = data[2:]
    if base is None:
        base = load
    out = []
    p = 0
    while p + 4 <= len(mem):
        link = mem[p] | mem[p + 1] << 8
        if link == 0:
            break
        num = mem[p + 2] | mem[p + 3] << 8
        q = p + 4
        s = []
        quote = rem = data_ = False
        while q < len(mem) and mem[q] != 0:
            b = mem[q]
            if b == 0x22:
                quote = not quote
                s.append('"')
            elif quote or rem:
                s.append(ch(b))
            elif 0x80 <= b <= 0xcb:
                t = TOKENS[b - 0x80]
                s.append(t)
                if t == "REM":
                    rem = True
            elif b == 0xff:
                s.append("{pi}")
            elif b >= 0xcc:            # not V2: an extension's token
                s.append("{tok $%02x}" % b)
            else:
                s.append(ch(b))
            q += 1
        out.append("%d %s" % (num, "".join(s)))
        nxt = link - base
        if nxt <= p or nxt > len(mem):
            out.append("; link $%04x out of range, stop" % link)
            break
        p = nxt
    end = load + p + 2
    return out, load, end


def main():
    for fn in sys.argv[1:]:
        data = open(fn, "rb").read()
        lines, load, end = detokenise(data)
        print("; %s  load $%04x  program end $%04x  file end $%04x" %
              (fn, load, end, load + len(data) - 2))
        print("\n".join(lines))
        print()


if __name__ == "__main__":
    main()
