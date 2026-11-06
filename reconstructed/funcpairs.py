#!/usr/bin/env python3
"""Pair the original's game functions with the rebuild's, by name, with their sizes.

The original's functions are the ones in src/**/*.c, found by their "Ghidra
address" comments; each runs up to the next function in raw/manifest.json.
The rebuild's come from the TEXT section of lc304/GATO.MAP: every symbol in the
game and toolbox modules, running up to the next symbol or the module's end. Library code (Lattice's start-up, CLIB and
GEMLIB in the rebuild) is left out on both sides.

    python3 reconstructed/funcpairs.py            # the 25 largest size differences
    python3 reconstructed/funcpairs.py --all      # every pair
    python3 reconstructed/funcpairs.py --calls    # which game functions each pair calls (needs capstone)

--calls disassembles both sides and compares the game functions each one calls
(library calls are left out, since the two C libraries differ). A pair that
calls other functions, or the same ones a different number of times, is listed
with the difference; a pair whose calls only sit in another order is counted,
since the two compilers lay out branches, switch cases and loops differently.
"""

from __future__ import annotations

import argparse
import json
import re
from pathlib import Path

HERE = Path(__file__).resolve().parent
GAME_MODULES = {"GAME00", "GAME01", "GAME02", "GAME03", "GAME04", "GAME05", "TOOLBOX"}


def original_functions() -> dict[str, tuple[int, int]]:
    """NAME -> (address, size) in the original, for every function in src/**/*.c.

    Each function in the sources follows a "Ghidra address" comment; its size in
    the original runs up to the next function in Ghidra's manifest."""
    starts = sorted(int(r["address"], 16) for r in json.loads((HERE / "raw" / "manifest.json").read_text()))
    following = dict(zip(starts, starts[1:]))
    out = {}
    for path in sorted((HERE / "src").rglob("*.c")):
        lines = path.read_text().splitlines()
        for i, line in enumerate(lines):
            m = re.match(r"/\* Ghidra address 0x([0-9a-fA-F]+):", line)
            if not m:
                continue
            for decl in lines[i + 1:i + 30]:
                d = re.match(r"^[A-Za-z_][\w \t\*]*?\b(\w+)\s*\(", decl)
                if d and not decl.startswith(("/*", " ")):
                    a = int(m.group(1), 16)
                    out[d.group(1).upper()[:31]] = (a, following[a] - a)
                    break
    return out


def rebuilt_functions() -> dict[str, tuple[int, int]]:
    """NAME -> (text offset, size) in the rebuild."""
    text = (HERE / "lc304" / "GATO.MAP").read_text(errors="replace")
    text = text[text.index("SECTION   00000000"):]
    out, module, end, syms = {}, None, 0, []

    def flush():
        if module in GAME_MODULES:
            for (a, n), nxt in zip(syms, syms[1:] + [(end, None)]):
                out[n] = (a, nxt[0] - a)

    for line in text.splitlines():
        m = re.match(r"^          ([0-9A-F]{8})  ([0-9A-F]{8})  (\S*)", line)
        if m:
            flush()
            module, end, syms = m.group(3), int(m.group(2), 16), []
            continue
        m = re.match(r"^                    ([0-9A-F]{8})    (\S+)", line)
        if m:
            syms.append((int(m.group(1), 16), m.group(2)))
        elif line.startswith("SECTION") and syms:
            break
    flush()
    return out


def pairs() -> list[dict]:
    orig, rebuilt = original_functions(), rebuilt_functions()
    rows = []
    for name, (oa, osz) in orig.items():
        r = rebuilt.get(name)
        if r:
            rows.append(dict(name=name, orig_addr=oa, orig_size=osz, offset=r[0], size=r[1]))
    return sorted(rows, key=lambda r: r["offset"])


def called(code: bytes, start: int, size: int, names: dict[int, str]) -> list[str]:
    """The game functions called (jsr/bsr) in code[start:start+size], in the order of the code."""
    import capstone
    md = capstone.Cs(capstone.CS_ARCH_M68K, capstone.CS_MODE_BIG_ENDIAN | capstone.CS_MODE_M68K_000)
    out = []
    for ins in md.disasm(code[start:start + size], start):
        if ins.mnemonic.startswith(("jsr", "bsr")):
            m = re.search(r"\$([0-9a-f]+)", ins.op_str)
            if m and int(m.group(1), 16) in names:
                out.append(names[int(m.group(1), 16)])
    return out


# Pairs whose calls come in another order, checked one by one against src/: in
# each, every difference is in how the two compilers lay out branches. The
# original's compiler puts an else arm before its then arm (flash_button,
# draw_tube_button, draw_sky, morse_char, save_load_dialog ...), orders switch
# cases differently (handle_event, handle_game_key, handle_menu_command) and
# places loop exits elsewhere (ask_date, show_text_page, mission_tick); the
# straight-line code between branches calls in the same order. A reordered
# pair missing here is listed by name, to be checked the same way.
REORDER_CHECKED = {
    "SUB_POWER", "SUB_DEPTH", "DRAW_TUBE_PANEL", "FLASH_BUTTON", "HANDLE_EVENT", "SHIP_DETECT_SUB",
    "SHIP_MOVE", "RESOLVE_SHIP_CONTACTS", "DRAW_VIEW_BACKGROUND", "DRAW_TUBE_BUTTON", "DRAW_SKY",
    "MISSION_TICK", "SHOW_TEXT_PAGE", "ASK_DATE", "SAVE_LOAD_DIALOG", "LOAD_GAME",
    "HANDLE_TORPEDO_PANEL_CLICK", "HANDLE_PERISCOPE_CONTROL_CLICK", "HANDLE_GAME_KEY",
    "HANDLE_MENU_COMMAND", "START_MISSION", "MORSE_CHAR",
}


def compare_calls(rows: list[dict]) -> None:
    from collections import Counter
    root = HERE.parent
    orig = (root / "extracted" / "GATO" / "GATO.PRG").read_bytes()[0x1C:]      # text based at 0x10000
    rebuilt = (root / "reconstructed" / "lc304" / "GATO.PRG").read_bytes()[0x1C:]
    onames = {r["orig_addr"] - 0x10000: r["name"] for r in rows}
    rnames = {r["offset"]: r["name"] for r in rows}
    same, reordered, checked = 0, 0, 0
    for r in sorted(rows, key=lambda x: x["orig_addr"]):
        a = called(orig, r["orig_addr"] - 0x10000, r["orig_size"], onames)
        b = called(rebuilt, r["offset"], r["size"], rnames)
        if a == b:
            same += 1
        elif Counter(a) == Counter(b):
            reordered += 1
            checked += r["name"] in REORDER_CHECKED
            if r["name"] not in REORDER_CHECKED:
                print("%-28s same calls in another order, not checked yet" % r["name"])
        else:
            extra_o, extra_r = Counter(a) - Counter(b), Counter(b) - Counter(a)
            print("%-28s original also calls %s; rebuild also calls %s"
                  % (r["name"], dict(extra_o) or "nothing", dict(extra_r) or "nothing"))
    print("%d pairs make the same calls in the same order, %d the same calls in another order"
          " (%d of them checked: branch layout)" % (same, reordered, checked))


def main() -> None:
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("--all", action="store_true")
    p.add_argument("--calls", action="store_true")
    args = p.parse_args()
    rows = pairs()
    if args.calls:
        compare_calls(rows)
        return
    o, r = sum(x["orig_size"] for x in rows), sum(x["size"] for x in rows)
    print("%d functions paired: original %d bytes, rebuild %d bytes" % (len(rows), o, r))
    same = sum(x["orig_size"] == x["size"] for x in rows)
    smaller = sum(x["size"] < x["orig_size"] for x in rows)
    print("same size %d, smaller in the rebuild %d, larger %d" % (same, smaller, len(rows) - same - smaller))
    rows.sort(key=lambda x: -abs(x["size"] - x["orig_size"]))
    print("%-28s %8s %6s %6s %6s" % ("function", "original", "size", "rebuilt", "diff"))
    for x in rows if args.all else rows[:25]:
        print("%-28s %08x %6d %6d %+6d" % (x["name"], x["orig_addr"], x["orig_size"], x["size"],
                                          x["size"] - x["orig_size"]))


if __name__ == "__main__":
    main()
