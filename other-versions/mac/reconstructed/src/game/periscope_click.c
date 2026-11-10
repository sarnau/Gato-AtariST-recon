/* Periscope control clicks recovered from Macintosh CODE13:049C. */

#include "gato.h"

void handle_periscope_control_click(GameState *game,Point *point)
{
  Periscope *periscope;
  Rect view_area;
  long direction;

  periscope = &game->sub.periscope;
  if (PtInRect(*point,&periscope->button) &&
      game_status.damaged_systems[SYS_PERISCOPE] == SYSTEM_INTACT) {
    periscope->up = periscope->up == PERISCOPE_DOWN ?
                    PERISCOPE_UP : PERISCOPE_DOWN;
    draw_periscope_lamp(periscope);
    draw_view_background(game);
    return;
  }

  for (direction = 0; direction < 4; direction++) {
    if (PtInRgn(*point,periscope_direction_regions[direction]) &&
        periscope->direction != (PeriscopeDirection)direction) {
      periscope->direction = (PeriscopeDirection)direction;
      draw_periscope_direction_indicator(periscope);
      if (periscope_mode)
        draw_view_background(game);
      if (!periscope_mode && !map_mode) {
        SetPort(view_port);
        SetRect(&view_area,0,0,510,69);
        FillRect(&view_area,white_pattern);
      }
    }
  }
}
