#!/usr/bin/env python3
"""Generate and verify a single C/Rez Macintosh resource-ID manifest."""

from collections import Counter, defaultdict
import json
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[1]
RSRC = ROOT / "rsrc"
HEADER = ROOT / "src" / "gato.h"
OUT_JSON = ROOT / "data" / "resource-manifest.json"
OUT_TSV = ROOT / "data" / "resource-manifest.tsv"
OUT_MD = ROOT / "data" / "resource-manifest.md"

ENUM_TYPES = {
    "MenuCommandId": "MENU",
    "DialogResourceId": "DLOG",
    "PictureResourceId": "PICT",
}


def rez_resources():
    rows = []
    pattern = re.compile(r"resource\s+'([^']+)'\s*\(\s*(-?\d+)([^)]*)\)")
    for path in sorted(RSRC.glob("*.R")):
        for match in pattern.finditer(path.read_text(encoding="mac_roman")):
            resource_type, raw_id, attributes = match.groups()
            name_match = re.search(r'"([^"]*)"', attributes)
            rows.append({"type": resource_type, "id": int(raw_id),
                         "name": name_match.group(1) if name_match else None,
                         "file": path.name})
    return rows


def c_symbols():
    text = HEADER.read_text(encoding="utf-8")
    symbols = []
    for enum_name, resource_type in ENUM_TYPES.items():
        match = re.search(r"typedef enum %s\s*\{(.*?)\}\s*%s\s*;" %
                          (enum_name, enum_name), text, re.S)
        if not match:
            raise ValueError("missing %s" % enum_name)
        for name, value in re.findall(r"([A-Z][A-Z0-9_]+)\s*=\s*(-?\d+)",
                                      match.group(1)):
            symbols.append({"symbol": name, "type": resource_type,
                            "id": int(value), "enum": enum_name})
    return symbols


def symbol_usage(symbol):
    count = 0
    locations = []
    for path in sorted((ROOT / "src").rglob("*.c")):
        matches = len(re.findall(r"\b%s\b" % re.escape(symbol),
                                 path.read_text(encoding="utf-8")))
        if matches:
            count += matches
            locations.append(path.relative_to(ROOT).as_posix())
    return count, locations


def represented(symbol, ids_by_type):
    resource_type = symbol["type"]
    resource_id = symbol["id"]
    ids = ids_by_type[resource_type]
    if resource_id in ids:
        return True
    name = symbol["symbol"]
    if name == "DIALOG_HISTORY_FIRST":
        return all(resource in ids for resource in range(resource_id, resource_id + 7))
    if name.endswith("_BASE"):
        return any(resource_id < resource <= resource_id + 99 for resource in ids)
    return False


def main():
    resources = rez_resources()
    symbols = c_symbols()
    counts = Counter((row["type"], row["id"]) for row in resources)
    duplicates = [{"type": key[0], "id": key[1], "count": count}
                  for key, count in sorted(counts.items()) if count > 1]
    ids_by_type = defaultdict(set)
    for row in resources:
        ids_by_type[row["type"]].add(row["id"])

    missing = []
    for symbol in symbols:
        uses, files = symbol_usage(symbol["symbol"])
        symbol["code_references"] = uses
        symbol["code_files"] = files
        symbol["represented_in_rez"] = represented(symbol, ids_by_type)
        if not symbol["represented_in_rez"]:
            missing.append(symbol["symbol"])

    dlog_without_ditl = sorted(ids_by_type["DLOG"] - ids_by_type["DITL"])
    ditl_without_dlog = sorted(ids_by_type["DITL"] - ids_by_type["DLOG"])
    unused_symbols = sorted(symbol["symbol"] for symbol in symbols
                            if symbol["code_references"] == 0)
    direct_symbol_keys = {(symbol["type"], symbol["id"]) for symbol in symbols}
    without_direct_symbol = [
        {"type": row["type"], "id": row["id"], "name": row["name"],
         "file": row["file"]}
        for row in sorted(resources, key=lambda r: (r["type"], r["id"]))
        if row["type"] in set(ENUM_TYPES.values()) and
        (row["type"], row["id"]) not in direct_symbol_keys
    ]
    payload = {
        "resource_count": len(resources),
        "type_counts": dict(sorted(Counter(r["type"] for r in resources).items())),
        "resources": sorted(resources, key=lambda r: (r["type"], r["id"])),
        "c_symbols": symbols,
        "duplicate_type_ids": duplicates,
        "missing_symbolic_resources": missing,
        "dlog_without_ditl": dlog_without_ditl,
        "ditl_without_dlog": ditl_without_dlog,
        "unused_c_symbols": unused_symbols,
        "resources_without_direct_c_symbol": without_direct_symbol,
    }
    OUT_JSON.write_text(json.dumps(payload, indent=2) + "\n", encoding="utf-8")
    lines = ["type\tid\tname\tfile\tc_symbols"]
    symbols_by_key = defaultdict(list)
    for symbol in symbols:
        symbols_by_key[(symbol["type"], symbol["id"])].append(symbol["symbol"])
    for row in payload["resources"]:
        lines.append("%s\t%d\t%s\t%s\t%s" %
                     (row["type"], row["id"], row["name"] or "", row["file"],
                      ",".join(symbols_by_key[(row["type"], row["id"])])))
    OUT_TSV.write_text("\n".join(lines) + "\n", encoding="utf-8")

    report = [
        "# Macintosh resource-ID audit", "",
        "This manifest joins the recovered Rez resources to the symbolic IDs in",
        "`src/gato.h`. A resource without a one-to-one C symbol is not necessarily",
        "unused: picture families and history dialogs are selected by computed IDs.", "",
        "- %d resources across %d types" % (len(resources), len(ids_by_type)),
        "- %d C resource symbols" % len(symbols),
        "- %d duplicate type/ID pairs" % len(duplicates),
        "- %d C symbols without a matching Rez resource" % len(missing),
        "- %d DLOG resources without a DITL" % len(dlog_without_ditl),
        "- %d DITL resources without a DLOG" % len(ditl_without_dlog),
        "- %d C symbols with no direct source reference" % len(unused_symbols), "",
        "The two standalone DITLs, 3000 and 3001, are the legacy",
        "save-before-open and save-before-quit item lists; their absence of a DLOG",
        "is intentional and is reported rather than treated as a verification error.",
    ]
    OUT_MD.write_text("\n".join(report) + "\n", encoding="utf-8")

    if duplicates or missing or dlog_without_ditl:
        raise SystemExit("resource manifest verification failed; see %s" % OUT_JSON)
    print("verified %d resources and %d C resource symbols" %
          (len(resources), len(symbols)))


if __name__ == "__main__":
    main()
