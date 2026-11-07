/* GAME.C - the game files of src/, in the original's address order (prepare_lc304.py) */

#include <GATO.H>

/* Ghidra address 0x00013166: main */
void main(argc,argv)
int argc;
char **argv;

{
  static Rect screen_rect = {0,0,199,639}; /* 00029f70 */
  static MFDB pic_title; /* 0002cdf8 */
  int old_mixer;
  void *tmp;
  int rez;
  int rez2;
  int i;
  short palette [16];
  GameState gamestate;
  
  init_toolbox();
  old_mixer = xbios(Giaccess,level_choice,7);
  psg_mixer = old_mixer;
  tmp = (void *)gemdos(Super,(void *)0x0);
  conterm = 0;
  gemdos(Super,tmp);
  load_resource_file("gatorsc.rsc");
  phys_screen = (void *)xbios(Physbase);
  InitCursor();
  rez = xbios(Getrez);
  if (rez != 0) {
    rez2 = xbios(Getrez);
    if (rez2 != 2) goto medium_rez_ok;
  }
  form_alert(1,"[3][Gato requires Medium Rez][OK]");
  exit(0);
medium_rez_ok:
  save_palette();
  HideCursor();
  init_ship_avoidance_island_rects();
  for (i = 0; i < 16; i = i + 1) {
    xbios(Setcolor,i,0);
  }
  toggle_shifter_rez();
  load_neo_to_screen(&pic_title,"t.0",palette);
  for (i = 0; i < 16; i = i + 1) {
    xbios(Setcolor,i,palette[i]);
  }
  load_neo(&pic_main_screen,"1.1",palette);
  load_neo(&pic_map_screen,"p.1",palette);
  init_menus();
  load_game(&gamestate,0);
  load_ship_and_island_pictures();
  SetPort(screen_port);
  EraseRect(&screen_rect);
  toggle_shifter_rez();
  for (i = 0; i < 4; i = i + 1) {
    xbios(Setcolor,i,palette[i]);
  }
  ShowCursor();
  init_game_ui_state(&gamestate);
  init_dialog_states();
  init_tender(&gamestate);
  init_sin_table();
  generate_mirrored_ship_views();
  back_screen.fd_w = 640;
  back_screen.fd_h = 200;
  back_screen.fd_nplanes = 2;
  back_screen.fd_wdwidth = 40;
  tmp = malloc(0x7f00);
  back_screen.fd_addr = (void *)((int)tmp + 0x200 & 0xfffffe00);
  ask_date();
  redraw_all(&gamestate);
  DrawMenuBar();
  loadout_dialog(&gamestate);
  mission_tick(&gamestate);
}

/* Ghidra address 0x000133fc: game_tick */
/* One simulation step: per ship slot handle events, update the sub (so the sub and torpedoes move
   once per slot), move and detect; then periscope, islands and view */

void game_tick(gs)
GameState *gs;

{
  int slot;
  
  if (g_status.suspended == GAME_RUNNING) {
    for (slot = 0; slot <= (char)(gs->sub).mission.ship_count; slot = slot + 1) {
      handle_event(gs);
      sub_update(gs);
      if (0 < (gs->sub).ships[slot].hit_points) {
        ship_move((gs->sub).ships + slot,gs);
        ship_detect_sub((gs->sub).ships + slot,&gs->sub,gs);
      }
    }
    collect_visible_ships(gs);
    collect_visible_islands(gs);
    sort_periscope_targets_by_distance();
    draw_periscope_view(gs);
    if ((g_status.menus_enabled == MENUS_DISABLED) && (g_status.detection < 14400)) {
      g_status.menus_enabled = MENUS_ENABLED;
      EnableItem(menu_special,1);
      EnableItem(menu_settings,1);
      EnableItem(menu_mission,1);
      EnableItem(menu_mission,15);
    }
  }
}

/* Ghidra address 0x00013542: sub_update */
/* Per tick: elapsed ticks x time scale, then motion, turning, depth, oxygen, power, radar,
   torpedoes, mines, gauges and mine collisions */

void sub_update(gs)
GameState *gs;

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

void sub_speed(sub)
Sub *sub;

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

void sub_move_position(gs)
GameState *gs;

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

void sub_turn(sub)
Sub *sub;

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

void sub_oxygen(sub)
Sub *sub;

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

/* Ghidra address 0x00013c68: draw_oxygen_gauge */

void draw_oxygen_gauge(g)
OxygenGauge *g;

{
  Rect r;
  
  if (g->shown_value / 2857 != g->value / 2857) {
    SetRect(&r,611,7,620,44);
    SetPort(port_panel);
    EraseRect(&r);
    draw_oxygen_bar(g);
    g->shown_value = g->value;
  }
}

/* Ghidra address 0x00013cea: draw_oxygen_bar */
/* Oxygen bar plus the warning lamp below 10000 */

void draw_oxygen_bar(g)
OxygenGauge *g;

{
  Rect r;
  Rect r2;
  int bar_y;
  
  SetPort(port_panel);
  SetRect(&r,21,18,28,24);
  bar_y = (100000 - g->value) / 2777;
  SetRect(&r2,613,bar_y + 4,620,bar_y + 10);
  CopyBits(&pic_map_screen,&r2,&r);
  if (g->value < 10001) {
    CopyBits(&pic_map_screen,&g->lamp_rect,&lamp_lit);
  }
  else {
    CopyBits(&pic_main_screen,&g->lamp_rect,&lamp_unlit);
  }
}

/* Ghidra address 0x00013dc6: sub_power */
/* Drain battery (electric) or fuel (diesels), fuel leak; power goes off when empty */

void sub_power(sub)
Sub *sub;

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

void sub_depth(sub,gs)
Sub *sub;
GameState *gs;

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

void torpedo_update(tp)
TubePanel *tp;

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

void mines_update(sub,mission)
Sub *sub;
MissionHeader *mission;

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

/* Ghidra address 0x000145b0: create_and_set_port */
/* Allocate a GrafPort, make it current, and return it */

GrafPort * create_and_set_port(bounds,id,kind)
Rect *bounds;
int id;
int kind;

{
  GrafPort *port;
  
  port = NewPort(0,bounds);
  SetPort(port);
  return port;
}

/* Ghidra address 0x000145fa: draw_round_gauge */
/* Needle at value / max x 360 + 270 degrees */

void draw_round_gauge(d)
Dial *d;

{
  int max_value;
  int needle_value;
  
  needle_value = d->needle_value;
  max_value = d->max;
  SetPort(port_panel);
  draw_needle(d->x,d->y,d->needle_length,(needle_value * 360) / max_value + 270);
}

/* Ghidra address 0x0001465a: launch_torpedo */
/* Fire tube n: copy sub position and heading (+180 for tubes 7-10), run_time = torpedo speed
   setting * 1350, one less torpedo */

void launch_torpedo(sub,tube)
Sub *sub;
int tube;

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

/* Ghidra address 0x00014774: draw_torpedo_count */
void draw_torpedo_count(tp)
TubePanel *tp;

{
  Rect r;
  char num_str [5];
  
  SetPort(port_panel);
  SetRect(&r,387,22,414,37);
  EraseRect(&r);
  MoveTo(394,32);
  DrawNumber(tp->torpedoes,num_str);
  DrawString(num_str);
}

/* Ghidra address 0x000147ea: draw_periscope_direction_indicator */
/* Highlight the periscope direction button: ahead, starboard, astern, port */

void draw_periscope_direction_indicator(p)
Periscope *p;

{
  Rect r;
  Rect r2;
  
  SetPort(port_panel);
  SetRect(&r,547,8,583,26);
  switch(p->direction) {
  case LOOK_AHEAD:
    SetRect(&r2,168,6,204,24);
    break;
  case LOOK_STARBOARD:
    SetRect(&r2,234,6,270,24);
    break;
  case LOOK_ASTERN:
    SetRect(&r2,300,6,336,24);
    break;
  case LOOK_PORT:
    SetRect(&r2,366,6,403,24);
  }
  CopyBits(&pic_map_screen,&r,&r2);
}

/* Ghidra address 0x000148ec: draw_tube_panel */
/* Torpedo tubes, doors and torpedo count */

void draw_tube_panel(tp)
TubePanel *tp;

{
  int n;
  char num_str [9];
  
  SetPort(port_panel);
  for (n = 1; n < 11; n = n + 1) {
    EraseRect(tube_rects + n);
    vsf_color(vdi_handle,COLOR_WHITE);
    vsf_style(vdi_handle,PAT_SHADE_1);
    vsl_color(vdi_handle,COLOR_WHITE);
    vsm_color(vdi_handle,COLOR_WHITE);
    vsf_interior(vdi_handle,FIS_SOLID);
    if (tp->tubes[n].run_time < 1) {
      MoveTo(tube_rects[n].left + 4,tube_rects[n].bottom + -1);
      if (tp->tubes[n].is_mine == LOAD_TORPEDO) {
        DrawNumber(n,num_str);
        MoveTo(tube_rects[n].left + 12,tube_rects[n].bottom + -1);
        if (n == 10) {
          MoveTo(tube_rects[10].left + 8,tube_rects[10].bottom + -1);
        }
        DrawString(num_str);
      }
      else {
        if (n == 10) {
          MoveTo(tube_rects[10].left + 4,tube_rects[10].bottom + -1);
        }
        DrawChar('M');
      }
    }
    else {
      set_fill_color(COLOR_BLUE);
      FillRect(tube_rects + n,qd->black);
    }
  }
  if (tp->stern_open == DOORS_OPEN) {
    CopyBits(&pic_map_screen,&stern_doors_rect,&door_button_lit);
  }
  else {
    CopyBits(&pic_main_screen,&stern_doors_rect,&door_button_unlit);
  }
  if (tp->bow_open == DOORS_OPEN) {
    CopyBits(&pic_map_screen,&bow_doors_rect,&door_button_lit);
  }
  else {
    CopyBits(&pic_main_screen,&bow_doors_rect,&door_button_unlit);
  }
  draw_torpedo_count(tp);
}

/* Ghidra address 0x00014ba0: draw_periscope_lamp */
/* Periscope up/down lamp */

void draw_periscope_lamp(p)
Periscope *p;

{
  Rect r2;
  Rect r;
  
  SetPort(port_panel);
  SetRect(&r,587,9,608,25);
  if (p->up == PERISCOPE_DOWN) {
    SetRect(&r2,192,32,213,48);
  }
  else {
    SetRect(&r2,166,32,187,48);
  }
  CopyBits(&pic_map_screen,&r,&r2);
}

/* Ghidra address 0x00014c40: flash_button */
/* Highlight a panel button: FLASH_ON inverts it (in red) unless already inverted, FLASH_OFF inverts
   it back if it is. Flash.count holds the current state (1 = inverted) */

void flash_button(f)
Flash *f;

{
  SetPort(port_panel);
  vsf_interior(vdi_handle,FIS_SOLID);
  if (f->kind == FLASH_OFF) {
    if (f->count == 1) {
      set_line_color(COLOR_RED);
      InvertRect(&f->rect);
      f->count = 0;
    }
  }
  else if ((f->kind == FLASH_ON) && (f->count == 0)) {
    set_fill_color(COLOR_RED);
    InvertRect(&f->rect);
    f->count = 1;
  }
}

/* Ghidra address 0x00014cea: draw_power_buttons */
/* Electric / off / diesel buttons, selected one highlighted */

void draw_power_buttons(pp)
PowerPanel *pp;

{
  int i;
  
  SetPort(port_panel);
  for (i = 0; i < 3; i = i + 1) {
    CopyBits(&pic_main_screen,pp->buttons + i,&power_button_unlit);
  }
  CopyBits(&pic_map_screen,pp->buttons + (char)pp->mode,&power_button_lit);
}

/* Ghidra address 0x00014d62: draw_needle */
/* Line from (x, y) of the given length at the given angle */

void draw_needle(x,y,length,degrees)
int x;
int y;
int length;
int degrees;

{
  short sine;
  short sine2;
  
  vsl_type(vdi_handle,SOLID);
  MoveTo(x,y);
  sine = isin(degrees + 90);
  sine2 = isin(degrees);
  LineTo((sine * length * 2) / 10000 + x,(sine2 * length) / 10000 + y);
}

/* Ghidra address 0x00014e00: isin */
/* Sine of whole degrees x 10000, from a quarter-wave table at 0x1CFA8 */

short isin(degrees)
int degrees;

{
  degrees %= 360;
  if (degrees < 0) {
    degrees += 360;
  }
  if (degrees <= 90) {
    return sin_table[degrees];
  }
  if (degrees <= 180) {
    return sin_table[180 - degrees];
  }
  if (degrees <= 270) {
    return (short)-sin_table[degrees - 180];
  }
  return (short)-sin_table[360 - degrees];
}

/* Ghidra address 0x00014eb4: radar_update */
/* Radar works above 46 ft and while system 2 is intact; sweep and echoes */

void radar_update(gs)
GameState *gs;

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

void radar_draw_scope(gs)
GameState *gs;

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

void update_ship_radar_echo(ship,sub)
ShipSlot *ship;
Sub *sub;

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

/* Ghidra address 0x0001530a: handle_event */
/* GetNextEvent and dispatch: update, menu, content click, key (Ctrl+Alt+RShift+N shows the easter
   egg) */

void handle_event(gs)
GameState *gs;

{
  bool got_event;
  WindowPart WVar1;
  EventRecord ev;
  GrafPort *old_port;
  GrafPort *grafport;
  short part;
  char key;
  
  GetPort(&old_port);
  got_event = GetNextEvent(-1,&ev);
  if (got_event) {
    if (ev.what == updateEvt) {
      redraw_all(gs);
    }
    else if (ev.what == mouseDown) {
      WVar1 = FindWindow(&ev.where,&grafport);
      part = WVar1;
      if (part == 3) {
        if (g_status.suspended == GAME_RUNNING) {
          handle_content_click(grafport,gs,&ev);
        }
      }
      else if (part == 1) {
        xbios(Giaccess,psg_mixer,0x87);
        handle_menu_command(MenuSelect(&ev.where),gs);
      }
    }
    else if (ev.what == keyDown) {
      key = ev.message;
      if (g_status.suspended == GAME_RUNNING) {
        if ((ev.modifiers == 0xd) && (ev.message == 0x31000e)) {
          alert(easter_egg_text);
        }
        if (ev.modifiers == 4) {
          xbios(Giaccess,psg_mixer,0x87);
          handle_ctrl_key(gs,ev.message);
        }
        else {
          SetPort(port_panel);
          handle_game_key(gs,key);
        }
      }
    }
  }
  ev.what = nullEvent;
  SetPort(old_port);
}

/* Ghidra address 0x0001548a: ship_detect_sub */
/* Can this ship see the sub? Sets detection 18000 and the last known position/depth; also ships
   attacking the tender (slot 0) */

void ship_detect_sub(ship,sub,gs)
ShipSlot *ship;
Sub *sub;
GameState *gs;

{
  static byte snd_alarm[14] = {44,0,0,0,0,0,0,56,16,0,0,0,21,3}; /* 0002a00a; YM2149 register image for play_sound(). */
  Propulsion PVar1;
  int horiz_dist;
  int tmp;
  int rnd;
  int score;
  int visibility;
  int engine_factor;
  
  if (ship->ship_class != SUB_TENDER) {
    horiz_dist = distance((gs->sub).ships[0].x10,(gs->sub).ships[0].y10,ship->x10,
                          ship->y10);
    if ((horiz_dist < 2000) && (0 < (gs->sub).ships[0].hit_points)) {
      g_status.last_known_x = (gs->sub).ships[0].x10;
      g_status.last_known_y = (gs->sub).ships[0].y10;
      g_status.detection = 18000;
      g_progress.tender_alert = 1;
      g_status.last_known_depth = 0;
      if (horiz_dist < 200) {
        (gs->sub).ships[0].hit_points = 0;
        DisableItem(menu_special,3);
        g_progress.tender_alert = 0;
        g_status.detection = 0;
        menu_hit_menu = MENU_NONE;
        radio_message_box("MAYDAY... MAYDAY... SUBTENDER UNDER HEAVY ATTACK",true);
      }
    }
    else {
      score = distance(sub->x10,sub->y10,ship->x10,ship->y10);
      horiz_dist = distance(0,0,score,(sub->depth).value / 10);
      if (horiz_dist < 4501) {
        PVar1 = (sub->power).mode;
        if (PVar1 == PROP_OFF) {
          engine_factor = 0;
        }
        else if (PVar1 == PROP_ELECTRIC) {
          engine_factor = 1;
        }
        else if (PVar1 == PROP_DIESEL) {
          engine_factor = 2;
        }
        tmp = (sub->throttle).setting;
        if (tmp < 0) {
          tmp = -tmp;
        }
        else {
          tmp = (sub->throttle).setting;
        }
        rnd = xbios(Random);
        if ((((rnd + 0x8000) % 101 + tmp * engine_factor * 62 + (char)g_status.level * 20) *
            4500) / horiz_dist < 780) {
          if ((score < 2501) && ((sub->depth).value < 4500)) {
            visibility = 0;
            horiz_dist = (sub->depth).value;
            if ((2000 < horiz_dist) &&
               ((horiz_dist < 5001 && ((sub->periscope).up != PERISCOPE_DOWN)))) {
              visibility = 200;
            }
            horiz_dist = (sub->depth).value;
            if (horiz_dist < 2001) {
              visibility = (2000 - horiz_dist) / 7 + 200;
            }
            horiz_dist = (sub->speed).value;
            tmp = xbios(Random);
            score = (((tmp + 0x8000) % 151 +
                     horiz_dist / 28 + visibility + (char)g_status.level * 20) * 2500) /
                    score;
            if (g_status.daytime == NIGHT_TIME) {
              score = score / 2;
            }
            if (899 < score) {
              g_status.detection = 18000;
              g_status.last_known_x = sub->x10;
              g_status.last_known_y = sub->y10;
              g_progress.tender_alert = 0;
              g_status.last_known_depth = (sub->depth).value;
              DisableItem(menu_settings,1);
              g_status.time_scale = 1;
              g_status.rapid_sub = RAPID_SUB_OFF;
              CheckItem(menu_special,1,0);
              DisableItem(menu_special,1);
              DisableItem(menu_mission,1);
              DisableItem(menu_mission,15);
              g_status.menus_enabled = MENUS_DISABLED;
            }
          }
        }
        else {
          if (g_status.menus_enabled != MENUS_DISABLED) {
            DisableItem(menu_settings,1);
            g_status.time_scale = 1;
            g_status.rapid_sub = RAPID_SUB_OFF;
            CheckItem(menu_special,1,0);
            DisableItem(menu_special,1);
            DisableItem(menu_mission,1);
            DisableItem(menu_mission,15);
            g_status.menus_enabled = MENUS_DISABLED;
          }
          g_status.detection = 18000;
          g_status.last_known_x = sub->x10;
          g_status.last_known_y = sub->y10;
          g_progress.tender_alert = 0;
          g_status.last_known_depth = (sub->depth).value;
          if (g_status.alarm_cooldown < 1) {
            play_sound((char *)snd_alarm);
            g_status.alarm_cooldown = 240;
          }
        }
      }
    }
  }
}

/* Ghidra address 0x0001590e: draw_dot */
void draw_dot(h,v)
int h;
int v;

{
  MoveTo(h,v);
  LineTo(h,v);
}

/* Ghidra address 0x00015946: damage_subsystem */
/* Mark system (n mod 14) damaged once; hull damage += n+1; above 50 the sub is lost */

void damage_subsystem(sub,n)
Sub *sub;
int n;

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

/* Ghidra address 0x00015b0e: draw_damage_panel */
/* Marks system n on the damage panel; 3/4/5 are the speed/depth/heading gauges */

void draw_damage_panel(sub,sys)
Sub *sub;
DamageSystem sys;

{
  Rect dst;
  Rect r;
  bool instruments_damaged;
  bool on_control_lamp;
  
  on_control_lamp = false;
  instruments_damaged = false;
  if (g_map_mode == MAIN_SCREEN) {
    switch(sys) {
    case SYS_PERISCOPE:
      SetRect(&r,8,32,21,39);
      break;
    case SYS_CONTROL_ROOM:
      SetRect(&r,8,25,21,32);
      on_control_lamp = true;
      break;
    case SYS_RADAR:
      SetRect(&r,150,32,163,39);
      break;
    case SYS_SPEED_GAUGE:
      SetRect(&r,8,25,21,32);
      on_control_lamp = true;
      if (g_status.damaged_systems[SYS_SPEED_GAUGE] == SYSTEM_DAMAGED) {
        SetPort(port_panel);
        copy_rect(&dst,&pic_cracked_gauge.frame);
        OffsetRect(&dst,114,15);
        DrawPicture(&pic_cracked_gauge,&dst);
      }
      break;
    case SYS_DEPTH_GAUGE:
      SetRect(&r,8,25,21,32);
      on_control_lamp = true;
      if (g_status.damaged_systems[SYS_DEPTH_GAUGE] == SYSTEM_DAMAGED) {
        SetPort(port_panel);
        copy_rect(&dst,&pic_cracked_gauge.frame);
        OffsetRect(&dst,20,15);
        DrawPicture(&pic_cracked_gauge,&dst);
      }
      break;
    case SYS_HEADING_GAUGE:
      SetRect(&r,8,25,21,32);
      on_control_lamp = true;
      if (g_status.damaged_systems[SYS_HEADING_GAUGE] == SYSTEM_DAMAGED) {
        SetPort(port_panel);
        copy_rect(&dst,&pic_cracked_gauge.frame);
        OffsetRect(&dst,208,15);
        DrawPicture(&pic_cracked_gauge,&dst);
      }
      break;
    case SYS_AFT_TORPEDO:
      SetRect(&r,150,53,163,60);
      break;
    case SYS_FORWARD_TORPEDO:
      SetRect(&r,8,53,21,60);
      break;
    case SYS_RADIO:
      on_control_lamp = true;
      SetRect(&r,8,25,21,32);
      break;
    case SYS_FUEL_TANK:
      SetRect(&r,8,39,21,46);
      break;
    case SYS_BATTERY:
      SetRect(&r,150,41,163,46);
      break;
    case SYS_ENGINE_ROOM:
      SetRect(&r,150,25,163,32);
      break;
    case SYS_RUDDER:
      SetRect(&r,150,46,163,53);
      break;
    case SYS_DIVE_PLANES:
      SetRect(&r,8,46,21,53);
    }
    if ((((g_status.damaged_systems[SYS_SPEED_GAUGE] == SYSTEM_DAMAGED) || (g_status.damaged_systems[SYS_HEADING_GAUGE] == SYSTEM_DAMAGED)) ||
        (g_status.damaged_systems[SYS_DEPTH_GAUGE] == SYSTEM_DAMAGED)) ||
       ((g_status.damaged_systems[SYS_RADIO] == SYSTEM_DAMAGED || (g_status.damaged_systems[SYS_CONTROL_ROOM] == SYSTEM_DAMAGED)))) {
      instruments_damaged = true;
    }
    SetPort(port_damage);
    if ((g_status.damaged_systems[sys] == SYSTEM_DAMAGED) || ((instruments_damaged && (on_control_lamp)))) {
      CopyBits(&pic_map_screen,&r,&lamp_lit);
      (sub->damage_flash).kind = FLASH_ON;
      flash_button(&sub->damage_flash);
    }
    else {
      CopyBits(&pic_main_screen,&r,&lamp_unlit);
    }
  }
}

/* Ghidra address 0x00015f10: ship_init */
/* Set up a mission ship: start position, hit points, speed, armed flag */

void ship_init(ship)
ShipSlot *ship;

{
  short course;
  
  SetPort(port_map);
  ship->x = ship->waypoint_x[1];
  ship->y = ship->waypoint_y[1];
  ship->next_waypoint = 2;
  ship->armed = SHIP_ARMED;
  ship->echo_timer = 0;
  ship->hit_points = 45;
  course = course_to(ship->waypoint_x[1] / 10,ship->waypoint_y[1] / 10,ship->waypoint_x[2] / 10,
                     ship->waypoint_y[2] / 10);
  ship->course = course * 100;
  switch(ship->ship_class) {
  case PT_BOAT:
    ship->speed = 30;
    ship->armed = SHIP_ARMED;
    ship->hit_points = 37;
    break;
  case DESTROYER:
    ship->speed = 35;
    ship->armed = SHIP_ARMED;
    ship->hit_points = 45;
    break;
  case FREIGHTER:
    ship->speed = 20;
    ship->armed = SHIP_UNARMED;
    ship->hit_points = 43;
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
  }
}

/* Ghidra address 0x0001603e: ship_move */
/* One ship's move: waypoints, steering off shoals (away from island_chart_rects' centre, which can
   point at the island), fleeing or hunting the last known position, gunfire, depth charges */

void ship_move(ship,gs)
ShipSlot *ship;
GameState *gs;

{
  static byte snd_gunfire[14] = {0,0,0,0,0,0,11,7,16,16,16,0,24,0}; /* 00029fd2; YM2149 register image for play_sound(). */
  static byte snd_depth_charge[14] = {0,0,0,0,0,0,31,7,16,16,16,0,112,0}; /* 00029fee; YM2149 register image for play_sound(). */
  int i2;
  bool at_waypoint;
  short course2;
  int rnd;
  int i;
  short saved_colors [16];
  Terrain terrain;
  int dy;
  int dx;
  Sub *sub;
  Rect r;
  Point pt;
  short island_y;
  short island_x;
  short step;
  short target_y;
  short target_x;
  int charge_miss;
  int dist_to_sub;
  int dist_to_last_known;
  int ship_quadrant;
  int turn_delta;
  int sub_qy;
  int sub_qx;
  int course;
  byte next_wp;
  
  vswr_mode(vdi_handle,MD_REPLACE);
  set_line_color(COLOR_WHITE);
  g_ship_settings.cruise_speed = g_ship_settings.cruise_speed + 3;
  ship->speed = ship->speed + 8;
  sub = &gs->sub;
  i2 = (char)ship->next_waypoint;
  target_x = (ship->waypoint_x[i2] / 10);
  target_y = (ship->waypoint_y[i2] / 10);
  step = (((((char)g_status.level + g_ship_settings.cruise_speed) *
                   3500 + 5000) * g_ship_dt) / 10000);
  if ((ship->ship_class == SUB_TENDER) && (i2 == 0)) {
    step = step << 1;
  }
  terrain = island_at(ship->x / 727 + 22,ship->y / 1590);
  if (terrain == TERRAIN_SHOAL) {
    ship_quadrant = ship->x10 / 5000 + 1 + (3 - ship->y10 / 5000) * 5;
    for (i2 = 0; i2 < 12; i2 = i2 + 1) {
      if (island_quadrants[i2] == ship_quadrant) {
        island_x = (island_chart_rects[i2].left + island_chart_rects[i2].right + -38) * 46;
        island_y = (island_chart_rects[i2].top + island_chart_rects[i2].bottom) * 46;
        course2 = course_to(ship->x10,ship->y10,island_x,island_y);
        course = (course2 + 180) % 360;
      }
    }
  }
  else if ((g_status.detection < 1) || (ship->ship_class == SUB_TENDER)) {
    course2 = course_to(ship->x10,ship->y10,target_x,target_y);
    course = course2;
  }
  else if (g_ship_settings.aggressive[(char)ship->ship_class] == 0) {
    i2 = distance(ship->x10,ship->y10,sub->x10,sub->y10);
    if (i2 < 5000) {
      course2 = course_to(ship->x10,ship->y10,sub->x10,sub->y10);
      course = (course2 + 180) % 360;
      step = (((((char)g_status.level + ship->speed) * 3500 + 5000) * g_ship_dt)
                    / 10000);
    }
    else {
      course2 = course_to(ship->x10,ship->y10,target_x,target_y);
      course = course2;
    }
  }
  else {
    course2 = course_to(ship->x10,ship->y10,g_status.last_known_x,g_status.last_known_y);
    course = course2;
    step = (((((char)g_status.level + ship->speed) * 3500 + 5000) * g_ship_dt) /
                  10000);
    dist_to_last_known =
         distance(ship->x10,ship->y10,g_status.last_known_x,g_status.last_known_y);
    if ((dist_to_last_known < (char)g_status.level * 250 + 500) &&
       (g_status.attack_cooldown < 1)) {
      g_status.attack_cooldown = 60;
      dist_to_sub = distance(sub->x10,sub->y10,ship->x10,ship->y10);
      if ((100 < dist_to_last_known) && ((sub->depth).value < 3000)) {
        i2 = TickCount();
        if (((i2 % 3 == 0) && (dist_to_sub < (char)g_status.level * 250 + 500)) &&
           (0 < (char)g_status.level)) {
          play_sound((char *)snd_gunfire);
          i2 = TickCount();
          damage_subsystem(sub,i2 % 12);
        }
      }
      if ((dist_to_last_known < 100) && (2500 < (sub->depth).value)) {
        i2 = (g_status.last_known_depth - (sub->depth).value) / 10;
        if (i2 < 0) {
          i2 = -i2;
        }
        else {
          i2 = (g_status.last_known_depth - (sub->depth).value) / 10;
        }
        charge_miss = distance(0,0,dist_to_sub,i2);
        charge_miss = charge_miss / 10;
        if (charge_miss < 300) {
          if (charge_miss < 14) {
            play_sound((char *)snd_depth_charge);
            for (i = 0; i < 4; i = i + 1) {
              i2 = xbios(Setcolor,i,-1);
              saved_colors[i] = i2;
            }
            for (i = 0; i < 4; i = i + 1) {
              xbios(Setcolor,i,1);
            }
            i2 = 14 - charge_miss;
            rnd = xbios(Random);
            if (rnd * i2 < 0) {
              i2 = 14 - charge_miss;
              rnd = xbios(Random);
              rnd = -(rnd * i2);
            }
            else {
              i2 = 14 - charge_miss;
              rnd = xbios(Random);
              rnd = rnd * i2;
            }
            DELAY_LOOP(i,6000);
            for (i = 0; i < 4; i = i + 1) {
              xbios(Setcolor,i,saved_colors[i]);
            }
            damage_subsystem(sub,rnd / 0x8001);
          }
          else {
            play_sound((char *)snd_depth_charge);
          }
        }
      }
    }
  }
  turn_delta = ((course * 100 - ship->course) + 36000) % 36000;
  if (turn_delta != 0) {
    if (turn_delta < 18000) {
      ship->course = g_ship_dt * 2 * g_ship_settings.cruise_speed + ship->course;
    }
    else {
      ship->course = ship->course - g_ship_dt * 2 * g_ship_settings.cruise_speed;
    }
  }
  i2 = (ship->course + 36000) % 36000;
  ship->course = i2;
  course2 = isin(i2 / 100);
  dx = (course2 * step) / 10000;
  course2 = isin(ship->course / 100 + 90);
  dy = -(course2 * step) / 10000;
  ship->x = ship->x + dx;
  ship->y = ship->y + dy;
  ship->x10 = (ship->x / 10);
  ship->y10 = (ship->y / 10);
  if (g_map_mode == MAIN_SCREEN) {
    if (((char)g_status.level < 6) || (ship->ship_class == SUB_TENDER)) {
      SetPort(port_minichart);
      sub_qx = sub->x / 50000;
      sub_qy = sub->y / 50000;
      draw_dot((ship->x + sub_qx * -50000) / 368,(ship->y + sub_qy * -50000) / 794);
    }
  }
  else if (((char)g_status.level < 3) || (ship->ship_class == SUB_TENDER)) {
    SetPort(port_map);
    i2 = ship->x / 727 + 22;
    if (i2 < 370) {
      draw_dot(i2,ship->y / 1590);
    }
  }
  SetRect(&r,target_x + -200,target_y + -200,target_x + 200,target_y + 200);
  SetPt(&pt,ship->x10,ship->y10);
  at_waypoint = PtInRect(&pt,&r);
  if (at_waypoint) {
    next_wp = ship->next_waypoint + 1;
    ship->next_waypoint = next_wp;
    if ((char)ship->waypoint_count < (char)next_wp) {
      ship->next_waypoint = ship->loop_waypoint;
    }
  }
  resolve_ship_contacts(ship,gs);
  g_ship_settings.cruise_speed = g_ship_settings.cruise_speed + -3;
  ship->speed = ship->speed + -8;
}

/* Ghidra address 0x00016a4c: course_to */
/* Course from one point to another, map units / 10 */

short course_to(x1,y1,x2,y2)
int x1;
int y1;
int x2;
int y2;

{
  int angle;
  
  angle = atan2_deg((short)(y2) - (short)(y1),(short)(x2) - (short)(x1));
  return (short)((short)angle / 4);
}

/* Ghidra address 0x00016a90: isqrt */
/* Integer square root by bisection; stops one short for many perfect squares (399*399 gives 398) */

int isqrt(n)
int n;

{
  int hi;
  int lo;
  int result;
  
  lo = 0;
  if (n < 88001) {
    hi = n;
  }
  else {
    hi = 88000;
  }
  do {
    while (result = (hi + lo) / 2, n < result * result) {
      hi = result + -1;
    }
    lo = result + 1;
  } while (lo * lo < n);
  return result;
}

/* Ghidra address 0x00016b06: distance */
/* Distance between two points of 16-bit (map units / 10) coordinates, via isqrt */

int distance(x1,y1,x2,y2)
int x1;
int y1;
int x2;
int y2;

{
  int root;
  
  root = isqrt(((short)(y2) - (short)(y1)) * ((short)(y2) - (short)(y1)) +
               ((short)(x2) - (short)(x1)) * ((short)(x2) - (short)(x1)));
  return root;
}

/* Ghidra address 0x00016b52: atan_sector */
int atan_sector(ratio)
int ratio;

{
  static short atan_table[91] = { /* 0002a098 */
    32767,32767,29324,19539,14644,11704,9743,8340,7286,6465,
    5807,5268,4818,4435,4107,3822,3571,3349,3152,2974,2813,
    2668,2534,2412,2300,2200,2100,2010,1926,1847,1774,1704,
    1639,1577,1518,1462,1409,1359,1311,1265,1220,1178,1137,
    1098,1060,1024,989,955,922,890,859,829,800,772,744,717,
    691,665,640,615,591,568,544,522,499,477,456,435,414,393,
    373,353,333,313,294,274,255,236,218,199,181,162,144,126,
    108,90,72,54,36,18,0
  };
  short val;
  
  if (ratio < 0) {
    ratio = -ratio;
  }
  val = 0;
  while (ratio < atan_table[val + 1]) {
    val = (val + 1);
  }
  return val << 2;
}

/* Ghidra address 0x00016b9a: atan2_deg */
/* Angle of (dx, dy) in degrees, from a tangent table */

int atan2_deg(dx,dy)
int dx;
int dy;

{
  int iVar1;
  int _dy;
  int _dx;
  short angle;
  
  if (dx < 1) {
    _dx = -dx;
  }
  else {
    _dx = dx;
  }
  if (dy < 1) {
    _dy = -dy;
  }
  else {
    _dy = dy;
  }
  if (_dx < _dy) {
    if (_dx < 400001) {
      iVar1 = atan_sector((_dx << 10) / _dy);
      angle = iVar1;
    }
    else {
      iVar1 = atan_sector(_dx / _dy << 10);
      angle = iVar1;
    }
    angle = 360 - angle;
    iVar1 = angle;
  }
  else if (_dy < 400001) {
    iVar1 = atan_sector((_dy << 10) / _dx);
    angle = iVar1;
  }
  else {
    iVar1 = atan_sector(_dy / _dx << 10);
    angle = iVar1;
  }
  if ((dy < 0) && (-1 < dx)) {
    angle = 1080 - angle;
  }
  if ((-1 < dy) && (dx < 0)) {
    angle = 360 - angle;
  }
  if ((-1 < dy) && (-1 < dx)) {
    angle = angle + 360;
  }
  if ((dy < 0) && (dx < 0)) {
    angle = angle + 1080;
  }
  return (int)angle;
}

/* Ghidra address 0x00016ccc: copy_rect */
void copy_rect(dst,src)
Rect *dst;
Rect *src;

{
  dst->left = src->left;
  dst->top = src->top;
  dst->right = src->right;
  dst->bottom = src->bottom;
}

/* Ghidra address 0x00016cf0: resolve_ship_contacts */
/* Torpedo hits, collisions and the tender resupply check for one ship */

void resolve_ship_contacts(ship,gs)
ShipSlot *ship;
GameState *gs;

{
  static byte mine_hit_reported; /* 0002ccce */
  sbyte hp_left;
  bool in_mine_area;
  int i;
  Point pt;
  Rect mine_area;
  Sub *sub;
  short rel_course;
  int hit_radius;
  int dist;
  
  sub = &gs->sub;
  dist = distance((gs->sub).x10,(gs->sub).y10,ship->x10,ship->y10);
  i = (sub->heading).value;
  if (i < ship->course) {
    rel_course = (((i - ship->course) + 360) % 360);
  }
  else {
    rel_course = (((ship->course + 360) - (sub->heading).value) % 360);
  }
  if ((((dist < 1000) && (ship->ship_class == SUB_TENDER)) && (rel_course < 51)) &&
     (((sub->depth).value < 2001 && (g_status.tender_visit == TENDER_AWAY)))) {
    tender_resupply(gs);
    g_status.tender_visit = TENDER_RESUPPLIED;
  }
  if ((999 < dist) && (ship->ship_class == SUB_TENDER)) {
    g_status.tender_visit = TENDER_AWAY;
  }
  if (dist < 100) {
    if ((sub->depth).value < 2500) {
      g_status.sub_afloat = SUB_LOST;
      alert("You collided with a ship!");
    }
    else if (((sub->depth).value < 4000) &&
            (damage_subsystem(sub,2), (sub->periscope).up != PERISCOPE_DOWN)) {
      damage_subsystem(sub,0);
    }
  }
  mine_hit_reported = 0;
  i = 1;
  do {
    if (10 < i) {
      mine_hit_reported = 0;
      for (i = 1; i <= g_condition.mine_slots_used; i = i + 1) {
        if ((gs->sub).laid_mines[i].timer < 1) {
          SetRect(&mine_area,(gs->sub).laid_mines[i].x10 + -91,(gs->sub).laid_mines[i].y10 + -91,
                  (gs->sub).laid_mines[i].x10 + 91,(gs->sub).laid_mines[i].y10 + 91);
          SetPt(&pt,ship->x10,ship->y10);
          in_mine_area = PtInRect(&pt,&mine_area);
          if (in_mine_area) {
            ship->hit_points = 0;
            remove_mine(&gs->sub,i);
            if (mine_hit_reported == 0) {
              mine_hit_reported = 1;
              ship_hit(ship,&(gs->sub).mission,gs,HIT_SUNK);
            }
          }
        }
      }
      return;
    }
    SetPt(&pt,(sub->tube_panel).tubes[i].x10 / 91 + -18,
          (sub->tube_panel).tubes[i].y10 / 91);
    if ((sub->tube_panel).tubes[i].active == TUBE_IDLE) goto next_tube;
    switch(((((gs->sub).ships[i].course - (gs->sub).heading.value) +
                    (char)(gs->sub).periscope.direction * -9000 + 73500) % 36000) / 3000) {
    case 0:
      goto radius_50;
    case 1:
      break;
    case 2:
      goto radius_150;
    case 3:
      goto radius_200;
    case 4:
      goto radius_150;
    case 5:
      break;
    case 6:
radius_50:
      hit_radius = 50;
      goto check_hit;
    case 7:
      break;
    case 8:
      goto radius_150;
    case 9:
radius_200:
      hit_radius = 200;
      goto check_hit;
    case 10:
radius_150:
      hit_radius = 150;
      goto check_hit;
    case 11:
      break;
    default:
      hit_radius = 50;
      goto check_hit;
    }
    hit_radius = 100;
check_hit:
    dist = distance(ship->x10,ship->y10,(sub->tube_panel).tubes[i].x10,
                    (sub->tube_panel).tubes[i].y10);
    if (dist < hit_radius) {
      (sub->tube_panel).tubes[i].active = TUBE_IDLE;
      if (50 < dist) {
        dist = 50;
      }
      hp_left = ship->hit_points -
                ((9 - g_status.level) *
                 (7 - g_ship_settings.hull_hardness[(char)ship->ship_class]) +
                (51 - (char)dist));
      ship->hit_points = hp_left;
      if ((hp_left < 1) && (mine_hit_reported == 0)) {
        mine_hit_reported = 1;
        ship_hit(ship,&(gs->sub).mission,gs,HIT_SUNK);
      }
      if (mine_hit_reported == 0) {
        ship_hit(ship,&(gs->sub).mission,gs,HIT_DAMAGED);
      }
    }
next_tube:
    i = i + 1;
  } while( true );
}

/* Ghidra address 0x000171fa: remove_mine */
/* Remove mine n from the laid-mine list */

void remove_mine(sub,n)
Sub *sub;
int n;

{
  for (; n < g_condition.mine_slots_used; n = n + 1) {
    sub->laid_mines[n].x10 = sub->laid_mines[n + 1].x10;
    sub->laid_mines[n].y10 = sub->laid_mines[n + 1].y10;
    sub->laid_mines[n].timer = sub->laid_mines[n + 1].timer;
  }
  sub->next_mine_slot = g_condition.mine_slots_used;
  g_condition.mine_slots_used = g_condition.mine_slots_used + -1;
}

/* Ghidra address 0x00017290: draw_crosshair */
/* Periscope crosshair */

void draw_crosshair()

{
  if (g_periscope_mode == VIEW_BRIDGE) {
    return;
  }
  vswr_mode(vdi_handle,MD_REPLACE);
  if (g_status.daytime == NIGHT_TIME) {
    vsl_color(vdi_handle,COLOR_WHITE);
  }
  else {
    vsl_color(vdi_handle,COLOR_BLACK);
  }
  vsl_type(vdi_handle,SOLID);
  MoveTo(267,35);
  LineTo(306,35);
  MoveTo(323,35);
  LineTo(362,35);
  MoveTo(315,30);
  LineTo(315,22);
  MoveTo(307,26);
  LineTo(322,26);
  MoveTo(292,32);
  LineTo(292,38);
  MoveTo(336,38);
  LineTo(336,32);
  MoveTo(280,33);
  LineTo(280,37);
  MoveTo(348,33);
  LineTo(348,37);
  vswr_mode(vdi_handle,MD_REPLACE);
}

/* Ghidra address 0x00017432: draw_dial_digits */
/* A dial's value / 100 as digits in its readout box: depth, speed or heading */

void draw_dial_digits(d)
Dial *d;

{
  char str [10];
  
  SetPort(port_instruments);
  MoveTo(d->text_x,d->text_y);
  DrawNumber(d->value / 100,str);
  DrawString(str);
}

/* Ghidra address 0x0001748c: draw_level_readout */
/* Value / 1000 as digits, plus the low-warning lamp */

void draw_level_readout(g)
LevelGauge *g;

{
  char value_text [10];
  
  SetPort(port_panel);
  MoveTo(g->text_x,g->text_y);
  DrawNumber(g->value / 1000,value_text);
  DrawString(value_text);
  if (g->value < g->low_level) {
    CopyBits(&pic_map_screen,&g->lamp_rect,&lamp_lit);
  }
  else {
    CopyBits(&pic_main_screen,&g->lamp_rect,&lamp_unlit);
  }
}

/* Ghidra address 0x00017532: reverse_string */
void reverse_string(s)
char *s;

{
  int len;
  int i;
  char c;
  
  len = strlen(s);
  for (i = 0; len = len + -1, i < len; i = i + 1) {
    c = s[i];
    s[i] = s[len];
    s[len] = c;
  }
}

/* Ghidra address 0x00017576: DrawNumber */
/* Convert a signed number to decimal in a buffer and draw it */

void DrawNumber(n,buf)
int n;
char *buf;

{
  int last;
  int i;
  char *p;
  int orig;
  
  orig = n;
  if (n < 0) {
    n = -n;
  }
  i = 0;
  do {
    last = i;
    i = last + 1;
    buf[last] = (char)(n % 10) + 48;
    n = n / 10;
  } while (0 < n);
  if (orig < 0) {
    p = buf + i;
    i = last + 2;
    *p = '-';
  }
  buf[i] = 0;
  reverse_string(buf);
}

/* Ghidra address 0x000175e6: draw_view_background */
void draw_view_background(gs)
GameState *gs;

{
  Rect r;
  Sub *sub;
  
  if (g_map_mode == MAIN_SCREEN) {
    xbios(Setscreen,back_screen.fd_addr,-1,-1);
    sub = &gs->sub;
    SetPort(port_view);
    if (g_periscope_mode == VIEW_BRIDGE) {
      draw_sky();
      draw_sea();
    }
    else if (((sub->periscope).up == PERISCOPE_DOWN) || (g_status.damaged_systems[SYS_PERISCOPE] == SYSTEM_DAMAGED)) {
      SetRect(&r,0,0,639,64);
      vswr_mode(vdi_handle,MD_REPLACE);
      vsf_interior(vdi_handle,FIS_PATTERN);
      vsf_style(vdi_handle,PAT_SHADE_4);
      set_fill_color(COLOR_BLUE);
      FillRect(&r,qd->gray);
      xbios(Setscreen,phys_screen,-1,-1);
      radar_update(gs);
      SetPort(port_view);
      xbios(Setscreen,back_screen.fd_addr,-1,-1);
      draw_periscope_mask_upper_left();
      xbios(Setscreen,phys_screen,-1,-1);
      radar_update(gs);
      SetPort(port_view);
      xbios(Setscreen,back_screen.fd_addr,-1,-1);
      draw_periscope_mask_lower_left();
      xbios(Setscreen,phys_screen,-1,-1);
      radar_update(gs);
      SetPort(port_view);
      xbios(Setscreen,back_screen.fd_addr,-1,-1);
      draw_periscope_mask_upper_right();
      xbios(Setscreen,phys_screen,-1,-1);
      radar_update(gs);
      SetPort(port_view);
      xbios(Setscreen,back_screen.fd_addr,-1,-1);
      draw_periscope_mask_lower_right();
      xbios(Setscreen,phys_screen,-1,-1);
    }
    else {
      draw_sky();
      draw_sea();
      draw_crosshair();
      xbios(Setscreen,phys_screen,-1,-1);
      radar_update(gs);
      SetPort(port_view);
      xbios(Setscreen,back_screen.fd_addr,-1,-1);
      draw_periscope_mask_upper_left();
      xbios(Setscreen,phys_screen,-1,-1);
      radar_update(gs);
      SetPort(port_view);
      xbios(Setscreen,back_screen.fd_addr,-1,-1);
      draw_periscope_mask_lower_left();
      xbios(Setscreen,phys_screen,-1,-1);
      radar_update(gs);
      SetPort(port_view);
      xbios(Setscreen,back_screen.fd_addr,-1,-1);
      draw_periscope_mask_upper_right();
      xbios(Setscreen,phys_screen,-1,-1);
      radar_update(gs);
      SetPort(port_view);
      xbios(Setscreen,back_screen.fd_addr,-1,-1);
      draw_periscope_mask_lower_right();
      xbios(Setscreen,phys_screen,-1,-1);
    }
    xbios(Setscreen,phys_screen,-1,-1);
    copy_mfdb(&screen_mfdb,&back_screen,port_rects + 3);
  }
}

/* Ghidra address 0x00017a08: draw_control_panel */
void draw_control_panel(sub)
Sub *sub;

{
  SetPort(port_panel);
  draw_helm_buttons(&sub->helm);
  if (g_status.damaged_systems[SYS_DEPTH_GAUGE] == SYSTEM_INTACT) {
    draw_round_gauge(&sub->depth);
  }
  if (g_status.damaged_systems[SYS_SPEED_GAUGE] == SYSTEM_INTACT) {
    draw_round_gauge(&sub->speed);
  }
  if (g_status.damaged_systems[SYS_HEADING_GAUGE] == SYSTEM_INTACT) {
    draw_round_gauge(&sub->heading);
  }
  draw_level_readout(&sub->battery);
  draw_level_readout(&sub->fuel);
  draw_power_buttons(&sub->power);
  draw_throttle_knob(&sub->throttle);
  (sub->power_flash).count = 0;
  flash_button(&sub->power_flash);
  (sub->damage_flash).count = 0;
  flash_button(&sub->damage_flash);
  draw_periscope_lamp(&sub->periscope);
  draw_periscope_direction_indicator(&sub->periscope);
  draw_tube_panel(&sub->tube_panel);
  draw_oxygen_bar(&sub->oxygen);
}

/* Ghidra address 0x00017b34: draw_helm_buttons */
/* Dive-plane and rudder buttons, lit for the current setting */

void draw_helm_buttons(helm)
Helm *helm;

{
  DivePlanes planes;
  Rudder rudder;
  
  SetPort(port_panel);
  planes = helm->dive_planes;
  if (planes == PLANES_CENTRE) {
    CopyBits(&pic_main_screen,&helm_down_pos,&helm_down_unlit);
    CopyBits(&pic_main_screen,&helm_up_pos,&helm_up_unlit);
  }
  else if (planes == PLANES_DOWN) {
    CopyBits(&pic_map_screen,&helm_down_pos,&helm_down_lit);
    CopyBits(&pic_main_screen,&helm_up_pos,&helm_up_unlit);
  }
  else if (planes == PLANES_UP) {
    CopyBits(&pic_map_screen,&helm_up_pos,&helm_up_lit);
    CopyBits(&pic_main_screen,&helm_down_pos,&helm_down_unlit);
  }
  rudder = helm->rudder;
  if (rudder == RUDDER_CENTRE) {
    CopyBits(&pic_main_screen,&helm_right_pos,&helm_right_unlit);
    CopyBits(&pic_main_screen,&helm_left_pos,&helm_left_unlit);
  }
  else if (rudder == RUDDER_RIGHT) {
    CopyBits(&pic_map_screen,&helm_right_pos,&helm_right_lit);
    CopyBits(&pic_main_screen,&helm_left_pos,&helm_left_unlit);
  }
  else if (rudder == RUDDER_LEFT) {
    CopyBits(&pic_map_screen,&helm_left_pos,&helm_left_lit);
    CopyBits(&pic_main_screen,&helm_right_pos,&helm_right_unlit);
  }
  if ((helm->dive_planes == PLANES_CENTRE) && (helm->rudder == RUDDER_CENTRE)) {
    CopyBits(&pic_main_screen,&helm_right_pos,&helm_right_unlit);
    CopyBits(&pic_main_screen,&helm_left_pos,&helm_left_unlit);
    CopyBits(&pic_main_screen,&helm_up_pos,&helm_up_unlit);
    CopyBits(&pic_main_screen,&helm_down_pos,&helm_down_unlit);
    CopyBits(&pic_map_screen,&helm_centre_pos,&helm_centre_lit);
  }
  else {
    CopyBits(&pic_main_screen,&helm_centre_pos,&helm_centre_unlit);
  }
}

/* Ghidra address 0x00017da8: draw_throttle_knob */

void draw_throttle_knob(t)
Throttle *t;

{
  int knob_offset;
  Rect r;
  Rect r2;
  int knob_y;
  
  SetRect(&r,15,29,30,33);
  knob_offset = (4 - t->setting) * 7;
  knob_y = knob_offset + 11;
  SetRect(&r2,435,knob_y,450,knob_offset + 15);
  CopyBits(&pic_map_screen,&r2,&r);
}

/* Ghidra address 0x00017e28: draw_sea */
/* Fill the lower part of the view */

void draw_sea()

{
  Rect r;
  
  SetPort(port_view);
  SetRect(&r,0,g_status.horizon_y,639,64);
  vswr_mode(vdi_handle,MD_REPLACE);
  vsf_interior(vdi_handle,FIS_SOLID);
  set_fill_color(COLOR_BLUE);
  FillRect(&r,qd->gray);
}

/* Ghidra address 0x00017eae: lay_mine */

void lay_mine(tube,sub,x10,y10,tube_no)
TubeSlot *tube;
Sub *sub;
int x10;
int y10;
int tube_no;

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

/* Ghidra address 0x00017fe8: draw_tube_button */
/* Tube number, or M for a tube loaded with a mine */

void draw_tube_button(tp,tube)
TubePanel *tp;
int tube;

{
  char tubes_str [10];
  
  SetPort(port_panel);
  EraseRect(tube_rects + tube);
  MoveTo(tube_rects[tube].left + 9,tube_rects[tube].bottom + -1);
  if (tp->tubes[tube].is_mine == LOAD_TORPEDO) {
    DrawNumber(tube,tubes_str);
    DrawString(tubes_str);
  }
  else {
    if (tube == 10) {
      MoveTo(tube_rects[10].left + 3,tube_rects[10].bottom + -1);
    }
    DrawChar('M');
  }
}

/* Ghidra address 0x000180c8: draw_mines_left */
/* MINES LEFT counter on the mine-control screen */

void draw_mines_left(sub)
Sub *sub;

{
  char mines_str [10];
  
  if (g_periscope_mode == VIEW_BRIDGE) {
    SetPort(port_mine_control);
    EraseRect(&mines_left_rect);
    MoveTo(mines_left_rect.left,mines_left_rect.bottom);
    DrawNumber((char)sub->mines,mines_str);
    DrawString(mines_str);
  }
}

/* Ghidra address 0x00018134: redraw_mines_left */
/* Select the mine-control port and redraw its MINES LEFT counter */
void redraw_mines_left(sub)
Sub *sub;

{
  SetPort(port_mine_control);
  draw_mines_left(sub);
}

/* Ghidra address 0x00018154: draw_sky */
/* Fill the upper part of the view, differently by day and by night */

void draw_sky()

{
  Rect r;
  
  SetRect(&r,0,0,639,g_status.horizon_y + -1);
  if (g_status.daytime == NIGHT_TIME) {
    vswr_mode(vdi_handle,MD_REPLACE);
    vsf_interior(vdi_handle,FIS_SOLID);
    set_fill_color(COLOR_BLACK);
    FillRect(&r,qd->black);
  }
  else {
    vswr_mode(vdi_handle,MD_REPLACE);
    vsf_interior(vdi_handle,FIS_SOLID);
    vsf_color(vdi_handle,COLOR_WHITE);
    FillRect(&r,qd->gray);
    vswr_mode(vdi_handle,MD_TRANS);
    vsf_interior(vdi_handle,FIS_PATTERN);
    vsf_style(vdi_handle,PAT_SHADE_4);
    set_fill_color(COLOR_BLUE);
    FillRect(&r,qd->gray);
  }
}

/* Ghidra address 0x0001829a: alert */
/* form_alert with [3][text][OK] */

void alert(text)
char *text;

{
  char alert_str [255];
  
  strcpy(alert_str,"[3][");
  strcat(alert_str,text);
  strcat(alert_str,"][OK]");
  form_alert(1,alert_str);
}

/* Ghidra address 0x000182e6: init_sin_table */
/* Quarter-wave sine table x 10000 at 0x1CFA8 */

void init_sin_table()

{
  sin_table[0] = 0;
  sin_table[1] = 174;
  sin_table[2] = 348;
  sin_table[3] = 523;
  sin_table[4] = 697;
  sin_table[5] = 871;
  sin_table[6] = 1045;
  sin_table[7] = 1218;
  sin_table[8] = 1391;
  sin_table[9] = 1564;
  sin_table[10] = 1736;
  sin_table[0xb] = 1908;
  sin_table[0xc] = 2079;
  sin_table[0xd] = 2249;
  sin_table[0xe] = 2419;
  sin_table[0xf] = 2588;
  sin_table[0x10] = 2756;
  sin_table[0x11] = 2923;
  sin_table[0x12] = 3090;
  sin_table[0x13] = 3255;
  sin_table[0x14] = 3420;
  sin_table[0x15] = 3583;
  sin_table[0x16] = 3746;
  sin_table[0x17] = 3907;
  sin_table[0x18] = 4067;
  sin_table[0x19] = 4226;
  sin_table[0x1a] = 4383;
  sin_table[0x1b] = 4539;
  sin_table[0x1c] = 4694;
  sin_table[0x1d] = 4848;
  sin_table[0x1e] = 4999;
  sin_table[0x1f] = 5150;
  sin_table[0x20] = 5299;
  sin_table[0x21] = 5446;
  sin_table[0x22] = 5591;
  sin_table[0x23] = 5735;
  sin_table[0x24] = 5877;
  sin_table[0x25] = 6018;
  sin_table[0x26] = 6156;
  sin_table[0x27] = 6293;
  sin_table[0x28] = 6427;
  sin_table[0x29] = 6560;
  sin_table[0x2a] = 6691;
  sin_table[0x2b] = 6819;
  sin_table[0x2c] = 6946;
  sin_table[0x2d] = 7071;
  sin_table[0x2e] = 7193;
  sin_table[0x2f] = 7313;
  sin_table[0x30] = 7431;
  sin_table[0x31] = 7547;
  sin_table[0x32] = 7660;
  sin_table[0x33] = 7771;
  sin_table[0x34] = 7880;
  sin_table[0x35] = 7986;
  sin_table[0x36] = 8090;
  sin_table[0x37] = 8191;
  sin_table[0x38] = 8290;
  sin_table[0x39] = 8386;
  sin_table[0x3a] = 8480;
  sin_table[0x3b] = 8571;
  sin_table[0x3c] = 8660;
  sin_table[0x3d] = 8746;
  sin_table[0x3e] = 8829;
  sin_table[0x3f] = 8910;
  sin_table[0x40] = 8987;
  sin_table[0x41] = 9063;
  sin_table[0x42] = 9135;
  sin_table[0x43] = 9205;
  sin_table[0x44] = 9271;
  sin_table[0x45] = 9335;
  sin_table[0x46] = 9396;
  sin_table[0x47] = 9455;
  sin_table[0x48] = 9510;
  sin_table[0x49] = 9563;
  sin_table[0x4a] = 9612;
  sin_table[0x4b] = 9659;
  sin_table[0x4c] = 9702;
  sin_table[0x4d] = 9743;
  sin_table[0x4e] = 9781;
  sin_table[0x4f] = 9816;
  sin_table[0x50] = 9848;
  sin_table[0x51] = 9876;
  sin_table[0x52] = 9902;
  sin_table[0x53] = 9925;
  sin_table[0x54] = 9945;
  sin_table[0x55] = 9961;
  sin_table[0x56] = 9975;
  sin_table[0x57] = 9986;
  sin_table[0x58] = 9993;
  sin_table[0x59] = 9998;
  sin_table[0x5a] = 10000;
}

/* Ghidra address 0x000185be: mission_tick */
/* Clock, time limit, rescue and return-to-allied-waters checks */

void mission_tick(gs)
GameState *gs;

{
  int deadline;
  int tmp;
  Terrain terrain;
  Rect screen;
  bool reload;
  int quadrant;
  int last_tick;
  int now;
  bool before_deadline;
  
  g_last_tick = TickCount();
  last_tick = g_last_tick;
  do {
    while (g_status.sub_afloat != SUB_AFLOAT) {
      if (g_status.sub_afloat == SUB_LOST) {
        show_sub_lost(gs);
        xbios(Giaccess,psg_mixer,0x87);
        reload = confirm_new_game(gs);
        if (!reload) {
          xbios(Giaccess,psg_mixer,0x87);
          restore_palette();
          v_clsvwk(vdi_handle);
          appl_exit();
          exit(0);
        }
        else {
          rsrc_free();
          load_resource_file("gatorsc.rsc");
          init_dialog_states();
          SetRect(&screen,0,0,639,199);
          EraseRect(&screen);
          DrawMenuBar();
          g_status.sub_afloat = SUB_AFLOAT;
          redraw_all(gs);
          g_condition.hull_damage = 0;
          loadout_dialog(gs);
          draw_torpedo_count(&(gs->sub).tube_panel);
          draw_mines_left(&gs->sub);
        }
      }
    }
    now = TickCount();
    if (now - last_tick < 21) {
      g_ship_dt = g_status.time_scale * (now - last_tick);
    }
    else {
      g_ship_dt = g_status.time_scale * 20;
    }
    g_status.alarm_cooldown = g_status.alarm_cooldown - g_ship_dt;
    g_status.attack_cooldown = g_status.attack_cooldown - g_ship_dt;
    g_status.detection = g_status.detection - (now - last_tick);
    if (((14 < (char)(gs->sub).mission.hours) && !(gs->sub).mission.accomplished) &&
       (g_status.suspended == GAME_RUNNING)) {
      tmp = g_progress.mission_clock + (now - last_tick);
                    /* The compiler parks the old clock value in the stack slot of quadrant for the
                       deadline test; quadrant itself is only set further down */
      quadrant = g_progress.mission_clock;
      deadline = (char)(gs->sub).mission.hours * 3600;
      before_deadline = g_progress.mission_clock <= deadline;
      g_progress.mission_clock = tmp;
      if ((before_deadline) && (deadline < tmp)) {
        alert("Your mission time has expired.");
        DisableItem(menu_reports,4);
      }
    }
    last_tick = now;
    if (((((gs->sub).x10 / 5000 + 1 + (3 - (gs->sub).y10 / 5000) * 5 ==
           (char)(gs->sub).mission.target_quadrant) &&
         ((gs->sub).mission.category == MISSION_RESCUE)) &&
        (((gs->sub).depth.value < 1500 && (g_progress.task_done == TASK_IN_PROGRESS)))) &&
       ((tmp = (char)(gs->sub).mission.hours, tmp < 15 ||
        (g_progress.mission_clock < tmp * 3600)))) {
      terrain = island_at((gs->sub).x / 727 + 22,(gs->sub).y / 1590);
      if (terrain == TERRAIN_SHOAL) {
        g_progress.task_done = TASK_DONE;
        alert("Rescue successful. ");
        alert("Return to allied area");
      }
    }
    if ((g_progress.task_done != TASK_IN_PROGRESS) && !(gs->sub).mission.accomplished) {
      quadrant = (gs->sub).x10 / 5000 + 1 + (3 - (gs->sub).y10 / 5000) * 5;
      if ((quadrant == 1) || (((quadrant == 2 || (quadrant == 6)) || (quadrant == 7)))) {
        tmp = (char)(gs->sub).mission.hours;
        if ((g_progress.mission_clock < tmp * 3600) || (tmp < 15)) {
          mission_complete(gs);
        }
      }
    }
    handle_event(gs);
    game_tick(gs);
  } while( true );
}

/* Ghidra address 0x000189d2: update_gauges */
/* Depth, speed and heading dials, battery and fuel bars, oxygen */

void update_gauges(sub)
Sub *sub;

{
  if (g_status.damaged_systems[SYS_DEPTH_GAUGE] == SYSTEM_INTACT) {
    draw_dial_needle(&sub->depth);
    draw_dial_value(&sub->depth);
  }
  if (g_status.damaged_systems[SYS_SPEED_GAUGE] == SYSTEM_INTACT) {
    draw_dial_needle(&sub->speed);
    draw_dial_value(&sub->speed);
  }
  if (g_status.damaged_systems[SYS_HEADING_GAUGE] == SYSTEM_INTACT) {
    draw_dial_needle(&sub->heading);
    draw_dial_value(&sub->heading);
  }
  update_level_readout(&sub->battery);
  update_level_readout(&sub->fuel);
  draw_oxygen_gauge(&sub->oxygen);
}

/* Ghidra address 0x00018a80: draw_dial_value */

void draw_dial_value(d)
Dial *d;

{
  if (d->value / 100 != d->shown_value / 100) {
    SetPort(port_instruments);
    EraseRect(&d->text_rect);
    draw_dial_digits(d);
    d->shown_value = d->value;
  }
}

/* Ghidra address 0x00018ae6: draw_dial_needle */

void draw_dial_needle(d)
Dial *d;

{
  int degrees;
  int degrees_00;
  
  degrees = (d->needle_value * 360) / d->max + 270;
  degrees_00 = (d->value * 360) / d->max + 270;
  if (degrees != degrees_00) {
    SetPort(port_panel);
    vswr_mode(vdi_handle,MD_XOR);
    draw_needle(d->x,d->y,d->needle_length,degrees_00);
    draw_needle(d->x,d->y,d->needle_length,degrees);
    d->needle_value = d->value;
  }
}

/* Ghidra address 0x00018bb8: update_level_readout */
/* Battery or fuel: redraw the figure and lamp when value / 1000 changes */

void update_level_readout(g)
LevelGauge *g;

{
  if (g->value / 1000 != g->shown_value / 1000) {
    SetPort(port_panel);
    EraseRect(&g->bar_rect);
    draw_level_readout(g);
    g->shown_value = g->value;
  }
}

/* Ghidra address 0x00018c22: about_dialog */
void about_dialog()

{
  int exit_object;
  Dialog *dlg_mem;
  
  dlg_mem = open_dialog(TREE_ABOUT);
  /* The original passes a null pointer here (clr.l -(a7)); do_dialog does not read it */
  do_dialog((Dialog *)0x0,&exit_object);
  close_dialog(dlg_mem);
}

/* Ghidra address 0x00018c5c: level_dialog */
/* Select Level, 0-9 into 0x1BACA */

int level_dialog()

{
  int exit_obj;
  short w;
  short h;
  short y;
  short x;
  int obj;
  OBJECT *ob;
  int selected;
  OBJECT *tree;
  
  rsrc_gaddr(R_TREE,1,&tree);
  form_center(tree,&x,&y,&w,&h);
  form_dial(FMD_START,0,0,0,0,x,y,w,h);
  objc_draw(tree,0,10,x,y,w,h);
  exit_obj = form_do(tree,0);
  level_choice = exit_obj;
  objc_change(tree,level_choice,0,x,y,w,h,0,0);
  form_dial(FMD_FINISH,0,0,0,0,x,y,w,h);
  if (level_choice == 9) {
    update_pending = UPDATE_REQUESTED;
    return 0;
  }
  if (level_choice != 8) {
    update_pending = UPDATE_REQUESTED;
    return 1;
  }
  obj = tree->ob_head;
  exit_obj = obj;
  for (; ob = tree + exit_obj, obj <= tree->ob_tail; obj = obj + 1) {
    if ((ob->ob_state & 1) != 0) {
      selected = obj;
    }
    exit_obj = ob->ob_next;
  }
  if (1 < selected) {
    switch(selected) {
    case 2:
      g_status.level = LEVEL_0;
      break;
    case 3:
      g_status.level = LEVEL_5;
      break;
    case 4:
      g_status.level = LEVEL_6;
      break;
    case 5:
      g_status.level = LEVEL_7;
      break;
    case 6:
      g_status.level = LEVEL_8;
      break;
    case 7:
      g_status.level = LEVEL_9;
      break;
    case 8:
      break;
    case 9:
      break;
    case 10:
      g_status.level = LEVEL_1;
      break;
    case 0xb:
      g_status.level = LEVEL_2;
      break;
    case 0xc:
      g_status.level = LEVEL_3;
      break;
    case 0xd:
      g_status.level = LEVEL_4;
    }
  }
  update_pending = UPDATE_REQUESTED;
  return 1;
}

/* Ghidra address 0x00018eee: show_target_book */
/* Ship identification book: PT Boat, Destroyer, Freighter, Troop Carrier, Tanker, Subtender */

void show_target_book()

{
  int key_status;
  short key;
  Rect r;
  GrafPort *port;
  
  HideCursor();
  GetPort(&port);
  SetPort(screen_port);
  SetRect(&r,0,0,639,199);
  EraseRect(&r);
  MoveTo(265,10);
  DrawString("Target Book");
  SetRect(&r,view_pictures[VIEW_PT_090].frame.left,view_pictures[VIEW_PT_090].frame.top + 20,
          view_pictures[VIEW_PT_090].frame.right,view_pictures[VIEW_PT_090].frame.bottom + 20);
  DrawPicture(view_pictures + VIEW_PT_090,&r);
  MoveTo(12,50);
  DrawString("PT Boat");
  SetRect(&r,view_pictures[VIEW_DESTROYER_090].frame.left + 300,view_pictures[VIEW_DESTROYER_090].frame.top + 16,
          view_pictures[VIEW_DESTROYER_090].frame.right + 300,view_pictures[VIEW_DESTROYER_090].frame.bottom + 16);
  DrawPicture(view_pictures + VIEW_DESTROYER_090,&r);
  MoveTo(320,50);
  DrawString("Destroyer");
  SetRect(&r,view_pictures[VIEW_FREIGHTER_090].frame.left,view_pictures[VIEW_FREIGHTER_090].frame.top + 84,
          view_pictures[VIEW_FREIGHTER_090].frame.right / 2,view_pictures[VIEW_FREIGHTER_090].frame.bottom / 2 + 84);
  DrawPicture(view_pictures + VIEW_FREIGHTER_090,&r);
  MoveTo(12,115);
  DrawString("Freighter");
  SetRect(&r,view_pictures[VIEW_TROOP_CARRIER_090].frame.left + 320,view_pictures[VIEW_TROOP_CARRIER_090].frame.top + 81,
          view_pictures[VIEW_TROOP_CARRIER_090].frame.right / 2 + 320,
          view_pictures[VIEW_TROOP_CARRIER_090].frame.bottom / 2 + 81);
  DrawPicture(view_pictures + VIEW_TROOP_CARRIER_090,&r);
  MoveTo(320,115);
  DrawString("Troop Carrier");
  SetRect(&r,view_pictures[VIEW_TANKER_090].frame.left,view_pictures[VIEW_TANKER_090].frame.top + 147,
          view_pictures[VIEW_TANKER_090].frame.right / 2,view_pictures[VIEW_TANKER_090].frame.bottom / 2 + 147);
  DrawPicture(view_pictures + VIEW_TANKER_090,&r);
  MoveTo(12,180);
  DrawString("Tanker");
  SetRect(&r,view_pictures[VIEW_SUB_TENDER_090].frame.left + 320,view_pictures[VIEW_SUB_TENDER_090].frame.top + 152,
          view_pictures[VIEW_SUB_TENDER_090].frame.right / 2 + 320,
          view_pictures[VIEW_SUB_TENDER_090].frame.bottom / 2 + 152);
  DrawPicture(view_pictures + VIEW_SUB_TENDER_090,&r);
  MoveTo(320,180);
  DrawString("Subtender");
  key = 0;
  while (key == 0) {
    key_status = gemdos(Cconis);
    key = key_status;
  }
  SetRect(&r,0,0,640,200);
  EraseRect(&r);
  DrawMenuBar();
  HiliteMenu(MENU_DESK);
  update_pending = UPDATE_REQUESTED;
  SetPort(port);
  ShowCursor();
}

/* Ghidra address 0x00019346: show_history */
/* Page through the text file H */

void show_history()

{
  int key_status;
  int fd;
  Rect r;
  short key;
  char *mem;
  GrafPort *port;
  
  HideCursor();
  mem = (char *)malloc(0xeca);
  GetPort(&port);
  SetPort(screen_port);
  SetRect(&r,0,0,639,199);
  EraseRect(&r);
  MoveTo(3,20);
  FSOpen("H",0,&fd);
  FSRead(fd,0xeca,mem);
  show_text_page(mem);
  FSClose(fd);
  key = 0;
  while (key == 0) {
    key_status = gemdos(Cconis);
    key = key_status;
  }
  EraseRect(&r);
  DrawMenuBar();
  HiliteMenu(MENU_DESK);
  update_pending = UPDATE_REQUESTED;
  SetPort(port);
  free(mem);
  ShowCursor();
}

/* Ghidra address 0x0001945e: mission_time_alert */
/* Mission time: total limit, elapsed, left */

void mission_time_alert(gs)
GameState *gs;

{
  char alert_str [500];
  char time_left_str [99];
  char elapsed_time_str [99];
  char total_time_str [99];
  
  DrawNumber((char)(gs->sub).mission.hours,total_time_str);
  DrawNumber(g_progress.mission_clock / 3600,elapsed_time_str);
  DrawNumber((char)(gs->sub).mission.hours - g_progress.mission_clock / 3600,
             time_left_str);
  strcpy(alert_str,"[0][Mission Time|");
  strcat(alert_str,"Total Limit  ");
  strcat(alert_str,total_time_str);
  strcat(alert_str," min");
  strcat(alert_str,"|");
  strcat(alert_str,"Time elapsed ");
  strcat(alert_str,elapsed_time_str);
  strcat(alert_str," min");
  strcat(alert_str,"|");
  strcat(alert_str,"Time Left    ");
  strcat(alert_str,time_left_str);
  strcat(alert_str," min");
  strcat(alert_str,"][OK]");
  form_alert(1,alert_str);
}

/* Ghidra address 0x000195c2: show_text_page */
/* Text page with 'press a key to continue' */

int show_text_page(text)
char *text;

{
  int ret;
  Rect r;
  int line_count;
  short key;
  short abort_key;
  Point pt;
  
  line_count = 0;
  key = 0;
  abort_key = 0;
  while( true ) {
    if (*text == 0) {
      MoveTo(215,195);
      DrawString("[press a key to continue]");
      return 0;
    }
    ret = gemdos(Cconis);
    abort_key = ret;
    if (abort_key != 0) break;
    GetPen(&pt);
    if (*text == '\n') {
      MoveTo(3,pt.v + 10);
      line_count = line_count + 1;
      if (0x10 < line_count) {
        MoveTo(140,195);
        DrawString("[press a key to continue or esc to exit]");
        line_count = 0;
        key = 0;
        while (key == 0) {
          ret = gemdos(Cconis);
          key = ret;
        }
        ret = gemdos(Crawcin);
        if ((char)ret == '\x1b') {
          return 1;
        }
        SetRect(&r,0,0,639,199);
        EraseRect(&r);
        MoveTo(3,20);
      }
    }
    else if (*text != 0xd) {
      DrawChar(*text);
    }
    text = text + 1;
  }
  return 1;
}

/* Ghidra address 0x0001972c: ask_date */
/* Please enter the month and day */

void ask_date()

{
  char month_tens;
  char month_ones;
  char day_tens;
  char day_ones;
  int value;
  Rect r;
  char str [5];
  
  SetPort(screen_port);
  do {
    MoveTo(180,75);
    DrawString("Please enter the month and day");
    MoveTo(270,90);
    DrawChar('_');
    DrawChar('_');
    DrawChar('/');
    DrawChar('_');
    DrawChar('_');
    do {
      do {
        value = gemdos(Crawcin);
        month_tens = value;
      } while ((_ctype[month_tens + 1] & _N) == _NONE);
    } while ('1' < month_tens);
    MoveTo(270,90);
    DrawChar(month_tens);
    DrawChar('_');
    DrawChar('/');
    DrawChar('_');
    DrawChar('_');
    do {
      do {
        value = gemdos(Crawcin);
        month_ones = value;
      } while ((_ctype[month_ones + 1] & _N) == _NONE);
    } while ((month_tens != '0') && ((month_tens != '1' || ('2' < month_ones))));
    MoveTo(270,90);
    DrawChar(month_tens);
    DrawChar(month_ones);
    DrawChar('/');
    DrawChar('_');
    DrawChar('_');
    do {
      do {
        value = gemdos(Crawcin);
        day_tens = value;
      } while ((_ctype[day_tens + 1] & _N) == _NONE);
    } while ('3' < day_tens);
    MoveTo(270,90);
    DrawChar(month_tens);
    DrawChar(month_ones);
    DrawChar('/');
    DrawChar(day_tens);
    DrawChar('_');
    do {
      do {
        value = gemdos(Crawcin);
        day_ones = value;
      } while ((_ctype[day_ones + 1] & _N) == _NONE);
    } while ((day_tens == '3') && ('1' < day_ones));
    MoveTo(270,90);
    DrawChar(month_tens);
    DrawChar(month_ones);
    DrawChar('/');
    DrawChar(day_tens);
    DrawChar(day_ones);
    MoveTo(240,130);
    DrawString("Correct (Y/N) ?");
    while( true ) {
      value = gemdos(Crawcin);
      if ((char)value == 'n') break;
      if ((char)value == 'y') {
        str[4] = 0;
        str[0] = month_tens;
        str[1] = month_ones;
        str[2] = day_tens;
        str[3] = day_ones;
        value = parse_number(str);
        g_date = value;
        return;
      }
    }
    SetRect(&r,0,0,640,200);
    EraseRect(&r);
  } while( true );
}

/* Ghidra address 0x00019af4: parse_number */
/* Decimal digits to int */

int parse_number(s)
char *s;

{
  int value;
  int i;
  
  value = 0;
  for (i = 0; ('/' < s[i] && (s[i] < ':')); i = i + 1) {
    value = s[i] + value * 10 + -0x30;
  }
  return value;
}

/* Ghidra address 0x00019b54: sub_settings_dialog */
/* Submarine Settings (tree 10). Bug: Turn Rate Medium/Fast swapped */

void sub_settings_dialog()

{
  /* Declared in the original's frame order (Lattice C allocates from -4(a6) down): x at -2(a6) ...
     selected_count at -0xca(a6). The walk below collects up to 43 entries into selected[40], so
     selected[40..42] overwrite last_obj, first_obj and i, which is what ends the walk in the
     original. With another order the overflow hits other variables and the dialog stores other
     settings. */
  short x;
  short y;
  short h;
  short w;
  OBJECT *tree;
  short exit_button;
  OBJECT *box;
  OBJECT *child_ob;
  int i;
  int first_obj;
  int last_obj;
  int selected [40];
  int child;
  int selected_count;
  int exit_obj;

  selected_count = 0;
  rsrc_gaddr(R_TREE,10,&tree);
  form_center(tree,&x,&y,&w,&h);
  form_dial(FMD_START,0,0,0,0,x,y,w,h);
  objc_draw(tree,0,10,x,y,w,h);
  exit_obj = form_do(tree,0);
  exit_button = exit_obj;
  objc_change(tree,exit_button,0,x,y,w,h,0,0);
  form_dial(FMD_FINISH,0,0,0,0,x,y,w,h);
  if ((exit_button != 1) && (exit_button == 2)) {
    i = tree->ob_head;
    first_obj = i;
    last_obj = tree->ob_tail;
    box = tree + i;
    for (; i <= last_obj; i = i + 1) {
      child = box->ob_head;
      if (child != -1) {
        for (; child <= box->ob_tail; child = child + 1) {
          child_ob = tree + child;
          if ((child_ob->ob_state & 1) != 0) {
            selected[selected_count] = child;
            selected_count = selected_count + 1;
          }
        }
      }
      box = tree + box->ob_next;
    }
    for (i = 0; i < 12; i = i + 1) {
      if (4 < selected[i]) {
        switch(selected[i]) {
        case 5:
          g_sub_settings.hull_strength = 1;
          break;
        case 6:
          g_sub_settings.hull_strength = 2;
          break;
        case 7:
          g_sub_settings.hull_strength = 3;
          break;
        case 8:
          break;
        case 9:
          break;
        case 10:
          g_sub_settings.diesel_depth = 1;
          break;
        case 0xb:
          g_sub_settings.diesel_depth = 2;
          break;
        case 0xc:
          g_sub_settings.diesel_depth = 3;
          break;
        case 0xd:
          break;
        case 0xe:
          break;
        case 0xf:
          g_sub_settings.oxygen = 1;
          break;
        case 0x10:
          g_sub_settings.oxygen = 2;
          break;
        case 0x11:
          g_sub_settings.oxygen = 3;
          break;
        case 0x12:
          break;
        case 0x13:
          break;
        case 0x14:
          g_sub_settings.fuel = 1;
          break;
        case 0x15:
          g_sub_settings.fuel = 2;
          break;
        case 0x16:
          g_sub_settings.fuel = 3;
          break;
        case 0x17:
          break;
        case 0x18:
          break;
        case 0x19:
          g_sub_settings.dive_rate = 1;
          break;
        case 0x1a:
          g_sub_settings.dive_rate = 2;
          break;
        case 0x1b:
          g_sub_settings.dive_rate = 3;
          break;
        case 0x1c:
          break;
        case 0x1d:
          break;
        case 0x1e:
          g_sub_settings.turn_rate = 1;
          break;
        case 0x1f:
          g_sub_settings.turn_rate = 3;
          break;
        case 0x20:
          g_sub_settings.turn_rate = 2;
          break;
        case 0x21:
          break;
        case 0x22:
          break;
        case 0x23:
          g_sub_settings.acceleration = 1;
          break;
        case 0x24:
          g_sub_settings.acceleration = 2;
          break;
        case 0x25:
          g_sub_settings.acceleration = 3;
          break;
        case 0x26:
          break;
        case 0x27:
          break;
        case 0x28:
          break;
        case 0x29:
          break;
        case 0x2a:
          break;
        case 0x2b:
          break;
        case 0x2c:
          g_sub_settings.battery = 1;
          break;
        case 0x2d:
          g_sub_settings.battery = 2;
          break;
        case 0x2e:
          g_sub_settings.battery = 3;
        }
      }
    }
  }
  update_pending = UPDATE_REQUESTED;
}

/* Ghidra address 0x00019f52: ship_settings_dialog */
/* Ship Settings (tree 11). Bug: Tanker battle speed writes the PT Boat byte */

void ship_settings_dialog()

{
  int exit_obj;
  int selected_count;
  int child;
  int selected [100];
  int last_obj;
  int first_obj;
  int i;
  OBJECT *child_ob;
  OBJECT *box;
  short exit_button;
  OBJECT *tree;
  short w;
  short h;
  short y;
  short x;
  
  selected_count = 0;
  rsrc_gaddr(R_TREE,0xb,&tree);
  form_center(tree,&x,&y,&w,&h);
  form_dial(FMD_START,0,0,0,0,x,y,w,h);
  objc_draw(tree,0,10,x,y,w,h);
  exit_obj = form_do(tree,0);
  exit_button = exit_obj;
  objc_change(tree,exit_button,0,x,y,w,h,0,0);
  form_dial(FMD_FINISH,0,0,0,0,x,y,w,h);
  g_ship_settings.aggressive[0] = 0;
  g_ship_settings.aggressive[1] = 0;
  g_ship_settings.aggressive[2] = 0;
  g_ship_settings.aggressive[3] = 0;
  g_ship_settings.aggressive[4] = 0;
  if ((exit_button != 44) && (exit_button == 43)) {
    i = tree->ob_head;
    first_obj = i;
    last_obj = tree->ob_tail;
    box = tree + i;
    for (; i <= last_obj; i = i + 1) {
      child = box->ob_head;
      if (child != -1) {
        for (; child <= box->ob_tail; child = child + 1) {
          child_ob = tree + child;
          if ((tree[child].ob_state & 1) != 0) {
            selected[selected_count] = child;
            selected_count = selected_count + 1;
          }
        }
      }
      box = tree + box->ob_next;
    }
    for (i = 0; i < selected_count; i = i + 1) {
      if (6 < selected[i]) {
        switch(selected[i]) {
        case 7:
          g_ship_settings.battle_speed[0] = 8;
          break;
        case 8:
          g_ship_settings.battle_speed[0] = 15;
          break;
        case 9:
          g_ship_settings.battle_speed[0] = 30;
          break;
        case 10:
          break;
        case 0xb:
          g_ship_settings.battle_speed[1] = 8;
          break;
        case 0xc:
          g_ship_settings.battle_speed[1] = 15;
          break;
        case 0xd:
          g_ship_settings.battle_speed[1] = 30;
          break;
        case 0xe:
          break;
        case 0xf:
          g_ship_settings.battle_speed[2] = 8;
          break;
        case 0x10:
          g_ship_settings.battle_speed[2] = 15;
          break;
        case 0x11:
          g_ship_settings.battle_speed[2] = 30;
          break;
        case 0x12:
          break;
        case 0x13:
          g_ship_settings.battle_speed[3] = 8;
          break;
        case 0x14:
          g_ship_settings.battle_speed[3] = 15;
          break;
        case 0x15:
          g_ship_settings.battle_speed[3] = 30;
          break;
        case 0x16:
          break;
        case 0x17:
          g_ship_settings.battle_speed[0] = 8;
          break;
        case 0x18:
          g_ship_settings.battle_speed[0] = 15;
          break;
        case 0x19:
          g_ship_settings.battle_speed[0] = 30;
          break;
        case 0x1a:
          g_ship_settings.aggressive[0] = 0xff;
          break;
        case 0x1b:
          g_ship_settings.aggressive[1] = 0xff;
          break;
        case 0x1c:
          g_ship_settings.aggressive[2] = 0xff;
          break;
        case 0x1d:
          g_ship_settings.aggressive[3] = 0xff;
          break;
        case 0x1e:
          g_ship_settings.aggressive[4] = 0xff;
          break;
        case 0x1f:
          break;
        case 0x20:
          break;
        case 0x21:
          g_ship_settings.turn_rate = 2;
          break;
        case 0x22:
          g_ship_settings.turn_rate = 3;
          break;
        case 0x23:
          g_ship_settings.turn_rate = 1;
          break;
        case 0x24:
          break;
        case 0x25:
          break;
        case 0x26:
          g_ship_settings.cruise_speed = 10;
          break;
        case 0x27:
          g_ship_settings.cruise_speed = 24;
          break;
        case 0x28:
          g_ship_settings.cruise_speed = 8;
        }
      }
    }
  }
  update_pending = UPDATE_REQUESTED;
}

/* Ghidra address 0x0001a366: loadout_dialog */
/* Torpedo:mine 24:0 23:2 22:4 21:6 20:8 19:10 into state 0x1D2 / 0xF2. Sets the mine store
   outright, ignoring mines already loaded in tubes; Cancel keeps the old mix */

void loadout_dialog(gs)
GameState *gs;

{
  int exit_obj;
  short choice;
  int selected;
  int obj;
  OBJECT *o;
  OBJECT *tree;
  short w;
  short h;
  short y;
  short x;
  
  rsrc_gaddr(R_TREE,0xc,&tree);
  form_center(tree,&x,&y,&w,&h);
  form_dial(FMD_START,0,0,0,0,x,y,w,h);
  objc_draw(tree,0,10,x,y,w,h);
  exit_obj = form_do(tree,0);
  choice = exit_obj;
  objc_change(tree,choice,0,x,y,w,h,0,0);
  form_dial(FMD_FINISH,0,0,0,0,x,y,w,h);
  if ((choice != 9) && (choice == 5)) {
    obj = tree->ob_head;
    exit_obj = obj;
    for (; o = tree + exit_obj, obj <= tree->ob_tail; obj = obj + 1) {
      if ((o->ob_state & 1) != 0) {
        selected = obj;
      }
      exit_obj = o->ob_next;
    }
    if (0 < selected) {
      switch(selected) {
      case 1:
        (gs->sub).tube_panel.torpedoes = 23;
        (gs->sub).mines = 2;
        break;
      case 2:
        (gs->sub).tube_panel.torpedoes = 22;
        (gs->sub).mines = 4;
        break;
      case 3:
        (gs->sub).tube_panel.torpedoes = 20;
        (gs->sub).mines = 8;
        break;
      case 4:
        (gs->sub).tube_panel.torpedoes = 19;
        (gs->sub).mines = 10;
        break;
      case 5:
        break;
      case 6:
        (gs->sub).tube_panel.torpedoes = 21;
        (gs->sub).mines = 6;
        break;
      case 7:
        (gs->sub).tube_panel.torpedoes = 24;
        (gs->sub).mines = 0;
      }
    }
  }
  update_pending = UPDATE_REQUESTED;
}

/* Ghidra address 0x0001a5b8: island_at */
/* Terrain at a point on the map, from the colour of the map picture P.1 there: colour 3
   TERRAIN_SHOAL (the shallows round an island: the sub runs aground, ships steer away, rescues
   happen here), 0 TERRAIN_LAND (the sub is lost), 1/2 TERRAIN_WATER */

Terrain island_at(x,y)
int x;
int y;

{
  Terrain terrain;
  short index;
  short pel;
  
  xbios(Setscreen,pic_map_screen.fd_addr,-1,-1);
  v_get_pixel(vdi_handle,x + 248,y + 70,&pel,&index);
  xbios(Setscreen,phys_screen,-1,-1);
  if (index == 3) {
    terrain = TERRAIN_SHOAL;
  }
  if (index == 2) {
    terrain = TERRAIN_WATER;
  }
  if (index == 1) {
    terrain = TERRAIN_WATER;
  }
  if (index == 0) {
    terrain = TERRAIN_LAND;
  }
  return terrain;
}

/* Ghidra address 0x0001a662: draw_patrol_chart */
/* Patrol area chart with islands and traces */

void draw_patrol_chart()

{
  Rect r;
  Rect r2;
  
  SetRect(&r,0,0,19,129);
  SetRect(&r2,248,70,268,199);
  CopyBits(&pic_map_screen,&r,&r2);
  SetRect(&r,371,0,391,129);
  SetRect(&r2,619,70,639,199);
  CopyBits(&pic_map_screen,&r,&r2);
  SetRect(&r,20,1,370,128);
  vswr_mode(vdi_handle,MD_REPLACE);
  vsf_interior(vdi_handle,FIS_SOLID);
  set_fill_color(COLOR_BLUE);
  FillRect(&r,qd->black);
  vsl_color(vdi_handle,COLOR_WHITE);
  vsl_type(vdi_handle,USERLINE);
  vsl_udsty(vdi_handle,0xaaaa);
  MoveTo(20,32);
  LineTo(370,32);
  MoveTo(20,64);
  LineTo(370,64);
  MoveTo(20,96);
  LineTo(370,96);
  MoveTo(20,128);
  LineTo(370,128);
  vsl_type(vdi_handle,SOLID);
  MoveTo(0,0);
  LineTo(391,0);
  MoveTo(90,1);
  LineTo(90,128);
  MoveTo(160,1);
  LineTo(160,128);
  MoveTo(230,1);
  LineTo(230,128);
  MoveTo(300,1);
  LineTo(300,128);
  MoveTo(370,1);
  LineTo(370,128);
  MoveTo(440,1);
  LineTo(440,128);
  SetRect(&r,chart_pictures[CHART_ISLAND_Q16].frame.left + 37,chart_pictures[CHART_ISLAND_Q16].frame.top + 8,
          chart_pictures[CHART_ISLAND_Q16].frame.right / 2 + 37,
          chart_pictures[CHART_ISLAND_Q16].frame.bottom / 2 + 8);
  DrawPicture(chart_pictures + CHART_ISLAND_Q16,&r);
  SetRect(&r,chart_pictures[CHART_ISLAND_Q18].frame.left + 178,chart_pictures[CHART_ISLAND_Q18].frame.top + 6,
          chart_pictures[CHART_ISLAND_Q18].frame.right / 2 + 178,
          chart_pictures[CHART_ISLAND_Q18].frame.bottom / 2 + 6);
  DrawPicture(chart_pictures + CHART_ISLAND_Q18,&r);
  SetRect(&r,chart_pictures[CHART_ISLAND_Q19].frame.left + 245,chart_pictures[CHART_ISLAND_Q19].frame.top + 10,
          chart_pictures[CHART_ISLAND_Q19].frame.right / 2 + 245,
          chart_pictures[CHART_ISLAND_Q19].frame.bottom / 2 + 10);
  DrawPicture(chart_pictures + CHART_ISLAND_Q19,&r);
  SetRect(&r,chart_pictures[CHART_ISLAND_Q11].frame.left + 45,chart_pictures[CHART_ISLAND_Q11].frame.top + 42,
          chart_pictures[CHART_ISLAND_Q11].frame.right / 2 + 45,chart_pictures[CHART_ISLAND_Q11].frame.bottom / 2 + 42);
  DrawPicture(chart_pictures + CHART_ISLAND_Q11,&r);
  SetRect(&r,chart_pictures[CHART_ISLAND_Q13].frame.left + 180,chart_pictures[CHART_ISLAND_Q13].frame.top + 40,
          chart_pictures[CHART_ISLAND_Q13].frame.right / 2 + 180,
          chart_pictures[CHART_ISLAND_Q13].frame.bottom / 2 + 40);
  DrawPicture(chart_pictures + CHART_ISLAND_Q13,&r);
  SetRect(&r,chart_pictures[CHART_ISLAND_Q14].frame.left + 250,chart_pictures[CHART_ISLAND_Q14].frame.top + 40,
          chart_pictures[CHART_ISLAND_Q14].frame.right / 2 + 250,
          chart_pictures[CHART_ISLAND_Q14].frame.bottom / 2 + 40);
  DrawPicture(chart_pictures + CHART_ISLAND_Q14,&r);
  SetRect(&r,chart_pictures[CHART_ISLAND_Q6].frame.left + 35,chart_pictures[CHART_ISLAND_Q6].frame.top + 74,
          chart_pictures[CHART_ISLAND_Q6].frame.right / 2 + 35,chart_pictures[CHART_ISLAND_Q6].frame.bottom / 2 + 74);
  DrawPicture(chart_pictures + CHART_ISLAND_Q6,&r);
  SetRect(&r,chart_pictures[CHART_ISLAND_Q9].frame.left + 245,chart_pictures[CHART_ISLAND_Q9].frame.top + 72,
          chart_pictures[CHART_ISLAND_Q9].frame.right / 2 + 245,chart_pictures[CHART_ISLAND_Q9].frame.bottom / 2 + 72)
  ;
  DrawPicture(chart_pictures + CHART_ISLAND_Q9,&r);
  SetRect(&r,chart_pictures[CHART_ISLAND_Q10].frame.left + 315,chart_pictures[CHART_ISLAND_Q10].frame.top + 79,
          chart_pictures[CHART_ISLAND_Q10].frame.right / 2 + 315,chart_pictures[CHART_ISLAND_Q10].frame.bottom / 2 + 79)
  ;
  DrawPicture(chart_pictures + CHART_ISLAND_Q10,&r);
  SetRect(&r,chart_pictures[CHART_ISLAND_Q2].frame.left + 110,chart_pictures[CHART_ISLAND_Q2].frame.top + 106,
          chart_pictures[CHART_ISLAND_Q2].frame.right / 2 + 110,chart_pictures[CHART_ISLAND_Q2].frame.bottom / 2 + 106
         );
  DrawPicture(chart_pictures + CHART_ISLAND_Q2,&r);
  SetRect(&r,chart_pictures[CHART_ISLAND_Q4].frame.left + 255,chart_pictures[CHART_ISLAND_Q4].frame.top + 101,
          chart_pictures[CHART_ISLAND_Q4].frame.right / 2 + 255,chart_pictures[CHART_ISLAND_Q4].frame.bottom / 2 + 101
         );
  DrawPicture(chart_pictures + CHART_ISLAND_Q4,&r);
  SetRect(&r,chart_pictures[CHART_ISLAND_Q5].frame.left + 320,chart_pictures[CHART_ISLAND_Q5].frame.top + 108,
          chart_pictures[CHART_ISLAND_Q5].frame.right / 2 + 320,chart_pictures[CHART_ISLAND_Q5].frame.bottom / 2 + 108
         );
  DrawPicture(chart_pictures + CHART_ISLAND_Q5,&r);
}

/* Ghidra address 0x0001b01e: draw_quadrant_chart */

void draw_quadrant_chart(quadrant)
int quadrant;

{
  int i;
  Rect r;
  short centre_h;
  short centre_v;
  bool has_island;
  short port_left;
  short port_top;
  
  has_island = false;
  copy_mfdb(&screen_mfdb,&pic_main_screen,port_rects + 1);
  if (1 < quadrant) {
    switch(quadrant) {
    case 2:
      SetRect(&r,chart_pictures[CHART_ISLAND_Q2].frame.left + 40,chart_pictures[CHART_ISLAND_Q2].frame.top + 20,
              chart_pictures[CHART_ISLAND_Q2].frame.right + 40,chart_pictures[CHART_ISLAND_Q2].frame.bottom + 20);
      DrawPicture(chart_pictures + CHART_ISLAND_Q2,&r);
      has_island = true;
      break;
    case 3:
      break;
    case 4:
      SetRect(&r,chart_pictures[CHART_ISLAND_Q4].frame.left + 50,chart_pictures[CHART_ISLAND_Q4].frame.top + 10,
              chart_pictures[CHART_ISLAND_Q4].frame.right + 50,chart_pictures[CHART_ISLAND_Q4].frame.bottom + 10);
      DrawPicture(chart_pictures + CHART_ISLAND_Q4,&r);
      has_island = true;
      break;
    case 5:
      SetRect(&r,chart_pictures[CHART_ISLAND_Q5].frame.left + 40,chart_pictures[CHART_ISLAND_Q5].frame.top + 24,
              chart_pictures[CHART_ISLAND_Q5].frame.right + 40,chart_pictures[CHART_ISLAND_Q5].frame.bottom + 24);
      DrawPicture(chart_pictures + CHART_ISLAND_Q5,&r);
      has_island = true;
      break;
    case 6:
      SetRect(&r,chart_pictures[CHART_ISLAND_Q6].frame.left + 30,chart_pictures[CHART_ISLAND_Q6].frame.top + 20,
              chart_pictures[CHART_ISLAND_Q6].frame.right + 30,chart_pictures[CHART_ISLAND_Q6].frame.bottom + 20);
      DrawPicture(chart_pictures + CHART_ISLAND_Q6,&r);
      has_island = true;
      break;
    case 7:
      break;
    case 8:
      break;
    case 9:
      SetRect(&r,chart_pictures[CHART_ISLAND_Q9].frame.left + 30,chart_pictures[CHART_ISLAND_Q9].frame.top + 16,
              chart_pictures[CHART_ISLAND_Q9].frame.right + 30,chart_pictures[CHART_ISLAND_Q9].frame.bottom + 16);
      DrawPicture(chart_pictures + CHART_ISLAND_Q9,&r);
      has_island = true;
      break;
    case 10:
      SetRect(&r,chart_pictures[CHART_ISLAND_Q10].frame.left + 30,chart_pictures[CHART_ISLAND_Q10].frame.top + 30,
              chart_pictures[CHART_ISLAND_Q10].frame.right + 30,chart_pictures[CHART_ISLAND_Q10].frame.bottom + 30);
      DrawPicture(chart_pictures + CHART_ISLAND_Q10,&r);
      has_island = true;
      break;
    case 0xb:
      SetRect(&r,chart_pictures[CHART_ISLAND_Q11].frame.left + 50,chart_pictures[CHART_ISLAND_Q11].frame.top + 20,
              chart_pictures[CHART_ISLAND_Q11].frame.right + 50,chart_pictures[CHART_ISLAND_Q11].frame.bottom + 20);
      DrawPicture(chart_pictures + CHART_ISLAND_Q11,&r);
      has_island = true;
      break;
    case 0xc:
      break;
    case 0xd:
      SetRect(&r,chart_pictures[CHART_ISLAND_Q13].frame.left + 40,chart_pictures[CHART_ISLAND_Q13].frame.top + 16,
              chart_pictures[CHART_ISLAND_Q13].frame.right + 40,chart_pictures[CHART_ISLAND_Q13].frame.bottom + 16);
      DrawPicture(chart_pictures + CHART_ISLAND_Q13,&r);
      has_island = true;
      break;
    case 0xe:
      SetRect(&r,chart_pictures[CHART_ISLAND_Q14].frame.left + 40,chart_pictures[CHART_ISLAND_Q14].frame.top + 16,
              chart_pictures[CHART_ISLAND_Q14].frame.right + 40,chart_pictures[CHART_ISLAND_Q14].frame.bottom + 16);
      DrawPicture(chart_pictures + CHART_ISLAND_Q14,&r);
      has_island = true;
      break;
    case 0xf:
      break;
    case 0x10:
      SetRect(&r,chart_pictures[CHART_ISLAND_Q16].frame.left + 34,chart_pictures[CHART_ISLAND_Q16].frame.top + 16,
              chart_pictures[CHART_ISLAND_Q16].frame.right + 34,chart_pictures[CHART_ISLAND_Q16].frame.bottom + 16);
      DrawPicture(chart_pictures + CHART_ISLAND_Q16,&r);
      has_island = true;
      break;
    case 0x11:
      break;
    case 0x12:
      SetRect(&r,chart_pictures[CHART_ISLAND_Q18].frame.left + 36,chart_pictures[CHART_ISLAND_Q18].frame.top + 12,
              chart_pictures[CHART_ISLAND_Q18].frame.right + 36,chart_pictures[CHART_ISLAND_Q18].frame.bottom + 12);
      DrawPicture(chart_pictures + CHART_ISLAND_Q18,&r);
      has_island = true;
      break;
    case 0x13:
      SetRect(&r,chart_pictures[CHART_ISLAND_Q19].frame.left + 30,chart_pictures[CHART_ISLAND_Q19].frame.top + 20,
              chart_pictures[CHART_ISLAND_Q19].frame.right + 30,chart_pictures[CHART_ISLAND_Q19].frame.bottom + 20);
      DrawPicture(chart_pictures + CHART_ISLAND_Q19,&r);
      has_island = true;
    }
  }
  if (has_island) {
    vswr_mode(vdi_handle,MD_XOR);
    vsf_interior(vdi_handle,FIS_HOLLOW);
    vsl_type(vdi_handle,DOT);
    vsl_color(vdi_handle,COLOR_WHITE);
    centre_h = (r.right - r.left) / 2 + r.left;
    centre_v = (r.bottom - r.top) / 2 + r.top;
    port_left = (qd->thePort->portRect).left;
    port_top = (qd->thePort->portRect).top;
    HideCursor();
    v_ellipse(vdi_handle,port_left + centre_h,port_top + centre_v,
              (r.right - r.left) / 2 + 10,(r.bottom - r.top) / 2 + 5);
    ShowCursor();
  }
  vswr_mode(vdi_handle,MD_REPLACE);
  vsl_type(vdi_handle,SOLID);
  vsl_color(vdi_handle,COLOR_WHITE);
  for (i = 27; i < 130; i = i + 27) {
    MoveTo(i,0);
    LineTo(i,2);
    MoveTo(i,63);
    LineTo(i,61);
    MoveTo(i + 1,0);
    LineTo(i + 1,2);
    MoveTo(i + 1,63);
    LineTo(i + 1,61);
  }
  for (i = 13; i < 58; i = i + 13) {
    MoveTo(0,i);
    LineTo(4,i);
    MoveTo(136,i);
    LineTo(132,i);
  }
}

/* Ghidra address 0x0001b7e4: redraw_all */
/* Redraw every visible port */

void redraw_all(gs)
GameState *gs;

{
  GrafPort *port;
  
  GetPort(&port);
  redraw_port(port_instruments,gs);
  if (g_periscope_mode != VIEW_BRIDGE) {
    redraw_port(port_minichart,gs);
    redraw_port(port_damage,gs);
    redraw_port(port_view,gs);
  }
  if (g_map_mode != MAIN_SCREEN) {
    redraw_port(port_mine_control,gs);
    redraw_port(port_map,gs);
  }
  if ((g_map_mode == MAIN_SCREEN) && (g_periscope_mode == VIEW_BRIDGE)) {
    redraw_port(port_minichart,gs);
    redraw_port(port_damage,gs);
    redraw_port(port_view,gs);
  }
  redraw_port(port_panel,gs);
  SetPort(port);
}

/* Ghidra address 0x0001b8bc: redraw_port */
/* Redraw one window: control panel, charts, periscope or radar */

void redraw_port(port,gs)
GrafPort *port;
GameState *gs;

{
  DamageSystem i;
  Rect dst;
  Rect r2;
  Rect r;
  
  SetPort(port);
  if (port == port_instruments) {
    copy_mfdb(&screen_mfdb,&pic_main_screen,port_rects);
    radar_draw_scope(gs);
    if (g_status.damaged_systems[SYS_DEPTH_GAUGE] == SYSTEM_INTACT) {
      draw_dial_digits(&(gs->sub).depth);
    }
    if (g_status.damaged_systems[SYS_SPEED_GAUGE] == SYSTEM_INTACT) {
      draw_dial_digits(&(gs->sub).speed);
    }
    if (g_status.damaged_systems[SYS_HEADING_GAUGE] == SYSTEM_INTACT) {
      draw_dial_digits(&(gs->sub).heading);
    }
  }
  if (port == port_minichart) {
    draw_quadrant_chart((gs->sub).x10 / 5000 + 1 + (3 - (gs->sub).y10 / 5000) * 5);
  }
  if (port == port_damage) {
    copy_mfdb(&screen_mfdb,&pic_main_screen,port_rects + 2);
    for (i = SYS_PERISCOPE; i < DAMAGE_SYSTEM_COUNT; i = i + SYS_CONTROL_ROOM) {
      draw_damage_panel(&gs->sub,i);
    }
  }
  if (port == port_view) {
    draw_view_background(gs);
  }
  if (port == port_panel) {
    copy_mfdb(&screen_mfdb,&pic_main_screen,port_rects + 4);
    draw_control_panel(&gs->sub);
    if (g_status.damaged_systems[SYS_SPEED_GAUGE] == SYSTEM_DAMAGED) {
      copy_rect(&dst,&pic_cracked_gauge.frame);
      OffsetRect(&dst,114,15);
      DrawPicture(&pic_cracked_gauge,&dst);
    }
    if (g_status.damaged_systems[SYS_HEADING_GAUGE] == SYSTEM_DAMAGED) {
      copy_rect(&dst,&pic_cracked_gauge.frame);
      OffsetRect(&dst,208,15);
      DrawPicture(&pic_cracked_gauge,&dst);
    }
    if (g_status.damaged_systems[SYS_DEPTH_GAUGE] == SYSTEM_DAMAGED) {
      copy_rect(&dst,&pic_cracked_gauge.frame);
      OffsetRect(&dst,20,15);
      DrawPicture(&pic_cracked_gauge,&dst);
    }
  }
  if (port == port_map) {
    draw_patrol_chart();
  }
  if (port == port_mine_control) {
    SetRect(&r,0,0,247,65);
    SetRect(&r2,0,133,247,199);
    CopyBits(&pic_map_screen,&r,&r2);
    for (i = 1; i < 11; i = i + 1) {
      if (((gs->sub).tube_panel.tubes[i].is_mine == LOAD_MINE) &&
         ((gs->sub).tube_panel.tubes[i].run_time < 1)) {
        vsf_color(vdi_handle,COLOR_BLUE);
        vsf_style(vdi_handle,PAT_SHADE_1);
        vsl_color(vdi_handle,COLOR_BLUE);
        vsm_color(vdi_handle,COLOR_BLUE);
        vsf_interior(vdi_handle,FIS_SOLID);
        InvertRect(mine_rects + i);
      }
    }
    redraw_mines_left(&gs->sub);
  }
}

/* Ghidra address 0x0001bc72: save_load_dialog */
bool save_load_dialog(gs,slot)
GameState *gs;
int slot;

{
  bool loaded;
  int exit_object;
  Dialog *dlg_mem;
  
  loaded = false;
  dlg_mem = open_dialog(TREE_LOAD_SAVE);
  do_dialog(dlg_mem,&exit_object);
  if (exit_object == 2) {
    save_game(gs,slot);
  }
  else if ((exit_object != 3) && (exit_object == 1)) {
    load_game(gs,slot);
    loaded = true;
  }
  close_dialog(dlg_mem);
  return loaded;
}

/* Ghidra address 0x0001bcf4: quit_dialog */
/* Confirm, restore the palette, close VDI and AES, exit */

void quit_dialog()

{
  int exit_object;
  Dialog *dlg_mem;
  
  dlg_mem = open_dialog(TREE_QUIT);
  do_dialog(dlg_mem,&exit_object);
  if (exit_object != 3) {
    if (exit_object != 2) {
      return;
    }
    close_dialog(dlg_mem);
    restore_palette();
    v_clsvwk(vdi_handle);
    appl_exit();
    exit(0);
  }
  close_dialog(dlg_mem);
}

/* Ghidra address 0x0001bd76: confirm_new_game */
/* Ask whether to start a new game; OK reloads GAME0 */

bool confirm_new_game(gs)
GameState *gs;

{
  int exit_object;
  Dialog *dlg_mem;
  
  dlg_mem = open_dialog(TREE_CONFIRM);
  do_dialog(dlg_mem,&exit_object);
  if (exit_object == 1) {
    load_game(gs,0);
    DisableItem(menu_reports,4);
  }
  close_dialog(dlg_mem);
  return (bool)(exit_object == 1);
}

/* Ghidra address 0x0001bde6: save_game */
/* GAMEn: state 3658, 0x1BAA8 52, 0x1BA80 40, 0x1CCC3 11, 0x1BB04 17, 0x1CD30 178, 0x1BADC 26. A
   missing GAMEn is created (dopen falls back to Fcreate) */

void save_game(gs,slot)
GameState *gs;
int slot;

{
  static char save_name[6] = {'G','A','M','E',' ',0}; /* 00029cde */
  int i;
  int fd;
  
  save_name[4] = (char)slot + 48;
  FSOpen(save_name,0,&fd);
  FSWrite(fd,0xe4a,gs);
  FSWrite(fd,0x34,&g_status);
  FSWrite(fd,0x28,&g_condition);
  FSWrite(fd,0xb,&g_sub_settings);
  FSWrite(fd,0x11,&g_ship_settings);
  FSWrite(fd,0xb2,g_name_used);
  FSWrite(fd,0x1a,&g_progress);
  FSClose(fd);
  DELAY_LOOP(i,400000);
}

/* Ghidra address 0x0001beec: load_game */
/* Read GAMEn's seven blocks; a missing file is created empty (dopen falls back to Fcreate) and
   nothing is loaded */

void load_game(gs,slot)
GameState *gs;
int slot;

{
  static char load_name[6] = {'G','A','M','E',' ',0}; /* 00029ce4 */
  static byte unused_flag; /* 00029f4e */
  int j;
  int sunk_count;
  int i;
  int fd;
  
  load_name[4] = (char)slot + 48;
  sunk_count = 0;
  FSOpen(load_name,0,&fd);
  FSRead(fd,0xe4a,gs);
  FSRead(fd,0x34,&g_status);
  FSRead(fd,0x28,&g_condition);
  FSRead(fd,0xb,&g_sub_settings);
  FSRead(fd,0x11,&g_ship_settings);
  FSRead(fd,0xb2,g_name_used);
  FSRead(fd,0x1a,&g_progress);
  FSClose(fd);
  unused_flag = 0;
  if (!(gs->sub).mission.accomplished && (slot != 0)) {
    EnableItem(menu_mission,2);
  }
  else {
    DisableItem(menu_mission,2);
  }
  if ((g_status.detection < 14400) || (g_progress.task_done != TASK_IN_PROGRESS)) {
    EnableItem(menu_settings,1);
    EnableItem(menu_special,1);
    EnableItem(menu_mission,1);
    EnableItem(menu_mission,15);
    if (g_status.time_scale == 10) {
      CheckItem(menu_special,1,1);
    }
    else {
      CheckItem(menu_special,1,0);
    }
  }
  else {
    DisableItem(menu_settings,1);
    CheckItem(menu_special,1,0);
    DisableItem(menu_special,1);
    DisableItem(menu_mission,1);
    DisableItem(menu_mission,15);
  }
  if (g_status.daytime == NIGHT_TIME) {
    DisableItem(menu_settings,5);
    EnableItem(menu_settings,4);
  }
  else {
    DisableItem(menu_settings,4);
    EnableItem(menu_settings,5);
  }
  CheckItem(menu_settings,2,(char)g_status.sound_on);
  if (g_status.suspended == GAME_RUNNING) {
    DisableItem(menu_game,2);
    EnableItem(menu_game,1);
  }
  else {
    DisableItem(menu_game,1);
    EnableItem(menu_game,2);
  }
  for (i = 0; i < SHIP_NAME_COUNT; i = i + 1) {
    if (0 < g_name_used[i]) {
      sunk_count = sunk_count + 1;
    }
  }
  if (79 < sunk_count) {
    DisableItem(menu_mission,1);
    DisableItem(menu_mission,15);
  }
  if ((char)(gs->sub).mission.hours < 15) {
    DisableItem(menu_reports,4);
  }
  else {
    EnableItem(menu_reports,4);
  }
  if (g_status.damaged_systems[SYS_RADIO] == SYSTEM_DAMAGED) {
    DisableItem(menu_special,3);
  }
  else {
    EnableItem(menu_special,3);
  }
  DELAY_LOOP(j,400000);
}

/* Ghidra address 0x0001c2ae: show_sub_lost */
/* Sub lost: back to the main screen and the periscope view, then the crack across the view
   (pic_cracked_view) and the screen wipe */

void show_sub_lost(gs)
GameState *gs;

{
  int j;
  int i;
  Rect dst;
  
  if (g_map_mode != MAIN_SCREEN) {
    g_map_mode = MAIN_SCREEN;
    g_periscope_mode = VIEW_PERISCOPE;
    redraw_port(port_view,gs);
    redraw_port(port_minichart,gs);
    redraw_port(port_damage,gs);
  }
  if (g_periscope_mode == VIEW_BRIDGE) {
    g_map_mode = MAIN_SCREEN;
    g_periscope_mode = VIEW_PERISCOPE;
    redraw_port(port_view,gs);
  }
  SetPort(port_view);
  copy_rect(&dst,&pic_cracked_view.frame);
  OffsetRect(&dst,50,15);
  DrawPicture(&pic_cracked_view,&dst);
  SetPort(port_panel);
  if (g_status.damaged_systems[SYS_SPEED_GAUGE] == SYSTEM_INTACT) {
    SetRect(&dst,84,16,148,80);
  }
  SetPort(screen_port);
  set_line_color(COLOR_BLUE);
  vswr_mode(vdi_handle,MD_ERASE);
  vsl_type(vdi_handle,USERLINE);
  vsl_udsty(vdi_handle,-0x5556);
  for (i = 199; -1 < i; i = i + -1) {
    MoveTo(0,i);
    LineTo(639,i);
    DELAY_LOOP(j,2000);
  }
}

/* Ghidra address 0x0001c468: ship_hit */
/* A torpedo or mine hit on a ship: water-plume animation on the periscope view (bigger for HIT_SUNK
   than HIT_DAMAGED), the sinking date into the name table, the subtender message, the
   Destroy-mission check */

void ship_hit(ship,mission,gs,kind)
ShipSlot *ship;
MissionHeader *mission;
GameState *gs;
HitResult kind;

{
  static byte snd_explosion_1[14] = {0,0,0,0,0,0,28,7,16,16,16,0,27,0}; /* 0002a034; YM2149 register image for play_sound(). */
  static byte snd_explosion_2[14] = {0,0,0,0,0,0,31,7,16,16,16,0,122,3}; /* 0002a042; YM2149 register image for play_sound(). */
  short course;
  int j;
  int k;
  int i;
  int delay;
  int dist;
  int width;
  int count;
  int inset;
  int bearing;
  Rect plume;
  int plume_left;
  int rows_per_step;
  int line_y;
  int top_y;
  
  k = 0;
  SetPort(port_view);
  if (kind == HIT_SUNK) {
    ship->hit_points = 99;
    collect_visible_ships(gs);
    collect_visible_islands(gs);
    sort_periscope_targets_by_distance();
    draw_periscope_view(gs);
    ship->hit_points = 0;
    if (ship->ship_class != SUB_TENDER) {
      g_name_used[ship->name_index] = g_date;
      for (i = 1; i <= (char)(gs->sub).mission.ship_count; i = i + 1) {
        if ((gs->sub).ships[i].hit_points < 1) {
          k = k + 1;
        }
      }
      if ((char)(gs->sub).mission.ship_count <= k) {
        EnableItem(menu_special,1);
        EnableItem(menu_settings,1);
        EnableItem(menu_mission,1);
        EnableItem(menu_mission,15);
      }
    }
  }
  if (g_map_mode == MAIN_SCREEN) {
    if ((((((gs->sub).periscope.up != PERISCOPE_DOWN) && ((gs->sub).depth.value < 5101)) &&
         (g_status.damaged_systems[SYS_PERISCOPE] == SYSTEM_INTACT)) || (g_periscope_mode == VIEW_BRIDGE)) &&
       (dist = distance((gs->sub).x10,(gs->sub).y10,ship->x10,ship->y10),
       dist < 3150)) {
      course = course_to((gs->sub).x10,(gs->sub).y10,ship->x10,ship->y10);
      bearing = ((course -
                 ((char)(gs->sub).periscope.direction * 90 + (gs->sub).heading.value / 100))
                + 360) % 360;
      if (((270 < bearing) && (bearing < 360)) || ((-46 < bearing && (bearing < 46)))) {
        if (180 < bearing) {
          bearing = bearing + -360;
        }
        copy_rect(&plume,&view_pictures
                          [(((ship->course - (gs->sub).heading.value) +
                             (char)(gs->sub).periscope.direction * -9000 + 73500) % 36000) /
                           3000 + (char)ship->ship_class * 12].frame);
        k = plume.right;
        i = plume.bottom;
        if (1600 < dist) {
          k = (k * 1600) / dist;
          i = (i * 1600) / dist;
        }
        width = (k * 1600) / dist;
        dist = (i * 1600) / dist;
        plume.left = ((short)((bearing * 319) / 45) + 319) - (short)((width / 4) / 2);
        plume.bottom = (dist / 4);
        plume.top = ((short)g_status.horizon_y + -1) - plume.bottom;
        plume.right = width / 4 + plume.left;
        plume.bottom = plume.bottom + plume.top;
        if (kind == HIT_DAMAGED) {
          InsetRect(&plume,(plume.right - plume.left) / 4,
                    (plume.bottom - plume.top) / 4);
        }
        i = g_status.horizon_y - ((g_status.horizon_y - plume.top) * 3) / 4;
        j = (plume.left + plume.right + -14) / 2;
        k = (plume.right - plume.left) / 12;
        plume_left = j - k;
        k = k + j;
        rows_per_step = (g_status.horizon_y - plume.top) / (k - plume_left) << 2;
        inset = 0;
        count = 0;
        for (j = g_status.horizon_y; i <= j; j = j + -1) {
          if (count == rows_per_step) {
            inset = inset + 1;
            count = 0;
          }
          vsl_color(vdi_handle,COLOR_BLUE);
          vswr_mode(vdi_handle,MD_REPLACE);
          xbios(Setscreen,back_screen.fd_addr,-1,-1);
          MoveTo(inset + plume_left,j);
          LineTo(k - inset,j);
          if ((g_periscope_mode != VIEW_BRIDGE) &&
             (((inset + plume_left < 94 || (k - inset < 94)) ||
              ((545 < inset + plume_left || (545 < k - inset)))))) {
            xbios(Setscreen,back_screen.fd_addr,-1,-1);
            draw_periscope_mask_upper_left();
            draw_periscope_mask_lower_left();
            draw_periscope_mask_upper_right();
            draw_periscope_mask_lower_right();
          }
          xbios(Setscreen,phys_screen,-1,-1);
          copy_mfdb(&screen_mfdb,&back_screen,port_rects + 3);
          SetPort(port_instruments);
          radar_update(gs);
          SetPort(port_view);
          count = count + 1;
        }
        inset = inset + -1;
        count = rows_per_step;
        for (; i < g_status.horizon_y; i = i + 1) {
          if (count == rows_per_step) {
            inset = inset + -1;
            count = 0;
          }
          vsl_color(vdi_handle,COLOR_WHITE);
          vswr_mode(vdi_handle,MD_REPLACE);
          xbios(Setscreen,back_screen.fd_addr,-1,-1);
          MoveTo(inset + plume_left,i);
          LineTo(k - inset,i);
          if ((g_periscope_mode != VIEW_BRIDGE) &&
             ((((inset + plume_left < 94 || (k - inset < 94)) || (545 < inset + plume_left)) ||
              (545 < k - inset)))) {
            xbios(Setscreen,back_screen.fd_addr,-1,-1);
            draw_periscope_mask_upper_left();
            draw_periscope_mask_lower_left();
            draw_periscope_mask_upper_right();
            draw_periscope_mask_lower_right();
            xbios(Setscreen,phys_screen,-1,-1);
          }
          xbios(Setscreen,phys_screen,-1,-1);
          copy_mfdb(&screen_mfdb,&back_screen,port_rects + 3);
          SetPort(port_instruments);
          radar_update(gs);
          SetPort(port_view);
          count = count + 1;
        }
        if (kind == HIT_SUNK) {
          play_sound((char *)snd_explosion_1);
          DELAY_LOOP(delay,16000);
          play_sound((char *)snd_explosion_2);
          set_line_color(COLOR_RED);
          vswr_mode(vdi_handle,MD_REPLACE);
          for (k = 0; k < 30; k = k + 1) {
            xbios(Setscreen,back_screen.fd_addr,-1,-1);
            line_y = g_status.horizon_y;
            i = plume.left + (plume.right - plume.left) / 2;
            j = xbios(Random);
            if (j < 0) {
              j = xbios(Random);
              j = -j;
            }
            else {
              j = xbios(Random);
            }
            j = plume.left + j % (plume.right - plume.left);
            top_y = plume.top;
            MoveTo(i,line_y);
            LineTo(j,top_y);
            if ((g_periscope_mode != VIEW_BRIDGE) &&
               (((i < 94 || (j < 94)) || ((545 < i || (545 < j)))))) {
              xbios(Setscreen,back_screen.fd_addr,-1,-1);
              draw_periscope_mask_upper_left();
              draw_periscope_mask_lower_left();
              draw_periscope_mask_upper_right();
              draw_periscope_mask_lower_right();
            }
            xbios(Setscreen,phys_screen,-1,-1);
            copy_mfdb(&screen_mfdb,&back_screen,port_rects + 3);
            SetPort(port_instruments);
            radar_update(gs);
            SetPort(port_view);
          }
        }
      }
    }
  }
  else {
    play_sound((char *)snd_explosion_1);
    DELAY_LOOP(delay,16000);
    play_sound((char *)snd_explosion_2);
  }
  if ((ship->ship_class == SUB_TENDER) && (kind == HIT_SUNK)) {
    alert("That was a good shot");
    alert("Too bad it was your subtender!");
  }
  if (((((ship->ship_class != SUB_TENDER) && (kind == HIT_SUNK)) &&
       (mission->category == MISSION_DESTROY)) &&
      ((g_progress.task_done == TASK_IN_PROGRESS &&
       ((g_progress.mission_count = g_progress.mission_count + 1,
        (char)mission->required == g_progress.mission_count ||
        ((char)mission->ship_count <= g_progress.mission_count)))))) &&
     (((char)mission->hours < 15 ||
      (g_progress.mission_clock < (char)mission->hours * 3600)))) {
    alert("Required number of ships have been sunk.");
    alert("Return to allied area.");
    g_progress.task_done = TASK_DONE;
  }
  SetPort(port_instruments);
  if ((0 < ship->echo_timer) && ((gs->sub).depth.value < 4600)) {
    draw_dot(ship->echo_x,ship->echo_y);
  }
  SetPort(port_view);
  if (kind == HIT_SUNK) {
    if (g_map_mode == MAIN_SCREEN) {
      draw_view_background(gs);
    }
  }
  else {
    collect_visible_ships(gs);
    collect_visible_islands(gs);
    sort_periscope_targets_by_distance();
    draw_periscope_view(gs);
  }
}

/* Ghidra address 0x0001d004: init_ship_avoidance_island_rects */
/* island_chart_rects: square-pixel island rects (920 map units a pixel) in island_quadrants order,
   used only by ship_move to steer ships off shoals; no ST chart uses this scale (probably the Mac
   version's map) */

void init_ship_avoidance_island_rects()

{
  SetRect(island_chart_rects,98,181,114,202);
  SetRect(island_chart_rects + 1,201,179,218,199);
  SetRect(island_chart_rects + 2,255,193,278,210);
  SetRect(island_chart_rects + 3,47,137,63,155);
  SetRect(island_chart_rects + 4,189,125,206,143);
  SetRect(island_chart_rects + 5,251,130,269,151);
  SetRect(island_chart_rects + 6,32,81,51,100);
  SetRect(island_chart_rects + 7,155,81,172,100);
  SetRect(island_chart_rects + 8,204,73,220,92);
  SetRect(island_chart_rects + 9,42,11,62,31);
  SetRect(island_chart_rects + 10,147,26,166,45);
  SetRect(island_chart_rects + 11,191,12,205,35);
  island_quadrants[0] = 2;
  island_quadrants[1] = 4;
  island_quadrants[2] = 5;
  island_quadrants[3] = 6;
  island_quadrants[4] = 9;
  island_quadrants[5] = 10;
  island_quadrants[6] = 11;
  island_quadrants[7] = 13;
  island_quadrants[8] = 14;
  island_quadrants[9] = 16;
  island_quadrants[10] = 18;
  island_quadrants[0xb] = 19;
}

/* Ghidra address 0x0001d21c: init_game_ui_state */
/* Initialize game UI rectangles, island zones, damage flags, and the easter-egg text */

void init_game_ui_state(gs)
GameState *gs;

{
  int i;
  
  (gs->sub).mission.accomplished = true;
  SetRect(tube_rects + 1,326,40,354,47);
  SetRect(tube_rects + 2,356,40,384,47);
  SetRect(tube_rects + 3,386,40,415,47);
  SetRect(tube_rects + 4,326,49,354,56);
  SetRect(tube_rects + 5,356,49,384,56);
  SetRect(tube_rects + 6,386,49,415,56);
  SetRect(tube_rects + 7,326,22,354,29);
  SetRect(tube_rects + 8,356,22,384,29);
  SetRect(tube_rects + 9,326,31,354,38);
  SetRect(tube_rects + 10,356,31,384,38);
  SetRect(&stern_doors_rect,300,26,321,35);
  SetRect(&bow_doors_rect,300,44,321,53);
  strcpy(easter_egg_text,"Nancy - I Love You");
  for (i = 0; i < DAMAGE_SYSTEM_COUNT; i = i + 1) {
    g_status.damaged_systems[i] = SYSTEM_INTACT;
  }
  SetRect(&helm_up_rect,483,8,512,21);
  SetRect(&helm_down_rect,484,40,513,52);
  SetRect(&helm_left_rect,455,22,478,39);
  SetRect(&helm_right_rect,517,23,543,39);
  SetRect(&helm_centre_rect,487,26,509,36);
  SetRect(panel_zones + PANEL_ZONE_TUBES,297,25,415,53);
  SetRect(panel_zones + PANEL_ZONE_THROTTLE,421,7,452,53);
  SetRect(panel_zones + PANEL_ZONE_HELM,454,7,543,53);
  SetRect(panel_zones + PANEL_ZONE_PERISCOPE,546,7,599,30);
  SetRect(panel_zones + PANEL_ZONE_POWER,546,31,599,53);
  SetRect(&helm_up_lit,97,2,132,17);
  SetRect(&helm_down_lit,97,31,132,46);
  SetRect(&helm_left_lit,72,15,100,32);
  SetRect(&helm_right_lit,129,15,159,32);
  SetRect(&helm_centre_lit,101,18,128,30);
  SetRect(&power_button_lit,44,18,57,25);
  SetRect(&lamp_lit,44,6,57,13);
  SetRect(&door_button_lit,11,3,32,14);
  SetRect(&helm_up_unlit,481,149,516,164);
  SetRect(&helm_down_unlit,481,178,516,193);
  SetRect(&helm_left_unlit,456,162,484,179);
  SetRect(&helm_right_unlit,513,162,543,179);
  SetRect(&helm_centre_unlit,485,165,512,177);
  SetRect(&power_button_unlit,298,153,311,160);
  SetRect(&lamp_unlit,298,153,311,160);
  SetRect(&door_button_unlit,300,166,321,175);
  SetRect(&helm_up_pos,481,9,516,24);
  SetRect(&helm_down_pos,481,38,516,53);
  SetRect(&helm_left_pos,456,22,484,39);
  SetRect(&helm_right_pos,513,22,543,39);
  SetRect(&helm_centre_pos,485,25,512,37);
  SetRect(mine_rects + 1,34,22,63,28);
  SetRect(mine_rects + 2,72,22,101,28);
  SetRect(mine_rects + 3,110,22,139,28);
  SetRect(mine_rects + 4,148,22,177,28);
  SetRect(mine_rects + 5,186,22,215,28);
  SetRect(mine_rects + 6,34,35,63,41);
  SetRect(mine_rects + 7,72,35,101,41);
  SetRect(mine_rects + 8,110,35,139,41);
  SetRect(mine_rects + 9,148,35,177,41);
  SetRect(mine_rects + 10,186,35,215,41);
  SetRect(&mines_left_rect,158,51,178,58);
  SetRect(island_rects,76,80,165,135);
  SetRect(island_rects + 1,221,82,311,133);
  SetRect(island_rects + 2,285,88,375,138);
  SetRect(island_rects + 3,1,53,91,103);
  SetRect(island_rects + 4,212,51,303,101);
  SetRect(island_rects + 5,281,59,371,110);
  SetRect(island_rects + 6,14,22,104,72);
  SetRect(island_rects + 7,149,20,239,70);
  SetRect(island_rects + 8,216,21,306,71);
  SetRect(island_rects + 9,1,-13,91,38);
  SetRect(island_rects + 10,145,-14,234,36);
  SetRect(island_rects + 0xb,212,-9,302,41);
}

/* Ghidra address 0x0001db98: init_tender */
/* Ship slot 0: the subtender's route */

void init_tender(gs)
GameState *gs;

{
  (gs->sub).ships[0].next_waypoint = 2;
  (gs->sub).ships[0].waypoint_count = 7;
  (gs->sub).ships[0].loop_waypoint = 1;
  (gs->sub).ships[0].ship_class = SUB_TENDER;
  (gs->sub).ships[0].echo_timer = 0;
  (gs->sub).ships[0].hit_points = 45;
  (gs->sub).ships[0].course = 9000;
  (gs->sub).ships[0].waypoint_x[1] = 4362;
  (gs->sub).ships[0].waypoint_y[1] = 147870;
  (gs->sub).ships[0].waypoint_x[2] = 63976;
  (gs->sub).ships[0].waypoint_y[2] = 198750;
  (gs->sub).ships[0].waypoint_x[3] = 90875;
  (gs->sub).ships[0].waypoint_y[3] = 201930;
  (gs->sub).ships[0].waypoint_x[4] = 95237;
  (gs->sub).ships[0].waypoint_y[4] = 152640;
  (gs->sub).ships[0].waypoint_x[5] = 23264;
  (gs->sub).ships[0].waypoint_y[5] = 103350;
  (gs->sub).ships[0].waypoint_x[6] = 1454;
  (gs->sub).ships[0].waypoint_y[6] = 104940;
  (gs->sub).ships[0].waypoint_x[7] = 1454;
  (gs->sub).ships[0].waypoint_y[7] = 138330;
  (gs->sub).ships[0].x = 15994;
  (gs->sub).ships[0].y = 147870;
}

/* Ghidra address 0x0001dc4e: init_menus */
/* Menu titles and items: Desk, File, Game, ... */

void init_menus()

{
  static char rapid_sub_key[2] = {'D',0}; /* 00029ee6 */
  static GrafPort *port_view_alt; /* 0002cf34 */
  static GrafPort *port_lower_right; /* 0002cf3c */
  port_view_alt = create_and_set_port(port_rects + 6,7,2);
  port_map = create_and_set_port(port_rects + 5,6,2);
  port_panel = create_and_set_port(port_rects + 4,5,2);
  port_view = create_and_set_port(port_rects + 3,4,2);
  port_damage = create_and_set_port(port_rects + 2,3,2);
  port_minichart = create_and_set_port(port_rects + 1,2,2);
  port_instruments = create_and_set_port(port_rects,1,2);
  port_mine_control = create_and_set_port(port_rects + 7,8,2);
  port_lower_right = create_and_set_port(port_rects + 8,8,2);
  strcpy(menus[0].title," Desk");
  strcpy(menus[0].items[0].text,"  About Gato");
  menus[0].item_count = 1;
  strcpy(menus[1].title," File");
  strcpy(menus[1].items[0].text,"  New Game");
  strcpy(menus[1].items[0].shortcut,"N");
  strcpy(menus[1].items[1].text,"-");
  strcpy(menus[1].items[2].text,"  Game 1");
  strcpy(menus[1].items[3].text,"  Game 2");
  strcpy(menus[1].items[4].text,"  Game 3");
  strcpy(menus[1].items[5].text,"  Game 4");
  strcpy(menus[1].items[6].text,"  Game 5");
  strcpy(menus[1].items[7].text,"-");
  strcpy(menus[1].items[8].text,"  Quit");
  menus[1].item_count = 9;
  strcpy(menus[2].title," Game");
  strcpy(menus[2].items[0].text,"  Suspend");
  strcpy(menus[2].items[1].text,"  Continue");
  menus[2].item_count = 2;
  strcpy(menus[3].title," Reports");
  strcpy(menus[3].items[0].text,"  Radar");
  strcpy(menus[3].items[0].shortcut,"R");
  strcpy(menus[3].items[1].text,"  Exec");
  strcpy(menus[3].items[1].shortcut,"E");
  strcpy(menus[3].items[2].text,"  TargetBook");
  strcpy(menus[3].items[3].text,"  TimeLeft");
  strcpy(menus[3].items[3].shortcut,"T");
  strcpy(menus[3].items[4].text,"-");
  strcpy(menus[3].items[5].text,"  Captain\'s Log");
  strcpy(menus[3].items[6].text,"  Growler\'s Flag");
  menus[3].item_count = 7;
  strcpy(menus[4].title," Settings");
  strcpy(menus[4].items[0].text,"  Level");
  strcpy(menus[4].items[0].shortcut,"L");
  strcpy(menus[4].items[1].text,"  Sound");
  strcpy(menus[4].items[1].shortcut,"S");
  strcpy(menus[4].items[2].text,"-");
  strcpy(menus[4].items[3].text,"  Day time");
  strcpy(menus[4].items[4].text,"  Night time");
  strcpy(menus[4].items[5].text,"-");
  strcpy(menus[4].items[6].text,"  Submarine");
  strcpy(menus[4].items[7].text,"  Ships");
  menus[4].item_count = 8;
  strcpy(menus[5].title," Mission");
  strcpy(menus[5].items[0].text,"  New Mission");
  strcpy(menus[5].items[0].shortcut,"M");
  strcpy(menus[5].items[1].text,"  View Current");
  strcpy(menus[5].items[1].shortcut,"V");
  strcpy(menus[5].items[2].text,"-");
  strcpy(menus[5].items[3].text,"  Extra Missions...");
  menus[5].item_count = 4;
  strcpy(menus[6].title," Special");
  strcpy(menus[6].items[0].text,"  Rapid Sub");
  strcpy(menus[6].items[0].shortcut,rapid_sub_key);
  strcpy(menus[6].items[1].text,"  History");
  strcpy(menus[6].items[2].text,"  Radio for help");
  menus[6].item_count = 3;
  DisableItem(menu_mission,2);
  DisableItem(menu_settings,5);
  CheckItem(menu_settings,2,1);
  DisableItem(menu_game,2);
}

/* Ghidra address 0x0001e1ca: load_ship_and_island_pictures */
/* Load SHIPS.GEP, C1 and C2 */

void load_ship_and_island_pictures()

{
  char *memptr;
  int fh;
  
  open_and_read_allocated_file(&fh,"ships.gep",&memptr,0xdaf2);
  unpack_picture(&memptr,view_pictures + VIEW_PT_000);
  unpack_picture(&memptr,view_pictures + VIEW_PT_180);
  unpack_picture(&memptr,view_pictures + VIEW_PT_210);
  unpack_picture(&memptr,view_pictures + VIEW_PT_240);
  unpack_picture(&memptr,view_pictures + VIEW_PT_270);
  unpack_picture(&memptr,view_pictures + VIEW_PT_300);
  unpack_picture(&memptr,view_pictures + VIEW_PT_330);
  unpack_picture(&memptr,view_pictures + VIEW_DESTROYER_000);
  unpack_picture(&memptr,view_pictures + VIEW_DESTROYER_090);
  unpack_picture(&memptr,view_pictures + VIEW_DESTROYER_180);
  unpack_picture(&memptr,view_pictures + VIEW_DESTROYER_210);
  unpack_picture(&memptr,view_pictures + VIEW_DESTROYER_240);
  unpack_picture(&memptr,view_pictures + VIEW_DESTROYER_300);
  unpack_picture(&memptr,view_pictures + VIEW_DESTROYER_330);
  unpack_picture(&memptr,view_pictures + VIEW_FREIGHTER_000);
  unpack_picture(&memptr,view_pictures + VIEW_FREIGHTER_180);
  unpack_picture(&memptr,view_pictures + VIEW_FREIGHTER_210);
  unpack_picture(&memptr,view_pictures + VIEW_FREIGHTER_240);
  unpack_picture(&memptr,view_pictures + VIEW_FREIGHTER_270);
  unpack_picture(&memptr,view_pictures + VIEW_FREIGHTER_300);
  unpack_picture(&memptr,view_pictures + VIEW_FREIGHTER_330);
  unpack_picture(&memptr,view_pictures + VIEW_TROOP_CARRIER_000);
  unpack_picture(&memptr,view_pictures + VIEW_TROOP_CARRIER_180);
  unpack_picture(&memptr,view_pictures + VIEW_TROOP_CARRIER_210);
  unpack_picture(&memptr,view_pictures + VIEW_TROOP_CARRIER_240);
  unpack_picture(&memptr,view_pictures + VIEW_TROOP_CARRIER_270);
  unpack_picture(&memptr,view_pictures + VIEW_TROOP_CARRIER_300);
  unpack_picture(&memptr,view_pictures + VIEW_TROOP_CARRIER_330);
  unpack_picture(&memptr,view_pictures + VIEW_TANKER_000);
  unpack_picture(&memptr,view_pictures + VIEW_TANKER_180);
  unpack_picture(&memptr,view_pictures + VIEW_TANKER_210);
  unpack_picture(&memptr,view_pictures + VIEW_TANKER_240);
  unpack_picture(&memptr,view_pictures + VIEW_TANKER_270);
  unpack_picture(&memptr,view_pictures + VIEW_TANKER_300);
  unpack_picture(&memptr,view_pictures + VIEW_TANKER_330);
  unpack_picture(&memptr,view_pictures + VIEW_SUB_TENDER_000);
  unpack_picture(&memptr,view_pictures + VIEW_SUB_TENDER_180);
  unpack_picture(&memptr,view_pictures + VIEW_SUB_TENDER_210);
  unpack_picture(&memptr,view_pictures + VIEW_SUB_TENDER_240);
  unpack_picture(&memptr,view_pictures + VIEW_SUB_TENDER_270);
  unpack_picture(&memptr,view_pictures + VIEW_SUB_TENDER_300);
  unpack_picture(&memptr,view_pictures + VIEW_SUB_TENDER_330);
  unpack_picture(&memptr,view_pictures + VIEW_ISLAND_Q2);
  unpack_picture(&memptr,view_pictures + VIEW_ISLAND_Q4);
  unpack_picture(&memptr,view_pictures + VIEW_ISLAND_Q5);
  unpack_picture(&memptr,view_pictures + VIEW_ISLAND_Q6);
  unpack_picture(&memptr,view_pictures + VIEW_ISLAND_Q9);
  unpack_picture(&memptr,view_pictures + VIEW_ISLAND_Q10);
  unpack_picture(&memptr,view_pictures + VIEW_ISLAND_Q11);
  unpack_picture(&memptr,view_pictures + VIEW_ISLAND_Q13);
  unpack_picture(&memptr,view_pictures + VIEW_ISLAND_Q14);
  unpack_picture(&memptr,view_pictures + VIEW_ISLAND_Q16);
  unpack_picture(&memptr,view_pictures + VIEW_ISLAND_Q18);
  unpack_picture(&memptr,view_pictures + VIEW_ISLAND_Q19);
  unpack_picture(&memptr,chart_pictures + CHART_ISLAND_Q2);
  unpack_picture(&memptr,chart_pictures + CHART_ISLAND_Q4);
  unpack_picture(&memptr,chart_pictures + CHART_ISLAND_Q5);
  unpack_picture(&memptr,chart_pictures + CHART_ISLAND_Q6);
  unpack_picture(&memptr,chart_pictures + CHART_ISLAND_Q9);
  unpack_picture(&memptr,chart_pictures + CHART_ISLAND_Q10);
  unpack_picture(&memptr,chart_pictures + CHART_ISLAND_Q11);
  unpack_picture(&memptr,chart_pictures + CHART_ISLAND_Q13);
  unpack_picture(&memptr,chart_pictures + CHART_ISLAND_Q14);
  unpack_picture(&memptr,chart_pictures + CHART_ISLAND_Q16);
  unpack_picture(&memptr,chart_pictures + CHART_ISLAND_Q18);
  unpack_picture(&memptr,chart_pictures + CHART_ISLAND_Q19);
  close_file_and_free_buffer(fh,memptr);
  load_gex_picture(&pic_cracked_gauge,"c1");
  load_gex_picture(&pic_cracked_view,"c2");
}

/* Ghidra address 0x0001e64a: generate_mirrored_ship_views */
/* Generate the missing ship aspects from their reflected counterparts */
void generate_mirrored_ship_views()

{
  copy_and_mirror_picture(view_pictures + VIEW_PT_030,view_pictures + VIEW_PT_330);
  copy_and_mirror_picture(view_pictures + VIEW_PT_060,view_pictures + VIEW_PT_300);
  copy_and_mirror_picture(view_pictures + VIEW_PT_090,view_pictures + VIEW_PT_270);
  copy_and_mirror_picture(view_pictures + VIEW_PT_120,view_pictures + VIEW_PT_240);
  copy_and_mirror_picture(view_pictures + VIEW_PT_150,view_pictures + VIEW_PT_210);
  copy_and_mirror_picture(view_pictures + VIEW_DESTROYER_030,view_pictures + VIEW_DESTROYER_330);
  copy_and_mirror_picture(view_pictures + VIEW_DESTROYER_060,view_pictures + VIEW_DESTROYER_300);
  copy_and_mirror_picture(view_pictures + VIEW_DESTROYER_120,view_pictures + VIEW_DESTROYER_240);
  copy_and_mirror_picture(view_pictures + VIEW_DESTROYER_150,view_pictures + VIEW_DESTROYER_210);
  copy_and_mirror_picture(view_pictures + VIEW_DESTROYER_270,view_pictures + VIEW_DESTROYER_090);
  copy_and_mirror_picture(view_pictures + VIEW_FREIGHTER_030,view_pictures + VIEW_FREIGHTER_330);
  copy_and_mirror_picture(view_pictures + VIEW_FREIGHTER_060,view_pictures + VIEW_FREIGHTER_300);
  copy_and_mirror_picture(view_pictures + VIEW_FREIGHTER_090,view_pictures + VIEW_FREIGHTER_270);
  copy_and_mirror_picture(view_pictures + VIEW_FREIGHTER_120,view_pictures + VIEW_FREIGHTER_240);
  copy_and_mirror_picture(view_pictures + VIEW_FREIGHTER_150,view_pictures + VIEW_FREIGHTER_210);
  copy_and_mirror_picture(view_pictures + VIEW_TROOP_CARRIER_030,view_pictures + VIEW_TROOP_CARRIER_330);
  copy_and_mirror_picture(view_pictures + VIEW_TROOP_CARRIER_060,view_pictures + VIEW_TROOP_CARRIER_300);
  copy_and_mirror_picture(view_pictures + VIEW_TROOP_CARRIER_090,view_pictures + VIEW_TROOP_CARRIER_270);
  copy_and_mirror_picture(view_pictures + VIEW_TROOP_CARRIER_120,view_pictures + VIEW_TROOP_CARRIER_240);
  copy_and_mirror_picture(view_pictures + VIEW_TROOP_CARRIER_150,view_pictures + VIEW_TROOP_CARRIER_210);
  copy_and_mirror_picture(view_pictures + VIEW_TANKER_030,view_pictures + VIEW_TANKER_330);
  copy_and_mirror_picture(view_pictures + VIEW_TANKER_060,view_pictures + VIEW_TANKER_300);
  copy_and_mirror_picture(view_pictures + VIEW_TANKER_090,view_pictures + VIEW_TANKER_270);
  copy_and_mirror_picture(view_pictures + VIEW_TANKER_120,view_pictures + VIEW_TANKER_240);
  copy_and_mirror_picture(view_pictures + VIEW_TANKER_150,view_pictures + VIEW_TANKER_210);
  copy_and_mirror_picture(view_pictures + VIEW_SUB_TENDER_030,view_pictures + VIEW_SUB_TENDER_330);
  copy_and_mirror_picture(view_pictures + VIEW_SUB_TENDER_060,view_pictures + VIEW_SUB_TENDER_300);
  copy_and_mirror_picture(view_pictures + VIEW_SUB_TENDER_090,view_pictures + VIEW_SUB_TENDER_270);
  copy_and_mirror_picture(view_pictures + VIEW_SUB_TENDER_120,view_pictures + VIEW_SUB_TENDER_240);
  copy_and_mirror_picture(view_pictures + VIEW_SUB_TENDER_150,view_pictures + VIEW_SUB_TENDER_210);
}

/* Ghidra address 0x0001e858: copy_and_mirror_picture */
/* Deep-copy a picture and horizontally mirror its metafile data */
void copy_and_mirror_picture(dst,src)
Picture *dst;
Picture *src;

{
  void *mem;
  
  movmem((char *)src,(char *)dst,0x20);
  mem = malloc(src->size);
  dst->data = mem;
  if (mem == 0) {
    form_alert(1,"[3][no Mem in Flip and copy][OK]");
  }
  movmem(src->data,dst->data,src->size);
  mirror_metafile_horizontally(dst->data);
}

/* Ghidra address 0x0001e8d6: open_and_read_allocated_file */
/* Allocate a buffer, open a file, and read up to n bytes while leaving the file open */
void open_and_read_allocated_file(fd,name,buf,n)
int *fd;
char *name;
void **buf;
uint n;

{
  void *mem;
  int fd_00;
  
  mem = malloc(n);
  *buf = mem;
  fd_00 = open(name,O_RAW|O_RDWR);
  *fd = fd_00;
  read(fd_00,*buf,n);
}

/* Ghidra address 0x0001e91e: unpack_picture */
/* Cut the next metafile (ends in FF FF FF FF) out of a packed file */

void unpack_picture(cursor,pic)
char **cursor;
Picture *pic;

{
  void *mem;
  int bottom;
  int right;
  int left;
  int top;
  int done;
  uint size;
  char *end;
  
  done = 0;
  size = 0;
  while (done == 0) {
    if (**cursor == -1) {
      if ((((*cursor)[1] == -1) && ((*cursor)[2] == -1)) && ((*cursor)[3] == -1)) {
        done = 1;
      }
    }
    size = size + 1;
    *cursor = *cursor + 1;
  }
  size = size + 3;
  *cursor = *cursor + 3;
  mem = malloc(size);
  pic->data = mem;
  if (mem == 0) {
    form_alert(1,"[3][no Mem in unpack][OK]");
  }
  end = *cursor;
  *cursor = end + -size;
  movmem(end + -size,pic->data,size);
  *cursor = *cursor + size;
  pic->size = size;
  swap_word_bytes(pic->data,size);
  metafile_bounds(pic->data,&left,&top,&right,&bottom);
  pic->left = 0;
  pic->top = 0;
  pic->width = right - left;
  pic->height = bottom - top;
  SetRect(&pic->frame,0,0,right - left,bottom - top);
}

/* Ghidra address 0x0001ea76: close_file_and_free_buffer */
/* Close a file and release its associated read buffer */
void close_file_and_free_buffer(fd,buf)
int fd;
void *buf;

{
  close(fd);
  free(buf);
}

/* Ghidra address 0x0001ea96: init_dialog_states */
/* Set the dialogs' radio buttons from the current settings */

void init_dialog_states()

{
  short w;
  short h;
  short y;
  short x;
  OBJECT *tree;
  
  /* x, y, w and h are never set, in the original too: with redraw 0, objc_change does not use its
     clipping rectangle */
  rsrc_gaddr(R_TREE,1,&tree);
  objc_change(tree,2,0,x,y,w,h,1,0);
  rsrc_gaddr(R_TREE,10,&tree);
  objc_change(tree,0x24,0,x,y,w,h,1,0);
  objc_change(tree,0x1f,0,x,y,w,h,1,0);
  objc_change(tree,0x1a,0,x,y,w,h,1,0);
  objc_change(tree,0x2d,0,x,y,w,h,1,0);
  objc_change(tree,0x15,0,x,y,w,h,1,0);
  objc_change(tree,0x10,0,x,y,w,h,1,0);
  objc_change(tree,0xb,0,x,y,w,h,1,0);
  objc_change(tree,6,0,x,y,w,h,1,0);
  rsrc_gaddr(R_TREE,0xb,&tree);
  objc_change(tree,0x26,0,x,y,w,h,1,0);
  objc_change(tree,0x21,0,x,y,w,h,1,0);
  objc_change(tree,8,0,x,y,w,h,1,0);
  objc_change(tree,0xc,0,x,y,w,h,1,0);
  objc_change(tree,0x10,0,x,y,w,h,1,0);
  objc_change(tree,0x14,0,x,y,w,h,1,0);
  objc_change(tree,0x18,0,x,y,w,h,1,0);
  objc_change(tree,0x1a,0,x,y,w,h,1,0);
  objc_change(tree,0x1b,0,x,y,w,h,1,0);
  rsrc_gaddr(R_TREE,0xc,&tree);
  objc_change(tree,4,0,x,y,w,h,1,0);
}

/* Ghidra address 0x0001ef6a: level_passthrough_stub */
/* The original is a single rts.  Both callers have just loaded g_status.level
   into D0 and only call this function when that byte is at least 8. */

int level_passthrough_stub()

{
  int level;

  level = g_status.level;
  return level;
}

/* Ghidra address 0x0001ef6c: resupply_step_hook_stub */
/* Empty (rts only); called from tender_resupply */

void resupply_step_hook_stub(param_1)
int param_1;

{
}

/* Ghidra address 0x0001ef6e: swap_periscope_target_stub */
/* Empty (rts only). sort_periscope_targets_by_distance calls it to swap entries, so the periscope list is never
   actually sorted */

void swap_periscope_target_stub(param_1,param_2)
int *param_1;
int *param_2;

{
}

/* Ghidra address 0x0001ef70: handle_content_click */
/* Mouse click in a window */

void handle_content_click(window,gs,ev)
GrafPort *window;
GameState *gs;
EventRecord *ev;

{
  bool inside;
  
  inside = PtInRect(&ev->where,port_rects);
  if (inside) {
    sonar_report(gs);
    return;
  }
  inside = PtInRect(&ev->where,port_rects + 4);
  if (inside) {
    SetPort(port_panel);
    click_control_panel(gs,&ev->where);
    return;
  }
  if (g_map_mode == MAP_SCREEN) {
    inside = PtInRect(&ev->where,port_rects + 5);
    if (inside) {
      if ((g_status.damaged_systems[SYS_PERISCOPE] == SYSTEM_DAMAGED) && ((gs->sub).depth.value < 1500)) {
        g_periscope_mode = VIEW_BRIDGE;
      }
      else {
        g_periscope_mode = VIEW_PERISCOPE;
      }
      g_map_mode = MAIN_SCREEN;
      redraw_port(port_view,gs);
      redraw_port(port_minichart,gs);
      redraw_port(port_damage,gs);
      return;
    }
    inside = PtInRect(&ev->where,port_rects + 7);
    if (inside) {
      SetPort(port_mine_control);
      toggle_tube_load_from_click(&gs->sub,&ev->where);
      return;
    }
  }
  if (g_map_mode == MAIN_SCREEN) {
    inside = PtInRect(&ev->where,port_rects + 1);
    if (inside) {
      g_map_mode = MAP_SCREEN;
      g_periscope_mode = VIEW_BRIDGE;
      redraw_port(port_mine_control,gs);
      redraw_port(port_map,gs);
      return;
    }
    inside = PtInRect(&ev->where,port_rects + 2);
    if (inside) {
      xo_report(gs);
      return;
    }
    if (g_periscope_mode == VIEW_PERISCOPE) {
      inside = PtInRect(&ev->where,port_rects + 3);
      if (inside && ((gs->sub).depth.value < 1500)) {
        SetPort(port_view);
        g_periscope_mode = VIEW_BRIDGE;
        draw_view_background(gs);
        return;
      }
    }
    else {
      inside = PtInRect(&ev->where,port_rects + 3);
      if (inside) {
        g_periscope_mode = VIEW_PERISCOPE;
        draw_view_background(gs);
        return;
      }
    }
  }
}

/* Ghidra address 0x0001f1dc: click_control_panel */
/* Click on the control panel: speed, rudder, dive, tubes */

void click_control_panel(gs,pt)
GameState *gs;
Point *pt;

{
  bool inside;
  PanelZone candidate;
  PanelZone zone;
  
  GlobalToLocal(pt);
  zone = PANEL_ZONE_NONE;
  for (candidate = PANEL_ZONE_TUBES; candidate < PANEL_ZONE_COUNT;
      candidate = candidate + 1) {
    inside = PtInRect(pt,panel_zones + candidate);
    if (inside) {
      zone = candidate;
    }
  }
  switch(zone) {
  case PANEL_ZONE_TUBES:
    handle_torpedo_panel_click(&gs->sub,pt);
    break;
  case PANEL_ZONE_THROTTLE:
    set_throttle_from_click(&(gs->sub).throttle,pt);
    break;
  case PANEL_ZONE_HELM:
    click_rudder_planes(&gs->sub,pt);
    break;
  case PANEL_ZONE_PERISCOPE:
    handle_periscope_control_click(gs,pt);
    break;
  case PANEL_ZONE_POWER:
    click_power_buttons(&gs->sub,pt);
  }
}

/* Ghidra address 0x0001f2b0: handle_torpedo_panel_click */
/* Toggle a bow/stern door or fire the clicked tube's torpedo or mine */

void handle_torpedo_panel_click(sub,mouse)
Sub *sub;
Point *mouse;

{
  static byte snd_click[14] = {220,0,0,0,0,0,0,56,16,0,0,0,6,16}; /* 00029ffc; YM2149 register image for play_sound(). */
  int i;
  bool on_door;
  bool on_tube;
  TubePanel *tp;
  bool now_open;
  char tube;
  
  tp = &sub->tube_panel;
  on_door = PtInRect(mouse,&stern_doors_rect);
  if (on_door && (g_status.damaged_systems[SYS_AFT_TORPEDO] == SYSTEM_INTACT)) {
    now_open = tp->stern_open == DOORS_CLOSED;
    tp->stern_open = now_open;
    if (now_open) {
      CopyBits(&pic_map_screen,&stern_doors_rect,&door_button_lit);
    }
    else {
      CopyBits(&pic_main_screen,&stern_doors_rect,&door_button_unlit);
    }
    play_sound((char *)snd_click);
  }
  on_door = PtInRect(mouse,&bow_doors_rect);
  if (on_door && (g_status.damaged_systems[SYS_FORWARD_TORPEDO] == SYSTEM_INTACT)) {
    now_open = (sub->tube_panel).bow_open == DOORS_CLOSED;
    (sub->tube_panel).bow_open = now_open;
    if (now_open) {
      CopyBits(&pic_map_screen,&bow_doors_rect,&door_button_lit);
    }
    else {
      CopyBits(&pic_main_screen,&bow_doors_rect,&door_button_unlit);
    }
    play_sound((char *)snd_click);
  }
  if ((sub->depth).value < 6000) {
    tube = 0;
    for (i = 1; i < 11; i = i + 1) {
      on_tube = PtInRect(mouse,tube_rects + i);
      if (on_tube) {
        tube = i;
      }
    }
    i = tube;
    if (((i != 0) && (tp->tubes[i].run_time < 1)) &&
       ((((sub->tube_panel).bow_open != DOORS_CLOSED && (i < 7)) ||
        ((tp->stern_open != DOORS_CLOSED && ('\x06' < tube)))))) {
      i = tube;
      if (tp->tubes[i].is_mine == LOAD_TORPEDO) {
        if (0 < (sub->tube_panel).torpedoes) {
          launch_torpedo(sub,tube);
        }
      }
      else {
        lay_mine((sub->tube_panel).tubes + i,sub,sub->x10,sub->y10,i);
      }
    }
  }
}

/* Ghidra address 0x0001f4cc: handle_periscope_control_click */
/* Toggle the periscope or select its direction from the clicked bitmap hotspot */

void handle_periscope_control_click(gs,pt)
GameState *gs;
Point *pt;

{
  bool on_button;
  short color;
  short pel;
  Periscope *periscope;
  PeriscopeDirection old_direction;
  
  periscope = &(gs->sub).periscope;
  old_direction = (gs->sub).periscope.direction;
  on_button = PtInRect(pt,&periscope->button);
  if (!on_button || (g_status.damaged_systems[SYS_PERISCOPE] == SYSTEM_DAMAGED)) {
    pt->h = pt->h + -546;
    pt->v = pt->v + 55;
    xbios(Setscreen,pic_map_screen.fd_addr,-1,-1);
    v_get_pixel(vdi_handle,pt->h,pt->v,&pel,&color);
    xbios(Setscreen,phys_screen,-1,-1);
    if ((pel == 1) || (pel == 2)) {
      if ((color == 2) && (21 < pt->h)) {
        periscope->direction = LOOK_STARBOARD;
      }
      if ((color == 2) && (pt->h < 21)) {
        periscope->direction = LOOK_PORT;
      }
      if ((color == 3) && (pt->v < 72)) {
        periscope->direction = LOOK_AHEAD;
      }
      if ((color == 3) && (72 < pt->v)) {
        periscope->direction = LOOK_ASTERN;
      }
      if (old_direction != periscope->direction) {
        draw_periscope_direction_indicator(periscope);
        draw_view_background(gs);
        view_count = 0;
      }
    }
  }
  else {
    periscope->up = periscope->up == PERISCOPE_DOWN;
    draw_periscope_lamp(periscope);
    draw_view_background(gs);
  }
}

/* Ghidra address 0x0001f670: click_power_buttons */
/* Electric / off / diesel; diesels only above Diesel Depth and with fuel */

void click_power_buttons(sub,pt)
Sub *sub;
Point *pt;

{
  int button_row;
  
  button_row = (pt->v + -31) / 9;
  if (button_row == 1) {
    (sub->power).mode = PROP_OFF;
    (sub->power_flash).kind = FLASH_OFF;
    flash_button(&sub->power_flash);
  }
  else if (button_row == 0) {
    if ((0 < (sub->battery).value) && (g_status.damaged_systems[SYS_BATTERY] == SYSTEM_INTACT)) {
      (sub->power).mode = PROP_ELECTRIC;
      (sub->power_flash).kind = FLASH_OFF;
      flash_button(&sub->power_flash);
    }
  }
  else if (button_row == 2) {
    if (((((sub->depth).value < (char)g_sub_settings.diesel_depth * 1000 + 100) &&
         (0 < (sub->fuel).value)) && (g_status.damaged_systems[SYS_ENGINE_ROOM] == SYSTEM_INTACT)) &&
       (((sub->power).mode = PROP_DIESEL, (sub->battery).value < 1000000 &&
        (g_status.damaged_systems[SYS_BATTERY] == SYSTEM_INTACT)))) {
      (sub->power_flash).kind = FLASH_ON;
      flash_button(&sub->power_flash);
    }
  }
  draw_power_buttons(&sub->power);
}

/* Ghidra address 0x0001f772: toggle_tube_load_from_click */
/* Toggle the clicked idle tube between torpedo and mine load */

void toggle_tube_load_from_click(sub,pt)
Sub *sub;
Point *pt;

{
  bool inside;
  int i;
  
  SetPort(port_mine_control);
  GlobalToLocal(pt);
  for (i = 1; i < 11; i = i + 1) {
    inside = PtInRect(pt,mine_rects + i);
    if (inside) {
      vsf_color(vdi_handle,COLOR_BLUE);
      vsf_style(vdi_handle,PAT_SHADE_1);
      vsl_color(vdi_handle,COLOR_BLUE);
      vsm_color(vdi_handle,COLOR_BLUE);
      vsf_interior(vdi_handle,FIS_SOLID);
      if (((sub->tube_panel).tubes[i].is_mine == LOAD_MINE) &&
         ((sub->tube_panel).tubes[i].run_time < 1)) {
        InvertRect(mine_rects + i);
        (sub->tube_panel).tubes[i].is_mine = LOAD_TORPEDO;
        sub->mines = sub->mines + 1;
      }
      else if ((0 < (char)sub->mines) && ((sub->tube_panel).tubes[i].run_time < 1)) {
        InvertRect(mine_rects + i);
        (sub->tube_panel).tubes[i].is_mine = LOAD_MINE;
        sub->mines = sub->mines - 1;
      }
    }
  }
  redraw_mines_left(sub);
  draw_tube_panel(&sub->tube_panel);
}

/* Ghidra address 0x0001f936: click_rudder_planes */
/* Rudder (system 12) and dive-plane (system 13) buttons */

void click_rudder_planes(sub,pt)
Sub *sub;
Point *pt;

{
  bool inside;
  
  if (g_status.damaged_systems[SYS_DIVE_PLANES] == SYSTEM_INTACT) {
    inside = PtInRect(pt,&helm_up_rect);
    if (inside) {
      (sub->helm).dive_planes = PLANES_UP;
      draw_helm_buttons(&sub->helm);
    }
    inside = PtInRect(pt,&helm_down_rect);
    if (inside && !g_status.aground) {
      (sub->helm).dive_planes = PLANES_DOWN;
      draw_helm_buttons(&sub->helm);
    }
  }
  if (g_status.damaged_systems[SYS_RUDDER] == SYSTEM_INTACT) {
    inside = PtInRect(pt,&helm_left_rect);
    if (inside) {
      (sub->helm).rudder = RUDDER_LEFT;
      draw_helm_buttons(&sub->helm);
    }
    inside = PtInRect(pt,&helm_right_rect);
    if (inside) {
      (sub->helm).rudder = RUDDER_RIGHT;
      draw_helm_buttons(&sub->helm);
    }
  }
  inside = PtInRect(pt,&helm_centre_rect);
  if (inside) {
    if (g_status.damaged_systems[SYS_RUDDER] == SYSTEM_INTACT) {
      (sub->helm).rudder = RUDDER_CENTRE;
    }
    if (g_status.damaged_systems[SYS_DIVE_PLANES] == SYSTEM_INTACT) {
      (sub->helm).dive_planes = PLANES_CENTRE;
    }
    draw_helm_buttons(&sub->helm);
  }
}

/* Ghidra address 0x0001fa58: set_throttle_from_click */
/* Set the throttle notch from a click and redraw its knob */

void set_throttle_from_click(t,pt)
Throttle *t;
Point *pt;

{
  int old_offset;
  sbyte new_setting;
  Rect r;
  Rect r2;
  int old_knob_y;
  
  new_setting = 4 - (char)((pt->v + -11) / 7);
  t->setting = new_setting;
  if (new_setting != t->shown) {
    old_offset = (4 - t->shown) * 7;
    old_knob_y = old_offset + 11;
    SetRect(&r,435,old_offset + 151,450,old_offset + 155);
    SetRect(&r2,435,old_knob_y,450,old_knob_y + 4);
    CopyBits(&pic_main_screen,&r2,&r);
    draw_throttle_knob(t);
    t->shown = t->setting;
  }
}

/* Ghidra address 0x0001fb28: handle_ctrl_key */
/* Ctrl+key shortcuts select their corresponding menu command. */

void handle_ctrl_key(gs,key)
GameState *gs;
long key;

{
  menu_hit_menu = MENU_NONE;
  switch (key) {
  case CTRL_D:
    menu_hit_menu = MENU_SPECIAL;
    menu_hit_item = 1;
    break;
  case CTRL_V:
    menu_hit_menu = MENU_MISSION;
    menu_hit_item = 2;
    break;
  case CTRL_M:
    menu_hit_menu = MENU_MISSION;
    menu_hit_item = 1;
    break;
  case CTRL_S:
    menu_hit_menu = MENU_SETTINGS;
    menu_hit_item = 2;
    break;
  case CTRL_L:
    menu_hit_menu = MENU_SETTINGS;
    menu_hit_item = 1;
    break;
  case CTRL_T:
    menu_hit_menu = MENU_REPORTS;
    menu_hit_item = 4;
    break;
  case CTRL_E:
    menu_hit_menu = MENU_REPORTS;
    menu_hit_item = 2;
    break;
  case CTRL_R:
    menu_hit_menu = MENU_REPORTS;
    menu_hit_item = 1;
    break;
  case CTRL_Q:
    menu_hit_menu = MENU_FILE;
    menu_hit_item = 9;
    break;
  case CTRL_N:
    menu_hit_menu = MENU_FILE;
    menu_hit_item = 1;
    break;
  default:
    break;
  }
  if (menu_hit_menu != MENU_NONE) {
    if (menus[menu_hit_menu].disabled[menu_hit_item - 1] == 0) {
      xbios(Giaccess,psg_mixer,0x87);
      handle_menu_command(0,gs);
      if (menu_hit_menu != MENU_MISSION) {
        HiliteMenu(MENU_DESK);
      }
    }
    else {
      menu_hit_menu = MENU_NONE;
    }
  }
}

/* Ghidra address 0x0001fcda: handle_game_key */
/* Keyboard commands: speed, rudder, dive, periscope, radar, tubes, charts */

void handle_game_key(gs,key)
GameState *gs;
char key;

{
  Point click;
  
  if (key < 0x1b) {
    return;
  }
  switch(key) {
  case 0x1b:
    SetPt(&click,305,45);
    handle_torpedo_panel_click(&gs->sub,&click);
    break;
  case 0x1c:
    break;
  case 0x1d:
    break;
  case 0x1e:
    break;
  case 0x1f:
    break;
  case 0x20:
    break;
  case 0x21:
    break;
  case 0x22:
    break;
  case 0x23:
    break;
  case 0x24:
    break;
  case 0x25:
    break;
  case 0x26:
    break;
  case 0x27:
    break;
  case 0x28:
    break;
  case 0x29:
    break;
  case 0x2a:
    break;
  case 0x2b:
    break;
  case 0x2c:
    SetPt(&click,490,45);
    click_rudder_planes(&gs->sub,&click);
    break;
  case 0x2d:
    SetPt(&click,305,30);
    handle_torpedo_panel_click(&gs->sub,&click);
    break;
  case 0x2e:
    break;
  case 0x2f:
    break;
  case 0x30:
    SetPt(&click,358,35);
    handle_torpedo_panel_click(&gs->sub,&click);
    break;
  case 0x31:
    SetPt(&click,330,42);
    handle_torpedo_panel_click(&gs->sub,&click);
    break;
  case 0x32:
    SetPt(&click,358,42);
    handle_torpedo_panel_click(&gs->sub,&click);
    break;
  case 0x33:
    SetPt(&click,389,42);
    handle_torpedo_panel_click(&gs->sub,&click);
    break;
  case 0x34:
    SetPt(&click,330,49);
    handle_torpedo_panel_click(&gs->sub,&click);
    break;
  case 0x35:
    SetPt(&click,358,49);
    handle_torpedo_panel_click(&gs->sub,&click);
    break;
  case 0x36:
    SetPt(&click,389,49);
    handle_torpedo_panel_click(&gs->sub,&click);
    break;
  case 0x37:
    SetPt(&click,330,28);
    handle_torpedo_panel_click(&gs->sub,&click);
    break;
  case 0x38:
    SetPt(&click,360,27);
    handle_torpedo_panel_click(&gs->sub,&click);
    break;
  case 0x39:
    SetPt(&click,330,35);
    handle_torpedo_panel_click(&gs->sub,&click);
    break;
  case 0x3a:
    break;
  case 0x3b:
    break;
  case 0x3c:
    SetPt(&click,567,22);
    handle_periscope_control_click(gs,&click);
    break;
  case 0x3d:
    break;
  case 0x3e:
    break;
  case 0x3f:
    break;
  case 0x40:
    break;
  case 0x41:
    break;
  case 0x42:
    goto key_b_electric;
  case 0x43:
    goto key_c_bridge;
  case 0x44:
    goto key_d_diesel;
  case 0x45:
    goto key_e_throttle_1;
  case 0x46:
    break;
  case 0x47:
    goto key_g_plot_sub;
  case 0x48:
    break;
  case 0x49:
    SetPt(&click,567,12);
    handle_periscope_control_click(gs,&click);
    break;
  case 0x4a:
    SetPt(&click,558,17);
    handle_periscope_control_click(gs,&click);
    break;
  case 0x4b:
    SetPt(&click,600,15);
    handle_periscope_control_click(gs,&click);
    break;
  case 0x4c:
    SetPt(&click,577,17);
    handle_periscope_control_click(gs,&click);
    break;
  case 0x4d:
    goto key_m_map;
  case 0x4e:
    break;
  case 0x4f:
    goto key_o_power_off;
  case 0x50:
    goto key_p_periscope;
  case 0x51:
    goto key_q_reverse;
  case 0x52:
    goto key_r_throttle_2;
  case 0x53:
    goto key_s_plot_tender;
  case 0x54:
    goto key_t_throttle_3;
  case 0x55:
    break;
  case 0x56:
    break;
  case 0x57:
    goto key_w_stop;
  case 0x58:
    break;
  case 0x59:
    goto key_y_throttle_4;
  case 0x5a:
    break;
  case 0x5b:
    break;
  case 0x5c:
    break;
  case 0x5d:
    break;
  case 0x5e:
    break;
  case 0x5f:
    break;
  case 0x60:
    break;
  case 0x61:
    break;
  case 0x62:
key_b_electric:
    SetPt(&click,460,35);
    click_power_buttons(&gs->sub,&click);
    break;
  case 99:
key_c_bridge:
    if ((gs->sub).depth.value < 0x5dc) {
      g_periscope_mode = VIEW_BRIDGE;
      g_map_mode = MAIN_SCREEN;
      redraw_port(port_view,gs);
      redraw_port(port_minichart,gs);
      redraw_port(port_damage,gs);
    }
    break;
  case 100:
key_d_diesel:
    SetPt(&click,460,55);
    click_power_buttons(&gs->sub,&click);
    break;
  case 0x65:
key_e_throttle_1:
    SetPt(&click,360,35);
    set_throttle_from_click(&(gs->sub).throttle,&click);
    break;
  case 0x66:
    break;
  case 0x67:
key_g_plot_sub:
    plot_sub_on_chart((gs->sub).x,(gs->sub).y);
    break;
  case 0x68:
    break;
  case 0x69:
    SetPt(&click,490,15);
    click_rudder_planes(&gs->sub,&click);
    break;
  case 0x6a:
    SetPt(&click,460,25);
    click_rudder_planes(&gs->sub,&click);
    break;
  case 0x6b:
    SetPt(&click,490,30);
    click_rudder_planes(&gs->sub,&click);
    break;
  case 0x6c:
    SetPt(&click,520,25);
    click_rudder_planes(&gs->sub,&click);
    break;
  case 0x6d:
key_m_map:
    if (g_map_mode == MAIN_SCREEN) {
      g_periscope_mode = VIEW_BRIDGE;
      g_map_mode = MAP_SCREEN;
      redraw_port(port_map,gs);
      redraw_port(port_mine_control,gs);
    }
    break;
  case 0x6e:
    break;
  case 0x6f:
key_o_power_off:
    SetPt(&click,460,45);
    click_power_buttons(&gs->sub,&click);
    break;
  case 0x70:
key_p_periscope:
    if (g_periscope_mode == VIEW_BRIDGE) {
      g_periscope_mode = VIEW_PERISCOPE;
      g_map_mode = MAIN_SCREEN;
      redraw_port(port_view,gs);
      redraw_port(port_minichart,gs);
      redraw_port(port_damage,gs);
    }
    break;
  case 0x71:
key_q_reverse:
    SetPt(&click,360,48);
    set_throttle_from_click(&(gs->sub).throttle,&click);
    break;
  case 0x72:
key_r_throttle_2:
    SetPt(&click,360,26);
    set_throttle_from_click(&(gs->sub).throttle,&click);
    break;
  case 0x73:
key_s_plot_tender:
    if (((((gs->sub).ships[0].x / 50000 == (gs->sub).x / 50000) &&
         ((gs->sub).ships[0].y / 50000 == (gs->sub).y / 50000)) || (g_map_mode != MAIN_SCREEN)) &&
       (0 < (gs->sub).ships[0].hit_points)) {
      plot_sub_on_chart((gs->sub).ships[0].x,(gs->sub).ships[0].y);
    }
    break;
  case 0x74:
key_t_throttle_3:
    SetPt(&click,360,20);
    set_throttle_from_click(&(gs->sub).throttle,&click);
    break;
  case 0x75:
    break;
  case 0x76:
    break;
  case 0x77:
key_w_stop:
    SetPt(&click,360,42);
    set_throttle_from_click(&(gs->sub).throttle,&click);
    break;
  case 0x78:
    break;
  case 0x79:
key_y_throttle_4:
    SetPt(&click,360,14);
    set_throttle_from_click(&(gs->sub).throttle,&click);
  }
}

/* Ghidra address 0x000205e8: plot_sub_on_chart */

void plot_sub_on_chart(x,y)
int x;
int y;

{
  short py;
  short px;
  short i;
  
  if (g_map_mode == MAIN_SCREEN) {
    SetPort(port_minichart);
    px = ((x % 50000) / 368);
    py = ((y % 50000) / 794);
  }
  else {
    SetPort(port_map);
    px = x / 727 + 22;
    py = (y / 1590);
  }
  vswr_mode(vdi_handle,MD_XOR);
  vsl_type(vdi_handle,SOLID);
  vsl_color(vdi_handle,COLOR_WHITE);
  px = (qd->thePort->portRect).left + px;
  py = (qd->thePort->portRect).top + py;
  for (i = 1; i < 6; i = i + 2) {
    v_ellipse(vdi_handle,px,py,i << 1,i);
  }
  for (i = 5; 0 < i; i = i + -2) {
    v_ellipse(vdi_handle,px,py,i << 1,i);
  }
}

/* Ghidra address 0x00020774: show_captains_log */
/* Captain's log: missions and ships sunk with dates. The original passes the address of
   Sub.captains_log, at GameState+0x5C4, and never reads it. sunk_count is never set to 0, also in the
   original (-0x14(a6)), so the count starts from what is on the stack. */

void show_captains_log(log)
byte *log;

{
  int key_status;
  ShipClass SVar1;
  short key;
  Rect r;
  char date_text [30];
  char total_text [200];
  char text [20];
  int rec;
  char rec_name [32];
  int fd;
  int sunk_count;
  int shown;
  int total_tons;
  int line;
  int i;
  
  shown = 0;
  total_tons = 0;
  line = 0;
  FSOpen("ShipList",0,&fd);
  SetPort(screen_port);
  SetRect(&r,0,0,639,199);
  EraseRect(&r);
  draw_log_frame();
  for (i = 0; i < SHIP_NAME_COUNT; i = i + 1) {
    if (0 < g_name_used[i]) {
      sunk_count = sunk_count + 1;
    }
  }
  for (i = 0; i < SHIP_NAME_COUNT; i = i + 1) {
    if ((line == 10) && (shown < sunk_count + 1)) {
      line = 0;
      MoveTo(215,195);
      DrawString("[press a key to continue]");
      key = 0;
      while (key == 0) {
        key_status = gemdos(Cconis);
        key = key_status;
      }
      gemdos(Crawcin);
      SetRect(&r,0,0,639,199);
      EraseRect(&r);
      draw_log_frame();
    }
    if (0 < g_name_used[i]) {
      line = line + 1;
      shown = shown + 1;
      SetFPos(fd,fsFromStart,i * 38);
      FSRead(fd,0x26,&rec);
      MoveTo(12,line * 14 + 20);
      SVar1 = ship_class_from_name_index(i);
      switch(SVar1) {
      case PT_BOAT:
        strcat(rec_name," - PT");
        break;
      case DESTROYER:
        strcat(rec_name," - DS");
        break;
      case FREIGHTER:
        strcat(rec_name," - FR");
        break;
      case TROOP_CARRIER:
        strcat(rec_name," - TC");
        break;
      case TANKER:
        strcat(rec_name," - TK");
      }
      DrawString(rec_name);
      MoveTo(250,line * 14 + 20);
      DrawNumber(rec,text);
      total_tons = rec + total_tons;
      DrawString(text);
      MoveTo(425,line * 14 + 20);
      DrawNumber(g_name_used[i],date_text);
      text[0] = date_text[0];
      text[1] = date_text[1];
      text[2] = 0;
      strcat(text,"-");
      DrawString(text);
      DrawNumber(g_name_used[i],date_text);
      text[0] = date_text[2];
      text[1] = date_text[3];
      text[2] = 0;
      MoveTo(450,line * 14 + 20);
      DrawString(text);
      MoveTo(470,line * 14 + 20);
      DrawString("-1943");
    }
  }
  MoveTo(12,195);
  strcpy(total_text,"Total tonnage sunk    ");
  DrawNumber(total_tons,text);
  strcat(total_text,text);
  DrawString(total_text);
  MoveTo(375,195);
  strcpy(total_text,"Total Ships    ");
  DrawNumber(shown,text);
  strcat(total_text,text);
  DrawString(total_text);
  FSClose(fd);
  key = 0;
  while (key == 0) {
    key_status = gemdos(Cconis);
    key = key_status;
  }
  gemdos(Crawcin);
  EraseRect(&r);
  DrawMenuBar();
  HiliteMenu(MENU_DESK);
  update_pending = UPDATE_REQUESTED;
}

/* Ghidra address 0x00020c20: draw_log_frame */
void draw_log_frame()

{
  MoveTo(12,12);
  DrawString("Ship Name");
  MoveTo(250,12);
  DrawString("Tonnage");
  MoveTo(437,12);
  DrawString("Date Sunk");
  MoveTo(0,16);
  LineTo(639,16);
  MoveTo(225,16);
  LineTo(225,185);
  MoveTo(412,16);
  LineTo(412,185);
  MoveTo(0,185);
  LineTo(639,185);
}

/* Ghidra address 0x00020d0e: show_growlers_flag */
/* Reports > Growler's Flag: missions completed per type */

void show_growlers_flag()

{
  int len;
  char str [500];
  char plural_text [255];
  char summary_text [255];
  char mine_text [255];
  char rescue_text [255];
  char destroy_text [255];
  char total_text [255];
  
  DrawNumber(g_progress.destroy_done,destroy_text);
  DrawNumber(g_progress.rescue_done,rescue_text);
  DrawNumber(g_progress.mine_done,mine_text);
  if (g_progress.mine_done + g_progress.rescue_done + g_progress.destroy_done < 1) {
    strcpy(summary_text,"No missions completed.");
  }
  else {
    strcpy(summary_text,"You have completed ");
    DrawNumber(g_progress.mine_done + g_progress.rescue_done + g_progress.destroy_done,total_text);
    strcat(summary_text,total_text);
    if (g_progress.mine_done + g_progress.rescue_done + g_progress.destroy_done < 2) {
      strcpy(plural_text," mission");
    }
    else {
      strcpy(plural_text," missions");
    }
    strcat(summary_text,plural_text);
  }
  strcpy(str,"[0][    Growler\'s Flag|");
  strcat(str,"Destroy : ");
  strcat(str,destroy_text);
  len = strlen(rescue_text);
  if (0 < len) {
    strcat(str,"|");
    strcat(str,"Rescue  : ");
    strcat(str,rescue_text);
    len = strlen(mine_text);
    if (0 < len) {
      strcat(str,"|");
      strcat(str,"Mine    : ");
      strcat(str,mine_text);
      len = strlen(summary_text);
      if (0 < len) {
        strcat(str,"|");
        strcat(str,summary_text);
      }
    }
  }
  strcat(str,"][OK]");
  form_alert(1,str);
}

/* Ghidra address 0x00020f1c: handle_menu_command */
/* Menu dispatcher */

void handle_menu_command(menu_hit,gs)
int menu_hit;
GameState *gs;

{
  bool ok;
  int tmp;
  short item;
  
  item = menu_hit_item;
  switch(menu_hit_menu) {
  case 0:
    if (item == 1) {
      about_dialog();
    }
    break;
  case 1:
    if (item < 1) break;
    switch(item) {
    case 1:
      ok = confirm_new_game(gs);
      if (ok) {
        rsrc_free();
        load_resource_file("gatorsc.rsc");
        init_dialog_states();
        redraw_all(gs);
        loadout_dialog(gs);
        draw_torpedo_count(&(gs->sub).tube_panel);
        draw_mines_left(&gs->sub);
      }
      goto menu_done;
    case 2:
      goto menu_done;
    case 3:
      break;
    case 4:
      break;
    case 5:
      break;
    case 6:
      break;
    case 7:
      break;
    case 8:
      goto menu_done;
    case 9:
      quit_dialog();
    default:
      goto menu_done;
    }
    ok = save_load_dialog(gs,item + -2);
    if (ok) {
      rsrc_free();
      load_resource_file("gatorsc.rsc");
      init_dialog_states();
      redraw_all(gs);
    }
    break;
  case 2:
    if (item == 2) {
      DisableItem(menu_game,2);
      EnableItem(menu_game,1);
      g_status.suspended = GAME_RUNNING;
    }
    else if (item == 1) {
      g_status.suspended = GAME_SUSPENDED;
      DisableItem(menu_game,1);
      EnableItem(menu_game,2);
    }
    break;
  case 3:
    if (0 < item) {
      switch(item) {
      case 1:
        sonar_report(gs);
        break;
      case 2:
        xo_report(gs);
        break;
      case 3:
        show_target_book();
        break;
      case 4:
        mission_time_alert(gs);
        break;
      case 5:
        break;
      case 6:
        show_captains_log((gs->sub).captains_log);
        break;
      case 7:
        show_growlers_flag();
      }
    }
    break;
  case 4:
    if (0 < item) {
      switch(item) {
      case 1:
        level_dialog();
        break;
      case 2:
        g_status.sound_on = g_status.sound_on == SOUND_OFF;
        CheckItem(menu_settings,2,(char)g_status.sound_on);
        break;
      case 3:
        break;
      case 4:
        g_status.daytime = DAY_TIME;
        DisableItem(menu_settings,4);
        EnableItem(menu_settings,5);
        if (g_map_mode == MAIN_SCREEN) {
          draw_view_background(gs);
        }
        break;
      case 5:
        g_status.daytime = NIGHT_TIME;
        DisableItem(menu_settings,5);
        EnableItem(menu_settings,4);
        if (g_map_mode == MAIN_SCREEN) {
          draw_view_background(gs);
        }
        break;
      case 6:
        break;
      case 7:
        sub_settings_dialog();
        break;
      case 8:
        ship_settings_dialog();
      }
    }
    break;
  case 5:
    if (item == 4) {
      extra_missions_dialog(gs);
    }
    else if (item == 2) {
      if (((char)g_status.level < 8) || (tmp = level_passthrough_stub(), tmp != 0)) {
        ok = true;
      }
      else {
        ok = false;
      }
      radio_message_page((gs->sub).mission.orders,ok,false);
    }
    else if (item == 1) {
      if ((char)g_status.level < 6) {
        tmp = TickCount();
        start_mission(gs,tmp % 15 + 1);
      }
      else {
        tmp = TickCount();
        start_mission(gs,tmp % 20 + 1);
      }
    }
    break;
  case 6:
    if (item == 3) {
      radio_for_help(gs);
    }
    else if (item == 2) {
      show_history();
    }
    else if (item == 1) {
      g_status.time_scale = 11 - g_status.time_scale;
      g_status.rapid_sub = g_status.rapid_sub == RAPID_SUB_OFF;
      CheckItem(menu_special,1,(char)g_status.rapid_sub);
    }
  }
menu_done:
  HiliteMenu(MENU_DESK);
}

/* Ghidra address 0x000213ea: tender_resupply */
/* Refuel, recharge, repair all systems, choose loadout again and reload torpedoes; puts the tender
   back on its route (waypoint 1) after Radio for help */

void tender_resupply(gs)
GameState *gs;

{
  static byte snd_pump[14] = {255,0,0,0,0,0,0,56,16,0,0,0,3,4}; /* 0002a026; YM2149 register image for play_sound(). */
  DamageSystem sys;
  int delay;
  LevelGauge *gauge;
  int new_torpedoes;
  int old_torpedoes;
  int *torpedoes_p;
  
  SetPort(port_panel);
  while ((gs->sub).fuel.value < 390000) {
    gauge = &(gs->sub).fuel;
    gauge->value = gauge->value + 10000;
    play_sound((char *)snd_pump);
    DELAY_LOOP(delay,12000);
    update_level_readout(&(gs->sub).fuel);
    resupply_step_hook_stub(500);
  }
  (gs->sub).fuel.value = 400000;
  update_level_readout(&(gs->sub).fuel);
  while ((gs->sub).battery.value < 990000) {
    gauge = &(gs->sub).battery;
    gauge->value = gauge->value + 10000;
    play_sound((char *)snd_pump);
    DELAY_LOOP(delay,12000);
    update_level_readout(&(gs->sub).battery);
    resupply_step_hook_stub(250);
  }
  (gs->sub).battery.value = 1000000;
  update_level_readout(&(gs->sub).battery);
  (gs->sub).power_flash.kind = FLASH_OFF;
  flash_button(&(gs->sub).power_flash);
  for (sys = SYS_PERISCOPE; sys < DAMAGE_SYSTEM_COUNT; sys = sys + SYS_CONTROL_ROOM) {
    g_status.damaged_systems[sys] = SYSTEM_INTACT;
    draw_damage_panel(&gs->sub,sys);
  }
  g_condition.hull_damage = 0;
  old_torpedoes = (gs->sub).tube_panel.torpedoes;
  loadout_dialog(gs);
  new_torpedoes = (gs->sub).tube_panel.torpedoes;
  (gs->sub).tube_panel.torpedoes = old_torpedoes;
  (gs->sub).damage_flash.kind = FLASH_OFF;
  if ((gs->sub).ships[0].next_waypoint == 0) {
    (gs->sub).ships[0].next_waypoint = 1;
  }
  redraw_all(gs);
  SetPort(port_panel);
  while ((gs->sub).tube_panel.torpedoes < new_torpedoes) {
    torpedoes_p = &(gs->sub).tube_panel.torpedoes;
    *torpedoes_p = *torpedoes_p + 1;
    play_sound((char *)snd_pump);
    DELAY_LOOP(delay,12000);
    draw_torpedo_count(&(gs->sub).tube_panel);
    resupply_step_hook_stub(350);
  }
  (gs->sub).tube_panel.torpedoes = new_torpedoes;
  draw_torpedo_count(&(gs->sub).tube_panel);
  EnableItem(menu_special,3);
}

/* Ghidra address 0x00021610: xo_report */
/* Executive Officer's status report */

void xo_report(gs)
GameState *gs;

{
  int len;
  char alert_str [500];
  char str [99];
  char str_hull [99];
  char str_gas [99];
  char str_fuel [99];
  char str_bat [99];
  
  alert_str[0] = 0;
  str_hull[0] = 0;
  str_gas[0] = 0;
  str_fuel[0] = 0;
  str_bat[0] = 0;
  if ((gs->sub).power_flash.count == 0) {
    if ((gs->sub).battery.value < 1) {
      strcpy(str_bat,"Battery dead ");
    }
    else if ((gs->sub).battery.low_level < (gs->sub).battery.value) {
      if (g_status.damaged_systems[SYS_BATTERY] == SYSTEM_DAMAGED) {
        strcpy(str_bat,"Battery damaged ");
      }
    }
    else {
      strcpy(str_bat,"Battery low ");
    }
  }
  else {
    strcpy(str_bat,"Battery charging ");
  }
  if ((gs->sub).fuel.value < 1) {
    strcpy(str_fuel,"Fuel empty ");
  }
  else if (g_status.damaged_systems[SYS_FUEL_TANK] == SYSTEM_INTACT) {
    if ((gs->sub).fuel.value <= (gs->sub).fuel.low_level) {
      strcpy(str_fuel,"Fuel low ");
    }
  }
  else {
    strcpy(str_fuel,"Fuel leaking ");
  }
  if ((gs->sub).oxygen.value < 10001) {
    strcpy(str_gas,"O2 low.");
  }
  strcat(str_bat,str_fuel);
  strcat(str_bat,str_gas);
  str_gas[0] = 0;
  str_fuel[0] = 0;
  if (g_status.damaged_systems[SYS_DIVE_PLANES] == SYSTEM_DAMAGED) {
    strcpy(str_fuel,"D-planes damaged ");
  }
  if (g_status.damaged_systems[SYS_RUDDER] == SYSTEM_DAMAGED) {
    strcpy(str_gas,"Rudder damaged");
  }
  strcat(str_fuel,str_gas);
  str_gas[0] = 0;
  if (((g_status.detection < 9001) || (29999 < (gs->sub).depth.value)) ||
     (g_progress.tender_alert != 0)) {
    if (((g_status.detection < 1) || (29999 < (gs->sub).depth.value)) ||
       (g_progress.tender_alert != 0)) {
      if (29999 < (gs->sub).depth.value) {
        strcpy(str_gas,"Extreme Pressure on hull");
      }
    }
    else {
      strcpy(str_gas,"We might have lost them ");
    }
  }
  else {
    strcpy(str_gas,"We\'ve been detected ");
  }
  if ((g_condition.hull_damage < 1) || (19 < g_condition.hull_damage)) {
    if ((g_condition.hull_damage < 20) || (29 < g_condition.hull_damage)) {
      if ((g_condition.hull_damage < 30) || (39 < g_condition.hull_damage)) {
        if (39 < g_condition.hull_damage) {
          strcpy(str_hull,"Extreme damage to sub");
        }
      }
      else {
        strcpy(str_hull,"Sub heavily damaged");
      }
    }
    else {
      strcpy(str_hull,"Sub moderately damaged");
    }
  }
  else {
    strcpy(str_hull,"Sub lightly damaged");
  }
  if ((((str_bat[0] == 0) && (str_fuel[0] == 0)) && (str_gas[0] == 0)) &&
     (str_hull[0] == 0)) {
    strcpy(str_bat,"All secure Captain.");
  }
  while (str_bat[0] == 0) {
    strcpy(str_bat,str_fuel);
    strcpy(str_fuel,str_gas);
    strcpy(str_gas,str_hull);
    str_hull[0] = 0;
  }
  strcpy(str,str_fuel);
  strcat(str,str_gas);
  strcat(str,str_hull);
  if (str[0] != 0) {
    while (str_fuel[0] == 0) {
      strcpy(str_fuel,str_gas);
      strcpy(str_gas,str_hull);
      str_hull[0] = 0;
    }
  }
  str[0] = 0;
  strcat(str,str_gas);
  strcat(str,str_hull);
  if (str[0] != 0) {
    while (str_gas[0] == 0) {
      strcpy(str_gas,str_hull);
      str_hull[0] = 0;
    }
  }
  strcpy(alert_str,"[0][Executive Officer reports..|");
  strcat(alert_str,str_bat);
  len = strlen(str_fuel);
  if (0 < len) {
    strcat(alert_str,"|");
    strcat(alert_str,str_fuel);
    len = strlen(str_gas);
    if (0 < len) {
      strcat(alert_str,"|");
      strcat(alert_str,str_gas);
      len = strlen(str_hull);
      if (0 < len) {
        strcat(alert_str,"|");
        strcat(alert_str,str_hull);
      }
    }
  }
  strcat(alert_str,"][Carry On]");
  form_alert(1,alert_str);
}

/* Ghidra address 0x00021aac: sonar_report */
/* Contact report: distance, speed, level-dependent detail */

void sonar_report(gs)
GameState *gs;

{
  int i;
  char alert_str [500];
  char unit_text [255];
  char range_line [255];
  char speed_line [255];
  char heading_line [255];
  char count_line [255];
  char part_text [259];
  int speed;
  int dist;
  int nearest;
  int nearest_dist;
  int contact_count;
  
  nearest_dist = 4000;
  speed = 0;
  contact_count = 0;
  nearest = 0;
  if (g_status.damaged_systems[SYS_RADAR] == SYSTEM_INTACT) {
    if ((gs->sub).depth.value < 4600) {
      for (i = 0; i <= (char)(gs->sub).mission.ship_count; i = i + 1) {
        dist = distance((gs->sub).x10,(gs->sub).y10,(gs->sub).ships[i].x10,
                        (gs->sub).ships[i].y10);
        if ((dist < 3500) && (0 < (gs->sub).ships[i].hit_points)) {
          contact_count = contact_count + 1;
          if (dist < nearest_dist) {
            nearest = i;
            nearest_dist = dist;
          }
        }
      }
      if (contact_count < 1) {
        strcpy(count_line,"No objects on the scope");
        strcpy(heading_line,"");
        strcpy(speed_line,"");
        strcpy(range_line,"");
      }
      else {
        if (contact_count < 2) {
          strcpy(part_text," object on the scope.");
        }
        else {
          strcpy(part_text," objects on the scope.");
        }
        DrawNumber(contact_count,count_line);
        strcat(count_line,part_text);
        strcpy(heading_line,"Nearest: Heading ");
        DrawNumber((gs->sub).ships[nearest].course / 100,part_text);
        strcat(heading_line,part_text);
        strcpy(speed_line,"Speed ");
        if (g_status.detection < 1) {
          speed = (char)g_status.level + g_ship_settings.cruise_speed;
        }
        else if (nearest != 0) {
          speed = (char)g_status.level +
                  (char)g_ship_settings.battle_speed
                                    [(char)(gs->sub).ships[nearest].ship_class];
        }
        if (nearest == 0) {
          speed = g_ship_settings.cruise_speed + (char)g_status.level;
          if ((gs->sub).ships[0].next_waypoint == 0) {
            speed = speed * 2;
          }
        }
        DrawNumber(speed,part_text);
        strcpy(unit_text," knots...");
        strcat(speed_line,part_text);
        strcat(speed_line,unit_text);
        strcpy(range_line,"Range ");
        DrawNumber(nearest_dist,part_text);
        strcat(range_line,part_text);
        strcpy(unit_text," units.");
        strcat(range_line,unit_text);
      }
    }
    else {
      strcpy(count_line,"Sub too deep for radar");
      strcpy(heading_line,"");
      strcpy(speed_line,"");
      strcpy(range_line,"");
    }
  }
  else {
    strcpy(count_line,"Radar damaged.");
    strcpy(heading_line,"");
    strcpy(speed_line,"");
    strcpy(range_line,"");
  }
  strcpy(alert_str,"[0][Radar Operator reports..|");
  strcat(alert_str,count_line);
  i = strlen(heading_line);
  if (0 < i) {
    strcat(alert_str,"|");
    strcat(alert_str,heading_line);
    i = strlen(speed_line);
    if (0 < i) {
      strcat(alert_str,"|");
      strcat(alert_str,speed_line);
      i = strlen(range_line);
      if (0 < i) {
        strcat(alert_str,"|");
        strcat(alert_str,range_line);
      }
    }
  }
  strcat(alert_str,"][Carry On]");
  form_alert(1,alert_str);
}

/* Ghidra address 0x00021f4c: extra_missions_dialog */
/* Mission > Extra Missions: needs the additional missions disk (file SEANH); then picks a mission
   1-20 from the tick count */

void extra_missions_dialog(gs)
GameState *gs;

{
  int fd;
  int exit_object;
  Dialog *dlg_mem;
  
  dlg_mem = open_dialog(TREE_EXTRA_MISSIONS);
  do_dialog(dlg_mem,&exit_object);
  close_dialog(dlg_mem);
  if (exit_object == 6) {
    fd = open("SEANH",O_RAW);
    if (fd == -1) {
      return;
    }
    fd = TickCount();
    start_mission(gs,fd % 20 + 1);
  }
}

/* Ghidra address 0x00021fce: start_mission */
/* Load mission n, name its ships, reset clock and flags, loadout dialog */

void start_mission(gs,mission)
GameState *gs;
int mission;

{
  int j;
  int sunk_count;
  int i;
  
  sunk_count = 0;
  HideCursor();
  for (i = 0; i < SHIP_NAME_COUNT; i = i + 1) {
    if (0 < g_name_used[i]) {
      sunk_count = sunk_count + 1;
    }
  }
  if (sunk_count < 80) {
    release_names();
    load_mission(&(gs->sub).mission,(gs->sub).ships + 1,mission);
    i = 1;
    while( true ) {
      if ((char)(gs->sub).mission.ship_count < i) break;
      assign_ship_name((gs->sub).ships + i);
      ship_init((gs->sub).ships + i);
      i = i + 1;
    }
    DELAY_LOOP(j,400000);
    radio_message_page((gs->sub).mission.orders,(char)g_status.level < 8,true);
    g_progress.mission_clock = 0;
    g_progress.mission_count = 0;
    g_progress.task_done = TASK_IN_PROGRESS;
    if ((gs->sub).mission.category == MISSION_MINE) {
      ShowCursor();
      loadout_dialog(gs);
      draw_torpedo_count(&(gs->sub).tube_panel);
      draw_mines_left(&gs->sub);
    }
    if ((char)(gs->sub).mission.hours < 15) {
      DisableItem(menu_reports,4);
    }
    else {
      EnableItem(menu_reports,4);
    }
    EnableItem(menu_mission,2);
  }
  else {
    alert("You sunk the entire enemy fleet");
  }
  ShowCursor();
}

/* Ghidra address 0x00022188: radio_message */
/* Print a message, sending it in Morse when sound is on */

bool radio_message(text,wrap,morse)
char *text;
bool wrap;
bool morse;

{
  int key_status;
  Point pt;
  
  while( true ) {
    if (*text == 0) {
      return false;
    }
    key_status = gemdos(Cconis);
    if (key_status != 0) break;
    GetPen(&pt);
    if (((390 < pt.h) && wrap) && (*text == ' ')) {
      MoveTo(3,pt.v + 14);
    }
    if (wrap) {
      DrawChar(*text);
    }
    if (morse) {
      morse_char(*text);
    }
    text = text + 1;
  }
  return true;
}

/* Ghidra address 0x00022244: radio_message_page */
void radio_message_page(text,wrap,morse)
char *text;
bool wrap;
bool morse;

{
  bool send_morse;
  bool aborted;
  int key_status;
  GrafPort *port;
  short key;
  Rect r;
  
  HideCursor();
  GetPort(&port);
  SetPort(screen_port);
  SetRect(&r,0,0,639,199);
  EraseRect(&r);
  MoveTo(3,20);
  if ((g_status.sound_on == SOUND_OFF) || !morse) {
    send_morse = false;
  }
  else {
    send_morse = true;
  }
  aborted = radio_message("  TO: GROWLER",wrap,send_morse);
  if (!aborted) {
    MoveTo(3,34);
    if ((g_status.sound_on == SOUND_OFF) || !morse) {
      send_morse = false;
    }
    else {
      send_morse = true;
    }
    aborted = radio_message("FROM: COMSUBPAC",wrap,send_morse);
    if (!aborted) {
      MoveTo(11,62);
      if ((g_status.sound_on == SOUND_OFF) || !morse) {
        send_morse = false;
      }
      else {
        send_morse = true;
      }
      radio_message(text,wrap,send_morse);
    }
  }
  key = 0;
  while (key == 0) {
    key_status = gemdos(Cconis);
    key = key_status;
  }
  EraseRect(&r);
  DrawMenuBar();
  HiliteMenu(MENU_DESK);
  update_pending = UPDATE_REQUESTED;
  SetPort(port);
  ShowCursor();
}

/* Ghidra address 0x000223be: radio_message_box */
void radio_message_box(text,morse)
char *text;
bool morse;

{
  int stub_ret;
  bool wrap;
  bool send_morse;
  int key_status;
  short key;
  GrafPort *port;
  Rect r;
  
  GetPort(&port);
  SetRect(&r,0,0,639,199);
  SetPort(screen_port);
  EraseRect(&r);
  MoveTo(3,20);
  if (7 < (char)g_status.level) {
    stub_ret = level_passthrough_stub();
    if (stub_ret == 0) {
      wrap = false;
      goto wrap_set;
    }
  }
  wrap = true;
wrap_set:
  if ((g_status.sound_on == SOUND_OFF) || !morse) {
    send_morse = false;
  }
  else {
    send_morse = true;
  }
  radio_message(text,wrap,send_morse);
  key = 0;
  while (key == 0) {
    key_status = gemdos(Cconis);
    key = key_status;
  }
  EraseRect(&r);
  DrawMenuBar();
  HiliteMenu(MENU_DESK);
  update_pending = UPDATE_REQUESTED;
  SetPort(port);
}

/* Ghidra address 0x000224ae: morse_char */
/* Send one character as dots and dashes (table at 0x1A06C) */

void morse_char(c)
char c;

{
  static byte morse_table[44] = { /* 0002a06c; length in the high three bits, followed by dot/dash bits. */
    191,175,167,163,161,160,176,184,188,190,0,0,0,0,0,0,0,
    72,144,148,112,32,132,120,128,64,142,116,136,88,80,124,
    140,154,104,96,48,100,130,108,146,150,152,0
  };
  uint bits;
  uint bits2;
  int j;
  char i;
  
  if ((_ctype[c + 1] & _L) != _NONE) {
    c = c + -0x20;
  }
  if ((_ctype[c + 1] & (_N|_L|_U)) != _NONE) {
    bits = extract_bit_field((char)morse_table[(char)(c + -0x30)],7,3);
    for (i = 0; i < (int)bits; i = i + 1) {
      bits2 = extract_bit_field((char)morse_table[(char)(c + -0x30)],4 - i,1);
      if (bits2 == 0) {
        morse_dot();
      }
      else {
        morse_dash();
      }
      DELAY_LOOP(j,6000);
    }
    DELAY_LOOP(j,10000);
  }
}

/* Ghidra address 0x000225be: extract_bit_field */
/* Extract count bits ending at high_bit */
uint extract_bit_field(value,high_bit,count)
int value;
int high_bit;
uint count;

{
  return (uint)(~(-1 << (count & 0x3f)) & (char)value >> ((high_bit + 1) - count & 0x3f));
}

/* Ghidra address 0x000225e6: read_mission_header */
/* Read the 264-byte header of mission n from M */

void read_mission_header(hdr,mission)
MissionHeader *hdr;
int mission;

{
  int fd;
  
  FSOpen("M",0,&fd);
  SetFPos(fd,fsFromStart,(mission + -1) * 2200);
  FSRead(fd,0x108,hdr);
  FSClose(fd);
}

/* Ghidra address 0x00022650: load_mission */
/* Read one 2200-byte record from M */

void load_mission(hdr,ships,mission)
MissionHeader *hdr;
ShipSlot *ships;
int mission;

{
  int fd;
  
  FSOpen("M",0,&fd);
  SetFPos(fd,fsFromStart,(mission + -1) * 2200);
  FSRead(fd,0x108,hdr);
  FSRead(fd,0x790,ships);
  FSClose(fd);
}

/* Ghidra address 0x000226d4: assign_ship_name */
/* First unused SHIPLIST name in the class's range, wrapping to the start of the list. */

void assign_ship_name(ship)
ShipSlot *ship;

{
  ShipClass SVar1;
  ShipName name;
  
  switch(ship->ship_class) {
  case PT_BOAT:
    name = PT_T14_538;
    break;
  case DESTROYER:
    name = DD_AKIGUMO;
    break;
  case FREIGHTER:
    name = FR_AIYO_MARU;
    break;
  case TROOP_CARRIER:
    name = TC_AYATOSAN;
    break;
  case TANKER:
    name = TK_GENYO_MARU;
  }
  while (g_name_used[name] != 0) {
    name = name + FR_ASAHI_MARU;
    if (name == SHIP_NAME_COUNT) {
      name = FR_AIYO_MARU;
    }
  }
  g_name_used[name] = -1;
  SVar1 = ship_class_from_name_index(name);
  ship->ship_class = SVar1;
  ship->name_index = name;
}

/* Ghidra address 0x0002277c: release_names */
/* Turn 'in use' (-1) name entries back to free (0) */

void release_names()

{
  int i;
  
  for (i = 0; i < SHIP_NAME_COUNT; i = i + 1) {
    if (g_name_used[i] == -1) {
      g_name_used[i] = 0;
    }
  }
}

/* Ghidra address 0x000227b4: ship_class_from_name_index */
/* Map a ShipList name-table index to its ship class */
ShipClass ship_class_from_name_index(index)
ShipName index;

{
  if (index < TK_GENYO_MARU) {
    return FREIGHTER;
  }
  if ((FR_YAMAURA_MARU < index) && (index < TC_AYATOSAN)) {
    return TANKER;
  }
  if ((TK_YOSHIDA_MARU < index) && (index < PT_T14_538)) {
    return TROOP_CARRIER;
  }
  if ((TC_IKUSHIMA < index) && (index < DD_AKIGUMO)) {
    return PT_BOAT;
  }
  if (index < DD_AKIGUMO) {
    return (ShipClass)index;
  }
  return DESTROYER;
}

/* Ghidra address 0x0002282a: read_ship_slot */
/* Read ship slot n of mission m from M */

void read_ship_slot(ship,mission,slot)
ShipSlot *ship;
int mission;
int slot;

{
  int fd;
  
  FSOpen("M",0,&fd);
  SetFPos(fd,fsFromStart,(slot + -1) * 242 + (mission + -1) * 2200 + 264);
  FSRead(fd,0xf2,ship);
  FSClose(fd);
}

/* Ghidra address 0x000228b6: radio_for_help */
/* Special > Radio for help: MAYDAY message, then the subtender (slot 0) gets waypoint 0 = sub
   position - (1800, 1800) and heads there at double speed; it resumes its route at waypoint 1 (seen
   in Hatari) */

void radio_for_help(gs)
GameState *gs;

{
  radio_message_box("MAYDAY... MAYDAY... USS GROWLER REQUEST EMERGENCY       ASSISTANCE.",true);
  (gs->sub).ships[0].waypoint_x[0] = (gs->sub).x + -1800;
  (gs->sub).ships[0].waypoint_y[0] = (gs->sub).y + -1800;
  (gs->sub).ships[0].next_waypoint = 0;
}

/* Ghidra address 0x000228f2: mission_complete */
/* 'Congratulations, mission complete'; counts the mission in the Growler's Flag tally */

void mission_complete(gs)
GameState *gs;

{
  MissionCategory MVar1;
  
  alert("Congratulations, mission complete");
  EnableItem(menu_settings,1);
  EnableItem(menu_special,1);
  EnableItem(menu_mission,1);
  EnableItem(menu_mission,15);
  (gs->sub).mission.accomplished = true;
  MVar1 = (gs->sub).mission.category;
  if (MVar1 == MISSION_MINE) {
    g_progress.mine_done = g_progress.mine_done + 1;
  }
  else if (MVar1 == MISSION_RESCUE) {
    g_progress.rescue_done = g_progress.rescue_done + 1;
  }
  else if (MVar1 == MISSION_DESTROY) {
    g_progress.destroy_done = g_progress.destroy_done + 1;
  }
}

/* Ghidra address 0x00022990: morse_dot */
void morse_dot()

{
  static byte snd_morse_dot[14] = {120,0,0,0,0,0,0,56,15,0,0,0,0,0}; /* 0002a05e; YM2149 register image for play_sound(). */
  int i;
  
  xbios(Giaccess,level_choice,7);
  play_sound((char *)snd_morse_dot);
  DELAY_LOOP(i,9000);
  xbios(Giaccess,0,0x88);
  xbios(Giaccess,psg_mixer,0x87);
}

/* Ghidra address 0x00022a0c: morse_dash */
void morse_dash()

{
  static byte snd_morse_dash[14] = {120,0,0,0,0,0,0,56,15,0,0,0,0,0}; /* 0002a050; YM2149 register image for play_sound(). */
  int i;
  
  xbios(Giaccess,level_choice,7);
  play_sound((char *)snd_morse_dash);
  DELAY_LOOP(i,18000);
  xbios(Giaccess,0,0x88);
  xbios(Giaccess,psg_mixer,0x87);
}

/* Ghidra address 0x00022a86: play_sound */
/* Writes a 14-byte YM2149 register set via XBIOS Giaccess, if sound is on (0x1BAC5) */

void play_sound(ym_registers)
char *ym_registers;

{
  int i;
  
  if (g_status.sound_on != SOUND_OFF) {
    for (i = 0; i < 0xe; i = i + 1) {
      xbios(Giaccess,ym_registers[i],i + 0x80);
    }
  }
}

/* Ghidra address 0x00022ad0: collect_visible_ships */
/* Collect ships within 3150 of the sub, if the periscope is up, above 51 ft and intact */

void collect_visible_ships(gs)
GameState *gs;

{
  int dist;
  short course;
  int rel_bearing;
  int i;
  int slot;
  
  if ((g_map_mode == MAIN_SCREEN) &&
     (((((gs->sub).periscope.up != PERISCOPE_DOWN && ((gs->sub).depth.value < 5101)) &&
       (g_status.damaged_systems[SYS_PERISCOPE] == SYSTEM_INTACT)) || (g_periscope_mode == VIEW_BRIDGE)))) {
    for (i = 0; i <= (char)(gs->sub).mission.ship_count; i = i + 1) {
      handle_event(gs);
      radar_update(gs);
      if (0 < (gs->sub).ships[i].hit_points) {
        dist = distance((gs->sub).x10,(gs->sub).y10,(gs->sub).ships[i].x10,
                        (gs->sub).ships[i].y10);
        if (dist < 3150) {
          course = course_to((gs->sub).x10,(gs->sub).y10,(gs->sub).ships[i].x10,
                             (gs->sub).ships[i].y10);
          slot = view_count;
          rel_bearing = ((course -
                         ((char)(gs->sub).periscope.direction * 90 +
                         (gs->sub).heading.value / 100)) + 360) % 360;
          if (((270 < rel_bearing) && (rel_bearing < 360)) ||
             ((-46 < rel_bearing && (rel_bearing < 46)))) {
            view_distance[view_count] = dist;
            view_object[slot] =
                 ((((gs->sub).ships[i].course - (gs->sub).heading.value) +
                   (char)(gs->sub).periscope.direction * -9000 + 73500) % 36000) / 3000 +
                 (char)(gs->sub).ships[i].ship_class * 12;
            if (rel_bearing < 181) {
              view_bearing[view_count] = rel_bearing;
            }
            else {
              view_bearing[slot] = rel_bearing + -360;
            }
            view_count = view_count + 1;
          }
        }
      }
    }
  }
}

/* Ghidra address 0x00022d68: collect_visible_islands */
/* Collect islands in view */

void collect_visible_islands(gs)
GameState *gs;

{
  short course;
  int i;
  Point pt;
  int rel_bearing;
  int course_int;
  bool inside;
  int island_x;
  int island_y;
  int slot;
  int dist;
  
  SetPt(&pt,(gs->sub).x / 721 + 22,(gs->sub).y / 1590);
  for (i = 0; i < 12; i = i + 1) {
    handle_event(gs);
    radar_update(gs);
    inside = PtInRect(&pt,island_rects + i);
    if (inside) {
      island_x = island_rects[i].left +
                 (island_rects[i].right - island_rects[i].left) / 2;
      island_y = island_rects[i].top +
                 (island_rects[i].bottom - island_rects[i].top) / 2;
      dist = distance((gs->sub).x10,(gs->sub).y10,(island_x + -22) * 72,island_y * 159);
      if (dist < 6000) {
        course = course_to((gs->sub).x10,(gs->sub).y10,(island_x + -22) * 72,
                           island_y * 159);
        slot = view_count;
        course_int = course;
        rel_bearing = ((course_int -
                       ((char)(gs->sub).periscope.direction * 90 +
                       (gs->sub).heading.value / 100)) + 360) % 360;
        if (((270 < rel_bearing) && (rel_bearing < 360)) ||
           ((-46 < rel_bearing && (rel_bearing < 46)))) {
          view_distance[view_count] = dist;
          view_object[slot] = i + VIEW_ISLAND_Q2;
          if (rel_bearing < 181) {
            view_bearing[view_count] = rel_bearing;
          }
          else {
            view_bearing[slot] = rel_bearing + -360;
          }
          view_count = view_count + 1;
        }
      }
    }
  }
}

/* Ghidra address 0x0002300e: sort_periscope_targets_by_distance */
/* Shell sort of the periscope target list */

void sort_periscope_targets_by_distance()

{
  int gap;
  int j;
  int i;
  
  if (view_count != 0) {
    gap = view_count;
    while (gap = gap / 2, 0 < gap) {
      for (i = gap; i < view_count; i = i + 1) {
        for (j = i - gap; (-1 < j && (view_distance[gap + j] < view_distance[j])); j = j - gap) {
          swap_periscope_target_stub(&view_distance[j],&view_distance[gap + j]);
          swap_periscope_target_stub((int *)&view_object[j],(int *)&view_object[gap + j]);
          swap_periscope_target_stub((int *)&view_bearing[j],(int *)&view_bearing[gap + j]);
        }
      }
    }
  }
}

/* Ghidra address 0x0002310a: draw_periscope_view */

void draw_periscope_view(gs)
GameState *gs;

{
  int pic_w;
  int pic_h;
  int slot;
  int local_1c;
  int width;
  Rect r [2];
  
  if (g_map_mode == MAIN_SCREEN) {
    if (view_count != 0) {
      SetPort(port_view);
      xbios(Setscreen,back_screen.fd_addr,-1,-1);
      SetRect(r,0,0,639,64);
      vswr_mode(vdi_handle,MD_REPLACE);
      vsf_interior(vdi_handle,FIS_SOLID);
      set_fill_color(COLOR_WHITE);
      FillRect(r,qd->black);
      draw_sky();
      draw_sea();
      slot = view_count;
      while (slot = slot + -1, -1 < slot) {
        xbios(Setscreen,phys_screen,-1,-1);
        handle_event(gs);
        radar_update(gs);
        SetPort(port_view);
        xbios(Setscreen,back_screen.fd_addr,-1,-1);
        copy_rect(r,&view_pictures[view_object[slot]].frame);
        if (VIEW_SUB_TENDER_330 < view_object[slot]) {
          r[0].right = r[0].right << 2;
          r[0].bottom = r[0].bottom << 2;
        }
        local_1c = view_distance[slot];
        pic_w = r[0].right;
        pic_h = r[0].bottom;
        if (1600 < local_1c) {
          pic_w = (pic_w * 1600) / local_1c;
          pic_h = (pic_h * 1600) / local_1c;
        }
        width = (pic_w * 1600) / local_1c;
        local_1c = (pic_h * 1600) / local_1c;
        r[0].left = ((short)((view_bearing[slot] * 319) / 45) + 319) - (short)((width / 4) / 2);
        r[0].bottom = g_status.horizon_y;
        r[0].top = r[0].bottom - local_1c / 4;
        r[0].right = width / 4 + r[0].left;
        DrawPicture(view_pictures + view_object[slot],r);
      }
    }
    if (g_periscope_mode != VIEW_BRIDGE) {
      draw_crosshair();
      xbios(Setscreen,phys_screen,-1,-1);
      radar_update(gs);
      SetPort(port_view);
      xbios(Setscreen,back_screen.fd_addr,-1,-1);
      draw_periscope_mask_upper_left();
      xbios(Setscreen,phys_screen,-1,-1);
      radar_update(gs);
      SetPort(port_view);
      xbios(Setscreen,back_screen.fd_addr,-1,-1);
      draw_periscope_mask_lower_left();
      xbios(Setscreen,phys_screen,-1,-1);
      radar_update(gs);
      SetPort(port_view);
      xbios(Setscreen,back_screen.fd_addr,-1,-1);
      draw_periscope_mask_upper_right();
      xbios(Setscreen,phys_screen,-1,-1);
      radar_update(gs);
      SetPort(port_view);
      xbios(Setscreen,back_screen.fd_addr,-1,-1);
      draw_periscope_mask_lower_right();
      xbios(Setscreen,phys_screen,-1,-1);
    }
    xbios(Setscreen,phys_screen,-1,-1);
    if ((g_map_mode == MAIN_SCREEN) &&
       (((((gs->sub).periscope.up != PERISCOPE_DOWN && ((gs->sub).depth.value < 5101)) &&
         (g_status.damaged_systems[SYS_PERISCOPE] == SYSTEM_INTACT)) || (g_periscope_mode == VIEW_BRIDGE)))) {
      copy_mfdb(&screen_mfdb,&back_screen,port_rects + 3);
    }
    if (view_count == 0) {
      draw_view_background(gs);
    }
  }
  view_count = 0;
}

/* Ghidra address 0x0002361a: draw_periscope_mask_upper_left */
/* Black out the upper-left corner outside the circular periscope view */

void draw_periscope_mask_upper_left()

{
  short list [4];
  
  vsl_color(vdi_handle,COLOR_BLACK);
  vswr_mode(vdi_handle,MD_REPLACE);
  list[0] = 0;
  list[1] = 75;
  list[2] = 94;
  list[3] = 75;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 76;
  list[2] = 74;
  list[3] = 76;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 77;
  list[2] = 63;
  list[3] = 77;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 78;
  list[2] = 56;
  list[3] = 78;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 79;
  list[2] = 51;
  list[3] = 79;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 80;
  list[2] = 46;
  list[3] = 80;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 81;
  list[2] = 43;
  list[3] = 81;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 82;
  list[2] = 40;
  list[3] = 82;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 83;
  list[2] = 37;
  list[3] = 83;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 84;
  list[2] = 34;
  list[3] = 84;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 85;
  list[2] = 32;
  list[3] = 85;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 86;
  list[2] = 30;
  list[3] = 86;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 87;
  list[2] = 28;
  list[3] = 87;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 88;
  list[2] = 27;
  list[3] = 88;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 89;
  list[2] = 26;
  list[3] = 89;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 90;
  list[2] = 24;
  list[3] = 90;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 91;
  list[2] = 23;
  list[3] = 91;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 92;
  list[2] = 21;
  list[3] = 92;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 93;
  list[2] = 20;
  list[3] = 93;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 94;
  list[2] = 19;
  list[3] = 94;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 95;
  list[2] = 18;
  list[3] = 95;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 96;
  list[2] = 17;
  list[3] = 96;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 97;
  list[2] = 16;
  list[3] = 97;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 98;
  list[2] = 15;
  list[3] = 98;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 99;
  list[2] = 14;
  list[3] = 99;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 100;
  list[2] = 14;
  list[3] = 100;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 101;
  list[2] = 13;
  list[3] = 101;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 102;
  list[2] = 13;
  list[3] = 102;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 103;
  list[2] = 13;
  list[3] = 103;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 104;
  list[2] = 13;
  list[3] = 104;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 105;
  list[2] = 13;
  list[3] = 105;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 106;
  list[2] = 13;
  list[3] = 106;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 107;
  list[2] = 13;
  list[3] = 107;
  v_pline(vdi_handle,2,list);
}

/* Ghidra address 0x00023c7c: draw_periscope_mask_lower_left */
/* Black out the lower-left corner outside the circular periscope view */
void draw_periscope_mask_lower_left()

{
  short list [4];
  
  vsl_color(vdi_handle,COLOR_BLACK);
  vswr_mode(vdi_handle,MD_REPLACE);
  list[0] = 0;
  list[1] = 140;
  list[2] = 94;
  list[3] = 140;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 139;
  list[2] = 94;
  list[3] = 139;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 138;
  list[2] = 74;
  list[3] = 138;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 137;
  list[2] = 63;
  list[3] = 137;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 136;
  list[2] = 56;
  list[3] = 136;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 135;
  list[2] = 51;
  list[3] = 135;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 134;
  list[2] = 46;
  list[3] = 134;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 133;
  list[2] = 43;
  list[3] = 133;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 132;
  list[2] = 40;
  list[3] = 132;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 131;
  list[2] = 37;
  list[3] = 131;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 130;
  list[2] = 34;
  list[3] = 130;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 129;
  list[2] = 32;
  list[3] = 129;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 128;
  list[2] = 30;
  list[3] = 128;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 127;
  list[2] = 29;
  list[3] = 127;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 126;
  list[2] = 28;
  list[3] = 126;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 125;
  list[2] = 26;
  list[3] = 125;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 124;
  list[2] = 24;
  list[3] = 124;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 123;
  list[2] = 23;
  list[3] = 123;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 122;
  list[2] = 21;
  list[3] = 122;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 121;
  list[2] = 20;
  list[3] = 121;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 120;
  list[2] = 19;
  list[3] = 120;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 119;
  list[2] = 18;
  list[3] = 119;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 118;
  list[2] = 17;
  list[3] = 118;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 117;
  list[2] = 16;
  list[3] = 117;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 116;
  list[2] = 15;
  list[3] = 116;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 115;
  list[2] = 14;
  list[3] = 115;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 114;
  list[2] = 14;
  list[3] = 114;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 113;
  list[2] = 13;
  list[3] = 113;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 112;
  list[2] = 13;
  list[3] = 112;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 111;
  list[2] = 13;
  list[3] = 111;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 110;
  list[2] = 13;
  list[3] = 110;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 109;
  list[2] = 13;
  list[3] = 109;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 108;
  list[2] = 13;
  list[3] = 108;
  v_pline(vdi_handle,2,list);
}

/* Ghidra address 0x000242f8: draw_periscope_mask_upper_right */
/* Black out the upper-right corner outside the circular periscope view */
void draw_periscope_mask_upper_right()

{
  short list [4];
  
  vsl_color(vdi_handle,COLOR_BLACK);
  vswr_mode(vdi_handle,MD_REPLACE);
  list[0] = 545;
  list[1] = 75;
  list[2] = 639;
  list[3] = 75;
  v_pline(vdi_handle,2,list);
  list[0] = 565;
  list[1] = 76;
  list[2] = 639;
  list[3] = 76;
  v_pline(vdi_handle,2,list);
  list[0] = 576;
  list[1] = 77;
  list[2] = 639;
  list[3] = 77;
  v_pline(vdi_handle,2,list);
  list[0] = 583;
  list[1] = 78;
  list[2] = 639;
  list[3] = 78;
  v_pline(vdi_handle,2,list);
  list[0] = 588;
  list[1] = 79;
  list[2] = 639;
  list[3] = 79;
  v_pline(vdi_handle,2,list);
  list[0] = 593;
  list[1] = 80;
  list[2] = 639;
  list[3] = 80;
  v_pline(vdi_handle,2,list);
  list[0] = 596;
  list[1] = 81;
  list[2] = 639;
  list[3] = 81;
  v_pline(vdi_handle,2,list);
  list[0] = 599;
  list[1] = 82;
  list[2] = 639;
  list[3] = 82;
  v_pline(vdi_handle,2,list);
  list[0] = 602;
  list[1] = 83;
  list[2] = 639;
  list[3] = 83;
  v_pline(vdi_handle,2,list);
  list[0] = 605;
  list[1] = 84;
  list[2] = 639;
  list[3] = 84;
  v_pline(vdi_handle,2,list);
  list[0] = 607;
  list[1] = 85;
  list[2] = 639;
  list[3] = 85;
  v_pline(vdi_handle,2,list);
  list[0] = 609;
  list[1] = 86;
  list[2] = 639;
  list[3] = 86;
  v_pline(vdi_handle,2,list);
  list[0] = 610;
  list[1] = 87;
  list[2] = 639;
  list[3] = 87;
  v_pline(vdi_handle,2,list);
  list[0] = 611;
  list[1] = 88;
  list[2] = 639;
  list[3] = 88;
  v_pline(vdi_handle,2,list);
  list[0] = 613;
  list[1] = 89;
  list[2] = 639;
  list[3] = 89;
  v_pline(vdi_handle,2,list);
  list[0] = 615;
  list[1] = 90;
  list[2] = 639;
  list[3] = 90;
  v_pline(vdi_handle,2,list);
  list[0] = 616;
  list[1] = 91;
  list[2] = 639;
  list[3] = 91;
  v_pline(vdi_handle,2,list);
  list[0] = 618;
  list[1] = 92;
  list[2] = 639;
  list[3] = 92;
  v_pline(vdi_handle,2,list);
  list[0] = 619;
  list[1] = 93;
  list[2] = 639;
  list[3] = 93;
  v_pline(vdi_handle,2,list);
  list[0] = 620;
  list[1] = 94;
  list[2] = 639;
  list[3] = 94;
  v_pline(vdi_handle,2,list);
  list[0] = 621;
  list[1] = 95;
  list[2] = 639;
  list[3] = 95;
  v_pline(vdi_handle,2,list);
  list[0] = 622;
  list[1] = 96;
  list[2] = 639;
  list[3] = 96;
  v_pline(vdi_handle,2,list);
  list[0] = 623;
  list[1] = 97;
  list[2] = 639;
  list[3] = 97;
  v_pline(vdi_handle,2,list);
  list[0] = 624;
  list[1] = 98;
  list[2] = 639;
  list[3] = 98;
  v_pline(vdi_handle,2,list);
  list[0] = 625;
  list[1] = 99;
  list[2] = 639;
  list[3] = 99;
  v_pline(vdi_handle,2,list);
  list[0] = 625;
  list[1] = 100;
  list[2] = 639;
  list[3] = 100;
  v_pline(vdi_handle,2,list);
  list[0] = 626;
  list[1] = 101;
  list[2] = 639;
  list[3] = 101;
  v_pline(vdi_handle,2,list);
  list[0] = 626;
  list[1] = 102;
  list[2] = 639;
  list[3] = 102;
  v_pline(vdi_handle,2,list);
  list[0] = 626;
  list[1] = 103;
  list[2] = 639;
  list[3] = 103;
  v_pline(vdi_handle,2,list);
  list[0] = 626;
  list[1] = 104;
  list[2] = 639;
  list[3] = 104;
  v_pline(vdi_handle,2,list);
  list[0] = 626;
  list[1] = 105;
  list[2] = 639;
  list[3] = 105;
  v_pline(vdi_handle,2,list);
  list[0] = 626;
  list[1] = 106;
  list[2] = 639;
  list[3] = 106;
  v_pline(vdi_handle,2,list);
  list[0] = 626;
  list[1] = 107;
  list[2] = 639;
  list[3] = 107;
  v_pline(vdi_handle,2,list);
}

/* Ghidra address 0x0002499c: draw_periscope_mask_lower_right */
/* Black out the lower-right corner outside the circular periscope view */
void draw_periscope_mask_lower_right()

{
  short list [4];
  
  vsl_color(vdi_handle,COLOR_BLACK);
  vswr_mode(vdi_handle,MD_REPLACE);
  list[0] = 545;
  list[1] = 140;
  list[2] = 639;
  list[3] = 140;
  v_pline(vdi_handle,2,list);
  list[0] = 545;
  list[1] = 139;
  list[2] = 639;
  list[3] = 139;
  v_pline(vdi_handle,2,list);
  list[0] = 565;
  list[1] = 138;
  list[2] = 639;
  list[3] = 138;
  v_pline(vdi_handle,2,list);
  list[0] = 576;
  list[1] = 137;
  list[2] = 639;
  list[3] = 137;
  v_pline(vdi_handle,2,list);
  list[0] = 583;
  list[1] = 136;
  list[2] = 639;
  list[3] = 136;
  v_pline(vdi_handle,2,list);
  list[0] = 588;
  list[1] = 135;
  list[2] = 639;
  list[3] = 135;
  v_pline(vdi_handle,2,list);
  list[0] = 593;
  list[1] = 134;
  list[2] = 639;
  list[3] = 134;
  v_pline(vdi_handle,2,list);
  list[0] = 596;
  list[1] = 133;
  list[2] = 639;
  list[3] = 133;
  v_pline(vdi_handle,2,list);
  list[0] = 599;
  list[1] = 132;
  list[2] = 639;
  list[3] = 132;
  v_pline(vdi_handle,2,list);
  list[0] = 602;
  list[1] = 131;
  list[2] = 639;
  list[3] = 131;
  v_pline(vdi_handle,2,list);
  list[0] = 605;
  list[1] = 130;
  list[2] = 639;
  list[3] = 130;
  v_pline(vdi_handle,2,list);
  list[0] = 607;
  list[1] = 129;
  list[2] = 639;
  list[3] = 129;
  v_pline(vdi_handle,2,list);
  list[0] = 609;
  list[1] = 128;
  list[2] = 639;
  list[3] = 128;
  v_pline(vdi_handle,2,list);
  list[0] = 610;
  list[1] = 127;
  list[2] = 639;
  list[3] = 127;
  v_pline(vdi_handle,2,list);
  list[0] = 611;
  list[1] = 126;
  list[2] = 639;
  list[3] = 126;
  v_pline(vdi_handle,2,list);
  list[0] = 613;
  list[1] = 125;
  list[2] = 639;
  list[3] = 125;
  v_pline(vdi_handle,2,list);
  list[0] = 615;
  list[1] = 124;
  list[2] = 639;
  list[3] = 124;
  v_pline(vdi_handle,2,list);
  list[0] = 616;
  list[1] = 123;
  list[2] = 639;
  list[3] = 123;
  v_pline(vdi_handle,2,list);
  list[0] = 618;
  list[1] = 122;
  list[2] = 639;
  list[3] = 122;
  v_pline(vdi_handle,2,list);
  list[0] = 619;
  list[1] = 121;
  list[2] = 639;
  list[3] = 121;
  v_pline(vdi_handle,2,list);
  list[0] = 620;
  list[1] = 120;
  list[2] = 639;
  list[3] = 120;
  v_pline(vdi_handle,2,list);
  list[0] = 621;
  list[1] = 119;
  list[2] = 639;
  list[3] = 119;
  v_pline(vdi_handle,2,list);
  list[0] = 622;
  list[1] = 118;
  list[2] = 639;
  list[3] = 118;
  v_pline(vdi_handle,2,list);
  list[0] = 623;
  list[1] = 117;
  list[2] = 639;
  list[3] = 117;
  v_pline(vdi_handle,2,list);
  list[0] = 624;
  list[1] = 116;
  list[2] = 639;
  list[3] = 116;
  v_pline(vdi_handle,2,list);
  list[0] = 625;
  list[1] = 115;
  list[2] = 639;
  list[3] = 115;
  v_pline(vdi_handle,2,list);
  list[0] = 625;
  list[1] = 114;
  list[2] = 639;
  list[3] = 114;
  v_pline(vdi_handle,2,list);
  list[0] = 626;
  list[1] = 113;
  list[2] = 639;
  list[3] = 113;
  v_pline(vdi_handle,2,list);
  list[0] = 626;
  list[1] = 112;
  list[2] = 639;
  list[3] = 112;
  v_pline(vdi_handle,2,list);
  list[0] = 626;
  list[1] = 111;
  list[2] = 639;
  list[3] = 111;
  v_pline(vdi_handle,2,list);
  list[0] = 626;
  list[1] = 110;
  list[2] = 639;
  list[3] = 110;
  v_pline(vdi_handle,2,list);
  list[0] = 626;
  list[1] = 109;
  list[2] = 639;
  list[3] = 109;
  v_pline(vdi_handle,2,list);
  list[0] = 626;
  list[1] = 108;
  list[2] = 639;
  list[3] = 108;
  v_pline(vdi_handle,2,list);
  vsl_color(vdi_handle,COLOR_WHITE);
  list[0] = 0;
  list[1] = 75;
  list[2] = 0;
  list[3] = 140;
  v_pline(vdi_handle,2,list);
  list[0] = 639;
  list[1] = 75;
  list[2] = 639;
  list[3] = 140;
  v_pline(vdi_handle,2,list);
}
