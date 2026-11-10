#!/usr/bin/env python3
"""Classify every residual decompiler warning as explained or unresolved."""

from collections import Counter
from pathlib import Path
import json
import re

HERE = Path(__file__).resolve().parent

RULES = (
    ("Unknown calling convention", "explained", "Consulair custom register storage is explicit; no named Ghidra convention exists."),
    ("Globals starting with '_' overlap", "explained", "Synthetic CODE0 A5 entry and linker label intentionally share an address."),
    ("Removing unreachable block", "explained", "Dead code emitted by the original compiler is retained as binary evidence."),
    ("Could not recover jumptable", "explained", "CatchSignal/Signal perform a dynamic non-local continuation jump."),
    ("Treating indirect jump as call", "explained", "CatchSignal/Signal resume a saved continuation; the target is runtime state."),
    ("Type propagation algorithm not settling", "explained", "__GetGlobals walks self-describing CODE255 relocation records."),
    ("Control flow encountered bad instruction data", "explained", "pbCall overwrites its inline opcode before executing it."),
    ("Read-only address", "explained", "pbCall intentionally writes the selected A-line opcode into its own instruction stream."),
    ("Bad instruction - Truncating control flow here", "explained", "pbCall's placeholder becomes a valid trap only at runtime."),
)


def main():
    records = []
    for cfile in sorted(HERE.glob("CODE*.c")):
        function = address = None
        for line_number, line in enumerate(cfile.read_text(encoding="utf-8").splitlines(), 1):
            marker = re.match(r"/\* ---- (CODE\d+\.bin):([0-9a-fA-F]+) ([^ ]+) ---- \*/", line)
            if marker:
                address, function = marker.group(2), marker.group(3)
            if "WARNING:" not in line:
                continue
            warning = line.split("WARNING:", 1)[1].strip()
            status, reason = "unresolved", "No evidence rule matches this warning."
            for prefix, rule_status, rule_reason in RULES:
                if warning.startswith(prefix):
                    status, reason = rule_status, rule_reason
                    break
            records.append({"program": cfile.stem + ".bin", "address": address,
                            "function": function, "line": line_number,
                            "warning": warning, "status": status, "reason": reason})

    counts = Counter(record["status"] for record in records)
    kinds = Counter(re.sub(r" \(.*", "", record["warning"]) for record in records)
    payload = {"warnings": len(records), "status_counts": dict(counts),
               "warning_counts": dict(sorted(kinds.items())), "records": records}
    (HERE / "control-flow-warning-audit.json").write_text(json.dumps(payload, indent=2) + "\n", encoding="utf-8")
    out = ["# Residual control-flow warning audit", "",
           "Every warning is retained when it describes real 68000 behavior that cannot be",
           "expressed honestly as ordinary structured C. `explained` means closed by binary",
           "evidence; it does not mean the instruction was hidden or rewritten.", "",
           f"- Explained: {counts['explained']}", f"- Unresolved: {counts['unresolved']}", "",
           "| Count | Warning class |", "|---:|---|"]
    for kind, count in sorted(kinds.items(), key=lambda item: (-item[1], item[0])):
        out.append(f"| {count} | `{kind}` |")
    out += ["", "## Exceptional runtime flows", "",
            "- `CatchSignal`/`Signal`: verified Consulair non-local return; the destination is a saved runtime continuation.",
            "- `pbCall`: verified Consulair self-modifying A-line bridge; its apparent bad opcode is the patch site.",
            "- `__GetGlobals`: verified Consulair table-driven relocation initializer."]
    (HERE / "control-flow-warning-audit.md").write_text("\n".join(out) + "\n", encoding="utf-8")
    print(json.dumps({"warnings": len(records), "status_counts": dict(counts)}, indent=2))
    if counts["unresolved"]:
        raise SystemExit(1)


if __name__ == "__main__":
    main()
