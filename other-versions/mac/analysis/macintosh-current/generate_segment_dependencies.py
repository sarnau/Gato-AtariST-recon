#!/usr/bin/env python3
"""Build a reproducible CODE-segment dependency map from CODE 0 and fresh exports."""

import csv
from collections import Counter, defaultdict
import json
from pathlib import Path
import re


HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
CODE0 = ROOT / "reconstructed/data/code-resources/CODE0.tsv"
FUNCTION_MARKER = re.compile(r"/\* ---- CODE(\d+)\.bin:[^ ]+ ([^ ]+) ---- \*/")
# The synthetic A5 structure is evidence-bearing even when Ghidra chooses a
# scalar display name such as pGRam01000182.  ApplyGatoMacA5Globals writes the
# stable field name into an adjacent comment, so consume both renderings.
GLOBAL = re.compile(r"(?:\ba5_globals_model\.|A5 global:\s*)([A-Za-z_][A-Za-z0-9_]*)")
SYSTEM_GLOBALS = {
    "BusErrVct", "AddrErrVct", "IllInstVct", "ZeroDivVct", "ChkVct",
    "TrapVVct", "TraceVct", "Line1111", "AutoInt4", "AutoInt5",
    "AutoInt6", "AutoInt7", "SonyVars", "KeyLast", "KeyTime",
    "KeyRepTime", "KeyThresh", "KeyRepThresh", "VIA", "SCCRd",
    "JRdAddr", "JAdrDisk", "Key1Trans", "SoundLow", "protection_marker_2",
    "protection_marker_3", "ROMVersionByte", "IWM_q6L",
}


def linker_symbols():
    result = {}
    with CODE0.open(newline="", encoding="utf-8") as stream:
        for row in csv.DictReader(stream, delimiter="\t"):
            if row["kind"] == "function":
                result[row["symbol"]] = {
                    "segment": int(row["segment"]),
                    "target": row["target"],
                    "a5_offset": row["a5_offset"],
                }
    return result


def main():
    symbols = linker_symbols()
    call_patterns = {
        name: re.compile(r"(?:\(\*_?" + re.escape(name) + r"\)|\b" +
                         re.escape(name) + r")\s*\(")
        for name in symbols
    }
    functions = []
    edges = Counter()
    field_users = defaultdict(set)
    system_users = defaultdict(set)

    for segment in range(1, 16):
        current = None
        body = []
        text = (HERE / f"CODE{segment}.c").read_text(encoding="utf-8")
        sections = FUNCTION_MARKER.split(text)
        for index in range(1, len(sections), 3):
            source_segment = int(sections[index])
            function = sections[index + 1]
            code = sections[index + 2]
            record = {"segment": source_segment, "function": function,
                      "calls": [], "a5_globals": [], "system_globals": []}
            for symbol, pattern in call_patterns.items():
                count = len(pattern.findall(code))
                # The decompiled definition itself is the first direct-looking
                # occurrence when this function is also exported through CODE 0.
                if symbol == function and re.search(r"^\s*[^/\n]+\b" +
                        re.escape(symbol) + r"\s*\(", code, re.MULTILINE):
                    count -= 1
                if count <= 0:
                    continue
                target = symbols[symbol]
                record["calls"].append({"symbol": symbol, "count": count, **target})
                edges[(source_segment, target["segment"])] += count
            for field in sorted(set(GLOBAL.findall(code))):
                record["a5_globals"].append(field)
                field_users[field].add(source_segment)
            for name in sorted(SYSTEM_GLOBALS):
                if re.search(r"\b" + re.escape(name) + r"\b", code):
                    record["system_globals"].append(name)
                    system_users[name].add(source_segment)
            functions.append(record)

    report = {
        "source": "Fresh Ghidra CODE1-15 exports plus decoded CODE0.tsv",
        "function_count": len(functions),
        "call_edges": [
            {"source_segment": source, "target_segment": target, "calls": count}
            for (source, target), count in sorted(edges.items())
        ],
        "functions": functions,
        "a5_global_users": {name: sorted(users) for name, users in sorted(field_users.items())},
        "system_global_users": {name: sorted(users) for name, users in sorted(system_users.items())},
    }
    (HERE / "segment-dependencies.json").write_text(
        json.dumps(report, indent=2) + "\n", encoding="utf-8")

    lines = [
        "# Macintosh CODE segment dependencies", "",
        "Generated from the decoded CODE 0 linker table and the fresh Ghidra",
        "exports. Counts are static call-site occurrences, not runtime frequency.", "",
        "| Caller segment | Callee segment | Call sites |", "|---:|---:|---:|",
    ]
    for (source, target), count in sorted(edges.items()):
        lines.append(f"| CODE {source} | CODE {target} | {count} |")
    lines += ["", "## Exported calls by segment", ""]
    by_source = defaultdict(Counter)
    for function in functions:
        for call in function["calls"]:
            by_source[function["segment"]][call["symbol"]] += call["count"]
    for source in range(1, 16):
        calls = by_source[source]
        rendered = ", ".join(f"`{name}` ({count})" for name, count in calls.most_common())
        lines.append(f"- **CODE {source}:** {rendered or 'no CODE 0 function imports'}")
    lines += ["", "## Shared globals", "",
              "The JSON companion records every function and its exact A5/system-global set.",
              "Cross-segment usage summary:", ""]
    for field, users in sorted(field_users.items()):
        lines.append(f"- `a5_globals_model.{field}`: " +
                     ", ".join(f"CODE {value}" for value in sorted(users)))
    lines += ["", "## Macintosh system globals", ""]
    for name, users in sorted(system_users.items()):
        lines.append(f"- `{name}`: " + ", ".join(f"CODE {value}" for value in sorted(users)))
    (HERE / "segment-dependencies.md").write_text("\n".join(lines) + "\n", encoding="utf-8")
    print(f"mapped {len(functions)} functions, {sum(edges.values())} exported call sites, "
          f"{len(field_users)} named A5 locations")


if __name__ == "__main__":
    main()
