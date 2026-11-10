# Macintosh medium-confidence function audit

This closes the 24 rows previously marked `medium` in `code-comparison.md`.
Each function was checked against the current Macintosh decompilation and
disassembly, not accepted from the Atari source. The clean tests named below
exercise the recovered state changes or Toolbox call sequence independently.

| Macintosh function | Mac-side statement-level evidence | Independent check |
|---|---|---|
| `CODE1:22B2 radar_draw_scope` | Reads radar angle and range, clips the scope, draws the sweep and contacts, and restores the port in the same order as the reconstruction. | `test_radar_scope.c` |
| `CODE1:36D0 ship_init` | Initializes waypoint, position, course, hit points, speed and echo state; its only course calculation is the call to `course_to`. | `test_ships.c`, `test_missions.c` |
| `CODE1:1064 draw_oxygen_gauge` | Compares displayed/value buckets divided by 2,857, erases the lamp rectangle, redraws, and commits the displayed value. | `test_oxygen_gauge.c` |
| `CODE1:10D6 draw_oxygen_bar` | Selects the gauge port, fills the oxygen bar proportionally to 100,000, and switches the low-state pattern at the verified threshold. | `test_oxygen_gauge.c` |
| `CODE1:1A84 create_and_set_port` | Calls `NewWindow`, `SetPort`, `TextMode`, `PenMode`, and `TextSize` in order and returns the window/port in A0. | `test_ports.c` |
| `CODE1:1C68 draw_torpedo_count` | Selects the gauge port, erases the count rectangle, moves to the stored coordinates, converts the long count, draws it at size 12, then restores size 9. | `test_control_panel.c` |
| `CODE1:1ECC flash_button` | Selects the gauge port and performs exactly the two guarded `InvertRect` transitions while updating the one-byte count to `$FF` or zero. | `test_buttons.c` |
| `CODE1:1F42 draw_power_buttons` | Fills all three button ovals white, then fills the selected propulsion oval black. | `test_buttons.c` |
| `CODE1:2BF2 draw_dial_value` | Compares old/new values after division by 100, erases the text rectangle, redraws digits, and copies value to shown value. | `test_dial_gauges.c` |
| `CODE1:2E5A reverse_string` | Calls the local `strlen`, then swaps mirrored bytes until the indices meet. | `test_math.c` |
| `CODE1:2ED8 integer_to_string` | Handles sign, repeatedly divides by ten, emits digits, terminates the C string, and reverses it. | `test_math.c` |
| `CODE1:354C draw_mines_left` | Erases the stored rectangle, moves to its stored point, converts the remaining count, and draws the C string. | `test_mine_panel.c` |
| `CODE1:4652 draw_string` | Walks bytes until zero and passes each byte to `DrawChar`; it does not use a Pascal length. | `test_drawing.c` |
| `CODE1:481A draw_damage_panel` | Iterates all 14 damage systems, selects the correct pattern for each byte, and fills the corresponding fixed panel rectangle. | `test_damage_panel.c` |
| `CODE1:51B0 copy_rect` | Hand-written four-word copy: exactly eight bytes from A0 to A1, with no hidden return value. | `test_mac_helpers.c` |
| `CODE1:5CAC draw_crosshair` | The disassembly contains all 16 alternating `_MoveTo`/`_LineTo` traps and the exact eight endpoint pairs used by the reconstruction. | `test_drawing.c` |
| `CODE3:0474 init_menus` / `0494 init_menu_resources` | Calls `InitDialogs`, `InitMenus`, `TEInit`; loads menu IDs 200–207, inserts each, and adds `DRVR` resources to the Apple menu. | `test_initialization.c` |
| `CODE13:0000 handle_content_click` | Uses `FindWindow`/`SelectWindow`, dispatches panel, chart, view, sonar and XO windows, and applies the verified 1,500-unit report range. | `test_content_click.c` |
| `CODE13:0124 click_control_panel` | Converts the click with `GlobalToLocal`, tests the five stored rectangles in order, and dispatches the matching panel handler. | `test_panel_click.c` |
| `CODE13:0234 handle_torpedo_panel_click` | Tests tube/door rectangles, performs the same oval inversions and door state transitions, and uses the verified 6,000 launch constraint. | `test_torpedo_click.c` |
| `CODE13:05B4 click_power_buttons` | Computes the three rows, enforces battery/fuel/damage/depth gates, updates propulsion and flash state, then redraws the buttons. | `test_power_click.c` |
| `CODE4:0000 about_dialog` | Opens DLOG 257, runs the modal loop, then disposes it; no game state is returned. | `test_dialogs.c` |
| `CODE4:003C level_dialog` | Opens DLOG 301, maps items to levels 0–9, commits only on OK, and returns the Boolean result in D0.b. | `test_settings_dialogs.c` |
| `CODE9:048E morse_char` | Uses the verified 43-byte table, shifts dot/dash bits, plays the corresponding two command records, and delays between elements. | `test_morse.c` |
| `CODE9:1784 extra_missions_dialog` | Opens DLOG 5610, maps the ten buttons to missions 21–30, and preserves Cancel as no selection. | `test_extra_missions_dialog.c` |
| `CODE1:026A play_sound` | Reads the record length word, fills the parameter block, supplies `_Write/PBWrite` trap `$A003`, and propagates the asynchronous byte. | `test_sound.c`, embedded sound byte audit |

No row remains at medium or low confidence. This does not claim compiler-byte
identity: it establishes the function boundary, purpose, signature, fields,
branches, constants, and externally visible statement sequence.
