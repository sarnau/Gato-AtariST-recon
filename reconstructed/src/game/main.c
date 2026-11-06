/*
 * main.c - main, the game loop, the mission clock and event dispatch
 *
 * Reconstructed from GATO.PRG with Ghidra. Function bodies retain the
 * decompiler's control flow and the project's hand-applied names, types,
 * local names, comments, call fixups, and switch overrides. Functions are
 * in the original's address order. See ../../README.md.
 */

#include "gato.h"

/* Ghidra address 0x00013166: main */
void main(int argc,char **argv)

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
  back_screen.fd_addr = (void *)((int)tmp + 0x200U & 0xfffffe00);
  ask_date();
  redraw_all(&gamestate);
  DrawMenuBar();
  loadout_dialog(&gamestate);
  mission_tick(&gamestate);
}

/* Ghidra address 0x000133fc: game_tick */
/* One simulation step: per ship slot handle events, update the sub (so the sub and torpedoes move
   once per slot), move and detect; then periscope, islands and view */

void game_tick(GameState *gs)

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

/* Ghidra address 0x0001530a: handle_event */
/* GetNextEvent and dispatch: update, menu, content click, key (Ctrl+Alt+RShift+N shows the easter
   egg) */

void handle_event(GameState *gs)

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

/* Ghidra address 0x0001829a: alert */
/* form_alert with [3][text][OK] */

void alert(char *text)

{
  char alert_str [255];
  
  strcpy(alert_str,"[3][");
  strcat(alert_str,text);
  strcat(alert_str,"][OK]");
  form_alert(1,alert_str);
}

/* Ghidra address 0x000185be: mission_tick */
/* Clock, time limit, rescue and return-to-allied-waters checks */

void mission_tick(GameState *gs)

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
