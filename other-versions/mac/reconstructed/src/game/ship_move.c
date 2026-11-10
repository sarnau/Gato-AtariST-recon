/* Surface-ship movement and attack logic from Macintosh CODE1:3882. */

#include "gato.h"

void ship_move(ShipSlot *ship,GameState *game)
{
  Sub *sub;
  Point point;
  Rect waypoint_area;
  short target_x;
  short target_y;
  short island_x;
  short island_y;
  short sub_quadrant_x;
  short sub_quadrant_y;
  long desired_course;
  long turn;
  long step;
  long distance_to_last;
  long distance_to_sub;
  long charge_miss;
  long damage;
  long quadrant;
  long index;

  ship_settings.cruise_speed += 3;
  ship->speed += 8;
  sub = &game->sub;
  target_x = ship->waypoint_x[ship->next_waypoint] / 10;
  target_y = ship->waypoint_y[ship->next_waypoint] / 10;

  if (*copy_protection_clock >= 5026 && copy_protection_failed == true)
    game->sub.mission.ship_count = 0x84;

  step = ((long)(game_status.level + ship_settings.cruise_speed) * 3500L +
          5000L) * delta_ticks / 10000L;
  if (ship->ship_class == SUB_TENDER && ship->next_waypoint == 0)
    step <<= 1;

  SetPt(&point,ship->x / 909 + 18,ship->y / 909);
  if (PtInRgn(point,shoal_region)) {
    quadrant = ship->x10 / 5000 + 1 + (3 - ship->y10 / 5000) * 5;
    for (index = 0; index < 12; ++index) {
      if (chart_picture_ids[index] == quadrant) {
        island_x = (chart_picture_rects[index].left +
                    chart_picture_rects[index].right - 38) * 46;
        island_y = (chart_picture_rects[index].top +
                    chart_picture_rects[index].bottom) * 46;
        desired_course = (course_to(ship->x10,ship->y10,
                                    island_x,island_y) + 180) % 360;
      }
    }
  }
  else if (game_status.detection < 1 || ship->ship_class == SUB_TENDER) {
    desired_course = course_to(ship->x10,ship->y10,target_x,target_y);
  }
  else if (ship_settings.aggressive[ship->ship_class] == 0) {
    if (distance(ship->x10,ship->y10,sub->x10,sub->y10) < 5000) {
      desired_course =
          (course_to(ship->x10,ship->y10,sub->x10,sub->y10) + 180) % 360;
      step = ((long)(game_status.level + ship->speed) * 3500L + 5000L) *
             delta_ticks / 10000L;
    }
    else {
      desired_course = course_to(ship->x10,ship->y10,target_x,target_y);
    }
  }
  else {
    desired_course = course_to(ship->x10,ship->y10,
                               game_status.last_known_x,
                               game_status.last_known_y);
    step = ((long)(game_status.level + ship->speed) * 3500L + 5000L) *
           delta_ticks / 10000L;
    distance_to_last = distance(ship->x10,ship->y10,
                                game_status.last_known_x,
                                game_status.last_known_y);
    if (distance_to_last < (long)game_status.level * 250 + 500 &&
        game_status.attack_cooldown < 1) {
      game_status.attack_cooldown = 60;
      distance_to_sub = distance(sub->x10,sub->y10,ship->x10,ship->y10);

      if (distance_to_last > 100 && sub->depth.value < 3000 &&
          TickCount() % 3 == 0 &&
          distance_to_sub < (long)game_status.level * 250 + 500 &&
          game_status.level > 0) {
        play_sound(snd_gunfire,true);
        damage_subsystem(sub,(DamageSystem)(TickCount() % 12));
      }

      if (distance_to_last < 100 && sub->depth.value > 2500) {
        charge_miss = long_abs((game_status.last_known_depth -
                                sub->depth.value) / 10);
        charge_miss = distance(0,0,distance_to_sub,charge_miss) / 10;
        if (charge_miss < 300) {
          play_sound(snd_depth_charge,true);
          if (charge_miss < 14) {
            invert_gauge_panel();
            damage = long_abs((long)Random() * (14 - charge_miss)) / 32769L;
            invert_gauge_panel();
            damage_subsystem(sub,(DamageSystem)damage);
          }
        }
      }
    }
  }

  turn = (desired_course * 100 - ship->course + 36000) % 36000;
  if (turn != 0) {
    if (turn < 18000)
      ship->course += delta_ticks * 2 * ship_settings.cruise_speed;
    else
      ship->course -= delta_ticks * 2 * ship_settings.cruise_speed;
  }
  ship->course = (ship->course + 36000) % 36000;

  ship->x += (long)isin(ship->course / 100) * step / 10000L;
  ship->y += -(long)isin(ship->course / 100 + 90) * step / 10000L;
  ship->x10 = ship->x / 10;
  ship->y10 = ship->y / 10;

  if (map_mode) {
    if (game_status.level < 3 || ship->ship_class == SUB_TENDER) {
      SetPort(chart_port);
      PenMode(9);
      draw_dot(ship->x / 909 + 18,ship->y / 909);
      PenMode(10);
    }
  }
  else if (game_status.level < 6 || ship->ship_class == SUB_TENDER) {
    SetPort(mini_chart_port);
    sub_quadrant_x = sub->x / 50000;
    sub_quadrant_y = sub->y / 50000;
    PenMode(9);
    draw_dot((ship->x - (long)sub_quadrant_x * 50000) / 455,
             (ship->y - (long)sub_quadrant_y * 50000) / 455);
    PenMode(10);
  }

  SetRect(&waypoint_area,target_x - 200,target_y - 200,
          target_x + 200,target_y + 200);
  SetPt(&point,ship->x10,ship->y10);
  if (PtInRect(point,&waypoint_area)) {
    ++ship->next_waypoint;
    if ((sbyte)ship->next_waypoint > (sbyte)ship->waypoint_count)
      ship->next_waypoint = ship->loop_waypoint;
  }

  resolve_ship_contacts(ship,game);
  ship_settings.cruise_speed -= 3;
  ship->speed -= 8;
}
