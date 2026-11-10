#include "../src/gato.h"


int main(void)
{
  MissionHeader mission = {{0}};
  ShipSlot ship = {0};
  Point point;

  mission_editor_select_category(&mission,7);
  mission_editor_select_quadrant(&mission,27);
  mission_editor_select_ship_count(&mission,35);
  mission_editor_select_required(&mission,40);
  mission_editor_select_time_limit(&mission,49);
  if (mission.category != MISSION_MINE || mission.target_quadrant != 20 ||
      mission.ship_count != 8 || mission.required != 5 || mission.hours != 75) {
    return 1;
  }

  ship_editor_begin_ship(&ship);
  if (ship_editor_can_save(&ship)) {
    return 2;
  }
  point.h = 18;
  point.v = 100;
  if (!ship_editor_add_waypoint(&ship,point)) {
    return 3;
  }
  if (ship.waypoint_x[1] != 0 || ship.waypoint_y[1] != 90900) {
    return 4;
  }
  ship_editor_loop_from_last_waypoint(&ship);
  ship_editor_select_class(&ship,10);
  if (ship.loop_waypoint != 1 || ship.ship_class != TANKER ||
      !ship_editor_can_save(&ship)) {
    return 5;
  }
  point.h = 292;
  if (ship_editor_add_waypoint(&ship,point)) {
    return 6;
  }
  return 0;
}
