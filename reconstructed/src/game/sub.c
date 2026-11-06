/*
 * sub.c - The submarine: speed, motion, turning, depth, oxygen, power, damage, torpedoes and mines
 *
 * Reconstructed from GATO.PRG with Ghidra. Function bodies retain the
 * decompiler's control flow and the project's hand-applied names, types,
 * local names, comments, call fixups, and switch overrides. Functions are
 * in the original's address order. See ../../README.md.
 */

#include "gato.h"

/* Ghidra address 0x00013542: sub_update */
/* Per tick: elapsed ticks x time scale, then motion, turning, depth, oxygen, power, radar,
   torpedoes, mines, gauges and mine collisions */

void sub_update(GameState *gs)

{
  bool in_mine_area;
  int mine;
  Point sub_pt;
  Rect mine_area;
  Sub *sub;
  int now;
  
  sub = &gs->sub;
  now = TickCount();
  g_dt_ticks = now - g_last_tick;
  if (g_dt_ticks < 21) {
    g_dt = g_status.time_scale * g_dt_ticks;
  }
  else {
    g_dt_ticks = 20;
    g_dt = g_status.time_scale * 20;
  }
  g_last_tick = now;
  sub_speed(sub);
  sub_move_position(gs);
  sub_turn(sub);
  sub_depth(sub,gs);
  sub_oxygen(sub);
  sub_power(sub);
  radar_update(gs);
  torpedo_update(&(gs->sub).tube_panel);
  mines_update(&gs->sub,&(gs->sub).mission);
  update_gauges(sub);
  if ((gs->sub).depth.value < 3000) {
    for (mine = 1; mine <= g_condition.mine_slots_used; mine = mine + 1) {
      if ((gs->sub).laid_mines[mine].timer < 1) {
        SetRect(&mine_area,(gs->sub).laid_mines[mine].x10 + -91,(gs->sub).laid_mines[mine].y10 + -91
                ,(gs->sub).laid_mines[mine].x10 + 91,(gs->sub).laid_mines[mine].y10 + 91);
        SetPt(&sub_pt,(gs->sub).x10,(gs->sub).y10);
        in_mine_area = PtInRect(&sub_pt,&mine_area);
        if (in_mine_area) {
          remove_mine(&gs->sub,mine);
          alert("Your sub was destroyed by a mine");
          g_status.sub_afloat = SUB_LOST;
        }
      }
    }
  }
}

/* Ghidra address 0x00013766: sub_speed */
/* Target speed = throttle x 495, less 10% for torpedo doors open at the moving end, 50% on
   electric, 5% for a raised periscope below 14 ft; a shoal quarters it (aground), an island wrecks
   the sub. The speed steps towards the target by dt x Acceleration (up) or dt x (Acceleration + 1)
   (down) and is never clamped, so it swings round it; under Rapid Sub enough to back the sub up at
   throttle 1 (seen in Hatari) */

void sub_speed(Sub *sub)

{
  int door_drag;
  int electric_drag;
  int periscope_drag;
  Terrain terrain;
  int target_speed;
  int *speed_p;
  
  if ((((sub->speed).value < 0) && ((sub->tube_panel).stern_open != DOORS_CLOSED)) ||
     ((0 < (sub->speed).value && ((sub->tube_panel).bow_open != DOORS_CLOSED)))) {
    door_drag = 10;
  }
  else {
    door_drag = 0;
  }
  if ((sub->power).mode == PROP_ELECTRIC) {
    electric_drag = 50;
  }
  else {
    electric_drag = 0;
  }
  if (((sub->periscope).up == PERISCOPE_DOWN) || ((sub->depth).value < 1401)) {
    periscope_drag = 0;
  }
  else {
    periscope_drag = 5;
  }
  target_speed = 0;
  if (((0 < (sub->fuel).value) && ((sub->power).mode == PROP_DIESEL)) ||
     ((0 < (sub->battery).value && ((sub->power).mode == PROP_ELECTRIC)))) {
    target_speed = ((sub->throttle).setting * 495 *
                   (((100 - door_drag) - electric_drag) - periscope_drag)) / 100;
  }
  g_status.aground = false;
  terrain = island_at(sub->x / 727 + 22,sub->y / 1590);
  if ((terrain == TERRAIN_SHOAL) || (terrain == TERRAIN_LAND)) {
    target_speed = target_speed / 4;
    g_status.aground = true;
  }
  if (terrain == TERRAIN_LAND) {
    g_status.sub_afloat = SUB_LOST;
  }
  if ((sub->speed).value < target_speed) {
    speed_p = &(sub->speed).value;
    *speed_p = g_dt * (char)g_sub_settings.acceleration + *speed_p;
  }
  if (target_speed < (sub->speed).value) {
    speed_p = &(sub->speed).value;
    *speed_p = *speed_p - g_dt * ((char)g_sub_settings.acceleration + 1);
  }
}

/* Ghidra address 0x00013904: sub_move_position */
/* Advance X/Y along the heading */

void sub_move_position(GameState *gs)

{
  short sine;
  int dx;
  int dy;
  int old_x;
  int old_y;
  int step;
  
  vswr_mode(vdi_handle,MD_REPLACE);
  set_line_color(COLOR_WHITE);
  step = ((gs->sub).speed.value * 35 * g_dt) / 10000;
  old_x = (gs->sub).x;
  old_y = (gs->sub).y;
  sine = isin((gs->sub).heading.value / 100);
  dx = (sine * step) / 10000;
  sine = isin((gs->sub).heading.value / 100 + 90);
  dy = -(sine * step) / 10000;
  step = (gs->sub).x + dx;
  if (step < 1) {
    return;
  }
  if (249999 < step) {
    return;
  }
  if ((gs->sub).y + dy < 1) {
    return;
  }
  if (199999 < (gs->sub).y + dy) {
    return;
  }
  (gs->sub).x = (gs->sub).x + dx;
  (gs->sub).y = (gs->sub).y + dy;
  (gs->sub).x10 = ((gs->sub).x / 10);
  (gs->sub).y10 = ((gs->sub).y / 10);
  if (g_map_mode != MAIN_SCREEN) {
    SetPort(port_map);
    draw_dot((gs->sub).x / 727 + 22,(gs->sub).y / 1590);
    return;
  }
  SetPort(port_minichart);
  if ((old_x / 50000 != (gs->sub).x / 50000) || (old_y / 50000 != (gs->sub).y / 50000)) {
    redraw_port(port_minichart,gs);
  }
  draw_dot(((gs->sub).x % 50000) / 368,((gs->sub).y % 50000) / 794);
}

/* Ghidra address 0x00013b72: sub_turn */
/* Heading += (Turn Rate x 10 + 5) x rudder x speed x dt */

void sub_turn(Sub *sub)

{
  int new_heading;
  
  new_heading = (sub->heading).value +
                (((char)g_sub_settings.turn_rate * 10 + 5) * (sub->helm).rudder *
                 (sub->speed).value * g_dt) / 10000;
  (sub->heading).value = new_heading;
  (sub->heading).value = (new_heading + 36000) % 36000;
}

/* Ghidra address 0x00013be2: sub_oxygen */
/* Use oxygen below depth 2100 (21 ft), setting x dt; refill above it by (setting + 6) x dt. The
   crew dies only when a step goes below 0, so oxygen that lands on exactly 0 lasts for ever (seen
   in Hatari) */

void sub_oxygen(Sub *sub)

{
  int oxygen_left;
  
  if ((2100 < (sub->depth).value) && (0 < (sub->oxygen).value)) {
    oxygen_left = (sub->oxygen).value - (char)g_sub_settings.oxygen * g_dt;
    (sub->oxygen).value = oxygen_left;
    if (oxygen_left < 0) {
      g_status.sub_afloat = SUB_LOST;
      alert("You expired due to the lack of oxygen");
    }
  }
  if (((sub->depth).value < 2101) && ((sub->oxygen).value < 100001)) {
    (sub->oxygen).value = ((char)g_sub_settings.oxygen + 6) * g_dt + (sub->oxygen).value;
  }
}

/* Ghidra address 0x00013dc6: sub_power */
/* Drain battery (electric) or fuel (diesels), fuel leak; power goes off when empty */

void sub_power(Sub *sub)

{
  Propulsion PVar1;
  int notches;
  int load;
  int battery;
  int throttle;
  int diesel_load;
  int fuel;
  int charge_rate;
  int charged;
  
  if ((g_status.damaged_systems[SYS_FUEL_TANK] == SYSTEM_DAMAGED) && (0 < (sub->fuel).value)) {
    (sub->fuel).value = (sub->fuel).value - (char)g_sub_settings.fuel * g_dt;
  }
  PVar1 = (sub->power).mode;
  if (PVar1 == PROP_ELECTRIC) {
    if ((g_status.damaged_systems[SYS_BATTERY] == SYSTEM_INTACT) && (0 < (sub->battery).value)) {
      notches = (sub->throttle).setting + 1;
      if (notches < 0) {
        load = -notches;
      }
      else {
        load = (sub->throttle).setting + 1;
      }
      battery = (sub->battery).value - ((char)g_sub_settings.battery + 3) * g_dt * load;
      (sub->battery).value = battery;
      if (battery < 1) {
        (sub->power).mode = PROP_OFF;
        draw_power_buttons(&sub->power);
      }
    }
  }
  else if ((PVar1 == PROP_DIESEL) && (0 < (sub->fuel).value)) {
    throttle = (sub->throttle).setting;
    if (throttle < 0) {
      diesel_load = -throttle;
    }
    else {
      diesel_load = (sub->throttle).setting;
    }
    fuel = (sub->fuel).value - (((char)g_sub_settings.fuel + diesel_load + -1) * g_dt) / 2;
    (sub->fuel).value = fuel;
    if (fuel < 1) {
      (sub->power).mode = PROP_OFF;
      draw_power_buttons(&sub->power);
    }
    else if ((g_status.damaged_systems[SYS_BATTERY] == SYSTEM_INTACT) && ((sub->battery).value < 1000000)) {
      if ((char)g_sub_settings.battery < 0) {
        charge_rate = -(char)g_sub_settings.battery;
      }
      else {
        charge_rate = (char)g_sub_settings.battery;
      }
      charged = (sub->battery).value + (charge_rate + 1) * 20 * g_dt;
      (sub->battery).value = charged;
      if (998999 < charged) {
        (sub->power_flash).kind = FLASH_OFF;
        flash_button(&sub->power_flash);
      }
    }
  }
}

/* Ghidra address 0x00013f80: sub_depth */
/* Dive/surface and the pressure-strain damage below 300 ft */

void sub_depth(Sub *sub,GameState *gs)

{
  static byte snd_pressure[14] = {255,0,0,0,0,0,0,56,16,0,0,0,3,4}; /* 0002a018; YM2149 register image for play_sound(). */
  int v;
  int *depth_p;
  
  if (g_status.aground && ((sub->helm).dive_planes == PLANES_DOWN)) {
    (sub->helm).dive_planes = PLANES_CENTRE;
    draw_helm_buttons(&sub->helm);
  }
  v = (sub->helm).dive_planes;
  depth_p = &(sub->depth).value;
  *depth_p = v * g_dt * ((char)g_sub_settings.dive_rate + 1) + *depth_p;
  if (v != 0) {
    if (v == -1) {
      if ((sub->depth).value < 0) {
        (sub->depth).value = 0;
        (sub->helm).dive_planes = PLANES_CENTRE;
        draw_helm_buttons(&sub->helm);
      }
      g_status.horizon_y = 50 - (((sub->depth).value + -4500) * 50) / 500;
      if (50 < g_status.horizon_y) {
        g_status.horizon_y = 50;
      }
      if ((sub->depth).value < 4500) {
        g_status.horizon_y = 50;
      }
      v = (sub->depth).value;
      if (((4500 < v) && (v < 5000)) && (g_map_mode == MAIN_SCREEN)) {
        draw_view_background(gs);
      }
      if ((g_status.rapid_sub != RAPID_SUB_OFF) && (g_map_mode == MAIN_SCREEN)) {
        draw_view_background(gs);
      }
    }
    else if (v == 1) {
      if (((1500 < (sub->depth).value) && (g_map_mode == MAIN_SCREEN)) &&
         (g_periscope_mode == VIEW_BRIDGE)) {
        g_periscope_mode = VIEW_PERISCOPE;
        draw_view_background(gs);
      }
      if (((char)g_sub_settings.diesel_depth * 1000 < (sub->depth).value) &&
         ((sub->power).mode == PROP_DIESEL)) {
        (sub->power).mode = PROP_OFF;
        draw_power_buttons(&sub->power);
        (sub->power_flash).kind = FLASH_OFF;
        flash_button(&sub->power_flash);
      }
      g_status.horizon_y = 50 - (((sub->depth).value + -4500) * 50) / 500;
      if (50 < g_status.horizon_y) {
        g_status.horizon_y = 50;
      }
      if (5000 < (sub->depth).value) {
        g_status.horizon_y = 0;
      }
      v = (sub->depth).value;
      if (((4500 < v) && (v < 5000)) && (g_map_mode == MAIN_SCREEN)) {
        draw_view_background(gs);
      }
      if ((g_status.rapid_sub != RAPID_SUB_OFF) && (g_map_mode == MAIN_SCREEN)) {
        draw_view_background(gs);
      }
    }
  }
  if ((sub->depth).value < 30001) {
    g_condition.pressure_strain = 0;
  }
  else if (g_condition.pressure_strain < (char)g_sub_settings.hull_strength * 180) {
    g_condition.pressure_strain = g_dt + g_condition.pressure_strain;
  }
  else {
    play_sound((char *)snd_pressure);
    v = xbios(Random);
    damage_subsystem(sub,v % DAMAGE_SYSTEM_COUNT);
    g_condition.pressure_strain = 0;
  }
}

/* Ghidra address 0x00014264: torpedo_update */
/* Move torpedoes in flight and count down mine timers */

void torpedo_update(TubePanel *tp)

{
  int step;
  short sine;
  int tube;
  TubeSlot *slot;
  
  for (tube = 1; tube < 11; tube = tube + 1) {
    if (0 < tp->tubes[tube].run_time) {
      slot = tp->tubes + tube;
      slot->run_time = slot->run_time - g_dt;
      if (slot->is_mine == LOAD_TORPEDO) {
        step = g_dt * 14;
        sine = isin(slot->heading / 100);
        slot->x = (sine * step) / 10000 + slot->x;
        sine = isin(slot->heading / 100 + 90);
        slot->y = slot->y + -(sine * step) / 10000;
        slot->x10 = (slot->x / 10);
        slot->y10 = (slot->y / 10);
      }
      if (slot->run_time < 1) {
        slot->active = TUBE_IDLE;
        slot->is_mine = LOAD_TORPEDO;
        SetPort(port_panel);
        draw_tube_button(tp,tube);
      }
    }
  }
}

/* Ghidra address 0x00014396: mines_update */
/* Mine fuses (count down by g_ship_dt) and the Mine mission count: each mine that goes live in the
   target quadrant adds one; at the required number, 'Mines laid successfully' */

void mines_update(Sub *sub,MissionHeader *mission)

{
  int mine;
  
  for (mine = 1; mine <= g_condition.mine_slots_used; mine = mine + 1) {
    if (sub->laid_mines[mine].timer < 1) {
      if (((mission->category == MISSION_MINE) && (sub->laid_mines[mine].timer != -32000)) &&
         (g_progress.task_done == TASK_IN_PROGRESS)) {
        sub->laid_mines[mine].timer = -32000;
        if (((sub->laid_mines[mine].x10 / 5000 + 1 + (3 - sub->laid_mines[mine].y10 / 5000) * 5 ==
              (char)mission->target_quadrant) &&
            (g_progress.mission_count = g_progress.mission_count + 1,
            g_progress.mission_count == (char)mission->required)) &&
           (((char)mission->hours < 15 ||
            (g_progress.mission_clock < (char)mission->hours * 3600)))) {
          g_progress.task_done = TASK_DONE;
          alert("Mines laid successfully");
          alert("Return to allied area.");
        }
      }
      if (((char)g_status.level < 3) && (g_map_mode != MAIN_SCREEN)) {
        vswr_mode(vdi_handle,MD_XOR);
        SetPort(port_map);
        draw_dot(sub->laid_mines[mine].x10 / 72 + 22,sub->laid_mines[mine].y10 / 159);
      }
    }
    else if (sub->laid_mines[mine].timer != -32000) {
      sub->laid_mines[mine].timer = sub->laid_mines[mine].timer - g_ship_dt;
    }
  }
}

/* Ghidra address 0x0001465a: launch_torpedo */
/* Fire tube n: copy sub position and heading (+180 for tubes 7-10), run_time = torpedo speed
   setting * 1350, one less torpedo */

void launch_torpedo(Sub *sub,int tube)

{
  static byte snd_torpedo_launch[14] = {0,0,0,0,0,0,31,7,16,16,16,0,20,15}; /* 00029fe0; YM2149 register image for play_sound(). */
  TubeSlot *slot;
  int *torpedoes_p;
  
  play_sound((char *)snd_torpedo_launch);
  slot = (sub->tube_panel).tubes + (char)tube;
  slot->active = TUBE_FIRED;
  vswr_mode(vdi_handle,MD_REPLACE);
  vsf_interior(vdi_handle,FIS_SOLID);
  set_fill_color(COLOR_BLUE);
  FillRect(tube_rects + (char)tube,qd->black);
  slot->x = sub->x;
  slot->y = sub->y;
  slot->x10 = sub->x10;
  slot->y10 = sub->y10;
  if ((char)tube < 7) {
    slot->heading = (sub->heading).value;
  }
  else {
    slot->heading = ((sub->heading).value + 18000) % 36000;
  }
  slot->run_time = (char)g_sub_settings.torpedo_speed * 1350;
  torpedoes_p = &(sub->tube_panel).torpedoes;
  *torpedoes_p = *torpedoes_p + -1;
  draw_torpedo_count(&sub->tube_panel);
}

/* Ghidra address 0x00015946: damage_subsystem */
/* Mark system (n mod 14) damaged once; hull damage += n+1; above 50 the sub is lost */

void damage_subsystem(Sub *sub,int n)

{
  DamageSystem sys;
  Rect view_rect;
  
  sys = n % DAMAGE_SYSTEM_COUNT;
  if (g_status.damaged_systems[sys] == SYSTEM_INTACT) {
    g_status.damaged_systems[sys] = SYSTEM_DAMAGED;
    g_condition.hull_damage = g_condition.hull_damage + sys + SYS_CONTROL_ROOM;
    if (50 < g_condition.hull_damage) {
      g_status.sub_afloat = SUB_LOST;
    }
    switch(sys) {
    case SYS_PERISCOPE:
      (sub->periscope).up = PERISCOPE_DOWN;
      if (g_periscope_mode != VIEW_BRIDGE) {
        SetPort(port_view);
        SetRect(&view_rect,0,0,639,64);
        vswr_mode(vdi_handle,MD_REPLACE);
        vsf_interior(vdi_handle,FIS_PATTERN);
        vsf_style(vdi_handle,PAT_SHADE_4);
        set_fill_color(COLOR_BLUE);
        FillRect(&view_rect,qd->gray);
        draw_periscope_mask_upper_left();
        draw_periscope_mask_lower_left();
        draw_periscope_mask_upper_right();
        draw_periscope_mask_lower_right();
      }
      break;
    case SYS_CONTROL_ROOM:
      break;
    case SYS_RADAR:
      break;
    case SYS_SPEED_GAUGE:
      break;
    case SYS_DEPTH_GAUGE:
      break;
    case SYS_HEADING_GAUGE:
      break;
    case SYS_AFT_TORPEDO:
      (sub->tube_panel).stern_open = DOORS_CLOSED;
      break;
    case SYS_FORWARD_TORPEDO:
      (sub->tube_panel).bow_open = DOORS_CLOSED;
      break;
    case SYS_RADIO:
      DisableItem(menu_special,3);
      break;
    case SYS_FUEL_TANK:
      break;
    case SYS_BATTERY:
      if ((sub->power).mode == PROP_ELECTRIC) {
        (sub->power).mode = PROP_OFF;
        draw_power_buttons(&sub->power);
      }
      break;
    case SYS_ENGINE_ROOM:
      if ((sub->power).mode == PROP_DIESEL) {
        (sub->power).mode = PROP_OFF;
        draw_power_buttons(&sub->power);
      }
    }
    draw_damage_panel(sub,sys);
  }
}

/* Ghidra address 0x000171fa: remove_mine */
/* Remove mine n from the laid-mine list */

void remove_mine(Sub *sub,int n)

{
  for (; n < g_condition.mine_slots_used; n = n + 1) {
    sub->laid_mines[n].x10 = sub->laid_mines[n + 1].x10;
    sub->laid_mines[n].y10 = sub->laid_mines[n + 1].y10;
    sub->laid_mines[n].timer = sub->laid_mines[n + 1].timer;
  }
  sub->next_mine_slot = g_condition.mine_slots_used;
  g_condition.mine_slots_used = g_condition.mine_slots_used + -1;
}

/* Ghidra address 0x00017eae: lay_mine */

void lay_mine(TubeSlot *tube,Sub *sub,int x10,int y10,int tube_no)

{
  short slot;
  byte next_slot;
  
  tube->run_time = 3000;
  tube->active = TUBE_FIRED;
  next_slot = sub->next_mine_slot + 1;
  sub->next_mine_slot = next_slot;
  if (next_slot == 11) {
    sub->next_mine_slot = 1;
  }
  if (g_condition.mine_slots_used < (char)sub->next_mine_slot) {
    g_condition.mine_slots_used = (char)sub->next_mine_slot;
  }
  slot = (char)sub->next_mine_slot;
  sub->laid_mines[slot].timer = 7200;
  sub->laid_mines[slot].x10 = (short)(x10);
  sub->laid_mines[slot].y10 = (short)(y10);
  SetPort(port_panel);
  vswr_mode(vdi_handle,MD_REPLACE);
  vsf_interior(vdi_handle,FIS_SOLID);
  set_fill_color(COLOR_BLUE);
  FillRect(tube_rects + tube_no,qd->black);
  if (g_map_mode != MAIN_SCREEN) {
    SetPort(port_mine_control);
    InvertRect(mine_rects + tube_no);
  }
}
