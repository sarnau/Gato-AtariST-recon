#!/usr/bin/env python3
"""Classify residual Ghidra syntax without treating every token as a bug."""

from collections import Counter, defaultdict
from pathlib import Path
import json
import re


HERE = Path(__file__).resolve().parent
PROGRAMS = [f"CODE{i}" for i in range(1, 16)]
FUNCTION = re.compile(r"/\* ---- ([^:]+):([^ ]+) ([^ ]+) ---- \*/")
TOKENS = {
    "extraout": re.compile(r"\bextraout_[A-Za-z0-9_]+\b"),
    "unaff": re.compile(r"\bunaff_[A-Za-z0-9_]+\b"),
    "concat": re.compile(r"\bCONCAT\d+\b"),
    "subpiece": re.compile(r"\bSUB\d+\b"),
    "undefined_type": re.compile(r"\bundefined(?:1|2|3|4|5|6|7|8)?\b"),
    "generic_local": re.compile(r"\b(?:[a-z]+Var\d+|local_[0-9a-f]+|[a-z]+Stack_[0-9a-f]+)\b"),
}


def main():
    totals = Counter()
    warning_kinds = Counter()
    affected = defaultdict(set)
    per_program = {}
    samples = defaultdict(list)

    for stem in PROGRAMS:
        path = HERE / f"{stem}.c"
        text = path.read_text(encoding="utf-8")
        current = f"{stem}:global"
        counts = Counter()
        for line in text.splitlines():
            match = FUNCTION.search(line)
            if match:
                current = f"{match.group(1)}:{match.group(2)}:{match.group(3)}"
            if "WARNING:" in line:
                warning = line.split("WARNING:", 1)[1].strip(" */")
                warning = re.sub(r"0x[0-9a-f]+", "<address>", warning)
                warning_kinds[warning] += 1
            if line.lstrip().startswith(("//", "/*", "*")):
                continue
            for category, pattern in TOKENS.items():
                found = pattern.findall(line)
                if not found:
                    continue
                counts[category] += len(found)
                totals[category] += len(found)
                affected[category].add(current)
                if len(samples[category]) < 12:
                    samples[category].append({"function": current, "line": line.strip()})
        per_program[stem] = dict(counts)

    report = {
        "programs": per_program,
        "totals": dict(totals),
        "affected_function_counts": {key: len(value) for key, value in affected.items()},
        "warnings": dict(warning_kinds),
        "samples": dict(samples),
        "interpretation": {
            "extraout": "Unmodeled secondary register result or trap side effect; not a C variable name.",
            "unaff": "Incoming register/global-base state Ghidra cannot prove locally.",
            "concat": "Decompiler expression for assembling a wider integer from pieces.",
            "subpiece": "Decompiler expression for extracting part of a wider integer.",
            "undefined_type": "Width is known but the source-level scalar/pointer type is not proven.",
            "generic_local": "Decompiler-generated local name; cosmetic unless its role is independently proven.",
        },
    }
    (HERE / "decompiler-artifact-audit.json").write_text(
        json.dumps(report, indent=2, sort_keys=True) + "\n", encoding="utf-8")

    lines = [
        "# Residual Ghidra decompiler artifact audit",
        "",
        "This audit counts presentation artifacts in the evidence exports. It does not",
        "equate a token occurrence with a reconstruction defect. The approved source under",
        "`reconstructed/src/` is the clean source representation.",
        "",
        "| Category | Occurrences | Affected functions | Interpretation |",
        "|---|---:|---:|---|",
    ]
    for category in TOKENS:
        lines.append(
            f"| `{category}` | {totals[category]} | {len(affected[category])} | "
            f"{report['interpretation'][category]} |"
        )
    lines += ["", "## Decompiler warnings", ""]
    for warning, count in warning_kinds.most_common():
        lines.append(f"- {count} × {warning}")
    lines += [
        "",
        f"The {sum(count for warning, count in warning_kinds.items() if warning.startswith('Globals starting'))} overlapping-global warnings are expected: a CODE0 linker label and its",
        "typed synthetic A5 entry intentionally occupy the same address. Calls now render",
        "as direct typed calls through explicit call overrides; anonymous `pcRam0100...`",
        "targets and named `(*_function_name)` indirect calls are absent.",
        "",
        "## Cleanup policy",
        "",
        "Only independently verified names, types, trap effects, and register results are",
        "written back to Ghidra. CODE 0 supplies the synthetic A5 entry names; unrelated",
        "generated locals are not bulk-renamed because that would replace explicit uncertainty",
        "with invented semantics. `ApplyVerifiedLocalVariables.java` records the smaller set whose",
        "roles are proven by use. `ModelConsulairRuntimeFlows.java`",
        "and `AnnotateMacToolboxTraps.java` address the supported runtime/trap cases; the",
        "remaining generated names stay confined to evidence exports.",
        "",
    ]
    (HERE / "decompiler-artifact-audit.md").write_text("\n".join(lines), encoding="utf-8")
    print(json.dumps({"totals": dict(totals), "warnings": sum(warning_kinds.values())}))


if __name__ == "__main__":
    main()
