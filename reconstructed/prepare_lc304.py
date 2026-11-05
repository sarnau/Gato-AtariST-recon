#!/usr/bin/env python3
"""Generate K&R-dialect sources accepted by Lattice C 3.04.

The game's and the toolbox's files in src/ are each joined into one module,
with the functions back in the original's address order (source_groups.py).
"""

from __future__ import annotations

import re
import importlib.util
from pathlib import Path

from source_groups import module_source


ROOT = Path(__file__).resolve().parent.parent
RECON = ROOT / "reconstructed"
BUILD = RECON / "lc304"
HEADERS = BUILD / "HEADERS"


def write_lattice(path: Path, text: str) -> None:
    """Write text using the CRLF records expected by the Atari tools."""
    path.write_bytes(text.replace("\r\n", "\n").replace("\n", "\r\n").encode("latin1"))


def split_params(text: str) -> list[str]:
    result, start, depth = [], 0, 0
    for index, char in enumerate(text):
        if char in "([":
            depth += 1
        elif char in ")]":
            depth -= 1
        elif char == "," and depth == 0:
            result.append(text[start:index].strip())
            start = index + 1
    result.append(text[start:].strip())
    return [item for item in result if item and item != "void"]


def param_name(declaration: str) -> str:
    array = re.search(r"([A-Za-z_]\w*)\s*\[[^]]*\]\s*$", declaration)
    if array:
        return array.group(1)
    pointer = re.search(r"\(\s*\*\s*([A-Za-z_]\w*)\s*\)", declaration)
    if pointer:
        return pointer.group(1)
    match = re.search(r"([A-Za-z_]\w*)\s*$", declaration)
    if not match:
        raise ValueError(f"cannot find parameter name in {declaration!r}")
    return match.group(1)


def knr_definition(match: re.Match[str]) -> str:
    result_type, name, params = match.groups()
    declarations = split_params(params)
    names = ",".join(param_name(item) for item in declarations)
    declared = "".join(f"{item};\n" for item in declarations)
    return f"{result_type} {name}({names})\n{declared}\n{{"


DEFINITION = re.compile(
    r"(?m)^([A-Za-z_][A-Za-z0-9_ *]*?)\s+"
    r"([A-Za-z_$][A-Za-z0-9_$]*)\(([^;\n]*)\)\n\n\{"
)


def convert_source(text: str, destination: Path) -> None:
    text = text.replace('#include "gato.h"', "#include <GATO.H>")
    text = DEFINITION.sub(knr_definition, text)
    text = text.replace("L'", "'")
    text = re.sub(r"\b(0x[0-9a-fA-F]+|[0-9]+)U\b", r"\1", text)
    text = text.replace(
        "*(int *)(menu_hit_item * 4 + menu_hit_menu * 0x158 + 0x2aec0)",
        "menus[menu_hit_menu].disabled[menu_hit_item - 1]",
    )
    replacements = {
        "*(void **)(rez + menu_off + 0x2ae24) = mem;": "menus[menu].items[item].text = mem;",
        "**(char **)(j * 8 + i * 0x158 + 0x2ae24)": "*menus[i].items[j].text",
        "*(undefined4 *)(j * 4 + i * 0x158 + 0x2aec4)": "menus[i].disabled[j]",
        "*(undefined4 *)(item * 4 + menu * 0x158 + 0x2aec0)": "menus[menu].disabled[item - 1]",
        "**(undefined1 **)(item * 8 + menu * 0x158 + 0x2ae1c)": "*menus[menu].items[item - 1].text",
        "*(undefined4 *)(item * 4 + menu * 0x158 + 0x2af10)": "menus[menu].checked[item - 1]",
        "**(char **)(i * 8 + menu * 0x158 + 0x2ae24)": "*menus[menu].items[i].text",
        "*(char **)(i * 8 + menu * 0x158 + 0x2ae24)": "menus[menu].items[i].text",
        "*(int *)(i * 4 + menu * 0x158 + 0x2aec4)": "menus[menu].disabled[i]",
        "*(int *)(item * 4 + menu * 0x158 + 0x2aec4)": "menus[menu].disabled[item]",
        "handle_menu_command(unused,gs);": "handle_menu_command(0,gs);",
    }
    for old, new in replacements.items():
        text = text.replace(old, new)
    write_lattice(destination, text)


def split_game_source() -> list[Path]:
    """Split GAME.C so Lattice never resolves a local BSR beyond 32 KiB."""
    full = (BUILD / "GAME.C").read_text()
    starts = [match.start() for match in re.finditer(r"(?m)^/\* Ghidra address ", full)]
    if not starts:
        raise ValueError("no reconstructed functions found in GAME.C")
    prefix = full[:starts[0]]
    functions = [full[start:end] for start, end in zip(starts, starts[1:] + [len(full)])]
    chunks: list[str] = []
    current = prefix
    # 40 KiB of decompiled C produces under 20 KiB of 68000 text in practice.
    # Cross-chunk calls remain unresolved until LINK and become absolute JSRs.
    for function in functions:
        if len(current) > len(prefix) and len(current) + len(function) > 40000:
            chunks.append(current)
            current = prefix + function
        else:
            current += function
    chunks.append(current)
    paths = []
    for index, chunk in enumerate(chunks):
        path = BUILD / f"GAME{index:02d}.C"
        write_lattice(path, chunk)
        paths.append(path)
    return paths


def convert_header() -> None:
    text = (RECON / "src" / "gato.h").read_text()
    spec = importlib.util.spec_from_file_location("ghidra_types", ROOT / "tools" / "ghidra_types.py")
    module = importlib.util.module_from_spec(spec)
    assert spec.loader is not None
    spec.loader.exec_module(module)
    enum_sizes = {name: size for _, name, size, _ in module.ENUMS}

    def enum_to_scalars(match: re.Match[str]) -> str:
        name, body, alias = match.groups()
        if name != alias:
            raise ValueError(f"enum alias mismatch: {name} != {alias}")
        size = enum_sizes.get(name, 4)
        negative = bool(re.search(r"=\s*-", body))
        scalar = {
            (1, False): "unsigned char", (1, True): "char",
            (2, False): "unsigned short", (2, True): "short",
            (4, False): "int", (4, True): "int",
        }[(size, negative)]
        constants = []
        for item in body.split(","):
            item = item.strip()
            if not item:
                continue
            constant, value = (part.strip() for part in item.split("=", 1))
            constants.append(f"#define {constant} ({value})")
        return "\n".join(constants) + f"\ntypedef {scalar} {name};"

    text = re.sub(
        r"typedef enum ([A-Za-z_]\w*) \{(.*?)\}\s*([A-Za-z_]\w*);",
        enum_to_scalars,
        text,
        flags=re.S,
    )
    for name in enum_sizes:
        text = text.replace(f"enum {name}", name)
    # Lattice 3.04 accepts function declarations but not ANSI argument types.
    text = re.sub(
        r"(?m)^(\/\* [0-9a-f]{8} \*\/\s+[^\n(]+?\s+[A-Za-z_$][A-Za-z0-9_$]*)\([^;\n]*\)(;.*)$",
        r"\1()\2",
        text,
    )
    write_lattice(HEADERS / "GATO.H", text)


def globals_source() -> None:
    text = (RECON / "src" / "globals.c").read_text()
    checks = (
        "typedef char check_MissionHeader[(sizeof(MissionHeader) == 264) ? 1 : -1];\n"
        "typedef char check_ShipSlot[(sizeof(ShipSlot) == 242) ? 1 : -1];\n"
        "typedef char check_Sub[(sizeof(Sub) == 3416) ? 1 : -1];\n"
        "typedef char check_GameState[(sizeof(GameState) == 3658) ? 1 : -1];\n"
    )
    text = text.replace('#include "gato.h"\n', '#include <GATO.H>\n\n' + checks)
    write_lattice(BUILD / "GLOBALS.C", text)

def build_commands(game_sources: list[Path]) -> None:
    modules = [path.stem for path in game_sources]
    commands = []
    for module in modules + ["TOOLBOX", "GLOBALS"]:
        commands.append(f"C:\\LC1.TTP| -n -iC:\\HEADERS\\ {module}")
        commands.append(f"C:\\LC2.TTP| {module}")
    commands.append(
        f"C:\\LINK.TTP| {modules[0]} -with C:\\CGEM -list C:\\GATO.MAP "
        "-nodebug -sym -prog C:\\GATO.PRG"
    )
    control = ["INPUT C:\\LIBS\\STARTUP.BIN", "INPUT *"]
    control += [f"INPUT C:\\{module}.BIN" for module in modules[1:]]
    control += [
        "INPUT C:\\TOOLBOX.BIN",
        "INPUT C:\\GLOBALS.BIN",
        "LIBRARY C:\\LIBS\\CLIB.BIN",
        "LIBRARY C:\\LIBS\\GEMLIB.BIN",
    ]
    write_lattice(BUILD / "CMD.TXT", "\n".join(commands) + "\n")
    write_lattice(BUILD / "CGEM", "\n".join(control) + "\n")


def main() -> None:
    HEADERS.mkdir(parents=True, exist_ok=True)
    legacy_header = HEADERS / "RECONSTR.H"
    if legacy_header.exists():
        legacy_header.unlink()
    convert_header()
    convert_source(module_source("GAME"), BUILD / "GAME.C")
    game_sources = split_game_source()
    convert_source(module_source("TOOLBOX"), BUILD / "TOOLBOX.C")
    globals_source()
    build_commands(game_sources)
    print(f"prepared {len(game_sources)} GAME modules, TOOLBOX.C, GLOBALS.C, headers, and build files")


if __name__ == "__main__":
    main()
