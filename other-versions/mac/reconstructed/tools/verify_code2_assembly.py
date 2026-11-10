#!/usr/bin/env python3
"""Assemble the recovered CODE 2 source and require a byte-exact match."""

from pathlib import Path
import shutil
import subprocess


ROOT = Path(__file__).resolve().parents[1]
SOURCE = ROOT / "src" / "mac" / "copy_protection.s"
ORIGINAL = ROOT.parent / "analysis" / "segments" / "CODE2.bin"
OUTPUT = ROOT / "tests" / "build" / "CODE2.rebuilt.bin"


def main():
    assembler = shutil.which("vasmm68k_mot")
    if assembler is None:
        raise SystemExit("vasmm68k_mot is required to verify CODE 2")
    OUTPUT.parent.mkdir(parents=True, exist_ok=True)
    subprocess.run(
        [assembler, "-quiet", "-no-opt", "-Fbin", "-m68000", "-o",
         str(OUTPUT), str(SOURCE)],
        check=True,
    )
    rebuilt = OUTPUT.read_bytes()
    original = ORIGINAL.read_bytes()
    if rebuilt != original:
        difference = next(
            (index for index, pair in enumerate(zip(rebuilt, original))
             if pair[0] != pair[1]),
            min(len(rebuilt), len(original)),
        )
        raise AssertionError(
            "CODE 2 differs at offset 0x%04x (rebuilt %d bytes, original %d bytes)"
            % (difference, len(rebuilt), len(original))
        )
    print("CODE 2 assembly matches all %d original bytes" % len(original))


if __name__ == "__main__":
    main()
