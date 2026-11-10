#!/usr/bin/env python3
"""Prepare original Macintosh CODE resources in the live Ghidra MCP project."""

from pathlib import Path
import json
import re
import urllib.parse
import urllib.request


ROOT = Path(__file__).resolve().parent
SERVER = "http://127.0.0.1:8089"
ROUTINE = re.compile(r"^CODE(\d+):([0-9a-fA-F]+)-")


def request(path, data=None, query=None):
    url = SERVER + path
    if query:
        url += "?" + urllib.parse.urlencode(query)
    body = None if data is None else json.dumps(data).encode("utf-8")
    req = urllib.request.Request(url, data=body)
    if body is not None:
        req.add_header("Content-Type", "application/json")
    with urllib.request.urlopen(req, timeout=180) as response:
        return json.load(response)


def main():
    entries = {}
    for line in (ROOT / "disassembly" / "routines.txt").read_text().splitlines():
        match = ROUTINE.match(line)
        if match:
            entries.setdefault(int(match.group(1)), []).append(
                int(match.group(2), 16))

    created = 0
    existing = 0
    failures = []
    for segment in sorted(entries):
        program = "CODE%d.bin" % segment
        result = request("/set_image_base", {"address": "0x10000"},
                         {"program": program})
        if not result.get("success"):
            failures.append((program, "image base", result))
            continue
        for offset in entries[segment]:
            address = "0x%05x" % (0x10000 + offset)
            name = "mac_CODE%d_%04x" % (segment, offset)
            result = request("/create_function", {
                "address": address,
                "name": name,
                "disassemble_first": True,
            }, {"program": program})
            if result.get("success"):
                created += 1
            elif "already" in str(result).lower():
                existing += 1
            else:
                failures.append((program, address, result))

    saved = request("/save_all_programs")
    print(json.dumps({
        "created": created,
        "existing": existing,
        "failures": len(failures),
        "saved": saved,
    }, sort_keys=True))
    for failure in failures[:20]:
        print(json.dumps(failure))
    if failures:
        raise SystemExit(1)


if __name__ == "__main__":
    main()
