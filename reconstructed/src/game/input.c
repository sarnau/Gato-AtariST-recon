/*
 * input.c - Mouse clicks on the control panel, keys and menu commands
 *
 * Reconstructed from GATO.PRG with Ghidra. Function bodies retain the
 * decompiler's control flow and the project's hand-applied names, types,
 * local names, comments, call fixups, and switch overrides. Functions are
 * in the original's address order. See ../../README.md.
 */

#include "gato.h"

/* Ghidra address 0x0001ef70: handle_content_click */
/* Mouse click in a window */

void handle_content_click(GrafPort *window,GameState *gs,EventRecord *ev)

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

void click_control_panel(GameState *gs,Point *pt)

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

void handle_torpedo_panel_click(Sub *sub,Point *mouse)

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

void handle_periscope_control_click(GameState *gs,Point *pt)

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

void click_power_buttons(Sub *sub,Point *pt)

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

void toggle_tube_load_from_click(Sub *sub,Point *pt)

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

void click_rudder_planes(Sub *sub,Point *pt)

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

void set_throttle_from_click(Throttle *t,Point *pt)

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

void handle_ctrl_key(GameState *gs,long key)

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

void handle_game_key(GameState *gs,char key)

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

/* Ghidra address 0x00020f1c: handle_menu_command */
/* Menu dispatcher */

void handle_menu_command(int menu_hit,GameState *gs)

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
