/* Submarine-loss transition recovered from Macintosh CODE14:0000. */

#include "gato.h"

static void draw_loss_picture(short picture_id,short left,short top,
                              short right,short bottom)
{
  Rect destination;

  SetRect(&destination,left,top,right,bottom);
  DrawPicture(GetPicture(picture_id),&destination);
}

static void sound_pulse(void)
{
  play_sound(snd_sub_lost,true);
  delay_ticks(300);
  play_sound(snd_sub_lost,true);
}

void show_sub_lost(GameState *game)
{
  long x;

  if (map_mode == true) {
    map_mode = false;
    periscope_mode = true;
    SelectWindow(periscope_port);
    SelectWindow(mini_chart_port);
    SelectWindow(damage_port);
    redraw_port(periscope_port,game);
    redraw_port(mini_chart_port,game);
    redraw_port(damage_port,game);
    UnloadSeg(redraw_port);
  }
  if (periscope_mode == false) {
    map_mode = false;
    periscope_mode = true;
    SelectWindow(periscope_port);
    redraw_port(periscope_port,game);
    UnloadSeg(redraw_port);
  }

  play_sound(snd_sub_lost,true);
  SetPort(periscope_port);
  draw_loss_picture(PICTURE_CRACKED_PERISCOPE,1,1,510,109);

  SetPort(gauge_port);
  if (game_status.damaged_systems[SYS_SPEED_GAUGE] == SYSTEM_INTACT) {
    play_sound(snd_sub_lost,true);
    draw_loss_picture(PICTURE_CRACKED_GAUGE,16,84,80,148);
  }
  if (game_status.damaged_systems[SYS_HEADING_GAUGE] == SYSTEM_INTACT) {
    play_sound(snd_sub_lost,true);
    draw_loss_picture(PICTURE_CRACKED_GAUGE,16,157,80,221);
  }
  if (game_status.damaged_systems[SYS_DEPTH_GAUGE] == SYSTEM_INTACT) {
    play_sound(snd_sub_lost,true);
    draw_loss_picture(PICTURE_CRACKED_GAUGE,16,11,80,75);
  }

  PenMode(8);
  PenPat(gray_pattern);
  for (x = 98; x >= 0; --x) {
    if (x % 10 == 0)
      sound_pulse();
    MoveTo(0,x);
    LineTo(511,x);
  }
  PenMode(10);
  PenPat(black_pattern);

  SetPort(periscope_port);
  PenMode(8);
  PenPat(gray_pattern);
  ClipRect(&periscope_bounds);
  for (x = 111; x >= 0; --x) {
    if (x % 10 == 0)
      sound_pulse();
    MoveTo(0,x);
    LineTo(511,x);
  }
  PenMode(10);
  PenPat(black_pattern);

  SetPort(gauge_text_port);
  PenMode(8);
  PenPat(gray_pattern);
  SetPort(mini_chart_port);
  PenMode(8);
  PenPat(gray_pattern);
  SetPort(damage_port);
  PenMode(8);
  PenPat(gray_pattern);

  for (x = 108; x >= 0; --x) {
    SetPort(gauge_text_port);
    MoveTo(0,x);
    LineTo(195,x);
    SetPort(mini_chart_port);
    MoveTo(0,x);
    LineTo(108,x);
    SetPort(damage_port);
    MoveTo(0,x);
    LineTo(200,x);
    if (x % 10 == 0)
      sound_pulse();
  }

  SetPort(gauge_text_port);
  PenMode(10);
  PenPat(black_pattern);
  SetPort(mini_chart_port);
  PenMode(10);
  PenPat(black_pattern);
  SetPort(damage_port);
  PenMode(10);
  PenPat(black_pattern);
}
