/* Mission clock, rescue, completion, and loss handling from CODE1:27B4. */

#include "gato.h"

void mission_tick(GameState *game)
{
  long previous_tick;
  long now;
  long old_clock;
  long deadline;
  long quadrant;
  Point position;
  bool reload;

  last_tick = TickCount();
  previous_tick = last_tick;

  for (;;) {
    while (game_status.sub_afloat != SUB_AFLOAT) {
      if (game_status.sub_afloat == SUB_LOST) {
        show_sub_lost(game);
        UnloadSeg(show_sub_lost);
        reload = confirm_new_game(game);
        UnloadSeg((ProcPtr)confirm_new_game);
        if (!reload) {
          quit_dialog();
        }
        else {
          game_status.sub_afloat = SUB_AFLOAT;
          redraw_all(game);
          UnloadSeg(redraw_all);
          sub_condition.hull_damage = 0;
          loadout_dialog(game);
          UnloadSeg((ProcPtr)loadout_dialog);
          draw_torpedo_count(&game->sub.tube_panel);
          draw_mines_left(&game->sub);
        }
      }
    }

    now = TickCount();
    mission_delta_ticks = now - previous_tick;
    if (mission_delta_ticks > 20)
      mission_delta_ticks = (long)game_status.time_scale * 20;
    else
      mission_delta_ticks *= game_status.time_scale;
    previous_tick = now;

    game_status.alarm_cooldown -= mission_delta_ticks;
    game_status.detection -= mission_delta_ticks;
    game_status.attack_cooldown -= mission_delta_ticks;

    if ((sbyte)game->sub.mission.hours > 14 &&
        !game->sub.mission.accomplished && !game_status.suspended) {
      old_clock = mission_progress.mission_clock;
      mission_progress.mission_clock += mission_delta_ticks;
      deadline = (sbyte)game->sub.mission.hours * 3600L;
      if (old_clock <= deadline && deadline < mission_progress.mission_clock) {
        alert("Your time to complete this mission has expired.  If you wish, radio for a new mission.");
        DisableItem(reports_menu,4);
      }
    }

    quadrant = game->sub.x10 / 5000 + 1 +
               (3 - game->sub.y10 / 5000) * 5;
    if (quadrant == (sbyte)game->sub.mission.target_quadrant &&
        game->sub.mission.category == MISSION_RESCUE &&
        game->sub.depth.value < 1500 &&
        mission_progress.task_done == TASK_IN_PROGRESS &&
        ((sbyte)game->sub.mission.hours < 15 ||
         mission_progress.mission_clock <
             (sbyte)game->sub.mission.hours * 3600L)) {
      SetPt(&position,game->sub.x / 909 + 18,game->sub.y / 909);
      if (PtInRgn(position,shoal_region)) {
        mission_progress.task_done = TASK_DONE;
        alert("Rescue successful.  Return to allied area to complete your mission.");
      }
    }

    SystemTask();
    if (mission_progress.task_done != TASK_IN_PROGRESS &&
        !game->sub.mission.accomplished) {
      quadrant = game->sub.x10 / 5000 + 1 +
                 (3 - game->sub.y10 / 5000) * 5;
      if ((quadrant == 1 || quadrant == 2 ||
           quadrant == 6 || quadrant == 7) &&
          (mission_progress.mission_clock <
               (sbyte)game->sub.mission.hours * 3600L ||
           (sbyte)game->sub.mission.hours < 15)) {
        mission_complete(game);
        UnloadSeg(mission_complete);
      }
    }

    handle_event(game);
    game_tick(game);
  }
}
