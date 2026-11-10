/* Macintosh menu dispatcher from CODE7:0032. */

#include "gato.h"

#define MENU_ID(hit) ((short)((unsigned long)(hit) >> 16))
#define MENU_ITEM(hit) ((short)(hit))

static void unload(ProcPtr routine)
{
  UnloadSeg(routine);
}

static void set_daylight(GameState *game,bool daytime)
{
  Rect area;

  game_status.daytime = daytime;
  DisableItem(settings_menu,daytime ? 4 : 5);
  EnableItem(settings_menu,daytime ? 5 : 4);
  if (!daytime)
    draw_view_background(game);
  if (periscope_mode)
    draw_view_background(game);
  if (!periscope_mode && !map_mode) {
    SetPort(view_port);
    SetRect(&area,0,0,510,69);
    FillRect(&area,daytime ? white_pattern : black_pattern);
  }
}

static void redraw_mission_editor_windows(GameState *game)
{
  SelectWindow(chart_port);
  SelectWindow(panel_port);
  BeginUpdate(chart_port);
  redraw_port(chart_port,game);
  EndUpdate(chart_port);
  redraw_port(panel_port,game);
  BeginUpdate(gauge_port);
  redraw_port(gauge_port,game);
  EndUpdate(gauge_port);
  BeginUpdate(mini_chart_port);
  redraw_port(mini_chart_port,game);
  EndUpdate(mini_chart_port);
}

void handle_menu_command(int menu_hit,GameState *game)
{
  char desk_accessory[256];
  short menu_id;
  short item;
  short slot;
  short mission_number;
  sbyte ship_count;
  bool changed;

  menu_id = MENU_ID(menu_hit);
  item = MENU_ITEM(menu_hit);

  switch ((MenuCommandId)menu_id) {
  case MENU_APPLE:
    if (item == 1) {
      about_dialog();
      unload(about_dialog);
    }
    else {
      PurgeMem(0x800000L);
      CompactMem(0x800000L);
      GetItem(menus[0],item,desk_accessory);
      OpenDeskAcc(desk_accessory);
      DrawMenuBar();
    }
    break;

  case MENU_GAME:
    if (item == 1) {
      changed = confirm_new_game(game);
      unload((ProcPtr)confirm_new_game);
      if (changed) {
        PurgeMem(0x800000L);
        CompactMem(0x800000L);
        redraw_all(game);
        unload(redraw_all);
        loadout_dialog(game);
        unload((ProcPtr)loadout_dialog);
        draw_torpedo_count(&game->sub.tube_panel);
        draw_mines_left(&game->sub);
      }
    }
    else if (item >= 3 && item <= 7) {
      slot = item - 2;
      changed = save_load_dialog(game,slot);
      unload((ProcPtr)save_load_dialog);
      if (changed) {
        redraw_all(game);
        unload(redraw_all);
      }
    }
    else if (item == 9) {
      quit_dialog();
      unload(quit_dialog);
    }
    break;

  case MENU_EDIT:
    SysEdit(item - 1);
    break;

  case MENU_SUSPEND:
    if (item == 1) {
      game_status.suspended = true;
      DisableItem(game_menu,1);
      EnableItem(game_menu,2);
    }
    else if (item == 2) {
      DisableItem(game_menu,2);
      EnableItem(game_menu,1);
      game_status.suspended = false;
    }
    break;

  case MENU_REPORTS:
    switch (item) {
    case 1:
      sonar_report(game);
      unload(sonar_report);
      break;
    case 2:
      xo_report(game);
      unload(xo_report);
      break;
    case 3:
      show_target_book();
      unload(show_target_book);
      PurgeMem(0x800000L);
      CompactMem(0x800000L);
      break;
    case 4:
      mission_time_alert(game);
      unload(mission_time_alert);
      break;
    case 6:
      show_captains_log(game->sub.captains_log);
      unload(show_captains_log);
      break;
    case 7:
      show_growlers_flag();
      unload(show_growlers_flag);
      break;
    }
    break;

  case MENU_SETTINGS:
    switch (item) {
    case 1:
      level_dialog();
      unload((ProcPtr)level_dialog);
      break;
    case 2:
      game_status.sound_on = game_status.sound_on ? false : true;
      CheckItem(settings_menu,2,game_status.sound_on);
      break;
    case 4:
      set_daylight(game,true);
      break;
    case 5:
      set_daylight(game,false);
      break;
    case 7:
      sub_settings_dialog();
      unload((ProcPtr)sub_settings_dialog);
      break;
    case 8:
      ship_settings_dialog(game);
      unload((ProcPtr)ship_settings_dialog);
      break;
    }
    break;

  case MENU_MISSION:
    if (item == 1) {
      if (game_status.level > 5)
        mission_number = TickCount() % 30 + 1;
      else
        mission_number = TickCount() % 25 + 1;
      start_mission(game,mission_number);
      unload((ProcPtr)start_mission);
      PurgeMem(0x800000L);
      CompactMem(0x800000L);
    }
    else if (item == 2) {
      radio_message_page(game->sub.mission.orders,true,false);
      unload((ProcPtr)radio_message_page);
    }
    else if (item >= 4 && item <= 13) {
      mission_number = item + 7;
      ship_count = edit_mission_dialog(game,mission_number);
      unload((ProcPtr)edit_mission_dialog);
      if (ship_count > 0) {
        PurgeMem(0x800000L);
        CompactMem(0x800000L);
        redraw_mission_editor_windows(game);
        unload((ProcPtr)redraw_port);
        map_mode = true;
        periscope_mode = false;
        PurgeMem(0x800000L);
        CompactMem(0x800000L);
        edit_mission_ships(game,ship_count,mission_number);
        unload((ProcPtr)edit_mission_ships);
        redraw_port(chart_port,game);
        unload((ProcPtr)redraw_port);
      }
    }
    else if (item == 15) {
      extra_missions_dialog(game);
      unload((ProcPtr)extra_missions_dialog);
    }
    break;

  case MENU_SPECIAL:
    switch (item) {
    case 1:
      game_status.time_scale = 11 - game_status.time_scale;
      game_status.rapid_sub = game_status.rapid_sub ? false : true;
      CheckItem(special_menu,1,game_status.rapid_sub);
      break;
    case 2:
      show_history();
      unload(show_history);
      break;
    case 3:
      show_shortcuts();
      unload(show_shortcuts);
      break;
    case 4:
      send_radio_message_dialog();
      unload(send_radio_message_dialog);
      break;
    case 5:
      radio_for_help(game);
      unload(radio_for_help);
      break;
    }
    break;
  }
  HiliteMenu(0);
}
