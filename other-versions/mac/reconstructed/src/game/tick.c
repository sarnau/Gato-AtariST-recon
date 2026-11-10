/* Outer simulation slice recovered from Macintosh CODE1:0776. */

#include "gato.h"

void game_tick(GameState *game)
{
  long i;
  ShipSlot *ship;

  if (game_status.suspended)
    return;

  for (i = 0; i <= (sbyte)game->sub.mission.ship_count; ++i) {
    handle_event(game);
    sub_update(game);
    ship = &game->sub.ships[i];
    if (ship->hit_points > 0) {
      ship_move(ship,game);
      ship_detect_sub(ship,&game->sub,game);
    }
  }

  draw_periscope_view(game);
  if (!game_status.menus_enabled && game_status.detection < 14400) {
    game_status.menus_enabled = true;
    EnableItem(special_menu,1);
    EnableItem(settings_menu,1);
    EnableItem(mission_menu,1);
    EnableItem(mission_menu,15);
  }
}
