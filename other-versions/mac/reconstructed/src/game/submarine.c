/* Submarine simulation recovered from Macintosh CODE1. */

#include "../gato.h"

/* CODE1:0AB4. */
void sub_speed(Sub *sub)
{
  long door_drag;
  long electric_drag;
  long periscope_drag;
  long target_speed;
  Point point;

  if ((sub->speed.value < 0 && sub->tube_panel.bow_open == DOORS_OPEN) ||
      (sub->speed.value > 0 && sub->tube_panel.stern_open == DOORS_OPEN)) {
    door_drag = 10;
  }
  else {
    door_drag = 0;
  }
  electric_drag = sub->power.mode == PROP_ELECTRIC ? 50 : 0;
  periscope_drag = sub->periscope.up != PERISCOPE_DOWN &&
                   sub->depth.value > 1400 ? 5 : 0;

  target_speed = 0;
  if ((sub->fuel.value > 0 && sub->power.mode == PROP_DIESEL) ||
      (sub->battery.value > 0 && sub->power.mode == PROP_ELECTRIC)) {
    target_speed = (long)sub->throttle.setting * 495 *
                   (100 - door_drag - electric_drag - periscope_drag) / 100;
  }

  SetPt(&point,(short)(sub->x / 909 + 18),(short)(sub->y / 909));
  game_status.aground = false;
  if (PtInRgn(point,shoal_region)) {
    target_speed >>= 2;
    game_status.aground = true;
    if (PtInRgn(point,land_region)) {
      game_status.sub_afloat = SUB_LOST;
    }
  }

  if (sub->speed.value < target_speed) {
    sub->speed.value += delta_ticks * sub_settings.acceleration;
  }
  if (sub->speed.value > target_speed) {
    sub->speed.value -= delta_ticks * (sub_settings.acceleration + 1);
  }
}

/* CODE1:0CAE. */
void sub_move_position(GameState *game)
{
  Sub *sub;
  long old_x;
  long old_y;
  long step;
  long dx;
  long dy;

  sub = &game->sub;
  step = 35 * sub->speed.value * delta_ticks / 10000;
  old_x = sub->x;
  old_y = sub->y;
  dx = (long)isin((short)(sub->heading.value / 100)) * step / 10000;
  dy = -(long)isin((short)(sub->heading.value / 100 + 90)) * step / 10000;
  if (sub->x + dx <= 0 || sub->x + dx >= 250000 ||
      sub->y + dy <= 0 || sub->y + dy >= 200000) {
    return;
  }

  sub->x += dx;
  sub->y += dy;
  sub->x10 = (short)(sub->x / 10);
  sub->y10 = (short)(sub->y / 10);

  if (map_mode) {
    SetPort(chart_port);
    PenMode(9);
    draw_dot((short)(sub->x / 909 + 18),(short)(sub->y / 909));
    PenMode(10);
  }
  else {
    SetPort(mini_chart_port);
    if (old_x / 50000 != sub->x / 50000 ||
        old_y / 50000 != sub->y / 50000) {
      redraw_port(mini_chart_port,game);
    }
    PenMode(9);
    draw_dot((short)((sub->x % 50000) / 455),
             (short)((sub->y % 50000) / 455));
    PenMode(10);
  }
}

/* CODE1:0F5C. */
void sub_turn(Sub *sub)
{
  long change;

  change = ((long)sub_settings.turn_rate * 10 + 5) *
           sub->helm.rudder * sub->speed.value * delta_ticks / 10000;
  sub->heading.value = (sub->heading.value + change + 36000) % 36000;
}

/* CODE1:132C.  The Mac version intentionally leaves a slightly negative
 * depth untouched when the planes return to centre. */
void sub_depth(Sub *sub)
{
  long depth_change;
  long random_value;

  if (game_status.aground == true &&
      sub->helm.dive_planes == PLANES_DOWN) {
    draw_helm_buttons(&sub->helm);
  }

  depth_change = delta_ticks * sub->helm.dive_planes *
                 (sub_settings.dive_rate + 1);
  sub->depth.value += depth_change;

  switch (sub->helm.dive_planes) {
  case PLANES_DOWN:
    if (sub->depth.value > 1500 && !map_mode && !periscope_mode) {
      SelectWindow(view_window);
      periscope_mode = true;
    }
    if ((long)sub_settings.diesel_depth * 1000 < sub->depth.value &&
        sub->power.mode == PROP_DIESEL) {
      sub->power.mode = PROP_OFF;
      draw_power_buttons(&sub->power);
      sub->power_flash.kind = FLASH_OFF;
      flash_button(&sub->power_flash);
    }
    game_status.horizon_y =
        69 - (sub->depth.value - 4500) * 69 / 500;
    if (game_status.horizon_y > 69)
      game_status.horizon_y = 69;
    if (sub->depth.value > 5000)
      game_status.horizon_y = 0;
    break;

  case PLANES_UP:
    if (sub->depth.value < 0) {
      sub->helm.dive_planes = PLANES_CENTRE;
      draw_helm_buttons(&sub->helm);
    }
    game_status.horizon_y =
        69 - (sub->depth.value - 4500) * 69 / 500;
    if (game_status.horizon_y > 69)
      game_status.horizon_y = 69;
    if (sub->depth.value < 4500)
      game_status.horizon_y = 69;
    break;

  case PLANES_CENTRE:
    break;
  }

  if (sub->depth.value <= 30000) {
    sub_condition.pressure_strain = 0;
  }
  else if (sub_condition.pressure_strain <
           (long)sub_settings.hull_strength * 180) {
    sub_condition.pressure_strain += delta_ticks;
  }
  else {
    random_value = (long)Random() * 14;
    damage_subsystem(sub,(DamageSystem)(long_abs(random_value) / 32769));
    sub_condition.pressure_strain = 0;
  }
}

/* CODE1:0FD0. */
void sub_oxygen(Sub *sub)
{
  if (sub->depth.value > 2100 && sub->oxygen.value > 0) {
    sub->oxygen.value -= (long)sub_settings.oxygen * delta_ticks;
    if (sub->oxygen.value < 0) {
      game_status.sub_afloat = SUB_LOST;
      alert("Sorry, you and your crew have expired due to the lack of oxygen!");
    }
  }
  if (sub->depth.value < 2101 && sub->oxygen.value < 100001) {
    sub->oxygen.value += ((long)sub_settings.oxygen + 6) * delta_ticks;
  }
}

/* CODE1:116E. */
void sub_power(Sub *sub)
{
  long load;

  if (game_status.damaged_systems[SYS_FUEL_TANK] == SYSTEM_DAMAGED &&
      sub->fuel.value > 0) {
    sub->fuel.value -= (long)sub_settings.fuel * delta_ticks;
  }

  if (sub->power.mode == PROP_ELECTRIC) {
    if (game_status.damaged_systems[SYS_BATTERY] == SYSTEM_INTACT &&
        sub->battery.value > 0) {
      load = long_abs((long)sub->throttle.setting + 1);
      sub->battery.value -= ((long)sub_settings.battery + 3) *
                            delta_ticks * load;
      if (sub->battery.value < 1) {
        sub->power.mode = PROP_OFF;
        draw_power_buttons(&sub->power);
      }
    }
  }
  else if (sub->power.mode == PROP_DIESEL && sub->fuel.value > 0) {
    load = long_abs((long)sub->throttle.setting);
    sub->fuel.value -= ((long)sub_settings.fuel + load - 1) *
                       delta_ticks / 2;
    if (sub->fuel.value < 1) {
      sub->power.mode = PROP_OFF;
      draw_power_buttons(&sub->power);
    }
    else if (game_status.damaged_systems[SYS_BATTERY] == SYSTEM_INTACT &&
             sub->battery.value < 1000000) {
      sub->battery.value += ((long)sub_settings.battery + 1) *
                            20 * delta_ticks;
      if (sub->battery.value > 998999) {
        sub->power_flash.kind = FLASH_OFF;
        flash_button(&sub->power_flash);
      }
    }
  }
}
