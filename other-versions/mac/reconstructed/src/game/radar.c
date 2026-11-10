/* Radar sweep update recovered from Macintosh CODE1. */

#include "gato.h"

void radar_update(GameState *game)
{
  Sub *sub;
  long ship;

  radar_tick = TickCount();
  radar_delta_ticks = radar_tick - last_radar_tick;
  if (radar_delta_ticks > 20)
    radar_delta_ticks = 20;
  last_radar_tick = radar_tick;

  if (game_status.damaged_systems[SYS_RADAR] != SYSTEM_INTACT)
    return;

  SetPort(gauge_text_port);
  sub = &game->sub;
  if (sub->depth.value > 4600 && sub->radar_on == RADAR_ON) {
    radar_draw_scope(game);
    sub->radar_on = RADAR_OFF;
  }
  if (sub->depth.value < 4600 && sub->radar_on == RADAR_OFF) {
    sub->radar_on = RADAR_ON;
    radar_draw_scope(game);
  }
  if (sub->radar_on == RADAR_ON) {
    sub->radar_angle = (sub->radar_angle + radar_delta_ticks) % 360;
    if (sub->radar_angle != sub->radar_drawn_angle) {
      draw_needle(53,55,39,sub->radar_angle);
      draw_needle(53,55,39,sub->radar_drawn_angle);
      for (ship = 0; ship <= (sbyte)sub->mission.ship_count; ++ship) {
        if (sub->ships[ship].hit_points > 0)
          update_ship_radar_echo(&sub->ships[ship],sub);
      }
      sub->radar_drawn_angle = sub->radar_angle;
    }
  }
}
