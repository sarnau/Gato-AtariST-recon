#!/usr/bin/env python3
"""Add up the per-case coverage files of the lock-step suite.

    COVERAGE=1 sh reconstructed/lc304/difftest/suite.sh > reconstructed/lc304/difftest/suite.log
    python3 reconstructed/coverage_report.py > reconstructed/lc304/difftest/coverage.txt

Each lc304/difftest/coverage/CASE.txt lists the rebuild's functions that ran in
that case. This prints the functions no case ran, with their size in the
original, then how many cases ran each of the others.
"""

from __future__ import annotations

from pathlib import Path

from funcpairs import pairs, rebuilt_functions

HERE = Path(__file__).resolve().parent
DIR = HERE / "lc304" / "difftest" / "coverage"


def main() -> None:
    cases = {p.stem: set(p.read_text().split()) for p in sorted(DIR.glob("*.txt"))}
    if not cases:
        raise SystemExit("no coverage files in %s" % DIR)
    funcs = rebuilt_functions()
    orig = {r["name"]: r for r in pairs()}
    hits = {n: sum(n in c for c in cases.values()) for n in funcs}
    ran = [n for n in funcs if hits[n]]
    size = lambda n: funcs[n][1]
    print("%d cases. %d of %d functions ran (%d of %d bytes of the rebuild's game code)."
          % (len(cases), len(ran), len(funcs), sum(map(size, ran)), sum(map(size, funcs))))
    print()
    print("Never ran, largest first (name, original address, size in the original / the rebuild):")
    for n in sorted((n for n in funcs if not hits[n]), key=lambda n: -size(n)):
        o = orig.get(n)
        print("  %-32s %s %5s / %5d" % (n, "%08x" % o["orig_addr"] if o else "        ",
                                       o["orig_size"] if o else "", size(n)))
    print()
    print("Ran, by number of cases:")
    for n in sorted(ran, key=lambda n: (hits[n], n)):
        print("  %-32s %2d" % (n, hits[n]))


if __name__ == "__main__":
    main()
