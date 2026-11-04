# Gato screen layout (Atari ST)

Every window and on-screen element of `GATO.PRG`, with its rectangle, what draws it and what a click on it does. It is read from the port set-up (`init_menus`, `create_and_set_port`, `port_rects`), the rectangle tables (`init_game_ui_state`, `init_ship_avoidance_island_rects`), the redraw code (`redraw_all`, `redraw_port`, the `draw_*` routines) and the click handlers (`handle_content_click`, `click_control_panel` and below). Which key does what is in [CONTROLS.md](CONTROLS.md); the port list in [ANALYSIS.md](ANALYSIS.md#program-structure) is the short version of this file. Function names are followed by their text offset (Ghidra address − 0x10000), as in the other documents.

Screenshots of the running game are in [`screenshots/`](screenshots/).

**Conventions.** The game draws through a small QuickDraw look-alike (see [ANALYSIS.md](ANALYSIS.md#program-structure)). A `Rect` is stored `{top, left, bottom, right}`, but `SetRect` takes `(left, top, right, bottom)`, and this file writes every rectangle in that order, as **(left,top)–(right,bottom)**. `PtInRect` includes all four edges. Each port (`GrafPort`) has its own origin, the top left corner of its `portRect`: `MoveTo`, `LineTo`, `EraseRect`, `FillRect`, `InvertRect`, `CopyBits` and `DrawString` all add it. So most rectangles in the code are **port-local**. Where both are given, "screen" means the 640 × 200 medium-resolution screen. `CopyBits(src, dst, srcRect)` (0x2DBC) copies `srcRect` out of a 640 × 200 picture (`pic_main_screen` = `1.1`, `pic_map_screen` = `P.1`) to `dst` in the current port. `vro_cpyfm` on the ST takes the size from the source rectangle, so only `dst`'s top left corner counts *(VDI behaviour, not from the game's code)*.

## Screen layout

The screen is split into nine ports. `init_menus` (0xDC4E) creates them with `create_and_set_port` (0x45B0) from the static table `port_rects[9]` (0x19F78). There are no window frames: `FindWindow` (0x2286) returns `inMenuBar` for any click with v < 11 and `inContent` for the rest. `handle_content_click` (0xEF70) then works out the port by testing `port_rects` in a fixed order.

| `port_rects[]` | Port | Screen rect | Size | Shows | Drawn by (`redraw_port`, 0xB8BC) | Click |
|---|---|---|---|---|---|---|
| — | `screen_port` | (0,0)–(640,200) | | menu bar, full-screen pages | `DrawMenuBar` (0x502) | v < 11: menu bar |
| 0 | `port_instruments` | (0,11)–(247,74) | 248 × 64 | radar scope; depth, speed and heading readouts | `1.1` background, `radar_draw_scope`, `draw_dial_digits` × 3 | Radar report (`sonar_report`) |
| 1 | `port_minichart` | (248,11)–(385,74) | 138 × 64 | quadrant chart | `draw_quadrant_chart` | map screen |
| 2 | `port_damage` | (386,11)–(639,74) | 254 × 64 | sub silhouette, compartment list, 10 damage lamps | `1.1` background, `draw_damage_panel` × 14 | Exec report (`xo_report`) |
| 3 | `port_view` | (0,75)–(639,139) | 640 × 65 | periscope or bridge view | `draw_view_background` | periscope ↔ bridge (to the bridge only shallower than 15 ft) |
| 4 | `port_panel` | (0,140)–(639,199) | 640 × 60 | control panel | `1.1` background, `draw_control_panel` | `click_control_panel` |
| 5 | `port_map` | (248,11)–(639,140) | 392 × 130 | patrol-area chart (map screen only) | `draw_patrol_chart` | back to the main screen |
| 6 | `port_view_alt` | (0,75)–(639,139) | | never used | | |
| 7 | `port_mine_control` | (0,75)–(247,140) | 248 × 66 | mine-control panel (map screen only) | `P.1` art, mine lamps, `redraw_mines_left` | `toggle_tube_load_from_click` |
| 8 | `port_lower_right` | (248,70)–(639,199) | | never used | | |

Main screen (`g_map_mode == MAIN_SCREEN`):

```
x=0                         248            386                         639
y=0   +------------------------------------------------------------------+
      |  Desk  File  Game  Reports  Settings  Mission  Special  (menu bar) |
y=11  +---------------------------+--------------+---------------------------+
      | ( radar )   Depth   [   ] |  quadrant    |  sub silhouette           |
      | ( scope )   Speed   [   ] |  chart       |  o Control Room  o Engine |
      |             Heading [   ] |  (blue)      |  o Periscope ... o Aft T. |
y=74  +---------------------------+--------------+---------------------------+
y=75  |                 periscope / bridge view (sky, sea, ships)            |
y=139 +------------------------------------------------------------------+
y=140 | (Depth) (Speed) (Heading) | Batt/Fuel  Charge | A |   ^   | compass  [peri] |O|
      |  3 dials, centres x 54,   | doors, 10 tubes,  | . | < o > |-----------------|2|
      |  149, 244                 | torpedo count     | R |   v   | Batt Off Diesel | |
y=199 +------------------------------------------------------------------+
                                297               415 421 454   543 546   587 608 610-621
```

Map screen (`g_map_mode == MAP_SCREEN`, key `M` or a click on the quadrant chart). `port_map` covers the quadrant chart, the damage panel and the right part of the view, and `port_mine_control` covers the left part of the view. The instruments and the control panel stay. `redraw_all` (0xB7E4) redraws whichever set is showing.

```
y=11  +---------------------------+------------------------------------------+
      |  instruments (unchanged)  |                                          |
y=74  +---------------------------+      patrol-area chart (port_map)        |
y=75  |  MINE CONTROL  1..5       |      20 quadrants, islands, traces       |
      |                6..10      |                                          |
      |  MINES LEFT [  ]          |                                          |
y=140 +---------------------------+------------------------------------------+
      |                     control panel (unchanged)                       |
```

`port_map` and `port_mine_control` both include row 140, the panel's top row. `handle_content_click` tests the panel first, so a click there goes to the panel.

The view is double-buffered: everything in it is drawn into `back_screen` (a second 32 KB screen made the logical screen with `Setscreen`), then `copy_mfdb(&screen_mfdb, &back_screen, port_rects + 3)` copies rows 75–139 to the visible screen. Between drawing steps the code switches back to the physical screen to run `radar_update`, so the sweep keeps turning (`draw_view_background` 0x75E6, `draw_periscope_view` 0x1310A).

### Menu bar

Rows 0–10 of `screen_port`. `DrawMenuBar` (0x502) draws the titles at baseline y = 9, starting at x = 15. Each title is given 10 pixels per character (the titles have a leading space), so the title rectangles are (left,0)–(left + 10 × length,10):

| Menu | Title rect x |
|---|---|
| Desk | 15–65 |
| File | 65–115 |
| Game | 115–165 |
| Reports | 165–245 |
| Settings | 245–335 |
| Mission | 335–415 |
| Special | 415–495 |

The code never sets a font or text size (there is no `vst_height` or `vst_point` call, and the `gl_wchar` that `init_toolbox` gets from `graf_handle` is never read), so the titles are in the default system font, 8 pixels wide in medium resolution, and are spaced out with gaps between them (not a number in the code, but measured on a Hatari screenshot: the letters of "Desk" start at x 24, 32, 40 and 48). `track_menu_bar` (0x24FE) inverts the title under the mouse. `pull_down_menu` (0x26C4) saves the area (title left, 11)–(title left + 160, 11 + 8 × items) to `menu_save_mfdb`, erases it and lists the items 8 pixels apart from baseline y = 18. Shortcut letters go at title left + 150. Disabled items and separators are drawn with text effect 2 (light). The item under the mouse is inverted over the rows (left, 12 + 8n)–(right, 19 + 8n), or 11–19 for the first item. A click below row 11 picks it, and the saved area is copied back.

## Control panel (`port_panel`, screen y 140–199)

`redraw_port` copies the panel's background from `1.1` at the same position (`port_rects[4]`), then `draw_control_panel` (0x7A08) draws the moving parts. The pictures of lit buttons come from `P.1` (top left corner, see `images/P.1.png`). Unlit ones come from `1.1` (the panel artwork itself).

All rectangles in this section are panel-local: add 140 to y for screen coordinates.

### How a click is routed

`click_control_panel` (0xF1DC) converts the click to panel coordinates and tests the five `panel_zones` set by `init_game_ui_state` (0xD21C). If zones overlap, the last match wins.

| Zone | Rect (local) | Screen | Handler |
|---|---|---|---|
| 0 | (297,25)–(415,53) | (297,165)–(415,193) | `handle_torpedo_panel_click` (0xF2B0): door buttons and tubes |
| 1 | (421,7)–(452,53) | (421,147)–(452,193) | `set_throttle_from_click` (0xFA58): throttle |
| 2 | (454,7)–(543,53) | (454,147)–(543,193) | `click_rudder_planes` (0xF936): helm cross |
| 3 | (546,7)–(599,30) | (546,147)–(599,170) | `handle_periscope_control_click` (0xF4CC): periscope button and look-direction compass |
| 4 | (546,31)–(599,53) | (546,171)–(599,193) | `click_power_buttons` (0xF670): Batt / Off / Diesel |

A click anywhere else on the panel does nothing: on the dials, the Batt/Fuel/Charge/Damage row above the tubes, or the O2 gauge. The zones cut some buttons short. Tubes 7 and 8 (y 22–29) respond only on rows 25–29 and tubes 4–6 (y 49–56) only on rows 49–53. The periscope button (587,3)–(608,29) responds only where it overlaps zone 3, x 587–599 and y 7–29.

**Keys** go through `handle_game_key` (0xFCDA). `handle_event` (0x530A) sets the port to `port_panel` first, and the key handler calls the same click routine with a fixed point in panel coordinates. It calls the routine directly, without the zone test, so the point needn't lie inside a zone. The points are listed in the tables below.

### Elements

| Element | Rect (local) | Drawn by | Click / key |
|---|---|---|---|
| Depth dial | centre (54,30), needle length 20 | `draw_round_gauge` (0x45FA) / `draw_dial_needle` (0x8AE6) | — |
| Speed dial | centre (149,30) | same | — |
| Heading dial | centre (244,30) | same | — |
| Broken-gauge picture | `pic_cracked_gauge` (`C1.GEX`) at its frame + (20,15) depth, (114,15) speed, (208,15) heading | `redraw_port`, `draw_damage_panel` | drawn while system 4 / 3 / 5 is damaged; the needle and readout of that gauge are then no longer drawn |
| Battery lamp | (298,4)–(311,11) | `draw_level_readout` (0x748C) | lit (red dot from `P.1`) while `battery.value` < `low_level` (50,000) |
| Battery figure | box (339,4)–(369,11), text at (339,10) | `update_level_readout` (0x8BB8) → `draw_level_readout` | `battery.value / 1000`: 1,000 when full |
| Fuel lamp | (298,13)–(311,20) | `draw_level_readout` | lit while `fuel.value` < 50,000 |
| Fuel figure | box (339,13)–(369,20), text at (339,19) | `update_level_readout` | `fuel.value / 1000`: 400 when full |
| "Charge" box | (370,4)–(415,11) = `power_flash.rect` | `flash_button` (0x4C40) | inverted in red while the diesels charge the battery |
| "Damage" box | (370,13)–(415,20) = `damage_flash.rect` | `flash_button` | inverted in red when a damage lamp is lit |
| Stern door button | `stern_doors_rect` (300,26)–(321,35) | `draw_tube_panel` (0x48EC) | toggles `stern_open` unless system 6 is damaged; key `-` = (305,30) |
| Bow door button | `bow_doors_rect` (300,44)–(321,53) | `draw_tube_panel` | toggles `bow_open` unless system 7 is damaged; Esc = (305,45) |
| Tubes 1–10 | `tube_rects[n]`, see below | `draw_tube_panel`, `draw_tube_button` (0x7FE8), `launch_torpedo` (0x465A) | fire the tube (`handle_torpedo_panel_click`): only with the doors at that end open and the sub shallower than 60 ft |
| Torpedo count | box (387,22)–(414,37), text at (394,32) | `draw_torpedo_count` (0x4774) | — |
| Throttle slider | zone (421,7)–(452,53); knob (435,y)–(450,y+4) | `draw_throttle_knob` (0x7DA8) | setting = 4 − (v − 11) ÷ 7 |
| Helm cross | see below | `draw_helm_buttons` (0x7B34) | rudder and dive planes |
| Look-direction compass | picture at (547,8)–(583,26) | `draw_periscope_direction_indicator` (0x47EA) | colour hit test, see below |
| Periscope button | `periscope.button` (587,3)–(608,29); picture at (587,9)–(608,25) | `draw_periscope_lamp` (0x4BA0) | raise/lower; Shift+K = (600,15) |
| Batt / Off / Diesel buttons | `power.buttons[0..2]` (548,33)–(560,40), (548,40)–(560,47), (548,47)–(560,54) | `draw_power_buttons` (0x4CEA) | row = (v − 31) ÷ 9 |
| Oxygen marker | (613, 4 + b)–(620, 10 + b), b = (100,000 − `oxygen.value`) ÷ 2,777 | `draw_oxygen_bar` (0x3CEA) / `draw_oxygen_gauge` (0x3C68) | — |
| Oxygen lamp | `oxygen.lamp_rect` (610,46)–(621,53) | `draw_oxygen_bar` | lit at `oxygen.value` ≤ 10,000 |

The Rects in `Dial`, `LevelGauge`, `OxygenGauge`, `Periscope`, `PowerPanel` and `Flash` are not set by the code. They are part of the sub record and come from the save game (`GAME0` and every slot hold the same values, see [FORMATS.md](FORMATS.md)). The rest are set by `init_game_ui_state`.

**Dials.** The needle angle is `value × 360 ÷ max + 270` degrees (`draw_round_gauge`, `draw_dial_needle`). `draw_needle` (0x4D62) draws from the centre to (x + 2 × len × cos, y + len × sin), so 0 points straight up and the needle turns clockwise. Horizontal lengths are doubled to make up for medium resolution's tall pixels: a length-20 needle reaches 40 pixels sideways and 20 up or down. Needles are drawn in XOR mode: the old one is drawn again to erase it.

| Dial | Field | `max` (one turn) | Painted scale on `1.1` |
|---|---|---|---|
| Depth | `sub.depth` | 40,000 = 400 ft | 0, 100, 200, 300 |
| Speed | `sub.speed` | 2,000 | 0, 5, 10, 15 |
| Heading | `sub.heading` | 36,000 = 360° | 0, 90, 180, 270 |

`max`, the centre (`x`, `y`) and `needle_length` also come from the save. `update_gauges` (0x89D2) redraws a dial when its angle changes and its readout (`draw_dial_value`) when `value / 100` changes, the battery and fuel figures when `value / 1000` changes, and the oxygen marker when `value / 2857` changes.

**Tubes.** Tubes 7 and 8 are in the top row, 9 and 10 below them, 1–3 in the third row and 4–6 in the bottom row. The bow tubes are next to the bow door button and the stern tubes next to the stern door button.

| Tube | Rect (local) | Key | Key point |
|---|---|---|---|
| 1 | (326,40)–(354,47) | `1` | (330,42) |
| 2 | (356,40)–(384,47) | `2` | (358,42) |
| 3 | (386,40)–(415,47) | `3` | (389,42) |
| 4 | (326,49)–(354,56) | `4` | (330,49) |
| 5 | (356,49)–(384,56) | `5` | (358,49) |
| 6 | (386,49)–(415,56) | `6` | (389,49) |
| 7 | (326,22)–(354,29) | `7` | (330,28) |
| 8 | (356,22)–(384,29) | `8` | (360,27) |
| 9 | (326,31)–(354,38) | `9` | (330,35) |
| 10 | (356,31)–(384,38) | `0` | (358,35) |

`draw_tube_panel` erases each tube box and writes its number at left + 12, or left + 8 for tube 10. A mine-loaded tube shows `M` at left + 4. All labels sit on baseline bottom − 1. A tube that is still running (`run_time` ≥ 1) is filled blue instead, which `launch_torpedo` also does when it fires. When the run ends, `torpedo_update` (0x4264) redraws the box with `draw_tube_button`, which puts the number, or `M`, at left + 9 (`M` at left + 3 for tube 10). So the numbers of tubes 1–9 shift 3 pixels left after their first shot, and tube 10's 1 pixel right. The door buttons show `door_button_lit` from `P.1` (11,3)–(32,14) when open and `door_button_unlit` from `1.1` (300,166)–(321,175) when closed.

**Throttle.** `set_throttle_from_click` sets `throttle.setting = 4 − (v − 11) ÷ 7` (C division, rounding toward zero). The knob is the `P.1` picture (15,29)–(30,33), copied to (435, 11 + 7 × (4 − setting)). The old knob is erased with the `1.1` artwork from the same place, 140 rows lower.

| Setting | Painted label | Target speed | Knob top (local) | Rows that select it | Key, key point |
|---|---|---|---|---|---|
| 4 | A | 1,980 | 11 | 7–17 | `Y` (360,14) |
| 3 | F | 1,485 | 18 | 18–24 | `T` (360,20) |
| 2 | 2 | 990 | 25 | 25–31 | `R` (360,26) |
| 1 | 1 | 495 | 32 | 32–38 | `E` (360,35) |
| 0 | S | 0 | 39 | 39–45 | `W` (360,42) |
| −1 | R | −495 | 46 | 46–52 | `Q` (360,48) |

The painted labels A, F, 2, 1, S, R are read from `1.1`. The target speed is setting × 495 (`sub_speed`, 0x3766), before the drag for electric drive (−50%), open doors at the moving end (−10%) and a raised periscope below 14 ft (−5%); the dial's full turn is 2,000. The PC manual's command list (page 3) has the same six throttle commands in the same order: F1 "All ahead flank", F3 "All ahead full", F5 "All ahead ⅔", F7 "All ahead ⅓", F9 "All stop", F10 "All back (Reverse)". So F is Full, 2 and 1 are ⅔ and ⅓ (on the ST the steps are even quarters, not thirds), S is Stop and R is Reverse; A is flank *(inferred: no manual explains the letter. The Atari 8-bit manual lists "All ahead flank (top speed)" first among the same orders, and F is taken by Full, so "All ahead flank" is the likely reading; see [ANALYSIS.md](ANALYSIS.md#manual))*. Row 53, the zone's bottom row, gives (53 − 11) ÷ 7 = 6 and so **throttle −2**. `sub_speed` multiplies the setting by 495 without a range check, so a click on that one row gives double reverse speed, and the knob is drawn at y = 53, below the slot. Seen in Hatari: the readout shows −4 instead of −2.

**Helm cross.** `init_game_ui_state` keeps three sets of rectangles: where a click counts (`helm_*_rect`), where the picture goes (`helm_*_pos`), and the lit picture in `P.1` (`helm_*_lit`) and unlit picture in `1.1` (`helm_*_unlit`).

| Button | Click rect (local) | Drawn at | Effect | Key, key point |
|---|---|---|---|---|
| Up | (483,8)–(512,21) | (481,9)–(516,24) | `PLANES_UP` unless system 13 is damaged | `i` (490,15) |
| Down | (484,40)–(513,52) | (481,38)–(516,53) | `PLANES_DOWN` unless system 13 is damaged or aground | `,` (490,45) |
| Left | (455,22)–(478,39) | (456,22)–(484,39) | `RUDDER_LEFT` unless system 12 is damaged | `j` (460,25) |
| Right | (517,23)–(543,39) | (513,22)–(543,39) | `RUDDER_RIGHT` unless system 12 is damaged | `l` (520,25) |
| Centre | (487,26)–(509,36) | (485,25)–(512,37) | centres whichever of rudder and planes is intact | `k` (490,30) |

`draw_helm_buttons` lights the arrow for the current planes and rudder setting, and lights the centre button only when both are centred.

**Power buttons.** `click_power_buttons` ignores the x coordinate and takes the row as (v − 31) ÷ 9: rows 31–39 give Electric (0), 40–48 Off (1), 49–53 Diesel (2). The keys use x = 460, outside the zone: `b` (460,35), `o` (460,45), `d` (460,55). The conditions for each mode are in [CONTROLS.md](CONTROLS.md#speed-and-power). `draw_power_buttons` copies the unlit lamp from `1.1` (298,153)–(311,160) onto all three button rects, then the lit one from `P.1` (44,18)–(57,25) onto the button for `power.mode`.

### Periscope button and compass: the colour hit test

`handle_periscope_control_click` (0xF4CC) first checks the periscope button. If the click is inside `periscope.button` and the periscope (system 0) is intact, it toggles `periscope.up`, redraws the button with `draw_periscope_lamp` and redraws the view. `draw_periscope_lamp` takes the down picture from `P.1` (192,32)–(213,48) and the up picture from (166,32)–(187,48).

Otherwise the click goes to the compass. The compass is not divided into rectangles. Instead the code looks up the colour of a **hidden hit map** in `P.1`: the four-coloured compass at the left edge of `P.1`, at around (0,62)–(53,85), red at the top and bottom and blue at the sides. The click point is moved by (h − 546, v + 55), so zone 3 lands on that picture. `Setscreen` makes `P.1`'s buffer the logical screen for a moment, and `v_get_pixel` reads the pixel there:

| Pixel value / VDI colour index under the click | Extra test (in `P.1` coordinates) | Direction | Key, key point (panel) → `P.1` point |
|---|---|---|---|
| 2 (red) / index 3 | v < 72 | `LOOK_AHEAD` | Shift+I (567,12) → (21,67) |
| 2 (red) / index 3 | v > 72 | `LOOK_ASTERN` | `<` (567,22) → (21,77) |
| 1 (blue) / index 2 | h < 21 | `LOOK_PORT` | Shift+J (558,17) → (12,72) |
| 1 (blue) / index 2 | h > 21 | `LOOK_STARBOARD` | Shift+L (577,17) → (31,72) |

The pixel value must be 1 or 2 first, then the VDI index picks the axis. Black or white pixels, and the exact centre lines h = 21 and v = 72, change nothing. If the direction changed, `draw_periscope_direction_indicator` copies one of four compass pictures from `P.1` to (547,8)–(583,26): ahead (168,6)–(204,24), starboard (234,6)–(270,24), astern (300,6)–(336,24), port (366,6)–(403,24). The view is then redrawn. A damaged periscope skips the button test, so a click on the button then falls through to the hit map, where it finds nothing; the look direction can still be changed.

## Instruments (`port_instruments`, screen (0,11)–(247,74))

Background: `1.1`'s own pixels at the same place: the round scope and three boxes labelled Depth, Speed and Heading. Coordinates below are local: add 11 to y for screen coordinates.

| Element | Where (local) | Shows | Drawn by |
|---|---|---|---|
| Radar scope | centre (60,32); sweep line length 23 (46 px sideways) | sweep and echo dots | `radar_update` (0x4EB4), `radar_draw_scope` (0x504A), `update_ship_radar_echo` (0x5128) |
| Depth readout | text at (197,17); erased box `depth.text_rect` (194,11)–(226,18) | `depth.value / 100` = feet | `draw_dial_value` (0x8A80) → `draw_dial_digits` (0x7432) |
| Speed readout | text at (197,34); box (194,27)–(226,35) | `speed.value / 100` | same |
| Heading readout | text at (197,52); box (194,45)–(226,53) | `heading.value / 100` = degrees | same |

`draw_dial_digits` draws one dial's digital readout (it was called `draw_radar_range` in earlier versions of the project). A readout is skipped while its gauge (system 4, 3 or 5) is damaged.

**Radar scope.** It runs only while system 2 is intact and the sub is shallower than depth 4,600. Crossing 4,600 switches it on or off and redraws the scope. The sweep line advances by the frames elapsed since the last update (at most 20) in degrees: one degree per frame. The old line is erased and the new one drawn in XOR. The display is **head-up**. For a ship within distance 3,500 (in the ÷ 10 coordinates `x10`/`y10`, so 35,000 map units), the angle is (bearing − sub heading + 270) mod 360, so a ship dead ahead shows straight above the centre. The echo is placed at

> echo_x = 60 + cos(angle) × dist ÷ 73.59, echo_y = 32 + sin(angle) × dist ÷ 147.19

so the 3,500 limit lands at about 48 pixels sideways and 24 up or down, just outside the 46 × 23 sweep. Echoes are XOR dots that last 110 frames (`echo_timer`), and each sounds a ping.

## Damage panel (`port_damage`, screen (386,11)–(639,74))

The background is `1.1`: a submarine silhouette across the top and the compartment names in two columns. `draw_damage_panel` (0x5B0E) puts a lamp in front of each name. It copies the red dot `lamp_lit` from `P.1` (44,6)–(57,13) when the system is damaged, and the unlit lamp from `1.1` otherwise. The lamps are drawn only on the main screen. Local rect, then screen rect:

| Lamp (label on `1.1`) | Systems | Local | Screen |
|---|---|---|---|
| Control Room | 1, and 3, 4, 5, 8 | (8,25)–(21,32) | (394,36)–(407,43) |
| Periscope | 0 | (8,32)–(21,39) | (394,43)–(407,50) |
| Fuel Tank | 9 | (8,39)–(21,46) | (394,50)–(407,57) |
| Dive Planes | 13 | (8,46)–(21,53) | (394,57)–(407,64) |
| Forward Torpedo | 7 | (8,53)–(21,60) | (394,64)–(407,71) |
| Engine Room | 11 | (150,25)–(163,32) | (536,36)–(549,43) |
| Radar | 2 | (150,32)–(163,39) | (536,43)–(549,50) |
| Battery | 10 | (150,41)–(163,46) | (536,52)–(549,57) |
| Rudder | 12 | (150,46)–(163,53) | (536,57)–(549,64) |
| Aft Torpedo | 6 | (150,53)–(163,60) | (536,64)–(549,71) |

The speed, depth and heading gauges (3, 4, 5) and the radio (8) have no lamp of their own. They share the Control Room lamp, which is lit while any of systems 1, 3, 4, 5 or 8 is damaged (**seen in Hatari**: gunfire that broke the speed gauge lit the Control Room lamp and drew the cracked speed dial). The Battery lamp's rect is (150,41)–(163,46), 5 rows high, where the pattern of the other rows gives (150,39)–(163,46). The "Battery" label on `1.1` is on the same row as "Fuel Tank", whose lamp is (8,39)–(21,46). It makes no difference on screen: **seen in Hatari** (TOS 1.04), the lit Battery lamp's red dot covers screen rows 52–55, exactly like the Fuel Tank lamp's, and doesn't touch the Rudder lamp. `CopyBits` passes `vro_cpyfm` a destination of a different size from the 14 × 8 source (`lamp_lit` (44,6)–(57,13)), and the VDI evidently places the copy so that the two rects with the same bottom edge, 46, come out on the same rows *(inferred from the screenshot; the VDI's rule isn't in the game's code)*. Each lamp that lights also sets `damage_flash` to `FLASH_ON`, which inverts the "Damage" box on the control panel in red. System numbers are the `DamageSystem` values in `gato.h`. `damage_subsystem` (0x5946) marks a system and calls `draw_damage_panel`.

## The view (`port_view`, screen (0,75)–(639,139))

`g_periscope_mode` is `VIEW_PERISCOPE` or `VIEW_BRIDGE`. Both views show the same thing: the sea around the look direction `periscope.direction` (ahead, starboard, astern or port, i.e. heading + 90° × direction). The periscope adds a crosshair and the round frame. Coordinates are local, 640 × 65: add 75 to y for screen coordinates.

**Background** (`draw_view_background`):

| Case | Drawn |
|---|---|
| Bridge | `draw_sky` + `draw_sea` |
| Periscope up and system 0 intact | `draw_sky` + `draw_sea` + `draw_crosshair` + the four frame masks (there is no depth test here: below 50 ft the horizon is 0, so this is all sea) |
| Periscope down or damaged | whole view (0,0)–(639,64) filled with blue pattern `PAT_SHADE_4`, then the masks |

- **Horizon:** `g_status.horizon_y`, set by `sub_depth` (0x3F80) while the dive planes are moving: `50 − (depth − 4,500) × 50 ÷ 500`. It is 50 at 45 ft or shallower and falls to 0 at 50 ft. Diving below 50 ft sets it to 0, so the whole view is sea. Rising from below 50 ft, the formula is not clamped at 0 and gives a negative value, which also shows only sea.
- **Sky** (`draw_sky`, 0x8154): rows 0 to `horizon_y − 1`. By day it is filled white, then the blue `PAT_SHADE_4` pattern is laid over it in transparent mode, giving a light dither. At night it is solid black.
- **Sea** (`draw_sea`, 0x7E28): rows `horizon_y` to 64, solid blue.
- **Crosshair** (`draw_crosshair`, 0x7290), periscope only, black by day and white at night: two horizontal bars on row 35 (x 267–306 and 323–362), a vertical bar x = 315 from row 22 to 30, a short bar on row 26 from x 307 to 322, and tick marks at x = 292 and 336 (rows 32–38) and x = 280 and 348 (rows 33–37). The crosshair's centre gap is x 307–322, a few pixels left of x = 319, where a target at bearing 0 is drawn.
- **Round frame** (`draw_view_mask_1`–`4`, 0x1361A, 0x13C7C, 0x142F8, 0x1499C): runs of black horizontal lines drawn with `v_pline` in screen coordinates, which round off the four corners. Top left x 0–94, screen rows 75–107; bottom left rows 108–140; top right x 545–639; bottom right (`draw_view_mask_4`), which then draws two **white** vertical lines at x = 0 and x = 639, rows 75–140. The bottom masks also draw screen row 140, the panel's first row. That row is invisible when the view comes from `back_screen`, because only rows 75–139 are copied; `damage_subsystem` draws the masks straight to the screen.

**Ships and islands** (`collect_visible_ships` 0x12AD0, `collect_visible_islands` 0x12D68, `draw_periscope_view` 0x1310A). Each tick the game collects the objects in view in `view_object`, `view_bearing` and `view_distance` (10 entries each; `view_count` is not checked against that, see [BUGS.md](BUGS.md#the-periscope-list-can-overrun)):

- ships within distance 3,150 (in ÷ 10 units, i.e. 31,500 map units), only while the periscope is up, intact and shallower than 5,100 (51 ft), or on the bridge (`collect_visible_ships`); islands within 6,000 whose `island_rects` zone holds the sub (`collect_visible_islands`);
- relative bearing b = (bearing − (heading + 90° × direction)) mod 360, accepted when 0 ≤ b ≤ 45 or 271 ≤ b ≤ 359 (stored as b − 360). The test is lopsided: objects up to 89° to the left are accepted but drawn off the left edge, where the port clips them, and they still take one of the 10 slots *(from the code)*;
- a ship's picture is `view_pictures[class × 12 + aspect]`, aspect = ((ship course − sub heading − 9,000 × direction + 73,500) mod 36,000) ÷ 3,000, the angle on the bow in 30° steps. An island is `VIEW_ISLAND_Q2 + n`.

Each picture is drawn with `DrawPicture` into this rectangle:

| | Formula (`draw_periscope_view`) |
|---|---|
| width w, height h | the picture's `frame.right`, `frame.bottom`; × 4 for islands |
| distance d > 1,600 | w, h × 1,600 ÷ d, then × 1,600 ÷ d again (size ∝ 1 ÷ d²) |
| d ≤ 1,600 | w, h × 1,600 ÷ d (size ∝ 1 ÷ d) |
| final size | the result ÷ 4 |
| left | 319 + b × 319 ÷ 45 − width ÷ 2: bearing −45° → x 0, 0° → 319, +45° → 638 |
| bottom | `horizon_y`: every object stands on the horizon |

The list is meant to be drawn far to near, but it is never sorted ([BUGS.md](BUGS.md)), so it is drawn in reverse collection order. Before the objects, `draw_periscope_view` repaints the whole view white, then sky and sea. `ship_hit` (0xC468) uses the same placement for the hit animation: a blue water column rising from the horizon, white lines as it falls back, and, if the ship sinks, 30 red lines from the waterline. It redraws the masks whenever the column reaches x < 94 or x > 545.

**Sub lost.** `show_sub_lost` (0xC2AE, called from `mission_tick`) is the game-over wipe. It returns to the main screen and the periscope view, draws the crack `pic_cracked_view` (`C2.GEX`) into the view at its frame + (50,15), then draws a dotted line (`0xAAAA`, blue, `MD_ERASE` mode) across every row of the screen from 199 up to 0, with a delay loop after each line, so the picture dissolves from the bottom up.

## Charts

The map is 250,000 × 200,000 units, 5 × 4 quadrants of 50,000. y grows southward, and quadrant 1 is the south-west corner ([MECHANICS.md](MECHANICS.md#the-map)). For the chart the quadrant number is `x10 ÷ 5000 + 1 + (3 − y10 ÷ 5000) × 5`.

### Quadrant chart (`port_minichart`, screen (248,11)–(385,74))

`draw_quadrant_chart` (0xB01E) shows only the quadrant the sub is in. `redraw_port` passes it that quadrant, and `sub_move_position` (0x3904) redraws it when the sub crosses into another quadrant.

- Background: `1.1`'s blue box at the same place.
- Island: in the 12 island quadrants, the island seen from above, drawn at full size at its frame + an offset (table below). A dotted ellipse is drawn round it in XOR, centred on the picture, with radii (width ÷ 2 + 10, height ÷ 2 + 5).
- Scale marks every 10,000 units, in white: pairs of 2-pixel-wide ticks at x = 27, 54, 81 and 108 on the top edge (rows 0–2) and the bottom edge (rows 61–63), and ticks at y = 13, 26, 39 and 52 on the left edge (x 0–4) and the right edge (x 132–136).
- Position: **(x mod 50,000) ÷ 368, (y mod 50,000) ÷ 794**, which puts 50,000 units across 136 × 63 pixels.

| Drawn here | Condition | By |
|---|---|---|
| Sub's track, white dot every move | always | `sub_move_position` |
| Ship dots, white | level < 6, or the subtender; computed relative to the sub's quadrant, so ships in other quadrants fall outside the port and are clipped | end of `ship_move` (0x603E) |
| Position marker | key `G` (the sub), `S` (the tender, only in your quadrant) | `plot_sub_on_chart` (0x105E8) |

`plot_sub_on_chart` draws three XOR ellipses of radius (2,1), (6,3) and (10,5) round the point, then the same three again in reverse order. The second pass erases the first, so the marker is a short blink that leaves nothing behind.

### Patrol-area chart (`port_map`, screen (248,11)–(639,140))

`draw_patrol_chart` (0xA662):

- The two 20-pixel-wide dithered side strips from `P.1` (248,70)–(268,199) and (619,70)–(639,199) go to local x 0–19 and 371–391.
- The sea, local (20,1)–(370,128), is filled solid blue.
- Grid: a solid white line along row 0. Dotted rows (`0xAAAA`) at y = 32, 64, 96 and 128. Solid columns at x = 90, 160, 230, 300 and 370, plus one at x = 440 that falls outside the port and is clipped. This gives 5 columns of 70 pixels from x = 20 and 4 rows of 32 pixels.
- The 12 islands are drawn at half size: the rectangle is (frame.left + dx, frame.top + dy)–(frame.right ÷ 2 + dx, frame.bottom ÷ 2 + dy).
- Position: **x ÷ 727 + 22, y ÷ 1,590**. This scale doesn't quite match the grid. Quadrant edges fall at x = 22, 90.8, 159.6, 228.3, 297.1 and 365.9 against the drawn lines at 20, 90, 160, 230, 300 and 370, and at y = 31.4, 62.9, 94.3 and 125.8 against 32, 64, 96 and 128.

| Drawn here (map screen only) | Condition | By |
|---|---|---|
| Sub's track, white dot every move | always | `sub_move_position` |
| Ship dots, white | level < 3, or the subtender; only if x < 370 | `ship_move` |
| Armed mines, XOR dot at `x10 ÷ 72 + 22, y10 ÷ 159` (x ÷ 720, see [BUGS.md](BUGS.md#three-different-map-scales)) | level < 3 | `mines_update` (0x4396) |
| Position marker | keys `G`, `S` (`S` for the tender anywhere) | `plot_sub_on_chart` |

**The hidden terrain map.** The coloured island picture in `P.1`'s lower right, (248,70)–(639,199), is **never copied to the screen**, apart from its two side strips. It is the terrain map: `island_at` (0xA5B8) reads its pixel at (X + 248, Y + 70), where X, Y is the patrol-chart position above. So the hidden map has the same local coordinates as `port_map`: `P.1` (248,70)–(639,199) is port-local (0,0)–(391,129), which is also where the side strips are copied from. VDI index 3 (red, the outlines) is `TERRAIN_SHOAL`, 0 (black) `TERRAIN_LAND`, and 1 or 2 is water. The islands you see are the vector pictures, placed by the offsets below. **They line up with the hidden bitmap:** laid over a Hatari screenshot of the map screen, every pixel of the 12 drawn islands falls on terrain land or shoal, every land pixel lies under a drawn island, and the centres agree within 1.5 pixels. The shoal is a ring the chart doesn't show, 1–7 pixels wide (mostly 1–4) around each island: up to about 5,000 map units east or west and 11,000 north or south of the drawn coast, the sub can run aground in what looks like open water. [decoded/terrain-overlay.png](decoded/terrain-overlay.png) shows the islands as drawn in white over the land (black, entirely hidden) and the shoal (red).

| Quadrant | `chart_pictures[]` | Quadrant chart offset | Patrol chart offset |
|---|---|---|---|
| 2 | 0 | (40,20) | (110,106) |
| 4 | 1 | (50,10) | (255,101) |
| 5 | 3 | (40,24) | (320,108) |
| 6 | 5 | (30,20) | (35,74) |
| 9 | 6 | (30,16) | (245,72) |
| 10 | 8 | (30,30) | (315,79) |
| 11 | 9 | (50,20) | (45,42) |
| 13 | 10 | (40,16) | (180,40) |
| 14 | 13 | (40,16) | (250,40) |
| 16 | 14 | (34,16) | (37,8) |
| 18 | 15 | (36,12) | (178,6) |
| 19 | 17 | (30,20) | (245,10) |

Two more island tables use other coordinate spaces. `island_rects[12]` (`init_game_ui_state`) are the zones from which each island's skyline can be seen. They are in patrol-chart pixels and are tested against the sub at x ÷ 721 + 22 (the 721 is in [BUGS.md](BUGS.md#three-different-map-scales)). `island_chart_rects[12]` (`init_ship_avoidance_island_rects`, 0xD004) are used only by `ship_move`, to steer a ship that has strayed onto a shoal away from the island in its quadrant. It turns their centres into ÷ 10 units with `(left + right − 38) × 46` and `(top + bottom) × 46`, i.e. 920 map units per pixel in both directions. This is a square-pixel scale that matches no chart on the ST screen. The rects reach row 210, more than the 200 rows of an ST or PC screen, and span 272 × 217 pixels at that scale, which would fit a Macintosh screen (512 × 342); the ST program is a port of the Mac one (ANALYSIS.md), so they are most likely the Mac version's map *(inferred: no Mac copy was compared)*. Their centres miss the ST islands by up to 16,000 map units (quadrant 6), and the island map in the PC manual (page 11) matches neither layout. The Atari 8-bit manual's chart puts its islands in the ST's 12 quadrants but is too schematic to compare positions within a quadrant. See [BUGS.md](BUGS.md#ships-on-a-shoal-steer-by-another-maps-islands) for what that does to the ships.

## Map screen: mine control (`port_mine_control`, screen (0,75)–(247,140))

`redraw_port` copies `P.1` (0,133)–(247,199) to the port. That is the "MINE CONTROL" panel with buttons 1–5 and 6–10 and a "MINES LEFT" box. A tube loaded with a mine and not running is shown inverted (`InvertRect`, XOR). Local, then screen:

| Element | Local | Screen |
|---|---|---|
| Tube 1–5 buttons `mine_rects[1..5]` | x 34–63, 72–101, 110–139, 148–177, 186–215; y 22–28 | y 97–103 |
| Tube 6–10 buttons `mine_rects[6..10]` | same x; y 35–41 | y 110–116 |
| Mines left `mines_left_rect` | (158,51)–(178,58), number on baseline y = 58 | (158,126)–(178,133) |

`toggle_tube_load_from_click` (0xF772) switches the clicked tube between torpedo and mine (see [CONTROLS.md](CONTROLS.md#mouse)), inverts its button, and redraws the count (`draw_mines_left` 0x80C8, which draws only while `g_periscope_mode` is `VIEW_BRIDGE`, as it always is on the map screen) and the tube panel. A click anywhere in `port_map` returns to the main screen: to the periscope, or to the bridge if the periscope is damaged and the sub is shallower than 15 ft.

## Full-screen pages

These pages draw on `screen_port` over the whole screen and wait for a key (`Cconis`). They then erase the screen, redraw the menu bar and post an update, so `redraw_all` restores the windows.

| Page | Function | Layout |
|---|---|---|
| Title | `main` (0x3166), `load_neo_to_screen` (0x2C52), `toggle_shifter_rez` (0x2BEE) | `T.0` (320 × 200 low resolution, panther head and "GATO" logo) loaded straight into screen memory while the Shifter is switched to low resolution behind GEM's back. Shown while the other files load |
| Date entry | `ask_date` (0x972C) | "Please enter the month and day" at (180,75), digits at (270,90), "Correct (Y/N) ?" at (240,130) |
| Captain's Log | `show_captains_log` (0x10774), `draw_log_frame` (0x10C20) | headings "Ship Name" (12,12), "Tonnage" (250,12), "Date Sunk" (437,12); rules at y = 16 and 185 and at x = 225 and 412; 10 ships per page, 14 pixels apart from y = 34, then "[press a key to continue]" at (215,195); totals on row 195 at x = 12 and 375 |
| Target Book | `show_target_book` (0x8EEE) | "Target Book" at (265,10); each class's beam-on picture (`view_pictures[class × 12 + 3]`), PT boat and destroyer at full size and the rest at half size, in two columns (x 0 and 300/320) and three rows, labelled at y = 50, 115 and 180 |
| History | `show_history` (0x9346), `show_text_page` (0x95C2) | text of file `H` from (3,20), 10 pixels per line, 17 lines per page; "[press a key to continue or esc to exit]" at (140,195) |
| Radio message (orders) | `radio_message_page` (0x12244) | "  TO: GROWLER" at (3,20), "FROM: COMSUBPAC" at (3,34), the orders from (11,62) |
| MAYDAY | `radio_message_box` (0x123BE) | message from (3,20) |

`radio_message` (0x12188) prints one character at a time (and sends it in Morse when asked), breaking the line at the first space after x = 390, 14 pixels per line.

Growler's Flag, Time Left and the Radar and Exec reports are not pages: they are `form_alert` boxes, as are all `alert()` messages.

### Dialog boxes

These are GEM object trees from `GATORSC.RSC` (listed in [`decoded/gatorsc.txt`](decoded/gatorsc.txt)), centred by `form_center` in `open_dialog` (0x2FB8) or by the dialog routine itself.

| Tree | `DialogTree` | Used by | Contents |
|---|---|---|---|
| 0 | `TREE_ABOUT` | `about_dialog` | credits, OK |
| 1 | `TREE_LEVEL` | `level_dialog` | Select Level 0–9 radio buttons, OK, Cancel |
| 2 | `TREE_EXTRA_MISSIONS` | `extra_missions_dialog` | additional-missions-disk note, OK, Cancel |
| 3–6 | `TREE_ABOUT_3` … `_6` | — | identical copies of tree 0, never opened |
| 7 | `TREE_CONFIRM` | `confirm_new_game` | "Start a New Game?" OK, Cancel |
| 8 | `TREE_QUIT` | `quit_dialog` | "Quit This Exciting Game?" OK, Cancel |
| 9 | `TREE_LOAD_SAVE` | `save_load_dialog` | Load, Save, Cancel |
| 10 | `TREE_SUB_SETTINGS` | `sub_settings_dialog` | Submarine Settings |
| 11 | `TREE_SHIP_SETTINGS` | `ship_settings_dialog` | Ship Settings |
| 12 | `TREE_LOADOUT` | `loadout_dialog` | Torpedo to Mine Ratio 24:0 … 19:10 |

## Colours

The game uses medium resolution's four colours. Its own `GameColor` enum (`gato.h`) holds VDI colour indices. GEM maps these onto the four hardware registers in its usual order for 4-colour mode (index 1 → register 3, 2 → 1, 3 → 2). The pixel values in the pictures are register numbers. The palette is the one in `P.1` (the same as `1.1`'s), written to registers 0–3 by `main`.

| `GameColor` (VDI index) | Register / pixel value | RGB (ST, 0–7) | Used for |
|---|---|---|---|
| `COLOR_BLACK` 0 | 0 | 000 black | `EraseRect` (it clears to black, not white as on the Mac), night sky, day crosshair, periscope frame masks, panel and chart backgrounds in the artwork, land on the terrain map |
| `COLOR_WHITE` 1 | 3 | 777 white | text (`open_vwork`, 0x1C8, opens the workstation with text colour index 1, and the only `vst_color` calls are the pictures' own text-colour records in `draw_metafile`, which all set 1), menu highlight, chart grid, sub and ship dots, position marker, dotted island ellipse, day sky base, night crosshair, the view's left and right border lines, falling part of the hit plume |
| `COLOR_BLUE` 2 | 1 | 235 grey-blue | sea, day sky pattern, periscope-down shading, running tubes, patrol-chart sea, quadrant-chart box, rising hit plume, mine-control highlights |
| `COLOR_RED` 3 | 2 | 701 red | lit lamps, "Charge"/"Damage" boxes (`flash_button`), explosion lines when a ship sinks, shoal outlines on the terrain map, ahead/astern quarters of the compass hit map |

The pixel value and the index differ, which matters in two places. `handle_periscope_control_click` tests the pixel value (1 or 2) and then the index (2 or 3). `island_at` tests the index, so "colour 3" in [MECHANICS.md](MECHANICS.md#the-map) means VDI index 3, red.

**Day and night.** There is no palette change. Night time only changes what is drawn: `draw_sky` fills the sky solid black instead of the white-and-blue dither, and `draw_crosshair` draws in white instead of black. Settings › Day time / Night time redraw the view at once.

**Palette changes in the code.** `main` saves all 16 registers (`save_palette`, 0x2F30), blacks them out while `T.0` loads, sets `T.0`'s palette for the title and then registers 0–3 from `P.1`. `quit_dialog` and the "sub lost, quit" path restore the saved palette (`restore_palette`, 0x2F78). The only effect is in `ship_move`: a depth charge that misses by less than 14 sets registers 0–3 to 001 (nearly black) for a 6,000-iteration delay loop, then restores them. The screen goes dark for an instant.
