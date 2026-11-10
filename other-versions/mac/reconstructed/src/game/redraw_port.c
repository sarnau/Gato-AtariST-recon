/* Per-port redraw recovered from Macintosh CODE10. */

#include "gato.h"

static void draw_picture(short picture_id,short left,short top,
                         short right,short bottom)
{
  Rect destination;

  SetRect(&destination,left,top,right,bottom);
  DrawPicture(GetPicture(picture_id),&destination);
}

void redraw_port(GrafPtr port,GameState *game)
{
  Rect area;
  long system;

  SetPort(port);

  if (port == gauge_text_port) {
    draw_picture(1,0,0,109,196);
    radar_draw_scope(game);
  }
  if (port == mini_chart_port) {
    draw_quadrant_chart(game->sub.x10 / 5000 + 1 +
                        (3 - game->sub.y10 / 5000) * 5);
  }
  if (port == damage_port) {
    draw_picture(3,0,0,109,201);
    for (system = 0; system < DAMAGE_SYSTEM_COUNT; system++) {
      draw_damage_panel(&game->sub,(DamageSystem)system);
    }
  }
  if (port == periscope_port) {
    SetRect(&area,0,0,110,508);
    ClipRect(&area);
    draw_picture(4,0,0,110,71);
    draw_picture(5,437,0,508,71);
    SetClip(periscope_clip_region);
    draw_view_background(game);
  }
  if (port == gauge_port) {
    draw_picture(6,0,0,99,340);
    draw_picture(7,340,0,508,340);
    draw_control_panel(&game->sub);
    if (game_status.damaged_systems[SYS_SPEED_GAUGE] == SYSTEM_DAMAGED) {
      draw_picture(1111,16,84,80,148);
    }
    if (game_status.damaged_systems[SYS_HEADING_GAUGE] == SYSTEM_DAMAGED) {
      draw_picture(1111,16,157,80,221);
    }
    if (game_status.damaged_systems[SYS_DEPTH_GAUGE] == SYSTEM_DAMAGED) {
      draw_picture(1111,16,11,80,75);
    }
  }
  if (port == chart_port) {
    draw_patrol_chart();
  }
  if (port == panel_port) {
    draw_picture(32,0,0,110,196);
    draw_mine_control_panel(&game->sub);
  }
  if (port == view_port) {
    SetRect(&area,0,0,69,510);
    if (game_status.daytime != 0) {
      FillRect(&area,white_pattern);
    }
    else {
      FillRect(&area,black_pattern);
    }
    SetRect(&area,69,0,510,110);
    FillRect(&area,gray_pattern);
  }
}
