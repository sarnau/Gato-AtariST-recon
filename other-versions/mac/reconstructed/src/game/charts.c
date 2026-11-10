/* Patrol and quadrant charts recovered from Macintosh CODE10. */

#include "gato.h"

void draw_patrol_chart(void)
{
  Rect area;
  long index;
  long line;

  SetRect(&area,0,0,311,221);
  ClipRect(&area);
  clear_screen();
  PenPat(gray_pattern);
  PenMode(8);

  for (line = 55; line < 220; line += 55) {
    MoveTo(0,line);
    Line(292,0);
  }
  for (line = 73; line < 290; line += 55) {
    MoveTo(line,0);
    Line(0,220);
  }

  PenPat(black_pattern);
  SetRect(&area,-1,-1,18,221);
  FillRect(&area,chart_border_pattern);
  FrameRect(&area);
  SetRect(&area,293,-1,311,221);
  FillRect(&area,chart_border_pattern);
  FrameRect(&area);

  for (index = 0; index < 12; index++) {
    DrawPicture(GetPicture(chart_picture_ids[index] + PICTURE_CHART_QUADRANT_BASE),
                &chart_picture_rects[index]);
  }

  PenMode(10);
  SetRect(&area,19,0,292,221);
  ClipRect(&area);
}

void draw_quadrant_chart(int quadrant)
{
  Rect area;
  Rect destination;
  long index;
  long line;

  clear_screen();
  SetRect(&area,0,0,109,109);

  for (line = 22; line < 110; line += 22) {
    MoveTo(0,line);
    Line(3,0);
    MoveTo(106,line);
    Line(3,0);
  }
  for (line = 22; line < 110; line += 22) {
    MoveTo(line,0);
    Line(0,3);
    MoveTo(line,106);
    Line(0,3);
  }

  for (index = 0; index < 12; index++) {
    if (quadrant == chart_picture_ids[index]) {
      destination.left = (chart_picture_rects[index].left - 18) % 55 * 2;
      destination.right = (chart_picture_rects[index].right - 18) % 55 * 2;
      destination.top = chart_picture_rects[index].top % 55 * 2;
      destination.bottom = chart_picture_rects[index].bottom % 55 * 2;
      DrawPicture(GetPicture(quadrant + PICTURE_CHART_QUADRANT_BASE),&destination);
      InsetRect(&destination,
                (chart_picture_rects[index].left -
                 chart_picture_rects[index].right) / 6,
                (chart_picture_rects[index].top -
                 chart_picture_rects[index].bottom) / 6);
      PenPat(gray_pattern);
      FrameOval(&destination);
      PenPat(black_pattern);
    }
  }
}
