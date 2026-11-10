# Function-by-function binary validation

This ledger separates byte identity from semantic reconstruction. It never treats
a clean decompilation or a passing host test as a compiler byte match.

- Functions: 180
- `byte-exact-assembly`: 11
- `byte-identical-runtime`: 11
- `semantic-reconstruction`: 158

| Segment | Address | Function | Status | Evidence |
|---|---:|---|---|---|
| CODE1.bin | `00010000` | `START` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `0001002e` | `__GetGlobals` | byte-identical-runtime | 228 bytes match consulair/files/Examples I/DeskMaker.rsrc at offset 354 |
| CODE1.bin | `00010112` | `CatchSignal` | byte-identical-runtime | 16 bytes match consulair/files/Examples I/DeskMaker.rsrc at offset 582 |
| CODE1.bin | `00010122` | `Signal` | byte-identical-runtime | 22 bytes match consulair/files/Examples I/DeskMaker.rsrc at offset 598 |
| CODE1.bin | `00010138` | `LMULS` | byte-identical-runtime | 38 bytes match consulair/files/Examples I/DeskMaker.rsrc at offset 620 |
| CODE1.bin | `0001015e` | `LMULU` | byte-identical-runtime | 26 bytes match consulair/files/Consulair Utilities/SuperMake.rsrc at offset 22808 |
| CODE1.bin | `00010178` | `LDIVS` | byte-identical-runtime | 40 bytes match consulair/files/Examples I/DeskMaker.rsrc at offset 684 |
| CODE1.bin | `000101a0` | `LDIVU` | byte-identical-runtime | 78 bytes match consulair/files/Examples I/DeskMaker.rsrc at offset 724 |
| CODE1.bin | `000101ee` | `CtoPStr` | byte-identical-runtime | 28 bytes match consulair/files/Consulair Utilities/SuperMake.rsrc at offset 22946 |
| CODE1.bin | `0001020a` | `PtoCStr` | byte-identical-runtime | 24 bytes match consulair/files/Consulair Utilities/SuperMake.rsrc at offset 22974 |
| CODE1.bin | `00010222` | `pbCall` | byte-identical-runtime | 20 bytes match consulair/files/Examples I/DeskMaker.rsrc at offset 854 |
| CODE1.bin | `0001026a` | `play_sound` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `00010300` | `invert_gauge_panel` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `0001053e` | `main` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `00010776` | `game_tick` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `00010890` | `sub_update` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `00010ab4` | `sub_speed` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `00010cae` | `sub_move_position` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `00010f5c` | `sub_turn` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `00010fd0` | `sub_oxygen` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `00011064` | `draw_oxygen_gauge` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `000110d6` | `draw_oxygen_bar` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `0001116e` | `sub_power` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `0001132c` | `sub_depth` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `000115a8` | `torpedo_update` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `0001171e` | `mines_update` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `00011a84` | `create_and_set_port` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `00011af0` | `draw_round_gauge` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `00011b50` | `clear_screen` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `00011b74` | `launch_torpedo` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `00011c68` | `draw_torpedo_count` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `00011cc6` | `draw_periscope_direction_indicator` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `00011d10` | `draw_tube_panel` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `00011e86` | `draw_periscope_lamp` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `00011ecc` | `flash_button` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `00011f42` | `draw_power_buttons` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `00011fb4` | `draw_needle` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `00012020` | `isin` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `000120de` | `radar_update` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `000122b2` | `radar_draw_scope` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `000123ec` | `update_ship_radar_echo` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `000125f0` | `handle_event` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `000127b4` | `mission_tick` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `00012b32` | `long_abs` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `00012b3a` | `update_gauges` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `00012bf2` | `draw_dial_value` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `00012c5a` | `draw_dial_needle` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `00012d1e` | `update_level_readout` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `00012d82` | `draw_dial_digits` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `00012dd2` | `draw_level_readout` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `00012e5a` | `reverse_string` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `00012ed8` | `integer_to_string` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `00012f72` | `draw_view_background` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `0001300e` | `draw_control_panel` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `0001312c` | `distance` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `00013168` | `draw_helm_buttons` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `000132ac` | `draw_throttle_knob` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `00013302` | `draw_water_region` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `00013332` | `lay_mine` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `00013464` | `draw_tube_button` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `0001354c` | `draw_mines_left` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `000135a0` | `draw_mine_control_panel` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `00013690` | `draw_panel_number` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `000136d0` | `ship_init` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `00013882` | `ship_move` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `00014158` | `course_to` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `000141aa` | `isqrt` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `000141f2` | `ship_detect_sub` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `0001462c` | `draw_dot` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `00014652` | `draw_string` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `00014668` | `damage_subsystem` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `0001481a` | `draw_damage_panel` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `00014b62` | `resolve_ship_contacts` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `00015164` | `delay_ticks` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `000151b0` | `copy_rect` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `000151ba` | `draw_periscope_view` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `00015bd4` | `remove_mine` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `00015cac` | `draw_crosshair` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `00015d58` | `alert` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `00015da6` | `strlen` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `00015dda` | `strcpy` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `00015e0e` | `strcat` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `00015e70` | `fs_open` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `00015eb4` | `fs_read` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `00015ee0` | `fs_write` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `00015f08` | `fs_close` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `00015f20` | `set_file_position` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE1.bin | `00015f48` | `_SWAP` | byte-identical-runtime | 12 bytes match consulair/files/Consulair Utilities/SuperMake.rsrc at offset 17658 |
| CODE1.bin | `0001600a` | `sound_hardware_unavailable` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE2.bin | `00010000` | `copy_protection_entry` | byte-exact-assembly | CODE2.s reproduces the complete 766-byte segment |
| CODE2.bin | `0001002c` | `verify_original_disk` | byte-exact-assembly | CODE2.s reproduces the complete 766-byte segment |
| CODE2.bin | `0001014c` | `finish_disk_access` | byte-exact-assembly | CODE2.s reproduces the complete 766-byte segment |
| CODE2.bin | `000101b8` | `push_address_disk_entry` | byte-exact-assembly | CODE2.s reproduces the complete 766-byte segment |
| CODE2.bin | `000101be` | `drive_command` | byte-exact-assembly | CODE2.s reproduces the complete 766-byte segment |
| CODE2.bin | `000101cc` | `measure_bytes_to_sync` | byte-exact-assembly | CODE2.s reproduces the complete 766-byte segment |
| CODE2.bin | `000101f6` | `delay_via_ticks` | byte-exact-assembly | CODE2.s reproduces the complete 766-byte segment |
| CODE2.bin | `0001023a` | `seek_protection_track` | byte-exact-assembly | CODE2.s reproduces the complete 766-byte segment |
| CODE2.bin | `00010264` | `read_address_header` | byte-exact-assembly | CODE2.s reproduces the complete 766-byte segment |
| CODE2.bin | `00010282` | `disable_debugger` | byte-exact-assembly | CODE2.s reproduces the complete 766-byte segment |
| CODE2.bin | `000102ca` | `run_copy_protection_check` | byte-exact-assembly | CODE2.s reproduces the complete 766-byte segment |
| CODE3.bin | `00010000` | `create_game_windows` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE3.bin | `000100e6` | `show_startup_intro` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE3.bin | `000101fc` | `animate_intro_wipe` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE3.bin | `0001034e` | `draw_spectrum_holobyte_logo` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE3.bin | `0001038e` | `draw_presents_card` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE3.bin | `000103ce` | `scroll_gato_title` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE3.bin | `00010474` | `init_menus` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE3.bin | `00010494` | `init_menu_resources` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE3.bin | `000104f8` | `init_island_geometry` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE3.bin | `0001066c` | `init_hit_regions` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE3.bin | `00010bda` | `validate_game_windows` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE4.bin | `00010000` | `about_dialog` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE4.bin | `0001003c` | `level_dialog` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE4.bin | `00010156` | `show_target_book` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE4.bin | `00010332` | `show_history` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE4.bin | `000103cc` | `show_shortcuts` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE4.bin | `0001044c` | `mission_time_alert` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE5.bin | `00010000` | `sub_settings_dialog` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE5.bin | `000101e0` | `ship_settings_dialog` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE5.bin | `00010602` | `update_ship_settings_controls` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE6.bin | `00010000` | `save_load_dialog` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE6.bin | `000100ae` | `quit_dialog` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE6.bin | `00010104` | `confirm_new_game` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE6.bin | `00010180` | `save_game` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE6.bin | `0001025c` | `load_game` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE6.bin | `0001052e` | `eject_game_disks` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE7.bin | `00010000` | `set_dialog_control_value` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE7.bin | `00010032` | `handle_menu_command` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE8.bin | `00010000` | `sonar_report` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE8.bin | `000103f0` | `xo_report` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE9.bin | `00010000` | `start_mission` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE9.bin | `000101a2` | `radio_message` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE9.bin | `00010246` | `radio_message_page` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE9.bin | `00010346` | `radio_message_box` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE9.bin | `000103f0` | `send_radio_message_dialog` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE9.bin | `0001048e` | `morse_char` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE9.bin | `000105a6` | `extract_bit_field` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE9.bin | `000105de` | `edit_mission_dialog` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE9.bin | `00010882` | `update_mission_editor_controls` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE9.bin | `00010c22` | `set_dialog_text` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE9.bin | `00010c62` | `get_dialog_text` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE9.bin | `00010cb6` | `set_dialog_control_hilite` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE9.bin | `00010ce8` | `read_mission_header` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE9.bin | `00010d4e` | `write_mission` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE9.bin | `00010dc8` | `load_mission` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE9.bin | `00010e42` | `write_mission_header` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE9.bin | `00010ea8` | `to_upper_ascii` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE9.bin | `00010ee2` | `is_ascii_alphanumeric` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE9.bin | `00010f6a` | `assign_ship_name` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE9.bin | `0001103e` | `release_names` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE9.bin | `00011092` | `ship_class_from_name_index` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE9.bin | `00011150` | `read_ship_slot` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE9.bin | `000111d0` | `write_ship_slot` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE9.bin | `00011250` | `edit_mission_ships` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE9.bin | `00011418` | `handle_ship_route_click` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE9.bin | `000115bc` | `handle_ship_editor_dialog_event` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE9.bin | `00011784` | `extra_missions_dialog` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE9.bin | `000118ea` | `radio_for_help` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE9.bin | `0001193e` | `mission_complete` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE10.bin | `00010000` | `draw_patrol_chart` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE10.bin | `0001016a` | `draw_quadrant_chart` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE10.bin | `0001035e` | `redraw_all` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE10.bin | `00010414` | `redraw_port` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE11.bin | `00010000` | `show_captains_log` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE11.bin | `000102b4` | `draw_log_frame` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE11.bin | `00010378` | `show_growlers_flag` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE12.bin | `00010000` | `tender_resupply` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE12.bin | `00010236` | `loadout_dialog` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE13.bin | `00010000` | `handle_content_click` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE13.bin | `00010124` | `click_control_panel` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE13.bin | `00010234` | `handle_torpedo_panel_click` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE13.bin | `0001049c` | `handle_periscope_control_click` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE13.bin | `000105b4` | `click_power_buttons` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE13.bin | `00010702` | `handle_mine_panel_click` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE13.bin | `00010960` | `click_rudder_planes` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE13.bin | `00010ace` | `set_throttle_from_click` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE14.bin | `00010000` | `show_sub_lost` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE14.bin | `000103e6` | `ship_hit` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE15.bin | `00010000` | `handle_game_key` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
| CODE15.bin | `00010778` | `plot_sub_on_chart` | semantic-reconstruction | prototype/body checked against current disassembly; compiler byte match not yet claimed |
