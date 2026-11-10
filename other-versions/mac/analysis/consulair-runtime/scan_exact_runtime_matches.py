#!/usr/bin/env python3
"""Find byte-identical Gato functions in the preserved Consulair distribution.

This deliberately searches only the independently extracted ``consulair/files``
tree.  It does not use source-name similarity and it excludes functions shorter
than eight bytes unless a caller explicitly lowers MIN_BYTES.
"""

from __future__ import annotations

import json
import re
from pathlib import Path


MAC_DIR = Path(__file__).resolve().parents[2]
ANALYSIS_DIR = MAC_DIR / "analysis" / "macintosh-current"
SEGMENT_DIR = MAC_DIR / "analysis" / "segments"
CONSULAIR_DIR = MAC_DIR / "consulair" / "files"
MIN_BYTES = 8

# Official exported names established by the corresponding source modules.
# The JSON exports are normally already synchronized, but this makes the
# independent scanner stable when run before a fresh Ghidra export.
OFFICIAL_NAMES = {
    (1, 0x002E): "__GetGlobals",
    (1, 0x0112): "CatchSignal",
    (1, 0x0122): "Signal",
    (1, 0x0138): "LMULS",
    (1, 0x015E): "LMULU",
    (1, 0x0178): "LDIVS",
    (1, 0x01A0): "LDIVU",
    (1, 0x01EE): "CtoPStr",
    (1, 0x020A): "PtoCStr",
    (1, 0x0222): "pbCall",
    (1, 0x5F48): "_SWAP",
}


def code_number(path: Path) -> int:
    match = re.fullmatch(r"CODE(\d+)\.json", path.name)
    if not match:
        raise ValueError(path)
    return int(match.group(1))


def main() -> None:
    corpus = []
    for path in sorted(CONSULAIR_DIR.rglob("*")):
        if path.is_file():
            corpus.append((path, path.read_bytes()))

    matches = []
    for json_path in sorted(ANALYSIS_DIR.glob("CODE*.json")):
        number = code_number(json_path)
        if number in (0, 255):
            continue
        segment_path = SEGMENT_DIR / f"CODE{number}.bin"
        if not segment_path.exists():
            continue
        segment = segment_path.read_bytes()
        program = json.loads(json_path.read_text())
        base = number << 16
        for function in program["functions"]:
            size = function.get("size") or 0
            offset = int(function["address"], 16) - base
            if size < MIN_BYTES or offset < 0 or offset + size > len(segment):
                continue
            body = segment[offset : offset + size]
            for source_path, source in corpus:
                start = 0
                while True:
                    found = source.find(body, start)
                    if found < 0:
                        break
                    matches.append(
                        {
                            "program": f"CODE{number}",
                            "address": function["address"],
                            "name": OFFICIAL_NAMES.get(
                                (number, offset), function["name"]
                            ),
                            "size": size,
                            "source": str(source_path.relative_to(MAC_DIR)),
                            "source_offset": found,
                        }
                    )
                    start = found + 1

    output = Path(__file__).with_name("exact-runtime-matches.json")
    output.write_text(json.dumps(matches, indent=2) + "\n")
    for match in matches:
        print(
            f'{match["program"]}:{match["address"]} '
            f'{match["name"]} ({match["size"]} bytes) = '
            f'{match["source"]}+0x{match["source_offset"]:x}'
        )
    print(f"{len(matches)} exact match occurrence(s); wrote {output}")


if __name__ == "__main__":
    main()
