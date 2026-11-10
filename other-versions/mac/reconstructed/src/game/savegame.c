/* Macintosh saved-game persistence and post-load menu state. */

#include "gato.h"

#define DETECTION_LOCKOUT 14400L

static char game_file_name[6] = "Game ";

static void set_game_file_name(short slot)
{
  game_file_name[4] = (char)(slot + '0');
}

void save_game(GameState *game,short slot)
{
  short file_ref;

  set_game_file_name(slot);
  fs_open(game_file_name,0,&file_ref);
  fs_write(file_ref,sizeof(GameState),game);
  fs_write(file_ref,sizeof(GameStatus),&game_status);
  fs_write(file_ref,sizeof(SubCondition),&sub_condition);
  fs_write(file_ref,sizeof(SubSettings),&sub_settings);
  fs_write(file_ref,sizeof(ShipSettings),&ship_settings);
  fs_write(file_ref,sizeof(ship_name_usage),ship_name_usage);
  fs_write(file_ref,sizeof(MissionProgress),&mission_progress);
  fs_close(file_ref);
}

static void update_menus_after_load(GameState *game,short slot)
{
  long used_names;
  short i;

  if (!game->sub.mission.accomplished && slot != 0)
    EnableItem(mission_menu,2);
  else
    DisableItem(mission_menu,2);

  if (game_status.detection < DETECTION_LOCKOUT) {
    EnableItem(settings_menu,1);
    EnableItem(special_menu,1);
    EnableItem(mission_menu,1);
    EnableItem(mission_menu,15);
    CheckItem(special_menu,1,
              game_status.time_scale == 10 ? true : false);
  }
  else {
    DisableItem(settings_menu,1);
    CheckItem(special_menu,1,false);
    DisableItem(special_menu,1);
    DisableItem(mission_menu,1);
    DisableItem(mission_menu,15);
  }

  if (game_status.daytime) {
    DisableItem(settings_menu,4);
    EnableItem(settings_menu,5);
  }
  else {
    DisableItem(settings_menu,5);
    EnableItem(settings_menu,4);
  }
  CheckItem(settings_menu,2,game_status.sound_on);

  if (game_status.suspended) {
    DisableItem(game_menu,1);
    EnableItem(game_menu,2);
  }
  else {
    DisableItem(game_menu,2);
    EnableItem(game_menu,1);
  }

  used_names = 0;
  for (i = 0; i < SHIP_NAME_COUNT; ++i) {
    if (ship_name_usage[i] > 0)
      ++used_names;
  }
  if (used_names > 79) {
    DisableItem(mission_menu,1);
    DisableItem(mission_menu,15);
  }

  if (game->sub.mission.hours > 14)
    EnableItem(reports_menu,4);
  else
    DisableItem(reports_menu,4);

  if (game_status.damaged_systems[SYS_RADIO] == SYSTEM_DAMAGED)
    DisableItem(special_menu,5);
  else
    EnableItem(special_menu,5);
}

void load_game(GameState *game,short slot)
{
  short file_ref;

  set_game_file_name(slot);
  fs_open(game_file_name,0,&file_ref);
  fs_read(file_ref,sizeof(GameState),game);
  fs_read(file_ref,sizeof(GameStatus),&game_status);
  fs_read(file_ref,sizeof(SubCondition),&sub_condition);
  fs_read(file_ref,sizeof(SubSettings),&sub_settings);
  fs_read(file_ref,sizeof(ShipSettings),&ship_settings);
  fs_read(file_ref,sizeof(ship_name_usage),ship_name_usage);
  fs_read(file_ref,sizeof(MissionProgress),&mission_progress);
  fs_close(file_ref);

  periscope_view_dirty = false;
  update_menus_after_load(game,slot);
}
