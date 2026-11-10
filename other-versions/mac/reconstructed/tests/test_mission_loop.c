#include <assert.h>
#include <setjmp.h>

#include "gato.h"

static jmp_buf stop_loop;
static long tick_values[2];
static short tick_index;
static short event_calls;
static short game_calls;
static short system_calls;
static short alert_calls;
static short disable_calls;
static short complete_calls;
static short lost_calls;
static short confirm_calls;
static short quit_calls;
static short redraw_calls;
static short loadout_calls;
static short torpedo_draws;
static short mine_draws;
static short unload_calls;
static bool confirm_result;
static bool point_in_region;
static Point tested_point;
static char *last_alert;

static void clear_bytes(void *memory,unsigned long count)
{
  byte *bytes;
  unsigned long i;

  bytes = (byte *)memory;
  for (i = 0; i < count; ++i)
    bytes[i] = 0;
}

static bool strings_equal(const char *left,const char *right)
{
  while (*left && *left == *right) {
    ++left;
    ++right;
  }
  return *left == *right ? true : false;
}

static void reset_case(GameState *game)
{
  clear_bytes(game,sizeof(*game));
  clear_bytes(&game_status,sizeof(game_status));
  clear_bytes(&mission_progress,sizeof(mission_progress));
  clear_bytes(&sub_condition,sizeof(sub_condition));
  tick_index = 0;
  event_calls = game_calls = system_calls = 0;
  alert_calls = disable_calls = complete_calls = 0;
  lost_calls = confirm_calls = quit_calls = 0;
  redraw_calls = loadout_calls = 0;
  torpedo_draws = mine_draws = unload_calls = 0;
  point_in_region = false;
  last_alert = 0;
  game_status.sub_afloat = SUB_AFLOAT;
  game_status.time_scale = 1;
  mission_progress.task_done = TASK_IN_PROGRESS;
}

long TickCount(void)
{
  assert(tick_index < 2);
  return tick_values[tick_index++];
}

void show_sub_lost(GameState *game) { (void)game; ++lost_calls; }
bool confirm_new_game(GameState *game)
{
  (void)game;
  ++confirm_calls;
  return confirm_result;
}
void quit_dialog(void) { ++quit_calls; longjmp(stop_loop,2); }
void redraw_all(GameState *game) { (void)game; ++redraw_calls; }
bool loadout_dialog(GameState *game)
{
  (void)game;
  ++loadout_calls;
  return true;
}
void draw_torpedo_count(TubePanel *panel) { (void)panel; ++torpedo_draws; }
void draw_mines_left(Sub *sub) { (void)sub; ++mine_draws; }
void alert(char *text) { ++alert_calls; last_alert = text; }
void DisableItem(MenuHandle menu,short item)
{
  assert(menu == reports_menu && item == 4);
  ++disable_calls;
}
void SetPt(Point *point,short h,short v)
{
  point->h = h;
  point->v = v;
}
Boolean PtInRgn(Point point,RgnHandle region)
{
  assert(region == shoal_region);
  tested_point = point;
  return point_in_region;
}
void SystemTask(void) { ++system_calls; }
void mission_complete(GameState *game)
{
  ++complete_calls;
  game->sub.mission.accomplished = true;
}
void handle_event(GameState *game) { (void)game; ++event_calls; }
void game_tick(GameState *game)
{
  (void)game;
  ++game_calls;
  longjmp(stop_loop,1);
}
void UnloadSeg(ProcPtr routine) { (void)routine; ++unload_calls; }

int main(void)
{
  GameState game;
  int stopped;

  reset_case(&game);
  tick_values[0] = 100;
  tick_values[1] = 110;
  game_status.time_scale = 2;
  game_status.alarm_cooldown = 100;
  game_status.detection = 200;
  game_status.attack_cooldown = 300;
  game.sub.mission.hours = 15;
  mission_progress.mission_clock = 53990;
  stopped = setjmp(stop_loop);
  if (!stopped)
    mission_tick(&game);
  assert(stopped == 1);
  assert(mission_delta_ticks == 20 && last_tick == 100);
  assert(game_status.alarm_cooldown == 80);
  assert(game_status.detection == 180);
  assert(game_status.attack_cooldown == 280);
  assert(mission_progress.mission_clock == 54010);
  assert(alert_calls == 1 && disable_calls == 1);
  assert(strings_equal(last_alert,
      "Your time to complete this mission has expired.  If you wish, radio for a new mission."));
  assert(event_calls == 1 && game_calls == 1 && system_calls == 1);

  reset_case(&game);
  tick_values[0] = 20;
  tick_values[1] = 50;
  game_status.time_scale = 3;
  stopped = setjmp(stop_loop);
  if (!stopped)
    mission_tick(&game);
  assert(stopped == 1 && mission_delta_ticks == 60);

  reset_case(&game);
  tick_values[0] = 10;
  tick_values[1] = 11;
  game.sub.mission.category = MISSION_RESCUE;
  game.sub.mission.target_quadrant = 16;
  game.sub.mission.hours = 14;
  game.sub.depth.value = 1499;
  game.sub.x = 9090;
  game.sub.y = 1818;
  point_in_region = true;
  shoal_region = (RgnHandle)1;
  stopped = setjmp(stop_loop);
  if (!stopped)
    mission_tick(&game);
  assert(stopped == 1);
  assert(tested_point.h == 28 && tested_point.v == 2);
  assert(mission_progress.task_done == TASK_DONE);
  assert(alert_calls == 1 && strings_equal(last_alert,
      "Rescue successful.  Return to allied area to complete your mission."));
  assert(complete_calls == 0);

  reset_case(&game);
  tick_values[0] = 10;
  tick_values[1] = 11;
  mission_progress.task_done = TASK_DONE;
  game.sub.mission.hours = 14;
  game.sub.x10 = 0;
  game.sub.y10 = 15000;
  stopped = setjmp(stop_loop);
  if (!stopped)
    mission_tick(&game);
  assert(stopped == 1 && complete_calls == 1 && unload_calls == 1);

  reset_case(&game);
  tick_values[0] = 100;
  tick_values[1] = 101;
  game_status.sub_afloat = SUB_LOST;
  sub_condition.hull_damage = 99;
  confirm_result = true;
  stopped = setjmp(stop_loop);
  if (!stopped)
    mission_tick(&game);
  assert(stopped == 1);
  assert(lost_calls == 1 && confirm_calls == 1);
  assert(redraw_calls == 1 && loadout_calls == 1);
  assert(torpedo_draws == 1 && mine_draws == 1);
  assert(game_status.sub_afloat == SUB_AFLOAT);
  assert(sub_condition.hull_damage == 0 && unload_calls == 4);

  reset_case(&game);
  tick_values[0] = 100;
  game_status.sub_afloat = SUB_LOST;
  confirm_result = false;
  stopped = setjmp(stop_loop);
  if (!stopped)
    mission_tick(&game);
  assert(stopped == 2);
  assert(lost_calls == 1 && confirm_calls == 1 && quit_calls == 1);
  assert(unload_calls == 2);
  return 0;
}
