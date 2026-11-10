#!/usr/bin/env python3
"""Mechanical checks for Mac-vs-ST facts established from the binary."""

from pathlib import Path
import json
import re
import subprocess


ROOT = Path(__file__).resolve().parents[1]
SOURCE = ROOT / "src"


def require(path, text):
    contents = path.read_text()
    if text not in contents:
        raise AssertionError("%s is missing %r" % (path, text))


def main():
    paths = (sorted(SOURCE.rglob("*.c")) + sorted(SOURCE.rglob("*.h")))
    combined = "\n".join(path.read_text() for path in paths)
    forbidden = ("xbios(", "gemdos(", "vdi_handle", "rsrc_gaddr(",
                 "form_do(", "objc_", "GATO.PRG", "Physbase")
    for token in forbidden:
        if token in combined:
            raise AssertionError("Atari token remains in Mac source: %s" % token)

    require(ROOT / "src" / "core.c", "high = 32767")
    require(ROOT / "src" / "core.c", "void _SWAP")
    require(ROOT / "src" / "mac_helpers.c", "ticks = delay >> 4")
    require(ROOT / "src" / "mac_toolbox.h", "void ModalDialog")
    require(SOURCE / "game" / "mission_editor.c", "(chart_point.h - 18) * 909")
    require(ROOT / "src" / "mac" / "copy_protection.s", "cmpi.w  #400,d2")
    require(ROOT / "src" / "mac" / "copy_protection.s", "move.b  #$fc,(a3)")
    manifest = ROOT.parent / "analysis" / "macintosh-current" / "manifest.json"
    analysis = json.loads(manifest.read_text())
    function_count = sum(item["function_count"] for item in analysis["programs"])
    if function_count != 179:
        raise AssertionError("unexpected restarted Mac function inventory")

    ledger = (ROOT / "reconstruction-status.md").read_text()
    promoted = set()
    for line in ledger.splitlines():
        if re.match(r"\| CODE\d+ \|", line):
            promoted.update(re.findall(r"`([^`]+)`", line))
    c_sources = [str(path) for path in sorted(SOURCE.rglob("*.c"))]
    tags = subprocess.check_output(["ctags", "-x"] + c_sources,
                                   text=True)
    definitions = {line.split()[0] for line in tags.splitlines() if line}
    assembly = (SOURCE / "mac" / "copy_protection.s").read_text()
    definitions.update(re.findall(r"^([A-Za-z_][A-Za-z0-9_]*):", assembly,
                                  re.MULTILINE))
    missing = sorted(promoted - definitions)
    if missing:
        raise AssertionError("promoted functions lack clean definitions: %s" %
                             ", ".join(missing))
    print("source verification passed")


if __name__ == "__main__":
    main()
