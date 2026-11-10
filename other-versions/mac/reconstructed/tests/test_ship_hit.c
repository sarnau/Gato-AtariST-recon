#include <assert.h>
#include "gato.h"

static Picture picture;
static PicPtr picture_pointer = &picture;
static short picture_id;
static long range_result;
static short bearing_result;
static short line_count;
static short radar_count;
static short sound_count;
static short periscope_draw_count;
static short background_count;
static short alert_count;
static short enable_count;
static short first_move_h;
static short first_move_v;
static short first_line_h;
static short first_line_v;
static short current_h;
static short current_v;

static void clear_bytes(void *memory,long size)
{
  byte *bytes = memory;
  while (size-- > 0)
    *bytes++ = 0;
}

long long_abs(long value) { return value < 0 ? -value : value; }

void draw_periscope_view(GameState *game)
{
  (void)game;
  ++periscope_draw_count;
}

void draw_view_background(GameState *game)
{
  (void)game;
  ++background_count;
}

void ReadDateTime(MacLong *seconds) { *seconds = 1234; }
void Secs2Date(MacLong seconds,void *record)
{
  DateTimeRec *date = record;
  assert(seconds == 1234);
  clear_bytes(date,sizeof(*date));
  date->month = 7;
  date->day = 14;
}

void EnableItem(MenuHandle menu,short item)
{
  (void)menu;
  assert(item == 1 || item == 15);
  ++enable_count;
}

int distance(short x1,short y1,short x2,short y2)
{
  (void)x1; (void)y1; (void)x2; (void)y2;
  return range_result;
}

short course_to(short x1,short y1,short x2,short y2)
{
  (void)x1; (void)y1; (void)x2; (void)y2;
  return bearing_result;
}

PicHandle GetPicture(short resource_id)
{
  picture_id = resource_id;
  return &picture_pointer;
}

void copy_rect(const Rect *source,Rect *destination) { *destination = *source; }

void InsetRect(Rect *rect,short dh,short dv)
{
  rect->left += dh;
  rect->right -= dh;
  rect->top += dv;
  rect->bottom -= dv;
}

void OffsetRect(Rect *rect,short dh,short dv)
{
  rect->left += dh;
  rect->right += dh;
  rect->top += dv;
  rect->bottom += dv;
}

void SetPort(GrafPtr port) { (void)port; }
void PenMode(short mode) { (void)mode; }
void PenPat(const Pattern pattern) { (void)pattern; }
void MoveTo(short h,short v)
{
  current_h = h;
  current_v = v;
}

void LineTo(short h,short v)
{
  if (line_count == 0) {
    first_move_h = current_h;
    first_move_v = current_v;
    first_line_h = h;
    first_line_v = v;
  }
  ++line_count;
}

void radar_update(GameState *game) { (void)game; ++radar_count; }
short Random(void) { return 0; }
void play_sound(void *sound,bool asynchronous)
{
  assert(sound == snd_ship_explosion && asynchronous == true);
  ++sound_count;
}

void alert(char *message) { assert(message != 0); ++alert_count; }
void draw_dot(short x,short y) { (void)x; (void)y; }

void SetRect(Rect *rect,short left,short top,short right,short bottom)
{
  rect->left = left;
  rect->top = top;
  rect->right = right;
  rect->bottom = bottom;
}

void FillRect(const Rect *rect,const Pattern pattern)
{
  (void)rect;
  (void)pattern;
}

static void reset_counters(void)
{
  line_count = 0;
  radar_count = 0;
  sound_count = 0;
  periscope_draw_count = 0;
  background_count = 0;
  alert_count = 0;
  enable_count = 0;
}

int main(void)
{
  GameState game;
  MissionHeader mission;
  ShipSlot *ship;
  char ports[3];

  clear_bytes(&game,sizeof(game));
  clear_bytes(&mission,sizeof(mission));
  picture.pic_frame.left = 0;
  picture.pic_frame.top = 0;
  picture.pic_frame.right = 60;
  picture.pic_frame.bottom = 40;
  periscope_port = (GrafPtr)&ports[0];
  view_port = (GrafPtr)&ports[1];
  gauge_text_port = (GrafPtr)&ports[2];
  game.sub.periscope.up = PERISCOPE_UP;
  game.sub.depth.value = 0;
  game_status.damaged_systems[SYS_PERISCOPE] = SYSTEM_INTACT;
  game_status.horizon_y = 69;
  game_status.daytime = true;
  range_result = 1575;
  bearing_result = 0;
  map_mode = false;
  periscope_mode = true;
  ship = &game.sub.ships[1];
  ship->ship_class = PT_BOAT;

  reset_counters();
  ship_hit(ship,&mission,&game,HIT_DAMAGED);
  assert(picture_id == 2000);
  assert(line_count == 37 && radar_count == 37);
  assert(first_move_h == 242 && first_move_v == 69);
  assert(first_line_h == 246 && first_line_v == 69);
  assert(sound_count == 0);
  assert(periscope_draw_count == 1);

  clear_bytes(&game,sizeof(game));
  clear_bytes(&mission,sizeof(mission));
  reset_counters();
  map_mode = true;
  periscope_mode = false;
  game.sub.mission.ship_count = 1;
  ship = &game.sub.ships[1];
  ship->ship_class = PT_BOAT;
  ship->name_index = 3;
  ship->hit_points = 10;
  mission.category = MISSION_DESTROY;
  mission.required = 1;
  mission.ship_count = 1;
  mission.hours = 10;
  mission_progress.task_done = TASK_IN_PROGRESS;
  mission_progress.destroy_done = 0;
  mission_progress.mission_clock = 100;

  ship_hit(ship,&mission,&game,HIT_SUNK);
  assert(ship->hit_points == 0);
  assert(ship_name_usage[3] == 7 * 256 + 14);
  assert(enable_count == 4);
  assert(periscope_draw_count == 1);
  assert(sound_count == 1);
  assert(mission_progress.destroy_done == 1);
  assert(mission_progress.task_done == TASK_DONE);
  assert(alert_count == 1);
  assert(background_count == 0);
  return 0;
}
