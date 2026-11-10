#include <assert.h>

#include "gato.h"

static short event_calls;
static short update_calls;
static short move_calls;
static short detect_calls;
static short view_calls;
static short menu_calls;

void handle_event(GameState *game) { (void)game; ++event_calls; }
void sub_update(GameState *game) { (void)game; ++update_calls; }
void ship_move(ShipSlot *ship,GameState *game)
{
  (void)ship;
  (void)game;
  ++move_calls;
}
void ship_detect_sub(ShipSlot *ship,Sub *sub,GameState *game)
{
  assert(sub == &game->sub);
  assert(ship == &game->sub.ships[0]);
  ++detect_calls;
}
void draw_periscope_view(GameState *game) { (void)game; ++view_calls; }
void EnableItem(MenuHandle menu,short item)
{
  (void)menu;
  (void)item;
  ++menu_calls;
}

int main(void)
{
  GameState game = {0};

  game.sub.mission.ship_count = 1;
  game.sub.ships[0].hit_points = 10;
  game.sub.ships[1].hit_points = 0;
  game_status.suspended = 0;
  game_status.menus_enabled = 0;
  game_status.detection = 14399;
  game_tick(&game);
  assert(event_calls == 2 && update_calls == 2);
  assert(move_calls == 1 && detect_calls == 1);
  assert(view_calls == 1);
  assert(game_status.menus_enabled == true);
  assert(menu_calls == 4);

  game_status.suspended = true;
  game_tick(&game);
  assert(event_calls == 2 && view_calls == 1);
  return 0;
}
