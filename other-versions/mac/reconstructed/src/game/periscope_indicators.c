/* Periscope panel indicators recovered from Macintosh CODE1. */

#include "gato.h"

void draw_periscope_direction_indicator(Periscope *periscope)
{
  Rect destination;
  PicHandle picture;

  SetPort(gauge_port);
  SetRect(&destination,441,17,466,42);
  picture = GetPicture((short)(periscope->direction + PICTURE_PERISCOPE_FORWARD));
  DrawPicture(picture,&destination);
}

void draw_periscope_lamp(Periscope *periscope)
{
  short picture_id;
  PicHandle picture;

  SetPort(gauge_port);
  picture_id = periscope->up == PERISCOPE_UP ? 94 : 93;
  picture = GetPicture(picture_id);
  DrawPicture(picture,&periscope->button);
}
