/* Oxygen indicator recovered from Macintosh CODE1:1064 and CODE1:10D6. */

#include "gato.h"

void draw_oxygen_gauge(OxygenGauge *oxygen)
{
  Rect bar_area;

  if (oxygen->shown_value / 2857 == oxygen->value / 2857)
    return;

  SetRect(&bar_area,486,15,494,61);
  SetPort(gauge_port);
  EraseRect(&bar_area);
  draw_oxygen_bar(oxygen);
  oxygen->shown_value = oxygen->value;
}

void draw_oxygen_bar(OxygenGauge *oxygen)
{
  long y;
  Rect marker_rect;
  PicHandle marker;

  SetPort(gauge_port);
  y = (100000 - oxygen->value) / 2857 + 21;
  SetRect(&marker_rect,489,(short)(y - 5),495,(short)(y + 6));
  marker = GetPicture(PICTURE_OXYGEN_MARKER);
  DrawPicture(marker,&marker_rect);
  if (oxygen->value <= 10000)
    FillOval(&oxygen->lamp_rect,black_pattern);
  else
    FillOval(&oxygen->lamp_rect,white_pattern);
}
