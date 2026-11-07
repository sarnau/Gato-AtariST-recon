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

