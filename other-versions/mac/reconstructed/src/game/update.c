/* Main submarine simulation step recovered from Macintosh CODE1:0890. */

#include "gato.h"

void sub_update(GameState *game)
{
  Sub *sub;
  long now;
  long i;
  Rect mine_box;
  Point sub_position;

  sub = &game->sub;
  now = TickCount();
  radar_delta_ticks = now - last_tick;
  delta_ticks = radar_delta_ticks;
  if (radar_delta_ticks > 20)
    radar_delta_ticks = 20;
  if (delta_ticks > 20)
    delta_ticks = (long)game_status.time_scale * 20;
  else
    delta_ticks *= game_status.time_scale;
  last_tick = now;

  sub_speed(sub);
  sub_move_position(game);
  sub_turn(sub);
  sub_depth(sub);
  sub_oxygen(sub);
  sub_power(sub);
  radar_update(game);
  torpedo_update(&sub->tube_panel);
  mines_update(sub,&sub->mission);
  update_gauges(sub);

  if (sub->depth.value >= 3000)
    return;

  for (i = 1; i <= sub_condition.mine_slots_used; ++i) {
    if (sub->laid_mines[i].timer <= 0) {
      SetRect(&mine_box,
              (short)(sub->laid_mines[i].x10 - 91),
              (short)(sub->laid_mines[i].y10 - 91),
              (short)(sub->laid_mines[i].x10 + 91),
              (short)(sub->laid_mines[i].y10 + 91));
      SetPt(&sub_position,sub->x10,sub->y10);
      if (PtInRect(sub_position,&mine_box)) {
        remove_mine(sub,(short)i);
        alert("Oh, so that's where you left that mine!");
        game_status.sub_afloat = SUB_LOST;
      }
    }
  }
}
