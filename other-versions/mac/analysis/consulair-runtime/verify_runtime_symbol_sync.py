#!/usr/bin/env python3
"""Verify that proven Consulair names agree across all maintained artifacts."""

from __future__ import annotations

import ast
import json
from pathlib import Path


MAC_DIR = Path(__file__).resolve().parents[2]
CURRENT = MAC_DIR / "analysis" / "macintosh-current"
RECONSTRUCTED = MAC_DIR / "reconstructed"

FUNCTIONS = {
    0x0000: "START",
    0x002E: "__GetGlobals",
    0x0112: "CatchSignal",
    0x0122: "Signal",
    0x0138: "LMULS",
    0x015E: "LMULU",
    0x0178: "LDIVS",
    0x01A0: "LDIVU",
    0x01EE: "CtoPStr",
    0x020A: "PtoCStr",
    0x0222: "pbCall",
    0x5F48: "_SWAP",
}

ALIASES = {
    0x002A: "SEGSTART",
    0x0122: "FINDSTACK",
    0x0124: "localSignal",
    0x0178: "LMODS",
    0x01A0: "LMODU",
}

STALE = (
    "InitGlobals",
    "signed_long_multiply",
    "unsigned_long_multiply",
    "signed_long_divide",
    "unsigned_long_divide",
    "c_to_pascal",
    "pascal_to_c",
    "swap_long_values",
)


def verified_name_table() -> dict[int, str]:
    tree = ast.parse((CURRENT / "apply_verified_names.py").read_text())
    for node in tree.body:
        if isinstance(node, ast.Assign):
            if any(isinstance(target, ast.Name) and target.id == "NAMES"
                   for target in node.targets):
                rows = ast.literal_eval(node.value)
                return {offset: name for program, offset, name, unused in rows
                        if program == "CODE1.bin" and offset in FUNCTIONS}
    raise AssertionError("NAMES table not found")


def main() -> None:
    errors = []

    if verified_name_table() != FUNCTIONS:
        errors.append("apply_verified_names.py does not match the official map")

    export = json.loads((CURRENT / "CODE1.json").read_text())
    exported = {int(row["address"], 16) - 0x10000: row["name"]
                for row in export["function_index"]}
    for offset, name in FUNCTIONS.items():
        if exported.get(offset) != name:
            errors.append(f"CODE1.json ${offset:04x}: {exported.get(offset)!r} != {name}")

    inventory = (CURRENT / "function-inventory.tsv").read_text().splitlines()
    indexed = {}
    for row in inventory[1:]:
        fields = row.split("\t")
        if fields[0] == "CODE1.bin":
            indexed[int(fields[1], 16) - 0x10000] = fields[2]
    for offset, name in FUNCTIONS.items():
        if indexed.get(offset) != name:
            errors.append(f"inventory ${offset:04x}: {indexed.get(offset)!r} != {name}")

    code0 = json.loads(
        (RECONSTRUCTED / "data" / "code-resources" / "CODE0.json").read_text()
    )
    for row in code0["entries"]:
        if row["kind"] == "function" and row["segment"] == 1:
            expected = FUNCTIONS.get(row["target"])
            if expected is not None and row["symbol"] != expected:
                errors.append(
                    f'CODE0 ${row["target"]:04x}: {row["symbol"]!r} != {expected}'
                )

    sync_script = (CURRENT / "ghidra_scripts" /
                   "SynchronizeConsulairRuntimeSymbols.java").read_text()
    for offset, name in FUNCTIONS.items():
        if f'rename(0x{0x10000 + offset:x}, "{name}")' not in sync_script:
            errors.append(f"Ghidra synchronization lacks {name}")
    for offset, name in ALIASES.items():
        if f'alias(0x{0x10000 + offset:x}, "{name}")' not in sync_script:
            errors.append(f"Ghidra synchronization lacks alias {name}")

    maintained = [
        RECONSTRUCTED / "src",
        RECONSTRUCTED / "tests",
        CURRENT / "apply_verified_names.py",
        CURRENT / "ghidra_scripts" / "ApplyGatoMacRegisterPrototypes.java",
    ]
    for target in maintained:
        paths = target.rglob("*") if target.is_dir() else (target,)
        for path in paths:
            if not path.is_file() or path.suffix not in (".c", ".h", ".py", ".java"):
                continue
            text = path.read_text(errors="replace")
            for stale in STALE:
                if stale in text:
                    errors.append(f"stale name {stale!r} in {path.relative_to(MAC_DIR)}")

    if errors:
        raise SystemExit("\n".join(errors))
    print("verified 12 primary Consulair runtime symbols and 5 aliases in sync")


if __name__ == "__main__":
    main()
