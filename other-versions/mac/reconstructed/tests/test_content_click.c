#include <assert.h>
#include <stdio.h>

#include "gato.h"

static WindowPtr selected[4];
static int select_count;
static int sonar_count;
static int xo_count;
static ProcPtr unloaded;
static int unload_count;
static Sub *mine_sub;
static Point *mine_point;
static GameState *control_game;
static Point *control_point;

void SelectWindow(WindowPtr window) { selected[select_count++] = window; }
void sonar_report(GameState *game) { (void)game; sonar_count++; }
void xo_report(GameState *game) { (void)game; xo_count++; }
void UnloadSeg(ProcPtr routine) { unloaded = routine; unload_count++; }
void handle_mine_panel_click(Sub *sub,Point *point)
{ mine_sub = sub; mine_point = point; }
void click_control_panel(GameState *game,Point *point)
{ control_game = game; control_point = point; }

static void reset_calls(void)
{
  select_count = 0;
  sonar_count = 0;
  xo_count = 0;
  unloaded = 0;
  unload_count = 0;
  mine_sub = 0;
  mine_point = 0;
  control_game = 0;
  control_point = 0;
}

int main(void)
{
  static int ports[8];
  static const GameState empty_game;
  GameState game;
  EventRecord event;

  game = empty_game;
  panel_port = (GrafPtr)&ports[0];
  view_port = (GrafPtr)&ports[1];
  chart_port = (GrafPtr)&ports[2];
  gauge_port = (GrafPtr)&ports[3];
  periscope_port = (GrafPtr)&ports[4];
  damage_port = (GrafPtr)&ports[5];
  mini_chart_port = (GrafPtr)&ports[6];
  gauge_text_port = (GrafPtr)&ports[7];

  reset_calls();
  handle_content_click(gauge_text_port,&game,&event);
  assert(sonar_count == 1 && unload_count == 1);
  assert(unloaded == (ProcPtr)sonar_report);

  reset_calls();
  map_mode = false;
  periscope_mode = true;
  handle_content_click(mini_chart_port,&game,&event);
  assert(map_mode == true && periscope_mode == false);
  assert(select_count == 2);
  assert(selected[0] == chart_port && selected[1] == panel_port);

  reset_calls();
  handle_content_click(damage_port,&game,&event);
  assert(xo_count == 1 && unload_count == 1);
  assert(unloaded == (ProcPtr)xo_report);

  reset_calls();
  map_mode = true;
  periscope_mode = true;
  game.sub.depth.value = 1499;
  handle_content_click(periscope_port,&game,&event);
  assert(map_mode == false && periscope_mode == false);
  assert(select_count == 1 && selected[0] == view_port);

  reset_calls();
  map_mode = true;
  periscope_mode = true;
  game.sub.depth.value = 1500;
  handle_content_click(periscope_port,&game,&event);
  assert(map_mode == true && periscope_mode == true && select_count == 0);

  reset_calls();
  periscope_mode = false;
  handle_content_click(view_port,&game,&event);
  assert(periscope_mode == true);
  assert(select_count == 1 && selected[0] == periscope_port);

  reset_calls();
  map_mode = true;
  periscope_mode = false;
  handle_content_click(chart_port,&game,&event);
  assert(map_mode == false && periscope_mode == true);
  assert(select_count == 3);
  assert(selected[0] == mini_chart_port);
  assert(selected[1] == damage_port);
  assert(selected[2] == periscope_port);

  reset_calls();
  handle_content_click(panel_port,&game,&event);
  assert(mine_sub == &game.sub && mine_point == &event.where);

  reset_calls();
  handle_content_click(gauge_port,&game,&event);
  assert(control_game == &game && control_point == &event.where);

  puts("Mac content-click tests passed");
  return 0;
}
