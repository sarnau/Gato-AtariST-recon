/* Small QuickDraw primitives recovered from Macintosh CODE1. */

#include "gato.h"

void clear_screen(void)
{
  Rect screen;

  SetRect(&screen,0,0,512,342);
  EraseRect(&screen);
}

void draw_needle(short x,short y,short length,short degrees)
{
  short end_x;
  short end_y;

  MoveTo(x,y);
  end_x = (short)(x + (long)isin((short)(degrees + 90)) * length / 10000);
  end_y = (short)(y + (long)isin(degrees) * length / 10000);
  LineTo(end_x,end_y);
}

void draw_dot(short h,short v)
{
  MoveTo(h,v);
  LineTo(h,v);
}

void draw_string(char *text)
{
  while (*text != 0) {
    DrawChar((unsigned char)*text);
    ++text;
  }
}

void draw_crosshair(void)
{
  MoveTo(214,61);
  LineTo(245,61);
  MoveTo(259,61);
  LineTo(290,61);
  MoveTo(252,53);
  LineTo(252,38);
  MoveTo(246,46);
  LineTo(258,46);
  MoveTo(234,56);
  LineTo(234,66);
  MoveTo(269,66);
  LineTo(269,56);
  MoveTo(224,58);
  LineTo(224,64);
  MoveTo(279,58);
  LineTo(279,64);
}
