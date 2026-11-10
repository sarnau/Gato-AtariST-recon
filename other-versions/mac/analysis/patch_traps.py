#!/usr/bin/env python3
"""Replace decoded Macintosh A-line traps with NOPs for decompiler flow.

The canonical binaries remain untouched. Ghidra's stock 68000 language does
not model classic Macintosh A-line traps, so it otherwise terminates a C
function at its first Toolbox call. The annotated assembly retains each trap
name; these derivative binaries exist only to recover the surrounding C flow.
"""

from pathlib import Path
import re


ROOT = Path(__file__).resolve().parent
LISTINGS = ROOT / "disassembly"
SEGMENTS = ROOT / "segments"
OUTPUT = ROOT / "segments-nop"
TRAP = re.compile(r"^([0-9a-f]{4})  [0-9a-f]+ .*; trap \$[0-9a-f]{4}$")


def main():
    OUTPUT.mkdir(exist_ok=True)
    total = 0
    for listing in sorted(LISTINGS.glob("CODE*.s")):
        segment = SEGMENTS / (listing.stem + ".bin")
        data = bytearray(segment.read_bytes())
        count = 0
        for line in listing.read_text().splitlines():
            match = TRAP.match(line)
            if match is None:
                continue
            offset = int(match.group(1), 16)
            data[offset:offset + 2] = b"\x4e\x71"  # 68000 NOP
            count += 1
        destination = OUTPUT / (listing.stem + "_nop.bin")
        destination.write_bytes(data)
        print("%s: %d traps" % (listing.stem, count))
        total += count
    print("Patched %d decoded traps" % total)


if __name__ == "__main__":
    main()
