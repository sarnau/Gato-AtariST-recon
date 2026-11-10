# Macintosh CODE segment dependencies

Generated from the decoded CODE 0 linker table and the fresh Ghidra
exports. Counts are static call-site occurrences, not runtime frequency.

| Caller segment | Callee segment | Call sites |
|---:|---:|---:|
| CODE 1 | CODE 1 | 351 |
| CODE 1 | CODE 2 | 3 |
| CODE 1 | CODE 3 | 4 |
| CODE 1 | CODE 6 | 3 |
| CODE 1 | CODE 7 | 2 |
| CODE 1 | CODE 9 | 2 |
| CODE 1 | CODE 10 | 5 |
| CODE 1 | CODE 12 | 3 |
| CODE 1 | CODE 13 | 1 |
| CODE 1 | CODE 14 | 4 |
| CODE 1 | CODE 15 | 1 |
| CODE 3 | CODE 1 | 17 |
| CODE 4 | CODE 1 | 19 |
| CODE 4 | CODE 7 | 3 |
| CODE 5 | CODE 1 | 2 |
| CODE 5 | CODE 7 | 35 |
| CODE 6 | CODE 1 | 21 |
| CODE 6 | CODE 6 | 3 |
| CODE 7 | CODE 1 | 7 |
| CODE 7 | CODE 4 | 6 |
| CODE 7 | CODE 5 | 2 |
| CODE 7 | CODE 6 | 3 |
| CODE 7 | CODE 8 | 2 |
| CODE 7 | CODE 9 | 8 |
| CODE 7 | CODE 10 | 7 |
| CODE 7 | CODE 11 | 2 |
| CODE 7 | CODE 12 | 1 |
| CODE 8 | CODE 1 | 77 |
| CODE 9 | CODE 1 | 67 |
| CODE 9 | CODE 7 | 39 |
| CODE 9 | CODE 9 | 3 |
| CODE 9 | CODE 12 | 1 |
| CODE 10 | CODE 1 | 7 |
| CODE 10 | CODE 10 | 10 |
| CODE 11 | CODE 1 | 44 |
| CODE 12 | CODE 1 | 14 |
| CODE 12 | CODE 7 | 3 |
| CODE 12 | CODE 10 | 1 |
| CODE 12 | CODE 12 | 1 |
| CODE 13 | CODE 1 | 39 |
| CODE 13 | CODE 8 | 2 |
| CODE 13 | CODE 13 | 5 |
| CODE 14 | CODE 1 | 66 |
| CODE 14 | CODE 10 | 4 |
| CODE 15 | CODE 1 | 10 |
| CODE 15 | CODE 13 | 31 |

## Exported calls by segment

- **CODE 1:** `LMULS` (127), `LDIVS` (116), `distance` (12), `draw_dot` (9), `course_to` (9), `integer_to_string` (7), `draw_string` (7), `LMULU` (6), `alert` (6), `draw_power_buttons` (6), `long_abs` (6), `flash_button` (5), `play_sound` (5), `draw_torpedo_count` (4), `draw_mines_left` (3), `run_copy_protection_check` (3), `redraw_port` (3), `draw_helm_buttons` (3), `PtoCStr` (3), `CtoPStr` (3), `ship_hit` (3), `copy_rect` (2), `redraw_all` (2), `loadout_dialog` (2), `radar_update` (2), `radar_draw_scope` (2), `handle_menu_command` (2), `update_level_readout` (2), `validate_game_windows` (1), `create_game_windows` (1), `init_menus` (1), `show_startup_intro` (1), `load_game` (1), `draw_periscope_view` (1), `draw_tube_button` (1), `handle_content_click` (1), `handle_game_key` (1), `eject_game_disks` (1), `confirm_new_game` (1), `mission_complete` (1), `show_sub_lost` (1), `draw_throttle_knob` (1), `draw_periscope_direction_indicator` (1), `draw_periscope_lamp` (1), `radio_message_box` (1), `draw_damage_panel` (1), `tender_resupply` (1)
- **CODE 2:** no CODE 0 function imports
- **CODE 3:** `create_and_set_port` (8), `delay_ticks` (3), `copy_rect` (3), `PtoCStr` (1), `CtoPStr` (1), `clear_screen` (1)
- **CODE 4:** `draw_string` (6), `set_dialog_control_value` (3), `PtoCStr` (3), `integer_to_string` (3), `CtoPStr` (3), `create_and_set_port` (2), `LDIVS` (2)
- **CODE 5:** `set_dialog_control_value` (35), `LMULS` (2)
- **CODE 6:** `fs_write` (7), `fs_read` (7), `load_game` (2), `fs_open` (2), `fs_close` (2), `PtoCStr` (1), `integer_to_string` (1), `CtoPStr` (1), `eject_game_disks` (1)
- **CODE 7:** `redraw_port` (5), `draw_view_background` (3), `LDIVS` (2), `start_mission` (2), `redraw_all` (2), `draw_torpedo_count` (1), `draw_mines_left` (1), `about_dialog` (1), `level_dialog` (1), `show_history` (1), `mission_time_alert` (1), `show_target_book` (1), `show_shortcuts` (1), `sub_settings_dialog` (1), `ship_settings_dialog` (1), `confirm_new_game` (1), `quit_dialog` (1), `save_load_dialog` (1), `sonar_report` (1), `xo_report` (1), `radio_message_page` (1), `edit_mission_dialog` (1), `extra_missions_dialog` (1), `radio_for_help` (1), `edit_mission_ships` (1), `send_radio_message_dialog` (1), `show_captains_log` (1), `show_growlers_flag` (1), `loadout_dialog` (1)
- **CODE 8:** `strcpy` (36), `strcat` (14), `PtoCStr` (8), `CtoPStr` (8), `LMULS` (5), `integer_to_string` (4), `distance` (1), `LDIVS` (1)
- **CODE 9:** `set_dialog_control_value` (39), `LMULS` (10), `set_file_position` (6), `fs_open` (6), `fs_close` (6), `draw_string` (6), `fs_read` (4), `fs_write` (4), `integer_to_string` (4), `alert` (3), `PtoCStr` (3), `CtoPStr` (3), `delay_ticks` (3), `create_and_set_port` (2), `play_sound` (2), `draw_torpedo_count` (1), `draw_mines_left` (1), `ship_init` (1), `radio_message_page` (1), `loadout_dialog` (1), `strcpy` (1), `draw_dot` (1), `start_mission` (1), `radio_message_box` (1)
- **CODE 10:** `redraw_port` (10), `clear_screen` (2), `radar_draw_scope` (1), `draw_mine_control_panel` (1), `draw_damage_panel` (1), `draw_control_panel` (1), `draw_view_background` (1)
- **CODE 11:** `draw_string` (13), `integer_to_string` (9), `LMULS` (4), `PtoCStr` (4), `CtoPStr` (4), `strcpy` (4), `strcat` (2), `fs_read` (1), `set_file_position` (1), `fs_open` (1), `fs_close` (1)
- **CODE 12:** `update_level_readout` (4), `play_sound` (3), `delay_ticks` (3), `set_dialog_control_value` (3), `draw_torpedo_count` (2), `draw_damage_panel` (1), `flash_button` (1), `redraw_all` (1), `loadout_dialog` (1)
- **CODE 13:** `LMULS` (8), `draw_mine_control_panel` (5), `draw_helm_buttons` (5), `play_sound` (4), `LMULU` (4), `flash_button` (3), `draw_view_background` (2), `sonar_report` (1), `xo_report` (1), `handle_periscope_control_click` (1), `handle_torpedo_panel_click` (1), `click_power_buttons` (1), `set_throttle_from_click` (1), `click_rudder_planes` (1), `lay_mine` (1), `launch_torpedo` (1), `draw_periscope_direction_indicator` (1), `draw_periscope_lamp` (1), `draw_power_buttons` (1), `draw_tube_button` (1), `draw_mines_left` (1), `draw_throttle_knob` (1)
- **CODE 14:** `LDIVS` (19), `play_sound` (12), `LMULS` (11), `long_abs` (8), `redraw_port` (4), `radar_update` (4), `delay_ticks` (3), `draw_periscope_view` (2), `alert` (2), `draw_dot` (1), `copy_rect` (1), `distance` (1), `draw_view_background` (1), `course_to` (1)
- **CODE 15:** `handle_torpedo_panel_click` (12), `LDIVS` (10), `set_throttle_from_click` (6), `handle_periscope_control_click` (5), `click_rudder_planes` (5), `click_power_buttons` (3)

## Shared globals

The JSON companion records every function and its exact A5/system-global set.
Cross-segment usage summary:

- `a5_globals_model.QD`: CODE 1
- `a5_globals_model.black_pattern`: CODE 1, CODE 3
- `a5_globals_model.chart_border_pattern`: CODE 3
- `a5_globals_model.chart_bounds`: CODE 3
- `a5_globals_model.chart_picture_ids`: CODE 1, CODE 3, CODE 10
- `a5_globals_model.chart_picture_rects`: CODE 1, CODE 3, CODE 10
- `a5_globals_model.chart_port`: CODE 1, CODE 3, CODE 7, CODE 9, CODE 10, CODE 13, CODE 15
- `a5_globals_model.chart_proximity_rects`: CODE 1
- `a5_globals_model.chart_quadrant_available`: CODE 1, CODE 5, CODE 9
- `a5_globals_model.copy_protection_clock`: CODE 1
- `a5_globals_model.copy_protection_failed`: CODE 1, CODE 3
- `a5_globals_model.damage_bounds`: CODE 3
- `a5_globals_model.damage_port`: CODE 1, CODE 3, CODE 10, CODE 13, CODE 14
- `a5_globals_model.delta_ticks`: CODE 1
- `a5_globals_model.game_status`: CODE 1, CODE 4, CODE 6, CODE 7, CODE 8, CODE 9, CODE 10, CODE 12, CODE 13, CODE 14
- `a5_globals_model.game_status_aground`: CODE 1
- `a5_globals_model.game_status_alarm_cooldown`: CODE 6
- `a5_globals_model.game_status_damaged_systems`: CODE 1, CODE 14
- `a5_globals_model.game_status_damaged_systems_10`: CODE 1, CODE 13
- `a5_globals_model.game_status_damaged_systems_11`: CODE 13
- `a5_globals_model.game_status_damaged_systems_12`: CODE 1, CODE 13
- `a5_globals_model.game_status_damaged_systems_13`: CODE 1, CODE 13
- `a5_globals_model.game_status_damaged_systems_2`: CODE 1
- `a5_globals_model.game_status_damaged_systems_3`: CODE 1
- `a5_globals_model.game_status_damaged_systems_4`: CODE 1
- `a5_globals_model.game_status_damaged_systems_5`: CODE 1
- `a5_globals_model.game_status_damaged_systems_9`: CODE 1
- `a5_globals_model.game_status_detection`: CODE 1
- `a5_globals_model.game_status_level`: CODE 1, CODE 4, CODE 9
- `a5_globals_model.game_status_menus_enabled`: CODE 1
- `a5_globals_model.game_status_sound_on`: CODE 1
- `a5_globals_model.game_status_sub_afloat`: CODE 1
- `a5_globals_model.game_status_suspended`: CODE 1
- `a5_globals_model.game_status_tender_visit`: CODE 1
- `a5_globals_model.gauge_bounds`: CODE 3
- `a5_globals_model.gauge_port`: CODE 1, CODE 3, CODE 7, CODE 10, CODE 12, CODE 13, CODE 14
- `a5_globals_model.gauge_text_bounds`: CODE 3
- `a5_globals_model.gauge_text_port`: CODE 1, CODE 3, CODE 7, CODE 10, CODE 13, CODE 14
- `a5_globals_model.gray_pattern`: CODE 3
- `a5_globals_model.hit_region_handles`: CODE 1, CODE 3, CODE 9, CODE 10, CODE 13
- `a5_globals_model.hit_region_handles_2`: CODE 1
- `a5_globals_model.hit_region_handles_4`: CODE 13
- `a5_globals_model.hit_region_handles_6`: CODE 13
- `a5_globals_model.last_radar_tick`: CODE 1
- `a5_globals_model.last_tick`: CODE 1
- `a5_globals_model.map_mode`: CODE 1, CODE 7, CODE 10, CODE 13, CODE 14, CODE 15
- `a5_globals_model.menus`: CODE 1, CODE 3, CODE 6, CODE 7, CODE 9, CODE 14
- `a5_globals_model.menus_4`: CODE 9
- `a5_globals_model.menus_5`: CODE 9
- `a5_globals_model.menus_6`: CODE 6
- `a5_globals_model.menus_7`: CODE 1
- `a5_globals_model.mini_chart_bounds`: CODE 3
- `a5_globals_model.mini_chart_port`: CODE 1, CODE 3, CODE 10, CODE 13, CODE 14, CODE 15
- `a5_globals_model.mission_delta_ticks`: CODE 1
- `a5_globals_model.mission_progress`: CODE 1, CODE 4, CODE 6, CODE 8, CODE 9, CODE 11, CODE 14
- `a5_globals_model.mission_progress_mission_clock`: CODE 6, CODE 9, CODE 14
- `a5_globals_model.mission_progress_mission_count`: CODE 9, CODE 14
- `a5_globals_model.mission_progress_task_done`: CODE 9, CODE 14
- `a5_globals_model.panel_bounds`: CODE 3
- `a5_globals_model.panel_port`: CODE 1, CODE 3, CODE 7, CODE 10, CODE 13
- `a5_globals_model.periscope_bitmap`: CODE 1
- `a5_globals_model.periscope_bounds`: CODE 3
- `a5_globals_model.periscope_mode`: CODE 1, CODE 7, CODE 10, CODE 13, CODE 14, CODE 15
- `a5_globals_model.periscope_port`: CODE 1, CODE 3, CODE 10, CODE 13, CODE 14
- `a5_globals_model.periscope_view_dirty`: CODE 1, CODE 6
- `a5_globals_model.radar_delta_ticks`: CODE 1
- `a5_globals_model.radar_delta_ticks_low_word`: CODE 1
- `a5_globals_model.radar_tick`: CODE 1
- `a5_globals_model.resolve_ship_contacts_hit_reported`: CODE 1
- `a5_globals_model.ship_name_usage`: CODE 6, CODE 9, CODE 11, CODE 14
- `a5_globals_model.ship_settings`: CODE 1, CODE 5, CODE 6, CODE 8
- `a5_globals_model.ship_settings_cruise_speed`: CODE 1
- `a5_globals_model.ship_settings_hull_hardness`: CODE 1
- `a5_globals_model.sub_condition`: CODE 1, CODE 6, CODE 8, CODE 12
- `a5_globals_model.sub_condition_hull_damage`: CODE 6
- `a5_globals_model.sub_condition_mine_slots_used`: CODE 1
- `a5_globals_model.sub_settings`: CODE 1, CODE 6, CODE 13
- `a5_globals_model.sub_settings_acceleration`: CODE 1, CODE 5, CODE 6
- `a5_globals_model.sub_settings_battery`: CODE 1
- `a5_globals_model.sub_settings_diesel_depth`: CODE 13
- `a5_globals_model.sub_settings_fuel`: CODE 1
- `a5_globals_model.sub_settings_oxygen`: CODE 1
- `a5_globals_model.sub_settings_turn_rate`: CODE 1
- `a5_globals_model.view_bounds`: CODE 3
- `a5_globals_model.view_port`: CODE 1, CODE 3, CODE 10, CODE 13, CODE 14
- `a5_globals_model.view_rect`: CODE 3
- `a5_globals_model.white_pattern`: CODE 1

## Macintosh system globals

- `AddrErrVct`: CODE 2
- `AutoInt4`: CODE 2
- `AutoInt5`: CODE 2
- `AutoInt6`: CODE 2
- `AutoInt7`: CODE 2
- `BusErrVct`: CODE 2
- `ChkVct`: CODE 2
- `IWM_q6L`: CODE 2
- `IllInstVct`: CODE 2
- `JAdrDisk`: CODE 2
- `JRdAddr`: CODE 2
- `Key1Trans`: CODE 2
- `Line1111`: CODE 2
- `ROMVersionByte`: CODE 1, CODE 2
- `SCCRd`: CODE 2
- `SonyVars`: CODE 2
- `SoundLow`: CODE 1, CODE 2
- `TraceVct`: CODE 2
- `TrapVVct`: CODE 2
- `VIA`: CODE 2
- `ZeroDivVct`: CODE 2
- `protection_marker_2`: CODE 1, CODE 2
- `protection_marker_3`: CODE 1, CODE 2
