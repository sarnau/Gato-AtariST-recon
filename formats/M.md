# M: missions

[All file formats](../FORMATS.md)

All multi-byte values are big-endian (68000), unless the page says otherwise. Many files are raw dumps of in-memory C structures; stale pointers and leftover bytes in them are marked *junk*. Status labels and naming conventions are explained in [the index](../FORMATS.md).

44,000 bytes, **20 records of 2,200 bytes**. `load_mission` (0x12650), called by `start_mission` (0x11FCE), opens `M`, seeks to (n−1) × 2200 and reads **264 bytes** into the mission header, then **1,936 bytes** into 8 ship slots of 242 bytes. The header goes to offset 0x4BC of the game-state structure (`sub.mission`) and the slots to 0x6BA (`sub.ships[1..8]`). Two more readers exist but are never called: `read_mission_header` (0x125E6) reads only the header, and `read_ship_slot` (0x1282A) reads one slot from (n−1) × 2200 + 264 + (slot−1) × 242.

## Mission header (264 bytes, `MissionHeader`)

| Offset | Size | Field | Status |
|---:|---:|---|---|
| 0x000 | ≤ 0x100 | **Orders** (`orders`), NUL-terminated ASCII, longest is 205 characters. Bytes after the NUL are *junk* | confirmed |
| 0x100 | u8 | **Number required** (`required`): mines to lay in the target quadrant (Mine; each mine counts when its timer runs out, `mines_update` 0x4396) or ships to sink (Destroy, `ship_hit` 0xC468). Destroy also succeeds once `ship_count` ships are sunk. Rescue ignores it (1 in three of the four rescue missions). Progress is counted in `g_progress.mission_count` (clock block, below) | confirmed (code) |
| 0x101 | u8 | **Accomplished** (`accomplished`): 0 in the file. `mission_complete` (0x128F2) sets it to 1 once the objective is met (`g_progress.task_done`) and the sub is back in the allied area, quadrant 1, 2, 6 or 7. It stops the mission clock | confirmed (code) |
| 0x102 | u8 | **Category** (`category`, `MissionCategory`): 1 `MISSION_DESTROY`, 2 `MISSION_RESCUE`, 3 `MISSION_MINE`. Decides which success check runs; Mine missions also open the loadout dialog | confirmed (code + orders) |
| 0x103 | u8 | 0 | |
| 0x104 | u8 | **Target quadrant** (`target_quadrant`), 1–20, where quadrant = X ÷ 50,000 + 1 + (3 − Y ÷ 50,000) × 5. A Rescue succeeds when the sub is in this quadrant shallower than 1,500 over a shoal (`TERRAIN_SHOAL`); a Mine mission counts only mines laid here. It matches the orders of all 7 Rescue and Mine missions (1, 2, 12, 13, 14, 16, 18); Destroy missions don't use it and mostly hold 19 | confirmed (code + orders) |
| 0x105 | u8 | **Time limit** (`hours`), but only when 15 or more (30, 45, 60, 75). The unit is 3,600 frames of the mission clock, so a minute at 60 Hz (72 s at 50 Hz), although the field is named for hours. Values 1–3 mean **no time limit**: the clock isn't run or checked for those missions, and `start_mission` greys out the elapsed-time report | confirmed (code) |
| 0x106 | u8 | **Number of enemy ships** (`ship_count`, 5–8), the number of slots in use | confirmed (code) |
| 0x107 | u8 | 0 | |

## Ship slot (242 bytes, `ShipSlot`, 8 per mission)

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
