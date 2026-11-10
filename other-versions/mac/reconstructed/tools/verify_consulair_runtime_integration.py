#!/usr/bin/env python3
"""Verify that the nine non-application CODE1 functions use official source."""

import json
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[1]
ASM = ROOT / "src" / "mac" / "consulair_runtime.asm"
MANIFEST = ROOT / "src" / "mac" / "consulair-runtime.json"
EXPECTED = {"START", "__GetGlobals", "CatchSignal", "Signal", "LMULS",
            "LMULU", "LDIVS", "LDIVU", "pbCall"}

manifest = json.loads(MANIFEST.read_text(encoding="utf-8"))
names = {row["name"] for row in manifest["functions"]}
if names != EXPECTED:
    raise SystemExit("runtime manifest mismatch: %r" % sorted(names ^ EXPECTED))

text = ASM.read_text(encoding="utf-8")
match = re.search(r'^\s*INCLUDE\s+"([^"]+)"', text, re.M | re.I)
if not match:
    raise SystemExit("runtime assembler wrapper has no official INCLUDE")
official = (ASM.parent / match.group(1)).resolve()
if not official.is_file():
    raise SystemExit("official runtime source is missing: %s" % official)
source_files = [official]
for relative in manifest.get("include_sources", []):
    source = (ROOT / relative).resolve()
    if not source.is_file():
        raise SystemExit("official runtime include is missing: %s" % source)
    source_files.append(source)
official_text = "\n".join(path.read_text(encoding="utf-8")
                             for path in source_files)
for name in EXPECTED:
    if not re.search(r"\b%s\s*:" % re.escape(name), official_text, re.I):
        raise SystemExit("official runtime sources lack %s" % name)

print("verified official-source integration for nine CODE1 runtime functions "
      "across %d source files" % len(source_files))
