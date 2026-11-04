#!/usr/bin/env python3
"""Export every named GATO.PRG function from the local Ghidra MCP server."""

from __future__ import annotations

import json
import re
import sys
import time
import urllib.parse
import urllib.request
from pathlib import Path


ROOT = Path(__file__).resolve().parent.parent
HEADER = ROOT / "reconstructed" / "src" / "gato.h"
OUT = ROOT / "reconstructed" / "raw"
DEFAULT_URL = "http://127.0.0.1:8089"
FUNCTION_RE = re.compile(r"^/\* ([0-9a-f]{8}) \*/ (.+);(?:[ \t]*/\*.*)?$", re.M)


def request_json(url: str, address: int) -> dict:
    query = urllib.parse.urlencode({"function": f"0x{address:x}"})
    with urllib.request.urlopen(f"{url}/force_decompile?{query}", timeout=180) as response:
        return json.load(response)


def safe_name(name: str) -> str:
    return re.sub(r"[^A-Za-z0-9_.-]+", "_", name)


def main() -> None:
    url = (sys.argv[1] if len(sys.argv) > 1 else DEFAULT_URL).rstrip("/")
    functions = []
    for address, prototype in FUNCTION_RE.findall(HEADER.read_text()):
        name_match = re.search(r"([A-Za-z_$][A-Za-z0-9_$]*)\s*\(", prototype)
        if name_match:
            functions.append((int(address, 16), name_match.group(1), prototype))

    OUT.mkdir(parents=True, exist_ok=True)
    manifest = []
    for index, (address, name, prototype) in enumerate(functions, 1):
        path = OUT / f"{address:08x}_{safe_name(name)}.json"
        if path.exists():
            payload = json.loads(path.read_text())
        else:
            for attempt in range(4):
                try:
                    payload = request_json(url, address)
                    break
                except Exception:
                    if attempt == 3:
                        raise
                    time.sleep(1 + attempt)
            path.write_text(json.dumps(payload, indent=2, sort_keys=True) + "\n")
        code = payload.get("decompiled", "")
        manifest.append({
            "address": f"0x{address:08x}",
            "name": name,
            "prototype": prototype,
            "raw_file": str(path.relative_to(ROOT)),
            "decompiled": bool(code.strip()),
        })
        print(f"[{index:3d}/{len(functions)}] 0x{address:08x} {name}")

    (OUT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n")
    print(f"Exported {len(manifest)} functions to {OUT}")


if __name__ == "__main__":
    main()
