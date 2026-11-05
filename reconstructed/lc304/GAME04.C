/* GAME.C - the game files of src/, in the original's address order (prepare_lc304.py) */

#include <GATO.H>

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
/* Captain's log: missions and ships sunk with dates */

void show_captains_log()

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
        show_captains_log();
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
    for (delay = 0; delay < 12000; delay = delay + 1) {
    }
    update_level_readout(&(gs->sub).fuel);
    resupply_step_hook_stub(500);
  }
  (gs->sub).fuel.value = 400000;
  update_level_readout(&(gs->sub).fuel);
  while ((gs->sub).battery.value < 990000) {
    gauge = &(gs->sub).battery;
    gauge->value = gauge->value + 10000;
    play_sound((char *)snd_pump);
    for (delay = 0; delay < 12000; delay = delay + 1) {
    }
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
    for (delay = 0; delay < 12000; delay = delay + 1) {
    }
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
    for (j = 0; j < 400000; j = j + 1) {
    }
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
      for (j = 0; j < 6000; j = j + 1) {
      }
    }
    for (j = 0; j < 10000; j = j + 1) {
    }
  }
}

/* Ghidra address 0x000225be: extract_bit_field */
/* Extract count bits ending at high_bit */
uint extract_bit_field(value,high_bit,count)
int value;
int high_bit;
uint count;

{
  return ~(-1 << (count & 0x3f)) & (char)value >> ((high_bit + 1) - count & 0x3f);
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
  int i;
  
  xbios(Giaccess,level_choice,7);
  play_sound((char *)snd_morse_dot);
  for (i = 0; i < 9000; i = i + 1) {
  }
  xbios(Giaccess,0,0x88);
  xbios(Giaccess,psg_mixer,0x87);
}

/* Ghidra address 0x00022a0c: morse_dash */
void morse_dash()

{
  int i;
  
  xbios(Giaccess,level_choice,7);
  play_sound((char *)snd_morse_dash);
  for (i = 0; i < 18000; i = i + 1) {
  }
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

