#!/usr/bin/env python3
"""Inventory the verified effects of every A-line trap in fresh exports."""

from collections import Counter, defaultdict
from pathlib import Path
import json
import re

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
SINC = ROOT / "analysis/ghidra-mac68k/data/languages/mac_traps.sinc"
HEADER = ROOT / "reconstructed/src/mac_toolbox.h"


def trap_names():
    text = SINC.read_text(encoding="utf-8")
    return {
        int(word, 16): name
        for name, word in re.findall(r"^:_([A-Za-z0-9_]+) is op015=0x([0-9a-fA-F]{4})", text, re.M)
    }


def prototypes():
    text = re.sub(r"/\*.*?\*/", "", HEADER.read_text(encoding="utf-8"), flags=re.S)
    text = re.sub(r"^\s*#.*$", "", text, flags=re.M)
    logical = re.sub(r"\s+", " ", text)
    result = {}
    for declaration in logical.split(";"):
        declaration = declaration.strip()
        match = re.search(r"(?:^| )([A-Za-z_][A-Za-z0-9_]*)\s*\(([^;{}]*)\)$", declaration)
        if match and not declaration.startswith("typedef"):
            result[match.group(1)] = declaration + ";"
    return result


def type_size(type_name):
    type_name = type_name.strip()
    if type_name == "void":
        return 0
    if "*" in type_name or type_name in {
        "Ptr", "Handle", "GrafPtr", "WindowPtr", "DialogPtr", "PicHandle",
        "MenuHandle", "RgnHandle", "ProcPtr", "Pattern"
    }:
        return 4
    if type_name in {"MacLong", "long", "Fixed", "Point"}:
        return 4
    return 2


def pascal_stack_model(prototype):
    if not prototype:
        return None
    match = re.match(r"(.+?)\s+[A-Za-z_]\w*\((.*)\);$", prototype)
    if not match:
        return None
    result_type, arguments = match.groups()
    argument_bytes = 0
    if arguments.strip() != "void":
        for argument in arguments.split(","):
            argument = argument.strip()
            argument_type = re.sub(r"\s+[A-Za-z_]\w*(?:\[.*\])?$", "", argument)
            argument_bytes += type_size(argument_type)
    return argument_bytes, type_size(result_type)


def effect(word, name, prototype):
    if name == "ExitToShell":
        return "nonreturn", "terminates the process; no fallthrough"
    if name == "LoadSeg":
        return "segment-loader", "segment number on stack; loads and dispatches a CODE segment"
    if word < 0xA800:
        if name in {"Open", "Close", "Read", "Write", "Eject", "SetFPos", "SetFilType"}:
            detail = "A0 parameter block input; D0.w OSErr output; parameter-block memory may change"
        elif name == "NewPtr":
            detail = "D0.l allocation size input; A0 pointer result; memory-manager state changes"
        elif name in {"DisposPtr", "HLock", "HUnlock", "SetGrowZone"}:
            detail = "register input; memory-manager state changes"
        elif name in {"FreeMem", "CompactMem", "PurgeMem", "GetHandleSize"}:
            detail = "register ABI with D0/A0 result or input as defined by Memory Manager"
        else:
            detail = "OS register/parameter-block ABI; D0/D1/A0/A1 are volatile"
        return "os-register", detail
    signature = prototype or "no recovered direct wrapper prototype"
    stack = pascal_stack_model(prototype)
    stack_text = ""
    if stack:
        stack_text = "%d argument bytes; %d-byte result slot; " % stack
    return "toolbox-pascal", "Pascal stack ABI; " + stack_text + \
        "D0/D1/A0/A1 volatile; " + signature


def main():
    names = trap_names()
    protos = prototypes()
    occurrences = defaultdict(list)
    section = None
    for cfile in sorted(HERE.glob("CODE*.c")):
        for line_number, line in enumerate(cfile.read_text(encoding="utf-8").splitlines(), 1):
            marker = re.match(r"/\* ---- (CODE\d+\.bin):([0-9a-fA-F]+) ([^ ]+) ---- \*/", line)
            if marker:
                section = {"program": marker.group(1), "address": marker.group(2), "function": marker.group(3)}
            for raw in re.findall(r"__m68k_trap\(0x([0-9a-fA-F]{4})\)", line):
                word = int(raw, 16)
                item = dict(section or {"program": cfile.stem + ".bin", "address": "", "function": ""})
                item["line"] = line_number
                occurrences[word].append(item)

    rows = []
    for word, sites in sorted(occurrences.items()):
        name = names.get(word, "MacTrap_%04X" % word)
        abi, details = effect(word, name, protos.get(name))
        rows.append({
            "trap_word": "0x%04x" % word, "name": name, "abi": abi,
            "effects": details, "prototype": protos.get(name),
            "occurrences": len(sites), "functions": sorted({s["function"] for s in sites}),
            "sites": sites,
        })

    summary = Counter(row["abi"] for row in rows for _ in range(row["occurrences"]))
    payload = {"unique_traps": len(rows), "trap_instructions": sum(summary.values()),
               "abi_occurrences": dict(sorted(summary.items())), "traps": rows}
    live_path = HERE / "live-trap-audit.json"
    if live_path.exists():
        live = json.loads(live_path.read_text(encoding="utf-8"))
        exported_counts = Counter(
            (site["program"], site["function"], row["trap_word"])
            for row in rows for site in row["sites"]
        )
        live_counts = Counter(
            (site["program"], site["function"], site["trap_word"].lower())
            for site in live["sites"]
        )
        live_addresses = defaultdict(list)
        for site in live["sites"]:
            key = (site["program"], site["function"],
                   site["trap_word"].lower())
            live_addresses[key].append(site["address"])
        payload["live_trap_instructions"] = live["trap_instructions"]
        payload["decompiler_omissions"] = []
        for key in sorted(live_counts):
            omitted = live_counts[key] - exported_counts[key]
            if omitted <= 0:
                continue
            program, function, trap_word = key
            payload["decompiler_omissions"].append({
                "program": program,
                "function": function,
                "trap_word": trap_word,
                "name": names.get(int(trap_word, 16),
                                  "MacTrap_%04X" % int(trap_word, 16)),
                "omitted_count": omitted,
                "live_address_candidates": sorted(live_addresses[key]),
            })
        payload["decompiler_omission_count"] = sum(
            row["omitted_count"] for row in payload["decompiler_omissions"])
        payload["decompiler_only"] = []
        for key in sorted(exported_counts):
            extra = exported_counts[key] - live_counts[key]
            if extra <= 0:
                continue
            program, function, trap_word = key
            payload["decompiler_only"].append({
                "program": program,
                "function": function,
                "trap_word": trap_word,
                "name": names.get(int(trap_word, 16),
                                  "MacTrap_%04X" % int(trap_word, 16)),
                "count": extra,
            })
        payload["decompiler_only_count"] = sum(
            row["count"] for row in payload["decompiler_only"])
    else:
        payload["live_trap_instructions"] = None
        payload["decompiler_omissions"] = None
        payload["decompiler_omission_count"] = None
        payload["decompiler_only"] = None
        payload["decompiler_only_count"] = None
    (HERE / "trap-effect-audit.json").write_text(json.dumps(payload, indent=2) + "\n", encoding="utf-8")

    out = ["# Macintosh trap-effect audit", "",
           "This is a side-effect model, not an invented C-call conversion. OS traps use",
           "their register/parameter-block ABI; Toolbox traps retain their Pascal stack",
           "result slots. This distinction prevents false D0 return values.", "",
           f"- {payload['trap_instructions']} trap instructions",
           f"- {payload['unique_traps']} distinct trap words", "",
           "| Trap | Name | ABI | Uses | Verified effect |", "|---:|---|---|---:|---|"]
    if payload["live_trap_instructions"] is None:
        out[9:9] = [
            "- live/decompiler reconciliation pending a running Ghidra HTTP endpoint",
            "",
        ]
    else:
        out[9:9] = [
            "- %d decoded traps in live Ghidra; %d live sites omitted by "
            "decompilation; %d decompiler-only trap representations" %
            (payload["live_trap_instructions"],
             payload["decompiler_omission_count"],
             payload["decompiler_only_count"]),
            "",
        ]
        insertion = 11
        details = ["## Live/export differences", "",
                   "Live sites absent from the decompiled C:", "",
                   "| Program | Function | Address | Trap |", "|---|---|---:|---|"]
        for row in payload["decompiler_omissions"]:
            details.append("| %s | `%s` | `%s` | `%s` (`%s`) |" %
                           (row["program"], row["function"],
                            ", ".join(row["live_address_candidates"]),
                            row["trap_word"], row["name"]))
        details.extend(["", "Decompiler-only representations introduced by "
                        "typed call overrides rather than literal A-line "
                        "instructions in those function bodies:", "",
                        "| Program | Function | Trap | Uses |",
                        "|---|---|---|---:|"])
        for row in payload["decompiler_only"]:
            details.append("| %s | `%s` | `%s` (`%s`) | %d |" %
                           (row["program"], row["function"], row["trap_word"],
                            row["name"], row["count"]))
        details.extend(["", "## Trap effects", ""])
        out[insertion:insertion] = details
    for row in rows:
        out.append("| `%s` | `%s` | %s | %d | %s |" %
                   (row["trap_word"], row["name"], row["abi"], row["occurrences"],
                    row["effects"].replace("|", "\\|")))
    (HERE / "trap-effect-audit.md").write_text("\n".join(out) + "\n", encoding="utf-8")
    print(json.dumps({k: payload[k] for k in ("unique_traps", "trap_instructions", "abi_occurrences")}, indent=2))


if __name__ == "__main__":
    main()
