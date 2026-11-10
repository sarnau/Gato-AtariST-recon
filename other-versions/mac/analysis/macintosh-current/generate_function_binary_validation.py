#!/usr/bin/env python3
"""Build an honest per-function binary-validation ledger."""

from pathlib import Path
import csv
import json

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
MATCHES = ROOT / "analysis/consulair-runtime/exact-runtime-matches.json"


def main():
    with (HERE / "function-inventory.tsv").open(encoding="utf-8", newline="") as stream:
        functions = list(csv.DictReader(stream, delimiter="\t"))
    matches = json.loads(MATCHES.read_text(encoding="utf-8"))
    exact = {}
    for match in matches:
        key = (match["program"] + ".bin", match["address"])
        exact.setdefault(key, match)

    rows = []
    for fn in functions:
        key = (fn["program"], fn["address"])
        row = {k: fn[k] for k in ("program", "address", "name", "signature")}
        if fn["program"] == "CODE2.bin":
            row.update(status="byte-exact-assembly", evidence="CODE2.s reproduces the complete 766-byte segment")
        elif key in exact:
            match = exact[key]
            row.update(status="byte-identical-runtime",
                       evidence="%d bytes match %s at offset %d" %
                       (match["size"], match["source"], match["source_offset"]))
        else:
            row.update(status="semantic-reconstruction",
                       evidence="prototype/body checked against current disassembly; compiler byte match not yet claimed")
        rows.append(row)

    counts = {}
    for row in rows:
        counts[row["status"]] = counts.get(row["status"], 0) + 1
    payload = {"function_count": len(rows), "status_counts": counts, "functions": rows}
    (HERE / "function-binary-validation.json").write_text(json.dumps(payload, indent=2) + "\n", encoding="utf-8")
    out = ["# Function-by-function binary validation", "",
           "This ledger separates byte identity from semantic reconstruction. It never treats",
           "a clean decompilation or a passing host test as a compiler byte match.", "",
           f"- Functions: {len(rows)}"]
    for status, count in sorted(counts.items()):
        out.append(f"- `{status}`: {count}")
    out += ["", "| Segment | Address | Function | Status | Evidence |",
            "|---|---:|---|---|---|"]
    for row in rows:
        out.append("| %s | `%s` | `%s` | %s | %s |" %
                   (row["program"], row["address"], row["name"], row["status"], row["evidence"]))
    (HERE / "function-binary-validation.md").write_text("\n".join(out) + "\n", encoding="utf-8")
    print(json.dumps({"function_count": len(rows), "status_counts": counts}, indent=2))


if __name__ == "__main__":
    main()
