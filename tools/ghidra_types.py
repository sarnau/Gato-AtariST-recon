#!/usr/bin/env python3
"""Type GATO.PRG's library code in a running Ghidra: names, prototypes,
structs, enums, register conventions and per-call OS signatures.

    python3 tools/ghidra_types.py [http://127.0.0.1:8089]

Run tools/ghidra_labels.py first for the game's own routines. Like that
script it talks to the GhidraMCP HTTP server (run_script_inline enabled).
Addresses are Ghidra addresses (TEXT loaded at 0x10000).

What it applies:
  * GEM, Atari OS, Lattice C and game structs/enums (categories /Atari,
    /Lattice, /GATO)
  * the 114 AES/VDI bindings, named and typed as in the Atari GEM docs
  * the Lattice C 3.0x runtime (stdio, level 1 and level 0 I/O, memory pool,
    strings) and the gemdos/bios/xbios dispatchers, whose function-number
    argument is an enum of the official call names
  * a call-site signature for every gemdos/xbios call, so the decompiler
    shows e.g. xbios(Setscreen, logLoc, physLoc, res)
  * register-based helpers: lmul/ldiv/ulmul (D0, D1), vdi/aes (A0)
  * types on the known globals
"""
import json
import sys
import urllib.request

URL = "http://127.0.0.1:8089"

# ---------------------------------------------------------------- types
# (category, name, size, [(offset, type, field)]); types: u8 s8 char s16 u16
# s32 u32 void, T*, T[n], or a name defined earlier in this list
STRUCTS = [
    ("/Atari", "OBJECT", 24, [(0, "s16", "ob_next"), (2, "s16", "ob_head"), (4, "s16", "ob_tail"),
                              (6, "u16", "ob_type"), (8, "u16", "ob_flags"), (10, "u16", "ob_state"),
                              (12, "void*", "ob_spec"), (16, "s16", "ob_x"), (18, "s16", "ob_y"),
                              (20, "s16", "ob_width"), (22, "s16", "ob_height")]),
    ("/Atari", "TEDINFO", 28, [(0, "char*", "te_ptext"), (4, "char*", "te_ptmplt"), (8, "char*", "te_pvalid"),
                               (12, "s16", "te_font"), (14, "s16", "te_junk1"), (16, "s16", "te_just"),
                               (18, "s16", "te_color"), (20, "s16", "te_junk2"), (22, "s16", "te_thickness"),
                               (24, "s16", "te_txtlen"), (26, "s16", "te_tmplen")]),
    ("/Atari", "MFDB", 20, [(0, "void*", "fd_addr"), (4, "s16", "fd_w"), (6, "s16", "fd_h"),
                            (8, "s16", "fd_wdwidth"), (10, "s16", "fd_stand"), (12, "s16", "fd_nplanes"),
                            (14, "s16", "fd_r1"), (16, "s16", "fd_r2"), (18, "s16", "fd_r3")]),
    ("/Atari", "MFORM", 74, [(0, "s16", "mf_xhot"), (2, "s16", "mf_yhot"), (4, "s16", "mf_nplanes"),
                             (6, "s16", "mf_fg"), (8, "s16", "mf_bg"), (10, "s16[16]", "mf_mask"),
                             (42, "s16[16]", "mf_data")]),
    ("/Atari", "VDIPB", 20, [(0, "s16*", "contrl"), (4, "s16*", "intin"), (8, "s16*", "ptsin"),
                             (12, "s16*", "intout"), (16, "s16*", "ptsout")]),
    ("/Atari", "AESPB", 24, [(0, "s16*", "control"), (4, "s16*", "global"), (8, "s16*", "intin"),
                             (12, "s16*", "intout"), (16, "void**", "addrin"), (20, "void**", "addrout")]),
    ("/Atari", "BASEPAGE", 0x100, [(0x00, "void*", "p_lowtpa"), (0x04, "void*", "p_hitpa"), (0x08, "void*", "p_tbase"),
                                   (0x0C, "s32", "p_tlen"), (0x10, "void*", "p_dbase"), (0x14, "s32", "p_dlen"),
                                   (0x18, "void*", "p_bbase"), (0x1C, "s32", "p_blen"), (0x20, "char*", "p_dta"),
                                   (0x24, "void*", "p_parent"), (0x28, "s32", "p_resrvd0"), (0x2C, "char*", "p_env"),
                                   (0x30, "char[80]", "p_resrvd1"), (0x80, "char[128]", "p_cmdlin")]),
    # Lattice C 3.0x
    ("/Lattice", "FILE", 24, [(0, "char*", "_ptr"), (4, "s32", "_rcnt"), (8, "s32", "_wcnt"),
                              (12, "char*", "_base"), (16, "IoFlags", "_flag"), (17, "s8", "_file"),
                              (18, "s32", "_size"), (22, "char", "_cbuff")]),
    ("/Lattice", "DFILE", 8, [(0, "void*", "handler"), (4, "s32", "fh")]),
    ("/Lattice", "UFB", 6, [(0, "UfbFlags", "ufbflg"), (1, "UfbType", "ufbtyp"), (2, "DFILE*", "ufbfh")]),
    # open()'s device-name table entry. The names DEVNAME and _devtab are ours: no Lattice header declares the table
    ("/Lattice", "DEVNAME", 9, [(0, "UfbType", "type"), (1, "char[8]", "name")]),
    # GATO's Mac Toolbox look-alike layer
    ("/GATO/Toolbox", "Rect", 8, [(0, "s16", "top"), (2, "s16", "left"), (4, "s16", "bottom"), (6, "s16", "right")]),
    ("/GATO/Toolbox", "Point", 4, [(0, "s16", "v"), (2, "s16", "h")]),
    ("/GATO/Toolbox", "EventRecord", 16, [(0, "EventWhat", "what"), (2, "s32", "message"), (6, "s32", "when"),
                                           (10, "Point", "where"), (14, "s16", "modifiers")]),
    ("/GATO/Toolbox", "GrafPort", 0x76, [(0x12, "Rect", "portRect"), (0x1E, "Rect", "clipRect"),
                                          (0x36, "Point", "pnLoc")]),
    ("/GATO/Toolbox", "Dialog", 0x76, []),
    ("/GATO/Toolbox", "QDGlobals", 0xCE, [(0xA2, "u8[8]", "dkGray"), (0xAA, "u8[8]", "ltGray"), (0xB2, "u8[8]", "gray"),
                                           (0xBA, "u8[8]", "black"), (0xC2, "u8[8]", "white"),
                                           (0xCA, "GrafPort*", "thePort")]),
    ("/GATO/Toolbox", "Picture", 0x20, [(0, "u32", "size"), (4, "s32", "left"), (8, "s32", "top"), (12, "s32", "width"),
                                         (16, "s32", "height"), (0x14, "Rect", "frame"), (0x1C, "void*", "data")]),
    ("/GATO/Toolbox", "MenuItem", 8, [(0, "char*", "text"), (4, "char*", "shortcut")]),
    ("/GATO/Toolbox", "Menu", 0x158, [(0, "char[12]", "title"), (0xC, "Rect", "titleRect"),
                                       (0x14, "MenuItem[20]", "items"), (0xB4, "s32[20]", "disabled"),
                                       (0x104, "s32[20]", "checked"), (0x154, "s32", "item_count")]),
    # GATO, see FORMATS.md
    ("/GATO", "ShipListEntry", 38, [(0, "u32", "tonnage"), (6, "char[12]", "name"), (36, "u8", "type")]),
    ("/GATO", "MissionHeader", 264, [(0, "char[256]", "orders"), (256, "u8", "required"), (257, "bool", "accomplished"),
                                      (258, "MissionCategory", "category"), (260, "u8", "target_quadrant"),
                                      (261, "u8", "hours"), (262, "u8", "ship_count")]),
    ("/GATO", "ShipSlot", 242, [(0, "u8", "next_waypoint"), (31, "s8", "hit_points"), (32, "u8", "waypoint_count"), (33, "u8", "loop_waypoint"),
                                (34, "s32[21]", "waypoint_x"), (118, "s32[21]", "waypoint_y"), (202, "s32", "x"),
                                (206, "s32", "y"), (218, "s32", "course"), (222, "s16", "x10"), (224, "s16", "y10"),
                                (226, "s16", "echo_x"), (228, "s16", "echo_y"), (230, "s16", "echo_timer"),
                                (232, "ShipClass", "ship_class"), (233, "ShipArmament", "armed"), (234, "ShipName", "name_index"),
                                (238, "s32", "speed")]),
    ("/GATO", "TubeSlot", 38, [(0, "TubeActive", "active"), (1, "TubeLoad", "is_mine"), (2, "s16", "x10"), (4, "s16", "y10"),
                               (10, "s32", "heading"), (14, "s32", "run_time"), (18, "s32", "x"), (22, "s32", "y")]),
    ("/GATO", "MineSlot", 12, [(0, "s32", "timer"), (4, "s32", "x10"), (8, "s32", "y10")]),
    # control-panel records inside the sub record
    ("/GATO", "TubePanel", 0x1A8, [(0, "TubeDoors", "stern_open"), (1, "TubeDoors", "bow_open"), (2, "s32", "torpedoes"),
                                   (6, "TubeSlot[11]", "tubes")]),
    ("/GATO", "Dial", 0x26, [(0x00, "s32", "needle_value"), (0x04, "s32", "shown_value"), (0x08, "s32", "max"),
                             (0x0C, "s32", "needle_length"), (0x10, "s32", "value"), (0x14, "s16", "y"), (0x16, "s16", "x"),
                             (0x18, "s16", "text_y"), (0x1A, "s16", "text_x"), (0x1C, "Rect", "text_rect")]),
    ("/GATO", "LevelGauge", 0x20, [(0x00, "s32", "value"), (0x04, "s32", "shown_value"), (0x08, "s32", "low_level"),
                                   (0x0C, "Rect", "bar_rect"), (0x14, "Rect", "lamp_rect"), (0x1C, "s16", "text_y"),
                                   (0x1E, "s16", "text_x")]),
    ("/GATO", "OxygenGauge", 0x10, [(0x00, "s32", "value"), (0x04, "s32", "shown_value"), (0x08, "Rect", "lamp_rect")]),
    ("/GATO", "Flash", 10, [(0, "FlashKind", "kind"), (1, "u8", "count"), (2, "Rect", "rect")]),
    ("/GATO", "PowerPanel", 0x22, [(0x00, "Rect[3]", "buttons"), (0x20, "Propulsion", "mode")]),
    ("/GATO", "Periscope", 10, [(0, "Rect", "button"), (8, "PeriscopeState", "up"), (9, "PeriscopeDirection", "direction")]),
    ("/GATO", "Helm", 2, [(0, "DivePlanes", "dive_planes"), (1, "Rudder", "rudder")]),
    ("/GATO", "Throttle", 2, [(0, "s8", "setting"), (1, "s8", "shown")]),
    # the sub record: game state + 0xF2, what most routines are passed
    ("/GATO", "Sub", 0xD58, [(0x00, "u8", "mines"), (0x01, "u8", "next_mine_slot"), (0x4A, "MineSlot[11]", "laid_mines"),
                             (0xDE, "TubePanel", "tube_panel"), (0x2A2, "Dial", "depth"), (0x2C8, "Dial", "speed"),
                             (0x2EE, "Dial", "heading"), (0x314, "Periscope", "periscope"),
                             (0x31E, "Throttle", "throttle"), (0x320, "Helm", "helm"), (0x32A, "s32", "radar_angle"),
                             (0x32E, "s32", "radar_drawn_angle"), (0x332, "RadarPower", "radar_on"),
                             (0x334, "LevelGauge", "battery"), (0x354, "LevelGauge", "fuel"),
                             (0x374, "OxygenGauge", "oxygen"), (0x384, "s32", "x"), (0x388, "s32", "y"),
                             (0x390, "s16", "x10"), (0x392, "s16", "y10"), (0x394, "PowerPanel", "power"),
                             (0x3B6, "Flash", "power_flash"), (0x3C0, "Flash", "damage_flash"),
                             (0x3CA, "MissionHeader", "mission"), (0x4D6, "ShipSlot[9]", "ships")]),
    ("/GATO", "GameState", 0xE4A, [(0xF2, "Sub", "sub")]),
    # the save file's status blocks (see FORMATS.md); fields carry what used to be separate globals
    ("/GATO", "GameStatus", 52, [(0x0, "s32", "alarm_cooldown", "Counts down; the detection alarm sounds at most once per 240"),
                       (0x4, "s32", "detection", "> 9000 detected; decays every tick"),
                       (0x8, "s32", "attack_cooldown", "60 ticks between gunfire / depth-charge attempts"),
                       (0xC, "s32", "last_known_x", "Sub position (map / 10) when last detected"),
                       (0x10, "s32", "last_known_y"),
                       (0x14, "s32", "last_known_depth"),
                       (0x18, "s32", "horizon_y", "Line between sky and sea in the view"),
                       (0x1C, "RapidSub", "rapid_sub", "Special > Rapid Sub (time x 10); switched off while a ship has the sub spotted"),
                       (0x1D, "SoundSetting", "sound_on", "Settings > Sound"),
                       (0x1E, "Daytime", "daytime", "Settings > Day time / Night time; at night visual detection is halved"),
                       (0x1F, "GameRunState", "suspended", "Game > Suspend / Continue: while suspended the simulation, mission clock, window clicks and keys are ignored"),
                       (0x20, "MenuLock", "menus_enabled", "MENUS_DISABLED while a ship has the sub spotted (Rapid Sub and some Settings/Mission items greyed out); MENUS_ENABLED again once detection drops below 14400. The saves hold 0 or 255; any non-zero value means enabled"),
                       (0x21, "s8", "time_scale", "1, or 10 with Rapid Sub"),
                       (0x22, "GameLevel", "level", "Settings > Level, 0 (easiest) to 9"),
                       (0x23, "TenderVisit", "tender_visit", "TENDER_RESUPPLIED after a resupply until the sub is 1000 or more from the tender again, so each visit resupplies once"),
                       (0x24, "bool", "aground", "Sub has run onto an island shoal"),
                       (0x25, "SubStatus", "sub_afloat", "SUB_LOST ends the game (hull damage over 50, collision, island, oxygen, mine); mission_tick then offers to load a game or quit"),
                       (0x26, "DamageState[14]", "damaged_systems", "Subsystem states indexed by the SYS_* constants, from SYS_PERISCOPE (0) through SYS_DIVE_PLANES (13)")]),
    ("/GATO", "SubCondition", 40, [(0x0, "s32", "hull_damage", "Hull damage; above 50 the sub is lost"),
                       (0x4, "s32", "pressure_strain", "Grows below depth 30000 until Hull Strength * 180"),
                       (0x8, "s32", "mine_slots_used", "Highest mine slot (1-10) laid so far"),
                       (0xC, "s32[7]", "unused", "Never referenced; 0 in every save")]),
    ("/GATO", "MissionProgress", 26, [(0x0, "s32", "mission_clock", "Mission clock in screen frames (TickCount), only for timed missions; 3600 frames per unit of the time limit. Not scaled by Rapid Sub, stopped while suspended"),
                       (0x4, "s32", "destroy_done", "Completed Destroy missions (Growler's Flag)"),
                       (0x8, "s32", "rescue_done", "Completed Rescue missions (Growler's Flag)"),
                       (0xC, "s32", "mine_done", "Completed Mine missions (Growler's Flag)"),
                       (0x10, "s32", "mission_count", "Ships sunk or mines laid in the current mission, compared with the number required"),
                       (0x14, "s32", "tender_alert", "Detection was caused by a ship near the tender, not by the sub: suppresses the XO's detection messages"),
                       (0x18, "TaskState", "task_done", "Set when the mission's task succeeds (ships sunk, rescue made, mines laid); the mission completes on returning to allied waters"),
                       (0x19, "u8", "pad")]),
    ("/GATO", "ShipSettings", 17, [(0x0, "u8", "turn_rate", "Ship Settings > Turn Rate; stored and saved but never read"),
                       (0x1, "s8", "cruise_speed", "8/10/24 while the sub is undetected"),
                       (0x2, "u8[5]", "battle_speed", "Per class (PT, Destroyer, Freighter, Troop, Tanker); only read by the Radar Operator's report"),
                       (0x7, "u8[5]", "aggressive", "Per class, 0xFF = attacks a detected sub"),
                       (0xC, "u8[5]", "hull_hardness", "Per class; hit damage scales with 7 - value")]),
    ("/GATO", "SubSettings", 11, [(0, "u8", "acceleration"), (1, "u8", "turn_rate"), (2, "u8", "dive_rate"),
                                  (3, "u8", "battery"), (4, "u8", "fuel"), (5, "u8", "oxygen"),
                                  (6, "u8", "torpedo_speed"), (7, "u8", "diesel_depth"), (8, "u8", "unused_cb"),
                                  (9, "u8", "hull_strength"), (10, "u8", "unused_cd")]),
]

# (category, name, size, {member: value})
ENUMS = [
    ("/GATO", "ShipClass", 1, {"PT_BOAT": 0, "DESTROYER": 1, "FREIGHTER": 2, "TROOP_CARRIER": 3, "TANKER": 4,
                               "SUB_TENDER": 5}),
    ("/GATO", "MissionCategory", 1, {"MISSION_DESTROY": 1, "MISSION_RESCUE": 2, "MISSION_MINE": 3}),
    # handle_ctrl_key's switch value: offset of the matching ctrl_key_table entry + 8
    ("/GATO", "CtrlKeyCase", 4, {"CTRL_D": 0x08, "CTRL_V": 0x10, "CTRL_M": 0x18, "CTRL_S": 0x20, "CTRL_L": 0x28,
                                 "CTRL_T": 0x30, "CTRL_E": 0x38, "CTRL_R": 0x40, "CTRL_Q": 0x48, "CTRL_N": 0x50}),
    ("/GATO/Toolbox", "PosMode", 4, {"fsAtMark": 0, "fsFromStart": 1, "fsFromLEOF": 2, "fsFromMark": 3}),   # Mac File Manager positioning modes, SetFPos
    ("/Lattice", "CtypeFlags", 1, {"_NONE": 0, "_U": 1, "_L": 2, "_N": 4, "_S": 8, "_P": 0x10, "_C": 0x20, "_B": 0x40, "_X": 0x80}),   # _ctype[] bits, Lattice CTYPE.H (_NONE is ours, so a zero test reads as such)
    ("/Lattice", "IoFlags", 1, {"_IO_NONE": 0, "_IOREAD": 1, "_IOWRT": 2, "_IONBF": 4, "_IOMYBUF": 8, "_IOEOF": 0x10, "_IOERR": 0x20, "_IOLBF": 0x40, "_IORW": 0x80}),   # FILE._flag, Lattice STDIO.H (one byte in this older Lattice; _IO_NONE is ours: 0 marks a free _iob slot)
    ("/Lattice", "Errno", 4, {"EOSERR": -1, "EPERM": 1, "ENOENT": 2, "ESRCH": 3, "EINTR": 4, "EIO": 5, "ENXIO": 6, "E2BIG": 7, "ENOEXEC": 8, "EBADF": 9, "ECHILD": 10, "EAGAIN": 11, "ENOMEM": 12, "EACCES": 13, "EFAULT": 14, "ENOTBLK": 15, "EBUSY": 16, "EEXIST": 17, "EXDEV": 18, "ENODEV": 19, "ENOTDIR": 20, "EISDIR": 21, "EINVAL": 22, "ENFILE": 23, "EMFILE": 24, "ENOTTY": 25, "ETXTBSY": 26, "EFBIG": 27, "ENOSPC": 28, "ESPIPE": 29, "EROFS": 30, "EMLINK": 31, "EPIPE": 32, "EDOM": 33, "ERANGE": 34}),   # errno values, Lattice ERROR.H
    ("/Lattice", "UfbType", 1, {"D_DISK": 0, "D_CON": 1, "D_PRN": 2, "D_AUX": 3, "D_NULL": 4}),   # UFB.ufbtyp, Lattice IOS1.H
    ("/Lattice", "UfbFlags", 1, {"UFB_AP": 8, "UFB_NT": 0x10, "UFB_WA": 0x20, "UFB_RA": 0x40, "UFB_OP": 0x80}),   # UFB.ufbflg, Lattice IOS1.H (MSDOS1 values)
    ("/Lattice", "OpenFlags", 4, {"O_RDONLY": 0, "O_WRONLY": 1, "O_RDWR": 2, "O_NDELAY": 4, "O_APPEND": 8, "O_SDRW": 0x10, "O_SDW": 0x20, "O_SDN": 0x40, "O_PVT": 0x80,
                                  "O_CREAT": 0x100, "O_TRUNC": 0x200, "O_EXCL": 0x400, "O_UNIQ": 0x2000, "O_TEMP": 0x4000, "O_RAW": 0x8000}),   # open() flags from Lattice FCNTL.H (O_SDR = 0x30 is two bits)
    ("/Lattice", "SeekWhence", 4, {"SEEK_SET": 0, "SEEK_CUR": 1, "SEEK_END": 2}),   # lseek / Fseek seek mode
    ("/GATO/Toolbox", "CursorState", 2, {"CURSOR_ARROW": 0}),   # cursor_state: only ever set to 0, alongside graf_mouse(ARROW)
    ("/GATO/Toolbox", "MouseLatch", 2, {"MOUSE_RELEASED": 0, "MOUSE_HELD": 1}),   # mouse_latch: one mouseDown per press
    ("/GATO/Toolbox", "UpdateRequest", 4, {"UPDATE_NONE": 0, "UPDATE_REQUESTED": 1}),
    # island_at's result, from the colour of the map picture P.1 at a point
    ("/GATO", "Terrain", 4, {"TERRAIN_WATER": 0, "TERRAIN_SHOAL": 1, "TERRAIN_LAND": 2}),
    # VDI colour index -> the game's palette (registers 0, 3, 1, 2 in medium resolution; palette from 1.1 / P.1)
    ("/GATO", "GameColor", 4, {"COLOR_BLACK": 0, "COLOR_WHITE": 1, "COLOR_BLUE": 2, "COLOR_RED": 3}),
    ("/GATO", "DivePlanes", 1, {"PLANES_UP": -1, "PLANES_CENTRE": 0, "PLANES_DOWN": 1}),
    ("/GATO", "Rudder", 1, {"RUDDER_LEFT": -1, "RUDDER_CENTRE": 0, "RUDDER_RIGHT": 1}),
    ("/GATO", "TenderVisit", 1, {"TENDER_AWAY": 0, "TENDER_RESUPPLIED": 1}),
    ("/GATO", "HitResult", 1, {"HIT_DAMAGED": 0, "HIT_SUNK": 1}),
    ("/GATO", "ShipArmament", 1, {"SHIP_UNARMED": 0, "SHIP_ARMED": 1}),
    ("/GATO", "TubeActive", 1, {"TUBE_IDLE": 0, "TUBE_FIRED": 1}),   # TubeSlot.active: 1 while its torpedo runs or its mine is laid
    ("/GATO", "TubeLoad", 1, {"LOAD_TORPEDO": 0, "LOAD_MINE": 1}),   # TubeSlot.is_mine
    ("/GATO", "PeriscopeDirection", 1, {"LOOK_AHEAD": 0, "LOOK_STARBOARD": 1, "LOOK_ASTERN": 2, "LOOK_PORT": 3}),   # Periscope.direction; view bearing = heading + direction * 90
    ("/GATO", "TubeDoors", 1, {"DOORS_CLOSED": 0, "DOORS_OPEN": 1}),   # TubePanel.stern_open / bow_open
    ("/GATO", "PeriscopeState", 1, {"PERISCOPE_DOWN": 0, "PERISCOPE_UP": 1}),   # Periscope.up
    ("/GATO", "FlashKind", 1, {"FLASH_OFF": 1, "FLASH_ON": 2}),   # Flash.kind: request to flash_button; count is 1 while the button is inverted
    ("/GATO", "RadarPower", 1, {"RADAR_OFF": 0, "RADAR_ON": 1}),   # Sub.radar_on: on above 46 ft, off below
    ("/GATO", "MenuLock", 1, {"MENUS_DISABLED": 0, "MENUS_ENABLED": 1}),
    ("/GATO", "GameRunState", 1, {"GAME_RUNNING": 0, "GAME_SUSPENDED": 1}),
    ("/GATO", "SubStatus", 1, {"SUB_LOST": 0, "SUB_AFLOAT": 3}),
    ("/GATO", "TaskState", 1, {"TASK_IN_PROGRESS": 0, "TASK_DONE": 1}),
    ("/GATO", "Daytime", 1, {"NIGHT_TIME": 0, "DAY_TIME": 1}),
    ("/GATO", "SoundSetting", 1, {"SOUND_OFF": 0, "SOUND_ON": 1}),
    ("/GATO", "RapidSub", 1, {"RAPID_SUB_OFF": 0, "RAPID_SUB_ON": 1}),
    ("/GATO", "GameLevel", 1, {"LEVEL_%d" % n: n for n in range(10)}),
    ("/GATO", "MapScreen", 1, {"MAIN_SCREEN": 0, "MAP_SCREEN": 1}),
    ("/GATO", "ViewKind", 1, {"VIEW_BRIDGE": 0, "VIEW_PERISCOPE": 1}),
    ("/GATO", "Propulsion", 1, {"PROP_ELECTRIC": 0, "PROP_OFF": 1, "PROP_DIESEL": 2}),
    ("/GATO/Toolbox", "WindowPart", 4, {"inDesk": 0, "inMenuBar": 1, "inContent": 3}),
    ("/GATO", "MenuId", 4, {"MENU_NONE": -1, "MENU_DESK": 0, "MENU_FILE": 1, "MENU_GAME": 2, "MENU_REPORTS": 3, "MENU_SETTINGS": 4,
                            "MENU_MISSION": 5, "MENU_SPECIAL": 6}),
    ("/GATO", "DialogTree", 4, {"TREE_ABOUT": 0, "TREE_LEVEL": 1, "TREE_EXTRA_MISSIONS": 2, "TREE_ABOUT_3": 3,
                                "TREE_ABOUT_4": 4, "TREE_ABOUT_5": 5, "TREE_ABOUT_6": 6, "TREE_CONFIRM": 7,
                                "TREE_QUIT": 8, "TREE_LOAD_SAVE": 9, "TREE_SUB_SETTINGS": 10,
                                "TREE_SHIP_SETTINGS": 11, "TREE_LOADOUT": 12}),
    ("/GATO/Toolbox", "EventWhat", 2, {"nullEvent": 0, "mouseDown": 1, "keyDown": 3, "updateEvt": 6}),
    ("/GATO", "DamageSystem", 4, {"SYS_PERISCOPE": 0, "SYS_CONTROL_ROOM": 1, "SYS_RADAR": 2, "SYS_SPEED_GAUGE": 3,
                                  "SYS_DEPTH_GAUGE": 4, "SYS_HEADING_GAUGE": 5, "SYS_AFT_TORPEDO": 6,
                                  "SYS_FORWARD_TORPEDO": 7, "SYS_RADIO": 8, "SYS_FUEL_TANK": 9,
                                  "SYS_BATTERY": 10, "SYS_ENGINE_ROOM": 11, "SYS_RUDDER": 12, "SYS_DIVE_PLANES": 13}),
    ("/GATO", "DamageState", 1, {"SYSTEM_INTACT": 0, "SYSTEM_DAMAGED": 1}),
    ("/Atari", "GEMDOS_FN", 4, {"Pterm0": 0, "Cconin": 1, "Cconout": 2, "Cauxin": 3, "Cauxout": 4, "Cprnout": 5,
                                "Crawio": 6, "Crawcin": 7, "Cnecin": 8, "Cconws": 9, "Cconrs": 10, "Cconis": 11,
                                "Dsetdrv": 14, "Cconos": 16, "Cprnos": 17, "Cauxis": 18, "Cauxos": 19, "Dgetdrv": 25,
                                "Fsetdta": 26, "Super": 32, "Tgetdate": 42, "Tsetdate": 43, "Tgettime": 44,
                                "Tsettime": 45, "Fgetdta": 47, "Sversion": 48, "Ptermres": 49, "Dfree": 54,
                                "Dcreate": 57, "Ddelete": 58, "Dsetpath": 59, "Fcreate": 60, "Fopen": 61,
                                "Fclose": 62, "Fread": 63, "Fwrite": 64, "Fdelete": 65, "Fseek": 66, "Fattrib": 67,
                                "Fdup": 69, "Fforce": 70, "Dgetpath": 71, "Malloc": 72, "Mfree": 73, "Mshrink": 74,
                                "Pexec": 75, "Pterm": 76, "Fsfirst": 78, "Fsnext": 79, "Frename": 86, "Fdatime": 87}),
    ("/Atari", "BIOS_FN", 4, {"Getmpb": 0, "Bconstat": 1, "Bconin": 2, "Bconout": 3, "Rwabs": 4, "Setexc": 5,
                              "Tickcal": 6, "Getbpb": 7, "Bcostat": 8, "Mediach": 9, "Drvmap": 10, "Kbshift": 11}),
    ("/Atari", "XBIOS_FN", 4, {"Initmous": 0, "Ssbrk": 1, "Physbase": 2, "Logbase": 3, "Getrez": 4, "Setscreen": 5,
                               "Setpalette": 6, "Setcolor": 7, "Floprd": 8, "Flopwr": 9, "Flopfmt": 10,
                               "Midiws": 12, "Mfpint": 13, "Iorec": 14, "Rsconf": 15, "Keytbl": 16, "Random": 17,
                               "Protobt": 18, "Flopver": 19, "Scrdmp": 20, "Cursconf": 21, "Settime": 22,
                               "Gettime": 23, "Bioskeys": 24, "Ikbdws": 25, "Jdisint": 26, "Jenabint": 27,
                               "Giaccess": 28, "Offgibit": 29, "Ongibit": 30, "Xbtimer": 31, "Dosound": 32,
                               "Setprt": 33, "Kbdvbase": 34, "Kbrate": 35, "Prtblk": 36, "Vsync": 37,
                               "Supexec": 38, "Puntaes": 39, "Blitmode": 64}),
    ("/Atari", "FMD_MODE", 4, {"FMD_START": 0, "FMD_GROW": 1, "FMD_SHRINK": 2, "FMD_FINISH": 3}),
    ("/Atari", "GRAF_MOUSE_FORM", 4, {"ARROW": 0, "TEXT_CRSR": 1, "HOURGLASS": 2, "POINT_HAND": 3, "FLAT_HAND": 4,
                                      "THIN_CROSS": 5, "THICK_CROSS": 6, "OUTLN_CROSS": 7, "USER_DEF": 255,
                                      "M_OFF": 256, "M_ON": 257}),
    ("/Atari", "WIND_UPDATE_MODE", 4, {"END_UPDATE": 0, "BEG_UPDATE": 1, "END_MCTRL": 2, "BEG_MCTRL": 3}),
    ("/Atari", "RSRC_TYPE", 4, {"R_TREE": 0, "R_OBJECT": 1, "R_TEDINFO": 2, "R_ICONBLK": 3, "R_BITBLK": 4,
                                "R_STRING": 5, "R_IMAGEDATA": 6, "R_OBSPEC": 7, "R_TEPTEXT": 8, "R_TEPTMPLT": 9,
                                "R_TEPVALID": 10, "R_IBPMASK": 11, "R_IBPDATA": 12, "R_IBPTEXT": 13,
                                "R_BIPDATA": 14, "R_FRSTR": 15, "R_FRIMG": 16}),
    ("/Atari", "VDI_WRMODE", 4, {"MD_REPLACE": 1, "MD_TRANS": 2, "MD_XOR": 3, "MD_ERASE": 4}),
    ("/Atari", "VDI_TEXT_EFFECT", 4, {"TXT_NORMAL": 0, "TXT_THICKENED": 1, "TXT_LIGHT": 2,
                                        "TXT_SKEWED": 4, "TXT_UNDERLINED": 8,
                                        "TXT_OUTLINED": 16, "TXT_SHADOWED": 32}),
    # vsf_style's index for FIS_PATTERN (GEM's standard patterns): 1-8 shades of increasing density, then 9-24
    ("/Atari", "VDI_FILL_STYLE", 4, {"PAT_SHADE_1": 1, "PAT_SHADE_2": 2, "PAT_SHADE_3": 3, "PAT_SHADE_4": 4,
                                     "PAT_SHADE_5": 5, "PAT_SHADE_6": 6, "PAT_SHADE_7": 7, "PAT_SHADE_8": 8,
                                     "PAT_BRICK": 9, "PAT_DIAGONAL_BRICK": 10, "PAT_GRASS": 11, "PAT_TREES": 12,
                                     "PAT_DASHED_CROSS": 13, "PAT_COBBLESTONE": 14, "PAT_SAND": 15,
                                     "PAT_ROUGH_WEAVE": 16, "PAT_QUILT": 17, "PAT_PATTERNED_CROSS": 18,
                                     "PAT_BALLS": 19, "PAT_VERTICAL_SCALES": 20, "PAT_DIAGONAL_SCALES": 21,
                                     "PAT_CHECKER": 22, "PAT_FILLED_DIAMOND": 23, "PAT_HERRINGBONE": 24}),
    ("/Atari", "VDI_LINE_STYLE", 4, {"SOLID": 1, "LONGDASH": 2, "DOT": 3, "DASHDOT": 4, "DASH": 5, "DASH2DOT": 6,
                                     "USERLINE": 7}),
    ("/Atari", "VDI_INTERIOR", 4, {"FIS_HOLLOW": 0, "FIS_SOLID": 1, "FIS_PATTERN": 2, "FIS_HATCH": 3, "FIS_USER": 4}),
    ("/Atari", "VDI_LOGIC_OP", 4, {"ALL_WHITE": 0, "S_AND_D": 1, "S_AND_NOTD": 2, "S_ONLY": 3, "NOTS_AND_D": 4,
                                   "D_ONLY": 5, "S_XOR_D": 6, "S_OR_D": 7, "NOT_SORD": 8, "NOT_SXORD": 9,
                                   "NOT_D": 10, "S_OR_NOTD": 11, "NOT_S": 12, "NOTS_OR_D": 13, "NOT_SANDD": 14,
                                   "ALL_BLACK": 15}),
]



def ship_name_enum():
    """SHIPLIST index -> name, as enum members: type prefix + the name in capitals (from decoded/ships.csv)."""
    import csv
    import os
    import re
    prefix = {"Freighter": "FR", "Tanker": "TK", "Troop Carrier": "TC", "PT Boat": "PT", "Destroyer": "DD"}
    path = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "decoded", "ships.csv")
    members = {"SHIP_NONE": -1}
    for row in csv.DictReader(open(path)):
        name = "%s_%s" % (prefix[row["type_name"]], re.sub(r"[^A-Z0-9]+", "_", row["name"].upper()).strip("_"))
        base, n = name, 2
        while name in members:
            name, n = "%s_%d" % (base, n), n + 1
        members[name] = int(row["index"])
    return members


ENUMS.append(("/GATO", "ShipName", 4, ship_name_enum()))


def view_picture_enum():
    """What the periscope list shows: pictures[value + 18]. Ships are class * 12 + aspect (30-degree steps),
    islands 72 + island number (island i lies in quadrant ISLAND_QUADRANTS[i])."""
    classes = ["PT", "DESTROYER", "FREIGHTER", "TROOP_CARRIER", "TANKER", "SUB_TENDER"]
    island_quadrants = [2, 4, 5, 6, 9, 10, 11, 13, 14, 16, 18, 19]
    members = {"VIEW_NONE": -1}
    members.update({"VIEW_%s_%03d" % (c, a * 30): k * 12 + a for k, c in enumerate(classes) for a in range(12)})
    members.update({"VIEW_ISLAND_Q%d" % q: 72 + i for i, q in enumerate(island_quadrants)})
    members["VIEW_PICTURE_COUNT"] = 84
    return members


ENUMS.append(("/GATO", "ViewPicture", 4, view_picture_enum()))

ENUMS.append(("/GATO", "ChartPicture", 4, {
    "CHART_ISLAND_Q2": 0,
    "CHART_ISLAND_Q4": 1,
    "CHART_ISLAND_Q5": 3,
    "CHART_ISLAND_Q6": 5,
    "CHART_ISLAND_Q9": 6,
    "CHART_ISLAND_Q10": 8,
    "CHART_ISLAND_Q11": 9,
    "CHART_ISLAND_Q13": 10,
    "CHART_ISLAND_Q14": 13,
    "CHART_ISLAND_Q16": 14,
    "CHART_ISLAND_Q18": 15,
    "CHART_ISLAND_Q19": 17,
    "CHART_PICTURE_COUNT": 18,
}))

# ---------------------------------------------------------------- functions
# address: (name, prototype). The prototype's name is ignored by Ghidra.
VDI = {
    0x2727E: ("v_opnvwk", "void v_opnvwk(short *work_in, short *handle, short *work_out)"),
    0x272EA: ("v_clsvwk", "void v_clsvwk(int handle)"),
    0x2730E: ("v_clrwk", "void v_clrwk(int handle)"),
    0x27332: ("vst_load_fonts", "int vst_load_fonts(int handle, int select)"),
    0x27362: ("vst_unload_fonts", "void vst_unload_fonts(int handle, int select)"),
    0x2738E: ("vs_clip", "void vs_clip(int handle, int clip_flag, short *pxyarray)"),
    0x273D2: ("v_pline", "void v_pline(int handle, int count, short *pxyarray)"),
    0x2740C: ("v_pmarker", "void v_pmarker(int handle, int count, short *pxyarray)"),
    0x27446: ("v_gtext", "void v_gtext(int handle, int x, int y, char *string)"),
    0x2749A: ("v_fillarea", "void v_fillarea(int handle, int count, short *pxyarray)"),
    0x274D4: ("v_cellarray", "void v_cellarray(int handle, short *pxyarray, int row_length, int el_used, int num_rows, int wrt_mode, short *colarray)"),
    0x2753A: ("v_contourfill", "void v_contourfill(int handle, int x, int y, int index)"),
    0x27574: ("vr_recfl", "void vr_recfl(int handle, short *pxyarray)"),
    0x275AE: ("v_bar", "void v_bar(int handle, short *pxyarray)"),
    0x275EE: ("v_arc", "void v_arc(int handle, int x, int y, int radius, int begang, int endang)"),
    0x2764E: ("v_pieslice", "void v_pieslice(int handle, int x, int y, int radius, int begang, int endang)"),
    0x276AE: ("v_circle", "void v_circle(int handle, int x, int y, int radius)"),
    0x276F8: ("v_ellarc", "void v_ellarc(int handle, int x, int y, int xradius, int yradius, int begang, int endang)"),
    0x2774A: ("v_ellpie", "void v_ellpie(int handle, int x, int y, int xradius, int yradius, int begang, int endang)"),
    0x2779C: ("v_ellipse", "void v_ellipse(int handle, int x, int y, int xradius, int yradius)"),
    0x277E0: ("v_rbox", "void v_rbox(int handle, short *pxyarray)"),
    0x27820: ("v_rfbox", "void v_rfbox(int handle, short *pxyarray)"),
    0x27860: ("v_justified", "void v_justified(int handle, int x, int y, char *string, int length, int word_space, int char_space)"),
    0x278D2: ("vswr_mode", "int vswr_mode(int handle, VDI_WRMODE mode)"),
    0x27902: ("vs_color", "void vs_color(int handle, int index, short *rgb_in)"),
    0x27948: ("vsl_type", "int vsl_type(int handle, VDI_LINE_STYLE style)"),
    0x27978: ("vsl_udsty", "void vsl_udsty(int handle, int pattern)"),
    0x279A4: ("vsl_width", "int vsl_width(int handle, int width)"),
    0x279D8: ("vsl_color", "int vsl_color(int handle, GameColor color_index)"),
    0x27A08: ("vsl_ends", "void vsl_ends(int handle, int beg_style, int end_style)"),
    0x27A3A: ("vsm_type", "int vsm_type(int handle, int symbol)"),
    0x27A6A: ("vsm_height", "int vsm_height(int handle, int height)"),
    0x27A9A: ("vsm_color", "int vsm_color(int handle, GameColor color_index)"),
    0x27ACA: ("vst_height", "void vst_height(int handle, int height, short *char_width, short *char_height, short *cell_width, short *cell_height)"),
    0x27B20: ("vst_point", "int vst_point(int handle, int point, short *char_width, short *char_height, short *cell_width, short *cell_height)"),
    0x27B76: ("vst_rotation", "int vst_rotation(int handle, int angle)"),
    0x27BA6: ("vst_font", "int vst_font(int handle, int font)"),
    0x27BD6: ("vst_color", "int vst_color(int handle, GameColor color_index)"),
    0x27C06: ("vst_effects", "int vst_effects(int handle, VDI_TEXT_EFFECT effects)"),
    0x27C36: ("vst_alignment", "void vst_alignment(int handle, int hor_in, int vert_in, short *hor_out, short *vert_out)"),
    0x27C7E: ("vsf_interior", "int vsf_interior(int handle, VDI_INTERIOR style)"),
    0x27CAE: ("vsf_style", "int vsf_style(int handle, VDI_FILL_STYLE style_index)"),
    0x27CDE: ("vsf_color", "int vsf_color(int handle, GameColor color_index)"),
    0x27D0E: ("vsf_perimeter", "int vsf_perimeter(int handle, int per_vis)"),
    0x27D3E: ("vsf_udpat", "void vsf_udpat(int handle, short *pfill_pat, int planes)"),
    0x27D7E: ("vro_cpyfm", "void vro_cpyfm(int handle, VDI_LOGIC_OP wr_mode, short *pxyarray, MFDB *psrcMFDB, MFDB *pdesMFDB)"),
    0x27DCC: ("vrt_cpyfm", "void vrt_cpyfm(int handle, int wr_mode, short *pxyarray, MFDB *psrcMFDB, MFDB *pdesMFDB, short *color_index)"),
    0x27E34: ("vr_trnfm", "void vr_trnfm(int handle, MFDB *psrcMFDB, MFDB *pdesMFDB)"),
    0x27E64: ("v_get_pixel", "void v_get_pixel(int handle, int x, int y, short *pel, short *index)"),
    0x27EAE: ("vsc_form", "void vsc_form(int handle, short *pcur_form)"),
    0x27EE8: ("vex_timv", "void vex_timv(int handle, void *tim_addr, void **otim_addr, short *tim_conv)"),
    0x27F28: ("v_show_c", "void v_show_c(int handle, int reset)"),
    0x27F54: ("v_hide_c", "void v_hide_c(int handle)"),
    0x27F78: ("vq_mouse", "void vq_mouse(int handle, short *pstatus, short *x, short *y)"),
    0x27FBA: ("vex_butv", "void vex_butv(int handle, void *pusrcode, void **psavcode)"),
    0x27FF2: ("vex_motv", "void vex_motv(int handle, void *pusrcode, void **psavcode)"),
    0x2802A: ("vex_curv", "void vex_curv(int handle, void *pusrcode, void **psavcode)"),
    0x28062: ("vq_key_s", "void vq_key_s(int handle, short *pstatus)"),
    0x28096: ("vq_extnd", "void vq_extnd(int handle, int owflag, short *work_out)"),
    0x280F0: ("vq_color", "int vq_color(int handle, int color_index, int set_flag, short *rgb)"),
    0x28136: ("vql_attributes", "void vql_attributes(int handle, short *attrib)"),
    0x28188: ("vqm_attributes", "void vqm_attributes(int handle, short *attrib)"),
    0x281DA: ("vqf_attributes", "void vqf_attributes(int handle, short *attrib)"),
    0x28212: ("vqt_attributes", "void vqt_attributes(int handle, short *attrib)"),
    0x28264: ("vqt_extent", "void vqt_extent(int handle, char *string, short *extent)"),
    0x282B6: ("vqt_width", "int vqt_width(int handle, int character, short *cell_width, short *left_delta, short *right_delta)"),
    0x28304: ("vqt_name", "int vqt_name(int handle, int element_num, char *name)"),
    0x28354: ("vq_cellarray", "void vq_cellarray(int handle, short *pxyarray, int row_len, int num_rows, short *el_used, short *rows_used, short *status, short *colarray)"),
    0x283C0: ("vqin_mode", "void vqin_mode(int handle, int dev_type, short *input_mode)"),
    0x283FA: ("vqt_fontinfo", "void vqt_fontinfo(int handle, short *minADE, short *maxADE, short *distances, short *maxwidth, short *effects)"),
}
AES = {
    0x2846A: ("appl_init", "int appl_init(void)"),
    0x28498: ("appl_read", "int appl_read(int ap_rid, int ap_rlength, void *ap_rpbuff)"),
    0x284DC: ("appl_write", "int appl_write(int ap_wid, int ap_wlength, void *ap_wpbuff)"),
    0x28520: ("appl_find", "int appl_find(char *ap_fpname)"),
    0x28554: ("appl_tplay", "int appl_tplay(void *ap_tpmem, int ap_tpnum, int ap_tpscale)"),
    0x28598: ("appl_trecord", "int appl_trecord(void *ap_trmem, int ap_trcount)"),
    0x285D6: ("appl_exit", "int appl_exit(void)"),
    0x28606: ("objc_add", "int objc_add(OBJECT *tree, int parent, int child)"),
    0x2864A: ("objc_delete", "int objc_delete(OBJECT *tree, int delob)"),
    0x28688: ("objc_draw", "int objc_draw(OBJECT *tree, int startob, int depth, int xclip, int yclip, int wclip, int hclip)"),
    0x286E4: ("objc_find", "int objc_find(OBJECT *tree, int startob, int depth, int mx, int my)"),
    0x28734: ("objc_offset", "int objc_offset(OBJECT *tree, int obj, short *x, short *y)"),
    0x28782: ("objc_order", "int objc_order(OBJECT *tree, int obj, int newpos)"),
    0x287C6: ("objc_edit", "int objc_edit(OBJECT *tree, int obj, int inchar, short *idx, int kind)"),
    0x2881E: ("objc_change", "int objc_change(OBJECT *tree, int obj, int resvd, int x, int y, int w, int h, int newstate, int redraw)"),
    0x28886: ("form_do", "int form_do(OBJECT *tree, int startob)"),
    0x288C4: ("form_dial", "int form_dial(FMD_MODE flag, int xlittle, int ylittle, int wlittle, int hlittle, int xbig, int ybig, int wbig, int hbig)"),
    0x2892C: ("form_alert", "int form_alert(int defbutton, char *string)"),
    0x2896A: ("form_error", "int form_error(int errnum)"),
    0x289A0: ("form_center", "int form_center(OBJECT *tree, short *x, short *y, short *w, short *h)"),
    0x289F6: ("graf_rubberbox", "int graf_rubberbox(int x, int y, int minw, int minh, short *lastw, short *lasth)"),
    0x28A4E: ("graf_dragbox", "int graf_dragbox(int w, int h, int sx, int sy, int bx, int by, int bw, int bh, short *endx, short *endy)"),
    0x28ABE: ("graf_movebox", "int graf_movebox(int w, int h, int sx, int sy, int dx, int dy)"),
    0x28B12: ("graf_growbox", "int graf_growbox(int sx, int sy, int sw, int sh, int fx, int fy, int fw, int fh)"),
    0x28B72: ("graf_shrinkbox", "int graf_shrinkbox(int fx, int fy, int fw, int fh, int sx, int sy, int sw, int sh)"),
    0x28BD2: ("graf_watchbox", "int graf_watchbox(OBJECT *tree, int obj, int instate, int outstate)"),
    0x28C1C: ("graf_slidebox", "int graf_slidebox(OBJECT *tree, int parent, int obj, int isvert)"),
    0x28C66: ("graf_handle", "int graf_handle(short *wchar, short *hchar, short *wbox, short *hbox)"),
    0x28CB4: ("graf_mouse", "int graf_mouse(GRAF_MOUSE_FORM form, MFORM *mform)"),
    0x28CF2: ("graf_mkstate", "int graf_mkstate(short *mx, short *my, short *mstate, short *kstate)"),
    0x28D42: ("wind_create", "int wind_create(int kind, int x, int y, int w, int h)"),
    0x28D90: ("wind_open", "int wind_open(int handle, int x, int y, int w, int h)"),
    0x28DDE: ("wind_close", "int wind_close(int handle)"),
    0x28E14: ("wind_delete", "int wind_delete(int handle)"),
    0x28E4A: ("wind_get", "int wind_get(int handle, int field, short *w1, short *w2, short *w3, short *w4)"),
    0x28EA6: ("wind_set", "int wind_set(int handle, int field, int w1, int w2, int w3, int w4)"),
    0x28EFA: ("wind_find", "int wind_find(int mx, int my)"),
    0x28F36: ("wind_update", "int wind_update(WIND_UPDATE_MODE flag)"),
    0x28F6C: ("wind_calc", "int wind_calc(int type, int kind, int x, int y, int w, int h, short *ox, short *oy, short *ow, short *oh)"),
    0x28FE2: ("rsrc_load", "int rsrc_load(char *name)"),
    0x29018: ("rsrc_free", "int rsrc_free(void)"),
    0x29046: ("rsrc_gaddr", "int rsrc_gaddr(RSRC_TYPE type, int index, void *addr)"),
    0x29094: ("rsrc_saddr", "int rsrc_saddr(RSRC_TYPE type, int index, void *addr)"),
    0x290D8: ("rsrc_obfix", "int rsrc_obfix(OBJECT *tree, int obj)"),
}
LATTICE = {
    0x101C2: ("_XCEXIT", "void _XCEXIT(int code)"),
    0x13166: ("main", "void main(int argc, char **argv)"),
    0x250D6: ("_main", "void _main(char *line)"),
    0x252B2: ("puts", "int puts(char *s)"),
    0x25344: ("fputs", "int fputs(char *s, FILE *fp)"),
    0x2539E: ("setbuf", "int setbuf(FILE *fp, char *buf)"),
    0x253EE: ("exit", "void exit(int code)"),
    0x25456: ("fopen", "FILE * fopen(char *name, char *mode)"),
    0x254A8: ("freopen", "FILE * freopen(char *name, char *mode, FILE *fp)"),
    0x256B4: ("fclose", "int fclose(FILE *fp)"),
    0x25722: ("setnbf", "int setnbf(FILE *fp)"),
    0x2578E: ("malloc", "void * malloc(unsigned int size)"),
    0x257D4: ("calloc", "void * calloc(unsigned int count, unsigned int size)"),
    0x2581A: ("free", "void free(void *p)"),
    0x25842: ("_filbf", "int _filbf(FILE *fp)"),
    0x25964: ("_flsbf", "int _flsbf(int c, FILE *fp)"),
    0x25BC2: ("_getbuf", "int _getbuf(FILE *fp)"),
    0x25C32: ("rstmem", "int rstmem(void)"),
    0x25C6A: ("allmem", "int allmem(void)"),
    0x25C72: ("bldmem", "int bldmem(int blocks)"),
    0x25CFA: ("sizmem", "long sizmem(void)"),
    0x25D0A: ("getml", "void * getml(long size)"),
    0x25D20: ("_getml", "void * _getml(long size)"),
    0x25E12: ("rlsml", "int rlsml(void *p, long size)"),
    0x25E2C: ("_rlsml", "int _rlsml(void *p, long size)"),
    0x25F82: ("chkufb", "UFB * chkufb(int fd)"),
    0x25FD8: ("open", "int open(char *name, OpenFlags mode, ...)"),
    0x26266: ("read", "int read(int fd, char *buf, unsigned int n)"),
    0x26394: ("write", "int write(int fd, char *buf, unsigned int n)"),
    0x26558: ("lseek", "long lseek(int fd, long offset, SeekWhence whence)"),
    0x26234: ("creat", "int creat(char *name, int mode)"),
    0x2662C: ("close", "int close(int fd)"),
    0x26678: ("unlink", "int unlink(char *name)"),
    0x2669C: ("remove", "int remove(char *name)"),
    0x266AE: ("_exit", "void _exit(int code)"),
    0x266C6: ("lsbrk", "void * lsbrk(long size)"),
    0x266F8: ("sbrk", "void * sbrk(unsigned int size)"),
    0x2671C: ("rbrk", "int rbrk(void)"),
    0x2675E: ("dopen", "DFILE * dopen(char *name, int mode)"),
    0x26918: ("dcreat", "DFILE * dcreat(char *name)"),
    0x2697E: ("dclose", "int dclose(DFILE *fh)"),
    0x269E0: ("ddelete", "int ddelete(char *name)"),
    0x26A1E: ("dread", "int dread(DFILE *fh, char *buf, int n)"),
    0x26A5E: ("dwrite", "int dwrite(DFILE *fh, char *buf, int n)"),
    0x26AA2: ("dseek", "long dseek(DFILE *fh, long offset, int mode)"),
    0x26B06: ("_file_io", "long _file_io(DFILE *fh, char *buf, int n, int write)"),
    0x26B6E: ("_aux_read", "int _aux_read(DFILE *fh, char *buf, int n)"),
    0x26B8C: ("_aux_write", "int _aux_write(DFILE *fh, char *buf, int n)"),
    0x26BCC: ("_lst_write", "int _lst_write(DFILE *fh, char *buf, int n)"),
    0x26D44: ("_nil_io", "int _nil_io(DFILE *fh, char *buf, int n, int write)"),
    0x26C0C: ("_conread", "int _conread(DFILE *fh, char *buf, int n)"),
    0x26CDA: ("_conwrite", "int _conwrite(DFILE *fh, char *buf, int n)"),
    0x26D5A: ("_dalloc", "DFILE * _dalloc(void)"),
    0x26D96: ("_dfree", "void _dfree(DFILE *fh)"),
    0x26DA4: ("toupper", "int toupper(int c)"),
    0x26DCC: ("_chreqi", "int _chreqi(int a, int b)"),
    0x26E02: ("_devmatch", "int _devmatch(char *names, char *name)"),
    0x26EFA: ("strcat", "char * strcat(char *dst, char *src)"),
    0x26F34: ("strncat", "char * strncat(char *dst, char *src, int n)"),
    0x26F82: ("gemdosw", "long gemdosw(GEMDOS_FN fn, int nwords, ...)"),
    0x26FCA: ("gemdos", "long gemdos(GEMDOS_FN fn, ...)"),
    0x27018: ("bios", "long bios(BIOS_FN fn, ...)"),
    0x27066: ("xbios", "long xbios(XBIOS_FN fn, ...)"),
    0x270B6: ("movmem", "void movmem(char *src, char *dst, int n)"),
    0x270DE: ("setmem", "void setmem(char *p, int n, int c)"),
    0x271AE: ("strcpy", "char * strcpy(char *dst, char *src)"),
    0x271D8: ("strncpy", "char * strncpy(char *dst, char *src, int n)"),
    0x27216: ("strcmp", "int strcmp(char *a, char *b)"),
    0x2725A: ("strlen", "int strlen(char *s)"),
}
GAME = {
    0x10DD6: (None, "int random(void)"),
    0x1465A: (None, "void launch_torpedo(Sub *sub, int tube)"),
    0x15946: (None, "void damage_subsystem(Sub *sub, int n)"),
    0x15B0E: (None, "void draw_damage_panel(Sub *sub, DamageSystem sys)"),
    0x1548A: (None, "void ship_detect_sub(ShipSlot *ship, Sub *sub, GameState *gs)"),
    0x1603E: (None, "void ship_move(ShipSlot *ship, GameState *gs)"),
    0x16A4C: (None, "short course_to(int x1, int y1, int x2, int y2)"),
    0x16B06: (None, "int distance(int x1, int y1, int x2, int y2)"),
    0x16CF0: (None, "void resolve_ship_contacts(ShipSlot *ship, GameState *gs)"),
    0x17EAE: (None, "void lay_mine(TubeSlot *tube, Sub *sub, int x10, int y10, int tube_no)"),
    0x1A366: (None, "void loadout_dialog(GameState *gs)"),
    0x1F2B0: (None, "void handle_torpedo_panel_click(Sub *sub, Point *mouse)"),
    0x213EA: (None, "void tender_resupply(GameState *gs)"),
    0x22A86: (None, "void play_sound(char *ym_registers)"),
    0x10A3A: (None, "void SetRect(Rect *r, int left, int top, int right, int bottom)"),
    0x10E12: (None, "void set_fill_color(GameColor color)"),
    0x10E30: (None, "void set_line_color(GameColor color)"),
    0x122CA: (None, "void SetPt(Point *pt, int h, int v)"),
    0x10AE4: (None, "int PtInRect(Point *pt, Rect *r)"),
    0x10A64: (None, "void InsetRect(Rect *r, int dh, int dv)"),
    0x10AA4: (None, "void OffsetRect(Rect *r, int dh, int dv)"),
    0x10B2E: (None, "void EraseRect(Rect *r)"),
    0x10BC2: (None, "void InvertRect(Rect *r)"),
    0x10C42: (None, "void FillRect(Rect *r, unsigned char *pat)"),
    0x16CCC: (None, "void copy_rect(Rect *dst, Rect *src)"),
    0x1099A: (None, "void SetPort(GrafPort *port)"),
    0x109B0: (None, "void GetPort(GrafPort **port)"),
    0x109C6: (None, "void GlobalToLocal(Point *pt)"),
    0x10D84: (None, "void MoveTo(int h, int v)"),
    0x10CF8: (None, "void LineTo(int h, int v)"),
    0x10DA6: (None, "void Line(int dh, int dv)"),
    0x119FE: (None, "void DrawString(char *s)"),
    0x11A50: (None, "void DrawChar(char c)"),
    0x11B16: (None, "void GetPen(Point *pt)"),
    0x17576: (None, "void DrawNumber(int n, char *buf)"),
    0x12DBC: (None, "void CopyBits(MFDB *src, Rect *dstRect, Rect *srcRect)"),
    0x12EC0: (None, "void copy_mfdb(MFDB *dst, MFDB *src, Rect *r)"),
    0x123A6: (None, "bool GetNextEvent(int mask, EventRecord *ev)"),
    0x12286: (None, "WindowPart FindWindow(Point *where, GrafPort **window)"),
    0x145B0: (None, "GrafPort * create_and_set_port(Rect *bounds, int id, int kind)"),
    0x14E00: (None, "short isin(int degrees)"),
    0x1829A: (None, "void alert(char *text)"),
    0x10E4E: (None, "void DrawPicture(void *picture, Rect *r)"),
    0x10888: (None, "void DisableItem(MenuId menu, int item)"),
    0x10858: (None, "void EnableItem(MenuId menu, int item)"),
    0x108BA: (None, "void CheckItem(MenuId menu, int item, int checked)"),
    0x133FC: (None, "void game_tick(GameState *gs)"),
    0x13542: (None, "void sub_update(GameState *gs)"),
    0x1530A: (None, "void handle_event(GameState *gs)"),
    0x20F1C: (None, "void handle_menu_command(int menu_hit, GameState *gs)"),
    0x1B7E4: (None, "void redraw_all(GameState *gs)"),
    0x1B8BC: (None, "void redraw_port(GrafPort *port, GameState *gs)"),
    0x13766: (None, "void sub_speed(Sub *sub)"),
    0x13B72: (None, "void sub_turn(Sub *sub)"),
    0x13BE2: (None, "void sub_oxygen(Sub *sub)"),
    0x13DC6: (None, "void sub_power(Sub *sub)"),
    0x13F80: (None, "void sub_depth(Sub *sub, GameState *gs)"),
    0x13904: (None, "void sub_move_position(GameState *gs)"),
    0x21FCE: (None, "void start_mission(GameState *gs, int mission)"),
    0x228B6: (None, "void radio_for_help(GameState *gs)"),
    0x228F2: (None, "void mission_complete(GameState *gs)"),
    0x16B9A: (None, "int atan2_deg(int dx, int dy)"),
    0x16A90: (None, "int isqrt(int n)"),
    0x10000: (None, "void ENTRY_POINT(BASEPAGE *bp)"),
    0x147EA: (None, "void draw_periscope_direction_indicator(Periscope *p)"),
    0x14BA0: (None, "void draw_periscope_lamp(Periscope *p)"),
    0x18C5C: (None, "int level_dialog(void)"),
    0x119F6: (None, "void f(void)"),
    0x12266: (None, "void f(void)"),
    0x1226E: (None, "void f(void)"),
    0x12276: (None, "void f(void)"),
    0x1227E: (None, "void f(void)"),
    0x12BEE: (None, "void f(void)"),
    0x12F30: (None, "void f(void)"),
    0x12F78: (None, "void f(void)"),
    0x17290: (None, "void f(void)"),
    0x17E28: (None, "void f(void)"),
    0x18154: (None, "void f(void)"),
    0x182E6: (None, "void f(void)"),
    0x18C22: (None, "void f(void)"),
    0x18EEE: (None, "void f(void)"),
    0x19346: (None, "void f(void)"),
    0x1972C: (None, "void f(void)"),
    0x19B54: (None, "void f(void)"),
    0x19F52: (None, "void f(void)"),
    0x1A662: (None, "void f(void)"),
    0x1BCF4: (None, "void f(void)"),
    0x1D004: (None, "void f(void)"),
    0x1DC4E: (None, "void f(void)"),
    0x1E1CA: (None, "void f(void)"),
    0x1E64A: (None, "void f(void)"),
    0x1EA96: (None, "void f(void)"),
    0x1EF6A: (None, "int f(void)"),
    0x1EF6C: (None, "void resupply_step_hook_stub(int param_1)"),
    0x1EF6E: (None, "void swap_periscope_target_stub(int *param_1, int *param_2)"),
    0x20774: (None, "void f(void)"),
    0x20C20: (None, "void f(void)"),
    0x20D0E: (None, "void f(void)"),
    0x2277C: (None, "void f(void)"),
    0x22990: (None, "void f(void)"),
    0x22A0C: (None, "void f(void)"),
    0x2300E: (None, "void f(void)"),
    0x2361A: (None, "void f(void)"),
    0x23C7C: (None, "void f(void)"),
    0x242F8: (None, "void f(void)"),
    0x2499C: (None, "void f(void)"),
    # toolbox layer
    0x101C8: (None, "void open_vwork(void)"),
    0x10224: (None, "void init_toolbox(void)"),
    0x10502: (None, "void DrawMenuBar(void)"),
    0x10758: (None, "int MenuSelect(Point *where)"),
    0x1077E: (None, "void HiliteMenu(MenuId menu)"),
    0x10954: (None, "void set_port_clip(void)"),
    0x109F4: (None, "void InitCursor(void)"),
    0x10A0A: (None, "void HideCursor(void)"),
    0x10A22: (None, "void ShowCursor(void)"),
    0x10CBC: (None, "void set_write_mode(VDI_WRMODE mode)"),
    0x10CDA: (None, "void set_line_width(int width)"),
    0x10E6C: (None, "void draw_metafile(short *data, Rect *r, Picture *pic)"),
    0x10E4E: (None, "void DrawPicture(Picture *pic, Rect *r)"),
    0x118A4: (None, "void load_gex_picture(Picture *pic, char *name)"),
    0x11B36: (None, "short swap16(short w)"),
    0x11B68: (None, "void swap_word_bytes(char *p, int n)"),
    0x11B9C: (None, "int mirror_metafile_horizontally(short *data)"),
    0x11E50: (None, "int metafile_bounds(short *data, int *left, int *top, int *right, int *bottom)"),
    0x121E0: (None, "int load_resource_file(char *name)"),
    0x121F4: (None, "GrafPort * NewPort(int id, Rect *bounds)"),
    0x122B6: (None, "void draw_string_at_pen(char *s)"),
    0x122E4: (None, "void FSOpen(char *name, int perm, int *fd)"),
    0x12304: (None, "void FSRead(int fd, unsigned int n, void *buf)"),
    0x12322: (None, "void FSWrite(int fd, unsigned int n, void *buf)"),
    0x12340: (None, "void FSClose(int fd)"),
    0x12354: (None, "void SetFPos(int fd, PosMode mode, long pos)"),
    0x124FE: (None, "void track_menu_bar(EventRecord *ev)"),
    0x126C4: (None, "void pull_down_menu(MenuId menu, EventRecord *ev)"),
    0x12C52: (None, "void load_neo_to_screen(MFDB *mfdb, char *name, short *palette)"),
    0x12D04: (None, "void load_neo(MFDB *mfdb, char *name, short *palette)"),
    0x12E54: (None, "void copy_mfdb_rects(MFDB *dst, MFDB *src, Rect *srcRect, Rect *dstRect)"),
    0x12FB8: (None, "Dialog * open_dialog(DialogTree tree)"),
    0x1309A: (None, "void do_dialog(Dialog *dialog, int *exit_object)"),
    0x1310E: (None, "void close_dialog(Dialog *dialog)"),
    0x16B52: (None, "int atan_sector(int ratio)"),
    0x17532: (None, "void reverse_string(char *s)"),
    0x1590E: (None, "void draw_dot(int h, int v)"),
    0x14D62: (None, "void draw_needle(int x, int y, int length, int degrees)"),
    0x19AF4: (None, "int parse_number(char *s)"),
    0x1E8D6: (None, "void open_and_read_allocated_file(int *fd, char *name, void **buf, unsigned int n)"),
    0x1EA76: (None, "void close_file_and_free_buffer(int fd, void *buf)"),
    0x1E858: (None, "void copy_and_mirror_picture(Picture *dst, Picture *src)"),
    0x1E91E: (None, "void unpack_picture(char **cursor, Picture *pic)"),
    # panel, gauges and views
    0x13C68: (None, "void draw_oxygen_gauge(OxygenGauge *g)"),
    0x13CEA: (None, "void draw_oxygen_bar(OxygenGauge *g)"),
    0x145FA: (None, "void draw_round_gauge(Dial *d)"),
    0x14774: (None, "void draw_torpedo_count(TubePanel *tp)"),
    0x148EC: (None, "void draw_tube_panel(TubePanel *tp)"),
    0x14C40: (None, "void flash_button(Flash *f)"),
    0x14CEA: (None, "void draw_power_buttons(PowerPanel *pp)"),
    0x17432: (None, "void draw_dial_digits(Dial *d)"),
    0x1748C: (None, "void draw_level_readout(LevelGauge *g)"),
    0x17A08: (None, "void draw_control_panel(Sub *sub)"),
    0x17B34: (None, "void draw_helm_buttons(Helm *helm)"),
    0x17DA8: (None, "void draw_throttle_knob(Throttle *t)"),
    0x17FE8: (None, "void draw_tube_button(TubePanel *tp, int tube)"),
    0x180C8: (None, "void draw_mines_left(Sub *sub)"),
    0x18134: (None, "void redraw_mines_left(Sub *sub)"),
    0x189D2: (None, "void update_gauges(Sub *sub)"),
    0x18A80: (None, "void draw_dial_value(Dial *d)"),
    0x18AE6: (None, "void draw_dial_needle(Dial *d)"),
    0x18BB8: (None, "void update_level_readout(LevelGauge *g)"),
    0x1B01E: (None, "void draw_quadrant_chart(int quadrant)"),
    0x1C2AE: (None, "void show_sub_lost(GameState *gs)"),
    0x205E8: (None, "void plot_sub_on_chart(int x, int y)"),
    0x1A5B8: (None, "Terrain island_at(int x, int y)"),
    0x1F670: (None, "void click_power_buttons(Sub *sub, Point *pt)"),
    0x1F772: (None, "void toggle_tube_load_from_click(Sub *sub, Point *pt)"),
    0x1FA58: (None, "void set_throttle_from_click(Throttle *t, Point *pt)"),
    0x1F936: (None, "void click_rudder_planes(Sub *sub, Point *pt)"),
    0x1F4CC: (None, "void handle_periscope_control_click(GameState *gs, Point *pt)"),
    0x1F1DC: (None, "void click_control_panel(GameState *gs, Point *pt)"),
    0x1EF70: (None, "void handle_content_click(GrafPort *window, GameState *gs, EventRecord *ev)"),
    0x1FB28: (None, "void handle_ctrl_key(GameState *gs, long key)"),
    0x1FCDA: (None, "void handle_game_key(GameState *gs, char key)"),
    # simulation
    0x14264: (None, "void torpedo_update(TubePanel *tp)"),
    0x14396: (None, "void mines_update(Sub *sub, MissionHeader *mission)"),
    0x14EB4: (None, "void radar_update(GameState *gs)"),
    0x1504A: (None, "void radar_draw_scope(GameState *gs)"),
    0x15128: (None, "void update_ship_radar_echo(ShipSlot *ship, Sub *sub)"),
    0x15F10: (None, "void ship_init(ShipSlot *ship)"),
    0x171FA: (None, "void remove_mine(Sub *sub, int n)"),
    0x185BE: (None, "void mission_tick(GameState *gs)"),
    0x1C468: (None, "void ship_hit(ShipSlot *ship, MissionHeader *mission, GameState *gs, HitResult kind)"),
    0x22AD0: (None, "void collect_visible_ships(GameState *gs)"),
    0x22D68: (None, "void collect_visible_islands(GameState *gs)"),
    0x2310A: (None, "void draw_periscope_view(GameState *gs)"),
    0x175E6: (None, "void draw_view_background(GameState *gs)"),
    # missions, files, dialogs
    0x1945E: (None, "void mission_time_alert(GameState *gs)"),
    0x195C2: (None, "int show_text_page(char *text)"),
    0x1BC72: (None, "bool save_load_dialog(GameState *gs, int slot)"),
    0x1BD76: (None, "bool confirm_new_game(GameState *gs)"),
    0x1BDE6: (None, "void save_game(GameState *gs, int slot)"),
    0x1BEEC: (None, "void load_game(GameState *gs, int slot)"),
    0x1D21C: (None, "void init_game_ui_state(GameState *gs)"),
    0x1DB98: (None, "void init_tender(GameState *gs)"),
    0x21610: (None, "void xo_report(GameState *gs)"),
    0x21AAC: (None, "void sonar_report(GameState *gs)"),
    0x21F4C: (None, "void extra_missions_dialog(GameState *gs)"),
    0x22188: (None, "bool radio_message(char *text, bool wrap, bool morse)"),
    0x22244: (None, "void radio_message_page(char *text, bool wrap, bool morse)"),
    0x223BE: (None, "void radio_message_box(char *text, bool morse)"),
    0x224AE: (None, "void morse_char(char c)"),
    0x225BE: (None, "unsigned int extract_bit_field(int value, int high_bit, unsigned int count)"),
    0x225E6: (None, "void read_mission_header(MissionHeader *hdr, int mission)"),
    0x22650: (None, "void load_mission(MissionHeader *hdr, ShipSlot *ships, int mission)"),
    0x226D4: (None, "void assign_ship_name(ShipSlot *ship)"),
    0x227B4: (None, "ShipClass ship_class_from_name_index(ShipName index)"),
    0x2282A: (None, "void read_ship_slot(ShipSlot *ship, int mission, int slot)"),
}

# (address, name, type, comment)
# (function, register, address where the value is set, name, type)
SPLITS = [
    (0x223BE, "D0", 0x22424, "stub_ret", "int"),      # radio_message_box: level_passthrough_stub() result ...
    (0x223BE, "D0", 0x2246C, "key_status", "int"),    # ... then the Cconis poll
    (0x13166, "D0", 0x13182, "old_mixer", "int"),    # main: Giaccess result ...
    (0x13166, "D0", 0x131EA, "rez", "int"),          # ... then Getrez, called twice
    (0x13166, "D0", 0x131FA, "rez2", "int"),
]

# merged values that move between registers and the stack: (function, address where the value is set, name, type)
HASH_SPLITS = [
    (0x1C468, 0x1C932, "plume_left", "int"),   # ship_hit: left edge of the explosion plume ...
    (0x1C468, 0x1C958, "rows_per_step", "int"), # ... how many rows the plume edge takes per step inward ...
    (0x1C468, 0x1CCE8, "line_y", "int"),       # ... and, much later, the y of the explosion lines
    (0x1C468, 0x1CD64, "top_y", "int"),        # ... and where they end
    (0x22D68, 0x22DEA, "inside", "int"),       # collect_visible_islands: PtInRect result ...
    (0x22D68, 0x22E3A, "island_x", "int"),     # ... the island's centre x ...
    (0x22D68, 0x22E78, "island_y", "int"),     # ... and centre y ...
    (0x22D68, 0x22F2A, "slot", "int"),         # ... and the view_count slot it goes into
    (0x22D68, 0x22EC6, "dist", "int"),         # ... the distance to it
    (0x252B2, 0x252BE, "ch", "int"),           # puts: the character as an int ...
    (0x252B2, 0x25340, "ret", "int"),          # ... and the result of writing the final newline
    (0x25842, 0x25872, "err", "int"),          # _filbf: _getbuf result ...
    (0x25842, 0x258D8, "nread", "int"),        # ... read() count ...
    (0x25842, 0x25942, "left", "int"),         # ... and _rcnt after taking a byte
    (0x25964, 0x25964, "saved_c", "int"),      # _flsbf: c on entry, the return value ...
    (0x25964, 0x259AC, "err", "int"),          # ... _getbuf result ...
    (0x25964, 0x259D4, "left", "int"),         # ... _wcnt after putting a byte ...
    (0x25964, 0x259FC, "ret", "int"),          # ... and the result
    (0x26394, 0x2642A, "nwritten", "int"),     # write, untranslated: dwrite count ...
    (0x26394, 0x26480, "next", "int"),         # ... translated: next input index ...
    (0x26394, 0x264CA, "nw", "int"),           # ... dwrite count of a full staging buffer ...
    (0x26394, 0x26512, "nw_end", "int"),       # ... and of the last part
    (0x13DC6, 0x13F32, "notches", "int"),      # sub_power on electric: throttle + 1 ...
    (0x13DC6, 0x13F50, "load", "int"),         # sub_power on electric: |throttle + 1| ...
    (0x13DC6, 0x13F62, "battery", "int"),      # ... and the battery left
    (0x13DC6, 0x13E24, "throttle", "int"),     # on diesels: the throttle setting ...
    (0x13DC6, 0x13E3A, "diesel_load", "int"),  # on diesels: |throttle| ...
    (0x13DC6, 0x13E64, "fuel", "int"),         # ... and the fuel left
    (0x13DC6, 0x13EB8, "charge_rate", "int"),  # charging: |battery setting| ...
    (0x13DC6, 0x13ED8, "charged", "int"),      # ... and the new battery level
]

# names for jump targets, so the decompiler's gotos read as what they do
CODE_LABELS = [
    # handle_game_key: upper- and lower-case keys share one body, which Ghidra can only reach with a goto
    (0x203D6, "key_b_electric"), (0x204FE, "key_c_bridge"), (0x2043A, "key_d_diesel"),
    (0x2030E, "key_e_throttle_1"), (0x20554, "key_g_plot_sub"), (0x204BE, "key_m_map"),
    (0x20408, "key_o_power_off"), (0x2046C, "key_p_periscope"), (0x202AA, "key_q_reverse"),
    (0x20340, "key_r_throttle_2"), (0x20568, "key_s_plot_tender"), (0x20372, "key_t_throttle_3"),
    (0x202DC, "key_w_stop"), (0x203A4, "key_y_throttle_4"),
    # resolve_ship_contacts: the hit-radius sector table
    (0x16F70, "radius_50"), (0x16F80, "radius_150"), (0x16F8A, "radius_200"),
    (0x16F9A, "check_hit"), (0x170D4, "next_tube"),
    (0x213DC, "menu_done"),            # handle_menu_command: unhighlight the menu title and return
    (0x26908, "fail"),                 # dopen
    (0x1FC52, "run_menu_item"),        # handle_ctrl_key
    (0x254FA, "check_update"),         # freopen
    (0x13222, "medium_rez_ok"),        # main
    (0x22434, "wrap_set"),             # radio_message_box
    (0x10E7E, "next_record"),          # draw_metafile
]

GLOBALS = [
    (0x2BAA8, "g_status", "GameStatus", "Save block 2 (52 bytes): detection, cooldowns, last known position, the Settings/Special menu state, aground, sub status and the 14 damaged-system flags"),
    (0x2BA80, "g_condition", "SubCondition", "Save block 3 (40 bytes): hull damage, pressure strain and the mine slot count"),
    (0x2BADC, "g_progress", "MissionProgress", "Save block 7 (26 bytes): mission clock, completed missions per category, progress toward the current task, tender alert"),
    (0x2BB04, "g_ship_settings", "ShipSettings", "Save block 5 (17 bytes): the Ship Settings dialog"),
    # previously untyped globals
    (0x29CDE, "save_name", "char[6]", "\"GAME \": save_game writes the slot digit into [4] before opening the file"),
    (0x29CE4, "load_name", "char[6]", "\"GAME \": load_game writes the slot digit into [4] before opening the file"),
    (0x29EE6, "rapid_sub_key", "char[2]", "\"D\", copied into the Rapid Sub item's shortcut by init_menus"),
    (0x29F4E, "unused_flag", "u8", "Cleared by load_game, never read"),
    (0x2A91C, "unused_toolbox_word", "s16", "Cleared by init_toolbox next to cursor_state, never read"),
    (0x2E1D0, "_xlatbuf", "char[128]", "write()'s staging buffer for CR/LF translation (our name). It starts right after _iob[20], so fopen's end-of-table test &_iob[20] shows as this address"),
    (0x2999A, "_iname", "char[32]", "stdin redirection file name (from '<name' on the command line), as in Lattice's _MAIN.C"),
    (0x299BA, "_oname", "char[32]", "stdout redirection file name (from '>name', or '>>name' kept as '>name' to append), as in Lattice's _MAIN.C"),
    (0x2A5A2, "_devtab", "DEVNAME[24]", "Device names that open() recognises (con:, prn:/lst:/lpt:/lpt1:, aux:/com:/com1:/rdr:/pun:, nul:/null:, each in lower and upper case) and the UFB type each one gets. Our name: Lattice's headers don't declare this table"),
    (0x299EE, "_basepage", "BASEPAGE*", None),
    (0x29A6C, "_heap_size", "s32", None),
    (0x2DED2, "phys_screen", "void*", None),
    (0x299F2, "port_count", "s32", None),
    (0x2ADD8, "psg_mixer", "s16", "YM2149 mixer register (7) as read at startup; written back to silence the sound chip"),
    (0x2BA28, "menu_count", "s32", None),
    (0x2BA50, "menu_hit_item", "s32", None),
    (0x2BA74, "dlg_x", "s16", None), (0x2BA76, "dlg_y", "s16", None),
    (0x2BA78, "dlg_h", "s16", None), (0x2BA7A, "dlg_w", "s16", None),
    (0x2BA7C, "dlg_tree", "OBJECT*", None),
    (0x2CC96, "g_ship_dt", "s32", None), (0x2CC9A, "g_dt", "s32", None),
    (0x2CC9E, "g_last_tick", "s32", None), (0x2CCA2, "g_dt_ticks", "s32", None),
    (0x2CCA6, "radar_tick", "s32", None), (0x2CCAA, "radar_last_tick", "s32", None),
    (0x2CCCE, "mine_hit_reported", "u8", None),
    (0x2912E, "_VDIpb", "VDIPB", "VDI parameter block"),
    (0x29142, "_AESpb", "AESPB", "AES parameter block"),
    (0x2915A, "contrl", "s16[12]", "VDI contrl[] / AES control[]"),
    (0x29172, "intin", "s16[256]", "VDI intin[] / AES int_in[]"),
    (0x29372, "ptsin", "s16[256]", "VDI ptsin[] / AES addr_in[]"),
    (0x29572, "intout", "s16[256]", "VDI intout[] / AES int_out[]"),
    (0x29772, "ptsout", "s16[256]", "VDI ptsout[]"),
    (0x29972, "global", "s16[15]", "AES global[]"),
    (0x299EA, "_OSERR", "s32", "Last GEMDOS error"),
    (0x2A7BA, "errno", "Errno", None),
    (0x299DA, "_heap_start", "s32", "End of BSS: start of the break area"),
    (0x299DE, "_brk", "s32", "Current break, advanced by lsbrk"),
    (0x299E2, "_brk_left", "s32", "Bytes left above the break"),
    (0x2A7C2, "_mpool", "s32", "Memory pool from bldmem: first block"),
    (0x2A7C6, "_mpool_units", "s32", "Pool size in 8-byte units"),
    (0x2A7CA, "_mfree", "s32", "Free list of the memory pool"),
    (0x2A7CE, "_mfree_units", "s32", "Free 8-byte units, sizmem() reports x 8"),
    (0x2A69E, "_devnames", "char*", "\"AXI:,AXO:,LST:,NIL:,CON:=*\" for dopen"),
    (0x2A6A2, "_gemdos_args", "u8[176]", "Per GEMDOS function: which arguments are long, and how many"),
    (0x2A752, "_bios_args", "u8[24]", None),
    (0x2A76A, "_xbios_args", "u8[80]", None),
    (0x2A7D2, "_iomode", "s32", "XORed into open() modes: 0x8000 = binary"),
    (0x2A8DE, "_fmode", "s32", "Default stdio mode for freopen"),
    (0x2E2F4, "_os_sp", "s32", "Stack pointer saved by gemdos/bios/xbios around the trap"),
    (0x2A7BE, "_bufsiz", "s32", "stdio buffer size"),
    (0x2A7D6, "_ctype", "CtypeFlags[257]", "Lattice character class table, indexed by c + 1"),
    (0x2A8DA, "_nufbs", "s32", "Number of level-1 file slots"),
    (0x2DF6C, "_argc", "s32", None),
    (0x2DF70, "_argv", "char*[32]", None),
    (0x2DFF0, "_iob", "FILE[20]", "stdin, stdout, stderr, ..."),
    (0x2E254, "_dfiles", "DFILE[20]", "Level-0 file handles"),
    (0x2E2F8, "_ufbs", "UFB[20]", "Level-1 file table"),
    (0x2A91A, "cursor_state", "CursorState", "Set to CURSOR_ARROW by init_toolbox and InitCursor (with graf_mouse(ARROW)); never read and never given another value"),
    (0x2ADDC, "mouse_latch", "MouseLatch", "MOUSE_HELD once GetNextEvent has reported a mouseDown (or a menu was pulled down), so a held button gives one event; MOUSE_RELEASED when the button comes up"),
    (0x299F6, "update_pending", "UpdateRequest", "Set by dialogs and full-screen pages when they close; GetNextEvent then returns an update event and clears it"),
    (0x29F5C, "menu_game", "MenuId", None),
    (0x29F60, "menu_reports", "MenuId", None),
    (0x29F64, "menu_settings", "MenuId", None),
    (0x29F68, "menu_mission", "MenuId", None),
    (0x29F6C, "menu_special", "MenuId", None),
    (0x2BA4C, "menu_hit_menu", "MenuId", None),
    (0x29FC0, "g_map_mode", "MapScreen", "Key M: map and mine-control screen instead of the main screen"),
    (0x29FC1, "g_periscope_mode", "ViewKind", "Middle view of the main screen: bridge (key C, near the surface) or periscope (key P)"),
    (0x2ADE0, "qd", "QDGlobals*", None),
    (0x2ADE4, "screen_port", "GrafPort*", None),
    (0x2ADE8, "screen_mfdb", "MFDB", None),
    (0x2AE10, "menus", "Menu[9]", None),
    (0x29F78, "port_rects", "Rect[9]", None),
    (0x2A8F0, "vdi_handle", "s16", None),
    (0x2AD36, "work_in", "s16[11]", None),
    (0x2AD4C, "work_out", "s16[57]", None),
    (0x2BA54, "saved_palette", "s16[16]", None),
    (0x2CDE4, "pic_main_screen", "MFDB", None),
    (0x2CDF8, "pic_title", "MFDB", None),
    (0x2CE0C, "pic_map_screen", "MFDB", None),
    (0x2CE20, "back_screen", "MFDB", None),
    (0x2ADFC, "menu_save_mfdb", "MFDB", None),
    (0x2CEEC, "island_quadrants", "s32[12]", None),
    (0x2CDE2, "g_date", "s16", None),
    (0x2ADDA, "level_choice", "s16", None),
    (0x29FC4, "snd_radar_ping", "u8[14]", None),
    (0x29FD2, "snd_gunfire", "u8[14]", None),
    (0x29FE0, "snd_torpedo_launch", "u8[14]", None),
    (0x29FEE, "snd_depth_charge", "u8[14]", None),
    (0x29FFC, "snd_click", "u8[14]", None),
    (0x2A00A, "snd_alarm", "u8[14]", None),
    (0x2A018, "snd_pressure", "u8[14]", None),
    (0x2A026, "snd_pump", "u8[14]", None),
    (0x2A034, "snd_explosion_1", "u8[14]", None),
    (0x2A042, "snd_explosion_2", "u8[14]", None),
    (0x2A050, "snd_morse_dash", "u8[14]", None),
    (0x2A05E, "snd_morse_dot", "u8[14]", None),
    (0x2CF1C, "port_instruments", "GrafPort*", None),
    (0x2CF20, "port_minichart", "GrafPort*", None),
    (0x2CF24, "port_damage", "GrafPort*", None),
    (0x2CF28, "port_view", "GrafPort*", None),
    (0x2CF2C, "port_panel", "GrafPort*", None),
    (0x2CF30, "port_map", "GrafPort*", None),
    (0x2CF34, "port_view_alt", "GrafPort*", None),
    (0x2CF38, "port_mine_control", "GrafPort*", None),
    (0x2CF3C, "port_lower_right", "GrafPort*", None),
    (0x2CFA8, "sin_table", "s16[91]", None),
    (0x2DED6, "view_distance", "s32[10]", None),
    # Rects: every global passed where a Rect * is expected (SetRect, PtInRect, CopyBits, ...)
    (0x29F70, "screen_rect", "Rect", "Whole screen, 0,0 to 639,199"),
    (0x2CCD0, "island_rects", "Rect[12]", "Zones on the patrol-area chart (chart pixels: map x / 727 + 22, map y / 1590), about 90 x 50 pixels round each island in island_quadrants order: while the sub is inside one, collect_visible_islands can show that island's skyline. collect_visible_islands tests the sub's position with x / 721 instead of 727 (see BUGS.md)"),
    (0x2CF40, "tube_rects", "Rect[11]", "Tube buttons 1-10 on the control panel; index 0 unused"),
    (0x2CF98, "stern_doors_rect", "Rect", "Button that opens/closes the stern torpedo doors"),
    (0x2CFA0, "bow_doors_rect", "Rect", "Button that opens/closes the bow torpedo doors"),
    (0x2D16E, "chart_pictures", "Picture[18]", "Islands seen from above, for the quadrant chart (SHIPS.GEP 54-65 in 12 of the 18 slots)"),
    (0x2D3AE, "view_pictures", "Picture[84]", "Periscope pictures, indexed by ViewPicture: 12 aspects per ship class (SHIPS.GEP 0-41 plus mirrored copies), then 12 island skylines (SHIPS.GEP 42-53)"),
    (0x2DE2E, "pic_cracked_gauge", "Picture", "C1.GEX: cracked glass drawn over a damaged depth, speed or heading dial"),
    (0x2DE4E, "pic_cracked_view", "Picture", "C2.GEX: crack drawn across the periscope view when the sub is lost"),
    (0x2CE34, "panel_zones", "Rect[5]", "Control-panel click zones: 0 tubes, 1 throttle, 2 helm, 3 periscope, 4 power (click_control_panel)"),
    (0x2CE5C, "island_chart_rects", "Rect[12]", "Square-pixel island rects (920 map units a pixel), one per island_quadrants entry, on a scale no ST chart uses (probably the Mac version's map). ship_move steers a ship on a shoal away from their centre, which can point it at the island (seen in Hatari)"),
    (0x2D05E, "helm_up_rect", "Rect", "Click area: dive planes up (rise)"),
    (0x2D066, "helm_left_rect", "Rect", "Click area: rudder left"),
    (0x2D06E, "helm_right_rect", "Rect", "Click area: rudder right"),
    (0x2D076, "helm_down_rect", "Rect", "Click area: dive planes down (dive)"),
    (0x2D07E, "helm_centre_rect", "Rect", "Click area: centre rudder and planes"),
    (0x2D086, "helm_left_lit", "Rect", "Lit 'rudder left' button image in P.1"),
    (0x2D08E, "helm_right_lit", "Rect", "Lit 'rudder right' button image in P.1"),
    (0x2D096, "helm_up_lit", "Rect", "Lit 'planes up' button image in P.1"),
    (0x2D09E, "helm_down_lit", "Rect", "Lit 'planes down' button image in P.1"),
    (0x2D0A6, "helm_centre_lit", "Rect", "Lit centre button image in P.1"),
    (0x2D0AE, "lamp_lit", "Rect", "Lit warning-lamp image in P.1"),
    (0x2D0B6, "power_button_lit", "Rect", "Lit (selected) power button image in P.1"),
    (0x2D0BE, "door_button_lit", "Rect", "Lit (open) torpedo-door button image in P.1"),
    (0x2D0C6, "helm_left_unlit", "Rect", "Unlit 'rudder left' button image in 1.1"),
    (0x2D0CE, "helm_right_unlit", "Rect", "Unlit 'rudder right' button image in 1.1"),
    (0x2D0D6, "helm_up_unlit", "Rect", "Unlit 'planes up' button image in 1.1"),
    (0x2D0DE, "helm_down_unlit", "Rect", "Unlit 'planes down' button image in 1.1"),
    (0x2D0E6, "helm_centre_unlit", "Rect", "Unlit centre button image in 1.1"),
    (0x2D0EE, "lamp_unlit", "Rect", "Unlit warning-lamp image in 1.1"),
    (0x2D0F6, "power_button_unlit", "Rect", "Unlit power button image in 1.1"),
    (0x2D0FE, "door_button_unlit", "Rect", "Unlit (closed) torpedo-door button image in 1.1"),
    (0x2D106, "helm_left_pos", "Rect", "Where the 'rudder left' button is drawn on the control panel"),
    (0x2D10E, "helm_right_pos", "Rect", "Where the 'rudder right' button is drawn"),
    (0x2D116, "helm_up_pos", "Rect", "Where the 'planes up' button is drawn"),
    (0x2D11E, "helm_down_pos", "Rect", "Where the 'planes down' button is drawn"),
    (0x2D126, "helm_centre_pos", "Rect", "Where the centre button is drawn"),
    (0x2DE6E, "mine_rects", "Rect[11]", "Mine buttons 1-10 on the mine-control screen; index 0 unused"),
    (0x2DEC6, "mines_left_rect", "Rect", "MINES LEFT counter on the mine-control screen"),
    (0x2DF26, "view_object", "ViewPicture[10]", "Periscope list: what each entry shows (drawn as view_pictures[value])"),
    (0x2DF4E, "view_count", "s32", None),
    (0x2CCC3, "g_sub_settings", "SubSettings", None),
    (0x2CD30, "g_name_used", "s16[89]", None),
]

# Atari system variables and hardware registers the program touches, as
# (block, block start, block length, address, name, type, comment). Only
# these three are used: there are no other absolute accesses below 0x10000
# or in the I/O area.
LOWMEM = [
    ("SYSVARS", 0x400, 0x200, 0x462, "_vbclock", "u32",
     "System variable: VBL interrupt count. random() reads it in supervisor mode"),
    ("SYSVARS", 0x400, 0x200, 0x484, "conterm", "u8",
     "System variable: console attributes (bit 0 key click, 1 key repeat, 2 bell, 3 kbshift in Bconin). main() sets it to 0"),
    ("IO_SHIFTER", 0xFF8200, 0x100, 0xFF8260, "shiftmd", "u8",
     "Video Shifter mode register: 0 low, 1 medium, 2 high resolution. Written directly to switch low/medium rez behind GEM's back"),
]

# Call-site signatures, keyed by dispatcher then function number:
# (official name, [(type, parameter)])
OS_CALLS = {
    "gemdos": {
        0x20: ("Super", [("void*", "stack")]),
        0x0B: ("Cconis", []),
        0x07: ("Crawcin", []),
    },
    "gemdosw": {   # arguments as 16-bit words, count first
        0x02: ("Cconout", [("int", "c")]),
        0x03: ("Cauxin", []),
        0x04: ("Cauxout", [("int", "c")]),
        0x05: ("Cprnout", [("int", "c")]),
        # _file_io picks Fread or Fwrite at run time, so its number isn't a constant
        -1: ("Fread_or_Fwrite", [("int", "handle"), ("int", "count_hi"), ("int", "count_lo"), ("int", "buf_hi"),
                                 ("int", "buf_lo")]),
        0x0A: ("Cconrs", [("int", "buf_hi"), ("int", "buf_lo")]),
        0x3C: ("Fcreate", [("int", "fname_hi"), ("int", "fname_lo"), ("int", "attr")]),
        0x3D: ("Fopen", [("int", "fname_hi"), ("int", "fname_lo"), ("int", "mode")]),
        0x3E: ("Fclose", [("int", "handle")]),
        0x41: ("Fdelete", [("int", "fname_hi"), ("int", "fname_lo")]),
        0x42: ("Fseek", [("int", "offset_hi"), ("int", "offset_lo"), ("int", "handle"), ("int", "seekmode")]),
    },
    "xbios": {
        0x02: ("Physbase", []),
        0x03: ("Logbase", []),
        0x04: ("Getrez", []),
        0x05: ("Setscreen", [("long", "logLoc"), ("long", "physLoc"), ("long", "res")]),   # -1 = leave unchanged
        0x07: ("Setcolor", [("int", "colorNum"), ("int", "color")]),
        0x11: ("Random", []),
        0x1C: ("Giaccess", [("int", "data"), ("int", "regno")]),
    },
}
DISPATCHERS = {"gemdos": (0x26FCA, "GEMDOS_FN"), "gemdosw": (0x26F82, "GEMDOS_FN"), "xbios": (0x27066, "XBIOS_FN")}

JAVA = r"""
import ghidra.app.script.GhidraScript;
import ghidra.program.model.data.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.program.model.address.*;
import ghidra.program.model.lang.*;
import ghidra.program.model.pcode.HighFunctionDBUtil;
import ghidra.program.database.SpecExtension;
import ghidra.program.model.pcode.JumpTable;
import ghidra.app.cmd.function.CreateFunctionCmd;
import ghidra.app.decompiler.DecompInterface;
import ghidra.program.model.pcode.HighFunction;
import ghidra.program.model.pcode.HighSymbol;
import ghidra.program.model.pcode.PcodeOpAST;
import java.util.Iterator;
import ghidra.program.model.pcode.HighVariable;
import ghidra.program.model.pcode.Varnode;
import ghidra.program.model.pcode.PcodeOp;
import ghidra.program.model.pcode.DynamicHash;
import java.util.*;

public class GatoTypes extends GhidraScript {
  DataTypeManager dtm;
  Map<String, DataType> types = new HashMap<>();

  DataType T(String n) throws Exception {
    n = n.trim();
    if (n.endsWith("*")) return new PointerDataType(T(n.substring(0, n.length() - 1)), dtm);
    if (n.endsWith("]")) {
      int i = n.lastIndexOf('[');
      int c = Integer.parseInt(n.substring(i + 1, n.length() - 1));
      DataType e = T(n.substring(0, i));
      return new ArrayDataType(e, c, e.getLength(), dtm);
    }
    switch (n) {
      case "u8": return ByteDataType.dataType;
      case "s8": return SignedByteDataType.dataType;
      case "char": return CharDataType.dataType;
      case "s16": return ShortDataType.dataType;
      case "u16": return UnsignedShortDataType.dataType;
      case "s32": return IntegerDataType.dataType;
      case "u32": return UnsignedIntegerDataType.dataType;
      case "int": return IntegerDataType.dataType;
      case "long": return IntegerDataType.dataType;
      case "bool": return BooleanDataType.dataType;
      case "void": return VoidDataType.dataType;
    }
    DataType d = types.get(n);
    for (String cat : new String[]{"/Atari", "/Lattice", "/GATO", "/GATO/Toolbox"})
      if (d == null) d = dtm.getDataType(new CategoryPath(cat), n);
    if (d == null) throw new Exception("unknown type " + n);
    return d;
  }

  void en(String cat, String name, int size, String[] names, long[] vals) {
    EnumDataType e = new EnumDataType(new CategoryPath(cat), name, size, dtm);
    for (int i = 0; i < names.length; i++) e.add(names[i], vals[i]);
    types.put(name, dtm.addDataType(e, DataTypeConflictHandler.REPLACE_HANDLER));
  }

  void st(String cat, String name, int size, int[] offs, String[] tys, String[] names, String[] comments) throws Exception {
    StructureDataType s = new StructureDataType(new CategoryPath(cat), name, size, dtm);
    for (int i = 0; i < offs.length; i++) {
      DataType t = T(tys[i]);
      s.replaceAtOffset(offs[i], t, t.getLength(), names[i], comments[i]);
    }
    types.put(name, dtm.addDataType(s, DataTypeConflictHandler.REPLACE_HANDLER));
  }

  void regfn(long addr, String name, DataType ret, String[] pnames, DataType[] ptypes, String[] regs, String retreg)
      throws Exception {
    Function f = getFunctionAt(toAddr(addr));
    if (f == null) f = createFunction(toAddr(addr), name);
    f.setName(name, SourceType.USER_DEFINED);
    List<Variable> ps = new ArrayList<>();
    for (int i = 0; i < pnames.length; i++)
      ps.add(new ParameterImpl(pnames[i], ptypes[i], currentProgram.getRegister(regs[i]), currentProgram));
    ReturnParameterImpl r = ret == VoidDataType.dataType
        ? new ReturnParameterImpl(ret, currentProgram)
        : new ReturnParameterImpl(ret, new VariableStorage(currentProgram, currentProgram.getRegister(retreg)), currentProgram);
    f.updateFunction(null, r, ps, Function.FunctionUpdateType.CUSTOM_STORAGE, true, SourceType.USER_DEFINED);
  }

  // Replace calls to a helper with inline p-code, so the decompiler shows an operator instead of a call.
  // The trailing SP += 4 undoes the return address the jsr pushed.
  void fixup(String name, String pcode, long[] addrs) throws Exception {
    String xml = "<callfixup name=\"" + name + "\"><pcode><body><![CDATA[" + pcode + " SP = SP + 4;]]></body></pcode></callfixup>";
    new SpecExtension(currentProgram).addReplaceCompilerSpecExtension(xml, monitor);
    for (long a : addrs) getFunctionAt(toAddr(a)).setCallFixup(name);
  }

  // Calling convention for the trap #2 stubs: A0 in, D0 out, only D0/D1 clobbered.
  void gemtrap(long addr, String name, DataType pbType) throws Exception {
    StringBuilder un = new StringBuilder();
    for (String r : new String[]{"D2", "D3", "D4", "D5", "D6", "D7", "A0", "A1", "A2", "A3", "A4", "A5", "A6", "SP"})
      un.append("<register name=\"" + r + "\"/>");
    new SpecExtension(currentProgram).addReplaceCompilerSpecExtension(
        "<prototype name=\"__gemtrap\" extrapop=\"4\" stackshift=\"4\">"
        + "<input><pentry minsize=\"1\" maxsize=\"4\"><register name=\"A0\"/></pentry></input>"
        + "<output><pentry minsize=\"1\" maxsize=\"4\"><register name=\"D0\"/></pentry></output>"
        + "<unaffected>" + un + "</unaffected>"
        + "<killedbycall><register name=\"D0\"/><register name=\"D1\"/></killedbycall></prototype>", monitor);
    Function f = getFunctionAt(toAddr(addr));
    f.setName(name, SourceType.USER_DEFINED);
    List<Variable> ps = new ArrayList<>();
    ps.add(new ParameterImpl("pb", pbType, currentProgram));
    f.updateFunction("__gemtrap", new ReturnParameterImpl(ShortDataType.dataType, currentProgram), ps,
        Function.FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS, true, SourceType.USER_DEFINED);
  }

  // handle_ctrl_key's key table: n entries of (dword key, bra.w handler); jmp (table+4,PC,D1) lands on the bra.w.
  // Ghidra leaves it as undefined bytes, so give it data, code and a jump-table override.
  void ctrl_key_table(long jmpAddr, long tableAddr, String[] keys) throws Exception {
    lattice_switch(jmpAddr, tableAddr, keys, "ctrl_key_table");
  }

  // Lattice's sparse switch: a table of (dword key, bra.w case) searched from the end; jmp (table+4,PC,Dn) lands on
  // the bra.w of the matching entry, and the decompiler's case value is the entry offset + 8.
  void lattice_switch(long jmpAddr, long tableAddr, String[] keys, String label) throws Exception {
    Address table = toAddr(tableAddr), jmp = toAddr(jmpAddr);
    clearListing(table, table.add(8 * keys.length - 1));
    ArrayList<Address> dests = new ArrayList<>();
    for (int k = 0; k < keys.length; k++) {
      Address key = table.add(8 * k), br = key.add(4);
      createData(key, DWordDataType.dataType);
      setEOLComment(key, keys[k] + "  (case 0x" + Integer.toHexString(8 * k + 8) + ")");
      disassemble(br);
      dests.add(br);
    }
    Function f = getFunctionContaining(jmp);
    ReferenceManager rm = currentProgram.getReferenceManager();
    for (Address d : dests) rm.addMemoryReference(jmp, d, RefType.COMPUTED_JUMP, SourceType.USER_DEFINED, CodeUnit.MNEMONIC);
    new JumpTable(jmp, dests, true, 0).writeOverride(f);
    CreateFunctionCmd.fixupFunctionBody(currentProgram, f, monitor);
    SymbolTable st = currentProgram.getSymbolTable();
    if (st.getPrimarySymbol(table) == null || st.getPrimarySymbol(table).getSource() == SourceType.DEFAULT)
      st.createLabel(table, label, f, SourceType.USER_DEFINED);
    setPreComment(table, "Entries: dword key (scan code << 16 | ASCII), then bra.w to its handler. The jmp lands on the bra.w; "
                         + "the switch case is the entry offset + 8");
  }

  // A computed jump into a run of instructions (Duff's-device style): give it its destinations.
  void computed_jump(long jmpAddr, long[] targets) throws Exception {
    Address jmp = toAddr(jmpAddr);
    ArrayList<Address> dests = new ArrayList<>();
    for (long t : targets) { disassemble(toAddr(t)); dests.add(toAddr(t)); }
    Function f = getFunctionContaining(jmp);
    ReferenceManager rm = currentProgram.getReferenceManager();
    for (Address d : dests) rm.addMemoryReference(jmp, d, RefType.COMPUTED_JUMP, SourceType.USER_DEFINED, CodeUnit.MNEMONIC);
    new JumpTable(jmp, dests, true, 0).writeOverride(f);
    CreateFunctionCmd.fixupFunctionBody(currentProgram, f, monitor);
  }

  // Give a decompiler local variable a type (by its current name).
  void retype_local(long funcAddr, String name, String type) throws Exception {
    Function f = getFunctionAt(toAddr(funcAddr));
    DecompInterface di = decompiler();
    HighFunction hf = di.decompileFunction(f, 60, monitor).getHighFunction();
    Iterator<HighSymbol> it = hf.getLocalSymbolMap().getSymbols();
    while (it.hasNext()) {
      HighSymbol hs = it.next();
      if (hs.getName().equals(name)) {
        HighFunctionDBUtil.updateDBVariable(hs, null, T(type), SourceType.USER_DEFINED);
        return;
      }
    }
    println("retype_local: no local " + name + " in " + f.getName());
  }

  // one decompiler shared by the helpers below (a new one per call runs out of decompiler processes)
  DecompInterface sharedDecompiler;
  DecompInterface decompiler() {
    if (sharedDecompiler == null) {
      sharedDecompiler = new DecompInterface();
      sharedDecompiler.openProgram(currentProgram);
    }
    return sharedDecompiler;
  }

  // Split a register variable that the compiler reuses for unrelated values: a register
  // variable starting at useAddr takes over that register until the next one starts.
  void reg_var(long funcAddr, String reg, long useAddr, String name, String type) throws Exception {
    Function f = getFunctionAt(toAddr(funcAddr));
    if (f == null) { println("no function at " + Long.toHexString(funcAddr)); return; }
    Register r = currentProgram.getRegister(reg);
    int first = (int) (useAddr - funcAddr);
    for (Variable v : f.getLocalVariables())
      if (v.isRegisterVariable() && v.getRegister().equals(r) && v.getFirstUseOffset() == first) {
        if (!v.getName().equals(name)) v.setName(name, SourceType.USER_DEFINED);
        v.setDataType(T(type), SourceType.USER_DEFINED);
        return;
      }
    f.addLocalVariable(new LocalVariableImpl(name, first, T(type), r, currentProgram), SourceType.USER_DEFINED);
  }

  // Split merged decompiler variables by naming the values defined at defs[i]: each gets a
  // dynamic (hash) variable, so the decompiler stops merging them. All hashes of one function
  // are taken from a single decompile with those variables removed first, so they stay valid.
  String op_name(HighFunction hf, long at) {
    Iterator<PcodeOpAST> ops = hf.getPcodeOps(toAddr(at));
    String r = "";
    while (ops.hasNext()) { PcodeOp op = ops.next(); r += op.getMnemonic() + " "; }
    return r.trim();
  }

  void hash_vars(long funcAddr, long[] defs, String[] names, String type) throws Exception {
    Function f = getFunctionAt(toAddr(funcAddr));
    if (f == null) { println("no function at " + Long.toHexString(funcAddr)); return; }
    Set<String> want = new HashSet<>(Arrays.asList(names));
    for (Variable v : f.getAllVariables())   // our earlier names, and auto-created register variables that force the merges
      if (!(v instanceof Parameter) && (want.contains(v.getName()) || (v.getSource() == SourceType.DEFAULT && v.isRegisterVariable())))
        f.removeVariable(v);
    HighFunction hf = decompiler().decompileFunction(f, 60, monitor).getHighFunction();
    List<Variable> add = new ArrayList<>();
    for (int i = 0; i < defs.length; i++) {
      Varnode found = null;
      // several p-code ops can share an address: prefer a COPY, else the first op that isn't INDIRECT
      Iterator<PcodeOpAST> ops = hf.getPcodeOps(toAddr(defs[i]));
      while (ops.hasNext()) {
        PcodeOp op = ops.next();
        if (op.getOutput() == null || op.getOutput().getHigh() == null || op.getOpcode() == PcodeOp.INDIRECT) continue;
        if (op.getOpcode() == PcodeOp.COPY) { found = op.getOutput(); break; }
        if (found == null) found = op.getOutput();
      }
      if (found == null) { println("hash_vars: nothing defined at " + Long.toHexString(defs[i]) + " in " + f.getName()); continue; }
      DynamicHash dh = new DynamicHash(found, 0);
      VariableStorage st = new VariableStorage(currentProgram,
          new Varnode(AddressSpace.HASH_SPACE.getAddress(dh.getHash()), found.getSize()));
      DataType t = found.getSize() == 4 ? T(type) : found.getSize() == 2 ? T("s16") : T("s8");
      add.add(new LocalVariableImpl(names[i], (int) (dh.getAddress().getOffset() - funcAddr), t, st, currentProgram));
      println("hash_vars: " + f.getName() + " " + names[i] + " size " + found.getSize() + " from " + op_name(hf, defs[i]));
    }
    for (Variable v : add) f.addLocalVariable(v, SourceType.USER_DEFINED);
  }

  // Rename a decompiler local whose current name starts with prefix (e.g. "CVar").
  void rename_local(long funcAddr, String prefix, String name) throws Exception {
    Function f = getFunctionAt(toAddr(funcAddr));
    DecompInterface di = decompiler();
    HighFunction hf = di.decompileFunction(f, 60, monitor).getHighFunction();
    Iterator<HighSymbol> it = hf.getLocalSymbolMap().getSymbols();
    while (it.hasNext()) {
      HighSymbol hs = it.next();
      if (hs.getName().startsWith(prefix)) {
        HighFunctionDBUtil.updateDBVariable(hs, name, null, SourceType.USER_DEFINED);
        return;
      }
    }
  }

  void glob(long addr, String name, String ty, String comment) throws Exception {
    Address a = toAddr(addr);
    DataType t = T(ty);
    clearListing(a, a.add(t.getLength() - 1));
    createData(a, t);
    SymbolTable sym = currentProgram.getSymbolTable();
    Symbol s = sym.getPrimarySymbol(a);
    if (name != null && (s == null || !s.getName().equals(name))) sym.createLabel(a, name, SourceType.USER_DEFINED).setPrimary();
    if (comment != null && !comment.equals(getPlateComment(a))) setPlateComment(a, comment);
  }

  void ublock(String name, long start, long len) throws Exception {
    var mem = currentProgram.getMemory();
    if (mem.getBlock(name) != null || mem.getBlock(toAddr(start)) != null) return;  // keep existing blocks
    var b = mem.createUninitializedBlock(name, toAddr(start), len, false);
    b.setRead(true); b.setWrite(true); b.setExecute(false); b.setVolatile(true);
  }

  // first argument (function number) of the call at 'call': the last push before it
  long fnNumber(Address call) {
    Instruction in = getInstructionBefore(call);
    String pushedReg = null;
    for (int i = 0; i < 8 && in != null; i++, in = getInstructionBefore(in.getAddress())) {
      String s = in.toString().replace(" ", "");
      if (pushedReg == null) {
        if (s.endsWith(",-(SP)")) {
          String op = in.getDefaultOperandRepresentation(0);
          if (op.startsWith("#") || op.matches("0x[0-9a-fA-F]+|\\d+")) return parse(op);
          if (op.matches("D[0-7]w?")) { pushedReg = op.substring(0, 2); continue; }
          if (in.getMnemonicString().startsWith("pea")) return parse(op.replaceAll("[()]|\\.w|\\.l", ""));
          return -1;
        }
      } else {
        String m = in.getMnemonicString();
        if (in.getNumOperands() == 2 && in.getDefaultOperandRepresentation(1).startsWith(pushedReg)) {
          String op = in.getDefaultOperandRepresentation(0);
          if (m.startsWith("moveq") || op.startsWith("#") || op.matches("0x[0-9a-fA-F]+|\\d+")) return parse(op);
          return -1;
        }
      }
    }
    return -1;
  }
  long parse(String s) {
    s = s.replace("#", "").trim();
    boolean neg = s.startsWith("-");
    if (neg) s = s.substring(1);
    long v = s.startsWith("0x") ? Long.parseLong(s.substring(2), 16) : Long.parseLong(s);
    return neg ? -v : v;
  }

  void overrides(String disp, long addr, String enumName, boolean words, Map<Long, String> names,
                 Map<Long, String[][]> params) throws Exception {
    int done = 0, skipped = 0;
    for (Reference r : getReferencesTo(toAddr(addr))) {
      if (!r.getReferenceType().isCall()) continue;
      Address call = r.getFromAddress();
      Function caller = getFunctionContaining(call);
      if (caller == null) continue;
      long n = fnNumber(call);
      if (!names.containsKey(n)) { skipped++; println("  unmatched " + disp + " call at " + call + " fn=" + n); continue; }
      FunctionDefinitionDataType sig = new FunctionDefinitionDataType(disp + "_" + names.get(n), dtm);
      sig.setReturnType(IntegerDataType.dataType);
      List<ParameterDefinition> ps = new ArrayList<>();
      ps.add(new ParameterDefinitionImpl("fn", T(enumName), null));
      String[][] p = params.get(n);
      if (words) ps.add(new ParameterDefinitionImpl("nwords", IntegerDataType.dataType, null));
      for (String[] q : p) ps.add(new ParameterDefinitionImpl(q[1], T(q[0]), null));
      sig.setArguments(ps.toArray(new ParameterDefinition[0]));
      HighFunctionDBUtil.writeOverride(caller, call, sig);
      setEOLComment(call, names.get(n) + "()");
      done++;
    }
    println(disp + ": " + done + " call sites typed, " + skipped + " unmatched");
  }

  public void run() throws Exception {
    dtm = currentProgram.getDataTypeManager();
//BODY
  }
}
"""


def jstr(s):
    return '"' + s.replace("\\", "\\\\").replace('"', '\\"') + '"'


def jarr(kind, xs):
    return "new %s[]{%s}" % (kind, ", ".join(xs))


def body_types():
    out = []
    for cat, name, size, members in ENUMS:
        out.append("en(%s, %s, %d, %s, %s);" % (jstr(cat), jstr(name), size,
                   jarr("String", [jstr(k) for k in members]), jarr("long", ["%dL" % v for v in members.values()])))
    for cat, name, size, fields in STRUCTS:   # fields: (offset, type, name[, comment])
        out.append("st(%s, %s, %d, %s, %s, %s, %s);" % (jstr(cat), jstr(name), size,
                   jarr("int", [str(f[0]) for f in fields]), jarr("String", [jstr(f[1]) for f in fields]),
                   jarr("String", [jstr(f[2]) for f in fields]),
                   jarr("String", [jstr(f[3]) if len(f) > 3 else "null" for f in fields])))
    out.append('println("types done");')
    for table in (VDI, AES, LATTICE):
        for addr, (name, _) in sorted(table.items()):
            out.append('{ Function f = getFunctionAt(toAddr(0x%xL)); if (f == null) f = createFunction(toAddr(0x%xL), null); '
                       'f.setName(%s, SourceType.USER_DEFINED); }' % (addr, addr, jstr(name)))
    out.append('println("names done");')
    return out


# Individual Rects that keep their default label (none left: all are named in GLOBALS)
RECTS = []


def body_rest():
    out = []
    # register helpers: Lattice passes both operands in D0/D1; quotient/product back in D0
    for addr, name, ret in ((0x270F6, "ldiv", "long"), (0x2713A, "lmul", "long"), (0x2717E, "ulmul", "u32")):
        out.append('regfn(0x%xL, %s, T(%s), new String[]{"a", "b"}, new DataType[]{T("long"), T("long")}, '
                   'new String[]{"D0", "D1"}, "D0");' % (addr, jstr(name), jstr(ret)))
    # vdi()/aes(): parameter block in A0, which survives the trap (the bindings read intout through it)
    out.append('gemtrap(0x29116L, "vdi", T("VDIPB*"));')
    out.append('gemtrap(0x29120L, "aes", T("AESPB*"));')
    # Lattice's 32-bit arithmetic helpers take D0/D1 and change nothing else (ldiv: D0 = quotient, D1 = remainder,
    # C semantics; lmul/ulmul: D0 = product, D1 preserved). As call fixups they decompile as / % *.
    out.append('fixup("lattice_ldiv", "local q:4 = D0 s/ D1; D1 = D0 s% D1; D0 = q;", new long[]{0x270F6L});')
    out.append('fixup("lattice_lmul", "D0 = D0 * D1;", new long[]{0x2713AL, 0x2717EL});')
    out.append('getFunctionAt(toAddr(0x270F6L)).setComment("Lattice 32-bit signed divide: D0 / D1, quotient in D0, remainder in D1. Decompiled as / and % via the lattice_ldiv call fixup");')
    out.append('getFunctionAt(toAddr(0x2713AL)).setComment("Lattice 32-bit multiply: D0 * D1 in D0");')
    out.append('getFunctionAt(toAddr(0x2717EL)).setComment("Lattice 32-bit unsigned multiply: D0 * D1 in D0");')
    for addr, name, ty, comment in GLOBALS:
        out.append("glob(0x%xL, %s, %s, %s);" % (addr, jstr(name), jstr(ty), jstr(comment) if comment else "null"))
    for block, start, length, addr, name, ty, comment in LOWMEM:
        out.append("ublock(%s, 0x%xL, 0x%xL);" % (jstr(block), start, length))
        out.append("glob(0x%xL, %s, %s, %s);" % (addr, jstr(name), jstr(ty), jstr(comment)))
    out.append('getFunctionAt(toAddr(0x10DD6L)).setComment("Pseudo-random number: the VBL counter _vbclock, read in supervisor mode (not XBIOS Random)");')
    out.append('{ Function f = getFunctionAt(toAddr(0x12BEEL)); f.setName("toggle_shifter_rez", SourceType.USER_DEFINED); '
               'f.setComment("Switch the Shifter between low and medium resolution directly, without telling GEM (for the low-res title picture)"); }')
    for addr in RECTS:
        out.append('glob(0x%xL, null, "Rect", null);' % addr)
    out.append('ctrl_key_table(0x1FB4AL, 0x1FB4EL, new String[]{"Ctrl+D Special > Rapid Sub", "Ctrl+V Mission > View Current", '
               '"Ctrl+M Mission > New Mission", "Ctrl+S Settings > Sound", "Ctrl+L Settings > Level", '
               '"Ctrl+T Reports > Time Left", "Ctrl+E Reports > Exec", "Ctrl+R Reports > Radar", "Ctrl+Q File > Quit", '
               '"Ctrl+N File > New Game"});')
    out.append('lattice_switch(0x11276L, 0x1127AL, new String[]{"VDI 11 GDP: v_bar, v_arc, v_circle, ...", "VDI 129 vs_clip", "VDI 114 vr_recfl", "VDI 113 vsl_udsty", "VDI 112 vsf_udpat", "VDI 108 vsl_ends", "VDI 107 vst_point", "VDI 106 vst_effects", "VDI 104 vsf_perimeter", "VDI 39 vst_alignment", "VDI 32 vswr_mode", "VDI 25 vsf_color", "VDI 24 vsf_style", "VDI 23 vsf_interior", "VDI 22 vst_color", "VDI 21 vst_font", "VDI 20 vsm_color", "VDI 19 vsm_height", "VDI 18 vsm_type", "VDI 17 vsl_color", "VDI 16 vsl_width", "VDI 15 vsl_type", "VDI 14 vs_color", "VDI 13 vst_rotation", "VDI 12 vst_height", "VDI 9 v_fillarea", "VDI 8 v_gtext", "VDI 7 v_pmarker", "VDI 6 v_pline"}, "metafile_op_table");')
    # gemdosw pushes 'nwords' argument words by jumping into a run of 8 move.w pushes at (7 - nwords) * 4
    out.append('computed_jump(0x26F9AL, new long[]{0x26F9EL, 0x26FA2L, 0x26FA6L, 0x26FAAL, 0x26FAEL, 0x26FB2L, 0x26FB6L, 0x26FBAL});')
    out.append('retype_local(0x1FB28L, "case_off", "CtrlKeyCase");')
    out.append('rename_local(0x1FB28L, "CVar", "next_case");')
    # island_at's result, once it is typed as Terrain
    out.append('rename_local(0x1A5B8L, "local_c", "terrain");')
    out.append('rename_local(0x13766L, "TVar", "terrain");')
    out.append('rename_local(0x185BEL, "TVar", "terrain");')
    # text buffers Ghidra split into single bytes, and LineTo's v_pline point pair
    out.append('retype_local(0x10CF8L, "pxyarray", "s16[4]");')
    out.append('retype_local(0x20774L, "date_text", "char[30]");')
    out.append('retype_local(0x20774L, "text", "char[20]");')
    out.append('retype_local(0x20774L, "i", "int");')
    for addr, name in CODE_LABELS:
        out.append('{ Symbol s = currentProgram.getSymbolTable().createLabel(toAddr(0x%XL), "%s", SourceType.USER_DEFINED); s.setPrimary(); }' % (addr, name))
    # the save-file status blocks are structs now: drop the labels of the separate globals they replaced,
    # the block names an earlier Ghidra session used, and its game_block_N types
    for start, size, keep in ((0x2BAA8, 52, "g_status"), (0x2BA80, 40, "g_condition"),
                              (0x2BADC, 26, "g_progress"), (0x2BB04, 17, "g_ship_settings")):
        out.append('for (Symbol s : currentProgram.getSymbolTable().getSymbols(new AddressSet(toAddr(0x%XL), toAddr(0x%XL)), SymbolType.LABEL, true)) '
                   'if (s.getSource() == SourceType.USER_DEFINED && !s.getName().equals("%s")) s.delete();' % (start, start + size - 1, keep))
    out.append('for (int n = 1; n <= 4; n++) { DataType d = dtm.getDataType(new CategoryPath("/"), "game_block_" + n); '
               'if (d != null) dtm.remove(java.util.List.of(d), monitor); }')
    # register variables the compiler reuses for unrelated values, split where each value is set
    for (fn, reg, use, name, ty) in SPLITS:
        out.append('reg_var(0x%XL, "%s", 0x%XL, "%s", "%s");' % (fn, reg, use, name, ty))
    by_func = {}
    for (fn, at, name, ty) in HASH_SPLITS:
        by_func.setdefault(fn, []).append((at, name))
    for fn, vals in by_func.items():
        out.append('hash_vars(0x%XL, new long[]{%s}, new String[]{%s}, "int");'
                   % (fn, ", ".join("0x%XL" % a for a, _ in vals), ", ".join('"%s"' % n for _, n in vals)))
    # names an earlier version used for the device table
    out.append('for (Symbol s : currentProgram.getSymbolTable().getSymbols(toAddr(0x2A5A2L))) if (s.getName().equals("g_fsstruct") || s.getName().equals("_devnames")) s.delete();')
    out.append('{ DataType d = dtm.getDataType(new CategoryPath("/Lattice"), "fsstruct"); if (d != null) dtm.remove(java.util.List.of(d), monitor); }')
    for (fn, var, ty) in [(0x10000, "exit_code", "s16"), (0x10000, "keep_size", "s32"),
                          (0x10000, "mshrink_args", "s16[2]"), (0x10224, "size", "s32"),
                          (0x126C4, "top", "s32"), (0x124FE, "local_14", "s32"),
                          (0x26918, "handle", "s32")]:   # dcreat: the Fcreate result, an int handle
        out.append('retype_local(0x%XL, "%s", "%s");' % (fn, var, ty))
    # mission_tick: the compiler spills the old clock into quadrant's stack slot for one comparison
    out.append('currentProgram.getListing().setComment(toAddr(0x18688L), CodeUnit.PRE_COMMENT, "The compiler parks the old clock value in the stack slot of quadrant for the deadline test; quadrant itself is only set further down");')   # loop counter over the 89 names, not a ShipName
    out.append('retype_local(0x1F4CCL, "old_direction", "PeriscopeDirection");')
    out.append('rename_local(0x12354L, "local_8", "whence");')
    out.append('retype_local(0x12354L, "whence", "SeekWhence");')
    out.append('rename_local(0x17B34L, "DVar", "planes");')
    out.append('rename_local(0x17B34L, "RVar", "rudder");')
    out.append('rename_local(0x22244L, "bVar", "aborted");')
    out.append('rename_local(0x22244L, "iVar", "key_status");')
    out.append('retype_local(0x22244L, "send_morse", "bool");')
    out.append('rename_local(0x223BEL, "morse_00", "send_morse");')
    out.append('retype_local(0x223BEL, "send_morse", "bool");')
    out.append('retype_local(0x223BEL, "wrap", "bool");')
    out.append('println("globals done");')
    for disp, calls in OS_CALLS.items():
        addr, enum = DISPATCHERS[disp]
        out.append("{ Map<Long, String> n = new HashMap<>(); Map<Long, String[][]> p = new HashMap<>();")
        for num, (name, params) in calls.items():
            out.append("  n.put(%dL, %s); p.put(%dL, new String[][]{%s});" % (
                num, jstr(name), num, ", ".join("{%s, %s}" % (jstr(t), jstr(v)) for t, v in params)))
        out.append("  overrides(%s, 0x%xL, %s, %s, n, p); }" % (jstr(disp), addr, jstr(enum),
                                                                 "true" if disp == "gemdosw" else "false"))
    return out


def java(lines):
    return JAVA.replace("//BODY", "\n    ".join(lines))


def post(url, path, payload):
    req = urllib.request.Request(url + path, data=json.dumps(payload).encode(),
                                 headers={"Content-Type": "application/json"})
    return json.loads(urllib.request.urlopen(req, timeout=600).read())


def script(url, lines):
    out = post(url, "/run_script_inline", {"code": java(lines)})
    text = out.get("console_output", json.dumps(out))
    print(text.split("--- SCRIPT OUTPUT ---")[-1].replace("=== SCRIPT COMPLETED SUCCESSFULLY ===", "").strip())
    if not out.get("success", False):
        sys.exit("script failed")


def prototypes(url, table):
    bad = 0
    for addr, (name, proto) in sorted(table.items()):
        for _ in range(3):
            r = post(url, "/set_function_prototype", {"function_address": "0x%x" % addr, "prototype": proto,
                                                      "calling_convention": "__stdcall"})
            if not (r.get("success") is False or "error" in r):
                break
        if r.get("success") is False or "error" in r:
            bad += 1
            print("  prototype failed at 0x%x: %s" % (addr, str(r)[:200]))
    print("%d functions typed, %d failed" % (len(table) - bad, bad))


def main():
    url = (sys.argv[1] if len(sys.argv) > 1 else URL).rstrip("/")
    script(url, body_types())
    for table in (VDI, AES, LATTICE, GAME):
        prototypes(url, table)
    script(url, body_rest())
    print(urllib.request.urlopen(url + "/save_program").read().decode()[:120])


if __name__ == "__main__":
    main()
