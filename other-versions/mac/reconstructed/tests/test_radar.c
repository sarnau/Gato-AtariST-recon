#include <assert.h>

#include "gato.h"

static long ticks;
static GrafPtr selected_port;
static short scope_calls;
static short needle_count;
static short needle_angles[2];
static ShipSlot *echo_ships[4];
static Sub *echo_subs[4];
static short echo_count;

long TickCount(void) { return ticks; }
void SetPort(GrafPtr port) { selected_port = port; }
void radar_draw_scope(GameState *game) { (void)game; ++scope_calls; }
void draw_needle(short x,short y,short length,short degrees)
{
  assert(x == 53 && y == 55 && length == 39);
  needle_angles[needle_count++] = degrees;
}
void update_ship_radar_echo(ShipSlot *ship,Sub *sub)
{
  echo_ships[echo_count] = ship;
  echo_subs[echo_count++] = sub;
}

int main(void)
{
  GameState game = {0};
  char port_storage;

  gauge_text_port = (GrafPtr)&port_storage;
  game_status.damaged_systems[SYS_RADAR] = SYSTEM_INTACT;
  game.sub.depth.value = 1000;
  game.sub.radar_on = RADAR_OFF;
  game.sub.radar_angle = 350;
  game.sub.radar_drawn_angle = 340;
  game.sub.mission.ship_count = 2;
  game.sub.ships[0].hit_points = 1;
  game.sub.ships[1].hit_points = 0;
  game.sub.ships[2].hit_points = 2;
  ticks = 100;
  last_radar_tick = 70;
  radar_update(&game);
  assert(radar_delta_ticks == 20 && last_radar_tick == 100);
  assert(selected_port == gauge_text_port);
  assert(scope_calls == 1 && game.sub.radar_on == RADAR_ON);
  assert(game.sub.radar_angle == 10 && game.sub.radar_drawn_angle == 10);
  assert(needle_count == 2 && needle_angles[0] == 10 && needle_angles[1] == 340);
  assert(echo_count == 2);
  assert(echo_ships[0] == &game.sub.ships[0]);
  assert(echo_ships[1] == &game.sub.ships[2]);
  assert(echo_subs[0] == &game.sub && echo_subs[1] == &game.sub);

  game.sub.depth.value = 4601;
  ticks = 101;
  radar_update(&game);
  assert(scope_calls == 2 && game.sub.radar_on == RADAR_OFF);

  game_status.damaged_systems[SYS_RADAR] = SYSTEM_DAMAGED;
  selected_port = 0;
  ticks = 102;
  radar_update(&game);
  assert(selected_port == 0);
  assert(last_radar_tick == 102 && radar_delta_ticks == 1);
  return 0;
}
