/* Temporary submarine-position marker recovered from Macintosh CODE15:0778. */

#include "gato.h"

void plot_sub_on_chart(int x,int y)
{
  Rect marker;
  short horizontal;
  short vertical;
  long radius;

  if (map_mode) {
    SetPort(chart_port);
    horizontal = (short)(x / 909 + 18);
    vertical = (short)(y / 909);
  }
  else {
    SetPort(mini_chart_port);
    horizontal = (short)((x % 50000) / 455);
    vertical = (short)((y % 50000) / 455);
  }

  PenMode(10);
  for (radius = 2; radius < 12; radius += 2) {
    SetRect(&marker,(short)(horizontal - radius),(short)(vertical - radius),
            (short)(horizontal + radius),(short)(vertical + radius));
    FrameOval(&marker);
  }
  for (radius = 10; radius > 0; radius -= 2) {
    SetRect(&marker,(short)(horizontal - radius),(short)(vertical - radius),
            (short)(horizontal + radius),(short)(vertical + radius));
    FrameOval(&marker);
  }
  PenMode(8);
}
