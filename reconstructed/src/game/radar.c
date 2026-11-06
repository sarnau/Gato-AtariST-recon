/*
 * radar.c - The radar scope and its echoes
 *
 * Reconstructed from GATO.PRG with Ghidra. Function bodies retain the
 * decompiler's control flow and the project's hand-applied names, types,
 * local names, comments, call fixups, and switch overrides. Functions are
 * in the original's address order. See ../../README.md.
 */

#include "gato.h"

/* Ghidra address 0x00014eb4: radar_update */
/* Radar works above 46 ft and while system 2 is intact; sweep and echoes */

void radar_update(GameState *gs)

{
  static int radar_tick; /* 0002cca6 */
  static int radar_last_tick; /* 0002ccaa */
  int i;
  int *sweep_p;
  
  sweep_p = &(gs->sub).radar_angle;
  SetPort(port_instruments);
  radar_tick = TickCount();
  g_dt_ticks = radar_tick - radar_last_tick;
  if (20 < g_dt_ticks) {
    g_dt_ticks = 20;
  }
  radar_last_tick = radar_tick;
  if (g_status.damaged_systems[SYS_RADAR] == SYSTEM_INTACT) {
    if ((4600 < (gs->sub).depth.value) && ((gs->sub).radar_on != RADAR_OFF)) {
      radar_draw_scope(gs);
      (gs->sub).radar_on = RADAR_OFF;
    }
    if (((gs->sub).depth.value < 4600) && ((gs->sub).radar_on == RADAR_OFF)) {
      (gs->sub).radar_on = RADAR_ON;
      radar_draw_scope(gs);
    }
    if ((gs->sub).radar_on != RADAR_OFF) {
      i = *sweep_p + g_dt_ticks;
      *sweep_p = i;
      i = i % 360;
      *sweep_p = i;
      if (i != (gs->sub).radar_drawn_angle) {
        vswr_mode(vdi_handle,MD_XOR);
        draw_needle(60,32,23,*sweep_p);
        draw_needle(60,32,23,(gs->sub).radar_drawn_angle);
        for (i = 0; i <= (char)(gs->sub).mission.ship_count; i = i + 1) {
          if (0 < (gs->sub).ships[i].hit_points) {
            update_ship_radar_echo((gs->sub).ships + i,&gs->sub);
          }
        }
        (gs->sub).radar_drawn_angle = *sweep_p;
      }
    }
  }
}

/* Ghidra address 0x0001504a: radar_draw_scope */

void radar_draw_scope(GameState *gs)

{
  int i;
  
  if (((gs->sub).radar_on != RADAR_OFF) && (g_status.damaged_systems[SYS_RADAR] == SYSTEM_INTACT)) {
    vswr_mode(vdi_handle,MD_XOR);
    draw_needle(60,32,23,(gs->sub).radar_drawn_angle);
    for (i = 0; i <= (char)(gs->sub).mission.ship_count; i = i + 1) {
      if ((0 < (gs->sub).ships[i].echo_timer) && (0 < (gs->sub).ships[i].hit_points)) {
        draw_dot((gs->sub).ships[i].echo_x,(gs->sub).ships[i].echo_y);
      }
    }
  }
}

/* Ghidra address 0x00015128: update_ship_radar_echo */
/* Update one ship's timed radar echo and ping it when the sweep crosses its bearing */

void update_ship_radar_echo(ShipSlot *ship,Sub *sub)

{
  static byte snd_radar_ping[14] = {255,0,0,0,0,0,0,56,16,0,0,0,3,0}; /* 00029fc4; YM2149 register image for play_sound(). */
  short tmp;
  int dist;
  short sine;
  short angle;
  
  if ((0 < ship->echo_timer) &&
     (tmp = ship->echo_timer - (short)g_dt_ticks, ship->echo_timer = tmp, tmp < 1)) {
    draw_dot(ship->echo_x,ship->echo_y);
  }
  dist = distance(sub->x10,sub->y10,ship->x10,ship->y10);
  if (dist < 3500) {
    tmp = course_to(sub->x10,sub->y10,ship->x10,ship->y10);
    if (sub->radar_angle < sub->radar_drawn_angle) {
      angle = (short)sub->radar_drawn_angle + -360;
    }
    else {
      angle = sub->radar_drawn_angle;
    }
    tmp = (short)((short)(((tmp - (sub->heading).value / 100) + 360) % 360) + 270) % 360;
    if (((tmp <= sub->radar_angle) && (angle < tmp)) && (ship->echo_timer < 1)) {
      sine = isin(tmp + 90);
      ship->echo_x = (sine * dist) / 735937 + 60;
      tmp = isin(tmp + 180);
      ship->echo_y = (-tmp * dist) / 1471875 + 32;
      ship->echo_timer = 110;
      draw_dot(ship->echo_x,ship->echo_y);
      play_sound((char *)snd_radar_ping);
    }
  }
}

/* Ghidra address 0x0001590e: draw_dot */
void draw_dot(int h,int v)

{
  MoveTo(h,v);
  LineTo(h,v);
}
