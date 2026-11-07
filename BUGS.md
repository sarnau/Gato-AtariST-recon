# Bugs in Gato (Atari ST, 1986)

Every defect found in `GATO.PRG` 1.01 and its data files, each checked against the decompiled code in the Ghidra project. Offsets are into the program's text segment (Ghidra address − 0x10000). [MECHANICS.md](MECHANICS.md) describes the rules these bugs bend. Entries marked **Seen in Hatari** were also reproduced in the running game (Hatari, Atari ST with TOS 1.04).

The ST version is a port of the Macintosh version. Some of these bugs were already in the Mac program (the torpedo hit radius, the resupply heading check, the ship zigzag, free reversing on the battery, oxygen stopping at zero, the name pools, the loadout forgetting mines); others are the ST's own (the Ship Settings and Submarine Settings dialog bugs, the unsorted periscope list, the square root, the delays, the Captain's Log dates, the map scales). The comparison is in [formats/other-versions.md](formats/other-versions.md#the-program-macintosh-code-against-st-code).

## Bugs you notice in play

### Torpedo hit radius reads the wrong ship

*resolve_ship_contacts, 0x6CF0*

The hit radius is meant to depend on the target's angle on the bow: 50 bow-on or stern-on, rising to 200 for a beam shot. The sector is computed as

> ((ships[i].course − sub heading − look direction × 9,000 + 73,500) mod 36,000) ÷ 3,000

with `i` the **torpedo tube** loop counter, not the ship being checked. So:

- The radius depends on the course of whichever ship happens to sit in the slot numbered like the tube, and on where the periscope is looking. It has nothing to do with the target.
- Tubes 9 and 10 index `ships[9]` and `ships[10]`, past the end of the 9-slot ship table, and read whatever follows it in the game state.

The formula itself is the one `collect_visible_ships` uses to choose a ship's silhouette, which is probably where it was copied from.

**Seen in Hatari:** a torpedo from tube 1 was put 125 (map units ÷ 10) east of a target, with ship 1 far away. With ship 1 on course 90° the sector came out as 3 (radius 200) for every ship checked, and the torpedo hit and sank the target. With the same geometry and ship 1 on course 0°, the sector was 0 (radius 50) and the torpedo ran past. The target's own course was 0° both times.

### The periscope view is never sorted

*sort_periscope_targets_by_distance, 0x1300E; swap_periscope_target_stub, 0xEF6E*

The ships in the periscope view are meant to be sorted by distance (`view_distance`) so they are drawn in depth order. The Shell sort's loops and comparisons are complete, but each swap is three calls to `swap_periscope_target_stub`, and `swap_periscope_target_stub` is a bare `rts`. Nothing is ever swapped, so the ships are drawn in slot order and a far ship can cover a near one.

**Seen in Hatari:** with a ship 600 (map units ÷ 10) ahead in slot 1 and one 2,000 ahead in slot 2, `view_distance` read 593, 1,977; with the two slots swapped it read 1,974, 579. Either way the list stays in slot order, so it is not sorted in either direction.

### The periscope list can overrun

*collect_visible_ships, 0x12AD0; collect_visible_islands, 0x12D68*

The objects in the periscope view go into three 10-entry arrays, `view_distance`, `view_bearing` and `view_object`, followed directly by `view_count`. Neither routine checks the count. The view accepts bearings from 89° left to 45° right of where the periscope looks. A mission can have 8 ships plus the sub tender, and up to four islands' visibility zones overlap (around patrol-chart point (290, 95)). So 11 or more objects can be in view at once.

The 11th entry writes its distance over `view_bearing[0]`, its bearing over `view_object[0]` and its picture number over `view_count`. The count then jumps to that number, 60 or more, and the next entries are written far past the arrays, into the C library's `_argv` and `_iob` tables. The drawing loop then walks that many entries and draws whatever picture numbers it finds.

**Seen in Hatari** with the situation forced in memory: 9 ships north of the sub at chart point (300, 92), heading 10°, with two islands in the arc. `view_count` reached 78. The game kept running and drew stray pictures at the left edge of the view. In a real mission this needs a large convoy close by near the islands, so it should be rare.

### Submarine Settings: Turn Rate Medium and Fast are swapped

*sub_settings_dialog, 0x9B54, jump table at 0x9D8E*

Dialog tree 10 has Slow, Medium and Fast buttons at objects 30, 31 and 32. The handler stores 1 for Slow, **3 for Medium and 2 for Fast**. Since the value is a multiplier, "Medium" turns fastest and "Fast" gives medium turning. The other rows of the dialog store 1, 2, 3 in order.

**Seen in Hatari:** Slow stored 1, Medium 3 and Fast 2 in `g_sub_settings.turn_rate`.

### Ship Settings: the Tanker Battle Speed writes the PT boat byte

*ship_settings_dialog, 0x9F52*

The Tanker row's three Battle Speed buttons (dialog cases 0x17–0x19) store into `g_ship_settings.battle_speed[0]`, the PT boat byte, instead of `g_ship_settings.battle_speed[4]`. The tanker byte keeps its saved value, 0 in every save.

**Seen in Hatari:** after Tanker › Fast and OK, `battle_speed[0]` held 30 and `battle_speed[4]` was still 0.

The visible effect is small, because Battle Speed never moves a ship (next entry): it only changes the speed the Radar Operator reports.

The 0 in the tanker byte comes with the ST's saves, not from the bug: every Macintosh save holds 15 there, and every ST save 0 ([formats/other-versions.md](formats/other-versions.md#game0game5-saved-games)). The bug only keeps the dialog from ever changing it.

### Ship Settings › OK crashes the game on TOS 2.06

*ship_settings_dialog, 0x9F52 (crash at 0xA134); sub_settings_dialog, 0x9B54*

After OK, both settings dialogs look for the selected buttons by walking the dialog's top-level boxes and their children. The walk goes `box = tree + box->ob_next` for as many steps as there are object numbers between the root's first and last child: 45 steps in Ship Settings, whose root has 22 children, and 42 in Submarine Settings, whose root has 14. Past the last child, `ob_next` leads back to the root, then to `tree[-1]`, the 24 bytes in front of the resource, and from there through whatever those bytes point to. Under TOS 1.04 that memory happens to lead nowhere harmful. Under TOS 2.06 the resource lies elsewhere in memory, and the Ship Settings walk reads an object at `$ffff5cbc`: a bus error that ends the game and drops back to the desktop.

**Seen in Hatari:** with TOS 2.06 (UK and US), Settings › Ships › OK crashed the game every time, even with nothing changed (bus error reading `$ffff5cbc` at 0xA134); Cancel was safe. Submarine Settings › OK did not crash, and with TOS 1.04 neither dialog did. On a TOS 2.06 machine (a later ST, Mega STE), leave Ship Settings with Cancel only.

### The Settings dialogs don't show the current settings

*sub_settings_dialog, 0x9B54; ship_settings_dialog, 0x9F52*

Both dialogs draw their resource tree as it is and read the selected buttons back after OK. Neither sets the buttons from `g_sub_settings` or `g_ship_settings` first. So the dialog shows the choices last made in it (or the resource's defaults), not the values in force. After loading a saved game with other settings, opening Settings › Ships or Submarine and pressing OK puts the old choices back.

**Seen in Hatari:** with `cruise_speed` at 8, the Ship Settings dialog showed 10 selected, and OK set `cruise_speed` to 10 although Cruise Speed was never clicked.

### Ship Settings: Battle Speed and Turn Rate do nothing

*ship_move, 0x603E; sonar_report, 0x11AAC*

- **Battle Speed:** `g_ship_settings.battle_speed` is written by the dialog and read only by `sonar_report`, which prints it as the contact's speed. Ships that hunt or flee the sub move at their class's own speed + 8 + level, whatever the dialog says.
- **Turn Rate:** `g_ship_settings.turn_rate` is written by the dialog and saved and loaded, but nothing reads it. Ships turn at 2 × (Cruise Speed + 3) × `g_ship_dt` per move.

### Ship Settings: Cancel clears every Aggressive box

*ship_settings_dialog, 0x9F52*

The handler zeroes all five `g_ship_settings.aggressive` flags before it tests which exit button was clicked. Only the OK path sets them again from the dialog. Opening Ship Settings and pressing Cancel therefore leaves no ship class aggressive: no ship hunts or attacks the sub until the dialog is confirmed with OK.

**Seen in Hatari:** the flags went from `FF FF 00 00 00` (PT boat and destroyer aggressive) to all zero after Cancel.

### Resupply heading check mixes degrees and hundredths

*resolve_ship_contacts, 0x6D3A*

To resupply, the sub is meant to run within about 50° of the tender's course. Both headings are in hundredths of a degree, but the code works in degrees:

```c
rel_course = ((ship->course + 360) - sub->heading) % 360;   // or the mirror case
if (dist < 1000 && ship_class == SUB_TENDER && rel_course < 51 && ...)
```

The difference is up to ±35,999 and the signed remainder is often negative, which passes `< 51`. The test fails only when the sub's heading is between 0.01° and 3.09° off the tender's: in practice there is no heading condition, apart from that narrow blind spot when running almost parallel. That is why the PC manual's advice to run alongside the tender is the one way resupply can fail on the ST ([PC_MANUAL.md](PC_MANUAL.md#resupply)).

**Seen in Hatari:** with the sub placed 2,000 map units from the tender at eight different headings, every outcome matched this formula. The tender was steering between two courses, 134.00° and 139.20°, from tick to tick, so the sub resupplied whenever its heading was outside the blind spot of either one. At 136.20°, inside both, it did not resupply; at 90° off, or exactly on course, it did.

### Three different map scales

*collect_visible_islands, 0x12D68; mines_update, 0x4396*

Most of the program puts a chart pixel at 727 map units in x, which maps the 250,000-unit map onto 344 pixels of the patrol-area chart (`P.1`). Terrain (`island_at`), the sub's and the ships' dots and `plot_sub_on_chart` all divide by 727. Three places use a different number:

- **`collect_visible_islands` tests the sub's position with `x / 721`.** It then checks that pixel against `island_rects`, the zones from which each island's skyline can be seen. The sub therefore counts as further east than it is: by 1,250 map units at x = 150,000 and 2,080 at the eastern edge. In effect the eastern islands' visibility zones sit up to 3% of their width too far west. 721 matches no other constant in the program, so it is most likely a typo for 727.
- **`collect_visible_islands` converts the island's centre back to map units with × 720** (`(island_x − 22) * 72` in units ÷ 10). That places each island up to 2,156 map units west of where the chart shows it (the island in quadrant 5), and so turns its skyline's bearing by up to about 2° at the 60,000-unit viewing limit, more when close.
- **`mines_update` draws mine dots at `x10 / 72`**, i.e. x ÷ 720. A mine is drawn east of where it lies, by 2 pixels at x = 150,000 and 3.3 at the eastern edge, while the sub's dot uses 727, so a mine laid in the east appears a few pixels off the sub's track. **Seen in Hatari:** a mine laid at x = 91,500 (`x10` 9,150) was drawn at screen x 397, while the sub's track through the same point is at x 395.

None of these changes what a torpedo or mine hits: hits are worked out in map units. They only move what you see.

**Seen in Hatari** for `collect_visible_islands`: for each of nine islands, the sub was put on the island zone's west edge as `x / 721` counts it, 2 or 3 chart pixels west of that edge as the chart (÷ 727) shows it. Every island was in the periscope list there, and none was one pixel further west. The distance stored for the island always matched the × 720 position (e.g. 3,220), never the × 727 one (3,385).

### The bottom row of the throttle gives double reverse

*set_throttle_from_click, 0xFA58; PtInRect, 0x0AE4*

The throttle slider's click zone runs from y 7 to 53, and the game's `PtInRect` counts the bottom edge as inside (the Macintosh original does not). `set_throttle_from_click` turns the click into a setting with `4 − (y − 11) ÷ 7`, which gives 4 down to −1 for the slider's six positions but **−2 for a click on the zone's bottom row**. Nothing clamps it: `sub_speed` multiplies by the setting, so the sub backs up at twice the reverse speed, and the knob is drawn one step below the slider's last position. The keys only click the six real positions.

**Seen in Hatari:** a click on screen row 193 (port row 53) sets `throttle.setting` to −2, one row higher gives −1. At −2 the speed needle settles at −495 and the readout shows −4; at −1 it settles at −247 and shows −2. The knob is drawn below the slot.

### Ships zigzag around their course

*ship_move, 0x603E*

Each move, a ship works out the course to its target in whole degrees and turns toward it by a fixed step: 2 × (Cruise Speed + 3) × `g_ship_dt` hundredths of a degree, where `g_ship_dt` is the frames since the last move (at most 20). The step is never cut down to the remaining difference, so the ship overshoots the target course, turns back the next move and overshoots again. It never settles: its course flips between two values one step apart, either side of the target.

At Cruise Speed 10 with `g_ship_dt` at 20 the step is 520, so a ship weaves 5.2° each way. At Cruise Speed 24 it is 1,080 (10.8°). Under Rapid Sub `g_ship_dt` is ten times larger and the step becomes 52° or more, so ships zigzag wildly and lose some of their headway. Everything that reads a ship's course sees the jitter: the periscope silhouette (chosen in 30° steps of the angle on the bow), the Radar Operator's report, the torpedo hit radius bug above, and the resupply heading test.

**Seen in Hatari:** the sub tender's course alternated between 134.00° and 139.20° at Cruise Speed 10, and between 98.80° and 103.20° (step 440) at Cruise Speed 8 (`tools/hatari_check.py`).

### Backing up on the battery costs nothing

*sub_power, 0x3DC6*

On electric drive the battery drains by (Battery setting + 3) × |throttle + 1| per time unit. The `+ 1` was surely meant to make a stopped sub use a little power, but it was put inside the absolute value: Flank costs 5 units, Full 4, ⅔ 3, ⅓ 2, Stop 1, and **Reverse 0**. The double reverse from the [throttle's bottom row](#the-bottom-row-of-the-throttle-gives-double-reverse) costs 1, like Stop.

**Seen in Hatari:** at 50 ft on electric, the battery fell by 6,925 in 340 frames at Flank and 1,465 stopped, but stayed exactly the same at Reverse while the sub backed 215 map units. At throttle −2 it fell by 1,365.

### The game loses time, and the ships lose most of it

*mission_tick, 0x85BE; sub_update, 0x3542; game_tick, 0x33FC*

The game measures time in screen frames (`_vbclock`) and caps every step at 20 frames. That cap is meant for the odd slow moment, but on an 8 MHz ST the main loop is always slower than that:

- `mission_tick` works out `g_ship_dt`, the time the ships, the attack and alarm timers and the mine fuses move on by, once per pass of the main loop, capped at 20. **Measured in Hatari**, one pass (one `game_tick`) took 61–75 frames with no live enemy ships and 135–169 frames (up to 2.8 s) with eight, and `g_ship_dt` was 20 in every sample. So the ships get only 12–27% of the real time: they sail, turn and fire at a quarter to an eighth of their intended rate.
- The sub keeps its own clock: `sub_update` takes the frames since its last call, also capped at 20, and `game_tick` calls it once per ship slot, so it runs several times a pass. Only the gap between the last call of one pass and the first of the next, when the periscope view and charts are redrawn, often runs over 20 frames. **Measured in Hatari** with no live ships, the sub at flank on the diesels covered 1,325 map units in 341 frames, 57% of the 6.93 units a frame it should make. Fuel use and battery charging fell short by the same factor.

The two clocks therefore drift apart: relative to the sub, every enemy ship is about two to four times slower than its speed setting says, and more so the more ships a mission has. The mission clock and the detection level, which use real frames without the cap, run at full speed, so time limits are tighter than the sub's speed suggests. See [Timing](MECHANICS.md#timing) for the real-time figures.

### Ships on a shoal steer by another map's islands

*ship_move, 0x603E; init_ship_avoidance_island_rects, 0xD004*

A ship that finds itself on a shoal heads straight away from the island in its quadrant. The island's position comes from `island_chart_rects`, a table on a square-pixel scale (920 map units a pixel) that no ST chart uses. Its points are not where the ST's islands are: converted to map units they miss the islands' centres by 1,400 to 16,400 map units:

| Quadrant | 2 | 4 | 5 | 6 | 9 | 10 | 11 | 13 | 14 | 16 | 18 | 19 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| Steering point − island centre, x | +7,704 | −1,401 | +5,238 | +16,399 | −6,262 | +1,439 | −5,836 | +7,896 | +4,534 | +13,276 | +6,545 | −5,438 |
| y | −310 | +3,750 | +4,120 | +7,915 | +55 | −5,890 | +7,735 | +10,120 | +2,760 | −2,940 | +14,375 | −3,025 |

(island centres from the islands as drawn on the patrol chart, which match the terrain map.) In quadrants 6 and 16 the point lies east of the whole shoal ring, so a ship on the island's east side is turned west, **towards** the island, and in quadrant 18 the point is 14,375 units south of the centre, so most of the south shoal lies north of it and a ship there is turned north, over the island. Only shoal triggers the turn.

**Seen in Hatari** (`tools/hatari_play.py shoal`): a freighter put on the east shoal of quadrant 6's island at chart (60,80), heading north, was given 320–322° by `ship_move` (logged at the `course_to` call, 0x6262). It turned north-west, crossed the shoal and sailed onto the island at chart (55,77); away from the island would have been about 90°. On the west shoal, at (29,80), it was given 283–285° and left the island behind, as intended. Ships don't test for land, so the one on the east side carried straight on across the island.

### The loadout dialog forgets the mines already in the tubes

*loadout_dialog, 0xA366; tender_resupply, 0x113EA*

Loading a tube with a mine on the mine-control panel takes the mine out of the store (`sub.mines`). The loadout dialog then sets the store outright (19:10 gives 10) without looking at the tubes, and the tubes keep their mines. So every resupply with mines in the tubes adds them again. **Seen in Hatari** (`tools/hatari_play.py resupply`): with tubes 1–3 holding mines and 7 in the store, a resupply with 19:10 left 10 in the store and the 3 still in the tubes, 13 in all.

### Oxygen that runs out exactly at zero never runs out

*sub_oxygen, 0x3BE2*

Below 21 ft the sub uses oxygen only while it has more than 0, and the crew dies only when a step takes it below 0. The step is the Oxygen setting × the elapsed time, mostly 2 × 20 = 40, so a supply that is a multiple of the step comes down to exactly 0 and stays there: the "O2 low" lamp is lit and nothing else happens. **Seen in Hatari** (`tools/hatari_play.py oxygen`): from 9,000 at 50 ft the oxygen reached 0 and the sub went on for another 3,000 frames; from 9,001 it was lost with "You expired due to the lack of" ([screenshots/oxygen-expired.png](screenshots/oxygen-expired.png)), after which "Start a New Game?" › OK reloaded `GAME0` and the loadout dialog. Cancel there quits to the desktop *(mission_tick, 0x85BE)*.

### Rapid Sub makes the speed jump around its target

*sub_speed, 0x3766*

The speed moves towards the throttle's target by the elapsed time × Acceleration per step when speeding up and × (Acceleration + 1) when slowing down, and is never clamped at the target, so it swings round it. At normal speed the steps are 40 and 60 (Acceleration 2) and the swing is small, though it sits a little below the target. Under Rapid Sub the elapsed time is ten times larger, and so are the steps. **Seen in Hatari** (`tools/hatari_play.py speed`): at throttle 1 on the battery (target 247) the speed stayed between 200 and 240 normally, but under Rapid Sub it jumped between −280 and 120, averaging −85: the sub crept backwards, and the Speed readout flickered between −2 and 1. Stop still gives 0, because 0 is reached exactly.

### Loading an empty slot does nothing, and leaves an empty file

*load_game, 0xBEEC; dopen, 0x1675E*

`load_game` opens `GAMEn` for reading and writing. When the file isn't there, the C library's `dopen` falls back to `Fcreate` for a read/write open, so the game creates an empty `GAMEn`, reads nothing from it and carries on with the game as it was. There is no message. **Seen in Hatari:** with `GAME3` deleted, File › Game 3 › Load left the sub, its fuel and everything else unchanged and created a 0-byte `GAME3`. Saving to that slot later writes a full save over it.

### A pool that runs out of names changes the ship's class

*assign_ship_name, 0x126D4*

Each ship class takes names from its own range of `SHIPLIST`. When the range is used up, the search carries on into the next class's range, wrapping from 88 to 0, and the ship then takes the **class of the name it got** (`ship_class_from_name_index`). Late in a campaign a mission's PT boat can turn up as a destroyer, or a freighter as a tanker.

**Seen in Hatari:** with names 0–64 (freighters to PT boats) marked as sunk, mission 13's four PT boats and four destroyers all came up as destroyers, with names 65–72.

### The Captain's Log prints dates from January to September wrongly

*show_captains_log, 0x10774*

The start-up date is stored as the number MMDD (`g_date`): 06/03 becomes 603. The log prints a sinking date by turning the number into text and taking characters 0–1 as the month and 2–3 as the day, which assumes four digits. For months 1–9 there are only three, so 603 prints as **"60-3 -1943"** instead of 06-03-1943. Only dates from October to December come out right.

**Seen in Hatari** with the date 06/03.

### Long alert texts are cut off

*alert, 0x829A*

`alert` puts its text on one line of a GEM `form_alert`, and the TOS 1.04 alert box shows at most 31 characters of a line. Four of the game's messages are longer:

| Text | Length | Shown as |
|---|---:|---|
| Your sub was destroyed by a mine | 32 | …destroyed by a min |
| Congratulations, mission complete | 33 | …mission comple |
| You expired due to the lack of oxygen | 37 | …the lack of |
| Required number of ships have been sunk. | 40 | …ships have b |

**Seen in Hatari** for the mine message, the ships-sunk message and the mission-complete message (see [screenshots/mission-complete.png](screenshots/mission-complete.png)); the oxygen message follows from the same limit.

## Code defects with no visible effect

### View Current's level-8 test always passes

*handle_menu_command, 0x10F1C (code at 0x11326); level_passthrough_stub, 0xEF6A*

Mission › View Current shows the orders as text unless the level is 8 or higher, in which case it calls `level_passthrough_stub` and shows the text only if that returns non-zero. `level_passthrough_stub` is a bare `rts`, so the "result" is whatever is left in D0, which is still the level (8 or 9). The text is therefore always shown. Only Mission › New Mission really plays the orders as Morse without text from level 8 *(start_mission)*.

**Seen in Hatari** at level 8: New Mission left the radio page blank, and View Current then showed "TO: GROWLER", "FROM: COMSUBPAC" and the orders.

### Lattice runtime: dcreat returns the file handle, not the file

*dcreat, 0x16918*

The C library's level 0 `dcreat` allocates a `DFILE`, creates the file with GEMDOS `Fcreate`, and stores the handle and the `_file_io` handler in the `DFILE`. But it returns with D0 still holding the GEMDOS handle (`return (DFILE *)handle;`), so the caller gets a small integer instead of the `DFILE *` and the `DFILE` itself is lost. `open()` calls it whenever a file has to be created (`O_CREAT` or `O_TRUNC` with no existing file), and the next read or write through that `UFB` would jump through a bogus pointer.

The game never gets there: it opens its files with `O_RAW|O_RDWR` and no create flag, so `open()` never calls `dcreat`. A missing `GAMEn` is still created, but by `dopen`, which falls back to `Fcreate` when `Fopen` fails on a read/write open and returns a proper `DFILE`. **Seen in Hatari:** with `GAME5` deleted, File › Game 5 › Save created a full 3,982-byte `GAME5`. The only route to `dcreat` is the start-up code's `>file` redirection of stdout to a new file, which `_main` opens with `freopen(..., "w")`.

### SetFPos: fsAtMark seeks from the start

*SetFPos, 0x2354*

The game's Macintosh-style `SetFPos` maps `fsAtMark` (stay where you are) to `SEEK_SET`, so it would seek to `pos` from the start of the file instead of staying put. `fsFromStart`, `fsFromLEOF` and `fsFromMark` map correctly. Every caller (`load_mission`, `read_mission_header`, `read_ship_slot`, `show_captains_log`) passes `fsFromStart`, so the wrong case is never used.

### The keyboard click is never restored

*main, 0x3166*

The game writes 0 to the system variable `conterm` (0x484) at startup, which turns off the key click, key repeat and the bell. It never writes the old value back (`main` is the only writer), so after quitting, the desktop keeps those off until the Control Panel or a reset sets them again.

**Seen in Hatari:** `conterm` was 7 (click, repeat and bell on) while TOS booted, 0 in the game, and still 0 on the desktop after File › Quit.

### Delays depend on the CPU speed

Some routines pause by counting to 6,000, 12,000, 16,000 or 400,000 in an empty loop, for example after saving a game. On an accelerated ST or a fast emulator the pauses are much shorter.

**Measured in Hatari** (8 MHz ST): the 400,000 loop in `start_mission` took 210 frames, 3.5 s at 60 Hz, about 70 cycles per count. So the others last about 0.05, 0.1 and 0.14 s.

### The Captain's Log counts from an uninitialised variable

*show_captains_log, 0x10774*

The function zeroes its other counters on entry but not `sunk_count` (stack slot −0x14), then adds one for every sunk ship. The count only decides whether "[press a key to continue]" is offered after ten lines (`shown < sunk_count + 1`), so with stack leftovers the prompt can appear after the last page, or not at all, letting more than ten lines run down the screen.

**Seen in Hatari:** with 25 sunk ships the log paged correctly (10, 10, 5 lines), so in that run the leftover value was harmless. The total at the bottom uses `shown`, not `sunk_count`, and is always right.

### Nine ports for an eight-entry list

*NewPort, 0x21F4; init_menus*

`init_menus` creates nine drawing ports, and `NewPort` appends each to `port_list`, which holds eight. The ninth pointer lands on the next global, `menu_hit_menu` (0x2BA4C). Nothing reads `port_list`, and `menu_hit_menu` is set before it is used, so nothing goes wrong.

### The square root is often one short

*isqrt, used by distance (0x6B06)*

`isqrt` finds the root by bisection and stops one step early for many perfect squares: it gives 398 for 399², 1,998 for 1,999² and 600 for 601². Every distance in the game goes through it, so a distance can come out one unit (÷ 10) short. The difference is too small to notice. **Seen in Hatari:** the detection scores logged by `tools/hatari_play.py detect` only match the formulas when the distance is worked out with the game's `isqrt`.

### Things created and never used

- `port_view_alt` and `port_lower_right` are set up by `create_and_set_port` *(0x45B0)* and never referenced again.
- `cursor_state` is set to `CURSOR_ARROW` by `init_toolbox` and `InitCursor` and never read.
- `ShipSlot.armed` (`ShipArmament`) is set by `ship_init` and never read; whether a ship attacks depends only on the Aggressive setting.
- Five empty functions are never called, and three bare `rts` stubs are called but do nothing: `level_passthrough_stub` and `swap_periscope_target_stub` (see above) and `resupply_step_hook_stub`.
- Two bytes of `g_sub_settings` are never used, and `torpedo_speed` has no dialog, so it is always 2.

## Data

- **Typos in `M`:** "DAMAGRF" and "CONSTRUCTIONON" appear in mission orders. Both are the ST's own: the Macintosh mission file, which `M` was made from, reads "DAMAGED" and "CONSTRUCTION ISLAND" ([formats/other-versions.md](formats/other-versions.md#m-the-missions)).
- **Mission 4 asks for a rescue but is a Destroy mission.** Its orders report the *Indianapolis* damaged and ask for survivors to be rescued in quadrant 16, but the header says Destroy (6 ships required, quadrant 19). Going to quadrant 16 does nothing; the mission is won by sinking ships. Mission 8 (*Nerka*) also mentions survivors, but its orders do end with "sink tanker", so Destroy fits. In the Macintosh version, which has the same orders, mission 8 is a Rescue mission in quadrant 13; the ST changed it to Destroy. Mission 4 is a Destroy mission there too.
- **Tankers are the softest targets only on the ST.** Every ST save gives tankers hull hardness 0 (the other classes 2), so a hit on a tanker does (9 − level) × 7 where it does × 5 on any other ship. The Macintosh saves give tankers 2, like the rest.
- **Orders and header quadrants disagree:** mission 3's orders name quadrant 13, its header 19 (harmless, as only Rescue and Mine missions read the quadrant). Mission 13's orders say "quadrant 9, 13 or 14", but only 14, the header's, counts for the rescue.
