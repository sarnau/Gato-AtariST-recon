#include <assert.h>

#include "gato.h"

static GrafPtr selected_ports[4];
static short port_count;
static Rect filled_rects[4];
static const unsigned char *patterns[4];
static short fill_count;
static short crosshair_count;

void SetPort(GrafPtr port) { selected_ports[port_count++] = port; }
void SetRect(Rect *r,short left,short top,short right,short bottom)
{
  r->left = left;
  r->top = top;
  r->right = right;
  r->bottom = bottom;
}
void FillRect(const Rect *r,const Pattern pattern)
{
  filled_rects[fill_count] = *r;
  patterns[fill_count++] = pattern;
}
void draw_crosshair(void) { ++crosshair_count; }

static void reset_calls(void)
{
  port_count = 0;
  fill_count = 0;
  crosshair_count = 0;
}

int main(void)
{
  GameState game = {0};
  char view_storage;

  view_window = (WindowPtr)&view_storage;
  game_status.horizon_y = 37;
  game_status.daytime = true;
  game_status.damaged_systems[SYS_PERISCOPE] = SYSTEM_INTACT;
  game.sub.periscope.up = PERISCOPE_UP;
  draw_view_background(&game);
  assert(port_count == 2);
  assert(selected_ports[0] == view_window && selected_ports[1] == view_window);
  assert(fill_count == 2);
  assert(filled_rects[0].left == 0 && filled_rects[0].top == 0);
  assert(filled_rects[0].right == 508 && filled_rects[0].bottom == 37);
  assert(patterns[0] == white_pattern);
  assert(filled_rects[1].left == 0 && filled_rects[1].top == 37);
  assert(filled_rects[1].right == 510 && filled_rects[1].bottom == 110);
  assert(patterns[1] == gray_pattern);
  assert(crosshair_count == 1);

  reset_calls();
  game_status.daytime = false;
  draw_view_background(&game);
  assert(patterns[0] == black_pattern);

  reset_calls();
  game_status.damaged_systems[SYS_PERISCOPE] = SYSTEM_DAMAGED;
  draw_view_background(&game);
  assert(port_count == 1 && fill_count == 1);
  assert(filled_rects[0].right == 508 && filled_rects[0].bottom == 110);
  assert(patterns[0] == gray_pattern && crosshair_count == 0);
  return 0;
}
