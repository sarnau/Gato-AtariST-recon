/* Surface-ship simulation recovered from Macintosh CODE1. */

#include "../gato.h"

/* CODE1:36D0. */
void ship_init(ShipSlot *ship)
{
  SetPort(chart_port);
  ship->x = ship->waypoint_x[1];
  ship->y = ship->waypoint_y[1];
  ship->next_waypoint = 2;
  ship->armed = SHIP_ARMED;
  ship->echo_timer = 0;
  ship->hit_points = 45;
  ship->course = 100L * course_to(
      (short)(ship->waypoint_x[1] / 10),
      (short)(ship->waypoint_y[1] / 10),
      (short)(ship->waypoint_x[2] / 10),
      (short)(ship->waypoint_y[2] / 10));

  switch (ship->ship_class) {
  case DESTROYER:
    ship->speed = 35;
    ship->armed = SHIP_ARMED;
    ship->hit_points = 45;
    break;
  case PT_BOAT:
    ship->speed = 30;
    ship->armed = SHIP_ARMED;
    ship->hit_points = 37;
    break;
  case TROOP_CARRIER:
    ship->speed = 20;
    ship->armed = SHIP_UNARMED;
    ship->hit_points = 41;
    break;
  case TANKER:
    ship->speed = 20;
    ship->armed = SHIP_UNARMED;
    ship->hit_points = 39;
    break;
  case FREIGHTER:
    ship->speed = 20;
    ship->armed = SHIP_UNARMED;
    ship->hit_points = 43;
    break;
  }
}
