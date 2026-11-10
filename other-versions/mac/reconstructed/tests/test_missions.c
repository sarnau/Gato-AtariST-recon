#include <assert.h>

#include "gato.h"

static short released;
static short loaded_mission;
static short assigned;
static short initialized;
static short radio_calls;
static bool radio_wrap;
static bool radio_morse;
static short loadout_calls;
static short torpedo_draws;
static short mine_draws;
static short enabled_report;
static short disabled_report;
static short enabled_mission;
static short alert_calls;

void release_names(void) { ++released; }
void load_mission(MissionHeader *header,ShipSlot *ships,short mission)
{
  assert(ships != 0);
  loaded_mission = mission;
  header->ship_count = 2;
  header->category = MISSION_MINE;
  header->hours = 15;
}
int assign_ship_name(ShipSlot *ship) { (void)ship; ++assigned; return 0; }
void ship_init(ShipSlot *ship) { (void)ship; ++initialized; }
void radio_message_page(char *text,bool wrap,bool morse)
{
  (void)text;
  ++radio_calls;
  radio_wrap = wrap;
  radio_morse = morse;
}
bool loadout_dialog(GameState *game) { (void)game; ++loadout_calls; return true; }
void draw_torpedo_count(TubePanel *panel) { (void)panel; ++torpedo_draws; }
void draw_mines_left(Sub *sub) { (void)sub; ++mine_draws; }
void EnableItem(MenuHandle menu,short item)
{
  if (menu == reports_menu && item == 4)
    ++enabled_report;
  if (menu == mission_menu && item == 2)
    ++enabled_mission;
}
void DisableItem(MenuHandle menu,short item)
{
  if (menu == reports_menu && item == 4)
    ++disabled_report;
}
void alert(char *text) { assert(text[0] == 'Y'); ++alert_calls; }

int main(void)
{
  GameState game = {0};
  char *reports_storage;
  char *mission_storage;
  short i;

  reports_menu = &reports_storage;
  mission_menu = &mission_storage;
  game_status.level = 7;
  mission_progress.mission_clock = 99;
  mission_progress.mission_count = 88;
  mission_progress.task_done = TASK_DONE;
  start_mission(&game,4);
  assert(released == 1 && loaded_mission == 4);
  assert(assigned == 2 && initialized == 2);
  assert(radio_calls == 1 && radio_wrap == true && radio_morse == true);
  assert(mission_progress.mission_clock == 0);
  assert(mission_progress.mission_count == 0);
  assert(mission_progress.task_done == TASK_IN_PROGRESS);
  assert(loadout_calls == 1 && torpedo_draws == 1 && mine_draws == 1);
  assert(enabled_report == 1 && disabled_report == 0);
  assert(enabled_mission == 1);

  for (i = 0; i < 80; ++i)
    ship_name_usage[i] = 1;
  start_mission(&game,5);
  assert(alert_calls == 1);
  assert(loaded_mission == 4);
  return 0;
}
