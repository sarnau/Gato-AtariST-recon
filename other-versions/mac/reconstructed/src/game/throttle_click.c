/* Throttle click handling recovered from Macintosh CODE13:0ACE. */

#include "gato.h"

void set_throttle_from_click(Throttle *throttle,Point *point)
{
  Rect old_knob;
  PicHandle background;
  long top;

  throttle->setting = (sbyte)(4 - (point->v - 21) / 9);
  if (throttle->setting == throttle->shown)
    return;

  top = (long)(4 - throttle->shown) * 9 + 22;
  SetRect(&old_knob,352,(short)top,369,(short)(top + 7));
  background = GetPicture(PICTURE_THROTTLE_BACKGROUND);
  DrawPicture(background,&old_knob);
  draw_throttle_knob(throttle);
  throttle->shown = throttle->setting;
}
