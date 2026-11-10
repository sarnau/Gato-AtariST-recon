#include <assert.h>

#include "gato.h"

static int32 protection_timer;
static bool in_shoal;
static bool at_waypoint;
static short course_result;
static long distance_results[8];
static short distance_index;
static long tick_results[4];
static short tick_index;
static short random_result;
static short course_calls;
static short course_x2;
static short course_y2;
static short sound_count;
static const byte *last_sound;
static short damage_count;
static DamageSystem last_damage;
static short invert_count;
static short resolve_count;
static short dot_count;
static short dot_h;
static short dot_v;
static GrafPtr selected_port;
static short pen_modes[4];
static short pen_count;

static void reset_case(GameState *game,ShipSlot **ship)
{
  static char chart_storage;
  static char mini_storage;
  byte *bytes;
  unsigned long i;

  bytes = (byte *)game;
  for (i = 0; i < sizeof(*game); ++i)
    bytes[i] = 0;
  bytes = (byte *)&game_status;
  for (i = 0; i < sizeof(game_status); ++i)
    bytes[i] = 0;
  bytes = (byte *)&ship_settings;
  for (i = 0; i < sizeof(ship_settings); ++i)
    bytes[i] = 0;

  *ship = &game->sub.ships[1];
  (*ship)->ship_class = FREIGHTER;
  (*ship)->speed = 20;
  (*ship)->waypoint_count = 1;
  (*ship)->next_waypoint = 1;
  (*ship)->loop_waypoint = 0;
  (*ship)->waypoint_x[1] = 10000;
  (*ship)->waypoint_y[1] = 20000;
  (*ship)->x = 10000;
  (*ship)->y = 20000;
  (*ship)->x10 = 1000;
  (*ship)->y10 = 2000;
  game_status.level = 2;
  ship_settings.cruise_speed = 5;
  delta_ticks = 10;
  protection_timer = 0;
  copy_protection_clock = &protection_timer;
  copy_protection_failed = false;
  chart_port = (GrafPtr)&chart_storage;
  mini_chart_port = (GrafPtr)&mini_storage;
  in_shoal = false;
  at_waypoint = false;
  course_result = 90;
  distance_index = tick_index = 0;
  course_calls = sound_count = damage_count = 0;
  invert_count = resolve_count = dot_count = 0;
  pen_count = 0;
  selected_port = 0;
}

void SetPt(Point *point,short h,short v) { point->h = h; point->v = v; }
Boolean PtInRgn(Point point,RgnHandle region)
{
  (void)point;
  assert(region == shoal_region);
  return in_shoal;
}
Boolean PtInRect(Point point,const Rect *rect)
{
  (void)point;
  (void)rect;
  return at_waypoint;
}
void SetRect(Rect *rect,short left,short top,short right,short bottom)
{
  rect->left = left;
  rect->top = top;
  rect->right = right;
  rect->bottom = bottom;
}
short course_to(short x1,short y1,short x2,short y2)
{
  (void)x1;
  (void)y1;
  course_x2 = x2;
  course_y2 = y2;
  ++course_calls;
  return course_result;
}
int distance(short x1,short y1,short x2,short y2)
{
  (void)x1;
  (void)y1;
  (void)x2;
  (void)y2;
  return distance_results[distance_index++];
}
short isin(short degrees) { (void)degrees; return 0; }
long TickCount(void) { return tick_results[tick_index++]; }
short Random(void) { return random_result; }
long long_abs(long value) { return value < 0 ? -value : value; }
void play_sound(byte *record,bool asynchronous)
{
  assert(asynchronous == true);
  last_sound = record;
  ++sound_count;
}
void damage_subsystem(Sub *sub,DamageSystem system)
{
  (void)sub;
  last_damage = system;
  ++damage_count;
}
void invert_gauge_panel(void) { ++invert_count; }
void SetPort(GrafPtr port) { selected_port = port; }
void PenMode(short mode) { pen_modes[pen_count++] = mode; }
void draw_dot(short h,short v) { dot_h = h; dot_v = v; ++dot_count; }
void resolve_ship_contacts(ShipSlot *ship,GameState *game)
{
  assert(ship == &game->sub.ships[1]);
  ++resolve_count;
}

int main(void)
{
  GameState game;
  ShipSlot *ship;

  reset_case(&game,&ship);
  ship->course = 9000;
  map_mode = true;
  at_waypoint = true;
  ship_move(ship,&game);
  assert(course_calls == 1 && course_x2 == 1000 && course_y2 == 2000);
  assert(ship->x10 == 1000 && ship->y10 == 2000);
  assert(ship->next_waypoint == 0);
  assert(dot_count == 1 && selected_port == chart_port);
  assert(dot_h == 29 && dot_v == 22);
  assert(pen_count == 2 && pen_modes[0] == 9 && pen_modes[1] == 10);
  assert(resolve_count == 1);
  assert(ship_settings.cruise_speed == 5 && ship->speed == 20);

  reset_case(&game,&ship);
  in_shoal = true;
  chart_picture_ids[0] = 16;
  chart_picture_rects[0].left = 10;
  chart_picture_rects[0].right = 20;
  chart_picture_rects[0].top = 30;
  chart_picture_rects[0].bottom = 40;
  ship->x10 = 1000;
  ship->y10 = 2000;
  ship->course = 27000;
  course_result = 90;
  game_status.level = 9;
  map_mode = true;
  ship_move(ship,&game);
  assert(course_calls == 1);
  assert(course_x2 == -368 && course_y2 == 3220);

  reset_case(&game,&ship);
  game_status.level = 2;
  game_status.detection = 1;
  game_status.last_known_x = 1200;
  game_status.last_known_y = 2000;
  ship_settings.aggressive[FREIGHTER] = 1;
  game.sub.depth.value = 1000;
  distance_results[0] = 200;
  distance_results[1] = 100;
  tick_results[0] = 6;
  tick_results[1] = 7;
  course_result = 90;
  ship->course = 9000;
  map_mode = false;
  game_status.level = 9;
  ship_move(ship,&game);
  assert(game_status.attack_cooldown == 60);
  assert(sound_count == 1 && last_sound == snd_gunfire);
  assert(damage_count == 1 && last_damage == (DamageSystem)7);

  reset_case(&game,&ship);
  game_status.level = 9;
  game_status.detection = 1;
  game_status.last_known_x = 1050;
  game_status.last_known_y = 2000;
  game_status.last_known_depth = 3000;
  ship_settings.aggressive[FREIGHTER] = 1;
  game.sub.depth.value = 3000;
  distance_results[0] = 50;
  distance_results[1] = 100;
  distance_results[2] = 100;
  random_result = -32768;
  course_result = 90;
  ship->course = 9000;
  map_mode = false;
  ship_move(ship,&game);
  assert(sound_count == 1 && last_sound == snd_depth_charge);
  assert(invert_count == 2);
  assert(damage_count == 1 && last_damage == (DamageSystem)3);

  reset_case(&game,&ship);
  protection_timer = 5026;
  copy_protection_failed = true;
  ship->course = 9000;
  ship_move(ship,&game);
  assert(game.sub.mission.ship_count == 0x84);

  assert(snd_depth_charge[0] == 1 && snd_depth_charge[1] == 6);
  assert(snd_depth_charge[263] == 0x83);
  assert(snd_gunfire[0] == 1 && snd_gunfire[1] == 6);
  assert(snd_gunfire[263] == 0x74);
  return 0;
}
