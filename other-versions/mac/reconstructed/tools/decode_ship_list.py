#!/usr/bin/env python3
"""Decode and losslessly rebuild the Macintosh Ship List data file."""

from pathlib import Path
import argparse
import csv
import struct


ROOT = Path(__file__).resolve().parents[1]
SOURCE = ROOT.parent / "extracted" / "Ship List.data"
TABLE = ROOT / "data" / "ship-list.tsv"
RECORD_SIZE = 38
RECORD_COUNT = 89
CLASS_RANGES = (
    (0, 25, "FREIGHTER"),
    (25, 35, "TANKER"),
    (35, 45, "TROOP_CARRIER"),
    (45, 65, "PT_BOAT"),
    (65, 89, "DESTROYER"),
)


def class_for_index(index):
    for first, end, name in CLASS_RANGES:
        if first <= index < end:
            return name
    raise ValueError("invalid ship index %d" % index)


def decode_records(data):
    if len(data) != RECORD_COUNT * RECORD_SIZE:
        raise ValueError("Ship List must be exactly %d bytes" %
                         (RECORD_COUNT * RECORD_SIZE))
    rows = []
    for index in range(RECORD_COUNT):
        record = data[index * RECORD_SIZE:(index + 1) * RECORD_SIZE]
        tonnage, reserved = struct.unpack(">lh", record[:6])
        name_field = record[6:]
        terminator = name_field.find(b"\0")
        if terminator < 0:
            name_bytes = name_field
            trailing = b""
        else:
            name_bytes = name_field[:terminator]
            trailing = name_field[terminator + 1:]
        rows.append({
            "index": str(index),
            "ship_class": class_for_index(index),
            "tonnage": str(tonnage),
            "reserved": str(reserved),
            "name": name_bytes.decode("mac_roman"),
            "trailing_hex": trailing.hex(),
        })
    return rows


def encode_records(rows):
    if len(rows) != RECORD_COUNT:
        raise ValueError("table must contain %d records" % RECORD_COUNT)
    output = bytearray()
    for expected_index, row in enumerate(rows):
        index = int(row["index"])
        if index != expected_index:
            raise ValueError("expected index %d, found %d" %
                             (expected_index, index))
        expected_class = class_for_index(index)
        if row["ship_class"] != expected_class:
            raise ValueError("index %d must have class %s" %
                             (index, expected_class))
        name = row["name"].encode("mac_roman")
        trailing = bytes.fromhex(row["trailing_hex"])
        name_field = name + b"\0" + trailing
        if len(name_field) != 32:
            raise ValueError("index %d name field is %d bytes, expected 32" %
                             (index, len(name_field)))
        output.extend(struct.pack(">lh", int(row["tonnage"]),
                                  int(row["reserved"])))
        output.extend(name_field)
    return bytes(output)


def write_table(rows, path):
    path.parent.mkdir(parents=True, exist_ok=True)
    with path.open("w", encoding="utf-8", newline="") as output:
        writer = csv.DictWriter(
            output,
            fieldnames=("index", "ship_class", "tonnage", "reserved",
                        "name", "trailing_hex"),
            delimiter="\t",
            lineterminator="\n",
        )
        writer.writeheader()
        writer.writerows(rows)


def read_table(path):
    with path.open(encoding="utf-8", newline="") as source:
        return list(csv.DictReader(source, delimiter="\t"))


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--decode", action="store_true",
                        help="regenerate the readable TSV from Ship List.data")
    parser.add_argument("--verify", action="store_true",
                        help="require the TSV to rebuild the original exactly")
    args = parser.parse_args()
    if not args.decode and not args.verify:
        parser.error("select --decode or --verify")

    original = SOURCE.read_bytes()
    if args.decode:
        write_table(decode_records(original), TABLE)
        print("decoded %d Ship List records to %s" % (RECORD_COUNT, TABLE))
    if args.verify:
        rebuilt = encode_records(read_table(TABLE))
        if rebuilt != original:
            difference = next(
                index for index, pair in enumerate(zip(rebuilt, original))
                if pair[0] != pair[1]
            )
            raise AssertionError("Ship List differs at offset 0x%04x" % difference)
        rows = decode_records(rebuilt)
        if any(int(row["reserved"]) != 0 for row in rows):
            raise AssertionError("nonzero Ship List reserved field")
        print("Ship List table matches all %d records and %d bytes" %
              (len(rows), len(rebuilt)))


if __name__ == "__main__":
    main()
