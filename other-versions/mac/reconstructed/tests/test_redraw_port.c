#include <assert.h>
#include <stdio.h>

#include "gato.h"

static short port_tokens[10];
static GrafPtr selected_port;
static short last_picture_id;
static short picture_ids[16];
static Rect picture_rects[16];
static int picture_count;
static int radar_count;
static long quadrant;
static int quadrant_count;
static DamageSystem damage_systems[DAMAGE_SYSTEM_COUNT];
static int damage_count;
static Rect clip_rect;
static int clip_count;
static int set_clip_count;
static int view_count;
static int controls_count;
static int patrol_count;
static int mine_panel_count;
static Rect fill_rects[8];
static const byte *fill_patterns[8];
static int fill_count;
static Picture picture;
static PicPtr picture_pointer = &picture;

static void reset_records(void)
{
  picture_count = 0;
  radar_count = 0;
  quadrant_count = 0;
  damage_count = 0;
  clip_count = 0;
  set_clip_count = 0;
  view_count = 0;
  controls_count = 0;
  patrol_count = 0;
  mine_panel_count = 0;
  fill_count = 0;
}

void SetPort(GrafPtr port) { selected_port = port; }

void SetRect(Rect *rect,short left,short top,short right,short bottom)
{
  rect->left = left;
  rect->top = top;
  rect->right = right;
  rect->bottom = bottom;
}

PicHandle GetPicture(short resource_id)
{
  last_picture_id = resource_id;
  return &picture_pointer;
}

void DrawPicture(PicHandle handle,const Rect *destination)
{
  assert(handle == &picture_pointer);
  picture_ids[picture_count] = last_picture_id;
  picture_rects[picture_count] = *destination;
  picture_count++;
}

void radar_draw_scope(GameState *game)
{
  assert(game != 0);
  radar_count++;
}

void draw_quadrant_chart(int value)
{
  quadrant = value;
  quadrant_count++;
}

void draw_damage_panel(Sub *sub,DamageSystem system)
{
  assert(sub != 0);
  damage_systems[damage_count++] = system;
}

void ClipRect(const Rect *rect)
{
  clip_rect = *rect;
  clip_count++;
}

void SetClip(RgnHandle region)
{
  assert(region == periscope_clip_region);
  set_clip_count++;
}

void draw_view_background(GameState *game)
{
  assert(game != 0);
  view_count++;
}

void draw_control_panel(Sub *sub)
{
  assert(sub != 0);
  controls_count++;
}

void draw_patrol_chart(void) { patrol_count++; }

void draw_mine_control_panel(Sub *sub)
{
  assert(sub != 0);
  mine_panel_count++;
}

void FillRect(const Rect *rect,const Pattern pattern)
{
  fill_rects[fill_count] = *rect;
  fill_patterns[fill_count] = pattern;
  fill_count++;
}

static void check_picture(int index,short id,short left,short top,
                          short right,short bottom)
{
  assert(picture_ids[index] == id);
  assert(picture_rects[index].left == left);
  assert(picture_rects[index].top == top);
  assert(picture_rects[index].right == right);
  assert(picture_rects[index].bottom == bottom);
}

int main(void)
{
  GameState game = { 0 };
  int index;

  gauge_text_port = (GrafPtr)&port_tokens[0];
  mini_chart_port = (GrafPtr)&port_tokens[1];
  damage_port = (GrafPtr)&port_tokens[2];
  periscope_port = (GrafPtr)&port_tokens[3];
  gauge_port = (GrafPtr)&port_tokens[4];
  chart_port = (GrafPtr)&port_tokens[5];
  panel_port = (GrafPtr)&port_tokens[6];
  view_port = (GrafPtr)&port_tokens[7];
  periscope_clip_region = (RgnHandle)&port_tokens[8];

  reset_records();
  redraw_port(gauge_text_port,&game);
  assert(selected_port == gauge_text_port);
  assert(picture_count == 1 && radar_count == 1);
  check_picture(0,1,0,0,109,196);

  reset_records();
  game.sub.x10 = 6000;
  game.sub.y10 = 6000;
  redraw_port(mini_chart_port,&game);
  assert(quadrant_count == 1 && quadrant == 12);

  reset_records();
  redraw_port(damage_port,&game);
  check_picture(0,3,0,0,109,201);
  assert(damage_count == DAMAGE_SYSTEM_COUNT);
  for (index = 0; index < DAMAGE_SYSTEM_COUNT; index++) {
    assert(damage_systems[index] == index);
  }

  reset_records();
  redraw_port(periscope_port,&game);
  assert(clip_count == 1);
  assert(clip_rect.left == 0 && clip_rect.top == 0);
  assert(clip_rect.right == 110 && clip_rect.bottom == 508);
  check_picture(0,4,0,0,110,71);
  check_picture(1,5,437,0,508,71);
  assert(set_clip_count == 1 && view_count == 1);

  reset_records();
  game_status.damaged_systems[SYS_SPEED_GAUGE] = SYSTEM_DAMAGED;
  game_status.damaged_systems[SYS_HEADING_GAUGE] = SYSTEM_DAMAGED;
  game_status.damaged_systems[SYS_DEPTH_GAUGE] = SYSTEM_DAMAGED;
  redraw_port(gauge_port,&game);
  assert(controls_count == 1 && picture_count == 5);
  check_picture(0,6,0,0,99,340);
  check_picture(1,7,340,0,508,340);
  check_picture(2,1111,16,84,80,148);
  check_picture(3,1111,16,157,80,221);
  check_picture(4,1111,16,11,80,75);

  reset_records();
  redraw_port(chart_port,&game);
  assert(patrol_count == 1);

  reset_records();
  redraw_port(panel_port,&game);
  check_picture(0,32,0,0,110,196);
  assert(mine_panel_count == 1);

  reset_records();
  game_status.daytime = 1;
  redraw_port(view_port,&game);
  assert(fill_count == 2);
  assert(fill_patterns[0] == white_pattern);
  assert(fill_rects[0].right == 69 && fill_rects[0].bottom == 510);
  assert(fill_patterns[1] == gray_pattern);
  assert(fill_rects[1].left == 69 && fill_rects[1].right == 510);
  assert(fill_rects[1].bottom == 110);

  reset_records();
  game_status.daytime = 0;
  redraw_port(view_port,&game);
  assert(fill_patterns[0] == black_pattern);

  puts("Mac per-port redraw tests passed");
  return 0;
}
