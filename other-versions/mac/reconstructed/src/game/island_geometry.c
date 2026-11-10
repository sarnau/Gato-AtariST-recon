/* Island chart geometry recovered from Macintosh CODE3. */

#include "gato.h"

void init_island_geometry(void)
{
  short quadrant;
  short index;

  SetRect(&chart_picture_rects[0],98,181,114,202);
  SetRect(&chart_picture_rects[1],201,179,218,199);
  SetRect(&chart_picture_rects[2],255,193,278,210);
  SetRect(&chart_picture_rects[3],47,137,63,155);
  SetRect(&chart_picture_rects[4],189,125,206,143);
  SetRect(&chart_picture_rects[5],251,130,269,151);
  SetRect(&chart_picture_rects[6],32,81,51,100);
  SetRect(&chart_picture_rects[7],155,81,172,100);
  SetRect(&chart_picture_rects[8],204,73,220,92);
  SetRect(&chart_picture_rects[9],42,11,62,31);
  SetRect(&chart_picture_rects[10],147,26,166,45);
  SetRect(&chart_picture_rects[11],191,12,205,35);

  chart_picture_ids[0] = 2;
  chart_picture_ids[1] = 4;
  chart_picture_ids[2] = 5;
  chart_picture_ids[3] = 6;
  chart_picture_ids[4] = 9;
  chart_picture_ids[5] = 10;
  chart_picture_ids[6] = 11;
  chart_picture_ids[7] = 13;
  chart_picture_ids[8] = 14;
  chart_picture_ids[9] = 16;
  chart_picture_ids[10] = 18;
  chart_picture_ids[11] = 19;

  for (quadrant = 1; quadrant <= 20; ++quadrant) {
    chart_quadrant_available[quadrant] = false;
  }
  for (index = 0; index < 12; ++index) {
    chart_quadrant_available[chart_picture_ids[index]] = true;
    chart_proximity_rects[index] = chart_picture_rects[index];
    chart_proximity_rects[index].left -= 38;
    chart_proximity_rects[index].top -= 38;
    chart_proximity_rects[index].right += 38;
    chart_proximity_rects[index].bottom += 38;
  }
}
