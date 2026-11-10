#!/bin/sh
set -eu

root=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
build="$root/tests/build"
mkdir -p "$build"

cc -std=c89 -Wall -Wextra -Werror -Wno-cast-function-type-mismatch \
  -fno-builtin -Dmain=gato_program_main -I"$root/src" \
  -c "$root/src/main.c" -o "$build/gato_main.o"
cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$build/gato_main.o" "$root/src/globals.c" \
  "$root/src/mac/hardware.c" "$root/tests/test_main_startup.c" \
  -o "$build/test_main_startup"
"$build/test_main_startup"

cc -std=c89 -Wall -Wextra -Werror \
  "$root/src/core.c" "$root/tests/test_core.c" -lm \
  -o "$build/test_core"
"$build/test_core"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/core.c" "$root/src/mac_helpers.c" \
  "$root/src/game/math.c" "$root/src/game/radio.c" \
  "$root/tests/test_math.c" \
  -o "$build/test_math"
"$build/test_math"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/game/radio_message.c" "$root/tests/test_radio_message.c" \
  -o "$build/test_radio_message"
"$build/test_radio_message"
echo "Mac radio-message tests passed"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/globals.c" "$root/src/game/morse.c" \
  "$root/tests/test_morse.c" \
  -o "$build/test_morse"
"$build/test_morse"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/globals.c" "$root/src/game/radio_dialogs.c" \
  "$root/tests/test_radio_dialogs.c" \
  -o "$build/test_radio_dialogs"
"$build/test_radio_dialogs"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/core.c" "$root/src/mac_helpers.c" \
  "$root/src/globals.c" "$root/src/game/math.c" \
  "$root/src/game/ships.c" "$root/src/game/submarine.c" \
  "$root/src/game/torpedoes.c" \
  "$root/tests/test_ships.c" \
  -o "$build/test_ships"
"$build/test_ships"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/globals.c" "$root/src/game/savegame.c" \
  "$root/tests/test_savegame.c" \
  -o "$build/test_savegame"
"$build/test_savegame"
echo "Mac save-game tests passed"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/globals.c" "$root/src/game/update.c" \
  "$root/tests/test_update.c" \
  -o "$build/test_update"
"$build/test_update"
echo "Mac simulation-step tests passed"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/globals.c" "$root/src/game/tick.c" \
  "$root/tests/test_tick.c" \
  -o "$build/test_tick"
"$build/test_tick"
echo "Mac outer-tick tests passed"

cc -std=c89 -Wall -Wextra -Werror -Wno-cast-function-type-mismatch \
  -fno-builtin -I"$root/src" \
  "$root/src/globals.c" "$root/src/game/mission_loop.c" \
  "$root/tests/test_mission_loop.c" \
  -o "$build/test_mission_loop"
"$build/test_mission_loop"
echo "Mac mission-loop tests passed"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/globals.c" "$root/src/game/code14_sound_data.c" \
  "$root/src/game/loss.c" "$root/tests/test_loss.c" \
  -o "$build/test_loss"
"$build/test_loss"
echo "Mac submarine-loss tests passed"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/globals.c" "$root/src/game/code14_sound_data.c" \
  "$root/src/game/ship_hit.c" \
  "$root/tests/test_ship_hit.c" \
  -o "$build/test_ship_hit"
"$build/test_ship_hit"
echo "Mac ship-hit tests passed"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/globals.c" "$root/src/game/code1_attack_sound_data.c" \
  "$root/src/game/ship_move.c" "$root/tests/test_ship_move.c" \
  -o "$build/test_ship_move"
"$build/test_ship_move"
echo "Mac ship-movement tests passed"

cc -std=c89 -Wall -Wextra -Werror -Wno-cast-function-type-mismatch \
  -fno-builtin -I"$root/src" \
  "$root/src/globals.c" "$root/src/game/ship_contacts.c" \
  "$root/tests/test_ship_contacts.c" \
  -o "$build/test_ship_contacts"
"$build/test_ship_contacts"
echo "Mac ship-contact tests passed"

cc -std=c89 -Wall -Wextra -Werror -Wno-cast-function-type-mismatch \
  -fno-builtin -I"$root/src" \
  "$root/src/globals.c" "$root/src/game/code1_detection_sound_data.c" \
  "$root/src/game/ship_detection.c" "$root/tests/test_ship_detection.c" \
  -o "$build/test_ship_detection"
"$build/test_ship_detection"
echo "Mac ship-detection tests passed"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/globals.c" "$root/src/game/gauges.c" \
  "$root/tests/test_gauges.c" \
  -o "$build/test_gauges"
"$build/test_gauges"
echo "Mac gauge-dispatch tests passed"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/globals.c" "$root/src/game/oxygen_gauge.c" \
  "$root/tests/test_oxygen_gauge.c" \
  -o "$build/test_oxygen_gauge"
"$build/test_oxygen_gauge"
echo "Mac oxygen-gauge tests passed"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/globals.c" "$root/src/game/dial_gauges.c" \
  "$root/tests/test_dial_gauges.c" \
  -o "$build/test_dial_gauges"
"$build/test_dial_gauges"
echo "Mac dial-gauge tests passed"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/globals.c" "$root/src/game/control_panel.c" \
  "$root/tests/test_control_panel.c" \
  -o "$build/test_control_panel"
"$build/test_control_panel"
echo "Mac control-panel tests passed"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/globals.c" "$root/src/game/mine_panel.c" \
  "$root/tests/test_mine_panel.c" \
  -o "$build/test_mine_panel"
"$build/test_mine_panel"
echo "Mac mine-panel tests passed"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/globals.c" "$root/src/game/view_background.c" \
  "$root/tests/test_view_background.c" \
  -o "$build/test_view_background"
"$build/test_view_background"
echo "Mac view-background tests passed"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/globals.c" "$root/src/game/damage.c" \
  "$root/tests/test_damage.c" \
  -o "$build/test_damage"
"$build/test_damage"
echo "Mac damage-state tests passed"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/globals.c" "$root/src/game/damage_panel.c" \
  "$root/tests/test_damage_panel.c" \
  -o "$build/test_damage_panel"
"$build/test_damage_panel"
echo "Mac damage-panel tests passed"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/globals.c" "$root/src/game/radar.c" \
  "$root/tests/test_radar.c" \
  -o "$build/test_radar"
"$build/test_radar"
echo "Mac radar-update tests passed"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/globals.c" "$root/src/game/radar_scope.c" \
  "$root/tests/test_radar_scope.c" \
  -o "$build/test_radar_scope"
"$build/test_radar_scope"
echo "Mac radar-scope tests passed"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/game/loadout_dialog.c" "$root/src/mac/dialog_controls.c" \
  "$root/tests/test_loadout_dialog.c" \
  -o "$build/test_loadout_dialog"
"$build/test_loadout_dialog"
echo "Mac loadout-dialog tests passed"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/globals.c" "$root/src/game/tender_resupply.c" \
  "$root/tests/test_tender_resupply.c" \
  -o "$build/test_tender_resupply"
"$build/test_tender_resupply"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/game/drawing.c" "$root/tests/test_drawing.c" \
  -o "$build/test_drawing"
"$build/test_drawing"
echo "Mac drawing-primitive tests passed"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/globals.c" "$root/src/game/buttons.c" \
  "$root/tests/test_buttons.c" \
  -o "$build/test_buttons"
"$build/test_buttons"
echo "Mac panel-button tests passed"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/globals.c" "$root/src/game/periscope_indicators.c" \
  "$root/tests/test_periscope_indicators.c" \
  -o "$build/test_periscope_indicators"
"$build/test_periscope_indicators"
echo "Mac periscope-indicator tests passed"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/globals.c" "$root/src/game/periscope_view.c" \
  "$root/tests/test_periscope_view.c" \
  -o "$build/test_periscope_view"
"$build/test_periscope_view"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/mac/ports.c" "$root/tests/test_ports.c" \
  -o "$build/test_ports"
"$build/test_ports"
echo "Mac port-constructor tests passed"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/globals.c" "$root/src/game/dialogs.c" \
  "$root/tests/test_dialogs.c" \
  -o "$build/test_dialogs"
"$build/test_dialogs"
echo "Mac dialog tests passed"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/game/quit_dialog.c" "$root/src/mac/eject.c" \
  "$root/tests/test_quit_dialog.c" \
  -o "$build/test_quit_dialog"
"$build/test_quit_dialog"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/globals.c" "$root/src/game/reports_dialogs.c" \
  "$root/tests/test_reports_dialogs.c" \
  -o "$build/test_reports_dialogs"
"$build/test_reports_dialogs"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/globals.c" "$root/src/game/settings_dialogs.c" \
  "$root/tests/test_settings_dialogs.c" \
  -o "$build/test_settings_dialogs"
"$build/test_settings_dialogs"

cc -std=c89 -Wall -Wextra -Werror -Wno-uninitialized \
  -fno-builtin -I"$root/src" \
  "$root/src/globals.c" "$root/src/game/captains_log.c" \
  "$root/tests/test_captains_log.c" \
  -o "$build/test_captains_log"
"$build/test_captains_log"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/globals.c" "$root/src/game/officer_reports.c" \
  "$root/tests/test_officer_reports.c" \
  -o "$build/test_officer_reports"
"$build/test_officer_reports"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/globals.c" "$root/src/game/redraw.c" \
  "$root/tests/test_redraw.c" \
  -o "$build/test_redraw"
"$build/test_redraw"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/globals.c" "$root/src/game/redraw_port.c" \
  "$root/tests/test_redraw_port.c" \
  -o "$build/test_redraw_port"
"$build/test_redraw_port"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/globals.c" "$root/src/game/charts.c" \
  "$root/tests/test_charts.c" \
  -o "$build/test_charts"
"$build/test_charts"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/globals.c" "$root/src/game/chart_marker.c" \
  "$root/tests/test_chart_marker.c" \
  -o "$build/test_chart_marker"
"$build/test_chart_marker"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/game/throttle_click.c" \
  "$root/tests/test_throttle_click.c" \
  -o "$build/test_throttle_click"
"$build/test_throttle_click"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/globals.c" "$root/src/game/power_click.c" \
  "$root/tests/test_power_click.c" \
  -o "$build/test_power_click"
"$build/test_power_click"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/globals.c" "$root/src/game/periscope_click.c" \
  "$root/tests/test_periscope_click.c" \
  -o "$build/test_periscope_click"
"$build/test_periscope_click"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/globals.c" "$root/src/game/panel_click.c" \
  "$root/tests/test_panel_click.c" \
  -o "$build/test_panel_click"
"$build/test_panel_click"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/globals.c" "$root/src/game/helm_click.c" \
  "$root/tests/test_helm_click.c" \
  -o "$build/test_helm_click"
"$build/test_helm_click"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/globals.c" "$root/src/game/code13_sound_data.c" \
  "$root/src/game/torpedo_click.c" \
  "$root/tests/test_torpedo_click.c" \
  -o "$build/test_torpedo_click"
"$build/test_torpedo_click"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/globals.c" "$root/src/game/mine_click.c" \
  "$root/tests/test_mine_click.c" \
  -o "$build/test_mine_click"
"$build/test_mine_click"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/globals.c" "$root/src/game/content_click.c" \
  "$root/tests/test_content_click.c" \
  -o "$build/test_content_click"
"$build/test_content_click"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/globals.c" "$root/src/game/keyboard.c" \
  "$root/tests/test_keyboard.c" \
  -o "$build/test_keyboard"
"$build/test_keyboard"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/globals.c" "$root/src/game/event.c" \
  "$root/tests/test_event.c" \
  -o "$build/test_event"
"$build/test_event"

cc -std=c89 -Wall -Wextra -Werror -Wno-cast-function-type-mismatch \
  -fno-builtin -I"$root/src" \
  "$root/src/globals.c" "$root/src/game/menu_handler.c" \
  "$root/tests/test_menu_handler.c" \
  -o "$build/test_menu_handler"
"$build/test_menu_handler"
echo "Mac menu-dispatch tests passed"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/globals.c" "$root/src/game/code13_sound_data.c" \
  "$root/src/mac/sound.c" "$root/tests/test_sound.c" \
  -o "$build/test_sound"
"$build/test_sound"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/globals.c" "$root/src/game/island_geometry.c" \
  "$root/tests/test_island_geometry.c" \
  -o "$build/test_island_geometry"
"$build/test_island_geometry"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/globals.c" "$root/src/mac/hit_regions.c" \
  "$root/tests/test_hit_regions.c" \
  -o "$build/test_hit_regions"
"$build/test_hit_regions"
echo "Mac hit-region tests passed"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/globals.c" "$root/src/mac/initialization.c" \
  "$root/tests/test_initialization.c" \
  -o "$build/test_initialization"
"$build/test_initialization"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/globals.c" "$root/src/mac/window_updates.c" \
  "$root/tests/test_window_updates.c" \
  -o "$build/test_window_updates"
"$build/test_window_updates"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/globals.c" "$root/src/mac/intro.c" \
  "$root/tests/test_intro.c" \
  -o "$build/test_intro"
"$build/test_intro"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/game/alert.c" "$root/tests/test_alert.c" \
  -o "$build/test_alert"
"$build/test_alert"
echo "Mac alert tests passed"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/game/mission_files.c" "$root/tests/test_mission_files.c" \
  -o "$build/test_mission_files"
"$build/test_mission_files"
echo "Mac mission-file tests passed"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/globals.c" "$root/src/game/ship_names.c" \
  "$root/tests/test_ship_names.c" \
  -o "$build/test_ship_names"
"$build/test_ship_names"
echo "Mac ship-name tests passed"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/globals.c" "$root/src/game/missions.c" \
  "$root/tests/test_missions.c" \
  -o "$build/test_missions"
"$build/test_missions"
echo "Mac mission-start tests passed"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/globals.c" "$root/src/game/extra_missions_dialog.c" \
  "$root/tests/test_extra_missions_dialog.c" \
  -o "$build/test_extra_missions_dialog"
"$build/test_extra_missions_dialog"
echo "Mac extra-missions-dialog tests passed"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/globals.c" "$root/src/game/mission_results.c" \
  "$root/tests/test_mission_completion.c" \
  -o "$build/test_mission_completion"
"$build/test_mission_completion"

cc -std=c89 -fno-builtin -I"$root/src" \
  -c "$root/tests/test_layout.c" -o "$build/test_layout.o"
echo "binary layout tests passed"

cc -std=c89 -fno-builtin -I"$root/src" \
  "$root/src/game/mission_editor.c" "$root/tests/test_editor.c" \
  -o "$build/test_editor"
"$build/test_editor"
echo "mission editor tests passed"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/globals.c" "$root/src/mac/dialog_controls.c" \
  "$root/src/game/mission_editor.c" \
  "$root/src/game/mission_editor_dialog.c" \
  "$root/tests/test_mission_editor_dialog.c" \
  -o "$build/test_mission_editor_dialog"
"$build/test_mission_editor_dialog"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/globals.c" "$root/src/game/ship_route_editor.c" \
  "$root/tests/test_ship_route_editor.c" \
  -o "$build/test_ship_route_editor"
"$build/test_ship_route_editor"

cc -std=c89 -Wall -Wextra -Werror \
  "$root/tests/support/copy_protection_model.c" \
  "$root/tests/test_copy_protection.c" \
  -I"$root/tests/support" \
  -o "$build/test_copy_protection"
"$build/test_copy_protection"
python3 "$root/tools/verify_code2_assembly.py"
echo "copy protection model and byte-exact assembly tests passed"

python3 "$root/tools/decode_ship_list.py" --verify
python3 "$root/tools/decode_game_data.py" --verify
python3 "$root/tools/decode_code_resources.py" verify
python3 "$root/tools/decode_sounds.py"
python3 "$root/tools/generate_resource_manifest.py"

cc -std=c89 -Wall -Wextra -Werror -fno-builtin -I"$root/src" \
  "$root/src/mac_helpers.c" "$root/tests/test_mac_helpers.c" \
  -o "$build/test_mac_helpers"
"$build/test_mac_helpers"
echo "Mac helper tests passed"

for source in "$root"/src/core.c "$root"/src/mac_helpers.c \
              "$root"/src/game/*.c "$root"/src/mac/*.c; do
  cc -std=c89 -fno-builtin \
    -Wno-implicit-function-declaration \
    -Wno-int-conversion \
    -Wno-pointer-sign \
    -Wno-incompatible-pointer-types \
    -fsyntax-only -I"$root/src" "$source"
done

python3 "$root/tools/verify_source.py"
python3 "$root/tools/verify_consulair_runtime_integration.py"
python3 "$root/../analysis/consulair-runtime/verify_runtime_symbol_sync.py"

"$root/rsrc/verify_resources.sh"
python3 "$root/tools/verify_media.py"
