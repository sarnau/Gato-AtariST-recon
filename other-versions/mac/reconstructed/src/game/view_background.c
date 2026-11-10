/* Periscope-view background recovered from Macintosh CODE1. */

#include "gato.h"

void draw_water_region(void)
{
  Rect water;

  SetPort(view_window);
  SetRect(&water,0,game_status.horizon_y,510,110);
  FillRect(&water,gray_pattern);
}

void draw_view_background(GameState *game)
{
  Rect area;

  SetPort(view_window);
  if (game->sub.periscope.up != PERISCOPE_DOWN &&
      game_status.damaged_systems[SYS_PERISCOPE] == SYSTEM_INTACT) {
    SetRect(&area,0,0,508,game_status.horizon_y);
    if (game_status.daytime)
      FillRect(&area,white_pattern);
    else
      FillRect(&area,black_pattern);
    draw_water_region();
    draw_crosshair();
  }
  else {
    SetRect(&area,0,0,508,110);
    FillRect(&area,gray_pattern);
  }
}
