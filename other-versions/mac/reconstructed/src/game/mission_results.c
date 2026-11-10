/* Mission help and completion paths recovered from Macintosh CODE9. */

#include "gato.h"

void radio_for_help(GameState *game)
{
  radio_message_box("MAYDAY... MAYDAY... USS GROWLER REQUEST EMERGENCY       ASSISTANCE.",
                    true);
  game->sub.ships[0].waypoint_x[0] = game->sub.x - 1800;
  game->sub.ships[0].waypoint_y[0] = game->sub.y - 1800;
  game->sub.ships[0].next_waypoint = 0;
}

void mission_complete(GameState *game)
{
  alert("Congratulations, you have successfully completed this mission.");
  EnableItem(settings_menu,1);
  EnableItem(special_menu,1);
  EnableItem(mission_menu,1);
  EnableItem(mission_menu,15);
  game->sub.mission.accomplished = true;

  switch (game->sub.mission.category) {
  case MISSION_DESTROY:
    mission_progress.destroy_done++;
    break;
  case MISSION_RESCUE:
    mission_progress.rescue_done++;
    break;
  case MISSION_MINE:
    mission_progress.mine_done++;
    break;
  }
}
