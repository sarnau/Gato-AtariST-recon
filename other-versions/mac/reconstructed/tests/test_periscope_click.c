#include <assert.h>
#include <stdio.h>

#include "gato.h"

static RgnHandle hit_region;
static bool hit_button;
static int lamp_count;
static int indicator_count;
static int background_count;
static GrafPtr selected_port;
static Rect filled_rect;
static const byte *fill_pattern;
static int fill_count;

Boolean PtInRect(Point point,const Rect *rect)
{ (void)point; (void)rect; return hit_button; }

Boolean PtInRgn(Point point,RgnHandle region)
{ (void)point; return region == hit_region ? true : false; }

void draw_periscope_lamp(Periscope *periscope)
{ (void)periscope; lamp_count++; }
void draw_periscope_direction_indicator(Periscope *periscope)
{ (void)periscope; indicator_count++; }
void draw_view_background(GameState *game)
{ (void)game; background_count++; }
void SetPort(GrafPtr port) { selected_port = port; }
void SetRect(Rect *rect,short left,short top,short right,short bottom)
{
  rect->left = left;
  rect->top = top;
  rect->right = right;
  rect->bottom = bottom;
}
void FillRect(const Rect *rect,const Pattern pattern)
{
  filled_rect = *rect;
  fill_pattern = pattern;
  fill_count++;
}

static void reset_records(void)
{
  hit_region = 0;
  hit_button = false;
  lamp_count = 0;
  indicator_count = 0;
  background_count = 0;
  selected_port = 0;
  fill_count = 0;
}

int main(void)
{
  static GameState game;
  static short region_tokens[4];
  Point point;
  int index;

  for (index = 0; index < 4; index++)
    periscope_direction_regions[index] = (RgnHandle)&region_tokens[index];
  point.v = 10;
  point.h = 10;
  game_status.damaged_systems[SYS_PERISCOPE] = SYSTEM_INTACT;

  reset_records();
  hit_button = true;
  game.sub.periscope.up = PERISCOPE_DOWN;
  handle_periscope_control_click(&game,&point);
  assert(game.sub.periscope.up == PERISCOPE_UP);
  assert(lamp_count == 1 && background_count == 1);
  assert(indicator_count == 0);

  reset_records();
  periscope_mode = true;
  map_mode = false;
  game.sub.periscope.direction = LOOK_AHEAD;
  hit_region = periscope_direction_regions[LOOK_ASTERN];
  handle_periscope_control_click(&game,&point);
  assert(game.sub.periscope.direction == LOOK_ASTERN);
  assert(indicator_count == 1 && background_count == 1 && fill_count == 0);

  reset_records();
  periscope_mode = false;
  map_mode = false;
  hit_region = periscope_direction_regions[LOOK_PORT];
  handle_periscope_control_click(&game,&point);
  assert(game.sub.periscope.direction == LOOK_PORT);
  assert(indicator_count == 1 && background_count == 0 && fill_count == 1);
  assert(selected_port == view_port && fill_pattern == white_pattern);
  assert(filled_rect.left == 0 && filled_rect.top == 0);
  assert(filled_rect.right == 510 && filled_rect.bottom == 69);

  reset_records();
  hit_region = periscope_direction_regions[LOOK_PORT];
  handle_periscope_control_click(&game,&point);
  assert(indicator_count == 0 && fill_count == 0);

  puts("Mac periscope-click tests passed");
  return 0;
}
