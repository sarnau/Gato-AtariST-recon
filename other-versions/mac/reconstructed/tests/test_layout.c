#include "../src/gato.h"

#define LAYOUT_CHECK(name, expression) \
  typedef char layout_check_##name[(expression) ? 1 : -1]

LAYOUT_CHECK(mission_size, sizeof(MissionHeader) == 264);
LAYOUT_CHECK(mission_category,
             __builtin_offsetof(MissionHeader, category) == 258);
LAYOUT_CHECK(mission_target,
             __builtin_offsetof(MissionHeader, target_quadrant) == 260);

LAYOUT_CHECK(ship_size, sizeof(ShipSlot) == 242);
LAYOUT_CHECK(ship_hit_points,
             __builtin_offsetof(ShipSlot, hit_points) == 31);
LAYOUT_CHECK(ship_waypoint_x,
             __builtin_offsetof(ShipSlot, waypoint_x) == 34);
LAYOUT_CHECK(ship_course,
             __builtin_offsetof(ShipSlot, course) == 218);
LAYOUT_CHECK(ship_class,
             __builtin_offsetof(ShipSlot, ship_class) == 232);
LAYOUT_CHECK(ship_name,
             __builtin_offsetof(ShipSlot, name_index) == 234);
LAYOUT_CHECK(ship_speed,
             __builtin_offsetof(ShipSlot, speed) == 238);

LAYOUT_CHECK(mine_slot_size, sizeof(MineSlot) == 12);
LAYOUT_CHECK(tube_slot_size, sizeof(TubeSlot) == 38);
LAYOUT_CHECK(tube_heading,
             __builtin_offsetof(TubeSlot, heading) == 10);
LAYOUT_CHECK(tube_rect, __builtin_offsetof(TubeSlot, rect) == 26);
LAYOUT_CHECK(tube_text_y, __builtin_offsetof(TubeSlot, text_y) == 34);
LAYOUT_CHECK(tube_text_x, __builtin_offsetof(TubeSlot, text_x) == 36);
LAYOUT_CHECK(tube_panel_size, sizeof(TubePanel) == 452);
LAYOUT_CHECK(tube_panel_text_y,
             __builtin_offsetof(TubePanel, torpedo_text_y) == 424);
LAYOUT_CHECK(tube_panel_text_x,
             __builtin_offsetof(TubePanel, torpedo_text_x) == 426);
LAYOUT_CHECK(tube_panel_stern_lamp,
             __builtin_offsetof(TubePanel, stern_door_lamp) == 428);
LAYOUT_CHECK(tube_panel_bow_lamp,
             __builtin_offsetof(TubePanel, bow_door_lamp) == 436);
LAYOUT_CHECK(tube_panel_count_rect,
             __builtin_offsetof(TubePanel, torpedo_count_rect) == 444);
LAYOUT_CHECK(dial_size, sizeof(Dial) == 38);
LAYOUT_CHECK(periscope_size, sizeof(Periscope) == 10);
LAYOUT_CHECK(throttle_size, sizeof(Throttle) == 2);
LAYOUT_CHECK(helm_size, sizeof(Helm) == 10);
LAYOUT_CHECK(helm_centered_lamp,
             __builtin_offsetof(Helm, centered_lamp) == 2);
LAYOUT_CHECK(level_gauge_size, sizeof(LevelGauge) == 32);
LAYOUT_CHECK(oxygen_gauge_size, sizeof(OxygenGauge) == 16);
LAYOUT_CHECK(power_panel_size, sizeof(PowerPanel) == 34);
LAYOUT_CHECK(flash_size, sizeof(Flash) == 10);

LAYOUT_CHECK(sub_size, sizeof(Sub) == 3416);
LAYOUT_CHECK(sub_tube_panel,
             __builtin_offsetof(Sub, tube_panel) == 222);
LAYOUT_CHECK(sub_mine_lamp,
             __builtin_offsetof(Sub, mine_ready_lamp) == 42);
LAYOUT_CHECK(sub_mines_left_position,
             __builtin_offsetof(Sub, mines_left_position) == 206);
LAYOUT_CHECK(sub_selected_tube,
             __builtin_offsetof(Sub, selected_tube) == 218);
LAYOUT_CHECK(sub_depth, __builtin_offsetof(Sub, depth) == 674);
LAYOUT_CHECK(sub_radar_angle,
             __builtin_offsetof(Sub, radar_angle) == 810);
LAYOUT_CHECK(sub_battery, __builtin_offsetof(Sub, battery) == 820);
LAYOUT_CHECK(sub_position, __builtin_offsetof(Sub, x) == 900);
LAYOUT_CHECK(sub_mission, __builtin_offsetof(Sub, mission) == 970);
LAYOUT_CHECK(sub_ships, __builtin_offsetof(Sub, ships) == 1238);

LAYOUT_CHECK(game_state_size, sizeof(GameState) == 3658);
LAYOUT_CHECK(game_state_legacy_ship,
             __builtin_offsetof(GameState, legacy_ship_record) == 0);
LAYOUT_CHECK(game_state_sub, __builtin_offsetof(GameState, sub) == 242);
LAYOUT_CHECK(event_record_size, sizeof(EventRecord) == 16);
LAYOUT_CHECK(date_time_size, sizeof(DateTimeRec) == 14);
LAYOUT_CHECK(sub_condition_size, sizeof(SubCondition) == 40);
LAYOUT_CHECK(game_status_size, sizeof(GameStatus) == 52);
LAYOUT_CHECK(ship_settings_size, sizeof(ShipSettings) == 18);
LAYOUT_CHECK(mission_progress_size, sizeof(MissionProgress) == 26);
