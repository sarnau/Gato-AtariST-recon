"""Which file in src/ holds which function: the reconstruction grouped by topic.

The original's functions sit in GATO.PRG in their own order (the Ghidra
addresses), which mixes topics. src/ groups them by what they do instead;
prepare_lc304.py puts them back into address order for the Lattice build, so
the rebuild's layout follows the original's whatever the grouping.

Each entry: path under src/, a one-line description, and its functions (in
any order: each file lists them by address). TOOLBOX_STUBS is the block of
single-RTS functions Ghidra has no Function objects for; it goes last in the
toolbox module.
"""

import re
from pathlib import Path

TOOLBOX = (
    ("toolbox/screen.c", "VDI workstation, screen resolution, palette, NEO pictures and screen copies", [
        "open_vwork", "init_toolbox", "toggle_shifter_rez", "load_neo_to_screen", "load_neo",
        "CopyBits", "copy_mfdb_rects", "copy_mfdb", "save_palette", "restore_palette",
    ]),
    ("toolbox/quickdraw.c", "QuickDraw-like ports, rectangles, pens, lines, fills and text", [
        "set_port_clip", "SetPort", "GetPort", "GlobalToLocal", "SetRect", "InsetRect", "OffsetRect",
        "PtInRect", "EraseRect", "InvertRect", "FillRect", "set_write_mode", "set_line_width", "LineTo",
        "MoveTo", "Line", "set_fill_color", "set_line_color", "DrawString", "DrawChar", "GetPen",
        "draw_string_at_pen", "SetPt", "NewPort",
    ]),
    ("toolbox/pictures.c", "GEX metafile pictures: loading, drawing, mirroring and bounds", [
        "DrawPicture", "draw_metafile", "load_gex_picture", "swap16", "swap_word_bytes",
        "mirror_metafile_horizontally", "metafile_bounds",
    ]),
    ("toolbox/menus.c", "The menu bar: drawing, tracking, pull-down menus and item states", [
        "DrawMenuBar", "MenuSelect", "HiliteMenu", "EnableItem", "DisableItem", "CheckItem",
        "track_menu_bar", "pull_down_menu",
    ]),
    ("toolbox/events.c", "Events, the mouse pointer and the tick counter", [
        "InitCursor", "HideCursor", "ShowCursor", "TickCount", "GetNextEvent", "FindWindow",
    ]),
    ("toolbox/files.c", "File access: the resource file and FSOpen-style wrappers", [
        "load_resource_file", "FSOpen", "FSRead", "FSWrite", "FSClose", "SetFPos",
    ]),
    ("toolbox/dialogs.c", "AES dialogs from the resource file", [
        "open_dialog", "do_dialog", "close_dialog",
    ]),
)
TOOLBOX_STUBS = "toolbox/quickdraw.c"

GAME = (
    ("game/main.c", "main, the game loop, the mission clock and event dispatch", [
        "main", "game_tick", "mission_tick", "handle_event", "alert",
    ]),
    ("game/sub.c", "The submarine: speed, motion, turning, depth, oxygen, power, damage, torpedoes and mines", [
        "sub_update", "sub_speed", "sub_move_position", "sub_turn", "sub_oxygen", "sub_power",
        "sub_depth", "torpedo_update", "mines_update", "launch_torpedo", "lay_mine", "remove_mine",
        "damage_subsystem",
    ]),
    ("game/ships.c", "Enemy ships and the tender: movement, detection, attacks, hits and resupply", [
        "ship_init", "ship_move", "ship_detect_sub", "resolve_ship_contacts", "ship_hit",
        "init_ship_avoidance_island_rects", "island_at", "init_tender", "tender_resupply",
        "resupply_step_hook_stub",
    ]),
    ("game/math.c", "Sine table, square root, distances, courses and small helpers", [
        "isin", "init_sin_table", "course_to", "isqrt", "distance", "atan_sector", "atan2_deg",
        "copy_rect", "reverse_string", "parse_number", "extract_bit_field",
    ]),
    ("game/panel.c", "The control room: dials, gauges, readouts, buttons and the damage panel", [
        "create_and_set_port", "draw_round_gauge", "draw_torpedo_count",
        "draw_periscope_direction_indicator", "draw_tube_panel", "draw_periscope_lamp",
        "flash_button", "draw_power_buttons", "draw_needle", "draw_oxygen_gauge", "draw_oxygen_bar",
        "draw_dial_digits", "draw_level_readout", "DrawNumber", "draw_control_panel",
        "draw_helm_buttons", "draw_throttle_knob", "draw_tube_button", "draw_mines_left",
        "redraw_mines_left", "update_gauges", "draw_dial_value", "draw_dial_needle",
        "update_level_readout", "draw_damage_panel",
    ]),
    ("game/radar.c", "The radar scope and its echoes", [
        "radar_update", "radar_draw_scope", "update_ship_radar_echo", "draw_dot",
    ]),
    ("game/periscope.c", "The periscope and bridge view: sky, sea, targets, islands and the view mask", [
        "draw_crosshair", "draw_view_background", "draw_sea", "draw_sky", "collect_visible_ships",
        "collect_visible_islands", "sort_periscope_targets_by_distance", "swap_periscope_target_stub",
        "draw_periscope_view", "draw_periscope_mask_upper_left", "draw_periscope_mask_lower_left",
        "draw_periscope_mask_upper_right", "draw_periscope_mask_lower_right",
    ]),
    ("game/screens.c", "Screen redraws and the map screens: patrol chart and quadrant chart", [
        "redraw_all", "redraw_port", "draw_patrol_chart", "draw_quadrant_chart", "plot_sub_on_chart",
    ]),
    ("game/input.c", "Mouse clicks on the control panel, keys and menu commands", [
        "handle_content_click", "click_control_panel", "handle_torpedo_panel_click",
        "handle_periscope_control_click", "click_power_buttons", "toggle_tube_load_from_click",
        "click_rudder_planes", "set_throttle_from_click", "handle_ctrl_key", "handle_game_key",
        "handle_menu_command",
    ]),
    ("game/reports.c", "The Reports menu: target book, history, captain's log, flag, XO and sonar", [
        "show_target_book", "show_history", "show_text_page", "show_captains_log", "draw_log_frame",
        "show_growlers_flag", "xo_report", "sonar_report",
    ]),
    ("game/dialogs.c", "Dialogs: About, level, date, submarine and ship settings, loadout, quit, sub lost", [
        "about_dialog", "level_dialog", "ask_date", "sub_settings_dialog", "ship_settings_dialog",
        "loadout_dialog", "init_dialog_states", "quit_dialog", "confirm_new_game", "show_sub_lost",
    ]),
    ("game/savegame.c", "Saving and loading games", [
        "save_load_dialog", "save_game", "load_game",
    ]),
    ("game/missions.c", "Missions: choosing, loading, ship names, time limit and completion", [
        "extra_missions_dialog", "start_mission", "read_mission_header", "load_mission",
        "assign_ship_name", "release_names", "ship_class_from_name_index", "read_ship_slot",
        "mission_time_alert", "mission_complete", "level_passthrough_stub",
    ]),
    ("game/radio.c", "Radio messages in Morse code, the call for help, and sound", [
        "radio_message", "radio_message_page", "radio_message_box", "morse_char", "morse_dot",
        "morse_dash", "play_sound", "radio_for_help",
    ]),
    ("game/init.c", "Start-up: game and interface state, menus, ship and island pictures", [
        "init_game_ui_state", "init_menus", "load_ship_and_island_pictures",
        "generate_mirrored_ship_views", "copy_and_mirror_picture", "open_and_read_allocated_file",
        "unpack_picture", "close_file_and_free_buffer",
    ]),
)

MODULES = {"TOOLBOX": TOOLBOX, "GAME": GAME}

SRC = Path(__file__).resolve().parent / "src"
# A function block starts at its "Ghidra address" comment and runs to the next block.
BLOCK = re.compile(r"(?m)^/\* (?:Ghidra address 0x([0-9a-fA-F]+): (\S+) \*/|Known single-RTS)")


def read_blocks(text: str) -> list[tuple[int, str, str]]:
    """(address, name, text) of every function block in a source file; the stub block has address 1 << 32."""
    starts = list(BLOCK.finditer(text))
    out = []
    for m, nxt in zip(starts, starts[1:] + [None]):
        body = text[m.start():nxt.start() if nxt else len(text)].rstrip("\n") + "\n"
        if m.group(1):
            out.append((int(m.group(1), 16), m.group(2), body))
        else:
            out.append((1 << 32, "unused_empty_*", body))
    return out


def banner(path: str, description: str) -> str:
    return ("/*\n * %s - %s\n *\n"
            " * Reconstructed from GATO.PRG with Ghidra. Function bodies retain the\n"
            " * decompiler's control flow and the project's hand-applied names, types,\n"
            " * local names, comments, call fixups, and switch overrides. Functions are\n"
            " * in the original's address order. See ../../README.md.\n"
            " */\n\n#include \"gato.h\"\n\n" % (Path(path).name, description))


def module_source(module: str) -> str:
    """One module's functions from all its files in src/, back in the original's address order."""
    blocks = []
    for path, _, _ in MODULES[module]:
        blocks += read_blocks((SRC / path).read_text())
    blocks.sort(key=lambda b: b[0])
    return ("/* %s.C - the %s files of src/, in the original's address order (prepare_lc304.py) */\n\n"
            "#include \"gato.h\"\n\n" % (module, module.lower()) + "\n".join(b[2] for b in blocks))
