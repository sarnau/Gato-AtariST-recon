# Gato data file formats

The formats of the data files in `extracted/GATO/`. [`tools/gato_dump.py`](tools/gato_dump.py) decodes them into `decoded/`:

```
python3 tools/gato_dump.py extracted/GATO decoded
```

All multi-byte values are big-endian (68000), **except the vector graphics files, which are little-endian**.

Many files are raw dumps of in-memory C structures. They contain stale pointers (`0x0007xxxx`, `0x0040xxxx`) and leftover bytes from earlier strings. These carry no meaning and are marked *junk* below.

Status labels:

- **confirmed**: checked against the data in several independent ways.
- **inferred**: consistent with the data, but not proven.
- **unused**: the game never reads it, so its meaning can't be recovered.
- **unknown**: not decoded.

Field names in `code` are those of the Ghidra project ([`tools/ghidra_types.py`](tools/ghidra_types.py), exported to [`reconstructed/src/gato.h`](reconstructed/src/gato.h)). The data files are read through small Mac-style wrappers: `FSOpen` is `open(name, O_RAW|O_RDWR)`, `FSRead`/`FSWrite` are `read`/`write`, and `SetFPos(fd, fsFromStart, n)` is `lseek(fd, n, SEEK_SET)`.

---

## SHIPLIST: enemy ship roster

3,382 bytes, **89 records of 38 bytes** (`ShipListEntry`), exactly 89 × 38. The file was written straight from memory.

| Offset | Size | Field | Status |
|---:|---:|---|---|
| +0 | u32 | **Tonnage** (`tonnage`) | confirmed (PT boats 15–20 t, destroyers 820–2,701 t, merchants 2,746–10,090 t; summed by the Captain's Log) |
| +4 | u16 | 0 | |
| +6 | char[12] | **Name** (`name`), NUL-terminated | confirmed |
| +18 | u32 | Pointer, *junk*. Names of 12 or more characters overwrite it (`Fujikawa Maru` → `...Mar` + `u\0`) | confirmed |
| +22 | u32 ×2 | 0 | |
| +30 | u32 | Pointer, *junk* | |
| +34 | u16 | 0x0007 in all 89 records; never read | unused |
| +36 | u8 | **Ship type** (`type`) | confirmed |
| +37 | u8 | 0x08 in all 89 records; never read | unused |

The constant bytes at +34 and +37, like the stale pointers, are left over from whatever program wrote the file. `GATO.PRG` reads only +0 and +6 (below), so their meaning can't be recovered from the game.

The 12-byte name field is too short for the longer names. In memory the overflow spills into the next field, and the game only ever shows the first 12 characters.

**How the game reads it.** Only the Captain's Log (`show_captains_log`, 0x10774) opens the file, as `ShipList`. For every name that has a sinking date in the name-used table (see GAMEn) it seeks to index × 38, reads one 38-byte record and prints the name (+6) with a class suffix (` - PT`, ` - DS`, ` - FR`, ` - TC`, ` - TK`) worked out from the index, the tonnage (+0), which it adds to "Total tonnage sunk", and the date. No other byte of the record is read.

Type codes, in file order:

| Code | Records | Meaning |
|---:|---|---|
| 6 | 0–24 (25 × *Maru*) | **Freighter** |
| 5 | 25–34 (10 × *Maru*) | **Tanker** |
| 4 | 35–44 | **Troop Carrier** |
| 2 | 45–64 (`T14 #538` …) | **PT Boat** |
| 3 | 65–88 (`Akigumo` …) | **Destroyer** |

The game itself doesn't read this byte. It names ships by **index range**: `ship_class_from_name_index` (0x127B4) maps 0–24 to `FREIGHTER`, 25–34 to `TANKER`, 35–44 to `TROOP_CARRIER`, 45–64 to `PT_BOAT` and 65–88 to `DESTROYER`. The type bytes agree with those ranges. In Ghidra the index is the enum `ShipName` (`FR_AIYO_MARU` = 0 … `DD_UMIKAZE` = 88).

When a mission starts, `assign_ship_name` (0x126D4) starts at the first name of the ship's class (`FR_AIYO_MARU`, `TK_GENYO_MARU`, `TC_AYATOSAN`, `PT_T14_538` or `DD_AKIGUMO`) and takes the first name whose entry in the 89-word "name used" table (saved in GAMEn, below) is 0, marking it −1. If the class's names are all used it runs on into the next class's names, wrapping from 88 to 0, and then resets the ship's class from the index it landed on, so such a ship changes class. Every mission therefore starts with the same names: `T14 #538`, `Akigumo`, `Genyo Maru`, and so on.

Output: `decoded/ships.csv`.

---

## M: missions

44,000 bytes, **20 records of 2,200 bytes**. `load_mission` (0x12650), called by `start_mission` (0x11FCE), opens `M`, seeks to (n−1) × 2200 and reads **264 bytes** into the mission header, then **1,936 bytes** into 8 ship slots of 242 bytes. The header goes to offset 0x4BC of the game-state structure (`sub.mission`) and the slots to 0x6BA (`sub.ships[1..8]`). Two more readers exist but are never called: `read_mission_header` (0x125E6) reads only the header, and `read_ship_slot` (0x1282A) reads one slot from (n−1) × 2200 + 264 + (slot−1) × 242.

### Mission header (264 bytes, `MissionHeader`)

| Offset | Size | Field | Status |
|---:|---:|---|---|
| 0x000 | ≤ 0x100 | **Orders** (`orders`), NUL-terminated ASCII, longest is 205 characters. Bytes after the NUL are *junk* | confirmed |
| 0x100 | u8 | **Number required** (`required`): mines to lay in the target quadrant (Mine; each mine counts when its timer runs out, `mines_update` 0x4396) or ships to sink (Destroy, `ship_hit` 0xC468). Destroy also succeeds once `ship_count` ships are sunk. Rescue ignores it (1 in three of the four rescue missions). Progress is counted in `g_progress.mission_count` (clock block, below) | confirmed (code) |
| 0x101 | u8 | **Accomplished** (`accomplished`): 0 in the file. `mission_complete` (0x128F2) sets it to 1 once the objective is met (`g_progress.task_done`) and the sub is back in the allied area, quadrant 1, 2, 6 or 7. It stops the mission clock | confirmed (code) |
| 0x102 | u8 | **Category** (`category`, `MissionCategory`): 1 `MISSION_DESTROY`, 2 `MISSION_RESCUE`, 3 `MISSION_MINE`. Decides which success check runs; Mine missions also open the loadout dialog | confirmed (code + orders) |
| 0x103 | u8 | 0 | |
| 0x104 | u8 | **Target quadrant** (`target_quadrant`), 1–20, where quadrant = X ÷ 50,000 + 1 + (3 − Y ÷ 50,000) × 5. A Rescue succeeds when the sub is in this quadrant shallower than 1,500 over a shoal (`TERRAIN_SHOAL`); a Mine mission counts only mines laid here. It matches the orders of all 7 Rescue and Mine missions (1, 2, 12, 13, 14, 16, 18); Destroy missions don't use it and mostly hold 19 | confirmed (code + orders) |
| 0x105 | u8 | **Time limit in hours** (`hours`), but only when 15 or more (30, 45, 60, 75). Values 1–3 mean **no time limit**: the clock isn't run or checked for those missions, and `start_mission` greys out the elapsed-time report | confirmed (code) |
| 0x106 | u8 | **Number of enemy ships** (`ship_count`, 5–8), the number of slots in use | confirmed (code) |
| 0x107 | u8 | 0 | |

### Ship slot (242 bytes, `ShipSlot`, 8 per mission)

Offsets come from `ship_init` (0x5F10), `ship_move` (0x603E), `assign_ship_name` (0x126D4) and `init_tender` (0xDB98). They were checked against the data in `M` and in the save games.

| Offset | Size | Field | Status |
|---:|---:|---|---|
| +0 | u8 | **Next waypoint index** (`next_waypoint`). Set to 2 at mission start, because the ship starts at waypoint 1 | confirmed (code) |
| +1 | 30 bytes | Not used (no field in the Ghidra structure; carried over from `M` unchanged) | |
| +31 | s8 | **Hit points** (`hit_points`), set at start: PT 37, Destroyer 45, Freighter 43, Troop Carrier 41, Tanker 39, sub tender 45 (mostly 182 in the file). Each torpedo hit subtracts (9 − level) × (7 − hull hardness) + (51 − distance, at most 50); at 0 or less the ship sinks. A live mine sinks it outright (`resolve_ship_contacts`, 0x6CF0) | confirmed (code) |
| +32 | u8 | **Waypoint count** (`waypoint_count`), 2–20 in the shipped missions | confirmed (code + data) |
| +33 | u8 | **Loop waypoint** (`loop_waypoint`): after the last waypoint the ship goes back to this one (1–14 in the file) | confirmed (code) |
| +34 | s32 × 21 | **X waypoints** (`waypoint_x`). The route is entries 1…count. Entry 0 isn't used by mission ships (0x10000 in most slots, *junk* in a few); in slot 0, Special › Radio for help (`radio_for_help`, 0x128B6) puts a point 1,800 units up and left of the sub there and sends the tender to it at double speed | confirmed (code + data) |
| +118 | s32 × 21 | **Y waypoints** (`waypoint_y`), parallel to X; entry 0 is 0 in most slots | confirmed (code + data) |
| +202 | s32 | **Current X** (`x`), set from waypoint 1 at start | confirmed (code) |
| +206 | s32 | **Current Y** (`y`) | confirmed (code) |
| +210 | 8 bytes | Not used (no field in the Ghidra structure) | |
| +218 | s32 | **Course** (`course`) in hundredths of a degree, 0–35,999: course to waypoint 2 (`course_to`, 0x6A4C) × 100 at start, then turned towards the target each move | confirmed (code) |
| +222, +224 | s16 | Current X ÷ 10, Y ÷ 10 (`x10`, `y10`), the units the distance checks use | confirmed (code) |
| +226, +228 | s16 | **Radar echo** position on the scope (`echo_x`, `echo_y`) | confirmed (code) |
| +230 | s16 | **Echo timer** (`echo_timer`): 110 when the sweep paints the ship, counts down; cleared at start | confirmed (code) |
| +232 | u8 | **Class** (`ship_class`, `ShipClass`): 0 `PT_BOAT`, 1 `DESTROYER`, 2 `FREIGHTER`, 3 `TROOP_CARRIER`, 4 `TANKER`, 5 `SUB_TENDER`. Only slot 0 of the game state, which the game fills itself, is a tender | confirmed (code + data) |
| +233 | u8 | **Armed** flag (`armed`, `ShipArmament`), set by `ship_init`: `SHIP_ARMED` (1) for PT boats and destroyers, `SHIP_UNARMED` (0) for freighters, troop carriers and tankers. `init_tender` doesn't set it (0 in every save). **Nothing in the program reads it**: which ships attack depends on the Aggressive setting in Ship Settings | confirmed (code) |
| +234 | u32 | **SHIPLIST index** of the ship's name (`name_index`, `ShipName`), filled in at start | confirmed (code + saves) |
| +238 | s32 | **Speed** (`speed`): PT 30, Destroyer 35, merchants 20 (the tender 0). Used, plus the level, by ships hunting or fleeing a detected sub; otherwise ships move at Cruise Speed. `ship_move` adds 8 on entry and takes it off again on exit | confirmed (code) |

Coordinates run from 0 to 250,000 in X and 0 to 200,000 in Y (5 × 4 quadrants of 50,000; the route points in `M` reach 248,157 and 199,071). The movement code divides them by 10 before working out the course.

The classes match the orders. For example, mission 16 ("…sinking of supply tankers") has three Tanker slots, mission 17 ("…troop transport") has six Troop Carriers, and mission 9 ("…PT boats") has only PT boats. Unused slots are filled with `FF` or *junk*.

Output: `decoded/missions.csv` (header fields, ship classes, orders) and `extracted/missions.txt`.

`tools/gato_mission.py` exports one mission as JSON (orders, header fields, and each ship's class and route) and writes an edited JSON back into a copy of `M`. Only the bytes the JSON describes change: re-importing all 20 unchanged exports reproduces `M` exactly. A ship added beyond the old count starts from a copy of ship 1's slot. Names, speed, the armed flag and hit points are not taken from the file, because the game fills them in when the mission starts.

---

## SHIPS.GEP, C1.GEX, C2.GEX: vector graphics

These are headerless **GEM VDI metafile** record streams, stored **little-endian** (probably carried over from a PC version); the loaders byte-swap each 16-bit word after reading (`swap_word_bytes`). Each record is:

| Word | Field |
|---|---|
| 0 | VDI opcode |
| 1 | Number of points (`ptsin` pairs) |
| 2 | Number of integers (`intin`) |
| 3 | Sub-opcode / tag: 1, 99 or 100. For opcode 11 (GDP) it is the GDP function, 1 = `v_bar`. `draw_metafile` (0xE6C) skips every record tagged 100 (the attribute preamble of `C1.GEX`/`C2.GEX`). 1 versus 99 on other opcodes makes no difference |
| … | `ptsin` as signed x,y pairs, then `intin` |

A word of `0xFFFF` ends a picture. In `SHIPS.GEP` each picture ends with two of them (`FF FF FF FF`, which is what `unpack_picture` splits the file on); `C1.GEX` and `C2.GEX` end with one.

Opcodes used:

- **Drawing:** 6 `v_pline`, 9 `v_fillarea`, 11 GDP (bar)
- **Attributes:** 15–25 line, marker and fill style, colour and width; 32 `vswr_mode`; 39 `vst_alignment`; 104 `vsf_perimeter`; 106–108 text effects and line ends
- **Text:** 13 `vst_rotation`

13, 18–20 and 39 occur only in the skipped tag-100 records of `C1.GEX`/`C2.GEX`.

Coordinates are in a virtual space of about 0–12,800 by 0–3,600, with y pointing down. On loading, `metafile_bounds` (0x1E50) scales the points in place (x ÷ 20, y ÷ 40) and works out the frame; `draw_metafile` then scales the picture into the target rectangle.

| File | Pictures | Content |
|---|---:|---|
| `SHIPS.GEP` | 66 | 0–41: ship views for the periscope, 7 per class. 42–53: 12 island skylines (wide, low profiles). 54–65: the same 12 islands seen from above, for the quadrant chart. See below |
| `C1.GEX` | 1 | Cracked glass over a damaged dial (`pic_cracked_gauge`), 85 records |
| `C2.GEX` | 1 | Crack across the periscope view when the sub is lost (`pic_cracked_view`), 180 records |

`load_ship_and_island_pictures` (0xE1CA) reads `ships.gep` in one go (up to 56,050 bytes); `load_gex_picture` (0x18A4) reads `c1.gex` and `c2.gex` (up to 10,000 bytes each).

Output: one SVG per picture in `decoded/shapes/`, numbered like the pictures here: `SHIPS_GEP_00.svg` … `SHIPS_GEP_65.svg`, `C1_GEX_00.svg`, `C2_GEX_00.svg`.

**How the game uses SHIPS.GEP** *(load_ship_and_island_pictures, generate_mirrored_ship_views)*. The pictures go into two tables:
- `view_pictures[84]`: what the periscope draws, indexed by a `ViewPicture`.
- `chart_pictures[18]`: the islands seen from above, for the quadrant chart.

The details:
- **Ships:** the periscope shows `view_pictures[class × 12 + aspect]`. The aspect is the ship's course relative to the line of sight in 30° steps, 0 = heading away, 6 = coming towards you. Classes are 0 PT boat, 1 destroyer, 2 freighter, 3 troop carrier, 4 tanker, 5 subtender.
  - The file holds 7 views per class: aspect 0, then 6–11 (180°–330°).
  - The game builds aspects 1–5 by mirroring aspects 11–7.
  - The destroyer is the exception: its pictures #7–13 are aspects 0, 3, 6, 7, 8, 10 and 11, and the rest are mirrored.
- **Islands:** the 12 islands lie in quadrants 2, 4, 5, 6, 9, 10, 11, 13, 14, 16, 18 and 19, in that order (`island_rects` and `island_quadrants` use the same order). Pictures 42–53 are their skylines, which go to `view_pictures[72..83]`; the periscope lists an island as 72 + its number. Pictures 54–65 are the views from above, in 12 of the 18 `chart_pictures` slots.
- **The periscope list** (`view_object[10]`) holds these `ViewPicture` values, named `VIEW_PT_000` … `VIEW_SUB_TENDER_330` and `VIEW_ISLAND_Q2` … `VIEW_ISLAND_Q19`. It has only 10 entries; nothing in the code stops it overflowing if more than 10 ships and islands are in view at once.

`decoded/gallery.html` labels every picture this way.

---

## T.0, 1.1, P.1: screens (NEOchrome + trailer)

Each file is a standard **NEOchrome** image followed by extra data:

- **NEOchrome body (32,128 bytes):**
  - flag (u16)
  - resolution (u16): `T.0` is low (0); `1.1` and `P.1` are medium (1)
  - palette: 16 × u16
  - filename `"        .   "`
  - colour-cycle fields
  - the string `ANvision` at 0x36
  - pixel data at 128
- **Trailer:** a list of chunks, each `[u32 length][payload]`:
  1. **Palette** (length 32): a copy of the 16 colours.
  2. **Palette animation**: u16 frame count (`T.0` 14, `1.1`/`P.1` 2), u16 mode (always 5, meaning unknown), then frames of 40 bytes. Each frame is a u16 delay (20, probably VBLs), 4 × u16 zero, and 15 colours. Every frame of the title screen uses the same 15 colours, rearranged in a different order (not a simple rotation). The result is a colour-cycling shimmer.

The game reads only the palette (32 bytes at offset 4) and the 32,000 pixel bytes at 128; it never reads the trailer. `load_neo_to_screen` (0x2C52) puts `T.0` straight onto the screen; `load_neo` (0x2D04) loads `1.1` (the control room) and `P.1` (the map) into 32 KB buffers as 640 × 200, 2 planes. The colours of `P.1` double as the terrain map: `island_at` (0xA5B8) looks up the pixel at (X ÷ 727 + 22, Y ÷ 1,590), where colour 3 is `TERRAIN_SHOAL`, 0 `TERRAIN_LAND` and 1 or 2 `TERRAIN_WATER`.

`images/` has PNGs of the three screens (low res as is, medium res doubled vertically).

---

## GAME0–GAME5: saved games

3,982 bytes each. `save_game` (0xBDE6) builds the file name by overwriting the 5th character of `"GAME "` with the slot digit. It then writes seven memory blocks back to back, and `load_game` (0xBEEC) reads them in the same order. Both open the file with `FSOpen` (`O_RAW|O_RDWR`, no create or truncate flag), but the C library's `dopen` creates the file when it is missing, so a save to an empty slot makes a new `GAMEn`, and a load from one leaves a 0-byte file and changes nothing (both seen in Hatari; see [BUGS.md](BUGS.md#loading-an-empty-slot-does-nothing-and-leaves-an-empty-file)). `GAME0` is the new-game template: `main` loads it at start-up, and File › New Game and the "sub lost" restart load it again; the save dialog writes slots 1–5.

| File offset | Size | Contents | Status |
|---:|---:|---|---|
| 0x000 | 3,658 | **Game-state structure** (`GameState`), see below | confirmed |
| 0xE4A | 52 | Game status (`GameStatus g_status`, 0x1BAA8), see below | confirmed (code) |
| 0xE7E | 40 | Sub condition (`SubCondition g_condition`, 0x1BA80), see below | confirmed (code) |
| 0xEA6 | 11 | Submarine Settings at 0x1CCC3 (`g_sub_settings`), see below | confirmed (code) |
| 0xEB1 | 17 | Ship Settings (`ShipSettings g_ship_settings`, 0x1BB04), see below | confirmed (code) |
| 0xEC2 | 178 | **Name-used table** (`g_name_used`, 0x1CD30): 89 × s16, one per SHIPLIST record: 0 free, −1 in use in the current mission, otherwise the **date the ship was sunk** (`g_date`, the MM/DD typed in at the start, stored as the number MMDD), which the Captain's Log prints as MM-DD-1943, wrongly for January to September (see [BUGS.md](BUGS.md#the-captains-log-prints-dates-from-january-to-september-wrongly)). The −1 entries go back to 0 when the next mission starts (`release_names`, 0x1277C). Once 80 entries hold dates, no new mission can start ("You sunk the entire enemy fleet") | confirmed (code) |
| 0xF74 | 26 | Mission progress (`MissionProgress g_progress`, 0x1BADC), see below | confirmed (code) |

Total 3,982 bytes, which matches the file size exactly. A field at memory address *G* in one of these blocks is saved at file offset (block's file offset) + (*G* − block start). The program reads and writes each block as one struct, so the field names below are those structs' members.

### Game-state structure (3,658 bytes)

The submarine fields come from the Executive Officer's report (`xo_report`, 0x11610), which decides each message by testing these fields, and from the routines named below.

Most routines are not passed the start of this structure but a pointer to its offset **0xF2** (`GameState.sub`, the `Sub` record), so their offsets are 0xF2 lower than the file offsets below. For example, the depth is `+690` in the code and 0x3A4 in the file.

| Offset | Size | Contents | Status |
|---:|---:|---|---|
| 0x0F2 | u8 | **Mines carried** (`mines`): set by the loadout dialog (0xA366) to 0, 2, 4, 6, 8 or 10; 10 in every save | confirmed (code + saves) |
| 0x0F3 | u8 | Next mine slot (`next_mine_slot`), counting 1–10 and wrapping | confirmed (code) |
| 0x13C + 12 × *n* | 12 × 10 | **Laid mines** (`laid_mines[n]`, `MineSlot`), *n* = 1–10: s32 timer (7,200 when laid; counts down, the mine is live at 0 or less, and −32,000 once counted for a Mine mission), s32 X ÷ 10, s32 Y ÷ 10. *Junk* in the shipped saves, which never laid a mine | confirmed (code) |
| 0x1D0 | u8 | **Stern doors** (`tube_panel.stern_open`, `TubeDoors`): `DOORS_CLOSED` 0, `DOORS_OPEN` 1. Tubes 7–10 fire only when open | confirmed (code) |
| 0x1D1 | u8 | **Bow doors** (`tube_panel.bow_open`), the same for tubes 1–6 | confirmed (code) |
| 0x1D2 | s32 | **Torpedoes remaining** (`tube_panel.torpedoes`): the loadout dialog sets 24, 23, 22, 21, 20 or 19, paired with 0–10 mines. 19 in every save. `launch_torpedo` (0x465A) takes one per shot | confirmed (code + saves) |
| 0x1D6 | 11 × 38 | **Torpedo tubes / torpedoes in flight** (`tube_panel.tubes`, `TubeSlot`), indexed by tube number (1–6 bow, 7–10 stern; entry 0 unused). Per entry: +0 `active` (`TubeActive`: `TUBE_IDLE` 0, `TUBE_FIRED` 1 while the torpedo runs or the mine is laid), +1 `is_mine` (`TubeLoad`: `LOAD_TORPEDO` 0, `LOAD_MINE` 1), +2/+4 position ÷ 10, +10 heading × 100 (the sub's heading, plus 180° for stern tubes), +14 `run_time`, counted down by the elapsed time each tick: the torpedo's remaining run (torpedo speed setting × 1,350), or how long a tube stays busy after laying a mine (3,000). The tube can fire again once it is below 1, +18/+22 position. +6–9 and +26–37 are not used | confirmed (code) |
| 0x3A4 | s32 | **Depth** (`depth.value`) in hundredths of a foot. 0 = surfaced. Radar works shallower than 4,600, the periscope view to 5,100, rescues need less than 1,500. "Extreme pressure on hull" from 30,000, and above 30,000 the pressure strain builds | confirmed (code + saves) |
| 0x3CA | s32 | **Current speed** (`speed.value`, sub record +0x2D8), signed: negative when backing. Moves towards throttle × 495, less 50% on electric drive, 10% with the torpedo doors open at the moving end and 5% for a raised periscope (`sub_speed`, 0x3766). 1,980 in two saves | confirmed (code + saves) |
| 0x3F0 | s32 | **Heading × 100** (`heading.value`, hundredths of a degree): 0 at start; 22,168 and 35,187 in the saves. It is subtracted from a ship's course (+218) in the attack calculation | confirmed (code + saves) |
| 0x40E | u8 | **Periscope** (`periscope.up`, `PeriscopeState`): `PERISCOPE_DOWN` 0, `PERISCOPE_UP` 1 (1 in every save). The view works only at depth 5,100 or less with the periscope (system 0) intact. Raised between depths 2,000 and 5,000 it makes the sub easier to spot. Damage to system 0 lowers it | confirmed (code + saves) |
| 0x40F | s8 | **View direction** (`periscope.direction`, `PeriscopeDirection`) in quarter turns from the bow: `LOOK_AHEAD` 0, `LOOK_STARBOARD` 1, `LOOK_ASTERN` 2, `LOOK_PORT` 3. The attack, hit and periscope code all compute heading + 90° × this byte. 0 at start, 2 in two saves | confirmed (code + saves) |
| 0x410 | s8 | **Throttle setting** (`throttle.setting`, +0x31E), from the speed buttons and keys; negative for reverse. 0x411 is the value last drawn (`throttle.shown`) | confirmed (code) |
| 0x412 | s8 | **Dive planes** (`helm.dive_planes`, `DivePlanes`, +0x320): `PLANES_UP` −1, `PLANES_CENTRE` 0, `PLANES_DOWN` 1 | confirmed (code) |
| 0x413 | s8 | **Rudder** (`helm.rudder`, `Rudder`, +0x321): `RUDDER_LEFT` −1, `RUDDER_CENTRE` 0, `RUDDER_RIGHT` 1 (1 in two saves) | confirmed (code + saves) |
| 0x41C | s32 | Radar sweep angle in degrees (`radar_angle`): advanced by the frames elapsed each tick, mod 360 *(radar_update)* | confirmed (code) |
| 0x420 | s32 | Angle the sweep line was last drawn at (`radar_drawn_angle`); `update_ship_radar_echo` echoes a ship whose bearing lies between the two | confirmed (code) |
| 0x424 | u8 | **Radar on** (`radar_on`, `RadarPower`): `RADAR_ON` 1 shallower than 4,600 (46 ft), `RADAR_OFF` 0 deeper | confirmed (code) |
| 0x426 | s32 | **Battery charge** (`battery.value`): 1,000,000 when full; "Battery dead" at 0 or less. Drained on electric drive according to the Battery setting and the throttle; recharged by the diesels | confirmed (code) |
| 0x42E | s32 | Battery low-warning level (`battery.low_level`), 50,000 | confirmed |
| 0x446 | s32 | **Fuel** (`fuel.value`): 400,000 when full; "Fuel empty" at 0 or less. Drained according to the Fuel setting, and also while a fuel leak (system 9) lasts | confirmed (code) |
| 0x44E | s32 | Fuel low-warning level (`fuel.low_level`), 50,000 | confirmed |
| 0x466 | s32 | **Oxygen** (`oxygen.value`): about 100,000 when full (100,160 in every save); "O2 low" at 10,000 or less. Used up deeper than 2,100 and refilled shallower; below 0 the crew dies | confirmed (code) |
| 0x476 | s32 | **Sub X** (`x`) in map units: 91,500 at start | confirmed (code + saves) |
| 0x47A | s32 | **Sub Y** (`y`): 114,000 at start. Map units are scaled to the screen map as X ÷ 727 + 22 and Y ÷ 1,590 | confirmed |
| 0x482 | s16 | Sub X ÷ 10 (`x10`), the units the course and distance code works in | confirmed |
| 0x484 | s16 | Sub Y ÷ 10 (`y10`) | confirmed |
| 0x4A6 | u8 | **Propulsion** (`power.mode`, `Propulsion`): `PROP_ELECTRIC` 0, `PROP_OFF` 1, `PROP_DIESEL` 2. Diesels need depth below Diesel Depth × 1,000 + 100, fuel, and an intact engine room (system 11). Diving deeper than Diesel Depth × 1,000 switches the diesels off (`sub_depth`, 0x3F80); an empty battery or fuel tank stops the drive that uses it, and damage to the battery or engine room stops electric drive or the diesels | confirmed (code + saves) |
| 0x4A9 | u8 | `power_flash.count`, 1 while the "Charge" box beside the battery figure is inverted (red) because the diesels are charging the battery. The XO report says "Battery charging" while it is non-zero. 0 in every save | confirmed (code) |
| 0x4BC | 264 | Current **mission header** (`mission`), same layout as in `M` | confirmed |
| 0x5C8 | 242 | Ship slot 0 (`ships[0]`): the **sub tender** (class 5), set up by `init_tender` (0xDB98) with a fixed 7-point route, not loaded from `M`. Its hit points (+31, file 0x5E7) drop to 0 if an enemy gets within 200 of it | confirmed (code) |
| 0x6BA | 8 × 242 | **Enemy ship slots** 1–8 (`ships[1..8]`), same layout as in `M`, with names assigned | confirmed |

The ship slots end exactly at 0xE4A, the end of the state; the "unknown" 8 bytes at 0xE42 listed in earlier versions of this file are slot 8's name index and speed.

What remains has no meaning to the game. That is state 0x000–0x0F1, the unused `laid_mines[0]`, and the gaps in the sub record: +0x02–0x49, +0xCE–0xDD, +0x286–0x2A1, +0x322–0x329, +0x333, +0x38C–0x38F and +0x4D2–0x4D5 (state 0x0F4–0x13B, 0x1C0–0x1CF, 0x378–0x393, 0x414–0x41B, 0x425, 0x47E–0x481 and 0x5C4–0x5C7). The Ghidra structures have no fields there, and they are identical in all six saves. Some hold values that look like memory addresses (0x00079056, 0x00409E8C, …). The game state is a local variable in `main` and is filled from `GAME0`, so these are most likely stale memory from the machine `GAME0` was made on.

#### Records inside the sub record

Several of the fields above belong to small records that the drawing and simulation code passes around. Offsets are from the sub record (game state + 0xF2). The struct names are those used in the Ghidra project ([`tools/ghidra_types.py`](tools/ghidra_types.py)).

| Sub +offset | State | Record | Layout |
|---:|---:|---|---|
| 0x0DE | 0x1D0 | `TubePanel` | stern doors open, bow doors open, s32 torpedoes, `TubeSlot[11]` |
| 0x2A2, 0x2C8, 0x2EE | 0x394, 0x3BA, 0x3E0 | `Dial` × 3: depth, speed, heading | needle value, shown value, max, needle length, **value** (+0x10), needle y/x, text y/x, text Rect. The depth, speed and heading listed above are these value fields |
| 0x314 | 0x406 | `Periscope` | button Rect, up (+8, `PeriscopeState`), direction (+9, `PeriscopeDirection`) |
| 0x31E | 0x410 | `Throttle` | setting, shown |
| 0x320 | 0x412 | `Helm` | dive planes (`DivePlanes`), rudder (`Rudder`) |
| 0x32A–0x332 | 0x41C–0x424 | radar | s32 sweep angle, s32 angle last drawn, u8 on (`RadarPower`; works above 46 ft) |
| 0x334, 0x354 | 0x426, 0x446 | `LevelGauge` × 2: battery, fuel | **value**, shown value, low level, bar Rect, lamp Rect, text y/x |
| 0x374 | 0x466 | `OxygenGauge` | **value**, shown value, lamp Rect |
| 0x394 | 0x486 | `PowerPanel` | 3 button Rects, then the propulsion mode at +0x20 (state 0x4A6) |
| 0x3B6, 0x3C0 | 0x4A8, 0x4B2 | `Flash` × 2 | `power_flash`, `damage_flash`: `FlashKind` kind (`FLASH_OFF` 1, `FLASH_ON` 2, the request to `flash_button`), u8 count (1 while inverted), Rect: a panel box inverted in red: the "Charge" box while the diesels charge the battery, the "Damage" box while a damage lamp is lit. Both are kind 1, count 0 in every save |

Each ship slot also has a radar echo position (+0xE2, +0xE4) and an echo timer (+0xE6). The byte at +0x21 is the waypoint the ship returns to when it reaches the end of its route.

### Settings blocks

| Memory | File | Size | Contents | Status |
|---|---:|---:|---|---|
| 0x1CCC3 | 0xEA6 | 11 × u8 | **Submarine Settings** (`SubSettings`), 1 = Slow/Weak/10, 2 = Medium/Normal/20, 3 = Fast/Strong/30; all 2 by default. The mapping comes from the dialog handler's jump table (0x9D58 in `sub_settings_dialog`, 0x9B54), which works through the dialog (tree 10): **C3 Acceleration, C4 Turn Rate, C5 Dive Rate, C6 Battery, C7 Fuel, C8 Oxygen, CA Diesel Depth, CC Hull Strength**. **C9 is torpedo speed** (`torpedo_speed`, file 0xEAC; × 1,350 at launch, 0x4740); no dialog sets it, so it stays 2. CB and CD (`unused_cb`, `unused_cd`) are never read. **Bug:** for Turn Rate, "Medium" stores 3 and "Fast" stores 2 | confirmed (code) |
| 0x1BB04 | 0xEB1 | 17 × u8 | **Ship Settings** (dialog tree 11, `ship_settings_dialog` 0x9F52, handler jump table at 0xA1A6), see below | confirmed (code) |

#### Ship Settings (`ShipSettings g_ship_settings`; file 0xEB1, memory 0x1BB04–0x1BB14)

Dialog rows run PT Boat, Destroyer, Freighter, Troop, Tanker from the top, the same order as the class byte, and the game reads each per-class table as *table + class*. The defaults are the values in `GAME0`.

| Memory | File | Contents | Default |
|---|---:|---|---|
| 0x1BB04 | 0xEB1 | **Turn Rate** for all ships (`g_ship_settings.turn_rate`): Slow 1, Medium 2, Fast 3. Only the dialog writes it and only save/load touch it otherwise: **nothing reads it**. Ships actually turn at a rate set by Cruise Speed (`ship_move`) | 2 |
| 0x1BB05 | 0xEB2 | **Cruise Speed** for all ships (`g_ship_settings.cruise_speed`): 8, 10 or 24. Ships move at this speed (plus the level) while the sub is undetected, and every ship (the tender always) unless it is hunting or fleeing (`ship_move`, 0x603E); the sonar report (0x11AAC) shows it. `ship_move` adds 3 on entry and takes it off on exit | 8 |
| 0x1BB06–0x1BB0A | 0xEB3 | **Battle Speed** per class (`g_ship_settings.battle_speed`): Slow 8, Medium 15, Fast 30. Only the sonar report reads it, as the speed of the nearest contact once the sub is detected; the ships themselves then move at their slot speed (+238). **Bug:** the Tanker row writes the PT Boat byte (0x1BB06), so choosing a tanker battle speed changes the PT boats instead, and the tanker byte 0x1BB0A stays 0 | 15, 15, 15, 15, 0 |
| 0x1BB0B–0x1BB0F | 0xEB8 | **Aggressive** per class (`g_ship_settings.aggressive`): 0xFF on, 0 off. Only an aggressive ship hunts a detected sub (heads for the last known position and drops charges); the others steer away from the sub when within 5,000 (`ship_move`, 0x603E) | on for PT boats and destroyers |
| 0x1BB10–0x1BB14 | 0xEBD | **Hull hardness** per class (`g_ship_settings.hull_hardness`), not in the dialog: damage per hit scales with (7 − value) (`resolve_ship_contacts`, 0x6CF0) | 2, 2, 2, 2, 0 |

### Game status (`GameStatus g_status`; file 0xE4A, memory 0x1BAA8–0x1BADB)

| Memory | File | Size | Contents | Status |
|---|---:|---:|---|---|
| 0x1BAA8 | 0xE4A | s32 | Cooldown for the "spotted" alarm sound (`g_status.alarm_cooldown`), 240 ticks | confirmed (code) |
| 0x1BAAC | 0xE4E | s32 | **Detection level** (`g_status.detection`): above 9,000 "We've been detected", above 0 "We might have lost them". Set to 18,000 whenever a ship spots the sub, or an enemy comes within 2,000 of the tender; counts down one per VBL tick. Below 14,400 the locked menus come back | confirmed (code) |
| 0x1BAB0 | 0xE52 | s32 | Cooldown between attack attempts (`g_status.attack_cooldown`), 60 ticks | confirmed (code) |
| 0x1BAB4, 0x1BAB8 | 0xE56 | 2 × s32 | **Last known sub position** (`g_status.last_known_x`, `g_status.last_known_y`, ÷ 10), where hunting ships head and drop charges | confirmed (code) |
| 0x1BABC | 0xE5E | s32 | Last known sub depth (`g_status.last_known_depth`) | confirmed (code) |
| 0x1BAC0 | 0xE62 | s32 | `g_status.horizon_y`: the horizon line in the periscope view, 0–50, from the depth (45 in every save) | confirmed (code) |
| 0x1BAC4 | 0xE66 | u8 | **Rapid Sub** (`g_status.rapid_sub`, `RapidSub`), Special menu item 1; switched off when the sub is spotted | confirmed (code) |
| 0x1BAC5 | 0xE67 | u8 | **Sound** (`g_status.sound_on`, `SoundSetting`), Settings menu; also decides whether radio messages are sent in Morse. 0xFF in every save | confirmed (code) |
| 0x1BAC6 | 0xE68 | u8 | **Day or night** (`g_status.daytime`, `Daytime`: `NIGHT_TIME` 0, `DAY_TIME` non-zero), Settings menu. At night ships spot the sub at half the score. 0xFF in every save | confirmed (code) |
| 0x1BAC7 | 0xE69 | u8 | **Game suspended** (`g_status.suspended`, `GameRunState`: `GAME_RUNNING` 0, `GAME_SUSPENDED` 1), Game menu. The mission clock stops while suspended | confirmed (code) |
| 0x1BAC8 | 0xE6A | u8 | **Menu lock** (`g_status.menus_enabled`, `MenuLock`: `MENUS_DISABLED` 0, `MENUS_ENABLED` non-zero). Cleared when a ship spots the sub, which greys out the Settings, Rapid Sub and mission menu items; set again once detection falls below 14,400. 0xFF in four saves, 0 in `GAME3`/`GAME4` | confirmed (code) |
| 0x1BAC9 | 0xE6B | u8 | **Time scale** (`g_status.time_scale`): 1, or 10 with Rapid Sub (the menu item toggles it as 11 − value); multiplies the simulation time step. Reset to 1 when the sub is spotted | confirmed (code) |
| 0x1BACA | 0xE6C | s8 | **Level** (`g_status.level`, `GameLevel`) 0–9, from the Select Level dialog (`level_dialog`, 0x8C5C). Added to enemy speed, widens the enemy gun range, makes torpedo hits weaker and the sub easier to spot | confirmed (code) |
| 0x1BACB | 0xE6D | u8 | **Tender visit** (`g_status.tender_visit`, `TenderVisit`): `TENDER_RESUPPLIED` 1 after a resupply at the sub tender (within 1,000, shallower than 2,001, on a similar course); `TENDER_AWAY` 0 once the sub is 1,000 or more away, so it resupplies once per visit | confirmed (code) |
| 0x1BACC | 0xE6E | u8 | **Aground** (`g_status.aground`): 1 while the sub is over a shoal or land; speed is quartered and the planes can't be set to dive | confirmed (code) |
| 0x1BACD | 0xE6F | u8 | **Sub status** (`g_status.sub_afloat`, `SubStatus`): `SUB_AFLOAT` 3, `SUB_LOST` 0. Set to lost by a collision, hull damage above 50, one of its own mines, running onto land or running out of oxygen; the main loop then offers a new game | confirmed (code) |
| 0x1BACE–0x1BADB | 0xE70 | 14 × u8 | **Damaged systems** (`g_status.damaged_systems`, indexed by `DamageSystem`), one flag each, set by `damage_subsystem` (0x5946); see the table below | confirmed (code) |

#### Damaged systems

The numbers come from where the damage-panel routine (`draw_damage_panel`, 0x5B0E) draws each mark. Its boxes line up with the compartment list on the control-room screen (`1.1`), which reads Control Room, Periscope, Fuel Tank, Dive Planes, Forward Torpedo on the left and Engine Room, Radar, Battery, Rudder, Aft Torpedo on the right. Each newly damaged system *n* adds *n* + 1 to the hull damage.

| # | Memory | System (`DamageSystem`) | Side effect when damaged |
|---:|---|---|---|
| 0 | 0x1BACE | Periscope (`SYS_PERISCOPE`) | Periscope lowered and the view blanked |
| 1 | 0x1BACF | Control room (`SYS_CONTROL_ROOM`) | |
| 2 | 0x1BAD0 | Radar (`SYS_RADAR`) | Radar and sonar report dead |
| 3 | 0x1BAD1 | Speed gauge, control room (`SYS_SPEED_GAUGE`) | Gauge crossed out |
| 4 | 0x1BAD2 | Depth gauge, control room (`SYS_DEPTH_GAUGE`) | Gauge crossed out |
| 5 | 0x1BAD3 | Heading gauge, control room (`SYS_HEADING_GAUGE`) | Gauge crossed out |
| 6 | 0x1BAD4 | Aft torpedo room (`SYS_AFT_TORPEDO`) | Stern tubes closed and can't be opened |
| 7 | 0x1BAD5 | Forward torpedo room (`SYS_FORWARD_TORPEDO`) | Bow tubes closed and can't be opened |
| 8 | 0x1BAD6 | Radio, drawn in the control-room area (`SYS_RADIO`) | Special › Radio for help greyed out |
| 9 | 0x1BAD7 | Fuel tank (`SYS_FUEL_TANK`) | Fuel leaks |
| 10 | 0x1BAD8 | Battery (`SYS_BATTERY`) | Electric drive stops and can't be selected; no charging |
| 11 | 0x1BAD9 | Engine room (`SYS_ENGINE_ROOM`) | Diesels stop and can't be restarted |
| 12 | 0x1BADA | Rudder (`SYS_RUDDER`) | Rudder stuck where it is |
| 13 | 0x1BADB | Dive planes (`SYS_DIVE_PLANES`) | Planes stuck where they are |

### Sub condition (`SubCondition g_condition`; file 0xE7E, memory 0x1BA80–0x1BAA7)

| Memory | File | Size | Contents | Status |
|---|---:|---:|---|---|
| 0x1BA80 | 0xE7E | s32 | **Hull damage** (`g_condition.hull_damage`): 1–19 "lightly damaged", 20–29 "moderately", 30–39 "heavily", 40 and up "extreme damage". Each newly damaged system *n* adds *n* + 1; above 50 the sub is lost. Reset to 0 on a restart after the sub is lost | confirmed (code) |
| 0x1BA84 | 0xE82 | s32 | **Pressure strain** (`g_condition.pressure_strain`): grows while deeper than 30,000 until it reaches Hull Strength × 180, then a random system is damaged | confirmed (code) |
| 0x1BA88 | 0xE86 | s32 | Number of laid-mine slots in use (`g_condition.mine_slots_used`, 1–10): raised as mines are laid, lowered when a mine goes off (`remove_mine`) | confirmed (code) |
| 0x1BA8C–0x1BAA7 | 0xE8A | 28 bytes | Nothing references them; 0 in every save | confirmed (code + saves) |

### Mission progress (`MissionProgress g_progress`; file 0xF74, memory 0x1BADC–0x1BAF5)

| Memory | File | Size | Contents | Status |
|---|---:|---:|---|---|
| 0x1BADC | 0xF74 | s32 | **Mission clock** (`g_progress.mission_clock`) in VBL ticks (`_vbclock`), compared with hours × 3,600, so a mission "hour" is 3,600 ticks (about a minute). It runs only for missions with a time limit, while not accomplished and not suspended; Rapid Sub doesn't speed it up. Reset when a mission starts | confirmed (code) |
| 0x1BAE0 | 0xF78 | s32 | Destroy missions completed (`g_progress.destroy_done`), shown by Growler's Flag (0x10D0E) | confirmed (code) |
| 0x1BAE4 | 0xF7C | s32 | Rescue missions completed (`g_progress.rescue_done`) | confirmed (code) |
| 0x1BAE8 | 0xF80 | s32 | Mine missions completed (`g_progress.mine_done`) | confirmed (code) |
| 0x1BAEC | 0xF84 | s32 | **Mission progress** (`g_progress.mission_count`): mines that went live in the target quadrant, or ships sunk, compared with the header's `required`. Reset when a mission starts | confirmed (code) |
| 0x1BAF0 | 0xF88 | s32 | **Tender alert** (`g_progress.tender_alert`): 1 while an enemy is within 2,000 of the sub tender (the detection then refers to the tender); the XO report then suppresses the detection messages. Cleared when the sub itself is spotted or the tender sinks | confirmed (code) |
| 0x1BAF4 | 0xF8C | u8 | **Objective met** (`g_progress.task_done`, `TaskState`: `TASK_IN_PROGRESS` 0, `TASK_DONE` 1): set by the Mine, Rescue and Destroy success checks ("Return to allied area"); `mission_complete` follows once the sub reaches quadrant 1, 2, 6 or 7. Cleared when a mission starts | confirmed (code) |
| 0x1BAF5 | 0xF8D | u8 | Not referenced | |

Slots in this copy of the disk:

| Slot | Contents |
|---|---|
| `GAME0` | New-game template: no orders, name table cleared, all settings at their defaults |
| `GAME1`, `GAME2` | Empty: no orders, name table cleared |
| `GAME3` | Mission 2 (rescue, quadrant 10), 6 PT boats |
| `GAME4` | Mission 4 (the *Indianapolis* orders, which ask for a rescue, but a Destroy mission), 4 PT boats + 2 destroyers |
| `GAME5` | Mission 8 (*Nerka*), 8 ships including the tanker *Genyo Maru* |

`gato_dump.py` prints a summary of each slot.

---

## Other files

| File | Format |
|---|---|
| `GATORSC.RSC` | Standard GEM resource file: menus, dialogs, settings. Loaded with `rsrc_load` (`load_resource_file`, 0x21E0) |
| `H` | Plain ASCII text with CR LF line endings: Gato-class history (Special menu, `show_history`). The game reads the first 3,786 bytes, one less than the file |
| `DESKTOP.INF` | Standard GEM desktop settings |
| `GATO.PRG` | GEMDOS executable, see [ANALYSIS.md](ANALYSIS.md) |
