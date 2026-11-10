/* Five-zone control-panel dispatch recovered from Macintosh CODE13:0124. */

#include "gato.h"

void click_control_panel(GameState *game,Point *point)
{
  PanelClickZone zone;
  long index;

  GlobalToLocal(point);
  zone = (PanelClickZone)-1;
  for (index = 0; index < PANEL_CLICK_ZONE_COUNT; index++) {
    if (PtInRect(*point,&panel_zones[index]))
      zone = (PanelClickZone)index;
  }

  switch (zone) {
  case PANEL_ZONE_TORPEDO:
    handle_torpedo_panel_click(&game->sub,point);
    break;
  case PANEL_ZONE_THROTTLE:
    set_throttle_from_click(&game->sub.throttle,point);
    break;
  case PANEL_ZONE_HELM:
    click_rudder_planes(&game->sub,point);
    break;
  case PANEL_ZONE_PERISCOPE:
    handle_periscope_control_click(game,point);
    break;
  case PANEL_ZONE_POWER:
    click_power_buttons(&game->sub,point);
    break;
  default:
    break;
  }
}
