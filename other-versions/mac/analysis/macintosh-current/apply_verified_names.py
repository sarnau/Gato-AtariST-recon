#!/usr/bin/env python3
"""Apply Mac-verified names; the Atari build supplies candidates only."""

import json
import urllib.parse
import urllib.request


SERVER = "http://127.0.0.1:8089"

# program, segment offset, name, concise independent Macintosh evidence
NAMES = [
    ("CODE1.bin", 0x0000, "START", "Official MacCLib START entry; initializes globals and QuickDraw, catches signals, calls main, then exits to Finder"),
    ("CODE1.bin", 0x002E, "__GetGlobals", "Byte-identical official __GETGLOBALS implementation; loads CODE 255, clears the A5 global area, and applies its typed initialization records"),
    ("CODE1.bin", 0x0112, "CatchSignal", "Mac C documented signal catcher; saves the caller context and initially returns zero in D0 and A0"),
    ("CODE1.bin", 0x0122, "Signal", "Mac C documented void/no-return non-local transfer; walks A6 frames to the CatchSignal continuation with the signal value in D0/A0"),
    ("CODE1.bin", 0x0138, "LMULS", "Byte-identical official signed-long multiply entry"),
    ("CODE1.bin", 0x015E, "LMULU", "Byte-identical official unsigned-long multiply entry returning the product in D1"),
    ("CODE1.bin", 0x0178, "LDIVS", "Byte-identical official signed-long divide/modulo entry"),
    ("CODE1.bin", 0x01A0, "LDIVU", "Byte-identical official unsigned-long divide/modulo entry"),
    ("CODE1.bin", 0x01EE, "CtoPStr", "Byte-identical official in-place C-to-Pascal string conversion"),
    ("CODE1.bin", 0x020A, "PtoCStr", "Byte-identical official in-place Pascal-to-C string conversion"),
    ("CODE1.bin", 0x0222, "pbCall", "Official MacCLib self-modifying parameter-block trap bridge: D2 opcode, D1 asynchronous bit, D0 parameter block"),
    ("CODE1.bin", 0x026A, "play_sound", "Mac sound records at gameplay call sites"),
    ("CODE1.bin", 0x0300, "invert_gauge_panel", "Mac gauge port selection and 512 by 200 inversion rectangle"),
    ("CODE1.bin", 0x053E, "main", "Mac startup sequence and main-loop initialization"),
    ("CODE1.bin", 0x0776, "game_tick", "Mac per-ship update call order and 14400 threshold"),
    ("CODE1.bin", 0x0890, "sub_update", "Mac tick delta and complete subsystem call order"),
    ("CODE1.bin", 0x0AB4, "sub_speed", "Mac throttle, acceleration global, and 495 scale"),
    ("CODE1.bin", 0x0CAE, "sub_move_position", "Mac x/y offsets, isin calls, and chart scale"),
    ("CODE1.bin", 0x0F5C, "sub_turn", "Mac rudder byte, turn rate, and modulo 36000"),
    ("CODE1.bin", 0x0FD0, "sub_oxygen", "Mac oxygen offsets, constants, and expiry alert"),
    ("CODE1.bin", 0x1064, "draw_oxygen_gauge", "Mac oxygen value comparison, erase, and bar redraw"),
    ("CODE1.bin", 0x10D6, "draw_oxygen_bar", "Mac oxygen scale, lamp threshold, and oval drawing"),
    ("CODE1.bin", 0x116E, "sub_power", "Mac battery/fuel offsets and propulsion rules"),
    ("CODE1.bin", 0x132C, "sub_depth", "Mac depth/dive offsets and six characteristic constants"),
    ("CODE1.bin", 0x15A8, "torpedo_update", "Mac torpedo stride, isin, 10000, and 90"),
    ("CODE1.bin", 0x171E, "mines_update", "Mac mine stride, timer 3600, and success message"),
    ("CODE1.bin", 0x1B74, "launch_torpedo", "Mac tube offsets and 1350/18000/36000 constants"),
    ("CODE1.bin", 0x1AF0, "draw_round_gauge", "Mac gauge geometry and draw-needle call"),
    ("CODE1.bin", 0x1B50, "clear_screen", "Mac helper erases the full 512 by 342 current port"),
    ("CODE1.bin", 0x1A84, "create_and_set_port", "Mac NewWindow, SetPort, TextMode, PenMode, and TextSize sequence"),
    ("CODE1.bin", 0x1C68, "draw_torpedo_count", "Mac TubePanel count offset and fixed panel text position"),
    ("CODE1.bin", 0x1CC6, "draw_periscope_direction_indicator", "Mac direction picture copied into the panel indicator rectangle"),
    ("CODE1.bin", 0x1D10, "draw_tube_panel", "Mac eleven tube records, door states, and torpedo count call"),
    ("CODE1.bin", 0x1E86, "draw_periscope_lamp", "Mac periscope state selects one of two lamp pictures"),
    ("CODE1.bin", 0x1ECC, "flash_button", "Mac Flash kind/count bytes and conditional InverRect"),
    ("CODE1.bin", 0x1F42, "draw_power_buttons", "Mac three power rectangles and propulsion-mode selection"),
    ("CODE1.bin", 0x1FB4, "draw_needle", "Mac MoveTo/LineTo geometry and isin"),
    ("CODE1.bin", 0x2020, "isin", "Mac degree folding and simulation call sites"),
    ("CODE1.bin", 0x20DE, "radar_update", "Mac TickCount and 4600/360 constants"),
    ("CODE1.bin", 0x22B2, "radar_draw_scope", "Mac radar state, ship stride, and three dial marker paths"),
    ("CODE1.bin", 0x23EC, "update_ship_radar_echo", "Mac radar echo offsets and angle constants"),
    ("CODE1.bin", 0x25F0, "handle_event", "Mac Event Manager/Menu/Window traps"),
    ("CODE1.bin", 0x27B4, "mission_tick", "Mac mission timer, rescue, shoal, and completion paths"),
    ("CODE1.bin", 0x2B3A, "update_gauges", "Mac gauge-update call graph"),
    ("CODE1.bin", 0x2B32, "long_abs", "Four-instruction D0 signed absolute-value helper"),
    ("CODE1.bin", 0x2BF2, "draw_dial_value", "Mac displayed/value comparison and readout erase/redraw"),
    ("CODE1.bin", 0x2C5A, "draw_dial_needle", "Mac dial offsets and needle geometry"),
    ("CODE1.bin", 0x2D1E, "update_level_readout", "Mac level comparison and readout call"),
    ("CODE1.bin", 0x2DD2, "draw_level_readout", "Mac erase/text rendering and 1000 scale"),
    ("CODE1.bin", 0x2D82, "draw_dial_digits", "Mac Dial text coordinates and value divided by 100"),
    ("CODE1.bin", 0x2E5A, "reverse_string", "Mac in-place byte swap from both ends of a NUL-terminated string"),
    ("CODE1.bin", 0x2ED8, "integer_to_string", "Mac signed decimal conversion followed by string reversal"),
    ("CODE1.bin", 0x2F72, "draw_view_background", "Mac view-mode state, view fill, and crosshair call"),
    ("CODE1.bin", 0x300E, "draw_control_panel", "Mac panel subrenderer call sequence"),
    ("CODE1.bin", 0x312C, "distance", "Mac dx squared plus dy squared then integer square root"),
    ("CODE1.bin", 0x3168, "draw_helm_buttons", "Mac dive-plane/rudder bytes select the five button images"),
    ("CODE1.bin", 0x32AC, "draw_throttle_knob", "Mac throttle redraw call sites and knob picture rectangle"),
    ("CODE1.bin", 0x3302, "draw_water_region", "Mac view port fill from the horizon coordinate to the bottom of the periscope view"),
    ("CODE1.bin", 0x3332, "lay_mine", "Mac mine timer 3000, twelve-byte slot update, and tube state"),
    ("CODE1.bin", 0x3464, "draw_tube_button", "Mac tube stride, number/M rendering, and tube-ten adjustment"),
    ("CODE1.bin", 0x354C, "draw_mines_left", "Mac Sub mines byte and mine-control counter rendering"),
    ("CODE1.bin", 0x35A0, "draw_mine_control_panel", "Mac mine-control tube states followed by mine and door readouts"),
    ("CODE1.bin", 0x3690, "draw_panel_number", "Mac helper erases a supplied rectangle and draws a D2 value at a supplied Point"),
    ("CODE1.bin", 0x36D0, "ship_init", "Mac ShipSlot initialization, class defaults, and initial course calculation"),
    ("CODE1.bin", 0x3882, "ship_move", "Mac ShipSlot offsets and full movement/avoidance logic"),
    ("CODE1.bin", 0x4158, "course_to", "Mac FixRatio/AngleFromSlope course calculation"),
    ("CODE1.bin", 0x41AA, "isqrt", "Mac hand-written bisection square root"),
    ("CODE1.bin", 0x41F2, "ship_detect_sub", "Mac detection offsets and ten matching thresholds"),
    ("CODE1.bin", 0x4652, "draw_string", "Mac DrawChar loop over a C string"),
    ("CODE1.bin", 0x462C, "draw_dot", "Mac two-point MoveTo/LineTo marker helper"),
    ("CODE1.bin", 0x4668, "damage_subsystem", "Mac damage table writes and collision call sites"),
    ("CODE1.bin", 0x481A, "draw_damage_panel", "Mac fourteen damage-system lamp and broken-gauge rendering paths"),
    ("CODE1.bin", 0x4B62, "resolve_ship_contacts", "Mac collision/torpedo/tender logic read directly"),
    ("CODE1.bin", 0x5164, "delay_ticks", "Mac TickCount wait; unlike Atari empty hook"),
    ("CODE1.bin", 0x51B0, "copy_rect", "Mac hand-written eight-byte copy"),
    ("CODE1.bin", 0x51BA, "draw_periscope_view", "Mac collection, sort, and rendering are one routine"),
    ("CODE1.bin", 0x5BD4, "remove_mine", "Mac 12-byte record shift and count decrement"),
    ("CODE1.bin", 0x5D58, "alert", "Mac DLOG 7000 and ParamText"),
    ("CODE1.bin", 0x5CAC, "draw_crosshair", "Mac eight directly verified MoveTo/LineTo pairs"),
    ("CODE1.bin", 0x5DA6, "strlen", "Mac NUL-terminated byte count returning D0"),
    ("CODE1.bin", 0x5DDA, "strcpy", "Mac byte copy through and including the terminating NUL"),
    ("CODE1.bin", 0x5E0E, "strcat", "Mac destination scan followed by source copy through NUL"),
    ("CODE1.bin", 0x5E70, "fs_open", "Mac File Manager Open trap"),
    ("CODE1.bin", 0x5EB4, "fs_read", "Mac File Manager Read trap"),
    ("CODE1.bin", 0x5EE0, "fs_write", "Mac File Manager Write trap"),
    ("CODE1.bin", 0x5F08, "fs_close", "Mac File Manager Close trap"),
    ("CODE1.bin", 0x5F20, "set_file_position", "Mac File Manager SetFPos trap"),
    ("CODE1.bin", 0x5F48, "_SWAP", "Byte-identical official standard-library helper swapping two pointed-to 32-bit values"),
    ("CODE1.bin", 0x600A, "sound_hardware_unavailable", "Mac byte test at hardware status address 0x400009"),
    ("CODE2.bin", 0x0000, "copy_protection_entry", "Mac CODE2 temporarily replaces the Key1Trans hook and maps internal result 0x22 to zero"),
    ("CODE2.bin", 0x002C, "verify_original_disk", "Mac CODE2 physical-disk verification body and footprint writes"),
    ("CODE2.bin", 0x014C, "finish_disk_access", "Mac CODE2 drive deselect, motor command, and VIA delay sequence"),
    ("CODE2.bin", 0x01B8, "push_address_disk_entry", "Mac CODE2 return-stack trampoline through the .Sony JAdrDisk hook"),
    ("CODE2.bin", 0x01BE, "drive_command", "Mac CODE2 D0 drive command dispatched through the .Sony JAdrDisk hook"),
    ("CODE2.bin", 0x01CC, "measure_bytes_to_sync", "Mac CODE2 IWM byte loop returns its count in D2"),
    ("CODE2.bin", 0x01F6, "delay_via_ticks", "Mac CODE2 VIA timer delay with D0 tick count"),
    ("CODE2.bin", 0x023A, "seek_protection_track", "Mac CODE2 bounded track-step and read-address loop"),
    ("CODE2.bin", 0x0264, "read_address_header", "Mac CODE2 JRdAddr trampoline with explicit A2/A5/A6 setup and sector result in D2"),
    ("CODE2.bin", 0x0282, "disable_debugger", "Mac CODE2 low-memory debugger-vector guard"),
    ("CODE2.bin", 0x02CA, "run_copy_protection_check", "Mac CODE2 Consulair public wrapper returns zero or 25"),
    ("CODE3.bin", 0x0000, "create_game_windows", "Mac eight create_and_set_port calls with IDs 8 through 1"),
    ("CODE3.bin", 0x00E6, "show_startup_intro", "Mac temporary window, pattern setup, three title cards, and exact delays"),
    ("CODE3.bin", 0x0474, "init_menus", "Mac menu/dialog initialization and resource traps"),
    ("CODE3.bin", 0x01FC, "animate_intro_wipe", "Mac pen animation between the Spectrum HoloByte and Presents cards"),
    ("CODE3.bin", 0x034E, "draw_spectrum_holobyte_logo", "Mac PICT 20 is the Spectrum HoloByte logo"),
    ("CODE3.bin", 0x038E, "draw_presents_card", "Mac PICT 21 is the Presents card"),
    ("CODE3.bin", 0x03CE, "scroll_gato_title", "Mac PICT 22 GATO title followed by 264 one-pixel ScrollRect steps"),
    ("CODE3.bin", 0x0494, "init_menu_resources", "Mac eight MENU resources 200 through 207 and DRVR resource menu"),
    ("CODE3.bin", 0x04F8, "init_island_geometry", "Mac twelve SetRect calls and island quadrant table"),
    ("CODE3.bin", 0x066C, "init_hit_regions", "Mac region construction for periscope, control, chart, and island hit testing"),
    ("CODE3.bin", 0x0BDA, "validate_game_windows", "Mac BeginUpdate/EndUpdate sequence over all eight game windows"),
    ("CODE4.bin", 0x0156, "show_target_book", "Mac six class names and pictures"),
    ("CODE4.bin", 0x0000, "about_dialog", "Mac DLOG 257 and modal-dialog lifecycle"),
    ("CODE4.bin", 0x003C, "level_dialog", "Mac DLOG 301 and level control handling"),
    ("CODE4.bin", 0x0332, "show_history", "Mac history dialog resources and text"),
    ("CODE4.bin", 0x03CC, "show_shortcuts", "Mac PICT 1113 is the shortcuts card"),
    ("CODE4.bin", 0x044C, "mission_time_alert", "Mac DLOG 5310 and 3600 conversion"),
    ("CODE5.bin", 0x0000, "sub_settings_dialog", "Mac DLOG 5110 and eleven radio rows"),
    ("CODE5.bin", 0x01E0, "ship_settings_dialog", "Mac DLOG 5210 and per-class settings"),
    ("CODE5.bin", 0x0602, "update_ship_settings_controls", "Mac selected class drives seven dialog controls"),
    ("CODE6.bin", 0x0000, "save_load_dialog", "Mac DLOG 5000"),
    ("CODE6.bin", 0x00AE, "quit_dialog", "Mac DLOG 5003"),
    ("CODE6.bin", 0x0104, "confirm_new_game", "Mac DLOG 5001"),
    ("CODE6.bin", 0x0180, "save_game", "Mac file layout and Game name construction"),
    ("CODE6.bin", 0x025C, "load_game", "Mac file layout and Game name construction"),
    ("CODE6.bin", 0x052E, "eject_game_disks", "Mac constructs Game name and issues two Eject traps"),
    ("CODE7.bin", 0x0000, "set_dialog_control_value", "Mac GetDItem followed by SetCtlValue"),
    ("CODE7.bin", 0x0032, "handle_menu_command", "Mac menu switch and resource actions"),
    ("CODE8.bin", 0x0000, "sonar_report", "Mac radar operator dialog and report strings"),
    ("CODE8.bin", 0x03F0, "xo_report", "Mac executive report dialog and status strings"),
    ("CODE9.bin", 0x0000, "start_mission", "Mac mission loading/name assignment/init call sequence"),
    ("CODE9.bin", 0x01A2, "radio_message", "Mac character drawing, Morse, and button wait"),
    ("CODE9.bin", 0x0246, "radio_message_page", "Mac COMSUBPAC/GROWLER page framing"),
    ("CODE9.bin", 0x0346, "radio_message_box", "Mac text geometry/font and flags"),
    ("CODE9.bin", 0x03F0, "send_radio_message_dialog", "Mac DLOG 2300 text entry followed by radio_message"),
    ("CODE9.bin", 0x048E, "morse_char", "Mac Morse table bit extraction and dot/dash sound calls"),
    ("CODE9.bin", 0x05A6, "extract_bit_field", "Mac shift-and-mask helper used to read Morse code fields"),
    ("CODE9.bin", 0x05DE, "edit_mission_dialog", "Mac DLOG 5010 mission-header editor and exact modal item ranges"),
    ("CODE9.bin", 0x0882, "update_mission_editor_controls", "Mac mission category drives exact control values and HiliteControl states"),
    ("CODE9.bin", 0x0C22, "set_dialog_text", "Mac GetDItem and SetIText helper with C/Pascal conversion"),
    ("CODE9.bin", 0x0C62, "get_dialog_text", "Mac GetDItem and GetIText helper with C/Pascal conversion and string copy"),
    ("CODE9.bin", 0x0CB6, "set_dialog_control_hilite", "Mac GetDItem followed by HiliteControl"),
    ("CODE9.bin", 0x0CE8, "read_mission_header", "Mac Mission File record offset and 264-byte header"),
    ("CODE9.bin", 0x0D4E, "write_mission", "Mac 2200-byte mission record write"),
    ("CODE9.bin", 0x0DC8, "load_mission", "Mac 2200-byte mission records"),
    ("CODE9.bin", 0x0E42, "write_mission_header", "Mac Mission File record offset and 264-byte header write"),
    ("CODE9.bin", 0x0F6A, "assign_ship_name", "Mac class ranges and 89-entry wraparound"),
    ("CODE9.bin", 0x103E, "release_names", "Mac 89-entry name-use table clearing"),
    ("CODE9.bin", 0x1092, "ship_class_from_name_index", "Mac 25/35/45/65 class bounds"),
    ("CODE9.bin", 0x1150, "read_ship_slot", "Mac 2200 + 264 + slot*242 record offset"),
    ("CODE9.bin", 0x11D0, "write_ship_slot", "Mac 2200 + 264 + slot*242 write offset"),
    ("CODE9.bin", 0x1250, "edit_mission_ships", "Mac DLOG 5710 event loop for graphical ship route entry"),
    ("CODE9.bin", 0x1418, "handle_ship_route_click", "Mac chart click validation and 909-scale waypoint storage"),
    ("CODE9.bin", 0x15BC, "handle_ship_editor_dialog_event", "Mac DialogSelect item dispatch, ship writes, route loop, and class controls"),
    ("CODE9.bin", 0x0EA8, "to_upper_ascii", "Mac lowercase ASCII range conversion"),
    ("CODE9.bin", 0x0EE2, "is_ascii_alphanumeric", "Mac explicit digit, lowercase, and uppercase range checks"),
    ("CODE9.bin", 0x193E, "mission_complete", "Mac completion message and state writes"),
    ("CODE9.bin", 0x18EA, "radio_for_help", "Mac MAYDAY text and 1800 constant"),
    ("CODE9.bin", 0x1784, "extra_missions_dialog", "Mac DLOG 5610 and mission selection 1 through 10"),
    ("CODE10.bin", 0x0000, "draw_patrol_chart", "Mac 12-island table, 55-pixel grid, and chart border drawing"),
    ("CODE10.bin", 0x016A, "draw_quadrant_chart", "Mac quadrant calculation, island table lookup, and scaled oval"),
    ("CODE10.bin", 0x035E, "redraw_all", "Mac saved port and per-window redraw loop"),
    ("CODE10.bin", 0x0414, "redraw_port", "Mac window-specific rendering switch"),
    ("CODE11.bin", 0x0000, "show_captains_log", "Mac Ship List columns and date strings"),
    ("CODE11.bin", 0x02B4, "draw_log_frame", "Mac Captain's Log frame call site and drawing"),
    ("CODE11.bin", 0x0378, "show_growlers_flag", "Mac DLOG 5410"),
    ("CODE12.bin", 0x0000, "tender_resupply", "Mac tender thresholds, repairs, and refill sequence"),
    ("CODE12.bin", 0x0236, "loadout_dialog", "Mac DLOG 5510 and torpedo/mine ratios"),
    ("CODE13.bin", 0x0000, "handle_content_click", "Mac window selection and report/control dispatch"),
    ("CODE13.bin", 0x0124, "click_control_panel", "Mac GlobalToLocal and five panel-zone PtInRect dispatches"),
    ("CODE13.bin", 0x0234, "handle_torpedo_panel_click", "Mac tube, door, and fire-region click handling"),
    ("CODE13.bin", 0x049C, "handle_periscope_control_click", "Mac periscope button/direction hit testing"),
    ("CODE13.bin", 0x05B4, "click_power_buttons", "Mac propulsion rows and battery/fuel/damage conditions"),
    ("CODE13.bin", 0x0702, "handle_mine_panel_click", "Mac five-control mine panel: tube/delay adjustment and load toggling"),
    ("CODE13.bin", 0x0960, "click_rudder_planes", "Mac rudder/dive-plane regions and Helm byte updates"),
    ("CODE13.bin", 0x0ACE, "set_throttle_from_click", "Mac click row converted to throttle setting and knob redraw"),
    ("CODE14.bin", 0x0000, "show_sub_lost", "Mac lost-submarine window/audio sequence before restart handling"),
    ("CODE14.bin", 0x03E6, "ship_hit", "Mac hit/sink logic and ship-name date table"),
    ("CODE15.bin", 0x0000, "handle_game_key", "Mac key-to-click dispatch constants"),
    ("CODE15.bin", 0x0778, "plot_sub_on_chart", "Mac chart scale 909 and FrameOval"),
]


def request(path, program, body=None):
    url = SERVER + path + "?" + urllib.parse.urlencode({"program": program})
    data = None if body is None else json.dumps(body).encode("utf-8")
    req = urllib.request.Request(
        url, data=data, method="GET" if body is None else "POST",
        headers={} if body is None else {"Content-Type": "application/json"},
    )
    with urllib.request.urlopen(req, timeout=300) as response:
        return json.load(response)


def main():
    renamed = []
    errors = []
    for program, offset, name, evidence in NAMES:
        address = 0x10000 + offset
        result = request("/batch_rename_function_components", program, {
            "function": hex(address), "function_name": name,
            "parameter_renames": {}, "local_renames": {},
        })
        row = {"program": program, "offset": f"{offset:04X}", "address": f"{address:08X}",
               "name": name, "evidence": evidence}
        if result.get("success"):
            renamed.append(row)
        else:
            row["error"] = result
            errors.append(row)
    for program in sorted({row[0] for row in NAMES}):
        request("/save_program", program)
    print(json.dumps({"renamed": renamed, "errors": errors}, indent=2))
    if errors:
        raise SystemExit(1)


if __name__ == "__main__":
    main()
