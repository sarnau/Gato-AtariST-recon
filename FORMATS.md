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
- **unknown**: not decoded.

---

## SHIPLIST: enemy ship roster

3,382 bytes, **89 records of 38 bytes**. The file was written straight from memory and stops 6 bytes short of the last record (its pointer and type bytes are missing).

| Offset | Size | Field | Status |
|---:|---:|---|---|
| +0 | u32 | Tonnage | confirmed (PT boats 15–20 t, destroyers 820–2,701 t, merchants 2,746–10,090 t) |
| +4 | u16 | 0 | |
| +6 | char[12] | Name, NUL-terminated | confirmed |
| +18 | u32 | Pointer, *junk*. Names of 12 or more characters overwrite it (`Fujikawa Maru` → `...Mar` + `u\0`) | confirmed |
| +22 | u32 ×2 | 0 | |
| +30 | u32 | Pointer, *junk* | |
| +34 | u16 | 0x0007 | |
| +36 | u8 | **Ship type** | confirmed |
| +37 | u8 | 0x08 | unknown |

The 12-byte name field is too short for the longer names. In memory the overflow spills into the next field, and the game only ever shows the first 12 characters.

Type codes, in file order:

| Code | Records | Meaning |
|---:|---|---|
| 6 | 0–24 (25 × *Maru*) | **Freighter** |
| 5 | 25–34 (10 × *Maru*) | **Tanker** |
| 4 | 35–44 | **Troop Carrier** |
| 2 | 45–64 (`T14 #538` …) | **PT Boat** |
| 3 | 65–88 (`Akigumo` …) | **Destroyer** |

The game itself doesn't read this byte. It names ships by **index range**: the routine at 0x127B4 in `GATO.PRG` maps 0–24 to Freighter, 25–34 to Tanker, 35–44 to Troop Carrier, 45–64 to PT Boat and 65–88 to Destroyer. The type bytes agree with those ranges.

When a mission starts, the routine at 0x126D4 picks the first unused name in the class's range and marks it in an 89-word "name used" table (saved in GAMEn, below). Every mission therefore starts with the same names: `T14 #538`, `Akigumo`, `Genyo Maru`, and so on.

Output: `decoded/ships.csv`.

---

## M: missions

44,000 bytes, **20 records of 2,200 bytes**. The loader at 0x12650 in `GATO.PRG` opens `M` and seeks to (n−1) × 2200. It reads **264 bytes** into the mission header, then **1,936 bytes** into 8 ship slots of 242 bytes. The header goes to offset 0x4BC of the game-state structure and the slots to 0x6BA (slots 1–8). Another routine, at 0x125E6, reads only the header, which is enough to show the orders.

### Mission header (264 bytes)

| Offset | Size | Field | Status |
|---:|---:|---|---|
| 0x000 | ≤ 0x100 | Orders text, NUL-terminated ASCII, longest is 205 characters. Bytes after the NUL are *junk* | confirmed |
| 0x100 | u8 | **Number required**: mines to lay (Mine) or ships to sink (Destroy). Destroy also succeeds once every ship (0x106) is sunk. Rescue missions mostly have 1 | confirmed (code 0x4470, 0xCEF0) |
| 0x101 | u8 | **Accomplished** flag: 0 in the file, set to 1 when the objective is met | confirmed (code) |
| 0x102 | u8 | **Category**: 1 Destroy, 2 Rescue, 3 Mine. Decides which success check runs | confirmed (code + orders) |
| 0x104 | u8 | **Target quadrant**. Rescue missions succeed when the sub is in this quadrant. It matches the orders in 7 missions; the others hold 19 | confirmed for Rescue |
| 0x105 | u8 | **Time limit in hours**, but only when 15 or more (30, 45, 60, 75). Values 1–3 mean **no time limit**: the clock isn't checked for those missions | confirmed (code) |
| 0x106 | u8 | **Number of enemy ships** (5–8), the number of slots in use | confirmed (code) |
| 0x107 | u8 | 0 | |

### Ship slot (242 bytes, 8 per mission)

Offsets come from the ship-init routine (0x5F10), the movement routine (0x603E) and the naming routine (0x126D4). They were checked against the data in `M` and in the save games.

| Offset | Size | Field | Status |
|---:|---:|---|---|
| +0 | u8 | **Next waypoint index**. Set to 2 at mission start, because the ship starts at waypoint 1 | confirmed (code) |
| +31 | s8 | **Hit points**, set at start: PT 37, Destroyer 45, Freighter 43, Troop Carrier 41, Tanker 39 (182 in the file). Each torpedo hit subtracts its damage; at 0 or less the ship sinks (0x7046) | confirmed (code) |
| +32 | u8 | **Waypoint count**, 10–13 in the shipped missions | confirmed (data) |
| +34 | s32 × 21 | **X waypoints**. Entry 0 is unused (always 0x10000); the route is entries 1…count | confirmed (code + data) |
| +118 | s32 × 21 | **Y waypoints**, parallel to X; entry 0 is 0 | confirmed (code + data) |
| +202 | s32 | Current X, set from waypoint 1 at start | confirmed (code) |
| +206 | s32 | Current Y | confirmed (code) |
| +218 | s32 | Course toward the next waypoint (helper 0x6A4C × 100); probably heading in hundredths of a degree | inferred |
| +230 | s16 | Cleared at start | unknown |
| +222, +224 | s16 | Current X ÷ 10, Y ÷ 10, the units the distance checks use | confirmed (code) |
| +232 | u8 | **Class**: 0 PT Boat, 1 Destroyer, 2 Freighter, 3 Troop Carrier, 4 Tanker, 5 sub tender. Only slot 0 of the game state, which the game fills itself, is a tender | confirmed (code + data) |
| +233 | u8 | **Armed** flag (`ShipArmament`), set by ship_init: 1 for PT boats, destroyers and the subtender, 0 for freighters, troop carriers and tankers. **Nothing in the program reads it**: which ships attack depends on the Aggressive setting in Ship Settings | confirmed (code) |
| +234 | u32 | **SHIPLIST index** of the ship's name, filled in at start | confirmed (save games) |
| +238 | s32 | **Speed**: PT 30, Destroyer 35, merchants 20. The movement routine (0x603E) adds 8 on entry and takes it off again on exit | confirmed (code) |

Coordinates run from 0 to about 0x3C000. The movement code divides them by 10 before working out the course.

The classes match the orders. For example, mission 16 ("…sinking of supply tankers") has three Tanker slots, mission 17 ("…troop transport") has six Troop Carriers, and mission 9 ("…PT boats") has only PT boats. Unused slots are filled with `FF` or *junk*.

Output: `decoded/missions.csv` (header fields, ship classes, orders) and `extracted/missions.txt`.

`tools/gato_mission.py` exports one mission as JSON (orders, header fields, and each ship's class and route) and writes an edited JSON back into a copy of `M`. Only the bytes the JSON describes change: re-importing all 20 unchanged exports reproduces `M` exactly. A ship added beyond the old count starts from a copy of ship 1's slot. Names, speed, the armed flag and hit points are not taken from the file, because the game fills them in when the mission starts.

---

## SHIPS.GEP, C1.GEX, C2.GEX: vector graphics

These are headerless **GEM VDI metafile** record streams, stored **little-endian** (probably carried over from a PC version). Each record is:

| Word | Field |
|---|---|
| 0 | VDI opcode |
| 1 | Number of points (`ptsin` pairs) |
| 2 | Number of integers (`intin`) |
| 3 | Tag: 1, 99 or 100 (meaning unknown) |
| … | `ptsin` as signed x,y pairs, then `intin` |

A word of `0xFFFF` ends a picture. A file can hold several pictures back to back.

Opcodes used:

- **Drawing:** 6 `v_pline`, 9 `v_fillarea`, 11 GDP (bar)
- **Attributes:** 15–25 line, marker and fill style, colour and width; 32 `vswr_mode`; 39 `vst_alignment`; 104 `vsf_perimeter`; 106–108 text effects and line ends
- **Text:** 13 `vst_rotation`

Coordinates are in a ~0–12,800 virtual space, with y pointing down.

| File | Pictures | Content |
|---|---:|---|
| `SHIPS.GEP` | 66 | 0–41: ship views for the periscope, 7 per class. 42–53: 12 island skylines (wide, low profiles). 54–65: the same 12 islands seen from above, for the quadrant chart. See below |
| `C1.GEX` | 1 | Line drawing, 85 records |
| `C2.GEX` | 1 | Wide line drawing, 180 records; looks like waves or a horizon |

Output: one SVG per picture in `decoded/shapes/`.

**How the game uses SHIPS.GEP** *(load_pictures, copy_pictures)*. The pictures go into two tables:
- `view_pictures[84]`: what the periscope draws, indexed by a `ViewObject`.
- `chart_pictures[18]`: the islands seen from above, for the quadrant chart.

The details:
- **Ships:** the periscope shows `view_pictures[class × 12 + aspect]`. The aspect is the ship's course relative to the line of sight in 30° steps, 0 = heading away, 6 = coming towards you. Classes are 0 PT boat, 1 destroyer, 2 freighter, 3 troop carrier, 4 tanker, 5 subtender.
  - The file holds 7 views per class: aspect 0, then 6–11 (180°–330°).
  - The game builds aspects 1–5 by mirroring aspects 11–7.
  - The destroyer is the exception: its pictures #7–13 are aspects 0, 3, 6, 7, 8, 10 and 11, and the rest are mirrored.
- **Islands:** the 12 islands lie in quadrants 2, 4, 5, 6, 9, 10, 11, 13, 14, 16, 18 and 19, in that order (`island_rects` and `island_quadrants` use the same order). Pictures 42–53 are their skylines, which go to `view_pictures[72..83]`; the periscope lists an island as 72 + its number. Pictures 54–65 are the views from above, in 12 of the 18 `chart_pictures` slots.
- **The periscope list** (`view_object[10]`) holds these `ViewObject` values, named `VIEW_PT_000` … `VIEW_SUB_TENDER_330` and `VIEW_ISLAND_Q2` … `VIEW_ISLAND_Q19`. It has only 10 entries; nothing in the code stops it overflowing if more than 10 ships and islands are in view at once.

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

`images/` has PNGs of the three screens (low res as is, medium res doubled vertically).

---

## GAME0–GAME5: saved games

3,982 bytes each. The save routine at 0xBDE6 builds the file name by overwriting the 5th character of `"GAME "` with the slot digit. It then writes seven memory blocks back to back, and the loader at 0xBEEC reads them in the same order:

| File offset | Size | Contents | Status |
|---:|---:|---|---|
| 0x000 | 3,658 | **Game-state structure**, see below | confirmed |
| 0xE4A | 52 | Status globals at 0x1BAA8, see below | partly |
| 0xE7E | 40 | Damage globals at 0x1BA80, see below | partly |
| 0xEA6 | 11 | Submarine Settings at 0x1CCC3, see below | partly |
| 0xEB1 | 17 | Ship Settings at 0x1BB04, see below | partly |
| 0xEC2 | 178 | **Name-used table**: 89 × s16, one per SHIPLIST record: 0 free, −1 in use in the current mission, otherwise the **date the ship was sunk** (the number typed in at the start), which the Captain's Log prints. At the end of a mission −1 entries go back to 0 | confirmed (code) |
| 0xF74 | 26 | Clock globals at 0x1BADC, see below | partly |

Total 3,982 bytes, which matches the file size exactly. A global at memory address *G* in one of these blocks is saved at file offset (block's file offset) + (*G* − block start).

### Game-state structure (3,658 bytes)

The submarine fields come from the Executive Officer's report (0x11610), which decides each message by testing these fields.

Most routines are not passed the start of this structure but a pointer to its offset **0xF2** (the sub record), so their offsets are 0xF2 lower than the file offsets below. For example, the depth is `+690` in the code and 0x3A4 in the file.

| Offset | Size | Contents | Status |
|---:|---:|---|---|
| 0x0F2 | u8 | **Mines carried**: set by the loadout dialog (0xA366) to 0, 2, 4, 6, 8 or 10; 10 in every save | confirmed (code + saves) |
| 0x0F3 | u8 | Next mine slot, counting 1–10 and wrapping | confirmed (code) |
| 0x13C + 12 × *n* | 12 × 10 | **Laid mines**, *n* = 1–10: s32 timer (7,200 when laid), s32 X ÷ 10, s32 Y ÷ 10 | confirmed (code) |
| 0x1D0 | u8 | Stern tubes may fire (tested before tubes 7–10 launch) | confirmed (code) |
| 0x1D1 | u8 | Bow tubes may fire (tubes 1–6) | confirmed (code) |
| 0x1D2 | s32 | **Torpedoes remaining**: the loadout dialog sets 24, 23, 22, 21, 20 or 19, paired with 0–10 mines. 19 in every save. The launch routine (0x465A) takes one per shot | confirmed (code + saves) |
| 0x1D6 | 11 × 38 | **Torpedo tubes / torpedoes in flight**, indexed by tube number (1–6 bow, 7–10 stern). Per entry: +0 active, +1 holds a mine rather than a torpedo, +2/+4 position ÷ 10, +10 heading × 100 (the sub's heading, plus 180° for stern tubes), +14 speed (torpedo speed setting × 1,350; above 0 means in flight), +18/+22 position | confirmed (code) |
| 0x3A4 | s32 | **Depth** in hundredths of a foot. 0 = surfaced. "Extreme pressure on hull" from 30,000; there is also a test against 1,500 | confirmed (code + saves) |
| 0x3F0 | s32 | **Heading × 100** (hundredths of a degree): 0 at start; 22,168 and 35,187 in the saves. It is subtracted from a ship's course (+218) in the attack calculation | confirmed (code + saves) |
| 0x40E | u8 | **Periscope raised**. The view works only at depth 5,100 or less with the periscope (system 0) intact. Raised between depths 2,000 and 5,000 it makes the sub easier to spot. Damage to system 0 lowers it | confirmed (code) |
| 0x40F | s8 | **View direction** in quarter turns from the bow: the attack, hit and periscope code all compute heading + 90° × this byte. 0 at start, 2 (looking astern) in two saves | confirmed (code) |
| 0x3CA | s32 | **Current speed** (sub record +0x2D8), signed: negative when backing. Torpedo doors open at the moving end add 10% drag | confirmed (code) |
| 0x410 | s8 | **Throttle setting** (+0x31E), from the speed buttons and keys; negative for reverse | confirmed (code) |
| 0x412 | s8 | **Dive planes** (+0x320): −1, 0 or +1 | confirmed (code) |
| 0x413 | s8 | **Rudder** (+0x321): −1, 0 or +1 | confirmed (code) |
| 0x426 | s32 | **Battery charge**: 1,000,000 when full; "Battery dead" at 0 or less. Drained according to the Battery setting | confirmed |
| 0x42E | s32 | Battery low-warning level, 50,000 | confirmed |
| 0x446 | s32 | **Fuel**: 400,000 when full; "Fuel empty" at 0 or less. Drained according to the Fuel setting, and faster with a fuel leak | confirmed |
| 0x44E | s32 | Fuel low-warning level, 50,000 | confirmed |
| 0x466 | s32 | **Oxygen**: about 100,000 when full; "O2 low" at 10,000 or less | confirmed |
| 0x476 | s32 | **Sub X** in map units: 91,500 at start | confirmed (code + saves) |
| 0x47A | s32 | **Sub Y**: 114,000 at start. Map units are scaled to the screen map as X ÷ 727 + 22 and Y ÷ 1,590 | confirmed |
| 0x482 | s16 | Sub X ÷ 10, the units the course and distance code works in | confirmed |
| 0x484 | s16 | Sub Y ÷ 10 | confirmed |
| 0x4A6 | u8 | **Propulsion**: 0 electric, 1 off, 2 diesels. Diesels need depth below Diesel Depth × 1,000 + 100, fuel, and an intact engine room (system 11). Diving deeper than Diesel Depth × 1,000 stops the diesels (power off), as do an empty battery or fuel tank and damage to the battery or engine room (0x4030) | confirmed (code + saves) |
| 0x4A9 | u8 | Count of the power button's flash record (sub record +0x3B7). The XO report tests it; I first read it as a "battery charging" flag, which is unconfirmed | revised |
| 0x4BC | 264 | Current **mission header**, same layout as in `M` | confirmed |
| 0x5C8 | 242 | Ship slot 0: the **sub tender** (class 5), set up by the game, not loaded from `M`. Its hit points (+31, file 0x5E7) drop to 0 if an enemy gets within 200 of it | confirmed (code) |
| 0x6BA | 8 × 242 | **Enemy ship slots** 1–8, same layout as in `M`, with names assigned | confirmed |

That accounts for every byte the program uses. The ship slots end exactly at 0xE4A, the end of the state; the "unknown" 8 bytes at 0xE42 listed in earlier versions of this file are slot 8's name index and speed.

What remains has no meaning to the game. That is state 0x000–0x0F1, sub record +0x02–0x49 and +0x286–0x2A1, and the unused `laid_mines[0]`. No routine reads or writes these bytes except the bulk copy in save/load, and they are identical in all six saves. They hold values that look like memory addresses (0x00079056, 0x00409E8C, …). The game state is a local variable in `main` and is filled from `GAME0`, so these are most likely stale memory from the machine `GAME0` was made on.

#### Records inside the sub record

Several of the fields above belong to small records that the drawing and simulation code passes around. Offsets are from the sub record (game state + 0xF2). The struct names are those used in the Ghidra project ([`tools/ghidra_types.py`](tools/ghidra_types.py)).

| Sub +offset | State | Record | Layout |
|---:|---:|---|---|
| 0x0DE | 0x1D0 | `TubePanel` | stern doors open, bow doors open, s32 torpedoes, `TubeSlot[11]` |
| 0x2A2, 0x2C8, 0x2EE | 0x394, 0x3BA, 0x3E0 | `Dial` × 3: depth, speed, heading | needle value, shown value, max, needle length, **value** (+0x10), needle y/x, text y/x, text Rect. The depth, speed and heading listed above are these value fields |
| 0x314 | 0x406 | `Periscope` | button Rect, up (+8), direction (+9) |
| 0x31E | 0x410 | `Throttle` | setting, shown |
| 0x320 | 0x412 | `Helm` | dive planes, rudder |
| 0x32A–0x332 | 0x41C–0x424 | radar | s32 range, s32 sweep angle, u8 on (works above 46 ft) |
| 0x334, 0x354 | 0x426, 0x446 | `LevelGauge` × 2: battery, fuel | **value**, shown value, low level, bar Rect, lamp Rect, text y/x |
| 0x374 | 0x466 | `OxygenGauge` | **value**, shown value, lamp Rect |
| 0x394 | 0x486 | `PowerPanel` | 3 button Rects, then the propulsion mode at +0x20 (state 0x4A6) |
| 0x3B6, 0x3C0 | 0x4A8, 0x4B2 | `Flash` × 2 | power_flash, damage_flash: FlashKind kind (1 off, 2 on), u8 count (1 while inverted), Rect: a highlighted panel button (diesel charging; a damage lamp lit) |

Each ship slot also has a radar echo position (+0xE2, +0xE4) and an echo timer (+0xE6). The byte at +0x21 is the waypoint the ship returns to when it reaches the end of its route.

### Settings blocks

| Memory | File | Size | Contents | Status |
|---|---:|---:|---|---|
| 0x1CCC3 | 0xEA6 | 11 × u8 | **Submarine Settings**, 1 = Slow/Weak/10, 2 = Medium/Normal/20, 3 = Fast/Strong/30; all 2 by default. The order comes from the dialog handler's jump table (0x9D58), which works through the dialog (tree 10) and writes the bytes in reverse: **C3 Acceleration, C4 Turn Rate, C5 Dive Rate, C6 Battery, C7 Fuel, C8 Oxygen, CA Diesel Depth, CC Hull Strength**. **C9 is torpedo speed** (× 1,350 at launch, 0x4740); no dialog sets it, so it stays 2. CB and CD are never read. **Bug:** for Turn Rate, "Medium" stores 3 and "Fast" stores 2 | confirmed (code) |
| 0x1BB04 | 0xEB1 | 17 × u8 | **Ship Settings** (dialog tree 11, handler jump table at 0xA1A6), see below | confirmed (code) |

#### Ship Settings (file 0xEB1, memory 0x1BB04–0x1BB14)

Dialog rows run PT Boat, Destroyer, Freighter, Troop, Tanker from the top, the same order as the class byte, and the game reads each per-class table as *table + class*.

| Memory | File | Contents | Default |
|---|---:|---|---|
| 0x1BB04 | 0xEB1 | **Turn Rate** for all ships: Slow 1, Medium 2, Fast 3 | 2 |
| 0x1BB05 | 0xEB2 | **Cruise Speed** for all ships: 8, 10 or 24. Ships move at this speed (plus the level) while the sub is undetected (0x11C5C). The movement routine adds 3 on entry and takes it off on exit | 8 |
| 0x1BB06–0x1BB0A | 0xEB3 | **Battle Speed** per class: Slow 8, Medium 15, Fast 30, used once the sub is detected. **Bug:** the Tanker row writes the PT Boat byte (0x1BB06), so choosing a tanker battle speed changes the PT boats instead, and the tanker byte 0x1BB0A stays 0 | 15, 15, 15, 15, 0 |
| 0x1BB0B–0x1BB0F | 0xEB8 | **Aggressive** per class: 0xFF on, 0 off. Only an aggressive ship hunts a detected sub; the others steer by the sub's position, probably away from it, when within 5,000 (0x603E) | on for PT boats and destroyers |
| 0x1BB10–0x1BB14 | 0xEBD | **Hull hardness** per class, not in the dialog: damage per hit scales with (7 − value) | 2, 2, 2, 2, 0 |

### Status globals (file 0xE4A, memory 0x1BAA8–0x1BADB)

| Memory | File | Size | Contents | Status |
|---|---:|---:|---|---|
| 0x1BAA8 | 0xE4A | s32 | Cooldown for the "spotted" alarm sound, 240 ticks | confirmed (code) |
| 0x1BAAC | 0xE4E | s32 | **Detection level**: above 9,000 "We've been detected", above 0 "We might have lost them". Set to 18,000 whenever a ship spots the sub | confirmed (code) |
| 0x1BAB0 | 0xE52 | s32 | Cooldown between attack attempts, 60 ticks | confirmed (code) |
| 0x1BAB4, 0x1BAB8 | 0xE56 | 2 × s32 | **Last known sub position** (÷ 10), where hunting ships head and drop charges | confirmed (code) |
| 0x1BABC | 0xE5E | s32 | Last known sub depth | confirmed (code) |
| 0x1BAC7 | 0xE69 | u8 | Flag tested in the time-limit check | unknown |
| 0x1BACA | 0xE6C | s8 | **Level** 0–9, from the Select Level dialog (0x8E5A). Added to enemy speed, widens the enemy gun range and makes torpedo hits weaker | confirmed (code) |
| 0x1BACB | 0xE6D | u8 | Set after a resupply at the sub tender; cleared when the sub moves away, so it resupplies once per visit | confirmed (code) |
| 0x1BACD | 0xE6F | u8 | **Sub still afloat**: cleared by a collision or by hull damage above 50 | confirmed (code) |
| 0x1BACE–0x1BADB | 0xE70 | 14 × u8 | **Damaged systems**, one flag each, set by the damage routine (0x5946); see the table below | confirmed (code) |

#### Damaged systems

The numbers come from where the damage-panel routine (0x5B0E) draws each mark. Its boxes line up with the compartment list on the control-room screen (`1.1`), which reads Control Room, Periscope, Fuel Tank, Dive Planes, Forward Torpedo on the left and Engine Room, Radar, Battery, Rudder, Aft Torpedo on the right.

| # | Memory | System | Side effect when damaged |
|---:|---|---|---|
| 0 | 0x1BACE | Periscope | Periscope lowered and the view blanked |
| 1 | 0x1BACF | Control room | |
| 2 | 0x1BAD0 | Radar | |
| 3 | 0x1BAD1 | Speed gauge (control room) | Gauge crossed out |
| 4 | 0x1BAD2 | Depth gauge (control room) | Gauge crossed out |
| 5 | 0x1BAD3 | Heading gauge (control room) | Gauge crossed out |
| 6 | 0x1BAD4 | Aft torpedo room | Stern tubes closed and can't be opened |
| 7 | 0x1BAD5 | Forward torpedo room | Bow tubes closed and can't be opened |
| 8 | 0x1BAD6 | Radio, drawn in the control-room area | Special › Radio for help greyed out |
| 9 | 0x1BAD7 | Fuel tank | Fuel leaks |
| 10 | 0x1BAD8 | Battery | |
| 11 | 0x1BAD9 | Engine room | Diesels stop and can't be restarted |
| 12 | 0x1BADA | Rudder | |
| 13 | 0x1BADB | Dive planes | |

### Damage globals (file 0xE7E, memory 0x1BA80–0x1BAA7)

| Memory | File | Size | Contents | Status |
|---|---:|---:|---|---|
| 0x1BA80 | 0xE7E | s32 | **Hull damage**: 1–19 "lightly damaged", with higher bands for moderate, heavy and extreme. Each newly damaged system *n* adds *n* + 1; above 50 the sub is lost | confirmed (code) |
| 0x1BA84 | 0xE82 | s32 | **Pressure strain**: grows while deeper than 30,000 until it reaches Hull Strength × 180, then a random system is damaged | confirmed (code) |
| 0x1BA88 | 0xE86 | s32 | Highest mine slot used so far (1–10) | confirmed (code) |

### Clock globals (file 0xF74, memory 0x1BADC–0x1BAF5)

| Memory | File | Size | Contents | Status |
|---|---:|---:|---|---|
| 0x1BADC | 0xF74 | s32 | **Mission clock** in game seconds, compared with hours × 3,600 | confirmed |
| 0x1BAF0 | 0xF88 | s32 | Non-zero suppresses the detection messages | unknown |
| 0x1BAF4 | 0xF8C | u8 | Cleared when a mission loads; tested in the success checks | unknown |

Slots in this copy of the disk:

| Slot | Contents |
|---|---|
| `GAME0`–`GAME2` | Empty: no orders, name table cleared |
| `GAME3` | Mission 2 (rescue, quadrant 10), 6 PT boats |
| `GAME4` | Mission 4 (*Indianapolis* rescue), 4 PT boats + 2 destroyers |
| `GAME5` | Mission 8 (*Nerka*), 8 ships including the tanker *Genyo Maru* |

`gato_dump.py` prints a summary of each slot.

---

## Other files

| File | Format |
|---|---|
| `GATORSC.RSC` | Standard GEM resource file: menus, dialogs, settings |
| `H` | Plain ASCII text with CR line endings: Gato-class history |
| `DESKTOP.INF` | Standard GEM desktop settings |
| `GATO.PRG` | GEMDOS executable, see [ANALYSIS.md](ANALYSIS.md) |
