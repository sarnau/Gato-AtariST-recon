/* Mission startup recovered from Macintosh CODE9:0000. */

#include "gato.h"

void start_mission(GameState *game,short mission_number)
{
  long i;
  long used_names;

  used_names = 0;
  for (i = 0; i < SHIP_NAME_COUNT; ++i) {
    if (ship_name_usage[i] > 0)
      ++used_names;
  }
  if (used_names > 79) {
    alert("You sunk so many ships, there are not enough to start a new mission. Congratulations ... try a new game at a higher level");
    return;
  }

  release_names();
  load_mission(&game->sub.mission,&game->sub.ships[1],mission_number);
  for (i = 1; i <= (sbyte)game->sub.mission.ship_count; ++i) {
    assign_ship_name(&game->sub.ships[i]);
    ship_init(&game->sub.ships[i]);
  }

  radio_message_page(game->sub.mission.orders,
                     game_status.level < 8 ? true : false,true);
  mission_progress.mission_clock = 0;
  mission_progress.mission_count = 0;
  mission_progress.task_done = TASK_IN_PROGRESS;

  if (game->sub.mission.category == MISSION_MINE) {
    loadout_dialog(game);
    draw_torpedo_count(&game->sub.tube_panel);
    draw_mines_left(&game->sub);
  }

  if ((sbyte)game->sub.mission.hours > 14)
    EnableItem(reports_menu,4);
  else
    DisableItem(reports_menu,4);
  EnableItem(mission_menu,2);
}

