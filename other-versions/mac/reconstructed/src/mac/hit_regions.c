/* Macintosh CODE3:066C control, clipping, land, and shoal regions. */

#include "gato.h"


void init_hit_regions(void)
{
  RgnHandle upper_oval;
  RgnHandle middle_rect;
  RgnHandle upper_and_middle;
  RgnHandle lower_oval;
  Rect area;
  short index;

  upper_oval = NewRgn();
  OpenRgn();
  SetRect(&area,18,0,126,110);
  FrameOval(&area);
  CloseRgn(upper_oval);

  middle_rect = NewRgn();
  OpenRgn();
  SetRect(&area,72,0,436,110);
  FrameRect(&area);
  CloseRgn(middle_rect);
  upper_and_middle = NewRgn();
  UnionRgn(upper_oval,middle_rect,upper_and_middle);

  lower_oval = NewRgn();
  OpenRgn();
  SetRect(&area,382,0,490,110);
  FrameOval(&area);
  CloseRgn(lower_oval);
  periscope_clip_region = NewRgn();
  UnionRgn(upper_and_middle,lower_oval,periscope_clip_region);

  periscope_direction_regions[LOOK_ASTERN] = NewRgn();
  OpenRgn();
  MoveTo(441,42); LineTo(454,31); LineTo(466,42); LineTo(441,42);
  CloseRgn(periscope_direction_regions[LOOK_ASTERN]);
  periscope_direction_regions[LOOK_AHEAD] = NewRgn();
  OpenRgn();
  MoveTo(441,17); LineTo(454,30); LineTo(466,17); LineTo(441,17);
  CloseRgn(periscope_direction_regions[LOOK_AHEAD]);
  periscope_direction_regions[LOOK_PORT] = NewRgn();
  OpenRgn();
  MoveTo(441,42); LineTo(454,30); LineTo(441,17); LineTo(441,42);
  CloseRgn(periscope_direction_regions[LOOK_PORT]);
  periscope_direction_regions[LOOK_STARBOARD] = NewRgn();
  OpenRgn();
  MoveTo(466,42); LineTo(455,30); LineTo(466,17); LineTo(466,42);
  CloseRgn(periscope_direction_regions[LOOK_STARBOARD]);

  dive_up_region = NewRgn();
  OpenRgn();
  MoveTo(411,39); LineTo(411,29); LineTo(416,29); LineTo(404,17);
  LineTo(392,29); LineTo(398,29); LineTo(398,39); LineTo(411,39);
  CloseRgn(dive_up_region);
  dive_down_region = NewRgn();
  OpenRgn();
  MoveTo(411,58); LineTo(411,68); LineTo(416,68); LineTo(404,80);
  LineTo(392,68); LineTo(398,68); LineTo(398,58); LineTo(411,58);
  CloseRgn(dive_down_region);
  rudder_left_region = NewRgn();
  OpenRgn();
  MoveTo(395,42); LineTo(385,42); LineTo(385,36); LineTo(372,48);
  LineTo(385,60); LineTo(385,55); LineTo(395,55); LineTo(395,42);
  CloseRgn(rudder_left_region);
  rudder_right_region = NewRgn();
  OpenRgn();
  MoveTo(414,42); LineTo(424,42); LineTo(424,37); LineTo(436,48);
  LineTo(424,60); LineTo(424,55); LineTo(414,55); LineTo(414,42);
  CloseRgn(rudder_right_region);

  SetRect(&panel_zones[PANEL_ZONE_TORPEDO],236,42,330,84);
  SetRect(&panel_zones[PANEL_ZONE_THROTTLE],340,21,370,74);
  SetRect(&panel_zones[PANEL_ZONE_HELM],373,17,435,79);
  SetRect(&panel_zones[PANEL_ZONE_PERISCOPE],441,17,483,42);
  SetRect(&panel_zones[PANEL_ZONE_POWER],442,47,483,81);

  shoal_region = NewRgn();
  OpenRgn();
  for (index = 0; index < 12; ++index) {
    area = chart_picture_rects[index];
    InsetRect(&area,(area.left - area.right) / 6,
                    (area.top - area.bottom) / 6);
    FrameOval(&area);
  }
  CloseRgn(shoal_region);

  land_region = NewRgn();
  OpenRgn();
  for (index = 0; index < 12; ++index) {
    area = chart_picture_rects[index];
    InsetRect(&area,(area.left - area.right) / 3,
                    (area.top - area.bottom) / 3);
    FrameOval(&area);
  }
  CloseRgn(land_region);

  island_core_region = NewRgn();
  OpenRgn();
  for (index = 0; index < 12; ++index) {
    area = chart_picture_rects[index];
    InsetRect(&area,2,2);
    FrameOval(&area);
  }
  CloseRgn(island_core_region);

  DisposRgn(upper_oval);
  DisposRgn(middle_rect);
  DisposRgn(lower_oval);
  DisposRgn(upper_and_middle);
}
