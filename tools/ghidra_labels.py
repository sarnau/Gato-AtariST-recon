#!/usr/bin/env python3
"""Name GATO.PRG's known routines and globals in a running Ghidra.

    python3 tools/ghidra_labels.py [http://127.0.0.1:8089]

Talks to the GhidraMCP HTTP server (run_script_inline must be enabled).
Ghidra loads TEXT at 0x10000, so every address here is the text offset used
in FORMATS.md and MECHANICS.md plus 0x10000. Only default FUN_/DAT_ names
are replaced; anything renamed by hand is left alone.
"""
import json
import os
import sys
import urllib.request

BASE = 0x10000

# text offset: (name, comment)
FUNCTIONS = {
    # --- Mac Toolbox look-alike layer (QuickDraw ports, Rect {top,left,bottom,right}, Point {v,h})
    0x01C8: ("open_vwork", "v_opnvwk on the AES physical handle; handle in 0x1A8F0"),
    0x0224: ("init_toolbox", "appl_init, graf_handle, open VDI workstation, allocate QuickDraw globals (0x1ADE0) and the screen port (0x1ADE4)"),
    0x0502: ("DrawMenuBar", "Draw the 9-entry menu table at 0x1AE10 (0x158 bytes per menu); '-' items are separators. Ghidra can't show these as menus[m].items[n] (the compiler pre-adds the field offset, so the base lands mid-struct): 0x2ae24 + m*0x158 + n*8 = menus[m].items[n].text; 0x2aec4 + m*0x158 + n*4 = menus[m].disabled[n]"),
    0x0758: ("MenuSelect", "Store the clicked point as the menu hit (0x1BA4C / 0x1BA50)"),
    0x077E: ("HiliteMenu", "Invert the highlighted menu title"),
    0x0858: ("EnableItem", "menu, item: clear the item's disabled flag. Item numbers here are 1-based, and Ghidra can't show menus[m].x[item-1] (the base lands mid-struct): 0x2ae1c + m*0x158 + item*8 = menus[m].items[item-1].text; 0x2aec0 + m*0x158 + item*4 = menus[m].disabled[item-1]; 0x2af10 + m*0x158 + item*4 = menus[m].checked[item-1]"),
    0x0888: ("DisableItem", "menu, item: set the item's disabled flag (drawn greyed, like separators). Item numbers here are 1-based, and Ghidra can't show menus[m].x[item-1] (the base lands mid-struct): 0x2ae1c + m*0x158 + item*8 = menus[m].items[item-1].text; 0x2aec0 + m*0x158 + item*4 = menus[m].disabled[item-1]; 0x2af10 + m*0x158 + item*4 = menus[m].checked[item-1]"),
    0x08BA: ("CheckItem", "menu, item, checked: mark char 8 (tick) or space. Item numbers here are 1-based, and Ghidra can't show menus[m].x[item-1] (the base lands mid-struct): 0x2ae1c + m*0x158 + item*8 = menus[m].items[item-1].text; 0x2aec0 + m*0x158 + item*4 = menus[m].disabled[item-1]; 0x2af10 + m*0x158 + item*4 = menus[m].checked[item-1]"),
    0x0954: ("set_port_clip", "vs_clip to the current port's clip rect"),
    0x099A: ("SetPort", "Make port current and apply its clip rect"),
    0x09B0: ("GetPort", None),
    0x09C6: ("GlobalToLocal", "Point minus the current port's origin"),
    0x09F4: ("InitCursor", "Arrow cursor"),
    0x0A0A: ("HideCursor", None),
    0x0A22: ("ShowCursor", None),
    0x0A3A: ("SetRect", "SetRect(r, left, top, right, bottom); Rect is {top, left, bottom, right}"),
    0x0A64: ("InsetRect", None),
    0x0AA4: ("OffsetRect", None),
    0x0AE4: ("PtInRect", None),
    0x0B2E: ("EraseRect", None),
    0x0BC2: ("InvertRect", "XOR fill"),
    0x0C42: ("FillRect", "Fill with the current fill colour; the 8-byte pattern argument is copied but not used"),
    0x0CF8: ("LineTo", None),
    0x0D84: ("MoveTo", None),
    0x0DA6: ("Line", "Relative LineTo"),
    0x0DD6: ("TickCount", "The VBL counter _vbclock, read in supervisor mode. Used as the event time and as the game's random source"),
    0x0E12: ("set_fill_color", None),
    0x0E30: ("set_line_color", None),
    0x0CBC: ("set_write_mode", None),
    0x0CDA: ("set_line_width", None),
    0x0E4E: ("DrawPicture", "Draw a picture (GEM metafile, see FORMATS.md) scaled into a rect"),
    0x0E6C: ("draw_metafile", "Interpret metafile records, scaling points from the picture frame to the target rect"),
    0x18A4: ("load_gex_picture", "Read <name>.gex (up to 10000 bytes), byte-swap it and work out its frame"),
    0x19FE: ("DrawString", "v_gtext at the pen position"),
    0x1A50: ("DrawChar", None),
    0x1B16: ("GetPen", None),
    0x1B68: ("swap_bytes", "Swap each byte pair in place (metafiles are little-endian)"),
    0x1B9C: ("normalise_metafile", None),
    0x1E50: ("metafile_bounds", "Bounding box of a metafile's points"),
    0x21E0: ("load_resource_file", "rsrc_load"),
    0x21F4: ("NewPort", "Allocate a 0x76-byte port with the given rect as port and clip rect, register it in 0x1BA2C"),
    0x2286: ("FindWindow", "Where is a point: 1 menu bar, 3 content"),
    0x22CA: ("SetPt", "SetPt(pt, h, v); Point is {v, h}"),
    0x22E4: ("FSOpen", None),
    0x2304: ("FSRead", None),
    0x2322: ("FSWrite", None),
    0x2340: ("FSClose", None),
    0x2354: ("SetFPos", None),
    0x23A6: ("GetNextEvent", "Fill an EventRecord {what, message, when, where, modifiers}: 1 mouse down, 3 key down (Crawcin value), 6 update; modifiers from graf_mkstate"),
    0x24FE: ("track_menu_bar", "Mouse in the menu bar: highlight titles and pull down menus"),
    0x26C4: ("pull_down_menu", "Draw a menu, track the mouse over its items, restore the screen. Ghidra can't show these as menus[m].items[n] (the compiler pre-adds the field offset, so the base lands mid-struct): 0x2ae24 + m*0x158 + n*8 = menus[m].items[n].text; 0x2aec4 + m*0x158 + n*4 = menus[m].disabled[n]"),
    0x2BEE: ("toggle_shifter_rez", "Switch the Shifter between low and medium resolution directly, without telling GEM (for the low-res title picture)"),
    0x2C52: ("load_neo_to_screen", "Read a NEOchrome file's palette and pixels straight into the physical screen"),
    0x2D04: ("load_neo", "Read a NEOchrome file into a new 32 KB buffer described by an MFDB"),
    0x2DBC: ("CopyBits", "vro_cpyfm from an MFDB rect to a rect in the current port (screen)"),
    0x2E54: ("copy_mfdb_rects", None),
    0x2EC0: ("copy_mfdb", "Copy the same rect between two MFDBs"),
    0x2F30: ("save_palette", "Setcolor(n, -1) x 16 into 0x1BA54"),
    0x2F78: ("restore_palette", None),
    0x2FB8: ("open_dialog", "rsrc_gaddr tree, form_center, form_dial(FMD_START), objc_draw"),
    0x309A: ("do_dialog", "form_do, deselect the exit button, return its object number"),
    0x310E: ("close_dialog", "form_dial(FMD_FINISH) and request a redraw"),
    0x4E00: ("isin", "Sine of whole degrees x 10000, from a quarter-wave table at 0x1CFA8"),
    0x590E: ("draw_dot", None),
    0x829A: ("alert", "form_alert with [3][text][OK]"),
    0x45B0: ("new_port_set", "NewPort and SetPort"),
    0x6A90: ("isqrt", "Integer square root by bisection"),
    0x6B52: ("atan_sector", None),
    0x6CCC: ("copy_rect", None),
    0x7532: ("reverse_string", None),
    0x7576: ("DrawNumber", "Convert a signed number to decimal in a buffer and draw it"),
    0x9AF4: ("parse_number", "Decimal digits to int"),
    # --- game loop and events
    0x33FC: ("game_tick", "One simulation step: per ship handle events, update the sub, move and detect; then periscope, islands and view"),
    0x3542: ("sub_update", "Per tick: elapsed ticks x time scale, then motion, turning, depth, oxygen, power, radar, torpedoes, mines, gauges and mine collisions"),
    0x530A: ("handle_event", "GetNextEvent and dispatch: update, menu, content click, key (Ctrl+Alt+RShift+N shows the easter egg)"),
    0x10F1C: ("do_menu_command", "Menu dispatcher"),
    0xEF70: ("do_content_click", "Mouse click in a window"),
    0xF1DC: ("click_control_panel", "Click on the control panel: speed, rudder, dive, tubes"),
    0xFB28: ("do_ctrl_key", "Ctrl+key shortcuts: searches ctrl_key_table from the end for the key and selects that menu item (if it isn't greyed out). case_off is the entry offset + 8, typed as CtrlKeyCase; in 'case_off - CTRL_D' the CTRL_D is just the 8-byte entry size"),
    0xFCDA: ("do_key_command", "Keyboard commands: speed, rudder, dive, periscope, radar, tubes, charts"),
    # --- sub simulation
    0x3766: ("sub_speed", "Target speed = throttle x 495, less 10% for torpedo doors open at the moving end, 50% on electric, 5% for a raised periscope below 14 ft; a shoal quarters it (aground), an island wrecks the sub"),
    0x3904: ("sub_move_position", "Advance X/Y along the heading"),
    0x3B72: ("sub_turn", "Heading += (Turn Rate x 10 + 5) x rudder x speed x dt"),
    0x3BE2: ("sub_oxygen", "Use oxygen below depth 2100 (21 ft); refill above it"),
    0x3DC6: ("sub_power", "Drain battery (electric) or fuel (diesels), fuel leak; power goes off when empty"),
    0x3F80: ("sub_depth", "Dive/surface and the pressure-strain damage below 300 ft"),
    0x4264: ("torpedo_update", "Move torpedoes in flight and count down mine timers"),
    0x4396: ("mines_update", "Mine-laying mission progress and success check"),
    0x4EB4: ("radar_update", "Radar works above 46 ft and while system 2 is intact; sweep and echoes"),
    0x504A: ("radar_draw_scope", None),
    0x5128: ("radar_sweep", "Echo for each ship in range, with a ping sound"),
    0x71FA: ("remove_mine", "Remove mine n from the laid-mine list"),
    0x89D2: ("update_gauges", "Depth, speed and heading dials, battery and fuel bars, oxygen"),
    0x8A80: ("draw_dial_value", None),
    0x8AE6: ("draw_dial_needle", None),
    0x8BB8: ("draw_level_bar", "Battery or fuel bar"),
    0x3C68: ("draw_oxygen_gauge", None),
    # --- views, panels and windows
    0xB7E4: ("redraw_all", "Redraw every visible port"),
    0xB8BC: ("redraw_port", "Redraw one window: control panel, charts, periscope or radar"),
    0x12AD0: ("periscope_scan", "Collect ships within 3150 of the sub, if the periscope is up, above 51 ft and intact"),
    0x12D68: ("periscope_islands", "Collect islands in view"),
    0x1300E: ("sort_by_distance", "Shell sort of the periscope target list"),
    0x1310A: ("draw_periscope_view", None),
    0x75E6: ("draw_view_background", None),
    0x1361A: ("draw_view_mask_1", "Hard-coded lines rounding one corner of the round view (inferred)"),
    0x13C7C: ("draw_view_mask_2", None),
    0x142F8: ("draw_view_mask_3", None),
    0x1499C: ("draw_view_mask_4", None),
    0x7A08: ("draw_control_panel", None),
    0x7B34: ("draw_helm_buttons", "Dive-plane and rudder buttons, lit for the current setting"),
    0x48EC: ("draw_tube_panel", "Torpedo tubes, doors and torpedo count"),
    0xA662: ("draw_patrol_chart", "Patrol area chart with islands and traces"),
    0xB01E: ("draw_quadrant_chart", None),
    0xC2AE: ("draw_view_frame", None),
    0xC468: ("ship_hit", "A torpedo or mine hit on a ship: water-plume animation on the periscope view (bigger for HIT_SUNK than HIT_DAMAGED), the sinking date into the name table, the subtender message, the Destroy-mission check"),
    0x8EEE: ("target_book", "Ship identification book: PT Boat, Destroyer, Freighter, Troop Carrier, Tanker, Subtender"),
    0x9346: ("show_history", "Page through the text file H"),
    0x945E: ("mission_time_alert", "Mission time: total limit, elapsed, left"),
    0x95C2: ("show_text_page", "Text page with 'press a key to continue'"),
    0x972C: ("ask_date", "Please enter the month and day"),
    0x10774: ("captains_log", "Captain's log: missions and ships sunk with dates"),
    0x10C20: ("draw_log_frame", None),
    0x10D0E: ("growlers_flag", "Reports > Growler's Flag: missions completed per type"),
    0x11AAC: ("sonar_report", "Contact report: distance, speed, level-dependent detail"),
    # --- missions, menus and set-up
    0x11F4C: ("extra_missions_dialog", "Mission > Extra Missions: needs the additional missions disk (file SEANH); then picks a mission 1-20 from the tick count"),
    0x11FCE: ("start_mission", "Load mission n, name its ships, reset clock and flags, loadout dialog"),
    0x1277C: ("release_names", "Turn 'in use' (-1) name entries back to free (0)"),
    0x128F2: ("mission_complete", "'Congratulations, mission complete'; counts the mission in the Growler's Flag tally"),
    0x12188: ("radio_message", "Print a message, sending it in Morse when sound is on"),
    0x12244: ("radio_message_page", None),
    0x123BE: ("radio_message_box", None),
    0x124AE: ("morse_char", "Send one character as dots and dashes (table at 0x1A06C)"),
    0x125BE: ("get_bits", None),
    0x12990: ("morse_dot", None),
    0x12A0C: ("morse_dash", None),
    0x8C22: ("about_dialog", None),
    0xBC72: ("save_load_dialog", None),
    0xBCF4: ("quit_dialog", "Confirm, restore the palette, close VDI and AES, exit"),
    0xBD76: ("load_game_dialog", None),
    0xD004: ("init_panel_rects", "Control-panel button rects"),
    0xD21C: ("init_tables", "Island table, control-panel and tube-button rects; also copies the 'Nancy - I Love You' easter-egg text"),
    0xDB98: ("init_tender", "Ship slot 0: the subtender's route"),
    0xDC4E: ("init_menus", "Menu titles and items: Desk, File, Game, ..."),
    0xE1CA: ("load_pictures", "Load SHIPS.GEP, C1 and C2"),
    0xE64A: ("copy_pictures", None),
    0xE858: ("copy_picture", None),
    0xE8D6: ("open_and_read", None),
    0xE91E: ("unpack_picture", "Cut the next metafile (ends in FF FF FF FF) out of a packed file"),
    0xEA76: ("close_and_free", None),
    0xEA96: ("init_dialog_states", "Set the dialogs' radio buttons from the current settings"),
    0x3CEA: ("draw_oxygen_bar", "Oxygen bar plus the warning lamp below 10000"),
    0x45FA: ("draw_round_gauge", "Needle at value / max x 360 + 270 degrees"),
    0x47EA: ("draw_view_direction", "Highlight the periscope direction button: ahead, starboard, astern, port"),
    0x4BA0: ("draw_periscope_lamp", "Periscope up/down lamp"),
    0x4C40: ("flash_button", "Highlight a panel button: FLASH_ON inverts it (in red) unless already inverted, FLASH_OFF inverts it back if it is. Flash.count holds the current state (1 = inverted)"),
    0x4CEA: ("draw_power_buttons", "Electric / off / diesel buttons, selected one highlighted"),
    0x4D62: ("draw_needle", "Line from (x, y) of the given length at the given angle"),
    0x6B9A: ("atan2_deg", "Angle of (dx, dy) in degrees, from a tangent table"),
    0x7290: ("draw_crosshair", "Periscope crosshair"),
    0x7432: ("draw_radar_range", None),
    0x748C: ("draw_bar_value", "Value / 1000 as digits, plus the low-warning lamp"),
    0x7DA8: ("draw_slider_knob", None),
    0x7E28: ("draw_sea", "Fill the lower part of the view"),
    0x7FE8: ("draw_tube_button", "Tube number, or M for a tube loaded with a mine"),
    0x80C8: ("draw_mines_left", "MINES LEFT counter on the mine-control screen"),
    0x8134: ("update_mines_left", None),
    0x8154: ("draw_sky", "Fill the upper part of the view, differently by day and by night"),
    0x82E6: ("init_sin_table", "Quarter-wave sine table x 10000 at 0x1CFA8"),
    0xF4CC: ("click_panel_hotspot", "Identify a click on the control panel from the colour of the panel bitmap under it"),
    0xF670: ("click_power_buttons", "Electric / off / diesel; diesels only above Diesel Depth and with fuel"),
    0xF772: ("click_tube_panel", None),
    0xF936: ("click_rudder_planes", "Rudder (system 12) and dive-plane (system 13) buttons"),
    0xFA58: ("click_slider", None),
    0x105E8: ("plot_sub_on_chart", None),
    0x125E6: ("read_mission_header", "Read the 264-byte header of mission n from M"),
    0x1282A: ("read_ship_slot", "Read ship slot n of mission m from M"),
    0x128B6: ("radio_for_help", "Special > Radio for help: MAYDAY message, then the subtender (slot 0) is moved to just short of the sub"),
    0x1B36: ("swap16", None),
    0x22B6: ("draw_string_at_pen", None),
    0xEF6A: ("stub_a", "Empty (rts only). The radio and menu code test its 'result', which is just whatever was left in D0"),
    0xEF6C: ("stub_b", "Empty (rts only); called from tender_resupply"),
    0xEF6E: ("swap_stub", "Empty (rts only). sort_by_distance calls it to swap entries, so the periscope list is never actually sorted"),
    0x19F6: ("unused_empty_1", "Empty function, never called"),
    0x2266: ("unused_empty_2", "Empty function, never called"),
    0x226E: ("unused_empty_3", "Empty function, never called"),
    0x2276: ("unused_empty_4", "Empty function, never called"),
    0x227E: ("unused_empty_5", "Empty function, never called"),
    0x170F6: ("ldiv", "Lattice 32-bit divide: d0 / d1, quotient in d0, remainder in d1"),
    0x1713A: ("lmul", "Lattice 32-bit multiply: d0 * d1 in d0"),
    0x12A86: ("play_sound", "Writes a 14-byte YM2149 register set via XBIOS Giaccess, if sound is on (0x1BAC5)"),
    0x465A: ("launch_torpedo", "Fire tube n: copy sub position and heading (+180 for tubes 7-10), speed = torpedo speed setting * 1350, one less torpedo"),
    0x4774: ("draw_torpedo_count", None),
    0x5946: ("damage_system", "Mark system (n mod 14) damaged once; hull damage += n+1; above 50 the sub is lost"),
    0x5B0E: ("draw_damage_panel", "Marks system n on the damage panel; 3/4/5 are the speed/depth/heading gauges"),
    0x5F10: ("ship_init", "Set up a mission ship: start position, hit points, speed, armed flag"),
    0x548A: ("ship_detect_sub", "Can this ship see the sub? Sets detection 18000 and the last known position/depth; also ships attacking the tender (slot 0)"),
    0x603E: ("ship_move", "One ship's move: waypoints, island avoidance, fleeing or hunting the last known position, gunfire, depth charges"),
    0x6A4C: ("course_to", "Course from one point to another, map units / 10"),
    0x6B06: ("distance", None),
    0x6CF0: ("ship_contacts", "Torpedo hits, collisions and the tender resupply check for one ship"),
    0x7EAE: ("lay_mine", None),
    0x85BE: ("mission_tick", "Clock, time limit, rescue and return-to-allied-waters checks"),
    0x8C5C: ("level_dialog", "Select Level, 0-9 into 0x1BACA"),
    0x9B54: ("sub_settings_dialog", "Submarine Settings (tree 10). Bug: Turn Rate Medium/Fast swapped"),
    0x9F52: ("ship_settings_dialog", "Ship Settings (tree 11). Bug: Tanker battle speed writes the PT Boat byte"),
    0xA366: ("loadout_dialog", "Torpedo:mine 24:0 23:2 22:4 21:6 20:8 19:10 into state 0x1D2 / 0xF2"),
    0xA5B8: ("island_at", "Terrain at a point on the map, from the colour of the map picture P.1 there: colour 3 TERRAIN_SHOAL (the shallows round an island: the sub runs aground, ships steer away, rescues happen here), 0 TERRAIN_LAND (the sub is lost), 1/2 TERRAIN_WATER"),
    0xBDE6: ("save_game", "GAMEn: state 3658, 0x1BAA8 52, 0x1BA80 40, 0x1CCC3 11, 0x1BB04 17, 0x1CD30 178, 0x1BADC 26"),
    0xBEEC: ("load_game", None),
    0xF2B0: ("fire_tubes", "Pick a free tube at the enabled end of the boat, then launch a torpedo or lay a mine"),
    0x113EA: ("tender_resupply", "Refuel, recharge, repair all systems, choose loadout again and reload torpedoes"),
    0x11610: ("xo_report", "Executive Officer's status report"),
    0x12650: ("load_mission", "Read one 2200-byte record from M"),
    0x126D4: ("assign_ship_name", "First unused SHIPLIST name in the class's range, wrapping to the start of the list. name is a ShipName, so its '+ FR_ASAHI_MARU' is just + 1 and 'DD_UMIKAZE|FR_ASAHI_MARU' is 89, the number of names"),
    0x127B4: ("class_of_shiplist_index", None),
}

# text offset: (name, comment)
GLOBALS = {
    # --- toolbox layer
    0x199F2: ("port_count", None),
    0x199F6: ("update_pending", "Set when a dialog closes; GetNextEvent then returns an update event"),
    0x19F5C: ("menu_game", "Menu numbers: Game 2, Reports 3, Settings 4, Mission 5, Special 6"),
    0x19F60: ("menu_reports", None),
    0x19F64: ("menu_settings", None),
    0x19F68: ("menu_mission", None),
    0x19F6C: ("menu_special", None),
    0x19F78: ("port_rects", "9 Rects {top,left,bottom,right}, one per screen port"),
    0x19FC0: ("g_map_mode", "Key M: map and mine-control screen (P.1 layout)"),
    0x19FC1: ("g_periscope_mode", "Key P: periscope screen; both 0 = bridge view (key C, only near the surface)"),
    0x1A06C: ("morse_table", "Morse code per character: length in the top 3 bits, then dots/dashes"),
    0x1A098: ("atan_table", None),
    0x1A8E6: ("gl_hchar", None),
    0x1A8E8: ("gl_wbox", None),
    0x1A8EA: ("gl_wchar", None),
    0x1A8EC: ("gl_hbox", None),
    0x1A8EE: ("phys_handle", "AES physical workstation handle from graf_handle"),
    0x1A8F0: ("vdi_handle", "Virtual workstation handle used by every VDI call"),
    0x1A90A: ("desk_x", None),
    0x1A90C: ("desk_y", None),
    0x1A90E: ("desk_h", None),
    0x1A910: ("desk_w", None),
    0x1AD36: ("work_in", None),
    0x1AD4C: ("work_out", None),
    0x1ADD8: ("psg_mixer", "YM2149 register 7 as found at start, restored after sounds"),
    0x1ADDC: ("mouse_latch", "Mouse button was down: report one mouse-down event per press"),
    0x1ADE0: ("qd", "QuickDraw globals, 0xCE bytes, laid out like the Mac's: dkGray/ltGray/gray/black/white patterns at +0xA2..+0xC2, thePort at +0xCA"),
    0x1ADE4: ("screen_port", None),
    0x1ADE8: ("screen_mfdb", None),
    0x1AE10: ("menus", "Menu bar: 9 menus x 0x158 bytes (Desk, File, Game, Reports, Settings, Mission, Special)"),
    0x1BA28: ("menu_count", None),
    0x1BA2C: ("port_list", None),
    0x1BA4C: ("menu_hit_menu", "Menu chosen, -1 for none"),
    0x1BA50: ("menu_hit_item", None),
    0x1BA54: ("saved_palette", "16 colours read at start, restored on quit"),
    0x1BA74: ("dlg_x", None),
    0x1BA76: ("dlg_y", None),
    0x1BA78: ("dlg_h", None),
    0x1BA7A: ("dlg_w", None),
    0x1BA7C: ("dlg_tree", None),
    # --- screens and pictures
    0x1CDE4: ("pic_1_1", "MFDB: control-room panel picture 1.1"),
    0x1CDF8: ("pic_t_0", "MFDB: title picture T.0, loaded straight to the screen"),
    0x1CE0C: ("pic_p_1", "MFDB: picture P.1 (mine control, lit buttons and lamps)"),
    0x1CE20: ("back_screen", "MFDB of the second 32 KB screen (512-byte aligned) used for page flipping"),
    0x1CF1C: ("port_instruments", "Top left: radar and readouts"),
    0x1CF20: ("port_minichart", "Top middle: small chart"),
    0x1CF24: ("port_damage", "Top right: sub diagram with damage marks"),
    0x1CF28: ("port_view", "Middle: periscope or bridge view"),
    0x1CF2C: ("port_panel", "Bottom: control panel"),
    0x1CF30: ("port_map", "Map screen: large chart"),
    0x1CF34: ("port_view_alt", None),
    0x1CF38: ("port_mine_control", "Map screen: mine control"),
    0x1CF3C: ("port_lower_right", None),
    0x1CFA8: ("sin_table", "sin(0..90 degrees) x 10000"),
    0x1DED2: ("phys_screen", "Physbase at start"),
    0x1DED6: ("view_distance", "Periscope list: distance of each object"),
    0x1DEFE: ("view_bearing", None),
    0x1DF26: ("view_object", None),
    0x1DF4E: ("view_count", None),
    0x1DF52: ("easter_egg_text", "'Nancy - I Love You', shown by Ctrl+Alt+right Shift+N"),
    # --- simulation timing and state
    0x1BAC0: ("horizon_y", "Line between sky and sea in the view"),
    0x1BAC4: ("g_rapid_sub", "Special > Rapid Sub ticked"),
    0x1BAC6: ("g_daytime", "1 = Settings > Day time, 0 = Night time; at night visual detection is halved"),
    0x1BAC7: ("g_suspended", "Game > Suspend"),
    0x1BAC9: ("g_time_scale", "1, or 10 with Rapid Sub"),
    0x1BAE0: ("g_destroy_done", "Completed Destroy missions (Growler's Flag)"),
    0x1BAE4: ("g_rescue_done", None),
    0x1BAE8: ("g_mine_done", None),
    0x1CC9A: ("g_dt", "Ticks since the last update (at most 20) x time scale"),
    0x1CC9E: ("g_last_tick", None),
    0x1CCA2: ("g_dt_ticks", None),
    0x199EE: ("_basepage", None),
    0x19A6C: ("_heap_size", "From the '%' command-line option, at least 2048"),
    0x1A8E2: ("_stack_size", "From the '=' command-line option, at least 1024"),
    0x19FC4: ("snd_radar_ping", "YM2149 register sets for play_sound, 14 bytes each"),
    0x19FD2: ("snd_gunfire", None),
    0x19FE0: ("snd_torpedo_launch", None),
    0x19FEE: ("snd_depth_charge", None),
    0x19FFC: ("snd_click", "Torpedo doors open/close"),
    0x1A00A: ("snd_alarm", "Sub spotted"),
    0x1A018: ("snd_pressure", "Hull creaking below 300 ft"),
    0x1A026: ("snd_pump", "Refuelling at the tender"),
    0x1A034: ("snd_explosion_1", None),
    0x1A042: ("snd_explosion_2", None),
    0x1A050: ("snd_morse_dash", None),
    0x1A05E: ("snd_morse_dot", None),
    0x1A91A: ("cursor_state", None),
    0x1ADDA: ("level_choice", "Object picked in the Select Level dialog"),
    0x1ADFC: ("menu_save_mfdb", "Screen area saved under a pulled-down menu"),
    0x1BAC8: ("g_menus_enabled", "MENUS_DISABLED while a ship has the sub spotted (Rapid Sub and some Settings/Mission items greyed out); MENUS_ENABLED again once detection drops below 14400. The saves hold 0 or 255; any non-zero value means enabled"),
    0x1BACC: ("g_aground", "Sub has run onto an island shoal"),
    0x1BAEC: ("g_mission_count", "Ships sunk or mines laid in the current mission, compared with the number required"),
    0x1BAF0: ("g_tender_alert", "Detection was caused by a ship near the tender, not by the sub: suppresses the XO's detection messages"),
    0x1CC96: ("g_ship_dt", "Ticks since the last mission tick (at most 20) x time scale, for ship movement"),
    0x1CCA6: ("radar_tick", None),
    0x1CCAA: ("radar_last_tick", None),
    0x1CCCE: ("mine_hit_reported", "A ship hit a mine this tick (report it once)"),
    0x1CDE2: ("g_date", "Date typed in at the start (month and day as a number), written into the Captain's Log"),
    0x1CEEC: ("island_quadrants", "Quadrants that contain islands, for ship_move's island avoidance"),
    0x1BA80: ("g_hull_damage", None),
    0x1BA84: ("g_pressure_strain", "Grows below depth 30000 until Hull Strength * 180"),
    0x1BA88: ("g_mine_slots_used", "Highest mine slot (1-10) laid so far"),
    0x1BAA8: ("g_alarm_cooldown", None),
    0x1BAAC: ("g_detection", "> 9000 detected; decays every tick"),
    0x1BAB0: ("g_attack_cooldown", "60 ticks between gunfire / depth-charge attempts"),
    0x1BAB4: ("g_last_known_x", "Sub position (map / 10) when last detected"),
    0x1BAB8: ("g_last_known_y", None),
    0x1BABC: ("g_last_known_depth", None),
    0x1BAC5: ("g_sound_on", None),
    0x1BACA: ("g_level", "Select Level 0-9"),
    0x1BACB: ("g_tender_visit", "Set after a resupply until the sub moves away"),
    0x1BACD: ("g_sub_afloat", "SUB_AFLOAT (3) while playing, SUB_LOST (0) once the sub is lost; mission_tick then offers to load a game or quit"),
    0x1BACE: ("g_damaged_systems", "14 flags; 9 fuel leak, 10 battery, 12 rudder, 13 dive planes"),
    0x1BADC: ("g_mission_clock", "Mission clock in screen frames (TickCount), only for timed missions; 3600 frames per unit of the time limit. Not scaled by Rapid Sub, stopped while suspended"),
    0x1BAF4: ("g_task_done", "Set when the mission's task succeeds (ships sunk, rescue made, mines laid); the mission completes on returning to allied waters"),
    0x1BB04: ("g_ship_turn_rate", None),
    0x1BB05: ("g_cruise_speed", "8/10/24 while the sub is undetected"),
    0x1BB06: ("g_battle_speed", "Per class: PT, Destroyer, Freighter, Troop, Tanker"),
    0x1BB0B: ("g_aggressive", "Per class, 0xFF = attacks a detected sub"),
    0x1BB10: ("g_hull_hardness", "Per class; hit damage scales with 7 - value"),
    0x1CCC3: ("g_sub_settings", "C3 accel, C4 turn, C5 dive, C6 battery, C7 fuel, C8 oxygen, C9 torpedo speed, CA diesel depth, CC hull"),
    0x1CD30: ("g_name_used", "89 x s16, -1 when the SHIPLIST name is in use"),
}

# Decompiler local names, per function (text offset): {current name: new name}.
# These follow Ghidra's own local names, so they only apply to an unchanged decompilation.
LOCALS = {
    0xFB28: {"iVar2": "case_off", "local_c": "unused"},   # the loop value is named by ghidra_types.py
    0x26C4: {'acStack_76': 'item_text', 'local_44': 'hilite_item', 'bVar1': 'chosen', 'local_18': 'left', 'local_20': 'right', 'local_24': 'bottom', 'local_1c': 'top', 'local_2c': 'x', 'local_30': 'y', 'local_34': 'item'},
    0x10774: {'local_146': 'key', 'local_18': 'sunk_count', 'local_14': 'shown', 'local_10': 'total_tons', 'local_c': 'line', 'buf': 'rec', 'acStack_3c': 'rec_name', 'buf3': 'date_text', 'buf2': 'text'},
    0x972C: {'local_15': 'm1', 'local_16': 'm2', 'local_17': 'd1', 'local_14': 'key1', 'local_10': 'key2', 'local_c': 'key3'},
    0xA366: {'sVar1': 'choice', 'local_26': 'selected', 'local_1a': 'obj', 'local_16': 'o'},
    0x33FC: {"iVar1": "slot"},
    0x3542: {"local_10": "sub", "local_8": "now", "n": "mine", "PStack_1c": "sub_pt", "RStack_18": "mine_area"},
    0xF2B0: {"local_9": "tube", "pTVar3": "tp"},
    0x465A: {"pTVar2": "slot"},
    0x3766: {"local_10": "target_speed"},
    0x3904: {"iVar3": "step", "iVar1": "old_x", "iVar2": "old_y", "iVar4": "dx", "iVar5": "dy"},
    0x4396: {"iVar1": "mine"},
    0xC468: {"local_54": "dist", "local_24": "bearing", "local_c": "plume", "local_62": "delay", "local_50": "width",
             "local_28": "inset", "local_2c": "count"},
    0x5946: {"RStack_c": "view_rect"},
    0x85BE: {"local_c": "last_tick", "local_8": "now", "local_10": "quadrant", "local_11": "reload", "RStack_1e": "screen"},
    0x113EA: {"local_14": "delay", "iVar2": "old_torpedoes", "iVar3": "new_torpedoes", "pLVar4": "gauge"},
    0x6CF0: {"local_16": "sub", "local_8": "dist", "local_12": "rel_course", "local_c": "hit_radius", "iVar3": "i",
             "PStack_22": "pt", "RStack_1e": "mine_area"},
    0xF4CC: {"local_8": "periscope", "sVar1": "old_direction", "local_a": "pel", "local_c": "color"},
    0x530A: {"local_20": "ev", "local_10": "old_port", "local_c": "window", "local_8": "part", "local_5": "key"},
    0xFCDA: {"PStack_8": "click"},
    0x10F1C: {"sVar3": "item", "cVar2": "ok"},
    0x548A: {"iVar3": "horiz_dist", "local_1c": "score", "local_c": "engine_factor", "local_18": "visibility"},
    0x603E: {"local_3e": "sub", "local_1c": "dist_to_last_known", "local_20": "dist_to_sub", "local_24": "charge_miss",
             "local_72": "i", "asStack_6e": "saved_colors", "local_8": "course", "local_2a": "step",
             "local_26": "target_x", "local_28": "target_y"},
}

JAVA = """import ghidra.app.script.GhidraScript;
import ghidra.program.model.symbol.*;
import ghidra.program.model.listing.*;
public class GatoLabels extends GhidraScript {
  static final String[] RENAMED = {"random", "torpedo_hits", "draw_speed_setting", "draw_door_lamp", "draw_panel_button", "draw_chart_number", "update_chart_number", "random_mission_dialog", "growler_mayday", "mission_over", "score_alert", "init_islands"};  // names an earlier version of this script gave
  public void run() throws Exception {
  String[][] fns = %s; String[][] gls = %s;
  for (String[] e : fns) {
    Function f = getFunctionAt(toAddr(e[0]));
    if (f == null) { println("NO FUNCTION at " + e[0] + " (" + e[1] + ")"); continue; }
    if (f.getName().startsWith("FUN_") || java.util.Arrays.asList(RENAMED).contains(f.getName()))
      f.setName(e[1], SourceType.USER_DEFINED);
    if (!e[2].isEmpty() && f.getComment() == null) f.setComment(e[2]);
    println(e[0] + " " + f.getName());
  }
  SymbolTable st = currentProgram.getSymbolTable();
  for (String[] e : gls) {
    var a = toAddr(e[0]); Symbol s = st.getPrimarySymbol(a);
    if (s == null || s.getSource() == SourceType.DEFAULT) st.createLabel(a, e[1], SourceType.USER_DEFINED).setPrimary();
    if (!e[2].isEmpty() && getPlateComment(a) == null) setPlateComment(a, e[2]);
    println(e[0] + " " + st.getPrimarySymbol(a).getName());
  }
}}"""


def java_array(table):
    rows = ['{"0x%x", "%s", "%s"}' % (BASE + off, name, (comment or "").replace('"', "'"))
            for off, (name, comment) in sorted(table.items())]
    return "{" + ", ".join(rows) + "}"


def rename_locals(url):
    # hand-written names, then the pattern-generated ones from ghidra_autolocals.py
    table = dict(LOCALS)
    auto = os.path.join(os.path.dirname(os.path.abspath(__file__)), "ghidra_locals.json")
    if os.path.exists(auto):
        for addr, renames in json.load(open(auto)).items():
            table.setdefault(int(addr, 16) - BASE, {}).update(renames)
    for off, renames in table.items():
        req = urllib.request.Request(url + "/rename_variables",
                                     data=json.dumps({"function": "0x%x" % (BASE + off),
                                                      "variable_renames": renames}).encode(),
                                     headers={"Content-Type": "application/json"})
        out = json.loads(urllib.request.urlopen(req, timeout=120).read())
        print("locals 0x%x: %s renamed, %s already done or failed" % (BASE + off, out.get("variables_renamed"),
                                                                    out.get("variables_failed")))


def main():
    url = (sys.argv[1] if len(sys.argv) > 1 else "http://127.0.0.1:8089").rstrip("/")
    code = JAVA % (java_array(FUNCTIONS), java_array(GLOBALS))
    req = urllib.request.Request(url + "/run_script_inline", data=json.dumps({"code": code}).encode(),
                                 headers={"Content-Type": "application/json"})
    out = json.loads(urllib.request.urlopen(req, timeout=300).read())
    print(out.get("console_output", out).split("--- SCRIPT OUTPUT ---")[-1].strip())
    rename_locals(url)


if __name__ == "__main__":
    main()
