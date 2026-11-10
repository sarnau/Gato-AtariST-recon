/* Window click dispatch recovered from Macintosh CODE13:0000. */

#include "gato.h"

void handle_content_click(WindowPtr window,GameState *game,EventRecord *event)
{
  if (window == gauge_text_port) {
    sonar_report(game);
    UnloadSeg(sonar_report);
  }
  if (window == mini_chart_port) {
    map_mode = true;
    periscope_mode = false;
    SelectWindow(chart_port);
    SelectWindow(panel_port);
  }
  if (window == damage_port) {
    xo_report(game);
    UnloadSeg(xo_report);
  }
  if (window == periscope_port && game->sub.depth.value < 1500) {
    map_mode = false;
    periscope_mode = false;
    SelectWindow(view_port);
  }
  if (window == view_port) {
    SelectWindow(periscope_port);
    periscope_mode = true;
  }
  if (window == chart_port) {
    map_mode = false;
    periscope_mode = true;
    SelectWindow(mini_chart_port);
    SelectWindow(damage_port);
    SelectWindow(periscope_port);
  }
  if (window == panel_port)
    handle_mine_panel_click(&game->sub,&event->where);
  if (window == gauge_port)
    click_control_panel(game,&event->where);
}
