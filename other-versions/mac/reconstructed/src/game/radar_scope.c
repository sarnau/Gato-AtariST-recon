/* Radar scope and ship echoes recovered from Macintosh CODE1. */

#include "gato.h"

void radar_draw_scope(GameState *game)
{
  Sub *sub;
  long ship;

  sub = &game->sub;
  if (sub->radar_on == RADAR_ON &&
      game_status.damaged_systems[SYS_RADAR] == SYSTEM_INTACT) {
    draw_needle(53,55,39,sub->radar_drawn_angle);
    for (ship = 0; ship <= (sbyte)sub->mission.ship_count; ++ship) {
      if (sub->ships[ship].echo_timer > 0 &&
          sub->ships[ship].hit_points > 0)
        draw_dot(sub->ships[ship].echo_x,sub->ships[ship].echo_y);
    }
  }
  if (game_status.damaged_systems[SYS_DEPTH_GAUGE] == SYSTEM_INTACT)
    draw_dial_digits(&sub->depth);
  if (game_status.damaged_systems[SYS_SPEED_GAUGE] == SYSTEM_INTACT)
    draw_dial_digits(&sub->speed);
  if (game_status.damaged_systems[SYS_HEADING_GAUGE] == SYSTEM_INTACT)
    draw_dial_digits(&sub->heading);
}

void update_ship_radar_echo(ShipSlot *ship,Sub *sub)
{
  long range;
  short bearing;
  short echo_angle;
  short previous_angle;

  if (ship->echo_timer > 0) {
    ship->echo_timer -= radar_delta_ticks;
    if (ship->echo_timer < 1)
      draw_dot(ship->echo_x,ship->echo_y);
  }

  range = distance(sub->x10,sub->y10,ship->x10,ship->y10);
  if (range >= 3500)
    return;

  bearing = course_to(sub->x10,sub->y10,ship->x10,ship->y10);
  bearing = (bearing - sub->heading.value / 100 + 360) % 360;
  if (sub->radar_angle < sub->radar_drawn_angle)
    previous_angle = sub->radar_drawn_angle - 360;
  else
    previous_angle = sub->radar_drawn_angle;
  echo_angle = (bearing + 270) % 360;

  if (previous_angle < echo_angle && echo_angle <= sub->radar_angle &&
      ship->echo_timer < 1) {
    ship->echo_x = isin(echo_angle + 90) * range / 900000 + 53;
    ship->echo_y = -isin(echo_angle + 180) * range / 900000 + 55;
    ship->echo_timer = 110;
    draw_dot(ship->echo_x,ship->echo_y);
    play_sound(snd_radar_echo,true);
  }
}
