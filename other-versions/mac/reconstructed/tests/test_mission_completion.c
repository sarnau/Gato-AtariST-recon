#include <assert.h>
#include <stdio.h>

#include "gato.h"

static char *radio_text;
static bool radio_morse;
static char *alert_text;
static MenuHandle enabled_menus[8];
static short enabled_items[8];
static int enable_count;
static GameState game;

static bool same_text(const char *left,const char *right)
{
  while (*left == *right) {
    if (*left == 0)
      return true;
    left++;
    right++;
  }
  return false;
}

void radio_message_box(char *text,bool send_morse)
{
  radio_text = text;
  radio_morse = send_morse;
}

void alert(char *text) { alert_text = text; }

void EnableItem(MenuHandle menu,short item)
{
  enabled_menus[enable_count] = menu;
  enabled_items[enable_count] = item;
  enable_count++;
}

int main(void)
{
  short menu_tokens[8];

  settings_menu = (MenuHandle)&menu_tokens[5];
  mission_menu = (MenuHandle)&menu_tokens[6];
  special_menu = (MenuHandle)&menu_tokens[7];

  game.sub.x = 20000;
  game.sub.y = 30000;
  game.sub.ships[0].next_waypoint = 9;
  radio_for_help(&game);
  assert(same_text(radio_text,
    "MAYDAY... MAYDAY... USS GROWLER REQUEST EMERGENCY       ASSISTANCE."));
  assert(radio_morse == true);
  assert(game.sub.ships[0].waypoint_x[0] == 18200);
  assert(game.sub.ships[0].waypoint_y[0] == 28200);
  assert(game.sub.ships[0].next_waypoint == 0);

  game.sub.mission.category = MISSION_RESCUE;
  game.sub.mission.accomplished = false;
  mission_progress.destroy_done = 3;
  mission_progress.rescue_done = 4;
  mission_progress.mine_done = 5;
  mission_complete(&game);
  assert(same_text(alert_text,
    "Congratulations, you have successfully completed this mission."));
  assert(game.sub.mission.accomplished == true);
  assert(mission_progress.destroy_done == 3);
  assert(mission_progress.rescue_done == 5);
  assert(mission_progress.mine_done == 5);
  assert(enable_count == 4);
  assert(enabled_menus[0] == settings_menu && enabled_items[0] == 1);
  assert(enabled_menus[1] == special_menu && enabled_items[1] == 1);
  assert(enabled_menus[2] == mission_menu && enabled_items[2] == 1);
  assert(enabled_menus[3] == mission_menu && enabled_items[3] == 15);

  puts("Mac mission-completion tests passed");
  return 0;
}
