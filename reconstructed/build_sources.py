#!/usr/bin/env python3
"""Build readable C modules from export_ghidra.py's lossless JSON corpus.

Writes one file per group in source_groups.py, by default into regenerated/
(not tracked), where it can be compared with src/: the files in src/ have been
edited by hand since, and the generator starts over from Ghidra's export.
--in-place writes into src/ instead.

The static variables that src/ keeps inside functions are globals in Ghidra;
the generator copies their declarations from src/ into the same functions so
the output still compiles against src/gato.h. A file that clang rejects is
written without the cast cleanup, and its first errors are shown.
"""

from __future__ import annotations

import argparse
import json
import re
import subprocess
from pathlib import Path

from cast_cleanup import remove_redundant_casts
from source_groups import MODULES, TOOLBOX_STUBS, banner, read_blocks


ROOT = Path(__file__).resolve().parent.parent
RAW = ROOT / "reconstructed" / "raw"
SRC = ROOT / "reconstructed" / "src"
REGENERATED = ROOT / "reconstructed" / "regenerated"

SUPERSEDED_SOURCES = (
    "startup.c",
    "lattice_runtime.c",
    "vdi_bindings.c",
    "aes_bindings.c",
    "game.c",
    "toolbox.c",
)


def clean(code: str) -> str:
    code = code.strip()
    code = re.sub(r"/\* WARNING: Function: (?:ldiv|lmul|ulmul) replaced with injection: [^*]+ \*/\n?", "", code)
    code = re.sub(
        r" Ghidra\s+can't show these as.*?menus\[m\]\.disabled\[n\]",
        "",
        code,
        flags=re.S,
    )
    code = re.sub(
        r", and Ghidra\s+can't\s+show.*?menus\[m\]\.checked\[item-1\]",
        "",
        code,
        flags=re.S,
    )
    # The original's empty delay loops are DELAY_LOOP in src/ (see gato.h).
    code = re.sub(r"for \((\w+) = 0; \1 < (\d+); \1 = \1 \+ 1\) \{\n\s*\}", r"DELAY_LOOP(\1,\2);", code)
    # Ghidra shows undefined bytes in a structure as field_0xN; the header
    # exports them as arrays pad_0xN[], whose name is already the address.
    code = re.sub(r"&\(([^()]*)\)\.field_0x([0-9a-f]+)", r"(\1).pad_0x\2", code)
    # Ghidra notation for the low 16 bits of a 32-bit Lattice int. Every
    # occurrence in this program is a scalar argument/local and is faithfully
    # expressed by a signed-short cast in ordinary C.
    code = re.sub(r"\b([A-Za-z_][A-Za-z0-9_]*)\._2_2_", r"(short)(\1)", code)
    # Four-byte overlays on the AES/VDI short arrays hold target pointers or
    # long values. Preserve the exact byte offset without Ghidra field syntax.
    code = re.sub(
        r"\b([A-Za-z_][A-Za-z0-9_]*)\._([0-9]+)_4_",
        r"*(unsigned int *)((unsigned char *)(\1) + \2)",
        code,
    )
    code = code.replace(
        "(*fh->handler)(fh,buf,n,0)",
        "((int (*)(DFILE *, void *, int, int))fh->handler)(fh,buf,n,0)",
    ).replace(
        "(*fh->handler)(fh,buf,n,1)",
        "((int (*)(DFILE *, void *, int, int))fh->handler)(fh,buf,n,1)",
    )
    menu_fields = {
        "*(void **)(rez + menu_off + 0x2ae24) = mem;":
            "menus[menu].items[item].text = mem;",
        "**(char **)(j * 8 + i * 0x158 + 0x2ae24)": "*menus[i].items[j].text",
        "*(undefined4 *)(j * 4 + i * 0x158 + 0x2aec4)": "menus[i].disabled[j]",
        "*(undefined4 *)(item * 4 + menu * 0x158 + 0x2aec0)":
            "menus[menu].disabled[item - 1]",
        "**(undefined1 **)(item * 8 + menu * 0x158 + 0x2ae1c)":
            "*menus[menu].items[item - 1].text",
        "*(undefined4 *)(item * 4 + menu * 0x158 + 0x2af10)":
            "menus[menu].checked[item - 1]",
        "**(char **)(i * 8 + menu * 0x158 + 0x2ae24)":
            "*menus[menu].items[i].text",
        "*(char **)(i * 8 + menu * 0x158 + 0x2ae24)":
            "menus[menu].items[i].text",
        "*(int *)(i * 4 + menu * 0x158 + 0x2aec4)": "menus[menu].disabled[i]",
        "*(int *)(item * 4 + menu * 0x158 + 0x2aec4)": "menus[menu].disabled[item]",
        "*(int *)(menu_hit_item * 4 + menu_hit_menu * 0x158 + 0x2aec0)":
            "menus[menu_hit_menu].disabled[menu_hit_item - 1]",
    }
    for expression, field_access in menu_fields.items():
        code = code.replace(expression, field_access)
    halfword_artifacts = {
        "CONCAT22((short)((uint)(pos * 2) >> 0x10),sVar1)": "(int)sVar1",
        "CONCAT22((short)((uint)((short)(pos + 1) * 2) >> 0x10),n_pts)":
            "(int)n_pts",
        "CONCAT22((short)((uint)(pos * 2) >> 0x10),data[pos] + 1)":
            "(int)(short)(data[pos] + 1)",
        "CONCAT22((short)((uint)(j * 2) >> 0x10),data[j] + 1)":
            "(int)(short)(data[j] + 1)",
        "CONCAT22((short)((uint)((short)(j + 1) * 2) >> 0x10),n_pts)":
            "(int)n_pts",
        "CONCAT22((short)((uint)iVar1 >> 0x10),angle)": "(int)angle",
    }
    for expression, value in halfword_artifacts.items():
        code = code.replace(expression, value)
    code = code.replace("void close_dialog(void)", "void close_dialog(Dialog *dialog)")
    code = code.replace("close_dialog();", "close_dialog(dlg_mem);")
    code = code.replace("void do_dialog(void *unused,int *exit_object)",
                        "void do_dialog(Dialog *dialog,int *exit_object)")
    code = code.replace("void * open_dialog(DialogTree tree)",
                        "Dialog * open_dialog(DialogTree tree)")
    if "Dialog * open_dialog(DialogTree tree)" in code:
        code = code.replace("  void *mem;", "  Dialog *mem;")
        code = code.replace("mem = malloc(0x76);", "mem = malloc(sizeof(Dialog));")
    code = code.replace("  void *dlg_mem;", "  Dialog *dlg_mem;")
    if "void init_toolbox(" in code:
        code = code.replace("  int size;\n", "")
        code = code.replace("  int menu_off;\n", "")
        code = code.replace("  void *mem;\n", "")
        code = code.replace("  char *mem2;\n", "")
        code = code.replace("  Rect r;\n", "")
        code = code.replace("  int item;\n", "")
        code = code.replace("  int menu;\n", "")
        code = code.replace("  GrafPort *port;\n", "")
        code = code.replace("  size = 0xce;\n", "")
        code = code.replace("qd = malloc(0xce);", "qd = malloc(sizeof(QDGlobals));")
        code = code.replace("  size = 0x76;\n", "")
        code = code.replace("screen_port = malloc(0x76);",
                            "screen_port = malloc(sizeof(GrafPort));")
        code = re.sub(
            r"  SetRect\(&r,0,0,640,200\);\n"
            r"  \(screen_port->portRect\)\.top = r\.top;\n"
            r"  \(screen_port->portRect\)\.left = r\.left;\n"
            r"  \(screen_port->portRect\)\.right = r\.right;\n"
            r"  port = screen_port;\n"
            r"  \(screen_port->portRect\)\.bottom = r\.bottom;\n"
            r"  \(port->clipRect\)\.top = r\.top;\n"
            r"  \(screen_port->clipRect\)\.left = r\.left;\n"
            r"  \(screen_port->clipRect\)\.right = r\.right;\n"
            r"  \(screen_port->clipRect\)\.bottom = r\.bottom;",
            "  SetRect(&screen_port->portRect,0,0,640,200);\n"
            "  SetRect(&screen_port->clipRect,0,0,640,200);",
            code,
            count=1,
        )
        code = code.replace(
            "      menu_off = i * 0x158;\n"
            "      rez = j * 8;\n"
            "      mem = malloc(50);\n"
            "      menu = i;\n"
            "      item = j;\n"
            "      menus[menu].items[item].text = mem;\n"
            "      mem2 = malloc(2);\n"
            "      menus[menu].items[item].shortcut = mem2;\n"
            "      strcpy(menus[i].items[j].shortcut,\"\");",
            "      menus[i].items[j].text = malloc(50);\n"
            "      menus[i].items[j].shortcut = malloc(2);\n"
            "      strcpy(menus[i].items[j].shortcut,\"\");",
        )
    if "GrafPort * NewPort(" in code:
        code = code.replace("mem = malloc(0x76);", "mem = malloc(sizeof(GrafPort));")
    # A null pointer constant converts directly in typed calls and comparisons.
    # Retain the pointer casts passed through gemdos's variadic interface.
    code = re.sub(r"== \((?:void|char) \*\)0x0", "== 0", code)
    code = code.replace("do_dialog((void *)0x0,", "do_dialog(0,")
    code = code.replace("do_dialog(0,&exit_object);",
                        "do_dialog(dlg_mem,&exit_object);")
    code = code.replace("graf_mouse(ARROW,(MFORM *)0x0)", "graf_mouse(ARROW,0)")
    if "void resolve_ship_contacts(" in code:
        # This value is a 0..11 direction sector, not a character.  Ghidra
        # rendered the byte-sized switch table as character constants.
        code = re.sub(
            r"switch\(\(char\)\((.*?)\)\) \{",
            r"switch(\1) {",
            code,
            count=1,
            flags=re.S,
        )
        sector_cases = {
            r"case '\0':": "case 0:",
            r"case '\x01':": "case 1:",
            r"case '\x02':": "case 2:",
            r"case '\x03':": "case 3:",
            r"case '\x04':": "case 4:",
            r"case '\x05':": "case 5:",
            r"case '\x06':": "case 6:",
            r"case '\a':": "case 7:",
            r"case '\b':": "case 8:",
            r"case '\t':": "case 9:",
            r"case '\n':": "case 10:",
            r"case '\v':": "case 11:",
        }
        for character_case, integer_case in sector_cases.items():
            code = code.replace(character_case, integer_case)
    if "void handle_ctrl_key(" in code:
        code = re.sub(
            r"/\* Ctrl\+key shortcuts:.*\}\s*$",
            """/* Ctrl+key shortcuts select their corresponding menu command. */

void handle_ctrl_key(GameState *gs,long key)

{
  menu_hit_menu = MENU_NONE;
  switch (key) {
  case CTRL_D:
    menu_hit_menu = MENU_SPECIAL;
    menu_hit_item = 1;
    break;
  case CTRL_V:
    menu_hit_menu = MENU_MISSION;
    menu_hit_item = 2;
    break;
  case CTRL_M:
    menu_hit_menu = MENU_MISSION;
    menu_hit_item = 1;
    break;
  case CTRL_S:
    menu_hit_menu = MENU_SETTINGS;
    menu_hit_item = 2;
    break;
  case CTRL_L:
    menu_hit_menu = MENU_SETTINGS;
    menu_hit_item = 1;
    break;
  case CTRL_T:
    menu_hit_menu = MENU_REPORTS;
    menu_hit_item = 4;
    break;
  case CTRL_E:
    menu_hit_menu = MENU_REPORTS;
    menu_hit_item = 2;
    break;
  case CTRL_R:
    menu_hit_menu = MENU_REPORTS;
    menu_hit_item = 1;
    break;
  case CTRL_Q:
    menu_hit_menu = MENU_FILE;
    menu_hit_item = 9;
    break;
  case CTRL_N:
    menu_hit_menu = MENU_FILE;
    menu_hit_item = 1;
    break;
  default:
    break;
  }
  if (menu_hit_menu != MENU_NONE) {
    if (menus[menu_hit_menu].disabled[menu_hit_item - 1] == 0) {
      xbios(Giaccess,psg_mixer,0x87);
      handle_menu_command(0,gs);
      if (menu_hit_menu != MENU_MISSION) {
        HiliteMenu(MENU_DESK);
      }
    }
    else {
      menu_hit_menu = MENU_NONE;
    }
  }
}""",
            code,
            count=1,
            flags=re.S,
        )
    if "int draw_metafile(" in code:
        code = re.sub(
            r"    iVar2 = (?:\(int\))?opcode;\n"
            r"    i = 0xe8;\n"
            r"    do \{.*?"
            r"/\* WARNING: Switch is manually overridden \*/\n"
            r"    switch\(iVar3\) \{",
            "    iVar2 = opcode;\n    switch (opcode) {",
            code,
            count=1,
            flags=re.S,
        )
        opcode_cases = {
            "8": "11",
            "0x10": "129",
            "0x18": "114",
            "0x20": "113",
            "0x28": "112",
            "0x30": "108",
            "0x38": "107",
            "0x40": "106",
            "0x48": "104",
            "0x50": "39",
            "0x58": "32",
            "0x60": "25",
            "0x68": "24",
            "0x70": "23",
            "0x78": "22",
            "0x80": "21",
            "0x88": "20",
            "0x90": "19",
            "0x98": "18",
            "0xa0": "17",
            "0xa8": "16",
            "0xb0": "15",
            "0xb8": "14",
            "0xc0": "13",
            "200": "12",
            "0xd0": "9",
            "0xd8": "8",
            "0xe0": "7",
            "0xe8": "6",
        }
        for table_offset, opcode in opcode_cases.items():
            code = re.sub(
                rf"(?m)^    case {re.escape(table_offset)}:$",
                f"    case {opcode}:",
                code,
                count=1,
            )
        code = code.replace(
            "      iVar2 = extraout_D0;\n    }\n  } while( true );",
            "      iVar2 = extraout_D0;\n      break;\n"
            "    default:\n      goto next_record;\n"
            "    }\n  } while( true );",
            1,
        )
        code = code.replace("int draw_metafile(", "void draw_metafile(", 1)
        code = re.sub(r"(?m)^  int extraout_D0(?:_[0-9]+)?;\n", "", code)
        code = re.sub(r"(?m)^\s*iVar2 = extraout_D0(?:_[0-9]+)?;\n", "", code)
        code = code.replace("        return iVar2;", "        return;")
        code = re.sub(r"(?m)^  iVar2 = 0;\n", "", code, count=1)
        code = re.sub(r"(?m)^      iVar2 = (?:\(int\))?sVar1;\n", "", code, count=1)
        code = re.sub(r"(?m)^        iVar2 = (?:\(int\))?n_pts;\n", "", code, count=1)
        code = code.replace(
            "for (i = 0; iVar2 = n_pts * 2, i < iVar2; i = i + 2)",
            "for (i = 0; i < n_pts * 2; i = i + 2)",
        )
        code = re.sub(
            r"for \(i = 0; iVar2 = (?:\(int\))?n_ints, i < iVar2; i = i \+ 1\)",
            "for (i = 0; i < n_ints; i = i + 1)",
            code,
        )
        code = re.sub(r"(?m)^    iVar2 = opcode;\n", "", code, count=1)
        code = re.sub(r"(?m)^\s*iVar2 = i(?: \* 4)?;\n", "", code)
        code = code.replace("        case 9:\n        }",
                            "        case 9:\n          break;\n        }")
        result_ignored = (
            "vst_effects", "vsf_perimeter", "vswr_mode", "vsf_color",
            "vsf_style", "vsf_interior", "vst_color", "vst_font",
            "vsm_color", "vsm_height", "vsm_type", "vsl_color",
            "vsl_width", "vsl_type", "vst_rotation",
        )
        for function in result_ignored:
            code = re.sub(
                rf"(?m)^(\s*)iVar2 = ({function}\([^;]*\));$",
                r"\1\2;",
                code,
            )
        local_names = {
            "sVar1": "opcode_plus_one",
            "iVar2": "target_size",
            "iVar3": "source_size",
            "i": "index",
            "sStack_23c": "horizontal_alignment_out",
            "sStack_23e": "vertical_alignment_out",
            "ints": "intin",
            "pts": "ptsin",
            "tag": "subopcode",
            "n_ints": "intin_count",
            "n_pts": "point_count",
            "pos": "data_pos",
        }
        for old_name, new_name in local_names.items():
            code = re.sub(rf"\b{old_name}\b", new_name, code)
        code = code.replace("  short done;", "  bool done;")
        code = code.replace("  done = 0;", "  done = false;")
        code = code.replace("      if (done != 0) {", "      if (done) {")
        code = code.replace("        done = 1;", "        done = true;")
        code = code.replace("} while ((done != 0) ||", "} while (done ||")
        code = code.replace("  short opcode_plus_one;\n", "")
        code = code.replace(
            "      opcode_plus_one = data[data_pos] + 1;\n"
            "      if (opcode_plus_one == 0) {",
            "      if (opcode == -1) {",
        )
        code = code.replace("  int index;", "  int index;\n  int gdp_opcode;")
        code = code.replace(
            "      index = subopcode + -1;\n"
            "      if ((0 < subopcode) && (index < 10)) {\n"
            "        switch(index) {",
            "      gdp_opcode = subopcode - 1;\n"
            "      if ((0 < subopcode) && (gdp_opcode < 10)) {\n"
            "        switch (gdp_opcode) {",
        )
        code = re.sub(
            r"\s*target_size = (?:\(int\))?\(pic->frame\)\.left;\n"
            r"\s*if \(\(r->left == target_size\) && \(pic->left != target_size\)\) \{",
            "\n                  if ((r->left == (pic->frame).left) &&\n"
            "                     (pic->left != (pic->frame).left)) {",
            code,
        )
        code = re.sub(
            r"\s*target_size = (?:\(int\))?\(pic->frame\)\.top;\n"
            r"\s*if \(\(r->top == target_size\) && \(pic->top != target_size\)\) \{",
            "\n                  if ((r->top == (pic->frame).top) &&\n"
            "                     (pic->top != (pic->frame).top)) {",
            code,
        )
    if "short isin(int degrees)" in code:
        code = re.sub(
            r"short isin\(int degrees\)\n\n\{.*\}\s*$",
            """short isin(int degrees)

{
  degrees %= 360;
  if (degrees < 0) {
    degrees += 360;
  }
  if (degrees <= 90) {
    return sin_table[degrees];
  }
  if (degrees <= 180) {
    return sin_table[180 - degrees];
  }
  if (degrees <= 270) {
    return -sin_table[degrees - 180];
  }
  return -sin_table[360 - degrees];
}""",
            code,
            flags=re.S,
        )
    # Falling off the end of a void function is equivalent and is clearer
    # than the decompiler's mechanically emitted terminal bare return.  Keep
    # earlier bare returns, which still express real control flow.
    code = re.sub(r"\n  return;\n}\s*$", "\n}", code)
    return code


def function_statics() -> dict[str, list[str]]:
    """The static declarations at the top of each function in src/, by function name."""
    statics: dict[str, list[str]] = {}
    for path in SRC.rglob("*.c"):
        for _, name, block in read_blocks(path.read_text()):
            lines = block.splitlines()
            start = next((i for i, line in enumerate(lines) if line == "{"), None)
            if start is None:
                continue
            found, open_init = [], False
            for line in lines[start + 1:]:
                if open_init:  # an initializer over several lines, up to its "};"
                    found.append(line)
                    open_init = not line.rstrip().endswith("};")
                    continue
                if not line.startswith("  static "):
                    break
                found.append(line)
                open_init = not re.sub(r"/\*.*?\*/", "", line).rstrip().endswith(";")
            if found:
                statics[name] = found
    return statics


def src_signatures() -> dict[str, str]:
    """Each src/ function's heading, the text between its address comment and its body."""
    out = {}
    for path in SRC.rglob("*.c"):
        for _, name, block in read_blocks(path.read_text()):
            head, brace, _ = block.partition("\n{\n")
            if brace and head.startswith("/* Ghidra address"):
                out[name] = head.split("\n", 1)[1]
    return out


def src_names() -> dict[int, str]:
    """The function name src/ uses at each Ghidra address."""
    return {address: name for path in SRC.rglob("*.c") for address, name, _ in read_blocks(path.read_text())}


def add_statics(code: str, lines: list[str]) -> str:
    head, brace, body = code.partition("\n{\n")
    assert brace, "no function body"
    return head + brace + "".join(line + "\n" for line in lines) + body


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    parser.add_argument("--in-place", action="store_true", help="write into src/, replacing the hand-edited files")
    out = SRC if parser.parse_args().in_place else REGENERATED
    statics = function_statics()
    signatures = src_signatures()
    manifest = json.loads((RAW / "manifest.json").read_text())
    # Functions renamed in src/ after the export: rename them, calls included.
    current = src_names()
    renamed = {e["name"]: current[int(e["address"], 16)] for e in manifest
               if current.get(int(e["address"], 16), e["name"]) != e["name"]}
    rename = re.compile(r"\b(%s)\b" % "|".join(map(re.escape, renamed))) if renamed else None
    items = []
    for entry in manifest:
        address = int(entry["address"], 16)
        payload = json.loads((ROOT / entry["raw_file"]).read_text())
        code = clean(payload["decompiled"])
        name = renamed.get(entry["name"], entry["name"])
        if rename:
            code = rename.sub(lambda m: renamed[m.group(1)], code)
        # The parameter and return types in src/ were fixed by hand after the
        # export; take the heading from there so the body sees the same types.
        if name in signatures and "\n{\n" in code:
            code = signatures[name] + "\n{\n" + code.partition("\n{\n")[2]
        if name in statics:
            code = add_statics(code, statics[name])
        items.append((address, name, code))

    out.mkdir(parents=True, exist_ok=True)
    for filename in SUPERSEDED_SOURCES:
        path = out / filename
        if path.exists():
            path.unlink()
    failed = 0
    by_name = {name: (address, name, code) for address, name, code in items}
    stubs = """/* Known single-RTS functions not created as Ghidra Function objects. */
void unused_empty_1(void) { } /* 0x000119f6 */
void unused_empty_2(void) { } /* 0x00012266 */
void unused_empty_3(void) { } /* 0x0001226e */
void unused_empty_4(void) { } /* 0x00012276 */
void unused_empty_5(void) { } /* 0x0001227e */
"""
    for groups in MODULES.values():
        for filename, description, names in groups:
            selected = sorted(by_name.pop(name) for name in names)
            blocks = [f"/* Ghidra address 0x{address:08x}: {name} */\n{code}\n" for address, name, code in selected]
            if filename == TOOLBOX_STUBS:
                blocks.append(stubs)
            source_path = out / filename
            source_path.parent.mkdir(parents=True, exist_ok=True)
            source_path.write_text(banner(filename, description) + "\n".join(blocks))
            try:
                casts_removed = remove_redundant_casts(source_path)
            except subprocess.CalledProcessError as error:
                failed += 1
                errors = [line for line in error.stderr.splitlines() if " error: " in line]
                print(f"{filename}: {len(selected)} decompiled functions; clang rejects it, casts kept:")
                for line in errors[:5]:
                    print("    " + line.replace(str(out) + "/", ""))
                continue
            print(
                f"{filename}: {len(selected)} decompiled functions; "
                f"{casts_removed} redundant casts removed"
            )
    # What is left is startup, C runtime and GEM bindings, linked from the
    # Lattice libraries rather than kept in src/.
    print(f"{len(by_name)} library functions not written (see README)")
    if renamed:
        print(f"{len(renamed)} functions renamed in src/ since the export")
    if out != SRC:
        print(f"written to {out.relative_to(ROOT)}; compare with: diff -r reconstructed/src reconstructed/regenerated")
    if failed:
        print(f"{failed} file(s) do not compile against src/gato.h: the export in raw/ predates "
              "fixes made in Ghidra since; re-export with export_ghidra.py while Ghidra is open")

if __name__ == "__main__":
    main()
