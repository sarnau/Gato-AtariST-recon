#!/usr/bin/env python3
"""Decode and losslessly rebuild the classic Macintosh CODE 0 and CODE 255.

CODE 0 is the Segment Loader header and A5 jump/symbol table.  This linker also
puts external data-symbol offsets in otherwise normal eight-byte table slots.
CODE 255 is the Mac C global-data initializer consumed by CODE1:_DataInit.
"""

from pathlib import Path
import argparse
import ast
import csv
import json
import re
import struct


ROOT = Path(__file__).resolve().parents[1]
MAC = ROOT.parent
ANALYSIS = MAC / "analysis"
SEGMENTS = ANALYSIS / "segments"
DATA = ROOT / "data" / "code-resources"


def verified_function_names():
    source = (ANALYSIS / "macintosh-current" / "apply_verified_names.py").read_text()
    module = ast.parse(source)
    rows = None
    for node in module.body:
        if isinstance(node, ast.Assign):
            for target in node.targets:
                if isinstance(target, ast.Name) and target.id == "NAMES":
                    rows = ast.literal_eval(node.value)
    if rows is None:
        raise ValueError("NAMES was not found in apply_verified_names.py")
    names = {(int(program[4:-4]), offset): name
             for program, offset, name, unused_evidence in rows}
    names.update({
        (1, 0x0000): "START",
        (1, 0x002e): "__GetGlobals",
        (1, 0x0112): "CatchSignal",
    })
    return names


def a5_symbol_names():
    source = (ANALYSIS / "macintosh-current" / "ghidra_scripts" /
              "ApplyGatoMacA5Globals.java").read_text()
    names = {}
    for value, name in re.findall(r'add\(-0x([0-9a-f]+), "([^"]+)"\);', source):
        names.setdefault(-int(value, 16), name)
    for index in range(12):
        names[-0x1510 + index * 4] = "hit_region_handles_%d" % index
    names[-0x0104] = "QD"
    return names


def decode_code0(data):
    if len(data) < 16 or (len(data) - 16) % 8:
        raise ValueError("CODE 0 has an invalid size")
    above_a5, globals_size, table_size, table_offset = struct.unpack(">4I", data[:16])
    if table_size != len(data) - 16:
        raise ValueError("CODE 0 table size does not match the resource")
    function_names = verified_function_names()
    data_names = a5_symbol_names()
    entries = []
    for index, position in enumerate(range(16, len(data), 8)):
        target, push_opcode, segment, loadseg_trap = struct.unpack(
            ">4H", data[position:position + 8])
        signed_target = target - 0x10000 if target & 0x8000 else target
        if push_opcode != 0x3f3c or loadseg_trap != 0xa9f0:
            raise ValueError("invalid unloaded table slot %d" % index)
        if signed_target < 0:
            kind = "data"
            symbol = data_names.get(signed_target)
        else:
            kind = "function"
            symbol = function_names.get((segment, target))
        if symbol is None:
            raise ValueError("unidentified CODE 0 slot %d (%d:%04x)" %
                             (index, segment, target))
        entries.append({
            "index": index,
            "a5_offset": table_offset + index * 8,
            "kind": kind,
            "segment": segment,
            "target": signed_target,
            "target_hex": "%04X" % target,
            "symbol": symbol,
            "push_opcode": "%04X" % push_opcode,
            "loadseg_trap": "%04X" % loadseg_trap,
        })
    return {
        "above_a5_size": above_a5,
        "application_globals_size": globals_size,
        "jump_table_size": table_size,
        "jump_table_a5_offset": table_offset,
        "entry_count": len(entries),
        "function_entry_count": sum(row["kind"] == "function" for row in entries),
        "data_entry_count": sum(row["kind"] == "data" for row in entries),
        "entries": entries,
    }


RECTS = (
    (-0x15e0, "view_rect"),
    (-0x15d8, "panel_bounds"),
    (-0x15d0, "view_bounds"),
    (-0x15c8, "chart_bounds"),
    (-0x15c0, "gauge_bounds"),
    (-0x15b8, "periscope_bounds"),
    (-0x15b0, "damage_bounds"),
    (-0x15a8, "mini_chart_bounds"),
    (-0x15a0, "gauge_text_bounds"),
)
RECT_FIELDS = ("top", "left", "bottom", "right")


def initializer_symbol(offset):
    if offset == -0x148f:
        return "periscope_mode"
    for base, name in RECTS:
        delta = offset - base
        if 0 <= delta < 8 and delta % 2 == 0:
            return "%s.%s" % (name, RECT_FIELDS[delta // 2])
    return None


def decode_code255(data):
    if len(data) < 6 or (len(data) - 6) % 8:
        raise ValueError("CODE 255 has an invalid size")
    flags, quickdraw_size, application_size = struct.unpack(">3H", data[:6])
    records = []
    for index, position in enumerate(range(6, len(data), 8)):
        tag, filler, offset, value = struct.unpack(">BBhI", data[position:position + 8])
        width_code = tag & 3
        relocation_code = tag >> 2
        width = {0: 1, 1: 2, 2: 4, 3: 4}[width_code]
        relocation = {0: "absolute", 1: "a5_relative", 2: "code_relative"}.get(
            relocation_code, "code_relative_%d" % relocation_code)
        symbol = initializer_symbol(offset)
        if filler != 0xff or symbol is None:
            raise ValueError("unidentified CODE 255 record %d" % index)
        records.append({
            "index": index,
            "tag": tag,
            "width": width,
            "relocation": relocation,
            "filler": filler,
            "a5_offset": offset,
            "a5_offset_hex": "%04X" % (offset & 0xffff),
            "symbol": symbol,
            "value": value,
        })
    return {
        "flags": flags,
        "flags_hex": "%04X" % flags,
        "initializer_version": flags & 0x7f,
        "uses_separate_globals": bool(flags & 0x0e),
        "quickdraw_globals_size": quickdraw_size,
        "application_globals_size": application_size,
        "total_globals_size": quickdraw_size + application_size,
        "record_count": len(records),
        "records": records,
    }


def encode_code0(value):
    output = bytearray(struct.pack(
        ">4I", value["above_a5_size"], value["application_globals_size"],
        value["jump_table_size"], value["jump_table_a5_offset"]))
    for row in value["entries"]:
        output.extend(struct.pack(
            ">4H", row["target"] & 0xffff, int(row["push_opcode"], 16),
            row["segment"], int(row["loadseg_trap"], 16)))
    return bytes(output)


def encode_code255(value):
    output = bytearray(struct.pack(
        ">3H", value["flags"], value["quickdraw_globals_size"],
        value["application_globals_size"]))
    for row in value["records"]:
        output.extend(struct.pack(
            ">BBhI", row["tag"], row["filler"], row["a5_offset"], row["value"]))
    return bytes(output)


def write_outputs():
    DATA.mkdir(parents=True, exist_ok=True)
    code0 = decode_code0((SEGMENTS / "CODE0.bin").read_bytes())
    code255 = decode_code255((SEGMENTS / "CODE255.bin").read_bytes())
    (DATA / "CODE0.json").write_text(json.dumps(code0, indent=2) + "\n")
    (DATA / "CODE255.json").write_text(json.dumps(code255, indent=2) + "\n")
    with (DATA / "CODE0.tsv").open("w", newline="") as stream:
        writer = csv.writer(stream, delimiter="\t", lineterminator="\n")
        writer.writerow(("index", "a5_offset", "kind", "segment", "target", "symbol"))
        for row in code0["entries"]:
            writer.writerow((row["index"], "0x%04X" % row["a5_offset"], row["kind"],
                             row["segment"], row["target_hex"], row["symbol"]))
    with (DATA / "CODE255.tsv").open("w", newline="") as stream:
        writer = csv.writer(stream, delimiter="\t", lineterminator="\n")
        writer.writerow(("index", "width", "relocation", "a5_offset", "symbol", "value"))
        for row in code255["records"]:
            writer.writerow((row["index"], row["width"], row["relocation"],
                             row["a5_offset_hex"], row["symbol"], row["value"]))


def verify_outputs():
    for number, decoder, encoder in (
            (0, decode_code0, encode_code0), (255, decode_code255, encode_code255)):
        original = (SEGMENTS / ("CODE%d.bin" % number)).read_bytes()
        decoded = decoder(original)
        rebuilt = encoder(decoded)
        if rebuilt != original:
            raise AssertionError("CODE %d decoder did not round-trip" % number)
        path = DATA / ("CODE%d.json" % number)
        if not path.exists() or encoder(json.loads(path.read_text())) != original:
            raise AssertionError("generated CODE %d JSON does not rebuild the resource" % number)
    print("CODE 0 and CODE 255 decode and rebuild byte-for-byte")


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("command", choices=("decode", "verify"))
    args = parser.parse_args()
    if args.command == "decode":
        write_outputs()
        verify_outputs()
    else:
        verify_outputs()


if __name__ == "__main__":
    main()
