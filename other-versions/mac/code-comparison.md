# The Macintosh code against the ST code

This page maps the 68000 code of the Macintosh version of Gato (v1.3, the copy described in
[formats/other-versions.md](../../formats/other-versions.md)) onto the ST's functions in `reconstructed/src/`, and
checks which of the ST's quirks in [BUGS.md](../../BUGS.md) were already in the Mac program.

The comparison is now backed by the clean Macintosh reconstruction in
[`reconstructed/`](reconstructed/): 160 application functions are expressed as
tested C89, while the remaining 20 Ghidra boundaries are nine compiler/runtime
entries and the eleven hand-written `CODE2` protection routines rather than
missing application code.

**In short:** the ST program is a line-by-line port of the Mac program's game logic. `ship_move`,
`resolve_ship_contacts`, `sub_update`, `sub_power`, `sub_oxygen`, `assign_ship_name`, `tender_resupply` and many
others have the same statements in the same order, with the same constants and the same structure offsets. The
torpedo hit-radius bug (wrong ship's course) and the resupply heading test are inherited from the Mac. The dialog
bugs (Ship Settings Tanker row and Cancel, Submarine Settings Turn Rate), the unsorted periscope view, the
one-short square root and the Captain's Log dates are the ST's own: the Mac code does these things correctly.

## Method

- **Extraction.** `tools/moof_extract.py` wrote the application's resource fork to
  `other-versions/mac/extracted/Finder.rsrc`. It holds `CODE` 0 (the jump table), `CODE` 1–15 (code) and
  `CODE` 255 (286 bytes of initialised data, not code). There are 15 application code segments.
- **Disassembly and Ghidra.** The annotated listings are retained in
  [`analysis/disassembly/`](analysis/disassembly/). The authoritative restart
  uses the original segment payloads, image base `$10000`, and the custom
  `68000:BE:32:Macintosh` language; its exports and 180-function inventory are
  in [`analysis/macintosh-current/`](analysis/macintosh-current/). The language
  recognizes Macintosh A-line traps directly, so the older NOP-patched files
  are no longer analysis inputs. Offsets below are offsets within each `CODE`
  payload.
- **The compiler** is **Consulair Mac C**: the About box (`DITL` 257) says "Written in Consulair C ..." and thanks Bill Duvall, Consulair's author. The runtime pins down the release: Gato's `CODE1` 0x2A–0x236 (524 bytes: the long multiply and divide and the C/Pascal string helpers) is byte for byte the runtime in Consulair's DeskMaker, dated November 1984, from the Mac C package on archive.org (Macintosh Garden, `consulair.sit`). The package's own Mac C 5.02 (September 1986) and the tools built with it already differ 23 bytes into the multiply. So Gato 1.3 was built with a Mac C from before 5.0, a 1984–85 release; the 5.02 compiler mentions a version 4.0 of 6 August 1985. Every C routine starts `clr.l -(a7)` / `link.w a6,#n` and ends `unlk a6` / `addq.l #4,a7` /
  `rts`; arguments travel in D0–D6 in source order and are stored to the frame at once; every variable lives in memory;
  `for` loops are compiled with `jmp` back and forth. Long multiplication and division are runtime calls
  (`CODE1:0138` multiply, `CODE1:0178` signed divide leaving the quotient in D1 and the remainder in D0). String
  literals are NUL-terminated C strings, packed unaligned after the routine that uses them; `CODE1:01EE` and
  `CODE1:020A` convert them to and from Pascal strings around Toolbox calls. A few routines are hand-written
  assembly without a frame: `isqrt` (`CODE1:41AA`), a long-word swap (`CODE1:5F48`), an 8-byte copy
  (`CODE1:51B0`). Globals are A5-relative; the ST's `g_ship_settings` is `-$13EA(a5)` (18 bytes),
  `g_sub_settings` `-$223(a5)` (11 bytes), the level `-$1424(a5)`, the mission-loop time step
  `-$250(a5)`, the sub's scaled time step `-$24C(a5)`, the shared unscaled/radar step
  `-$244(a5)`, and the name-used table `-$1B6(a5)`.
  The programmer's guide confirms the 32-bit, two-byte-aligned standard `int`
  model and register ABI. The preserved compiler distribution is now retained
  in [`analysis/consulair-runtime/`](analysis/consulair-runtime/); its official
  `Math.asm` assembles to exactly the 182 Gato bytes at CODE1 `$0138-$01ed`,
  and its sources identify CODE1 `$0222-$0235` as the 20-byte `pbCall` routine.
- **The jump table.** `CODE` 0 is now decoded completely and losslessly. Its
  16-byte header describes `$460` bytes above A5, `$1600` bytes of globals, a
  `$440`-byte table at A5+`$20`, followed by 136 standard eight-byte unloaded
  slots. Ninety-two are routine entries and 44 contain signed A5 offsets for
  external data symbols; all 136 now have verified names. Ghidra now models the
  callable address at `A5 + slot + 2` for every routine and applies the same
  verified Consulair register prototype as the real segment function. Fresh
  evidence exports contain no anonymous `pcRam0100...` calls while retaining
  exactly 180 real function boundaries; synthetic entries are excluded from
  the inventory. See
  [`analysis/macintosh-current/code-resource-audit.md`](analysis/macintosh-current/code-resource-audit.md).
- **Initialized globals.** `CODE` 255 is a six-byte Mac C header and 35 typed
  initializer records. It sets 34 rectangle words and the byte
  `periscope_mode = $ff`; `__GetGlobals` zeroes the rest of the `$1500`-byte
  application-global range. The readable JSON rebuilds all 286 bytes exactly.
- **Matching.** The `GameState` layout is the ST's: the sub at +0xF2 (`adda.l #242` at the top of most game
  routines), `sub.depth.value` at sub+690, the heading at sub+766, ships at GameState+1480 with a stride of 242,
  `ShipSlot.course` at +0xDA, `ship_class` at +0xE8, `speed` at +0xEE, the mission's `ship_count` at
  GameState+1474. With that, routines were matched by call order (the ST's `sub_update` and `game_tick` call
  their helpers in the Mac's order), constants (495, 1350, 18000, 36000, 3600, 73500, 9000, 3000, 2200, 264,
  242, 1480, 727 does not occur: the Mac's chart scale is 909), strings, dialog resource numbers (the Mac's `DLOG`
  and `DITL` resources name each dialog) and Toolbox traps against the ST's wrappers. A rough constant-overlap
  score over all routine pairs picked the candidates; every match in the table was then checked by reading both
  sides.
- **Confidence.** *High*: same statements and constants, read side by side. *Medium*: same role, callers and
  most constants, not compared statement by statement. *Low*: plausible from traps or resources only.
- **Closed confidence audit.** The former 24 medium-confidence rows were subsequently
  checked statement-by-statement against the Mac and promoted to high confidence;
  the evidence and corresponding tests are recorded in
  [`analysis/macintosh-current/medium-confidence-audit.md`](analysis/macintosh-current/medium-confidence-audit.md).
- **Clean-source check.** Every promoted function has a definition under
  [`reconstructed/src/`](reconstructed/src/). Packed layouts, register-derived
  prototypes, subsystem behavior, editor flows, protection thresholds, and all
  190 non-code resources are covered by `reconstructed/test.sh`.

## Matched routines

Addresses are the ST's Ghidra addresses (text offset + 0x10000).

### Simulation

| Mac | ST function | ST address | Conf. | Evidence |
|---|---|---|---|---|
| CODE1:053E | `main` | 0x13166 | high | start-up calls (menus, windows, `load_game` of Game0, `redraw_all`), then loadout, `draw_torpedo_count`, `draw_mines_left`, `mission_tick` |
| CODE1:0776 | `game_tick` | 0x133FC | high | per ship slot: `handle_event`, `sub_update`, `ship_move`, `ship_detect_sub`, then the periscope routine; 14400 |
| CODE1:0890 | `sub_update` | 0x13542 | high | TickCount step capped at 20 × Rapid Sub factor; calls `sub_speed`, `sub_move_position`, `sub_turn`, `sub_depth`, `sub_oxygen`, `sub_power`, `radar_update`, `torpedo_update`, `mines_update`, `update_gauges`, `remove_mine`, `alert` in the ST's order |
| CODE1:0AB4 | `sub_speed` | 0x13766 | high | 495, acceleration byte `-$223(a5)` |
| CODE1:0CAE | `sub_move_position` | 0x13904 | high | `isin`, 10000, 90, chart dot at x/909+18 |
| CODE1:0F5C | `sub_turn` | 0x13B72 | high | turn-rate byte `-$222(a5)`, 10000, 36000 |
| CODE1:0FD0 | `sub_oxygen` | 0x13BE2 | high | 2100, 100000, "Sorry, you and your crew have expired due to the lack of oxygen!" |
| CODE1:116E | `sub_power` | 0x13DC6 | high | battery/fuel bytes, `abs(throttle+1)`, 1000000, 916, 950 |
| CODE1:132C | `sub_depth` | 0x13F80 | high | six shared constants, dive byte `-$221(a5)` |
| CODE1:15A8 | `torpedo_update` | 0x14264 | high | `isin`, 10000, 90 |
| CODE1:171E | `mines_update` | 0x14396 | high | "Mines laid successfully…", 3600, mine dot at x10/91+18 |
| CODE1:1B74 | `launch_torpedo` | 0x1465A | high | torpedo byte × 1350, 18000, 36000 |
| CODE1:2020 | `isin` | 0x14E00 | high | 360/180/90 folding; called where the ST calls `isin` |
| CODE1:20DE | `radar_update` | 0x14EB4 | high | TickCount, 4600, 360 |
| CODE1:22B2 | `radar_draw_scope` | 0x1504A | high | called by `radar_update` and `redraw_port` |
| CODE1:23EC | `update_ship_radar_echo` | 0x15128 | high | 3500, 360, 270, 90, 180 |
| CODE1:25F0 | `handle_event` | 0x1530A | high | GetNextEvent, MenuKey, FindWindow, MenuSelect, update events |
| CODE1:27B4 | `mission_tick` | 0x185BE | high | 3600, "Your time to complete this mission has expired…", "Rescue successful…", shoal test, `mission_complete` |
| CODE1:312C | `distance` | 0x16B06 | high | dx²+dy² then `isqrt` |
| CODE1:36D0 | `ship_init` | 0x15F10 | high | called per ship by `start_mission`, calls `course_to` |
| CODE1:3882 | `ship_move` | 0x1603E | high | cruise speed +3 / −3, `speed`+8, (level + cruise) × 3500 + 5000, tender doubling, shoal steering with the same island table, 36000/18000 turning |
| CODE1:4158 | `course_to` | 0x16A4C | high | same role; the Mac uses `_FixRatio` + `_AngleFromSlope`, the ST its own `atan2_deg`/`atan_sector` |
| CODE1:41AA | `isqrt` | 0x16A90 | high | bisection; different algorithm (see 3f) |
| CODE1:41F2 | `ship_detect_sub` | 0x1548A | high | ten shared constants (2000, 4500, 4501, 2501, 5001, 18000 …) |
| CODE1:4668 | `damage_subsystem` | 0x15946 | high | called with 2 and 0 from the collision code, as on the ST |
| CODE1:4B62 | `resolve_ship_contacts` | 0x16CF0 | high | read side by side, see 3c and 3e |
| CODE1:51BA | `collect_visible_ships`, `collect_visible_islands`, `sort_periscope_targets_by_distance`, `draw_periscope_view` | 0x22AD0, 0x22D68, 0x2300E, 0x2310A | high | one Mac routine; the ST split it in four. 73500/9000/36000/3000 silhouette formula, island centre `(l+r−38)×46`, Shell sort at 0x574C |
| CODE1:5BD4 | `remove_mine` | 0x171FA | high | shifts the 12-byte mine records down, decrements the count |
| CODE1:5F48 | `swap_periscope_target_stub` | 0x1EF6E | high | the swap the sort calls; see 3d |
| CODE1:5164 | `resupply_step_hook_stub` | 0x1EF6C | high | `delay(n)`: waits n/16 ticks by TickCount. Called by `tender_resupply` with 500, 250, 350, exactly where the ST calls its empty stub with the same numbers |
| CODE9:0000 | `start_mission` | 0x21FCE | high | `release_names`, `load_mission`, `assign_ship_name` and `ship_init` per ship, `radio_message_page` with "level < 8", loadout, counts |
| CODE9:0F6A | `assign_ship_name` | 0x226D4 | high | identical: start indices 45/65/0/35/25, search wraps at 89, class from the name |
| CODE9:103E | `release_names` | 0x2277C | high | clears the −1 (in use, not sunk) entries of the 89-entry table |
| CODE9:1092 | `ship_class_from_name_index` | 0x227B4 | high | same bounds 25, 35, 45, 65 |
| CODE9:18EA | `radio_for_help` | 0x228B6 | high | 1800, MAYDAY text |
| CODE9:193E | `mission_complete` | 0x228F2 | high | "Congratulations, you have successfully completed this mission." |
| CODE12:0000 | `tender_resupply` | 0x213EA | high | 390000/10000/400000, 990000/1000000, the 14 damage flags, loadout, torpedo count-up |
| CODE14:03E6 | `ship_hit` | 0x1C468 | high | "That was a good shot, too bad it was your subtender!", "Required number of ships have been sunk…", date sunk into the name table |

### Panel, screens and charts

| Mac | ST function | ST address | Conf. | Evidence |
|---|---|---|---|---|
| CODE1:1064 / 10D6 | `draw_oxygen_gauge` / `draw_oxygen_bar` | 0x13C68 / 0x13CEA | high | 2857, 100000, rect 486–494 |
| CODE1:1A84 | `create_and_set_port` | 0x145B0 | high | NewWindow, SetPort, TextMode, PenMode, TextSize |
| CODE1:1AF0 | `draw_round_gauge` | 0x145FA | high | 360, 270, calls `draw_needle` |
| CODE1:1C68 | `draw_torpedo_count` | 0x14774 | high | number at a fixed spot, called after loadout |
| CODE1:1ECC | `flash_button` | 0x14C40 | high | two InverRects; called with `&sub.power_flash` (sub+950) |
| CODE1:1F42 | `draw_power_buttons` | 0x14CEA | high | called with `&sub.power` (sub+916) |
| CODE1:1FB4 | `draw_needle` | 0x14D62 | high | MoveTo/LineTo, `isin`, 10000 |
| CODE1:2B3A | `update_gauges` | 0x189D2 | high | calls dial needle, dial value, level readouts, oxygen gauge |
| CODE1:2BF2 | `draw_dial_value` | 0x18A80 | high | |
| CODE1:2C5A | `draw_dial_needle` | 0x18AE6 | high | 360, 270, `draw_needle` |
| CODE1:2D1E / 2DD2 | `update_level_readout` / `draw_level_readout` | 0x18BB8 / 0x1748C | high | 1000, EraseRect, number + string |
| CODE1:2E5A | `reverse_string` | 0x17532 | high | uses `strlen` |
| CODE1:2ED8 | number to text (inside the ST's `DrawNumber`) | 0x17576 | high | |
| CODE1:300E | `draw_control_panel` | 0x17A08 | high | calls the gauges, readouts, power buttons, flash, lamp, tube panel, oxygen bar |
| CODE1:354C | `draw_mines_left` | 0x180C8 | high | |
| CODE1:4652 | `DrawString` (C string) | 0x119FE | high | DrawChar loop |
| CODE1:481A | `draw_damage_panel` | 0x15B0E | high | called for each of the 14 systems by `tender_resupply` |
| CODE1:51B0 | `copy_rect` | 0x16CCC | high | assembly, copies 8 bytes |
| CODE1:5CAC | `draw_crosshair` | 0x17290 | high | all eight endpoint pairs and all 16 alternating MoveTo/LineTo traps checked directly |
| CODE10:035E | `redraw_all` | 0x1B7E4 | high | GetPort, `redraw_port` per window, SetPort |
| CODE10:0414 | `redraw_port` | 0x1B8BC | high | per-window switch calling the chart, panel, damage panel and radar routines |
| CODE10:0000, 016A | `draw_patrol_chart`, `draw_quadrant_chart` | 0x1A662, 0x1B01E | high | both routines are now independently reconstructed: the first draws all 12 patrol-chart islands and grid, the second selects and scales the current quadrant |
| CODE15:0778 | `plot_sub_on_chart` | 0x205E8 | high | 909, 50000, FrameOval |
| CODE3:04F8 | `init_island_geometry` | 0x1D004 | high | the same twelve `SetRect` calls with the same 48 numbers into the table at `-$1570(a5)`; also establishes picture IDs, available quadrants and proximity rectangles |
| CODE3:0474 (+0494) | `init_menus` | 0x1DC4E | high | InitDialogs, InitMenus, TEInit, GetRMenu/InsertMenu, `AddResMenu('DRVR')` |

### Input, dialogs, reports, files

| Mac | ST function | ST address | Conf. | Evidence |
|---|---|---|---|---|
| CODE7:0032 | `handle_menu_command` | 0x20F1C | high | menu switch: New Mission picks `TickCount % 25 + 1` (level < 6) or `% 30 + 1` (the ST: % 15 / % 20), View Current, settings, save/load |
| CODE13:0000 | `handle_content_click` | 0x1EF70 | high | SelectWindow per window, calls `sonar_report`, `xo_report`, 1500 |
| CODE13:0124 | `click_control_panel` | 0x1F1DC | high | GlobalToLocal, PtInRect zones, dispatch to the panel handlers |
| CODE13:0234 | `handle_torpedo_panel_click` | 0x1F2B0 | high | InvertOval, 6000 |
| CODE13:05B4 | `click_power_buttons` | 0x1F670 | high | 1000, 100, 1000000, 950, 916 |
| CODE15:0000 | `handle_game_key` | 0x1FCDA | high | 20 shared constants (click points the keys simulate) |
| CODE5:0000 | `sub_settings_dialog` | 0x19B54 | high | `DLOG` 5110 "Sub Settings", see 3b |
| CODE5:01E0 | `ship_settings_dialog` | 0x19F52 | high | `DLOG` 5210 "Ship Settings", see 3a |
| CODE12:0236 | `loadout_dialog` | 0x1A366 | high | `DLOG` 5510 "Torpedo to Mine ratio", 24:0 … 19:10 |
| CODE4:0000 | `about_dialog` | 0x18C22 | high | `DLOG` 257 |
| CODE4:003C | `level_dialog` | 0x18C5C | high | `DLOG` 301 "Level: 0–9", writes the level |
| CODE4:0156 | `show_target_book` | 0x18EEE | high | the six class names and their pictures |
| CODE4:0332 | `show_history` | 0x19346 | high | `DLOG` 2020–2026, "The GATO Class formed the…" |
| CODE4:044C | `mission_time_alert` | 0x1945E | high | `DLOG` 5310 "Mission Time", 3600 |
| CODE6:0000 | `save_load_dialog` | 0x1BC72 | high | `DLOG` 5000 "Load or Save game ^0?" |
| CODE6:00AE | `quit_dialog` | 0x1BCF4 | high | `DLOG` 5003 "Quit" |
| CODE6:0104 | `confirm_new_game` | 0x1BD76 | high | `DLOG` 5001 "New" |
| CODE6:0180 / 025C | `save_game` / `load_game` | 0x1BDE6 / 0x1BEEC | high | "Game " + digit, FSWrite/FSRead of the game state and both settings blocks |
| CODE8:0000 | `sonar_report` | 0x21AAC | high | `DLOG` 2004 "Radar Operator's Report", "objects on the scope", "Speed is", " knots" |
| CODE8:03F0 | `xo_report` | 0x21610 | high | `DLOG` 2002 "Exec's Report", the damage/fuel/battery messages |
| CODE9:01A2 | `radio_message` | 0x22188 | high | text drawn character by character, Morse, Button wait |
| CODE9:0246 | `radio_message_page` | 0x22244 | high | " TO: GROWLER", "FROM: COMSUBPAC" |
| CODE9:0346 | `radio_message_box` | 0x223BE | high | MoveTo(3,20), TextFont 4, TextSize 12, flags as on the ST (see 3f) |
| CODE9:048E | `morse_char` | 0x224AE | high | dot/dash calls, sound |
| CODE9:0CE8 / 0DC8 | `read_mission_header` / `load_mission` | 0x225E6 / 0x22650 | high | "Mission File", records of 2200 bytes, header 264 |
| CODE9:1150 | `read_ship_slot` | 0x2282A | high | 2200 × mission + 264 + 242 × slot |
| CODE9:1784 | `extra_missions_dialog` | 0x21F4C | high | `DLOG` 5610 "Select a mission to play: 1–10" |
| CODE11:0000 | `show_captains_log` | 0x20774 | high | "Ship List", "Ship Name", "Tonnage", "Date Sunk", "-1943" |
| CODE11:02B4 | `draw_log_frame` | 0x20C20 | high | |
| CODE11:0378 | `show_growlers_flag` | 0x20D0E | high | `DLOG` 5410 "Growler's Flag" |
| CODE1:5D58 | `alert` | 0x1829A | high | `DLOG` 7000 "^0" with ParamText |
| CODE1:5E70, 5EB4, 5EE0, 5F08, 5F20 | `FSOpen`, `FSRead`, `FSWrite`, `FSClose`, `SetFPos` | 0x122E4, 0x12304, 0x12322, 0x12340, 0x12354 | high | one File Manager trap each (`_Open`, `_Read`, `_Write`, `_Close`, `_SetFPos`) |
| CODE1:026A | `play_sound` | 0x22A86 | high | called with a sound record at the ST's `play_sound` call sites (gunfire, pump) |

## 3a. Ship Settings dialog

**None of the three is in the Mac code in the ST's form; the Turn Rate one is.**

The Mac dialog (`CODE5:01E0`, `DLOG`/`DITL` 5210) is laid out differently from the ST's tree 11. It has one set
of controls and a row of class buttons (items 3–7: PT Boat, Destroyer, Freighter, Troop, Tanker) that choose
which class the per-class controls show: Turn Rate slow/med/fast (items 11–13), Cruise Speed 8/16/24 (8–10),
Battle Speed 15–40 in steps of 5 (14–19), an "aggressive" check box (20) and Strength weak/normal/strong (21–23).

- **Tanker Battle Speed writes the PT boat byte.** Not in the Mac. There are no per-class rows to copy wrongly:
  a Battle Speed click (0x0478) stores `(item − 11) × 5` into the local copy at `battle_speed[selected class]`
  (`lea -30(a6),a0; adda.l -40(a6),a0`), where −40(a6) is `item − 3` from the last class button (0x0338).
- **Cancel clears all five Aggressive flags.** Not in the Mac. The routine copies `g_ship_settings` (`-$13EA(a5)`; 18 bytes,
  the ST's 17-byte `ShipSettings` plus one) to a local buffer with `_BlockMove` on entry (0x01EE), works only on the copy, and copies it
  back only on OK (item 1, 0x0292). Cancel (item 2, 0x032A) disposes of the dialog and returns 0. The aggressive
  box toggles the local byte between 0 and 0xFF (0x0492).
- **Turn Rate is never read.** Also true on the Mac. Items 11–13 store 1–3 in byte 0 (0x03F4), and the only
  other accesses to `-$13EA(a5)` are the block copies in this dialog and in `save_game`/`load_game`
  (`CODE6:0180`, `CODE6:025C`). Ship turning uses Cruise Speed (`-$13E9(a5)`) in `ship_move` (0x3E8C–0x3EC4),
  exactly as on the ST.

Related differences found here:

- The Mac dialog **shows the current settings**: on entry it sets the Cruise Speed and Turn Rate buttons from
  the copy (0x023A–0x026A) and calls `CODE5:0602`, which sets the class controls for the selected class. The ST
  bug "the Settings dialogs don't show the current settings" is the ST's own.
- **Battle Speed moves ships on the Mac.** On OK the Mac sets `speed` (+0xEE) of every ship of the current mission
  (slots 1 to `ship_count`) to `battle_speed[ship_class]` (0x02A2–0x0316). `ship_move` uses `speed` + 8 for a
  ship that hunts or flees, as on the ST. The ST dialog writes only `g_ship_settings`, which is why its Battle
  Speed "never moves a ship". On the Mac the new speeds apply only to the ships at sea when OK is pressed;
  `ship_init` does not read the setting.
- The Mac's Cruise Speed choices are 8/16/24, its Battle Speed choices 15/20/25/30/35/40; the ST offers
  8/10/24 and 8/15/30.

## 3b. Submarine Settings: Turn Rate Medium and Fast

**Not in the Mac.** `CODE5:0000` (`DITL` 5110) treats all eleven rows alike. Each row has three radio buttons at
items `3k+3 … 3k+5`; on entry the button `3k + value + 2` is set for each byte (0x0076–0x009C), and a click on
item n stores `n mod 3 + 1` into byte `n / 3 − 1` (0x01A4–0x01C4). Turn (row 1, items 6–8) therefore stores 1, 2,
3 like every other row. As in Ship Settings, the routine edits a local copy and writes it back only on OK.

The Mac rows are Acceleration, Turn, Dive, Battery, Fuel, Oxygen, **Torpedo (sec)** 30/45/60, Diesel (ft), a
hidden row "2500/3500/4500" (items 27–29 have empty rectangles), Hull, and Battle (weak/norm/strong). So the
byte the ST calls `torpedo_speed` has a dialog row on the Mac and is read by `launch_torpedo` (`CODE1:1B74`,
× 1350, as on the ST); the ST dropped the row, which is why it stays 2. The ST's two unused bytes are the Mac's
hidden row (byte 8) and Battle (byte 10); the Mac never reads those two either (no reference to `-$21B(a5)` or
`-$219(a5)` outside the dialog and save/load).

## 3c. Torpedo hit radius reads `ships[tube]`

**Already in the Mac.** `CODE1:4B62` (`resolve_ship_contacts`) at 0x4DEE–0x4E3E:

```
move.l  #242,d1 / jsr CODE1:0138          ; i × 242, i = tube loop counter -20(a6), 1..10
move.l  1698(a0),d0                       ; GameState + 1480 + 242·i + 0xDA = ships[i].course
sub.l   1008(a1),d0                       ; − sub heading (GameState + 0xF2 + 766)
move.b  1039(a0),d1 / muls.w #9000,d1     ; periscope direction × 9000
sub.l   d1,d0 / addi.l #73500,d0
… mod 36000 … / 3000                       ; sector, then 0/6 → 50, 1/5/7/11 → 100, 2/4/8/10 → 150, 3/9 → 200
```

The loop runs `-20(a6)` from 1 to 10 over the 38-byte torpedo records at sub+228 (active), +230 (x10), +232
(y10), and the same counter indexes the ship table, whose layout (GameState+1480, stride 242, 9 slots) is the
ST's. The damage formula that follows (`51 − min(dist, 50) + (9 − level) × (7 − strength[class])`) is also the
same. The same 73500/9000/36000/3000 expression appears correctly, with the ship's own index, in the periscope
routine `CODE1:51BA` (0x5410–0x544E) and in `ship_hit` (`CODE14:03E6`, 0x0650–0x0680), supporting the ST note
that the hit-radius code was copied from the silhouette code.

One difference in the same loop: the Mac first converts the torpedo's position to a chart point and stops the
torpedo if that point is in the region at `-$1508(a5)` (`_PtInRgn`, 0x4D5C–0x4DCE; the regions are built at
start-up by `CODE3:066C`, presumably the islands). So on the Mac a torpedo can run aground. The point is
`(x10/91 − 18, y10/91)`, while every other Mac chart conversion adds 18 (`x10/91 + 18`, e.g. 0x54B8), so the
test looks 36 chart pixels (about 33,000 map units) west of the torpedo. The ST still computes this point,
`SetPt(&pt, tubes[i].x10 / 91 + -18, …)`, but never uses it: the region test was dropped in the port and the
dead `SetPt` is what is left of it.

## 3d. The periscope sort's swap

**Not in the Mac.** The Mac has no separate sort routine: the Shell sort is inline in `CODE1:51BA` at
0x574C–0x585A (gap = count / 2, halving; compare `distance[j] > distance[j + gap]`), and each exchange is three
calls to `CODE1:5F48`:

```
5f48  movea.l d0,a0
5f4a  movea.l d1,a1
5f4c  move.l  (a0),d0
5f4e  move.l  (a1),(a0)
5f50  move.l  d0,(a1)
5f52  rts
```

a working register-argument swap in assembly. The ST's `swap_periscope_target_stub` (0x1EF6E) sits where this
routine was called and is a bare `rts`; a hand-written assembly helper that was not carried over to the Lattice
build would explain it. So the Mac draws its periscope view in depth order.

The overrun is in the Mac too, with other consequences: the Mac adds ships within 3,150 and islands within 3,500
(units ÷ 10) to three 10-entry arrays without a bounds check, but the arrays are locals (distance −64(a6),
picture −144(a6), position −104(a6)) and the count lies below them (−148(a6)). An 11th entry overwrites entry
0's distance and position and the sort's gap variable, not the count; only a 13th (the island loop counter) or
15th entry (the saved `GameState` pointer) would do real damage.

## 3e. Resupply heading check

**Already in the Mac.** `CODE1:4B62` at 0x4BAC–0x4C70:

```
if (ship.course > sub.heading)  rel = (sub.heading − ship.course + 360) % 360;   // 0x4BC0
else                            rel = (ship.course + 360 − sub.heading) % 360;   // 0x4BEA
if (dist < 1000 && ship_class == 5 && rel <= 50 && sub.depth <= 2000 && !visited)  tender_resupply
```

Both headings are in hundredths of a degree on the Mac as well: the same routine uses `sub.heading` with 36000
for the hit sector (0x4E0A), `ship_move` turns ships in steps of hundredths modulo 36000 (0x3E62), and the
periscope routine divides the heading by 100 to get degrees (0x534C). The constants (1000, 5, 50, 2000), the
order of the tests and the `tender_visit` flag (`-$1423(a5)`, cleared again when the tender is 1000 or more
away) are the ST's.

## 3f. Other ST bugs checked against the Mac

| ST bug ([BUGS.md](../../BUGS.md)) | In the Mac? | Evidence |
|---|---|---|
| The square root is often one short | **No** | `CODE1:41AA` is an assembly bisection that returns floor(√n) correctly: it stops when `mid² ≤ n < (mid+1)²`. The ST's C `isqrt` (cap 88,000, `while (lo*lo < n)`) is a different algorithm. |
| The Captain's Log prints January–September dates wrongly | **No** | The Mac stores the date sunk as `month × 256 + day` from the Mac's clock (`_ReadDateTime`, `_Secs2Date`, `CODE14:043C`) and prints month, "-", day, "-1943" as numbers (`CODE11:01D8–0236`). The ST's `ask_date` and its MMDD number, cut into characters, are the ST's own. |
| View Current's level-8 test always passes | **No test on the Mac** | View Current calls `radio_message_page(orders, 255, 0)` unconditionally (`CODE7:046A`), so the Mac always shows the text too; the ST's test changes nothing. New Mission passes `level < 8` (`cmpi.b #8; slt`, `CODE9:0102`), as the ST does. But `radio_message_box` (`CODE9:03B8`) also passes `level < 8` on the Mac, where the ST calls `level_passthrough_stub` and so always shows the text: at level 8 and 9 the ST shows text the Mac sends as Morse only (e.g. the MAYDAY of `radio_for_help`). |
| `resupply_step_hook_stub` does nothing; delays depend on the CPU | **No** | The Mac calls `delay(n)` (`CODE1:5164`, TickCount-based) with 500/250/350 where the ST calls the stub, and its delays elsewhere also use TickCount. The ST's empty counting loops replace them. |
| Ships zigzag around their course | **Yes** | `ship_move` 0x3E4C–0x3EE6: the step `2 × cruise × g_ship_dt` is added or subtracted without clamping, as on the ST. |
| The game loses time (steps capped at 20) | **Yes, same design** | `sub_update` 0x08B2–0x0904 and `mission_tick` 0x27E4–0x2818 cap both time steps at 20 ticks × the Rapid Sub factor (`-$1425(a5)`). How much time this loses depends on the machine's speed. |
| Backing up on the battery costs nothing | **Yes** | `sub_power` 0x12AA–0x12DA: `abs(throttle + 1) × (battery + 3) × dt` (`CODE1:2B32` is `abs`). |
| Oxygen that runs out exactly at zero never runs out | **Yes** | `sub_oxygen` 0x0FDA–0x1022: uses oxygen only while it is > 0, and the crew dies only when it goes below 0. |
| A pool that runs out of names changes the ship's class | **Yes** | `assign_ship_name` `CODE9:0F6A` and `ship_class_from_name_index` `CODE9:1092` are the ST's statement for statement. |
| The loadout dialog forgets the mines in the tubes | **Yes** | `CODE12:0236` sets the mine store to `(item − 4) × 2` and the torpedoes to `28 − item` outright (0x0286–0x02A8). |
| Ships on a shoal steer by another map's islands | **Inherited table, Mac scale** | The table (`CODE3:04F8`, identical numbers) is in the Mac's chart coordinates: the Mac converts map units to chart pixels with x/909 + 18, y/909 everywhere (ship shoal test 0x3974, sub dot, mines, `plot_sub_on_chart`), and the steering point `((l+r−38)·46, (t+b)·46)` is within about 1–2 % of that inverse. The reconstruction confirms that the same 12 rectangles position the patrol-chart `PICT`s and build the /6 shoal, /3 land and 2-pixel-inset island regions. On the ST, whose chart uses 727/1590, the unchanged table is far off. |
| Three different map scales (721, 720, 72) | **No** | The Mac uses one square scale, 909 map units (91 units ÷ 10) per chart pixel, with an offset of 18 pixels, in `ship_move`, `sub_move_position`, `mines_update`, the periscope routine and `plot_sub_on_chart`. The ST's 727/1590 and its 721 and 720 slips came with converting this to the ST's charts. |
| The periscope list can overrun | **Yes, milder** | See 3d. |
| The bottom row of the throttle gives double reverse | **No** | `CODE13:0ACE`, now reconstructed as `set_throttle_from_click`, computes `4 - (v - 21) / 9`; the enclosing Toolbox `_PtInRect` excludes the lower edge of the throttle zone. The ST's inclusive point test admits the extra row. |
| Ship Settings: Battle Speed does nothing | **No** | See 3a: the Mac's OK applies it to the ships at sea. |
| Long alert texts are cut off; TOS 2.06 crash; `dcreat`; `conterm`; nine ports | not applicable | GEM, TOS and Lattice library matters. The Mac's `alert` is a `DLOG` with `ParamText`. |

## What the Mac does that the ST doesn't

- **Editors.** The Mission menu's Mission 1–10 open a Mission Creator (`DLOG` 5010, `CODE9:05DE`) on the
  player's slots, records 11–20 of `Mission File`, and its Edit Ships goes on to a Ship Editor (`DLOG` 5710,
  `CODE9:1250`–`15BC`) that builds routes by clicks on the chart; Play my mission… plays a slot. There is also a
  Morse code tutorial (`DLOG` 2300, `CODE9:03F0`). The ST has none of these. Details in
  [editor-and-protection.md](editor-and-protection.md).
- **A copy protection.** `CODE2` checks, straight from the IWM floppy controller, that the original disk's
  sync-only track 79 has its one `$AA` at a fixed angle behind sector 0 of track 78, and sabotages debuggers. A
  failed check, or missing footprints of it in RAM, sets `-$258(a5)`; after a key press `handle_event` may then
  drop all events and `ship_move` stop every ship. Details in
  [editor-and-protection.md](editor-and-protection.md#the-copy-protection).
- **Torpedoes stopped by land**, with the sign slip described in 3c.
- **Collisions** (`CODE1:4B62` 0x4CC0–0x4D2E): the Mac reacts at distance < 25 (units ÷ 10), not 100. With
  `depth.value` below 4,600 the sub is lost with "Running into ships can be hazardous to your health!" (the ST:
  below 2,500, "You collided with a ship!"); from 4,600 to 6,099 it damages the periscope if it is up. Its
  `damage_subsystem(2)` call sits behind a second `depth < 4600` test and can never run; the ST's version (4,000)
  does call it.
- **Dates from the Mac's clock** (see 3f) instead of the ST's start-up date question.
- **Terrain tests use QuickDraw regions.** The ships' shoal test in `ship_move`, the rescue test in
  `mission_tick` and the torpedo land test call `_PtInRgn` on regions built in `CODE3:066C` from ovals and
  polygons; the ST reads the colour of the `P.1` chart picture instead (`island_at`).
- **`course_to` uses the Toolbox** (`_FixRatio`, `_AngleFromSlope`); the ST has its own arctangent.
- **30 missions**: New Mission picks from 1–25 below level 6 and 1–30 from level 6 (the ST: 15 and 20).

## Reconstruction outcome

The former “Not matched” application list is resolved. The window and port
setup, every panel renderer, the start-up animation, region construction,
window updates, dialogs, file/eject helpers, Morse helpers, all eight CODE13
click handlers, `show_sub_lost`, and the complete `ship_hit` animation now have
named, typed C implementations. `CODE1:51BA` remains one Mac
`draw_periscope_view` function, rather than being forced into the ST's four
function boundaries. `CODE14:0F4C` and four other former candidates were
confirmed as data, leaving 178 initial Ghidra functions. Explicitly splitting
the documented internal `Signal` entry at CODE1 `$0122` and restoring CODE2's
verified `read_address_header` trampoline at `$0264` produce the current
180-function model.

Of those 180 boundaries, 160 are application functions reconstructed as C
under [`reconstructed/src/`](reconstructed/src/), and all eleven hand-written
`CODE2` boundaries are reconstructed as byte-exact 68000 assembly in
`reconstructed/src/mac/copy_protection.s`. The remaining nine boundaries are
Consulair startup and arithmetic runtime support; official runtime behavior is
declared or called rather than duplicated as speculative C.

**ST functions with no Mac counterpart** remain the GEM/VDI/XBIOS wrappers and the picture loaders
  (`load_neo`, `load_gex_picture`, `draw_metafile`, `unpack_picture`, the periscope masks), `ask_date`,
  `init_sin_table` (the Mac's sine table is constant data in `CODE1`), `level_passthrough_stub`,
  `island_at`, and the Lattice C library.
