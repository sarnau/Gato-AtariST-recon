#!/usr/bin/env python3
"""Check replayed prototypes against the documented Consulair Mac C ABI."""

import json
import re
from pathlib import Path


HERE = Path(__file__).resolve().parent
REPORT = HERE / "ghidra-replay-report.json"

EXCEPTION_RESULTS = {
    ("CODE1.bin", "LMULS"): "D1",
    ("CODE1.bin", "LMULU"): "D1",
    ("CODE1.bin", "LDIVS"): "D1",
    ("CODE1.bin", "LDIVU"): "D1",
    ("CODE2.bin", "measure_bytes_to_sync"): "D2w",
}


def storage(text):
    match = re.search(r"@([^:]+):", text)
    return match.group(1) if match else None


def main():
    report = json.loads(REPORT.read_text(encoding="utf-8"))
    rows = report["verified_prototypes"]
    errors = []

    for row in rows:
        key = (row["program"], row["name"])
        parameters = row["parameters"].split(";") if row["parameters"] else []
        for index, parameter in enumerate(parameters):
            actual = storage(parameter)
            if actual not in ("D%d" % index, "D%db" % index, "D%dw" % index):
                errors.append("%s:%s parameter %d uses %s, expected D%d" %
                              (row["program"], row["name"], index + 1,
                               actual, index))

        result = row["result"]
        actual = storage(result)
        if result == "void@<VOID>":
            continue
        if "*" in result:
            expected = "A0"
        elif key in EXCEPTION_RESULTS:
            expected = EXCEPTION_RESULTS[key]
        else:
            expected = actual if actual in ("D0", "D0b", "D0w") else "D0"
        if actual != expected:
            errors.append("%s:%s returns in %s, expected %s" %
                          (row["program"], row["name"], actual, expected))

    signal = next(row for row in rows if row["program"] == "CODE1.bin"
                  and row["name"] == "Signal")
    if signal["result"] != "void@<VOID>" or "signal:long@D0:4" not in signal["parameters"]:
        errors.append("Signal is not void/no-return ABI-shaped with its argument in D0")

    if errors:
        raise SystemExit("\n".join(errors))
    print("verified %d prototypes against the Consulair register ABI" % len(rows))
    print("verified %d instruction-proven result-register exceptions" %
          len(EXCEPTION_RESULTS))


if __name__ == "__main__":
    main()
