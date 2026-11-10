#!/usr/bin/env python3
"""Export a fresh, reproducible Macintosh analysis from Ghidra MCP HTTP."""

from datetime import datetime, timezone
import json
from pathlib import Path
import sys
import urllib.parse
import urllib.request


SERVER = "http://127.0.0.1:8089"
HERE = Path(__file__).resolve().parent
PROGRAMS = ["CODE0.bin"] + [f"CODE{number}.bin" for number in range(1, 16)] + ["CODE255.bin"]


def request(path, params=None, timeout=300):
    url = SERVER + path
    if params:
        url += "?" + urllib.parse.urlencode(params)
    with urllib.request.urlopen(url, timeout=timeout) as response:
        return json.load(response)


def all_functions(program):
    functions = []
    offset = 0
    while True:
        page = request(
            "/find_functions",
            {
                "program": program,
                "offset": offset,
                "limit": 100,
                "sort_by": "address",
            },
        )
        functions.extend(page["functions"])
        offset += page["count"]
        if offset >= page["total"]:
            return functions


def function_details(program, functions):
    details = []
    for start in range(0, len(functions), 20):
        batch = functions[start : start + 20]
        addresses = ",".join(item["address"] for item in batch)
        result = request(
            "/get_functions",
            {
                "program": program,
                "functions": addresses,
                "fields": "signature,decompiled_code,disassembly,callees,callers,entry_point",
                "variant": "Macintosh",
            },
        )
        if "functions" in result:
            function_map = result["functions"]
            if isinstance(function_map, dict):
                details.extend(function_map.values())
            else:
                details.extend(function_map)
        else:
            details.append(result)
        print(f"{program}: exported {min(start + 20, len(functions))}/{len(functions)}")
    return details


def write_c_export(program, details):
    output = [
        "/*",
        f" * Fresh Ghidra MCP export for {program}.",
        " * Evidence only: this is not yet reconstructed source code.",
        " * Language assertion: 68000:BE:32:Macintosh.",
        " */",
        "",
    ]
    for function in details:
        address = function.get("address") or function.get("entry_point") or "unknown"
        name = function.get("name", "unknown")
        output.append(f"/* ---- {program}:{address} {name} ---- */")
        code = function.get("decompiled_code")
        if isinstance(code, dict):
            code = code.get("code") or json.dumps(code, indent=2)
        output.append(code or "/* decompilation unavailable */")
        output.append("")
    stem = program.removesuffix(".bin")
    (HERE / f"{stem}.c").write_text("\n".join(output), encoding="utf-8")


def main():
    selected_programs = sys.argv[1:] or PROGRAMS
    unknown_programs = sorted(set(selected_programs) - set(PROGRAMS))
    if unknown_programs:
        raise SystemExit("unknown program(s): " + ", ".join(unknown_programs))
    partial_export = bool(sys.argv[1:])
    exported_count = 0
    manifest = {
        "generated_at": datetime.now(timezone.utc).isoformat(),
        "server": request("/mcp/instance_info"),
        "programs": [],
    }
    inventory_rows = [
        "program\taddress\tname\txrefs\tcustom_name\tsignature\tlanguage_id\tvariant"
    ]

    for program in selected_programs:
        metadata = request("/get_metadata", {"program": program})
        language = request(
            "/get_language_metadata",
            {
                "program": program,
                "include_registers": "false",
                "include_default_symbols": "false",
            },
        )
        if language["language_id"] != "68000:BE:32:Macintosh":
            raise RuntimeError(f"{program} uses unexpected language {language['language_id']}")

        functions = all_functions(program)
        exported_count += len(functions)
        details = function_details(program, functions)
        detail_by_address = {
            (item.get("address") or item.get("entry_point")): item for item in details
        }

        for function in functions:
            detail = detail_by_address.get(function["address"], {})
            signature = detail.get("signature", "")
            if isinstance(signature, dict):
                signature = signature.get("signature", json.dumps(signature, sort_keys=True))
            inventory_rows.append(
                "\t".join(
                    [
                        program,
                        function["address"],
                        function["name"],
                        str(function.get("xref_count", 0)),
                        str(not function["name"].startswith(("FUN_", "mac_CODE"))).lower(),
                        str(signature).replace("\t", " ").replace("\n", " "),
                        language["language_id"],
                        language["variant"],
                    ]
                )
            )

        record = {
            "metadata": metadata,
            "language": language,
            "function_index": functions,
            "functions": details,
        }
        stem = program.removesuffix(".bin")
        (HERE / f"{stem}.json").write_text(
            json.dumps(record, indent=2, sort_keys=True), encoding="utf-8"
        )
        write_c_export(program, details)
        manifest["programs"].append(
            {
                "name": program,
                "size": metadata["total_memory_size"],
                "base_address": metadata["base_address"],
                "function_count": len(functions),
                "language_id": language["language_id"],
                "variant": language["variant"],
            }
        )

    if not partial_export:
        (HERE / "manifest.json").write_text(
            json.dumps(manifest, indent=2, sort_keys=True), encoding="utf-8"
        )
        (HERE / "function-inventory.tsv").write_text(
            "\n".join(inventory_rows) + "\n", encoding="utf-8"
        )
    print(f"exported {exported_count} functions")


if __name__ == "__main__":
    main()

