#!/usr/bin/env python3
"""A small 6502 disassembler (static only; nothing is executed).

Usage: python3 -I tools/c64_6502.py FILE.prg START [END]   (hex addresses)
As a module: disasm(mem, base, addr, count) -> list of (addr, bytes, text).
"""
import sys

OPS = {}
_T = """
00 BRK imp|01 ORA izx|05 ORA zp|06 ASL zp|08 PHP imp|09 ORA imm|0A ASL acc|0D ORA abs|0E ASL abs
10 BPL rel|11 ORA izy|15 ORA zpx|16 ASL zpx|18 CLC imp|19 ORA aby|1D ORA abx|1E ASL abx
20 JSR abs|21 AND izx|24 BIT zp|25 AND zp|26 ROL zp|28 PLP imp|29 AND imm|2A ROL acc|2C BIT abs|2D AND abs|2E ROL abs
30 BMI rel|31 AND izy|35 AND zpx|36 ROL zpx|38 SEC imp|39 AND aby|3D AND abx|3E ROL abx
40 RTI imp|41 EOR izx|45 EOR zp|46 LSR zp|48 PHA imp|49 EOR imm|4A LSR acc|4C JMP abs|4D EOR abs|4E LSR abs
50 BVC rel|51 EOR izy|55 EOR zpx|56 LSR zpx|58 CLI imp|59 EOR aby|5D EOR abx|5E LSR abx
60 RTS imp|61 ADC izx|65 ADC zp|66 ROR zp|68 PLA imp|69 ADC imm|6A ROR acc|6C JMP ind|6D ADC abs|6E ROR abs
70 BVS rel|71 ADC izy|75 ADC zpx|76 ROR zpx|78 SEI imp|79 ADC aby|7D ADC abx|7E ROR abx
81 STA izx|84 STY zp|85 STA zp|86 STX zp|88 DEY imp|8A TXA imp|8C STY abs|8D STA abs|8E STX abs
90 BCC rel|91 STA izy|94 STY zpx|95 STA zpx|96 STX zpy|98 TYA imp|99 STA aby|9A TXS imp|9D STA abx
A0 LDY imm|A1 LDA izx|A2 LDX imm|A4 LDY zp|A5 LDA zp|A6 LDX zp|A8 TAY imp|A9 LDA imm|AA TAX imp|AC LDY abs|AD LDA abs|AE LDX abs
B0 BCS rel|B1 LDA izy|B4 LDY zpx|B5 LDA zpx|B6 LDX zpy|B8 CLV imp|B9 LDA aby|BA TSX imp|BC LDY abx|BD LDA abx|BE LDX aby
C0 CPY imm|C1 CMP izx|C4 CPY zp|C5 CMP zp|C6 DEC zp|C8 INY imp|C9 CMP imm|CA DEX imp|CC CPY abs|CD CMP abs|CE DEC abs
D0 BNE rel|D1 CMP izy|D5 CMP zpx|D6 DEC zpx|D8 CLD imp|D9 CMP aby|DD CMP abx|DE DEC abx
E0 CPX imm|E1 SBC izx|E4 CPX zp|E5 SBC zp|E6 INC zp|E8 INX imp|E9 SBC imm|EA NOP imp|EC CPX abs|ED SBC abs|EE INC abs
F0 BEQ rel|F1 SBC izy|F5 SBC zpx|F6 INC zpx|F8 SED imp|F9 SBC aby|FD SBC abx|FE INC abx
"""
for _e in _T.replace("\n", "|").split("|"):
    if _e.strip():
        _o, _m, _a = _e.split()
        OPS[int(_o, 16)] = (_m, _a)
LEN = {"imp": 1, "acc": 1, "imm": 2, "zp": 2, "zpx": 2, "zpy": 2, "izx": 2,
       "izy": 2, "rel": 2, "abs": 3, "abx": 3, "aby": 3, "ind": 3}
FMT = {"imp": "", "acc": "A", "imm": "#$%02X", "zp": "$%02X", "zpx": "$%02X,X",
       "zpy": "$%02X,Y", "izx": "($%02X,X)", "izy": "($%02X),Y", "rel": "$%04X",
       "abs": "$%04X", "abx": "$%04X,X", "aby": "$%04X,Y", "ind": "($%04X)"}


def one(mem, base, a):
    o = a - base
    if o < 0 or o >= len(mem):
        return None
    op = mem[o]
    if op not in OPS:
        return (a, bytes([op]), ".byte $%02X" % op, 1)
    m, mode = OPS[op]
    n = LEN[mode]
    b = mem[o:o + n]
    if len(b) < n:
        return (a, b, ".byte ...", len(b))
    if n == 1:
        arg = FMT[mode]
    elif mode == "rel":
        off = b[1] - 256 if b[1] > 127 else b[1]
        arg = FMT[mode] % ((a + 2 + off) & 0xFFFF)
    elif n == 2:
        arg = FMT[mode] % b[1]
    else:
        arg = FMT[mode] % (b[1] | b[2] << 8)
    return (a, b, (m + " " + arg).strip(), n)


def disasm(mem, base, addr, count=None, end=None):
    out = []
    a = addr
    while (count is None or len(out) < count) and (end is None or a < end):
        r = one(mem, base, a)
        if r is None:
            break
        out.append(r[:3])
        a += r[3]
    return out


def main():
    d = open(sys.argv[1], "rb").read()
    base, mem = d[0] | d[1] << 8, d[2:]
    s = int(sys.argv[2], 16)
    e = int(sys.argv[3], 16) if len(sys.argv) > 3 else base + len(mem)
    for a, b, t in disasm(mem, base, s, end=e):
        print("%04X  %-9s %s" % (a, b.hex(" "), t))


if __name__ == "__main__":
    try:
        main()
    except BrokenPipeError:
        pass
