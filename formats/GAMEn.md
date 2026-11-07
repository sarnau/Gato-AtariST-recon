# GAME0–GAME5: saved games

[All file formats](../FORMATS.md)

All multi-byte values are big-endian (68000), unless the page says otherwise. Many files are raw dumps of in-memory C structures; stale pointers and leftover bytes in them are marked *junk*. Status labels and naming conventions are explained in [the index](../FORMATS.md).

3,982 bytes each. `save_game` (0xBDE6) builds the file name by overwriting the 5th character of `"GAME "` with the slot digit. It then writes seven memory blocks back to back, and `load_game` (0xBEEC) reads them in the same order. Both open the file with `FSOpen` (`O_RAW|O_RDWR`, no create or truncate flag), but the C library's `dopen` creates the file when it is missing, so a save to an empty slot makes a new `GAMEn`, and a load from one leaves a 0-byte file and changes nothing (both seen in Hatari; see [BUGS.md](../BUGS.md#loading-an-empty-slot-does-nothing-and-leaves-an-empty-file)). `GAME0` is the new-game template: `main` loads it at start-up, and File › New Game and the "sub lost" restart load it again; the save dialog writes slots 1–5.

| File offset | Size | Contents | Status |
|---:|---:|---|---|
| 0x000 | 3,658 | **Game-state structure** (`GameState`), see below | confirmed |
| 0xE4A | 52 | Game status (`GameStatus g_status`, 0x1BAA8), see below | confirmed (code) |
| 0xE7E | 40 | Sub condition (`SubCondition g_condition`, 0x1BA80), see below | confirmed (code) |
| 0xEA6 | 11 | Submarine Settings at 0x1CCC3 (`g_sub_settings`), see below | confirmed (code) |
| 0xEB1 | 17 | Ship Settings (`ShipSettings g_ship_settings`, 0x1BB04), see below | confirmed (code) |
| 0xEC2 | 178 | **Name-used table** (`g_name_used`, 0x1CD30): 89 × s16, one per SHIPLIST record: 0 free, −1 in use in the current mission, otherwise the **date the ship was sunk** (`g_date`, the MM/DD typed in at the start, stored as the number MMDD), which the Captain's Log prints as MM-DD-1943, wrongly for January to September (see [BUGS.md](../BUGS.md#the-captains-log-prints-dates-from-january-to-september-wrongly)). The −1 entries go back to 0 when the next mission starts (`release_names`, 0x1277C). Once 80 entries hold dates, no new mission can start ("You sunk the entire enemy fleet") | confirmed (code) |
| 0xF74 | 26 | Mission progress (`MissionProgress g_progress`, 0x1BADC), see below | confirmed (code) |

Total 3,982 bytes, which matches the file size exactly. A field at memory address *G* in one of these blocks is saved at file offset (block's file offset) + (*G* − block start). The program reads and writes each block as one struct, so the field names below are those structs' members.

## Game-state structure (3,658 bytes)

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

What remains has no meaning to the game. That is state 0x000–0x0F1, the unused `laid_mines[0]`, and the gaps in the sub record: +0x02–0x49, +0xCE–0xDD, +0x286–0x2A1, +0x322–0x329, +0x333, and +0x38C–0x38F (state 0x0F4–0x13B, 0x1C0–0x1CF, 0x378–0x393, 0x414–0x41B, 0x425 and 0x47E–0x481). The Ghidra structures have no fields there, and they are identical in all six saves. The 4 bytes at sub +0x4D2 (state 0x5C4), just after the mission header, are named `captains_log`: the game passes their address to `show_captains_log`, which never reads them, and they are 0 in every save. Some hold values that look like memory addresses (0x00079056, 0x00409E8C, …). The game state is a local variable in `main` and is filled from `GAME0`, so these are most likely stale memory from the machine `GAME0` was made on.

### Records inside the sub record

Several of the fields above belong to small records that the drawing and simulation code passes around. Offsets are from the sub record (game state + 0xF2). The struct names are those used in the Ghidra project ([`tools/ghidra_types.py`](../tools/ghidra_types.py)).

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

## Settings blocks

| Memory | File | Size | Contents | Status |
|---|---:|---:|---|---|
| 0x1CCC3 | 0xEA6 | 11 × u8 | **Submarine Settings** (`SubSettings`), 1 = Slow/Weak/10, 2 = Medium/Normal/20, 3 = Fast/Strong/30; all 2 by default. The mapping comes from the dialog handler's jump table (0x9D58 in `sub_settings_dialog`, 0x9B54), which works through the dialog (tree 10): **C3 Acceleration, C4 Turn Rate, C5 Dive Rate, C6 Battery, C7 Fuel, C8 Oxygen, CA Diesel Depth, CC Hull Strength**. **C9 is torpedo speed** (`torpedo_speed`, file 0xEAC; × 1,350 at launch, 0x4740); no dialog sets it, so it stays 2. CB and CD (`unused_cb`, `unused_cd`) are never read. **Bug:** for Turn Rate, "Medium" stores 3 and "Fast" stores 2 | confirmed (code) |
| 0x1BB04 | 0xEB1 | 17 × u8 | **Ship Settings** (dialog tree 11, `ship_settings_dialog` 0x9F52, handler jump table at 0xA1A6), see below | confirmed (code) |

### Ship Settings (`ShipSettings g_ship_settings`; file 0xEB1, memory 0x1BB04–0x1BB14)

Dialog rows run PT Boat, Destroyer, Freighter, Troop, Tanker from the top, the same order as the class byte, and the game reads each per-class table as *table + class*. The defaults are the values in `GAME0`.

| Memory | File | Contents | Default |
|---|---:|---|---|
| 0x1BB04 | 0xEB1 | **Turn Rate** for all ships (`g_ship_settings.turn_rate`): Slow 1, Medium 2, Fast 3. Only the dialog writes it and only save/load touch it otherwise: **nothing reads it**. Ships actually turn at a rate set by Cruise Speed (`ship_move`) | 2 |
| 0x1BB05 | 0xEB2 | **Cruise Speed** for all ships (`g_ship_settings.cruise_speed`): 8, 10 or 24. Ships move at this speed (plus the level) while the sub is undetected, and every ship (the tender always) unless it is hunting or fleeing (`ship_move`, 0x603E); the sonar report (0x11AAC) shows it. `ship_move` adds 3 on entry and takes it off on exit | 8 |
| 0x1BB06–0x1BB0A | 0xEB3 | **Battle Speed** per class (`g_ship_settings.battle_speed`): Slow 8, Medium 15, Fast 30. Only the sonar report reads it, as the speed of the nearest contact once the sub is detected; the ships themselves then move at their slot speed (+238). **Bug:** the Tanker row writes the PT Boat byte (0x1BB06), so choosing a tanker battle speed changes the PT boats instead, and the tanker byte 0x1BB0A stays 0 | 15, 15, 15, 15, 0 |
| 0x1BB0B–0x1BB0F | 0xEB8 | **Aggressive** per class (`g_ship_settings.aggressive`): 0xFF on, 0 off. Only an aggressive ship hunts a detected sub (heads for the last known position and drops charges); the others, while the detection level is above 0, steer away from the sub when within 5,000 (map units ÷ 10, so 50,000 map units; `ship_move`, 0x603E) | on for PT boats and destroyers |
| 0x1BB10–0x1BB14 | 0xEBD | **Hull hardness** per class (`g_ship_settings.hull_hardness`), not in the dialog: damage per hit scales with (7 − value) (`resolve_ship_contacts`, 0x6CF0) | 2, 2, 2, 2, 0 |

## Game status (`GameStatus g_status`; file 0xE4A, memory 0x1BAA8–0x1BADB)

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

### Damaged systems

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

## Sub condition (`SubCondition g_condition`; file 0xE7E, memory 0x1BA80–0x1BAA7)

| Memory | File | Size | Contents | Status |
|---|---:|---:|---|---|
| 0x1BA80 | 0xE7E | s32 | **Hull damage** (`g_condition.hull_damage`): 1–19 "lightly damaged", 20–29 "moderately", 30–39 "heavily", 40 and up "extreme damage". Each newly damaged system *n* adds *n* + 1; above 50 the sub is lost. Reset to 0 on a restart after the sub is lost | confirmed (code) |
| 0x1BA84 | 0xE82 | s32 | **Pressure strain** (`g_condition.pressure_strain`): grows while deeper than 30,000 until it reaches Hull Strength × 180, then a random system is damaged | confirmed (code) |
| 0x1BA88 | 0xE86 | s32 | Number of laid-mine slots in use (`g_condition.mine_slots_used`, 1–10): raised as mines are laid, lowered when a mine goes off (`remove_mine`) | confirmed (code) |
| 0x1BA8C–0x1BAA7 | 0xE8A | 28 bytes | Nothing references them; 0 in every save | confirmed (code + saves) |

## Mission progress (`MissionProgress g_progress`; file 0xF74, memory 0x1BADC–0x1BAF5)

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
