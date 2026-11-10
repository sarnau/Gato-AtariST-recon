#!/usr/bin/env python3
"""Repair CODE1 bodies truncated at returning Consulair runtime calls."""

import json
from pathlib import Path
import re
import urllib.parse
import urllib.request


SERVER = "http://127.0.0.1:8089"
PROGRAM = "CODE1.bin"
HERE = Path(__file__).resolve().parent
ROUTINES = HERE.parent / "disassembly" / "routines.txt"
RUNTIME_TARGETS = {0x10138, 0x10178}


def request(path, params=None, body=None, timeout=300):
    url = SERVER + path
    if params:
        url += "?" + urllib.parse.urlencode(params)
    data = None
    method = "GET"
    headers = {}
    if body is not None:
        data = json.dumps(body).encode("utf-8")
        method = "POST"
        headers["Content-Type"] = "application/json"
    req = urllib.request.Request(url, data=data, headers=headers, method=method)
    with urllib.request.urlopen(req, timeout=timeout) as response:
        return json.load(response)


def code1_ranges():
    ranges = []
    pattern = re.compile(r"^CODE1:([0-9a-f]+)-([0-9a-f]+)\b", re.IGNORECASE)
    for line in ROUTINES.read_text(encoding="utf-8").splitlines():
        match = pattern.match(line)
        if match:
            start, end = (int(value, 16) + 0x10000 for value in match.groups())
            ranges.append((start, end))
    return ranges


def function_info(address):
    return request(
        "/get_functions",
        {"program": PROGRAM, "function": hex(address), "fields": "signature,entry_point"},
    )


def listing(address):
    return request("/disassemble_function", {"program": PROGRAM, "address": hex(address)})


def terminal_runtime_call(instructions):
    if not instructions:
        return None
    last = instructions[-1]
    match = re.fullmatch(r"jsr\s+0x([0-9a-f]+)", last["instruction"], re.IGNORECASE)
    if match and int(match.group(1), 16) in RUNTIME_TARGETS:
        return int(last["address"], 16)
    return None


def rebuild(start, end, name):
    request(
        "/disassemble_bytes",
        {"program": PROGRAM},
        {
            "start_address": hex(start),
            "end_address": hex(end),
            "restrict_to_execute_memory": False,
            "include_instructions": False,
        },
    )
    request("/delete_function", {"program": PROGRAM}, {"address": hex(start)})
    return request(
        "/create_function",
        {"program": PROGRAM},
        {"address": hex(start), "name": name, "disassemble_first": True},
    )


def main():
    repairs = []
    for start, end in code1_ranges():
        try:
            info = function_info(start)
        except Exception:
            continue
        name = info["name"]
        for iteration in range(32):
            current = listing(start)
            call = terminal_runtime_call(current.get("instructions", []))
            if call is None or call + 4 >= end:
                break
            cleared = request(
                "/clear_flow_and_repair",
                {"program": PROGRAM},
                {"start_address": hex(call), "end_address": hex(call + 6)},
            )
            rebuilt = rebuild(start, end, name)
            repairs.append(
                {
                    "function": name,
                    "entry": f"{start:08x}",
                    "cleared_call": f"{call:08x}",
                    "iteration": iteration + 1,
                    "clear_success": cleared.get("success", False),
                    "body_size": rebuilt.get("body_size"),
                }
            )
        else:
            raise RuntimeError(f"repair did not converge for {name}")
    request("/save_program", {"program": PROGRAM})
    (HERE / "runtime-repair-log.json").write_text(
        json.dumps(repairs, indent=2), encoding="utf-8"
    )
    print(f"repaired {len(repairs)} persisted runtime-call boundaries")


if __name__ == "__main__":
    main()

