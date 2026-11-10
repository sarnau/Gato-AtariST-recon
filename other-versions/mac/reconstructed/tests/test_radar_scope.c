#include <assert.h>

#include "gato.h"

static short needle_count;
static short dot_h[8];
static short dot_v[8];
static short dot_count;
static Dial *digit_dials[3];
static short digit_count;
static long test_range;
static short test_course;
static const byte *played_sound;

void draw_needle(short x,short y,short length,short degrees)
{
  assert(x == 53 && y == 55 && length == 39 && degrees == 12);
  ++needle_count;
}
void draw_dot(short h,short v)
{
  dot_h[dot_count] = h;
  dot_v[dot_count++] = v;
}
void draw_dial_digits(Dial *dial) { digit_dials[digit_count++] = dial; }
int distance(short x1,short y1,short x2,short y2)
{
  assert(x1 == 10 && y1 == 20 && x2 == 30 && y2 == 40);
  return test_range;
}
short course_to(short x1,short y1,short x2,short y2)
{
  (void)x1; (void)y1; (void)x2; (void)y2;
  return test_course;
}
short isin(short degrees)
{
  if (degrees == 100) return 9000;
  if (degrees == 190) return 4500;
  return 0;
}
void play_sound(byte *sound_record,bool asynchronous)
{
  assert(asynchronous == true);
  played_sound = sound_record;
}

int main(void)
{
  GameState game = {0};
  ShipSlot *ship;

  game.sub.radar_on = RADAR_ON;
  game.sub.radar_drawn_angle = 12;
  game.sub.mission.ship_count = 2;
  game.sub.ships[0].hit_points = 1;
  game.sub.ships[0].echo_timer = 5;
  game.sub.ships[0].echo_x = 60;
  game.sub.ships[0].echo_y = 61;
  game.sub.ships[1].hit_points = 1;
  game.sub.ships[2].hit_points = 0;
  game.sub.ships[2].echo_timer = 5;
  radar_draw_scope(&game);
  assert(needle_count == 1);
  assert(dot_count == 1 && dot_h[0] == 60 && dot_v[0] == 61);
  assert(digit_count == 3);
  assert(digit_dials[0] == &game.sub.depth);
  assert(digit_dials[1] == &game.sub.speed);
  assert(digit_dials[2] == &game.sub.heading);

  dot_count = 0;
  ship = &game.sub.ships[0];
  game.sub.x10 = 10;
  game.sub.y10 = 20;
  game.sub.heading.value = 0;
  game.sub.radar_drawn_angle = 0;
  game.sub.radar_angle = 20;
  ship->x10 = 30;
  ship->y10 = 40;
  ship->echo_timer = 1;
  ship->echo_x = 70;
  ship->echo_y = 71;
  radar_delta_ticks = 2;
  test_range = 1000;
  test_course = 100;
  update_ship_radar_echo(ship,&game.sub);
  assert(dot_count == 2 && dot_h[0] == 70 && dot_v[0] == 71);
  assert(ship->echo_x == 63 && ship->echo_y == 50);
  assert(dot_h[1] == 63 && dot_v[1] == 50);
  assert(ship->echo_timer == 110);
  assert(played_sound == snd_radar_echo);

  dot_count = 0;
  test_range = 3500;
  ship->echo_timer = 0;
  update_ship_radar_echo(ship,&game.sub);
  assert(dot_count == 0 && ship->echo_timer == 0);
  return 0;
}
