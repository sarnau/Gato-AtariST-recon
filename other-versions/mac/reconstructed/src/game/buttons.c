/* Panel button rendering recovered from Macintosh CODE1. */

#include "gato.h"

void draw_helm_buttons(Helm *helm)
{
  SetPort(gauge_port);
  switch (helm->dive_planes) {
  case PLANES_UP:
    FillRgn(dive_up_region,black_pattern);
    FillRgn(dive_down_region,white_pattern);
    break;
  case PLANES_DOWN:
    FillRgn(dive_down_region,black_pattern);
    FillRgn(dive_up_region,white_pattern);
    break;
  case PLANES_CENTRE:
    FillRgn(dive_down_region,white_pattern);
    FillRgn(dive_up_region,white_pattern);
    break;
  }
  switch (helm->rudder) {
  case RUDDER_LEFT:
    FillRgn(rudder_left_region,black_pattern);
    FillRgn(rudder_right_region,white_pattern);
    break;
  case RUDDER_RIGHT:
    FillRgn(rudder_right_region,black_pattern);
    FillRgn(rudder_left_region,white_pattern);
    break;
  case RUDDER_CENTRE:
    FillRgn(rudder_right_region,white_pattern);
    FillRgn(rudder_left_region,white_pattern);
    break;
  }
  if (helm->dive_planes == PLANES_CENTRE &&
      helm->rudder == RUDDER_CENTRE) {
    FillRgn(rudder_left_region,white_pattern);
    FillRgn(rudder_right_region,white_pattern);
    FillRgn(dive_up_region,white_pattern);
    FillRgn(dive_down_region,white_pattern);
    FillOval(&helm->centered_lamp,black_pattern);
  }
  else {
    FillOval(&helm->centered_lamp,white_pattern);
  }
}

void flash_button(Flash *flash)
{
  SetPort(gauge_port);
  if (flash->kind == FLASH_ON) {
    if (flash->count == false) {
      InvertRect(&flash->rect);
      flash->count = true;
    }
  }
  else if (flash->kind == FLASH_OFF && flash->count != false) {
    InvertRect(&flash->rect);
    flash->count = false;
  }
}

void draw_power_buttons(PowerPanel *power)
{
  short i;

  SetPort(gauge_port);
  for (i = 0; i < 3; ++i)
    FillOval(&power->buttons[i],white_pattern);
  FillOval(&power->buttons[power->mode],black_pattern);
}
