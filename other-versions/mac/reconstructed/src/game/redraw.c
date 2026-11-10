/* Whole-screen redraw dispatch recovered from Macintosh CODE10. */

#include "gato.h"

void redraw_all(GameState *game)
{
  GrafPtr saved_port;

  GetPort(&saved_port);
  redraw_port(gauge_text_port,game);

  if (periscope_mode == true) {
    redraw_port(mini_chart_port,game);
    redraw_port(damage_port,game);
    redraw_port(periscope_port,game);
  }
  if (map_mode == true) {
    redraw_port(panel_port,game);
    redraw_port(chart_port,game);
  }
  if (map_mode == false && periscope_mode == false) {
    redraw_port(mini_chart_port,game);
    redraw_port(damage_port,game);
    redraw_port(view_port,game);
  }

  redraw_port(gauge_port,game);
  SetPort(saved_port);
}
