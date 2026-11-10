#!/usr/bin/env python3
"""Replay and verify every accepted Mac GATO name and register prototype."""

import json
from pathlib import Path
import urllib.parse
import urllib.request

from apply_verified_names import NAMES, SERVER


HERE = Path(__file__).resolve().parent
SCRIPTS = HERE / "ghidra_scripts"
PROTOTYPE_PROGRAMS = (
    "CODE1.bin", "CODE2.bin", "CODE3.bin", "CODE4.bin", "CODE5.bin",
    "CODE6.bin", "CODE7.bin", "CODE8.bin", "CODE9.bin", "CODE10.bin",
    "CODE11.bin", "CODE12.bin", "CODE13.bin", "CODE14.bin", "CODE15.bin",
)
DATA_PROGRAMS = ("CODE0.bin", "CODE255.bin")


def request(path, program=None, body=None, timeout=300):
    url = SERVER + path
    if program is not None:
        url += "?" + urllib.parse.urlencode({"program": program})
    data = None if body is None else json.dumps(body).encode("utf-8")
    req = urllib.request.Request(
        url,
        data=data,
        method="GET" if data is None else "POST",
        headers={} if data is None else {"Content-Type": "application/json"},
    )
    with urllib.request.urlopen(req, timeout=timeout) as response:
        return json.load(response)


def run_java(program, filename, args=""):
    code = (SCRIPTS / filename).read_text(encoding="utf-8")
    body = {"code": code}
    if args:
        body["args"] = args
    result = request("/run_script_inline", program, body)
    if not result.get("success"):
        raise RuntimeError("%s on %s failed: %r" % (filename, program, result))
    return result.get("console_output", "")


def rename_all():
    results = []
    for program, offset, name, evidence in NAMES:
        result = request(
            "/batch_rename_function_components",
            program,
            {
                "function": hex(0x10000 + offset),
                "function_name": name,
                "parameter_renames": {},
                "local_renames": {},
            },
        )
        if not result.get("success"):
            raise RuntimeError("rename %s:%04x to %s failed: %r" %
                               (program, offset, name, result))
        results.append({"program": program, "offset": "%04X" % offset,
                        "name": name, "evidence": evidence})
    return results


def parse_prototypes(output):
    rows = []
    for line in output.splitlines():
        if not line.startswith("PROTO\t"):
            continue
        _, program, address, name, custom, result, parameters = \
            (line.split("\t", 6) + [""])[:7]
        rows.append({
            "program": program,
            "address": address,
            "name": name,
            "custom_storage": custom == "true",
            "result": result,
            "parameters": parameters,
        })
    return rows


def parse_flows(output):
    rows = []
    for line in output.splitlines():
        if not line.startswith("FLOW\t"):
            continue
        _, program, address, override, instruction, targets = \
            (line.split("\t", 5) + [""])[:6]
        rows.append({
            "program": program,
            "address": address,
            "override": override,
            "instruction": instruction,
            "default_targets": targets.split(",") if targets else [],
        })
    return rows


def parse_data(output):
    rows = []
    for line in output.splitlines():
        if not line.startswith("DATA\t"):
            continue
        fields = (line.split("\t", 7) + [""] * 8)[:8]
        rows.append({
            "program": fields[1], "address": fields[2],
            "symbol": fields[3], "data_type": fields[4],
            "length": int(fields[5]) if fields[5] else None,
            "containing_address": fields[6], "instruction": fields[7],
        })
    return rows


def parse_a5_bindings(output):
    rows = []
    for line in output.splitlines():
        if not line.startswith("A5BIND\t"):
            continue
        _, program, instructions, references = line.split("\t")
        rows.append({"program": program, "instructions": int(instructions),
                     "references": int(references)})
    return rows


def parse_low_memory(output):
    rows = []
    for line in output.splitlines():
        if not line.startswith("LOWMEM\t"):
            continue
        fields = (line.split("\t", 5) + [""] * 6)[:6]
        rows.append({
            "program": fields[1], "address": fields[2],
            "symbol": fields[3], "data_type": fields[4],
            "length": int(fields[5]) if fields[5] else None,
        })
    return rows


def parse_code2_model(output):
    rows = []
    for line in output.splitlines():
        if not line.startswith("CODE2MODEL\t"):
            continue
        fields = (line.split("\t", 6) + [""] * 7)[:7]
        rows.append({
            "kind": fields[1], "address": fields[2], "symbol": fields[3],
            "data_type_or_signature": fields[4],
            "length": int(fields[5]) if fields[5] else None,
        })
    return rows


def main():
    instance = request("/mcp/instance_info")
    # The verified JRdAddr trampoline was previously disassembled but was not
    # a function, so restore it before the common name replay addresses it.
    run_java("CODE2.bin", "EnsureCode2Functions.java")
    renamed = rename_all()

    prototypes = []
    flows = []
    data_units = []
    a5_bindings = []
    low_memory = []
    code2_model = []
    table_dir = str(HERE.parents[1] / "reconstructed" / "data" / "code-resources")
    toolbox_header = str(HERE.parents[1] / "reconstructed" / "src" / "mac_toolbox.h")
    for program in DATA_PROGRAMS + PROTOTYPE_PROGRAMS:
        run_java(program, "SetConsulairCompilerSpec.java")
    for program in DATA_PROGRAMS:
        run_java(program, "TypeCodeResource.java", table_dir)
        run_java(program, "AuditCodeResourceTypes.java")
    for program in PROTOTYPE_PROGRAMS:
        run_java(program, "InstallGatoMacTypes.java")
        if program == "CODE2.bin":
            run_java(program, "DefineCode2LowMemoryGlobals.java")
            run_java(program, "DefineCode2Internals.java")
        run_java(program, "InstallGatoMacA5World.java")
        run_java(program, "LabelGatoMacData.java")
        a5_bindings.extend(parse_a5_bindings(
            run_java(program, "ApplyGatoMacA5Globals.java")))
        run_java(program, "ApplyGatoMacRegisterPrototypes.java")
        if program == "CODE1.bin":
            run_java(program, "SynchronizeConsulairRuntimeSymbols.java")
            run_java(program, "RepairConsulairRuntimeBodies.java")
        run_java(program, "AnnotateMacToolboxTraps.java", toolbox_header)
        if program == "CODE1.bin":
            run_java(program, "ClearReturningRuntimeCallFlowOverrides.java")
            run_java(program, "ModelConsulairRuntimeFlows.java")
        prototypes.extend(parse_prototypes(
            run_java(program, "AuditGatoMacPrototypes.java")))
        flows.extend(parse_flows(
            run_java(program, "AuditGatoMacFlowOverrides.java")))
        data_units.extend(parse_data(run_java(program, "AuditGatoMacData.java")))
        if program == "CODE2.bin":
            low_memory.extend(parse_low_memory(
                run_java(program, "AuditCode2LowMemoryGlobals.java")))
            code2_model.extend(parse_code2_model(
                run_java(program, "AuditCode2Model.java")))

    by_key = {(row["program"], int(row["address"], 16)): row
              for row in prototypes}
    missing = []
    wrong_name = []
    non_custom = []
    for program, offset, name, unused_evidence in NAMES:
        key = (program, 0x10000 + offset)
        row = by_key.get(key)
        if row is None:
            missing.append({"program": program, "offset": "%04X" % offset,
                            "name": name})
        elif row["name"] != name:
            wrong_name.append({"expected": name, "actual": row})
        elif not row["custom_storage"]:
            non_custom.append(row)

    report = {
        "server": instance,
        "renamed_count": len(renamed),
        "prototype_count": len(NAMES) - len(missing) - len(wrong_name),
        "verified_names": renamed,
        "verified_prototypes": [by_key[(program, 0x10000 + offset)]
                                for program, offset, name, evidence in NAMES
                                if (program, 0x10000 + offset) in by_key],
        "missing": missing,
        "wrong_name": wrong_name,
        "non_custom_storage": non_custom,
    }
    (HERE / "ghidra-replay-report.json").write_text(
        json.dumps(report, indent=2) + "\n", encoding="utf-8")
    (HERE / "flow-override-audit.json").write_text(
        json.dumps({"count": len(flows), "overrides": flows}, indent=2) + "\n",
        encoding="utf-8")
    (HERE / "data-model-audit.json").write_text(
        json.dumps({"count": len(data_units), "data_units": data_units}, indent=2) + "\n",
        encoding="utf-8")
    (HERE / "a5-binding-audit.json").write_text(
        json.dumps({"programs": a5_bindings,
                    "instructions": sum(row["instructions"] for row in a5_bindings),
                    "references": sum(row["references"] for row in a5_bindings)},
                   indent=2) + "\n", encoding="utf-8")
    (HERE / "code2-low-memory-audit.json").write_text(
        json.dumps({"count": len(low_memory), "globals": low_memory}, indent=2) + "\n",
        encoding="utf-8")
    (HERE / "code2-model-audit.json").write_text(
        json.dumps({"count": len(code2_model), "items": code2_model}, indent=2) + "\n",
        encoding="utf-8")

    # Save only after every replay/audit request has completed. Saving inside
    # the per-program loop can block the small MCP HTTP worker pool while
    # another script request still owns a program transaction.
    for program in DATA_PROGRAMS + PROTOTYPE_PROGRAMS:
        request("/save_program", program, timeout=120)

    if missing or wrong_name or non_custom:
        raise SystemExit("Ghidra replay verification failed; see ghidra-replay-report.json")
    print("verified %d names and custom-register prototypes" % len(NAMES))
    print("audited %d remaining instruction flow overrides" % len(flows))


if __name__ == "__main__":
    main()
