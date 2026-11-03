# Bugs in Gato (Atari ST, 1986)

Every defect found in `GATO.PRG` 1.01 and its data files, each checked against the decompiled code in the Ghidra project. Offsets are into the program's text segment (Ghidra address − 0x10000). [MECHANICS.md](MECHANICS.md) describes the rules these bugs bend. Entries marked **Seen in Hatari** were also reproduced in the running game (Hatari, Atari ST with TOS 1.04).

## Bugs you notice in play

### Torpedo hit radius reads the wrong ship

*ship_contacts, 0x6CF0*

The hit radius is meant to depend on the target's angle on the bow: 50 bow-on or stern-on, rising to 200 for a beam shot. The sector is computed as

> ((ships[i].course − sub heading − look direction × 9,000 + 73,500) mod 36,000) ÷ 3,000

with `i` the **torpedo tube** loop counter, not the ship being checked. So:

- The radius depends on the course of whichever ship happens to sit in the slot numbered like the tube, and on where the periscope is looking. It has nothing to do with the target.
- Tubes 9 and 10 index `ships[9]` and `ships[10]`, past the end of the 9-slot ship table, and read whatever follows it in the game state.

The formula itself is the one `periscope_scan` uses to choose a ship's silhouette, which is probably where it was copied from.

### The periscope view is never sorted

*sort_by_distance, 0x1300E; swap_stub, 0xEF6E*

The ships in the periscope view are meant to be sorted by distance (`view_distance`) so they are drawn in depth order. The Shell sort's loops and comparisons are complete, but each swap is three calls to `swap_stub`, and `swap_stub` is a bare `rts`. Nothing is ever swapped, so the ships are drawn in slot order and a far ship can cover a near one.

### The periscope list can overrun

*periscope_scan, 0x12AD0; periscope_islands, 0x12D68*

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

*ship_contacts, 0x6D3A*

To resupply, the sub is meant to run within about 50° of the tender's course. Both headings are in hundredths of a degree, but the code works in degrees:

```c
rel_course = ((ship->course + 360) - sub->heading) % 360;   // or the mirror case
if (dist < 1000 && ship_class == SUB_TENDER && rel_course < 51 && ...)
```

The difference is up to ±35,999 and the signed remainder is often negative, which passes `< 51`. The test fails only when the sub's heading is between 0.01° and 3.09° off the tender's: in practice there is no heading condition, apart from that narrow blind spot when running almost parallel.

**Seen in Hatari:** with the sub placed 2,000 map units from the tender at eight different headings, every outcome matched this formula. The tender was steering between two courses, 134.00° and 139.20°, from tick to tick, so the sub resupplied whenever its heading was outside the blind spot of either one. At 136.20°, inside both, it did not resupply; at 90° off, or exactly on course, it did.

### Three different map scales

*periscope_islands, 0x12D68; mines_update, 0x4396*

Most of the program puts a chart pixel at 727 map units in x, which maps the 250,000-unit map onto 344 pixels of the patrol-area chart (`P.1`). Terrain (`island_at`), the sub's and the ships' dots and `plot_sub_on_chart` all divide by 727. Three places use a different number:

- **`periscope_islands` tests the sub's position with `x / 721`.** It then checks that pixel against `island_rects`, the zones from which each island's skyline can be seen. The sub therefore counts as further east than it is: by 1,250 map units at x = 150,000 and 2,080 at the eastern edge. In effect the eastern islands' visibility zones sit up to 3% of their width too far west. 721 matches no other constant in the program, so it is most likely a typo for 727.
- **`periscope_islands` converts the island's centre back to map units with × 720** (`(island_x − 22) * 72` in units ÷ 10). That places each island up to 2,156 map units west of where the chart shows it (the island in quadrant 5), and so turns its skyline's bearing by up to about 2° at the 60,000-unit viewing limit, more when close.
- **`mines_update` draws mine dots at `x10 / 72`**, i.e. x ÷ 720. A mine is drawn east of where it lies, by 2 pixels at x = 150,000 and 3.3 at the eastern edge, while the sub's dot uses 727, so a mine laid in the east appears a few pixels off the sub's track. **Seen in Hatari:** a mine laid at x = 91,500 (`x10` 9,150) was drawn at screen x 397, while the sub's track through the same point is at x 395.

None of these changes what a torpedo or mine hits: hits are worked out in map units. They only move what you see.

### The bottom row of the throttle gives double reverse

*click_slider, 0xFA58; PtInRect, 0x0AE4*

The throttle slider's click zone runs from y 7 to 53, and the game's `PtInRect` counts the bottom edge as inside (the Macintosh original does not). `click_slider` turns the click into a setting with `4 − (y − 11) ÷ 7`, which gives 4 down to −1 for the slider's six positions but **−2 for a click on the zone's bottom row**. Nothing clamps it: `sub_speed` multiplies by the setting, so the sub backs up at twice the reverse speed, and the knob is drawn one step below the slider's last position. The keys only click the six real positions.

**Seen in Hatari:** a click on screen row 193 (port row 53) sets `throttle.setting` to −2, one row higher gives −1. At −2 the speed needle settles at −495 and the readout shows −4; at −1 it settles at −247 and shows −2. The knob is drawn below the slot.

### Ships zigzag around their course

*ship_move, 0x603E*

Each move, a ship works out the course to its target in whole degrees and turns toward it by a fixed step: 2 × (Cruise Speed + 3) × `g_ship_dt` hundredths of a degree, where `g_ship_dt` is the frames since the last move (at most 20). The step is never cut down to the remaining difference, so the ship overshoots the target course, turns back the next move and overshoots again. It never settles: its course flips between two values one step apart, either side of the target.

At Cruise Speed 10 with `g_ship_dt` at 20 the step is 520, so a ship weaves 5.2° each way. At Cruise Speed 24 it is 1,080 (10.8°). Under Rapid Sub `g_ship_dt` is ten times larger and the step becomes 52° or more, so ships zigzag wildly and lose some of their headway. Everything that reads a ship's course sees the jitter: the periscope silhouette (chosen in 30° steps of the angle on the bow), the Radar Operator's report, the torpedo hit radius bug above, and the resupply heading test.

**Seen in Hatari:** the sub tender's course alternated between 134.00° and 139.20° at Cruise Speed 10, and between 98.80° and 103.20° (step 440) at Cruise Speed 8 (`tools/hatari_check.py`).

### A pool that runs out of names changes the ship's class

*assign_ship_name, 0x126D4*

Each ship class takes names from its own range of `SHIPLIST`. When the range is used up, the search carries on into the next class's range, wrapping from 88 to 0, and the ship then takes the **class of the name it got** (`class_of_shiplist_index`). Late in a campaign a mission's PT boat can turn up as a destroyer, or a freighter as a tanker.

### The Captain's Log prints dates from January to September wrongly

*captains_log, 0x10774*

The start-up date is stored as the number MMDD (`g_date`): 06/03 becomes 603. The log prints a sinking date by turning the number into text and taking characters 0–1 as the month and 2–3 as the day, which assumes four digits. For months 1–9 there are only three, so 603 prints as **"60-3 -1943"** instead of 06-03-1943. Only dates from October to December come out right.

**Seen in Hatari** with the date 06/03.

### Long alert texts are cut off

*alert, 0x829A*

`alert` puts its text on one line of a GEM `form_alert`, and the TOS 1.04 alert box shows at most 31 characters of a line. Four of the game's messages are longer:

| Text | Length | Shown as |
|---|---:|---|
| Your sub was destroyed by a mine | 32 | …destroyed by a min |
| Congratulations, mission complete | 33 | …mission complet |
| You expired due to the lack of oxygen | 37 | …the lack of o |
| Required number of ships have been sunk. | 40 | …ships have be |

**Seen in Hatari** for the mine message; the other three follow from the same limit.

## Code defects with no visible effect

### View Current's level-8 test always passes

*do_menu_command, 0x10F1C (code at 0x11326); stub_a, 0xEF6A*

Mission › View Current shows the orders as text unless the level is 8 or higher, in which case it calls `stub_a` and shows the text only if that returns non-zero. `stub_a` is a bare `rts`, so the "result" is whatever is left in D0, which is still the level (8 or 9). The text is therefore always shown. Only Mission › New Mission really plays the orders as Morse without text from level 8 *(start_mission)*.

### Lattice runtime: dcreat returns the file handle, not the file

*dcreat, 0x16918*

The C library's level 0 `dcreat` allocates a `DFILE`, creates the file with GEMDOS `Fcreate`, and stores the handle and the `_file_io` handler in the `DFILE`. But it returns with D0 still holding the GEMDOS handle (`return (DFILE *)handle;`), so the caller gets a small integer instead of the `DFILE *` and the `DFILE` itself is lost. `open()` calls it whenever a file has to be created (`O_CREAT` or `O_TRUNC` with no existing file), and the next read or write through that `UFB` would jump through a bogus pointer.

The game never gets there: it opens its files with `O_RAW|O_RDWR` and no create flag, so a save can only overwrite an existing `GAMEn`. The only route is the start-up code's `>file` redirection of stdout to a new file, which `_main` opens with `freopen(..., "w")`.

### SetFPos: fsAtMark seeks from the start

*SetFPos, 0x2354*

The game's Macintosh-style `SetFPos` maps `fsAtMark` (stay where you are) to `SEEK_SET`, so it would seek to `pos` from the start of the file instead of staying put. `fsFromStart`, `fsFromLEOF` and `fsFromMark` map correctly. Every caller (`load_mission`, `read_mission_header`, `read_ship_slot`, `captains_log`) passes `fsFromStart`, so the wrong case is never used.

### The keyboard click is never restored

*main, 0x3166*

The game writes 0 to the system variable `conterm` (0x484) at startup, which turns off the key click, key repeat and the bell. It never writes the old value back (`main` is the only writer), so after quitting, the desktop keeps those off until the Control Panel or a reset sets them again.

### Delays depend on the CPU speed

Some routines pause by counting to 6,000, 12,000, 16,000 or 400,000 in an empty loop, for example after saving a game. On an accelerated ST or a fast emulator the pauses are much shorter.

### The Captain's Log counts from an uninitialised variable

*captains_log, 0x10774*

The function zeroes its other counters on entry but not `sunk_count` (stack slot −0x14), then adds one for every sunk ship. The count only decides whether "[press a key to continue]" is offered after ten lines (`shown < sunk_count + 1`), so with stack leftovers the prompt can appear after the last page, or not at all, letting more than ten lines run down the screen.

**Seen in Hatari:** with 25 sunk ships the log paged correctly (10, 10, 5 lines), so in that run the leftover value was harmless. The total at the bottom uses `shown`, not `sunk_count`, and is always right.

### Nine ports for an eight-entry list

*NewPort, 0x21F4; init_menus*

`init_menus` creates nine drawing ports, and `NewPort` appends each to `port_list`, which holds eight. The ninth pointer lands on the next global, `menu_hit_menu` (0x2BA4C). Nothing reads `port_list`, and `menu_hit_menu` is set before it is used, so nothing goes wrong.

### Things created and never used

- `port_view_alt` and `port_lower_right` are set up by `new_port_set` *(0x45B0)* and never referenced again.
- `cursor_state` is set to `CURSOR_ARROW` by `init_toolbox` and `InitCursor` and never read.
- `ShipSlot.armed` (`ShipArmament`) is set by `ship_init` and never read; whether a ship attacks depends only on the Aggressive setting.
- Five empty functions are never called, and three bare `rts` stubs are called but do nothing: `stub_a` and `swap_stub` (see above) and `stub_b`.
- Two bytes of `g_sub_settings` are never used, and `torpedo_speed` has no dialog, so it is always 2.

## Data

- **Typos in `M`:** "DAMAGRF" and "CONSTRUCTIONON" appear in mission orders.
