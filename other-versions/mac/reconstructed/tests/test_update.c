#include <assert.h>

#include "gato.h"

static long tick_value;
static short call_number;
static short removed_mine;
static short alert_count;

long TickCount(void)
{
  return tick_value;
}

static void expect_call(short expected)
{
  ++call_number;
  assert(call_number == expected);
}

void sub_speed(Sub *sub) { (void)sub; expect_call(1); }
void sub_move_position(GameState *game) { (void)game; expect_call(2); }
void sub_turn(Sub *sub) { (void)sub; expect_call(3); }
void sub_depth(Sub *sub) { (void)sub; expect_call(4); }
void sub_oxygen(Sub *sub) { (void)sub; expect_call(5); }
void sub_power(Sub *sub) { (void)sub; expect_call(6); }
void radar_update(GameState *game) { (void)game; expect_call(7); }
void torpedo_update(TubePanel *panel) { (void)panel; expect_call(8); }
void mines_update(Sub *sub,MissionHeader *mission)
{
  assert(mission == &sub->mission);
  expect_call(9);
}
void update_gauges(Sub *sub) { (void)sub; expect_call(10); }

void SetRect(Rect *rect,short left,short top,short right,short bottom)
{
  rect->left = left;
  rect->top = top;
  rect->right = right;
  rect->bottom = bottom;
}

void SetPt(Point *point,short h,short v)
{
  point->h = h;
  point->v = v;
}

Boolean PtInRect(Point point,const Rect *rect)
{
  return point.h >= rect->left && point.h < rect->right &&
         point.v >= rect->top && point.v < rect->bottom;
}

void remove_mine(Sub *sub,short index)
{
  (void)sub;
  removed_mine = index;
}

void alert(char *text)
{
  assert(text[0] == 'O');
  ++alert_count;
}

int main(void)
{
  GameState game = {0};

  last_tick = 100;
  tick_value = 130;
  game_status.time_scale = 3;
  game_status.sub_afloat = SUB_AFLOAT;
  game.sub.depth.value = 2999;
  game.sub.x10 = 1000;
  game.sub.y10 = 2000;
  game.sub.laid_mines[1].timer = 0;
  game.sub.laid_mines[1].x10 = 1000;
  game.sub.laid_mines[1].y10 = 2000;
  sub_condition.mine_slots_used = 1;

  sub_update(&game);
  assert(last_tick == 130);
  assert(radar_delta_ticks == 20);
  assert(delta_ticks == 60);
  assert(call_number == 10);
  assert(removed_mine == 1 && alert_count == 1);
  assert(game_status.sub_afloat == SUB_LOST);

  call_number = 0;
  removed_mine = 0;
  alert_count = 0;
  tick_value = 135;
  game_status.time_scale = 2;
  game.sub.depth.value = 3000;
  sub_update(&game);
  assert(radar_delta_ticks == 5 && delta_ticks == 10);
  assert(removed_mine == 0 && alert_count == 0);
  return 0;
}
