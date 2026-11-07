#!/usr/bin/env python3
"""List the P-code of DP6, Gato's main program, compiled with "BASIC 64 V1.03".

Usage: python3 -I tools/c64_pcode.py DP6.prg [START END]

Static listing only. The runtime ($0801-$1D98) dispatches opcode n through the
word table at $0824 (n < $80) or $0924 (n >= $80); the interpreter keeps its
P-code pointer in $39/$3A. Operand sizes below come from the handlers: $0C3A
fetches one byte, $0C46 two. A JSR $1B11 in native code enters P-code; opcode
$9D leaves it (the following bytes are native 6502 code).

Names are what the handlers do, as far as read; '?' marks a guess.
"""
import sys

# opcode: (operand spec, name). spec: number of bytes, 'S' = length byte + text,
# 'F' = 5-byte float, 'ON' = count byte + count words
OPS = {
    0x00: (0, "fac->arg"), 0x01: (0, "rom $BFB4"), 0x02: (0, "rom $BC58"),
    0x03: (0, "sin?"), 0x04: (0, "cos?"), 0x05: (0, "rom $BFED"),
    0x06: (0, "fmul?"), 0x07: (0, "rnd"), 0x08: (0, "rom $BC39"),
    0x09: (0, "tan?"), 0x0A: (0, "sqr?"), 0x0B: (0, "atn"),
    0x0C: (0, "usr"), 0x0D: (0, "rom $AF7B"), 0x0E: (0, "rom $BCCC"),
    0x0F: (0, "clrchn"), 0x10: (0, "rom $A644"), 0x11: (0, "op $1BC5"),
    0x12: (2, "ld47 [w]"), 0x13: (2, "ld49 [w]"), 0x14: (2, "st47 [w]"),
    0x15: (0, "mov 47->49"), 0x16: (0, "int->fac"), 0x17: (0, "fop $09BE"),
    0x18: (2, "ldfac [w]"), 0x19: (2, "op $09D3"), 0x1A: (0, "push int"),
    0x1B: (0, "pop int 47"), 0x1C: (0, "pop int 49"), 0x1D: (0, "op $0A0F"),
    0x1E: (1, "ld47 #b"), 0x1F: (2, "ld47 #w"), 0x20: (1, "ld49 #b"),
    0x21: (2, "ld49 #w"), 0x22: (1, "ldfac #b"), 0x23: (2, "ldfac #w"),
    0x24: (1, "op #b $0A44"), 0x25: (2, "op #w $0A4B"),
    0x26: (2, "ldfac [w]"), 0x27: (2, "ldarg [w]"), 0x28: (2, "stfac [w]"),
    0x29: (0, "fac->int 47"), 0x2A: (0, "fac->int 49"), 0x2B: (0, "push fac"),
    0x2C: (0, "pop fac"), 0x2D: (0, "pop arg"), 0x2E: (2, "op $0B02 [w]"),
    0x2F: (2, "op $0B0B [w]"), 0x30: (0, "op $0B14"), 0x31: (0, "op $1BD2"),
    0x32: ("F", "ldfac #f"), 0x33: ("F", "ldarg #f"), 0x34: (2, "push str [w]"),
    0x35: (2, "op $0B95 [w]"), 0x36: (2, "st str [w]"), 0x37: ("S", "push str"),
    0x38: (1, "array $0C61"), 0x39: (1, "array $0C8D"), 0x3A: (1, "array $0CBE"),
    0x3B: (1, "array $0CE1"), 0x3C: (1, "array $0D19"), 0x3D: (1, "array $0D37"),
    0x3E: (1, "array $0D42"), 0x3F: (0, "add"), 0x40: (0, "mul"), 0x41: (0, "sub"),
    0x42: (0, "div"), 0x43: (0, "and"), 0x44: (0, "or"), 0x45: (0, "not"),
    0x46: (0, "neg"), 0x47: (0, "cmp <"), 0x48: (0, "cmp >"), 0x49: (0, "cmp >="),
    0x4A: (0, "cmp <="), 0x4B: (0, "cmp ="), 0x4C: (0, "cmp <>"),
    0x4D: (0, "fcmp"), 0x4E: (0, "fcmp"), 0x4F: (0, "fcmp"), 0x50: (0, "fcmp"),
    0x51: (0, "fcmp"), 0x52: (0, "fcmp"), 0x53: (0, "fadd"), 0x54: (0, "fmul"),
    0x55: (0, "fdiv"), 0x56: (0, "str op"), 0x57: (0, "str concat"),
    0x58: (0, "left$"), 0x59: (0, "right$"), 0x5A: (0, "mid$"), 0x5B: (0, "mid$ 3"),
    0x5C: (0, "scmp"), 0x5D: (0, "scmp"), 0x5E: (0, "scmp"), 0x5F: (0, "scmp"),
    0x60: (0, "scmp"), 0x61: (0, "scmp"), 0x62: (0, "asc"), 0x63: (0, "chr$"),
    0x64: (0, "fre"), 0x65: (0, "len"), 0x66: (0, "op $1BCC"), 0x67: (0, "peek"),
    0x68: (0, "pos"), 0x69: (0, "status"), 0x6A: (0, "str$"), 0x6B: (0, "val"),
    0x6C: (0, "op $12ED"), 0x6D: (0, "fsub"), 0x6E: (0, "op $1301"),
    0x6F: (0, "close"), 0x70: (0, "clr"), 0x71: (0, "output chan"), 0x72: (4, "gosub-local"),
    0x73: (0, "stop"), 0x74: (2, "for [w]"), 0x75: (2, "for int [w]"),
    0x76: (2, "for [w]"), 0x77: (0, "next"), 0x78: (2, "next [w]"),
    0x79: (0, "cmd/close?"), 0x7A: (0, "get"), 0x7B: (0, "op $15A5"),
    0x7C: ("S+2", "input prompt"), 0x7D: (0, "input chan"), 0x7E: (0, "input num"),
    0x7F: (0, "input$"), 0x80: (0, "input str"), 0x81: (0, "print fac"), 0x82: (0, "print num"),
    0x83: (0, "print str"), 0x84: (0, "print cr"), 0x85: (0, "tab("), 0x86: (0, "spc("),
    0x87: (0, "print ,"), 0x88: (2, "gosub"), 0x89: (0, "return"), 0x8A: (2, "goto"),
    0x8B: (2, "if-false goto"), 0x8C: (0, "load"), 0x8D: (0, "save"), 0x8E: (0, "open"),
    0x8F: ("ON", "on goto"), 0x90: ("ON", "on gosub"), 0x91: (0, "poke"),
    0x92: (0, "restore"), 0x93: (2, "op $1906"), 0x94: (0, "op $1951"),
    0x95: (0, "op $E107"), 0x96: (0, "op $1965"), 0x97: (0, "wait"),
    0x99: (1, "st int var"), 0x9A: (1, "st str var"), 0x9B: ("S", "basic"),
    0x9D: (0, "native"), 0x9F: (2, "op $1B67"), 0xA0: (0, "fpow"),
    0xA1: (1, "st fvar"), 0xA2: (0, "shl"), 0xA3: (0, "inc"), 0xA4: (0, "dec"),
    0xA5: (1, "ld47 v"), 0xA6: (1, "ld49 v"), 0xA7: (1, "st47 v"),
    0xA8: (2, "if-true goto"), 0xA9: (1, "op $1D0B"), 0xAA: (1, "op $1D26"),
    0xAB: (1, "op $1D33"),
}


def cbm_float(b):
    if b[0] == 0:
        return 0.0
    m = ((b[1] | 0x80) << 24) | (b[2] << 16) | (b[3] << 8) | b[4]
    v = m / 2.0 ** 32 * 2.0 ** (b[0] - 128)
    return -v if b[1] & 0x80 else v


def text(b):
    return "".join(chr(c) if 32 <= c < 0x60 else "{$%02x}" % c for c in b)


def listing(mem, base, start, end):
    a = start
    native = False
    out = []
    while a < end:
        o = a - base
        if native:
            if mem[o:o + 3] == b"\x20\x11\x1b":
                out.append((a, "jsr $1B11  ; enter P-code"))
                a += 3
                native = False
            else:
                out.append((a, ".native $%02X" % mem[o]))
                a += 1
            continue
        op = mem[o]
        spec, name = OPS.get(op, (0, "??"))
        n = 1
        arg = ""
        if spec == "S":
            ln = mem[o + 1]
            arg = '"%s"' % text(mem[o + 2:o + 2 + ln])
            n = 2 + ln
        elif spec == "S+2":
            ln = mem[o + 1]
            arg = '"%s" $%04X' % (text(mem[o + 2:o + 2 + ln]),
                                  mem[o + 2 + ln] | mem[o + 3 + ln] << 8)
            n = 4 + ln
        elif spec == "F":
            arg = repr(round(cbm_float(mem[o + 1:o + 6]), 6))
            n = 6
        elif spec == "ON":
            c = mem[o + 1]
            ws = [mem[o + 2 + 2 * i] | mem[o + 3 + 2 * i] << 8 for i in range(c)]
            arg = " ".join("$%04X" % x for x in ws)
            n = 2 + 2 * c
        elif spec == 1:
            arg = "$%02X (%d)" % (mem[o + 1], mem[o + 1])
            n = 2
        elif spec == 2:
            v = mem[o + 1] | mem[o + 2] << 8
            arg = "$%04X (%d)" % (v, v)
            n = 3
        elif spec == 4:
            arg = "$%04X $%04X" % (mem[o + 1] | mem[o + 2] << 8, mem[o + 3] | mem[o + 4] << 8)
            n = 5
        out.append((a, "%02X %-14s %s" % (op, name, arg)))
        if op == 0x9D:
            native = True
        a += n
    return out


def main():
    d = open(sys.argv[1], "rb").read()
    base, mem = d[0] | d[1] << 8, d[2:]
    start = int(sys.argv[2], 16) if len(sys.argv) > 2 else 0x1E47
    end = int(sys.argv[3], 16) if len(sys.argv) > 3 else base + len(mem)
    for a, t in listing(mem, base, start, end):
        print("%04X  %s" % (a, t))


if __name__ == "__main__":
    try:
        main()
    except BrokenPipeError:
        pass
