/*
 * Mac-only mission and ship editor model.
 *
 * Shared data transformations used by the exact CODE9 mission-header and
 * graphical ship-route editor routines.
 */

#include "gato.h"


void mission_editor_select_category(MissionHeader *mission,int dialog_item)
{
  if (dialog_item >= 5 && dialog_item <= 7) {
    mission->category = dialog_item - 4;
  }
}


void mission_editor_select_quadrant(MissionHeader *mission,int dialog_item)
{
  if (dialog_item >= 8 && dialog_item <= 27) {
    mission->target_quadrant = dialog_item - 7;
  }
}


void mission_editor_select_ship_count(MissionHeader *mission,int dialog_item)
{
  if (dialog_item >= 28 && dialog_item <= 35) {
    mission->ship_count = dialog_item - 27;
  }
}


void mission_editor_select_required(MissionHeader *mission,int dialog_item)
{
  if (dialog_item >= 36 && dialog_item <= 43) {
    mission->required = dialog_item - 35;
  }
}


void mission_editor_select_time_limit(MissionHeader *mission,int dialog_item)
{
  if (dialog_item >= 44 && dialog_item <= 49) {
    mission->hours = (dialog_item - 44) * 15;
  }
}


void ship_editor_begin_ship(ShipSlot *ship)
{
  ship->next_waypoint = 1;
  ship->waypoint_count = 0;
  ship->loop_waypoint = 1;
  ship->ship_class = PT_BOAT;
}


bool ship_editor_add_waypoint(ShipSlot *ship,Point chart_point)
{
  int waypoint;

  if (ship->waypoint_count == 20 || chart_point.h < 18 || chart_point.h > 291) {
    return false;
  }
  waypoint = ++ship->waypoint_count;
  ship->waypoint_x[waypoint] = (chart_point.h - 18) * 909;
  ship->waypoint_y[waypoint] = chart_point.v * 909;
  return true;
}


void ship_editor_loop_from_last_waypoint(ShipSlot *ship)
{
  ship->loop_waypoint = ship->waypoint_count;
}


void ship_editor_select_class(ShipSlot *ship,int dialog_item)
{
  if (dialog_item >= 6 && dialog_item <= 10) {
    ship->ship_class = dialog_item - 6;
  }
}


bool ship_editor_can_save(const ShipSlot *ship)
{
  return ship->waypoint_count != 0;
}
