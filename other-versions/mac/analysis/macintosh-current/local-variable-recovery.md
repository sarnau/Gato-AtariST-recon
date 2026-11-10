# Verified local-variable recovery

`ApplyVerifiedLocalVariables.java` creates 26 persistent stack variables in eleven
high-complexity dialog/editor functions. Each entry has a fixed stack offset,
verified width, and a role confirmed by its uses in the Macintosh binary.

| Segment | Function | Recovered locals |
|---|---|---|
| CODE1 | `fs_open` | `parameters` (`IOOpenParam`, 32 bytes) |
| CODE1 | `fs_read` | `parameters` (`IOParam`, 50 bytes) |
| CODE1 | `fs_write` | `parameters` (`IOParam`, 50 bytes) |
| CODE1 | `fs_close` | `parameters` (`IOParamHeader`, 26 bytes) |
| CODE1 | `set_file_position` | `parameters` (`IOParam`, 50 bytes) |
| CODE5 | `sub_settings_dialog` | `index`, `settings_bytes`, `item`, `dialog` |
| CODE6 | `save_load_dialog` | `loaded`, `item`, `slot_text`, `slot_copy` |
| CODE6 | `eject_game_disks` | `parameters` (`CntrlParam`, 50 bytes) |
| CODE9 | `edit_mission_dialog` | `mission`, `item`, `dialog`, `mission_number_copy` |
| CODE9 | `handle_ship_route_click` | `number`, `ship_copy`, `event_copy` |
| CODE9 | `handle_ship_editor_dialog_event` | `dialog_selected`, `number`, `class_item`, `ship_copy`, `event_copy` |

These are deliberately not bulk guesses. Trap-stack scratch slots, temporary
register merges, and compiler-generated expression temporaries remain unnamed
unless their source role can be independently established.

The final width audit corrected three initially over-wide locals to match the
word operations in the binary and the clean C declarations: `slot_copy` in
`save_load_dialog`, `mission_number_copy` in `edit_mission_dialog`, and
`class_item` in `handle_ship_editor_dialog_event` are all 16-bit `short`
values. The replay was applied to the live project and its audit output reports
`short` for all three persisted variables. No local was narrowed solely from
its name.
