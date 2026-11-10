#include <assert.h>
#include <stdio.h>

#include "gato.h"

static RgnHandle hit_region;
static bool hit_center;
static int draw_count;
static const byte *sound_record;
static bool sound_async;
static int sound_count;

Boolean PtInRgn(Point point,RgnHandle region)
{ (void)point; return region == hit_region ? true : false; }
Boolean PtInRect(Point point,const Rect *rect)
{ (void)point; (void)rect; return hit_center; }
void draw_helm_buttons(Helm *helm) { (void)helm; draw_count++; }
void play_sound(byte *record,bool asynchronous)
{
  sound_record = record;
  sound_async = asynchronous;
  sound_count++;
}

static void reset_records(void)
{
  hit_region = 0;
  hit_center = false;
  draw_count = 0;
  sound_record = 0;
  sound_count = 0;
}

int main(void)
{
  static Sub sub;
  static short regions[4];
  Point point;

  dive_up_region = (RgnHandle)&regions[0];
  dive_down_region = (RgnHandle)&regions[1];
  rudder_left_region = (RgnHandle)&regions[2];
  rudder_right_region = (RgnHandle)&regions[3];
  game_status.damaged_systems[SYS_DIVE_PLANES] = SYSTEM_INTACT;
  game_status.damaged_systems[SYS_RUDDER] = SYSTEM_INTACT;
  game_status.aground = false;
  point.v = 0;
  point.h = 0;

  reset_records();
  sub.depth.value = 500;
  hit_region = dive_up_region;
  click_rudder_planes(&sub,&point);
  assert(sub.helm.dive_planes == PLANES_UP && draw_count == 1);
  assert(sound_count == 0);

  reset_records();
  hit_region = dive_down_region;
  click_rudder_planes(&sub,&point);
  assert(sub.helm.dive_planes == PLANES_DOWN && draw_count == 1);
  assert(sound_count == 1 && sound_record == snd_dive_warning);
  assert(sound_async == true);

  reset_records();
  hit_region = rudder_left_region;
  click_rudder_planes(&sub,&point);
  assert(sub.helm.rudder == RUDDER_LEFT && draw_count == 1);

  reset_records();
  sub.helm.rudder = RUDDER_RIGHT;
  sub.helm.dive_planes = PLANES_DOWN;
  hit_center = true;
  click_rudder_planes(&sub,&point);
  assert(sub.helm.rudder == RUDDER_CENTRE);
  assert(sub.helm.dive_planes == PLANES_CENTRE && draw_count == 1);

  reset_records();
  game_status.damaged_systems[SYS_RUDDER] = SYSTEM_DAMAGED;
  game_status.damaged_systems[SYS_DIVE_PLANES] = SYSTEM_DAMAGED;
  sub.helm.rudder = RUDDER_RIGHT;
  sub.helm.dive_planes = PLANES_DOWN;
  hit_center = true;
  click_rudder_planes(&sub,&point);
  assert(sub.helm.rudder == RUDDER_RIGHT);
  assert(sub.helm.dive_planes == PLANES_DOWN && draw_count == 1);

  assert(snd_dive_warning[0] == 0x00 && snd_dive_warning[1] == 0xe0);
  assert(snd_dive_warning[223] == 0x00);

  puts("Mac helm-click tests passed");
  return 0;
}
