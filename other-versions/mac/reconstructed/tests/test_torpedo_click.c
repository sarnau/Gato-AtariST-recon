#include <assert.h>
#include <stdio.h>

#include "gato.h"

static const Rect *hit_rect;
static const Rect *inverted_rect;
static int invert_count;
static const byte *sound_record;
static bool sound_async;
static int sound_count;
static Sub *launched_sub;
static short launched_tube;
static int launch_count;
static TubeSlot *mine_tube;
static Sub *mine_sub;
static long mine_x10;
static long mine_y10;
static long mine_number;
static int mine_count;

Boolean PtInRect(Point point,const Rect *rect)
{
  (void)point;
  return rect == hit_rect ? true : false;
}

void InvertOval(const Rect *rect)
{
  inverted_rect = rect;
  invert_count++;
}

void play_sound(byte *record,bool asynchronous)
{
  sound_record = record;
  sound_async = asynchronous;
  sound_count++;
}

void launch_torpedo(Sub *sub,short tube)
{
  launched_sub = sub;
  launched_tube = tube;
  launch_count++;
}

void lay_mine(TubeSlot *tube,Sub *sub,int x10,int y10,int tube_number)
{
  mine_tube = tube;
  mine_sub = sub;
  mine_x10 = x10;
  mine_y10 = y10;
  mine_number = tube_number;
  mine_count++;
}

static void reset_calls(void)
{
  hit_rect = 0;
  inverted_rect = 0;
  invert_count = 0;
  sound_record = 0;
  sound_async = false;
  sound_count = 0;
  launched_sub = 0;
  launched_tube = 0;
  launch_count = 0;
  mine_tube = 0;
  mine_sub = 0;
  mine_x10 = 0;
  mine_y10 = 0;
  mine_number = 0;
  mine_count = 0;
}

int main(void)
{
  static const Sub empty_sub;
  Sub sub;
  Point point;

  sub = empty_sub;
  point.v = 0;
  point.h = 0;
  game_status.damaged_systems[SYS_FORWARD_TORPEDO] = SYSTEM_INTACT;
  game_status.damaged_systems[SYS_AFT_TORPEDO] = SYSTEM_INTACT;

  reset_calls();
  hit_rect = &sub.tube_panel.stern_door_lamp;
  handle_torpedo_panel_click(&sub,&point);
  assert(sub.tube_panel.stern_open == DOORS_OPEN);
  assert(invert_count == 1);
  assert(inverted_rect == &sub.tube_panel.stern_door_lamp);
  assert(sound_count == 1 && sound_record == snd_torpedo_door);
  assert(sound_async == true);

  reset_calls();
  hit_rect = &sub.tube_panel.bow_door_lamp;
  handle_torpedo_panel_click(&sub,&point);
  assert(sub.tube_panel.bow_open == DOORS_OPEN);
  assert(invert_count == 1);
  assert(sound_count == 1 && sound_record == snd_torpedo_door);

  reset_calls();
  sub.tube_panel.torpedoes = 4;
  sub.tube_panel.tubes[3].load = LOAD_TORPEDO;
  hit_rect = &sub.tube_panel.tubes[3].rect;
  handle_torpedo_panel_click(&sub,&point);
  assert(launch_count == 1);
  assert(launched_sub == &sub && launched_tube == 3);
  assert(sound_count == 1 && sound_record == snd_torpedo_launch);
  assert(mine_count == 0);

  reset_calls();
  sub.x10 = 123;
  sub.y10 = -45;
  sub.tube_panel.tubes[8].load = LOAD_MINE;
  hit_rect = &sub.tube_panel.tubes[8].rect;
  handle_torpedo_panel_click(&sub,&point);
  assert(mine_count == 1);
  assert(mine_tube == &sub.tube_panel.tubes[8]);
  assert(mine_sub == &sub && mine_x10 == 123 && mine_y10 == -45);
  assert(mine_number == 8);
  assert(launch_count == 0 && sound_count == 0);

  reset_calls();
  sub.depth.value = 6000;
  hit_rect = &sub.tube_panel.tubes[3].rect;
  handle_torpedo_panel_click(&sub,&point);
  assert(launch_count == 0 && mine_count == 0);

  reset_calls();
  sub.depth.value = 0;
  sub.tube_panel.tubes[3].run_time = 1;
  hit_rect = &sub.tube_panel.tubes[3].rect;
  handle_torpedo_panel_click(&sub,&point);
  assert(launch_count == 0 && mine_count == 0);

  reset_calls();
  sub.depth.value = 6000;
  sub.tube_panel.stern_open = DOORS_CLOSED;
  hit_rect = &sub.tube_panel.stern_door_lamp;
  handle_torpedo_panel_click(&sub,&point);
  assert(sub.tube_panel.stern_open == DOORS_OPEN);
  assert(invert_count == 1 && sound_count == 1);

  assert(snd_torpedo_door[0] == 0x00);
  assert(snd_torpedo_door[1] == 0x0e);
  assert(snd_torpedo_launch[0] == 0x01);
  assert(snd_torpedo_launch[1] == 0x06);
  assert(snd_torpedo_launch[261] == 0x87);
  assert(snd_torpedo_launch[262] == 0x74);
  assert(snd_torpedo_launch[263] == 0x80);

  puts("Mac torpedo-click tests passed");
  return 0;
}
