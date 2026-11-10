/* Control-panel rendering recovered from Macintosh CODE1. */

#include "gato.h"

void invert_gauge_panel(void)
{
  Rect bounds;

  SetRect(&bounds,0,0,512,200);
  SetPort(gauge_port);
  InvertRect(&bounds);
}

void draw_round_gauge(Dial *dial)
{
  long degrees;

  degrees = 360 * dial->needle_value / dial->max + 270;
  SetPort(gauge_port);
  draw_needle(dial->x,dial->y,dial->needle_length,degrees);
}

void draw_torpedo_count(TubePanel *tube_panel)
{
  char text[6];

  SetPort(gauge_port);
  EraseRect(&tube_panel->torpedo_count_rect);
  MoveTo(tube_panel->torpedo_text_x,tube_panel->torpedo_text_y);
  integer_to_string(tube_panel->torpedoes,text);
  TextSize(12);
  draw_string(text);
  TextSize(9);
}

void draw_tube_panel(TubePanel *tube_panel)
{
  long tube;
  char text[6];

  SetPort(gauge_port);
  for (tube = 1; tube < 11; ++tube) {
    if (tube_panel->tubes[tube].run_time > 0) {
      FillRect(&tube_panel->tubes[tube].rect,black_pattern);
    }
    else {
      MoveTo(tube_panel->tubes[tube].text_x,
             tube_panel->tubes[tube].text_y);
      if (tube_panel->tubes[tube].load == LOAD_TORPEDO) {
        integer_to_string(tube,text);
        draw_string(text);
      }
      else {
        if (tube == 10)
          MoveTo(tube_panel->tubes[tube].text_x,
                 tube_panel->tubes[tube].text_y + 4);
        DrawChar('M');
      }
    }
  }
  if (tube_panel->stern_open != DOORS_CLOSED)
    FillOval(&tube_panel->stern_door_lamp,black_pattern);
  if (tube_panel->bow_open != DOORS_CLOSED)
    FillOval(&tube_panel->bow_door_lamp,black_pattern);
  draw_torpedo_count(tube_panel);
}

void draw_throttle_knob(Throttle *throttle)
{
  Rect destination;
  long top;

  top = (4 - throttle->setting) * 9 + 22;
  SetRect(&destination,352,top,369,top + 7);
  DrawPicture(GetPicture(PICTURE_THROTTLE_HANDLE),&destination);
}

void draw_control_panel(Sub *sub)
{
  SetPort(gauge_port);
  draw_helm_buttons(&sub->helm);
  if (game_status.damaged_systems[SYS_DEPTH_GAUGE] == SYSTEM_INTACT)
    draw_round_gauge(&sub->depth);
  if (game_status.damaged_systems[SYS_SPEED_GAUGE] == SYSTEM_INTACT)
    draw_round_gauge(&sub->speed);
  if (game_status.damaged_systems[SYS_HEADING_GAUGE] == SYSTEM_INTACT)
    draw_round_gauge(&sub->heading);
  draw_level_readout(&sub->battery);
  draw_level_readout(&sub->fuel);
  draw_power_buttons(&sub->power);
  draw_throttle_knob(&sub->throttle);
  sub->power_flash.count = 0;
  flash_button(&sub->power_flash);
  sub->damage_flash.count = 0;
  flash_button(&sub->damage_flash);
  draw_periscope_lamp(&sub->periscope);
  draw_periscope_direction_indicator(&sub->periscope);
  draw_tube_panel(&sub->tube_panel);
  draw_oxygen_bar(&sub->oxygen);
}
