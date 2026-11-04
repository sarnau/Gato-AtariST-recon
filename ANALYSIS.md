# Gato – WWII Submarine Simulator (Atari ST, 1986)

Analysis of `Gato - WWII Submarine Simulator (1986)(Spectrum Holobyte).st`.

- **Publisher:** Spectrum HoloByte, © 1986
- **Atari ST port:** Digital Illusions, programmed by Sean Hill (credits in `GATORSC.RSC`)
- **Version:** 1.01 (string in `GATO.PRG`)

## Disk image

| Property | Value |
|---|---|
| Image size | 819,200 bytes (80 tracks × 2 sides × 10 sectors × 512) |
| File system | FAT12, 512 B/sector, 2 sectors/cluster, 2 FATs × 3 sectors, 112 root entries |
| Sectors used by FS | 1,520 (BPB). The remaining 80 sectors (tracks 76–79) lie outside the file system: stale data that matches no file on the disk, 8 empty sectors and 4 sectors of `PRPR…` filler |
| Boot sector | FastCopy III signature (Martin Backschat) → a copied/cracked disk |
| Root directory | `GATO\` folder dated 1993-09-15 18:32, and a deleted folder `S2` from the same date |
| Original file dates | 1985-11-20 (before the 1986 release) |
| Copy protection | none found |

## Files

Data formats are documented in [FORMATS.md](FORMATS.md). Extracted to [`extracted/GATO/`](extracted/GATO/).

| File | Size | Format | Contents |
|---|---:|---|---|
| `GATO.PRG` | 128,989 | GEMDOS executable (text 123,760, no data/BSS, 5,201 B relocation) | The game, compiled C, most likely Lattice C (see [Compiler](#compiler)) |
| `GATORSC.RSC` | 5,088 | GEM resource | 13 dialog trees: credits, level, settings, etc. (no menu bar; that is built in code) |
| `T.0` | 32,732 | NEOchrome, low res | Title screen (panther head, "GATO" logo) |
| `1.1` | 32,252 | NEOchrome, medium res | Main control panel |
| `P.1` | 32,252 | NEOchrome, medium res | Sprite sheet and mine-control panel |
| `M` | 44,000 | 20 × 2,200-byte records | Mission orders and initial state |
| `SHIPLIST` | 3,382 | Records | 69 Japanese ship names |
| `SHIPS.GEP` | 42,822 | Graphics data | Ship outlines for the periscope |
| `C1.GEX`, `C2.GEX` | 1,018 / 2,278 | Graphics data | Cracked glass: over a damaged dial (`C1`), across the periscope view when the sub is lost (`C2`) |
| `H` | 3,787 | Text | Gato-class history ([`extracted/H.txt`](extracted/H.txt)) |
| `GAME0`–`GAME5` | 3,982 each | Save games | New game + slots 1–5 |
| `DESKTOP.INF` | 478 | GEM desktop config | Standard |

The three NEOchrome files are 32,128 bytes plus a trailer (124 or 604 bytes) that carries a second palette and some coordinates. Rendered PNGs are in [`images/`](images/):

- ![Title](images/T.0.png)
- ![Control panel](images/1.1.png)
- ![Sprites](images/P.1.png)

## Gameplay

- The player commands **USS *Growler*** and receives orders from COMSUBPAC.
- **Requires medium resolution** (`Gato requires Medium Rez`).
- The ST has no clock, so the game asks for the month and day for the Captain's Log.
- **Enemy types:** Tanker, Troop Carrier, Freighter, Destroyer, PT Boat; plus your own Subtender.
- **Ship settings:** speed, turn rate, aggressiveness per type.
- **Sub settings:** hull strength, dive rate, turn rate, acceleration, oxygen/fuel/battery consumption, diesel depth.
- **Torpedo to mine ratio:** 24:0, 23:2, 22:4, 21:6, 20:8, 19:10.
- **Difficulty levels:** 0–9.
- **Menus:** Desk (About Gato), File (New Game, Game 1–5, Quit), Game (Suspend, Continue), Reports (Radar, Exec, Target Book, Time Left, Captain's Log, Growler's Flag), Settings (Level, Sound, Day/Night, Submarine, Ships), Mission (New, View Current, Extra Missions…), Special (Rapid Sub, History, Radio for help).
- "Extra Missions" needs a separate additional missions disk (not included).

### Missions

All 20 are listed in [`extracted/missions.txt`](extracted/missions.txt). They cover mining, convoy attacks, pilot and agent rescues, protecting the sub tender, and rescuing survivors of the *Indianapolis*, *Nerka* and *Razorback*.

### Ship roster

Listed in [`extracted/shiplist.txt`](extracted/shiplist.txt): 35 *Maru* merchant ships, then auxiliaries and destroyers such as *Akigumo*, *Tanikaze* and *Shikinami*.

## Compiler

The binary has no symbol table and no compiler name string, so the compiler has to be inferred. **Most likely Lattice C (Metacomco), not Alcyon or Megamax.**

Evidence from the disassembly (`m68k-elf-objdump -b binary -m m68k:68000`):

- **Startup code (offset 0x000–0x1C6):** it parses the command line itself:
  - `=nnn` sets the stack size (minimum 1024)
  - `%nnn` sets the heap size (minimum 2048)
  - `<file` and `>file` redirect input and output

  It then calls `Mshrink` (GEMDOS 0x4A), `rbrk` (heap set-up), `_main`, and `Pterm` (0x4C). An `=size` stack option is a Lattice convention. Atari's Alcyon `GEMSTART.S` works differently.
- **32-bit `int`:** loop counters are compared with `cmpi.l #10` and stored as longs in `link a6,#-4` frames. Alcyon and Megamax C both used 16-bit `int` on the ST. Lattice used 32-bit `int`.
- **No Alcyon calling pattern:** Alcyon reserves a stack slot and passes arguments with `move.w x,(sp)`. This binary has only 2 instructions of that form and no `tst.l (sp)+`.
- **No Megamax pattern:** Megamax addresses globals relative to A4. This program uses absolute addresses (e.g. `move.l a3,$199ee`) fixed up by a 5,201-byte relocation table.
- **Runtime library:** it has a device-name table (`PRN: LST: LPT1: AUX: COM1: RDR: PUN: NUL:`, upper and lower case), `AXI:,AXO:,LST:,NIL:,CON:=*`, and the messages "Can't open stdin/stdout file". This is a portable CP/M- and MS-DOS-style C library, as in Lattice.
- **Code quality:** the code is unoptimized. Locals are kept in memory, not registers. There are 262 `link a6` frames.

Confidence: moderate. Comparing the startup code byte-for-byte with an original Lattice C 3.0x `c.o` would confirm it.

### Checked against the compilers in `/Users/sarnau/Hatari_C` (2026-11-02)

- **No match anywhere.** Neither GATO's startup byte sequences (`266f 0004 23cb…`, the `=`/`%` option parser) nor its runtime strings (`AXI:,AXO:,LST:,NIL:,CON:=*`, "Can't open stdin file") occur in any file in `Compiler/`, `comparison/`, `toolchain/`, `hatari-c/` or the two "Jan Atari TT Files" zips. That covers Alcyon, Megamax 1.0/1.1, MWC 1.0.4–3.0.9, Lattice 5.x, Laser, Pure C and Sozobon.
- **Alcyon is ruled out by its code generation too.** A test loop compiled with the native Alcyon chain gives `link #-8`, the loop test at the bottom, and `add.l Rn,Rn`. GATO's version of the same loop has `link #-4`, the test at the top (`bge`), and `asl.l #1`.
- **Result:** a byte-identical rebuild needs the original compiler and its library, most likely Lattice C 3.0x (Metacomco, 1985/86). That compiler is not in the collection.

### Lattice C 3.04.01 (Metacomco, May 1987)

Extracted to `lattice304/` (disks a, b, c). It runs under Hatari via [`tools/lcrun.sh`](tools/lcrun.sh), with the work directory in `build/lc304/`.

- **Startup:** GATO's startup code (0x000–0x1C6) is byte-identical to the startup of `MENU+.PRG` on disk b, apart from relocated addresses. `MENU+.PRG` was built with an older Lattice. The startup that ships with 3.04 (`STARTUP.ASM`/`.BIN`) is a later revision: it uses A1, keeps the environment pointer in A5, and is laid out differently.
- **Library:** the last ~37 KB of GATO (from about 0x15000) is runtime library. Most of it matches the 3.04 `CLIB`/`GEMLIB` in 12-byte windows, but not fully.
- **Code generation:** the same test loop compiled with LC1/LC2 3.04 comes out close but not identical:

  | | GATO | Lattice 3.04 |
  |---|---|---|
  | loop test | `cmpi.l #10,-4(a6)` in memory | `move.l -4(a6),d0` then `cmpi.l #10,d0` |
  | `g1 = 2` | `move.w #2,abs` | `moveq #2,d0` then `move.w d0,abs` |
  | `g2 = g1` | `move.w abs,abs` memory to memory | reuses `d0` |

  3.04 keeps values in registers where GATO's compiler didn't.
- **Conclusion:** the compiler family is Lattice C, but the version is earlier than 3.04, most likely 3.00–3.03 from 1985/86. 3.04 can't reproduce GATO byte for byte.

## Program structure

All 402 functions in `GATO.PRG` are named in the Ghidra project (no `FUN_` names are left). [`tools/ghidra_labels.py`](tools/ghidra_labels.py) holds the names and comments of the game's own routines and globals; [`tools/ghidra_types.py`](tools/ghidra_types.py) names the Lattice runtime and the AES/VDI bindings and applies all types and prototypes.

**Ghidra project state.** [`reconstructed/src/gato.h`](reconstructed/src/gato.h) exports it: 40 structs, 58 enums, 402 prototypes and 177 named globals. The save file's status blocks are structs (`GameStatus g_status`, `SubCondition g_condition`, `ShipSettings g_ship_settings`, `MissionProgress g_progress`, besides `SubSettings g_sub_settings`), so the code reads `g_status.detection` or `g_progress.mission_clock`. The enums cover the OS (`GEMDOS_FN`, `BIOS_FN`, `XBIOS_FN`, AES modes, VDI write modes, fill, line and interior styles), Lattice (`OpenFlags`, `SeekWhence`), the toolbox layer (`EventWhat`, `WindowPart`, `PosMode`, `CursorState`, `MouseLatch`, `UpdateRequest`) and the game's own state values (`ShipClass`, `ShipName`, `MenuId`, `MenuLock`, `RadarPower`, `PeriscopeState`, `PeriscopeDirection`, `TubeDoors`, `TubeLoad`, `TubeActive`, `DivePlanes`, `Rudder`, `HitResult`, `ShipArmament`, `TenderVisit`, `Terrain`, `DamageSystem` and others). `ldiv`, `lmul` and `ulmul` are call fixups (`lattice_ldiv`, `lattice_lmul`), `vdi`/`aes` use the custom `__gemtrap` convention, every `gemdos`/`gemdosw`/`xbios` call site carries a signature override, and three computed jumps Ghidra can't follow are given as jump-table overrides: `handle_ctrl_key`'s `ctrl_key_table` (0x1FB4A), `draw_metafile`'s `metafile_op_table` (0x1127A, 29 VDI opcodes) and `gemdosw`'s jump into its run of argument pushes (0x26F9A).

**A Mac Toolbox look-alike.** Gato started on the PC and the Mac, and the ST version keeps the Mac program's structure on top of a small layer that imitates the Mac Toolbox with GEM calls:
- **QuickDraw:** `Rect {top, left, bottom, right}`, `Point {v, h}`, ports with an origin, a clip rect and a pen, and `SetPort`, `MoveTo`, `LineTo`, `EraseRect`, `InvertRect`, `FillRect`, `CopyBits` (`vro_cpyfm`), `DrawString`, `DrawPicture`. The globals block `qd` is 0xCE bytes, laid out like the Mac's `QDGlobals`, with the five patterns before `thePort`.
- **Menus:** its own menu bar, drawn and tracked by the program rather than by GEM: Desk, File, Game, Reports, Settings, Mission, Special. There are `EnableItem`, `DisableItem`, `CheckItem` and `MenuSelect`, and no AES `menu_*` calls.
- **Events:** `GetNextEvent` builds a Mac-style `EventRecord` from `Cconis`/`Crawcin` and `graf_mkstate`, and `FindWindow` sorts a click into the menu bar or a window. The game loop handles `mouseDown`, `keyDown` and `updateEvt` like a Mac program.
- **Files:** `FSOpen`, `FSRead`, `FSWrite`, `FSClose`, `SetFPos` wrap the Lattice `open`/`read`/`write`.
- **Dialogs:** only the dialogs use real AES calls: `open_dialog`, `do_dialog` and `close_dialog` wrap `form_center`/`form_dial`/`form_do`.

**Screen.** Nine ports cover the 640 × 200 screen:

| Port | Area |
|---|---|
| `port_instruments` | radar and readouts |
| `port_minichart` | small chart |
| `port_damage` | sub diagram |
| `port_view` | periscope or bridge view |
| `port_panel` | control panel |
| `port_map`, `port_mine_control` | the map screen (key M) |
| `port_view_alt`, `port_lower_right` | created by `create_and_set_port` but never used |

The panel graphics come from `1.1` and `P.1`, held as MFDBs and copied with `CopyBits`. Button positions and picture areas are global `Rect`s, set up once by `init_game_ui_state` and `init_ship_avoidance_island_rects`: `tube_rects[1..10]`, `mine_rects[1..10]`, the door buttons, `island_rects[12]` and about 40 single Rects. The vector pictures are a table of 32-byte `Picture` records: size, left, top, width, height, a `frame` Rect and a data pointer. These are 102 from SHIPS.GEP (with mirrored copies: `chart_pictures[18]` and `view_pictures[84]`), then `pic_cracked_gauge` and `pic_cracked_view`. A second 32 KB screen is used for page flipping (`Setscreen`).

**Main loop.** `main` → `game_tick`. For each ship slot, `game_tick` calls:
1. `handle_event`
2. `sub_update`, which runs `sub_speed`, `sub_move_position`, `sub_turn`, `sub_depth`, `sub_oxygen`, `sub_power`, `radar_update`, `torpedo_update`, `mines_update` and `update_gauges`, then checks for mine collisions
3. `ship_move` (only if the ship still has hit points)
4. `ship_detect_sub` (likewise)

Then it runs the periscope (`collect_visible_ships`, `collect_visible_islands`, `sort_periscope_targets_by_distance`, `draw_periscope_view`). Time steps come from `TickCount` (the VBL counter): `g_dt` is the ticks since the last update, at most 20, times 10 with Special › Rapid Sub.

**Found along the way:**
- **Easter egg:** pressing Ctrl + Alt + right Shift + N shows an alert reading "Nancy - I Love You".
- **The periscope list is never sorted:** `sort_periscope_targets_by_distance` swaps entries through `swap_periscope_target_stub`, which is a bare `rts`. Far ships may be drawn over near ones.
- **Radio for help:** Special › Radio for help sends the sub tender, after a MAYDAY message, to a point 1,800 map units north-west of the sub (`radio_for_help`).
- **Morse code:** radio messages are also sent as Morse code through the sound chip (`morse_char`, `morse_dot`, `morse_dash`). The DOS manual says that above level 7 the text isn't printed and you only hear the Morse.
- **Torpedo aim bug:** the hit radius is meant to depend on the target's angle on the bow, but `resolve_ship_contacts` reads the course of the ship whose slot number equals the tube number (`ships[i]` with `i` the tube loop counter). Tubes 9 and 10 read past the ship table.
- **Unused code:** five empty functions are never called, and three more are bare `rts` stubs that the code does call.

## Runtime library layout

Ghidra addresses (text offset + 0x10000). [`tools/ghidra_types.py`](tools/ghidra_types.py) applies all of this.

| Range | Contents |
|---|---|
| 0x10000–0x101C6 | Lattice startup: parses `=`stack and `%`heap, `Mshrink`, `rbrk`, `_main`, then `Pterm`. `_XCEXIT(code)` (0x101C2) is the exit entry that jumps to the same `Pterm` |
| 0x13166 | `main(argc, argv)`: checks for medium resolution, loads `GATORSC.RSC`, keeps the `GameState` on its stack |
| 0x250D6–0x2725A | Lattice C runtime: `_main` (argv, stdin/stdout/stderr), stdio (`fopen`, `freopen`, `fclose`, `fputs`, `puts`, `setbuf`, `setnbf`, `_filbf`, `_flsbf`), `exit`, `_exit`, level 1 I/O (`open`, `creat`, `read`, `write`, `lseek`, `close`, `unlink`, `remove`, `chkufb`; `open` looks the name up in a 24-entry device table, which we call `_devtab`, and stores the device type in the file's `UFB`: `D_DISK`, `D_CON`, `D_PRN`, `D_AUX` or `D_NULL`, with the flags `UFB_OP`, `UFB_RA`, `UFB_WA`, `UFB_NT`, `UFB_AP`, all as named in Lattice's `IOS1.H`), level 0 I/O (`dopen`, `dcreat`, `dread`, `dwrite`, `dseek`, `dclose`, `ddelete`) with its device handlers (`_file_io`, `_conread`, `_conwrite`, `_aux_read`, `_aux_write`, `_lst_write`, `_nil_io`, `_devmatch`, `_dalloc`, `_dfree`), the memory pool (`malloc`, `calloc`, `free`, `_getbuf`, `getml`, `rlsml`, `bldmem`, `allmem`, `rstmem`, `sizmem`, `lsbrk`, `sbrk`, `rbrk`), strings (`strcpy`, `strncpy`, `strcat`, `strncat`, `strcmp`, `strlen`, `toupper`, `_chreqi`, `movmem`, `setmem`) |
| 0x26F82–0x27066 | OS dispatchers: `gemdosw(fn, nwords, …)`, `gemdos(fn, …)`, `bios(fn, …)`, `xbios(fn, …)`. The last three look the argument sizes up in a table. They hold the only `trap #1/#13/#14` outside the startup |
| 0x270F6–0x2717E | `ldiv`, `lmul`, `ulmul`: operands in D0/D1; only D0 (and D1 for `ldiv`'s remainder) change. In Ghidra they are call fixups, so calls to them decompile as `/`, `%` and `*` |
| 0x2727E–0x283FA | 70 VDI bindings, `v_opnvwk` to `vqt_fontinfo` |
| 0x2846A–0x290D8 | 44 AES bindings: `appl_*`, `objc_*`, `form_*`, `graf_*`, `wind_*`, `rsrc_*` (no `evnt_*`, `menu_*` or `fsel_*` are linked) |
| 0x29116, 0x29120 | `vdi(pb)` and `aes(pb)`: `trap #2` with 0x73 / 0xC8, parameter block in A0. A0 survives the call, and the bindings rely on that to read `intout`; in Ghidra they use a custom `__gemtrap` calling convention that says so |

The game itself calls only these OS functions:
- **GEMDOS:** `Super` (6 calls, 3 pairs), `Cconis`, `Crawcin`; the runtime adds `Cconout`, `Cconrs`, `Cauxin`, `Cauxout`, `Cprnout`, `Fcreate`, `Fopen`, `Fread`, `Fwrite`, `Fclose`, `Fdelete`, `Fseek`, and the startup `Mshrink` and `Pterm`
- **XBIOS:** `Physbase`, `Logbase`, `Getrez`, `Setscreen` (47 calls, for page flipping), `Setcolor`, `Random` (9 calls), `Giaccess` (`play_sound` writes all 14 YM2149 registers)
- **BIOS:** none

### System variables and hardware registers

The program touches only three fixed addresses: no other absolute access below 0x10000, no exception vectors, and no other I/O registers. Each access is made in supervisor mode, between two `Super` calls:

| Address | Name | Type | Use |
|---|---|---|---|
| 0x462 | `_vbclock` | u32 | VBL counter. The game's `TickCount()` (0x10DD6) just returns it, and the game also uses it as its random source, so "random" choices such as the 1-in-3 gunfire check depend on the frame count. (The 9 XBIOS `Random` calls are separate) |
| 0x484 | `conterm` | u8 | Console attributes. `main` sets it to 0: no key click, no key repeat, no bell |
| 0xFF8260 | `shiftmd` | u8 | Shifter resolution register. `toggle_shifter_rez` (0x12BEE) switches low ↔ medium directly, without telling GEM, so the low-resolution title picture `T.0` can be shown in the medium-resolution game |

`conterm` is never restored, so key click, repeat and bell stay off after the game quits.

## Manual

No Atari ST manual is freely downloadable. The only ST copy found is a 36-page scan on Scribd, which needs an account. As a stand-in, [manual/Gato_Manual_MS-DOS.pdf](manual/Gato_Manual_MS-DOS.pdf) is Spectrum HoloByte's 14-page manual for the IBM PC/PCjr version, from the [Internet Archive](https://archive.org/details/gato-dos-manual).

It agrees with what the ST code does on several points:
- the allied quadrants are 1, 2, 6 and 7, and the sub usually starts in quadrant 7
- the sub tender repairs, refuels and reloads torpedoes when you come alongside
- ship traces appear on the quadrant chart at level 5 or lower, and on the patrol chart only below level 3

The ST version differs in places:
- the DOS sub has 4 forward tubes and a fixed 24 torpedoes; the ST code has 6 bow and 4 stern tubes, and a loadout that trades torpedoes for up to 10 mines
- the ST version has Submarine and Ship Settings dialogs and mine-laying missions, which this manual doesn't mention

The Internet Archive also has the **Atari 8-bit (XE) manual** ([gato-atari](https://archive.org/details/gato-atari), not stored here). Two points from it bear on the ST version:
- its speed orders are "All ahead flank (top speed)", "All ahead full", "All ahead 2/3", "All ahead 1/3", "All ahead slow", "All back (reverse)" and "All stop", flank first, as in the PC manual. The ST throttle's six labels A, F, 2, 1, S, R follow the same list, which is the best evidence for A meaning "All ahead flank": F was already taken by Full ([SCREEN.md](SCREEN.md), control panel).
- its numbers differ from the ST's: top speed 20.5 knots on the diesels and 8.75 on the battery, against an ST speed readout of 19 at flank on the diesels (speed 1,980 ÷ 100) and 9 on the battery, where the electric drive halves the target speed; and crush depth at 425 ft, where the ST only starts its pressure damage at 300 ft and has no fixed crush depth. Its keys are also different: digits for the speed orders and joystick steering.
- its patrol-area chart (page 8) is a schematic drawing, but its islands sit in the same 12 quadrants as on the ST (2, 4, 5, 6, 9, 10, 11, 13, 14, 16, 18 and 19), where the PC manual's map differs. It is too rough to show where inside a quadrant an island lies, so it can't say whether `island_chart_rects` follows another version's map.

## Curiosities

- Easter egg string: **"Nancy - I Love You"**.
- Typos in the mission data: "DAMAGRF", "CONSTRUCTIONON".

## Tools

- [`tools/fat.py`](tools/fat.py): FAT12 lister and extractor. `python3 tools/fat.py <image.st> <outdir>`
- [`tools/neo.py`](tools/neo.py): NEOchrome → PNG (medium res is doubled vertically). `python3 tools/neo.py <outdir> <files…>`
- [`tools/gato_dump.py`](tools/gato_dump.py): ships, missions, vector pictures and save summaries into `decoded/`.
- [`tools/gato_save.py`](tools/gato_save.py): view or edit a saved game; writes to a new file.
- [`tools/gato_mission.py`](tools/gato_mission.py): list missions, export one as JSON, and write an edited one into a copy of `M`.
- [`tools/gato_maps.py`](tools/gato_maps.py): mission route maps as SVG in `decoded/maps/`.
- [`tools/rsc_dump.py`](tools/rsc_dump.py): GEM resource tree listing (`decoded/gatorsc.txt`).
- [`tools/build_gallery.py`](tools/build_gallery.py): all screens and drawings on one local page, `decoded/gallery.html`. It contains the game's art, so keep it local.
- [`tools/ghidra_labels.py`](tools/ghidra_labels.py): names the known routines and globals in a running Ghidra (GhidraMCP HTTP, port 8089). Ghidra loads TEXT at 0x10000, so add 0x10000 to the offsets in these documents.
- [`tools/ghidra_types.py`](tools/ghidra_types.py): GEM, Lattice and game structs and enums; names and prototypes for the AES/VDI bindings and the Lattice runtime; the `ldiv`/`lmul` call fixups, the `__gemtrap` convention and the jump-table overrides; a signature on every GEMDOS/XBIOS call, so the decompiler shows `xbios(Setscreen, logLoc, physLoc, res)`. Run it after `ghidra_labels.py`.
- [`tools/ghidra_autolocals.py`](tools/ghidra_autolocals.py): names generic decompiler locals by pattern (loop counters, `&x` arguments, results of known calls) into `tools/ghidra_locals.json` and applies them.
- [`tools/ghidra_decimal.py`](tools/ghidra_decimal.py): equates so screen coordinates, menu item numbers and game quantities show in decimal in the decompiler. Run it after `ghidra_types.py` and `ghidra_autolocals.py`.
- [`tools/build_page.py`](tools/build_page.py): the shareable findings page, `docs/gato-teardown.html`.
- [`tools/ghidra_header.py`](tools/ghidra_header.py): writes [`reconstructed/src/gato.h`](reconstructed/src/gato.h), every struct, enum, function prototype and named global from the Ghidra project as one C header (it compiles as plain C).

The game's rules, including combat, are in [MECHANICS.md](MECHANICS.md); the file formats are in [FORMATS.md](FORMATS.md); every menu item and key is in [CONTROLS.md](CONTROLS.md).
