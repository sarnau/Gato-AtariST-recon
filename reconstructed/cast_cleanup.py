#!/usr/bin/env python3
"""Remove value-neutral decompiler casts from generated C source."""

from __future__ import annotations

import json
import subprocess
from pathlib import Path

SRC = Path(__file__).resolve().parent / "src"     # where gato.h is, for the files in its subdirectories


def _walk(node, parent=None):
    if isinstance(node, dict):
        yield node, parent
        for value in node.values():
            yield from _walk(value, node)
    elif isinstance(node, list):
        for value in node:
            yield from _walk(value, parent)


def redundant_cast_prefixes(path: Path) -> list[tuple[int, int]]:
    """Return source ranges for casts that only perform integer promotion.

    Explicit narrowing, signed-byte interpretation, pointer conversion, and
    unsigned conversion remain intact.  The selected cases have the same value
    under both Lattice C's 32-bit int model and the host syntax checker.
    A cast that is a return statement's whole value stays too: Lattice C warns
    (85) when a return value's type differs from the function's, widening
    included, and the cast states the conversion.
    """
    result = subprocess.run(
        [
            "clang",
            "-std=gnu89",
            "-Wno-everything",
            "-I",
            str(SRC),
            "-Xclang",
            "-ast-dump=json",
            "-fsyntax-only",
            str(path),
        ],
        check=True,
        capture_output=True,
        text=True,
    )
    ast = json.loads(result.stdout)
    ranges: list[tuple[int, int]] = []
    for node, parent in _walk(ast):
        if node.get("kind") != "CStyleCastExpr":
            continue
        if parent is not None and parent.get("kind") == "ReturnStmt":
            continue
        children = node.get("inner", [])
        if not children:
            continue
        child = children[0]
        destination = node.get("type", {}).get("qualType")
        source = child.get("type", {}).get("qualType")
        promote_to_int = destination == "int" and source in {
            "short",
            "char",
            "sbyte",
            "DamageSystem",
        }
        widen_signed_byte = destination == "short" and source in {
            "char",
            "sbyte",
        }
        assignment_conversion = (
            node.get("castKind") == "IntegralCast"
            and parent is not None
            and parent.get("kind") == "BinaryOperator"
            and parent.get("opcode") == "="
            and parent.get("type", {}).get("qualType") == destination
        )
        if not (promote_to_int or widen_signed_byte or assignment_conversion):
            continue
        begin = node.get("range", {}).get("begin", {}).get("offset")
        operand_begin = child.get("range", {}).get("begin", {}).get("offset")
        if begin is not None and operand_begin is not None and begin < operand_begin:
            ranges.append((begin, operand_begin))
    return sorted(set(ranges))


def remove_redundant_casts(path: Path) -> int:
    ranges = redundant_cast_prefixes(path)
    source = path.read_text()
    for begin, end in reversed(ranges):
        source = source[:begin] + source[end:]
    path.write_text(source)
    return len(ranges)
