#!/usr/bin/env python3
"""Verify reconstruction coverage and generated-C syntax."""

from __future__ import annotations

import json
import re
import subprocess
from pathlib import Path

from cast_cleanup import redundant_cast_prefixes
from source_groups import MODULES, TOOLBOX_STUBS, module_source, read_blocks


HERE = Path(__file__).resolve().parent
SRC = HERE / "src"
RAW = HERE / "raw"
EXPECTED_DECOMPILED = 397
EXPECTED_EMPTY_STUBS = 5


def main() -> None:
    manifest = json.loads((RAW / "manifest.json").read_text())
    assert len(manifest) == EXPECTED_DECOMPILED, len(manifest)
    assert len({row["address"] for row in manifest}) == EXPECTED_DECOMPILED
    assert all(row["decompiled"] for row in manifest)
    assert len(list(RAW.glob("[0-9]*.json"))) == EXPECTED_DECOMPILED

    sources = sorted(SRC.rglob("*.c"))
    grouped = {path for groups in MODULES.values() for path, _, _ in groups}
    assert {str(path.relative_to(SRC)) for path in sources} == grouped | {"globals.c"}, sources
    for groups in MODULES.values():
        for path, _, names in groups:
            found = [name for _, name, _ in read_blocks((SRC / path).read_text())]
            if path == TOOLBOX_STUBS:
                names = names + ["unused_empty_*"]
            assert sorted(found) == sorted(names), (path, set(found) ^ set(names))
    assert (SRC / "gato.h").is_file()
    assert not (SRC / "reconstructed.h").exists()
    assert not (HERE.parent / "gato.h").exists()
    assert all("CONCAT22" not in path.read_text()
               for path in sources + [SRC / "gato.h"])
    assert all("(uint)(ushort)" not in path.read_text() for path in sources)
    assert all("'\\0'" not in path.read_text() for path in sources)
    header = (SRC / "gato.h").read_text()
    obsolete_declarations = (
        "undefined1",
        "undefined2",
        "undefined3",
        "undefined4",
        "BADSPACEBASE",
        "register_SP",
        "CONCAT11",
        "CONCAT31",
        "int3",
    )
    assert all(name not in header for name in obsolete_declarations)
    assert "__gemtrap" not in header
    assert "#define true 1" in header
    assert all(not re.search(r"(?m)^  return;\n}\s*(?=/\* Ghidra address|/\* Known|$)",
                             path.read_text())
               for path in sources)
    game_source = module_source("GAME")
    toolbox_source = module_source("TOOLBOX")
    assert "void close_dialog(Dialog *dialog)" in toolbox_source
    assert "void do_dialog(Dialog *dialog,int *exit_object)" in toolbox_source
    assert all("close_dialog();" not in path.read_text() for path in sources)
    assert all("do_dialog(0," not in path.read_text() for path in sources)
    assert "Dialog * open_dialog(DialogTree tree)" in toolbox_source
    assert "mem = (Dialog *)malloc(sizeof(Dialog));" in toolbox_source
    assert all("void *dlg_mem" not in path.read_text() for path in sources)
    subprocess.run(
        ["clang", "-std=gnu89", "-Wno-everything", "-I", str(SRC),
         "-x", "c", "-fsyntax-only", "-"],
        input=(
            '#include "gato.h"\n'
            "typedef char dialog_size_must_be_0x76"
            "[(sizeof(Dialog) == 0x76) ? 1 : -1];\n"
        ),
        text=True,
        check=True,
    )
    globals_source = (SRC / "globals.c").read_text()
    globals_part = header.split("/* ---- Globals ---- */", 1)[1]
    required_globals = set()
    for line in globals_part.splitlines():
        match = re.match(r"/\* ([0-9a-f]+) \*/ extern (.+);", line)
        if not match:
            continue
        address = int(match.group(1), 16)
        declaration = match.group(2)
        name_match = re.search(
            r"\b([A-Za-z_$][A-Za-z0-9_$]*)\s*(?:\[[^;]*\])?$",
            declaration,
        )
        if not name_match:
            continue
        name = name_match.group(1)
        program_owned = (
            address in (0x299F2, 0x299F6)
            or 0x29CDE <= address < 0x2A5A2
            or 0x2A8E6 <= address <= 0x2DF52
        )
        if program_owned:
            required_globals.add(name)
    defined_globals = {
        match.group(1)
        for match in re.finditer(
            r"(?m)^[A-Za-z_][^;\n]*?\b([A-Za-z_$][A-Za-z0-9_$]*)"
            r"\s*(?:\[[^]]*\])?\s*(?:=|;)",
            globals_source,
        )
    }
    # Globals that only one function uses are statics in it, with the original's address as a comment.
    function_statics = {}
    for match in re.finditer(r"(?m)^  static [^=;\n]*?\b([A-Za-z_$][A-Za-z0-9_$]*)\s*(?:\[[^]]*\])?\s*[=;][^\n]*",
                             game_source + toolbox_source):
        if "/* not in the original */" in match.group(0):   # delay_loop's, for GATO_TIMED_DELAYS
            continue
        address = re.search(r"/\* ([0-9a-f]{8})", match.group(0))
        assert address, match.group(0)
        function_statics[match.group(1)] = int(address.group(1), 16)
    assert not set(function_statics) & required_globals, set(function_statics) & required_globals
    assert all(0x29CDE <= a <= 0x2DF52 or a == 0x299F2 for a in function_statics.values()), function_statics
    defined_globals |= set(function_statics)
    missing_globals = sorted(required_globals - defined_globals)
    assert not missing_globals, missing_globals
    for name in (
        "morse_table", "snd_morse_dot", "snd_morse_dash",
        "snd_explosion_1", "snd_explosion_2",
    ):
        assert name in defined_globals
    original = (HERE.parent / "extracted" / "GATO" / "GATO.PRG").read_bytes()

    def original_data(address: int, size: int) -> bytes:
        start = 28 + address - 0x10000
        return original[start:start + size]

    def initializer_values(name: str) -> list[int]:
        match = re.search(
            rf"\b{re.escape(name)}\s*\[[^]]*\]\s*=\s*\{{(.*?)\}}\s*;",
            globals_source + game_source + toolbox_source,
            re.S,
        )
        assert match, name
        values = re.sub(r"/\*.*?\*/", "", match.group(1), flags=re.S)
        return [int(value) for value in re.findall(r"-?\d+", values)]

    sound_names = (
        "snd_radar_ping", "snd_gunfire", "snd_torpedo_launch",
        "snd_depth_charge", "snd_click", "snd_alarm", "snd_pressure",
        "snd_pump", "snd_explosion_1", "snd_explosion_2",
        "snd_morse_dash", "snd_morse_dot",
    )
    for index, name in enumerate(sound_names):
        assert bytes(initializer_values(name)) == original_data(
            0x29FC4 + index * 14, 14
        )
    assert bytes(initializer_values("morse_table")) == original_data(0x2A06C, 44)
    expected_atan = [
        int.from_bytes(original_data(0x2A098 + index * 2, 2), "big", signed=True)
        for index in range(91)
    ]
    assert initializer_values("atan_table") == expected_atan
    assert "short isin(int degrees)" in game_source
    assert "degrees %= 360;" in game_source
    assert "switch((char)(((((gs->sub).ships[i].course" not in game_source
    assert all(f"case {sector}:" in game_source for sector in range(12))
    assert "switch (key)" in game_source
    assert "next_case" not in game_source
    assert "case_off" not in game_source
    assert "ctrl_key_table" not in game_source
    assert "CtrlKeyCase" not in header
    assert "CTRL_D=0x200004" in header
    assert "CTRL_N=0x31000e" in header
    assert "switch (opcode)" in toolbox_source
    assert "metafile_opcode_table" not in toolbox_source
    assert "switch(iVar3)" not in toolbox_source
    assert "iVar3 + -8" not in toolbox_source
    assert "void draw_metafile(short *data,Rect *r,Picture *pic)" in toolbox_source
    assert "extraout_D0" not in toolbox_source
    draw_metafile_source = toolbox_source.split(
        "void draw_metafile(short *data,Rect *r,Picture *pic)", 1
    )[1].split("/* Ghidra address 0x000118a4", 1)[0]
    for decompiler_name in (
        "sVar1", "iVar2", "iVar3", "sStack_23c", "sStack_23e",
        " n_pts", " n_ints", " pos",
    ):
        assert decompiler_name not in draw_metafile_source
    for meaningful_name in (
        "target_size", "source_size", "horizontal_alignment_out",
        "vertical_alignment_out", "ptsin", "intin", "subopcode",
        "point_count", "intin_count", "data_pos", "gdp_opcode",
        "bool done",
    ):
        assert meaningful_name in draw_metafile_source
    assert "opcode_plus_one" not in draw_metafile_source
    assert "if (opcode == -1)" in draw_metafile_source
    assert "qd = (QDGlobals *)malloc(sizeof(QDGlobals));" in toolbox_source
    assert "screen_port = (GrafPort *)malloc(sizeof(GrafPort));" in toolbox_source
    assert "port = (GrafPort *)malloc(sizeof(GrafPort));" in toolbox_source
    assert "bool GetNextEvent(int mask,EventRecord *ev)" in toolbox_source
    assert "return false;" in toolbox_source
    assert "return true;" in toolbox_source
    assert "bool got_event;" in game_source
    assert "got_event = GetNextEvent(-1,&ev);" in game_source
    assert "if (got_event)" in game_source
    assert "(char)got" not in game_source
    assert "typedef enum VDI_TEXT_EFFECT" in header
    assert "int vst_effects(int handle, VDI_TEXT_EFFECT effects);" in header
    assert "top = 11;" in toolbox_source
    assert "y = 18;" in toolbox_source
    assert "top = 0xb;" not in toolbox_source
    assert "y = 0x12;" not in toolbox_source
    assert "vst_effects(vdi_handle,TXT_LIGHT);" in toolbox_source
    assert "vst_effects(vdi_handle,TXT_NORMAL);" in toolbox_source
    damage_subsystem_names = (
        "SYS_PERISCOPE", "SYS_CONTROL_ROOM", "SYS_RADAR",
        "SYS_SPEED_GAUGE", "SYS_DEPTH_GAUGE", "SYS_HEADING_GAUGE",
        "SYS_AFT_TORPEDO", "SYS_FORWARD_TORPEDO", "SYS_RADIO",
        "SYS_FUEL_TANK", "SYS_BATTERY", "SYS_ENGINE_ROOM",
        "SYS_RUDDER", "SYS_DIVE_PLANES",
    )
    for index, name in enumerate(damage_subsystem_names):
        assert f"#define {name} {index}" in header
    assert "#define DAMAGE_SYSTEM_COUNT 14" in header
    assert "typedef enum DamageSystem" not in header
    assert "typedef enum DamageState" in header
    assert "SYSTEM_INTACT=0" in header
    assert "SYSTEM_DAMAGED=1" in header
    assert "DamageState damaged_systems[DAMAGE_SYSTEM_COUNT];" in header
    assert "#define SHIP_NAME_COUNT 89" in header
    assert "g_name_used[SHIP_NAME_COUNT]" in header
    assert "g_name_used[SHIP_NAME_COUNT]" in globals_source
    assert "(DD_UMIKAZE|FR_ASAHI_MARU)" not in game_source
    assert "name == SHIP_NAME_COUNT" in game_source
    assert "void resupply_step_hook_stub(int param_1)" in game_source
    assert "void resupply_step_hook_stub(int param_1);" in header
    assert "resupply_step_hook_stub(500);" in game_source
    assert "resupply_step_hook_stub(250);" in game_source
    assert "resupply_step_hook_stub(350);" in game_source
    assert "void swap_periscope_target_stub(int *param_1,int *param_2)" in game_source
    assert "void swap_periscope_target_stub(int * param_1, int * param_2);" in header
    assert game_source.count("swap_periscope_target_stub(") == 4
    assert "bool aground;" in header
    assert "bool accomplished;" in header
    assert "mission.accomplished = true;" in game_source
    assert not re.search(r"mission\.accomplished\s*(?:==|!=|=)\s*[01]\b", game_source)
    assert "g_status.aground = false;" in game_source
    assert "g_status.aground = true;" in game_source
    assert not re.search(r"g_status\.aground\s*(?:==|!=|=)\s*[01]\b", game_source)
    assert not re.search(
        r"g_status\.damaged_systems\[(?:0x[0-9a-fA-F]+|[0-9]+)\]",
        game_source,
    )
    assert not re.search(
        r"g_status\.damaged_systems\[[^]]+\]\s*(?:==|!=)\s*[01]",
        game_source,
    )
    assert not re.search(
        r"g_status\.damaged_systems\[[^]]+\]\s*=\s*[01]\s*;",
        game_source,
    )
    assert "bool confirm_new_game(GameState *gs)" in game_source
    assert "bool confirm_new_game(GameState * gs);" in header
    assert "bool reload;" in game_source
    assert "bool ok;" in game_source
    assert "if (!reload)" in game_source
    assert "if (ok)" in game_source
    assert "bool save_load_dialog(GameState *gs,int slot)" in game_source
    assert "bool save_load_dialog(GameState * gs, int slot);" in header
    assert "bool loaded;" in game_source
    assert "loaded = false;" in game_source
    assert "loaded = true;" in game_source
    assert "bool radio_message(char *text,bool wrap,bool morse)" in game_source
    assert "bool radio_message(char * text, bool wrap, bool morse);" in header
    assert "void radio_message_page(char *text,bool wrap,bool morse)" in game_source
    assert "void radio_message_page(char * text, bool wrap, bool morse);" in header
    assert "void radio_message_box(char *text,bool morse)" in game_source
    assert "bool wrap;" in game_source
    assert "*text == ' '" in game_source
    assert "*text == 32" not in game_source
    assert "bool aborted;" in game_source
    assert "int key_status;" in game_source
    assert "return false;" in game_source
    assert "return true;" in game_source
    assert "if (!aborted)" in game_source
    assert "aborted = gemdos(Cconis);" not in game_source
    assert game_source.count("bool send_morse;") == 2
    assert "char send_morse;" not in game_source
    assert "morse_00" not in game_source
    periscope_mask_names = (
        "draw_periscope_mask_upper_left",
        "draw_periscope_mask_lower_left",
        "draw_periscope_mask_upper_right",
        "draw_periscope_mask_lower_right",
    )
    assert all(f"void {name}(void)" in game_source for name in periscope_mask_names)
    assert not re.search(r"draw_view_mask_[1-4]", game_source + header)
    assert "DrawChar('M');" in game_source
    assert "DrawChar(0x4d);" not in game_source
    assert "void DrawChar(char c)" in toolbox_source
    audited_function_renames = {
        "new_port_set": "create_and_set_port",
        "init_tables": "init_game_ui_state",
        "init_island_chart_rects": "init_ship_avoidance_island_rects",
        "load_pictures": "load_ship_and_island_pictures",
        "open_and_read": "open_and_read_allocated_file",
        "close_and_free": "close_file_and_free_buffer",
        "radar_sweep": "update_ship_radar_echo",
        "damage_system": "damage_subsystem",
        "ship_contacts": "resolve_ship_contacts",
        "draw_view_direction": "draw_periscope_direction_indicator",
        "draw_slider_knob": "draw_throttle_knob",
        "update_mines_left": "redraw_mines_left",
        "target_book": "show_target_book",
        "captains_log": "show_captains_log",
        "growlers_flag": "show_growlers_flag",
        "load_game_dialog": "confirm_new_game",
        "fire_tubes": "handle_torpedo_panel_click",
        "click_panel_hotspot": "handle_periscope_control_click",
        "click_tube_panel": "toggle_tube_load_from_click",
        "click_slider": "set_throttle_from_click",
        "do_content_click": "handle_content_click",
        "do_ctrl_key": "handle_ctrl_key",
        "do_key_command": "handle_game_key",
        "do_menu_command": "handle_menu_command",
        "get_bits": "extract_bit_field",
        "class_of_shiplist_index": "ship_class_from_name_index",
        "periscope_scan": "collect_visible_ships",
        "periscope_islands": "collect_visible_islands",
        "sort_by_distance": "sort_periscope_targets_by_distance",
        "stub_a": "level_passthrough_stub",
        "stub_b": "resupply_step_hook_stub",
        "swap_stub": "swap_periscope_target_stub",
    }
    reconstructed_text = game_source + header
    for old_name, new_name in audited_function_renames.items():
        assert re.search(rf"\b{new_name}\s*\(", reconstructed_text)
        assert not re.search(rf"\b{old_name}\s*\(", reconstructed_text)
    assert "malloc(0xce)" not in toolbox_source
    assert "malloc(0x76)" not in toolbox_source
    init_toolbox_source = toolbox_source.split(
        "void init_toolbox(void)", 1
    )[1].split("/* Ghidra address 0x00010502", 1)[0]
    for dead_name in (
        "menu_off", "mem2", "int item", "int menu",
        "GrafPort *port",
    ):
        assert dead_name not in init_toolbox_source
    # The original sets one local rectangle and copies it into both (as its code does).
    assert "SetRect(&r,0,0,640,200);" in init_toolbox_source
    assert "screen_port->portRect = r;" in init_toolbox_source
    assert "screen_port->clipRect = r;" in init_toolbox_source
    assert "menus[i].items[j].text = (char *)malloc(50);" in init_toolbox_source
    assert "menus[i].items[j].shortcut = (char *)malloc(2);" in init_toolbox_source
    assert 'strcpy(menus[i].items[j].shortcut,"");' in init_toolbox_source
    for source in sources:
        redundant = redundant_cast_prefixes(source)
        assert not redundant, (source, len(redundant))
        subprocess.run(
            ["clang", "-std=gnu89", "-Wno-everything", "-I", str(SRC), "-fsyntax-only", str(source)],
            check=True,
        )

    print(
        f"PASS: {EXPECTED_DECOMPILED} decompiled functions + "
        f"{EXPECTED_EMPTY_STUBS} empty stubs; {len(sources)} C modules syntax-check"
    )


if __name__ == "__main__":
    main()
