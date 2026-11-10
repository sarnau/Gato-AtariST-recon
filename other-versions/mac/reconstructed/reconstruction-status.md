# Clean reconstruction status

The current Ghidra baseline contains 180 real functions. Only the clean,
buildable source under `src/` counts as reconstructed source.

The clean source currently promotes all 160 C application functions and all
11 hand-written CODE2 boundaries. The other nine functions are linked from
the preserved official Consulair compiler/runtime assembly sources.

## Promoted exact functions

| CODE | Functions |
| --- | --- |
| CODE1 | `CtoPStr`, `PtoCStr`, `play_sound`, `invert_gauge_panel`, `main`, `game_tick`, `sub_update`, `sub_speed`, `sub_move_position`, `sub_turn`, `sub_depth`, `sub_oxygen`, `draw_oxygen_gauge`, `draw_oxygen_bar`, `sub_power`, `torpedo_update`, `mines_update`, `create_and_set_port`, `launch_torpedo`, `draw_round_gauge`, `clear_screen`, `draw_torpedo_count`, `draw_tube_panel`, `radar_update`, `radar_draw_scope`, `update_ship_radar_echo`, `mission_tick`, `update_gauges`, `draw_dial_value`, `draw_dial_needle`, `update_level_readout`, `draw_dial_digits`, `draw_level_readout`, `draw_helm_buttons`, `flash_button`, `draw_power_buttons`, `draw_periscope_direction_indicator`, `draw_periscope_lamp`, `draw_view_background`, `draw_control_panel`, `draw_throttle_knob`, `draw_water_region`, `lay_mine`, `draw_tube_button`, `draw_mines_left`, `draw_mine_control_panel`, `draw_panel_number`, `draw_needle`, `draw_dot`, `draw_string`, `draw_crosshair`, `draw_periscope_view`, `alert`, `isin`, `long_abs`, `distance`, `ship_init`, `ship_move`, `ship_detect_sub`, `course_to`, `isqrt`, `reverse_string`, `integer_to_string`, `delay_ticks`, `copy_rect`, `remove_mine`, `damage_subsystem`, `draw_damage_panel`, `resolve_ship_contacts`, `handle_event`, `strlen`, `strcpy`, `strcat`, `fs_open`, `fs_read`, `fs_write`, `fs_close`, `set_file_position`, `_SWAP`, `sound_hardware_unavailable` |
| CODE2 | `copy_protection_entry`, `verify_original_disk`, `finish_disk_access`, `push_address_disk_entry`, `drive_command`, `measure_bytes_to_sync`, `delay_via_ticks`, `seek_protection_track`, `read_address_header`, `disable_debugger`, `run_copy_protection_check` |
| CODE3 | `create_game_windows`, `show_startup_intro`, `animate_intro_wipe`, `draw_spectrum_holobyte_logo`, `draw_presents_card`, `scroll_gato_title`, `init_menus`, `init_menu_resources`, `init_island_geometry`, `init_hit_regions`, `validate_game_windows` |
| CODE4 | `about_dialog`, `level_dialog`, `show_target_book`, `show_history`, `show_shortcuts`, `mission_time_alert` |
| CODE5 | `sub_settings_dialog`, `ship_settings_dialog`, `update_ship_settings_controls` |
| CODE6 | `save_load_dialog`, `quit_dialog`, `confirm_new_game`, `save_game`, `load_game`, `eject_game_disks` |
| CODE7 | `set_dialog_control_value`, `handle_menu_command` |
| CODE8 | `sonar_report`, `xo_report` |
| CODE9 | `start_mission`, `radio_message`, `radio_message_page`, `radio_message_box`, `send_radio_message_dialog`, `morse_char`, `extract_bit_field`, `edit_mission_dialog`, `update_mission_editor_controls`, `set_dialog_text`, `get_dialog_text`, `set_dialog_control_hilite`, `read_mission_header`, `write_mission`, `load_mission`, `write_mission_header`, `assign_ship_name`, `release_names`, `ship_class_from_name_index`, `read_ship_slot`, `write_ship_slot`, `edit_mission_ships`, `handle_ship_route_click`, `handle_ship_editor_dialog_event`, `to_upper_ascii`, `is_ascii_alphanumeric`, `extra_missions_dialog`, `radio_for_help`, `mission_complete` |
| CODE10 | `draw_patrol_chart`, `draw_quadrant_chart`, `redraw_all`, `redraw_port` |
| CODE11 | `show_captains_log`, `draw_log_frame`, `show_growlers_flag` |
| CODE12 | `tender_resupply`, `loadout_dialog` |
| CODE13 | `handle_content_click`, `click_control_panel`, `handle_torpedo_panel_click`, `handle_periscope_control_click`, `click_power_buttons`, `handle_mine_panel_click`, `click_rudder_planes`, `set_throttle_from_click` |
| CODE14 | `show_sub_lost`, `ship_hit` |
| CODE15 | `handle_game_key`, `plot_sub_on_chart` |

CODE2 is recovered as 68000 assembly rather than pseudo-C. Its ten labels map
one-for-one to the verified Ghidra boundaries, and the assembled output is
identical to the original 766-byte segment.

## Verified foundations

- CODE1 offsets `0000`-`01ED` are the Consulair startup, A5-world, exit,
  32-bit multiply/divide, and string-runtime support. They remain distinct
  compiler/runtime boundaries and are now integrated through
  `src/mac/consulair_runtime.asm`, which selects the preserved official
  `DeskMacCLib.Asm`, `initglobals.asm`, and `Math.asm` sources. The
  self-modifying A-line bridge at `0222` is retained in that assembly source;
  clean application C uses direct official Toolbox/OS calls such as `PBWrite`.

- 24 packed Macintosh structures and 24 enums, including `$FF` true states and
  the verified dialog and picture resource IDs.
  `TubePanel` is 452 bytes; its previously unidentified tail is the torpedo
  counter position plus the two door-lamp and counter rectangles.
  The `Sub` bytes before it now expose the mine-control rectangles, text
  positions, and selected-tube index; `TubeSlot` offset 6 is the mine delay.
  `Helm` is 10 bytes and includes its centered-state lamp rectangle.
- The replayable Ghidra model now contains 43 structures, 23 enums, and two
  Sony driver function definitions. It adds
  the complete 2,200-byte `MissionFile`, 3,996-byte `GameSaveFile`, 38-byte
  `ShipListRecord`, classic 14-byte `BitMap`, and a sparse 5,632-byte
  `A5GameGlobals` view. The A5 view names only instruction-corroborated ranges:
  menus, window rectangles, hit regions, patterns, ports, simulation/status
  records, the periscope bitmap, timing values, chart tables, and ship-name
  usage.
- The File Manager, sound driver, Sony driver, and disk-eject paths now use
  independently sized parameter blocks: `IOParamHeader` (26), `IOOpenParam`
  (32), `IOParam`/`CntrlParam` (50), and the 64-byte CODE2
  `SonyReadParameterBlock`. Twenty-six evidence-backed stack locals persist in
  Ghidra; the full address/offset ledger is in
  `analysis/macintosh-current/parameter-block-audit.md` and
  `local-variable-recovery.md`.
- The structure-gap audit identifies the first 242 bytes of `GameState` as an
  unreferenced but structurally valid legacy `ShipSlot`, now named
  `legacy_ship_record`. Every remaining gap is classified as padding, zeroed
  unused storage, or opaque legacy storage without inventing semantics; see
  `analysis/macintosh-current/reserved-field-audit.md`.
- Register-aware prototype and semantic-name replay entries for all 180 verified
  function boundaries, including all eleven CODE2 functions. The live replay
  report verifies every name and custom register-storage prototype.
- The live A5 replay now binds 914 references on 913 instructions across the
  15 segments. Equates and non-destructive comments identify ports, patterns,
  menus, timing globals, status/progress fields, arrays, nested rectangles and
  the recovered static flags. A relocatable block at a synthetic high analysis
  address now also turns the
  numeric displacements into typed `a5_globals_model.<field>` expressions in
  the decompiler without claiming an absolute runtime A5 value.
- CODE 0 and CODE 255 are completely decoded into readable JSON/TSV and
  rebuild byte-for-byte: 92 function slots, 44 external-data slots, and 35
  initialized-global records. They are also imported into `Gato_mac` as typed
  data programs with structured headers/records, semantic labels, and per-entry
  evidence comments. The final anonymous runtime entries are now
  `START`, `__GetGlobals`, and `CatchSignal`, matching the MacCLib startup and
  documented Mac C signal mechanism.
- A-line instructions carry the recovered Toolbox wrapper prototype and their
  OS-register or Toolbox-Pascal ABI classification. The internal `Signal`
  entry at CODE1 `$0122` is disassembled and modeled as the non-local
  counterpart of `CatchSignal`; signed and unsigned division explicitly record
  the D1 quotient plus D0 remainder, and the `$0222` bridge is marked as
  deliberate self-modifying runtime code.
- All 1,121 decoded A-line instructions are annotated in the live Ghidra
  project. Nineteen resource/runtime-only traps have an ABI classification but
  intentionally no invented C wrapper prototype. The reproducible decompiler
  artifact audit keeps residual `extraout`, `CONCAT`, partial-width, and generic
  local syntax separate from the clean reconstructed source; unsupported bulk
  renames are not applied. A direct live/export reconciliation explains the
  1,121-to-1,116 difference: eight literal trap sites are absent from
  decompiled C, while three trap expressions come from typed call overrides.
- Every recovered Toolbox-Pascal trap comment now records the verified wrapper
  prototype plus its argument-byte total and result-slot width. This models
  stack effects without inventing D0 returns or replacing A-line instructions
  with unsafe call overrides.
- Official documentation establishes `MacCLib.ASM`, `START`, the initialization
  sequence, arithmetic support, `QD`, and the `CatchSignal`/`Signal` mechanism.
  The preserved distribution has now been downloaded from an independent
  mirror and its original DiskCopy images, MFS/HFS files, forks, and readable
  source copies are retained under `analysis/consulair-runtime/`. Its official
  `Math.asm` rebuilds all 182 Gato multiply/divide bytes exactly; startup,
  globals, signal, Pascal-string, and `pbCall` sources independently confirm
  the remaining runtime names and ABIs.
- The Consulair guide's calling-convention rules have been checked against all
  180 live Ghidra prototypes: every ordinary parameter occupies sequential
  `D0`-`D6` storage, every pointer result uses `A0`, and every ordinary scalar
  result uses `D0`. The only non-`D0` scalar results are the four compiler
  arithmetic helpers and CODE2's hand-written byte-measure routine, whose
  exceptional result registers are proved directly by their instructions and
  call sites. `Signal` is modeled as `void`/no-return, and `START` is also
  marked no-return because it terminates through `_ExitToShell`.
- The guide's 32-bit, two-byte-aligned standard `int` model is now active in
  all 17 CODE programs. An evidence-bounded source audit corrected ordinary
  `int` declarations where signatures or semantics distinguish them from
  `long`, while preserving Toolbox, serialized-layout, word-operation, and
  genuinely ambiguous declarations. See
  `analysis/macintosh-current/integer-type-audit.md`.
- All 13 stale `CALL_RETURN` overrides on calls to `LMULS` and
  all seven on calls to `LDIVS` have been removed. The only two
  remaining overrides are intentional tail branches from the signed helpers
  into their unsigned cores at CODE1 offsets `$014e` and `$018e`.
- All 89 records in `Ship List.data` are decoded and checked entry-by-entry.
  The readable table rebuilds the original 3,382 bytes exactly, including the
  non-displayed trailing bytes in each fixed 32-byte name field.
- All 30 records in `Mission File.data` and all six `Game0.data`-`Game5.data`
  templates decode to readable JSON and rebuild byte-for-byte. Unknown and
  reserved fields are preserved explicitly rather than normalized away.
- Macintosh parameter-block file I/O and Toolbox math calls.
- Two storage-alias regressions found by the A5 pass are corrected in the C:
  `-$250(a5)` is the mission-loop delta used by laid-mine timers, while
  `-$217(a5)` is the single periscope-view dirty flag also cleared by
  `load_game`. The duplicate `ship_delta_ticks` and `radar_needs_redraw`
  variables have been removed.
- Tests for layouts, arithmetic, ships, torpedoes, mines, the exact Macintosh
  save image, post-load menus, editor behavior, copy protection, C/Pascal
  strings, the complete control-panel render dispatch, damage state/panel
  rendering, radar sweep timing/state transitions, the CODE14 loss wipe, and
  the ship hit/sink state and plume renderer. QuickDraw hit-region tests also
  verify all 36 island outlines are ovals with the Mac /6, /3, and 2-pixel
  insets.

The 16-byte CODE14 submarine-loss command and distinct 520-byte sampled ship
explosion are preserved byte-for-byte, and both
70-line explosion sprays in `ship_hit` follow the Macintosh Random, pattern,
coordinate, port-switch, and radar-update sequence. The remaining
non-promoted boundaries are compiler/runtime support. Atari source is used
only to suggest intent and is accepted only where Macintosh constants, field
offsets, calls, and control flow agree.

The 190 non-code resources are represented by readable Rez sources under
`rsrc/`. A Rez/DeRez round trip verifies their standard contents. `CODE`
resources are intentionally excluded, and nonstandard bytes after some typed
`DITL` arrays are retained only as DeRez comments.

The media validator independently renders all 118 PICTs, 10 ICONs, and the
startup screen and compares the pixels with the checked-in artwork. It also
locates every recovered sound array in the original CODE payloads and verifies
the internal big-endian record lengths. The arrays now have exact named
`SoundRecord16`, `SoundRecord22`, `SoundRecord226`, `SoundRecord264`, or
`SoundRecord520` types in C and Ghidra. CODE14 data units cleaned up interactively in
Ghidra are preserved by the replay script; it adds semantic labels without
clearing or replacing existing arrays and strings.

The 13 Sound Driver buffers are also decoded semantically under `data/sounds/`:
nine square-wave commands become documented tone triplets and four free-form
commands expose their original waveform bytes and 16.16 playback counts. The
generated WAV and AIFF files are previews; the C arrays remain the byte-exact
authoritative data.

`data/resource-manifest.json` and its TSV/Markdown views join all 190 Rez
resources to the 56 symbolic C IDs. The audit finds no duplicate type/ID pairs,
no missing symbolic resources, and no DLOG without a DITL. DITLs 3000 and 3001
are documented legacy save-before-open/save-before-quit item lists rather than
pairing errors.
