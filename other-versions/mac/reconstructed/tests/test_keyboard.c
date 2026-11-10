#include <assert.h>
#include <stdio.h>

#include "gato.h"

enum Action {
  ACTION_NONE,
  ACTION_TORPEDO,
  ACTION_PERISCOPE,
  ACTION_HELM,
  ACTION_THROTTLE,
  ACTION_POWER
};

typedef struct KeyExpectation {
  char key;
  enum Action action;
  short h;
  short v;
} KeyExpectation;

static enum Action action;
static Point clicked;
static WindowPtr selected[3];
static int select_count;
static int plot_count;
static long plot_x;
static long plot_y;
static short beep_duration;

void SetPt(Point *point,short h,short v) { point->h = h; point->v = v; }
void handle_torpedo_panel_click(Sub *sub,Point *point)
{ (void)sub; action = ACTION_TORPEDO; clicked = *point; }
void handle_periscope_control_click(GameState *game,Point *point)
{ (void)game; action = ACTION_PERISCOPE; clicked = *point; }
void click_rudder_planes(Sub *sub,Point *point)
{ (void)sub; action = ACTION_HELM; clicked = *point; }
void set_throttle_from_click(Throttle *throttle,Point *point)
{ (void)throttle; action = ACTION_THROTTLE; clicked = *point; }
void click_power_buttons(Sub *sub,Point *point)
{ (void)sub; action = ACTION_POWER; clicked = *point; }
void SelectWindow(WindowPtr window) { selected[select_count++] = window; }
void plot_sub_on_chart(int x,int y)
{ plot_count++; plot_x = x; plot_y = y; }
void SysBeep(short duration) { beep_duration = duration; }

static void reset_calls(void)
{
  action = ACTION_NONE;
  clicked.h = 0;
  clicked.v = 0;
  select_count = 0;
  plot_count = 0;
  plot_x = 0;
  plot_y = 0;
  beep_duration = 0;
}

int main(void)
{
  static const KeyExpectation keys[] = {
    {'7',ACTION_TORPEDO,267,47}, {'8',ACTION_TORPEDO,292,47},
    {'9',ACTION_TORPEDO,267,57}, {'0',ACTION_TORPEDO,292,57},
    {'1',ACTION_TORPEDO,267,69}, {'2',ACTION_TORPEDO,292,69},
    {'3',ACTION_TORPEDO,317,69}, {'4',ACTION_TORPEDO,267,79},
    {'5',ACTION_TORPEDO,292,79}, {'6',ACTION_TORPEDO,318,79},
    {'-',ACTION_TORPEDO,244,52}, {'`',ACTION_TORPEDO,244,74},
    {'I',ACTION_PERISCOPE,453,22}, {'J',ACTION_PERISCOPE,446,29},
    {'K',ACTION_PERISCOPE,475,30}, {'L',ACTION_PERISCOPE,460,29},
    {'<',ACTION_PERISCOPE,453,37},
    {'i',ACTION_HELM,404,28}, {'j',ACTION_HELM,383,49},
    {'k',ACTION_HELM,404,48}, {'l',ACTION_HELM,426,49},
    {',',ACTION_HELM,404,69},
    {'q',ACTION_THROTTLE,360,70}, {'W',ACTION_THROTTLE,360,61},
    {'e',ACTION_THROTTLE,360,52}, {'R',ACTION_THROTTLE,360,43},
    {'t',ACTION_THROTTLE,360,34}, {'Y',ACTION_THROTTLE,360,25},
    {'b',ACTION_POWER,460,53}, {'O',ACTION_POWER,460,65},
    {'d',ACTION_POWER,460,77}
  };
  static int ports[5];
  static const GameState empty_game;
  GameState game;
  unsigned long index;

  game = empty_game;
  mini_chart_port = (GrafPtr)&ports[0];
  damage_port = (GrafPtr)&ports[1];
  periscope_port = (GrafPtr)&ports[2];
  chart_port = (GrafPtr)&ports[3];
  panel_port = (GrafPtr)&ports[4];
  view_port = (GrafPtr)&game;

  for (index = 0; index < sizeof(keys) / sizeof(keys[0]); index++) {
    reset_calls();
    handle_game_key(&game,keys[index].key);
    assert(action == keys[index].action);
    assert(clicked.h == keys[index].h && clicked.v == keys[index].v);
  }

  reset_calls();
  handle_game_key(&game,'p');
  assert(select_count == 3);
  assert(selected[0] == mini_chart_port && selected[1] == damage_port);
  assert(selected[2] == periscope_port);
  assert(periscope_mode == true && map_mode == false);

  reset_calls();
  handle_game_key(&game,'M');
  assert(select_count == 2);
  assert(selected[0] == chart_port && selected[1] == panel_port);
  assert(periscope_mode == false && map_mode == true);

  reset_calls();
  game.sub.depth.value = 1499;
  handle_game_key(&game,'c');
  assert(select_count == 3 && selected[2] == view_port);
  assert(periscope_mode == false && map_mode == false);

  reset_calls();
  game.sub.depth.value = 1500;
  handle_game_key(&game,'C');
  assert(select_count == 0);

  reset_calls();
  game.sub.x = 111;
  game.sub.y = 222;
  handle_game_key(&game,'g');
  assert(plot_count == 1 && plot_x == 111 && plot_y == 222);

  reset_calls();
  map_mode = false;
  game.sub.x = 100000;
  game.sub.y = 150000;
  game.sub.ships[0].x = 120000;
  game.sub.ships[0].y = 160000;
  game.sub.ships[0].hit_points = 1;
  handle_game_key(&game,'S');
  assert(plot_count == 1 && plot_x == 120000 && plot_y == 160000);

  reset_calls();
  game.sub.ships[0].x = 200000;
  handle_game_key(&game,'s');
  assert(plot_count == 0 && beep_duration == 0);

  reset_calls();
  map_mode = true;
  game.sub.ships[0].hit_points = 0;
  handle_game_key(&game,'S');
  assert(plot_count == 0 && beep_duration == 3);

  reset_calls();
  handle_game_key(&game,'x');
  assert(action == ACTION_NONE && select_count == 0 && plot_count == 0);

  puts("Mac keyboard tests passed");
  return 0;
}
