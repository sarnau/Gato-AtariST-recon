#!/usr/bin/env python3
"""Audit the live embedded data units without changing the Ghidra project."""

import json

from replay_ghidra_metadata import HERE, parse_data, run_java


PROGRAMS = ("CODE1.bin", "CODE9.bin", "CODE12.bin", "CODE13.bin", "CODE14.bin")


def main():
    rows = []
    for program in PROGRAMS:
        rows.extend(parse_data(run_java(program, "AuditGatoMacData.java")))
    output = HERE / "data-model-audit.json"
    output.write_text(
        json.dumps({"count": len(rows), "data_units": rows}, indent=2) + "\n",
        encoding="utf-8",
    )
    if len(rows) != 17 or any(row["data_type"] == "undefined" for row in rows):
        raise SystemExit("embedded-data audit is incomplete; see data-model-audit.json")
    print("verified %d typed embedded data units" % len(rows))


if __name__ == "__main__":
    main()
