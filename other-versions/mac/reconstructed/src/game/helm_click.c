/* Rudder and dive-plane clicks recovered from Macintosh CODE13:0960. */

#include "gato.h"

void click_rudder_planes(Sub *sub,Point *point)
{
  if (game_status.damaged_systems[SYS_DIVE_PLANES] == SYSTEM_INTACT) {
    if (PtInRgn(*point,dive_up_region) && sub->depth.value > 0) {
      sub->helm.dive_planes = PLANES_UP;
      draw_helm_buttons(&sub->helm);
    }
    if (PtInRgn(*point,dive_down_region) && !game_status.aground) {
      sub->helm.dive_planes = PLANES_DOWN;
      draw_helm_buttons(&sub->helm);
      if (sub->depth.value < 1000)
        play_sound(snd_dive_warning,true);
    }
  }

  if (game_status.damaged_systems[SYS_RUDDER] == SYSTEM_INTACT) {
    if (PtInRgn(*point,rudder_left_region)) {
      sub->helm.rudder = RUDDER_LEFT;
      draw_helm_buttons(&sub->helm);
    }
    if (PtInRgn(*point,rudder_right_region)) {
      sub->helm.rudder = RUDDER_RIGHT;
      draw_helm_buttons(&sub->helm);
    }
  }

  if (PtInRect(*point,&sub->helm.centered_lamp)) {
    if (game_status.damaged_systems[SYS_RUDDER] == SYSTEM_INTACT)
      sub->helm.rudder = RUDDER_CENTRE;
    if (game_status.damaged_systems[SYS_DIVE_PLANES] == SYSTEM_INTACT)
      sub->helm.dive_planes = PLANES_CENTRE;
    draw_helm_buttons(&sub->helm);
  }
}
