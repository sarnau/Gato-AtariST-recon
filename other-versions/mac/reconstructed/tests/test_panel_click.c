#include <assert.h>
#include <stdio.h>

#include "gato.h"

static Rect *hit_zone;
static int local_count;
static PanelClickZone dispatched_zone;

void GlobalToLocal(Point *point)
{
  point->h -= 10;
  point->v -= 20;
  local_count++;
}

Boolean PtInRect(Point point,const Rect *rect)
{ (void)point; return rect == hit_zone ? true : false; }

void handle_torpedo_panel_click(Sub *sub,Point *point)
{ (void)sub; (void)point; dispatched_zone = PANEL_ZONE_TORPEDO; }
void set_throttle_from_click(Throttle *throttle,Point *point)
{ (void)throttle; (void)point; dispatched_zone = PANEL_ZONE_THROTTLE; }
void click_rudder_planes(Sub *sub,Point *point)
{ (void)sub; (void)point; dispatched_zone = PANEL_ZONE_HELM; }
void handle_periscope_control_click(GameState *game,Point *point)
{ (void)game; (void)point; dispatched_zone = PANEL_ZONE_PERISCOPE; }
void click_power_buttons(Sub *sub,Point *point)
{ (void)sub; (void)point; dispatched_zone = PANEL_ZONE_POWER; }

int main(void)
{
  static GameState game;
  Point point;
  int zone;

  for (zone = 0; zone < PANEL_CLICK_ZONE_COUNT; zone++) {
    point.h = 100;
    point.v = 100;
    hit_zone = &panel_zones[zone];
    dispatched_zone = (PanelClickZone)-1;
    click_control_panel(&game,&point);
    assert(dispatched_zone == (PanelClickZone)zone);
    assert(point.h == 90 && point.v == 80);
  }
  assert(local_count == PANEL_CLICK_ZONE_COUNT);

  point.h = 100;
  point.v = 100;
  hit_zone = 0;
  dispatched_zone = (PanelClickZone)-1;
  click_control_panel(&game,&point);
  assert(dispatched_zone == (PanelClickZone)-1);

  puts("Mac panel-zone dispatch tests passed");
  return 0;
}
