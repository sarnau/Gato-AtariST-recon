#!/usr/bin/env python3
"""Audit all live A-line instructions, including decompiler-omitted sites."""

import json

from replay_ghidra_metadata import HERE, PROTOTYPE_PROGRAMS, run_java


def exported_function_ranges(program):
    path = HERE / (program.removesuffix(".bin") + ".json")
    if not path.exists():
        return []
    payload = json.loads(path.read_text(encoding="utf-8"))
    starts = sorted(
        (int(row["address"], 16), row["name"])
        for row in payload.get("functions", []) if row.get("address")
    )
    return [(start, starts[index + 1][0] if index + 1 < len(starts)
             else 0x01000000, name)
            for index, (start, name) in enumerate(starts)]


def fill_containing_functions(sites):
    ranges = {program: exported_function_ranges(program)
              for program in PROTOTYPE_PROGRAMS}
    for site in sites:
        if site["function"]:
            continue
        address = int(site["address"], 16)
        matches = [row for row in ranges[site["program"]]
                   if row[0] <= address < row[1]]
        if matches:
            site["function"] = min(matches, key=lambda row: row[1] - row[0])[2]


def main():
    sites = []
    counts = {}
    for program in PROTOTYPE_PROGRAMS:
        output = run_java(program, "AuditMacTrapInstructions.java")
        for line in output.splitlines():
            if line.startswith("TRAP\t"):
                unused, prog, address, word, function = line.split("\t", 4)
                sites.append({"program": prog, "address": address,
                              "trap_word": word, "function": function})
            elif line.startswith("TRAPCOUNT\t"):
                unused, prog, count = line.split("\t")
                counts[prog] = int(count)
    # The MCP inline-script context may not expose FunctionManager containment
    # for every segmented address. Fresh exports provide the same persisted
    # function extents, so use them as a deterministic fallback.
    fill_containing_functions(sites)
    payload = {"trap_instructions": len(sites), "program_counts": counts,
               "sites": sites}
    (HERE / "live-trap-audit.json").write_text(
        json.dumps(payload, indent=2) + "\n", encoding="utf-8")
    print("verified %d live A-line instructions" % len(sites))


if __name__ == "__main__":
    main()
