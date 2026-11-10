/* Gauge update dispatch recovered from Macintosh CODE1:2B3A. */

#include "gato.h"

void update_gauges(Sub *sub)
{
  if (game_status.damaged_systems[SYS_DEPTH_GAUGE] == SYSTEM_INTACT) {
    draw_dial_needle(&sub->depth);
    draw_dial_value(&sub->depth);
  }
  if (game_status.damaged_systems[SYS_SPEED_GAUGE] == SYSTEM_INTACT) {
    draw_dial_needle(&sub->speed);
    draw_dial_value(&sub->speed);
  }
  if (game_status.damaged_systems[SYS_HEADING_GAUGE] == SYSTEM_INTACT) {
    draw_dial_needle(&sub->heading);
    draw_dial_value(&sub->heading);
  }
  update_level_readout(&sub->battery);
  update_level_readout(&sub->fuel);
  draw_oxygen_gauge(&sub->oxygen);
}
