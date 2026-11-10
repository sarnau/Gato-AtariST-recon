#include <assert.h>
#include <stdio.h>

#include "gato.h"

static GrafPtr selected_port;
static short pen_modes[4];
static int pen_mode_count;
static Rect framed[16];
static int frame_count;

void SetPort(GrafPtr port) { selected_port = port; }
void PenMode(short mode) { pen_modes[pen_mode_count++] = mode; }
void SetRect(Rect *rect,short left,short top,short right,short bottom)
{
  rect->left = left;
  rect->top = top;
  rect->right = right;
  rect->bottom = bottom;
}
void FrameOval(const Rect *rect) { framed[frame_count++] = *rect; }

static void reset_records(void)
{
  selected_port = 0;
  pen_mode_count = 0;
  frame_count = 0;
}

int main(void)
{
  reset_records();
  map_mode = true;
  plot_sub_on_chart(9090,1818);
  assert(selected_port == chart_port);
  assert(pen_mode_count == 2 && pen_modes[0] == 10 && pen_modes[1] == 8);
  assert(frame_count == 10);
  assert(framed[0].left == 26 && framed[0].top == 0);
  assert(framed[0].right == 30 && framed[0].bottom == 4);
  assert(framed[4].left == 18 && framed[4].top == -8);
  assert(framed[4].right == 38 && framed[4].bottom == 12);
  assert(framed[5].left == 18 && framed[5].top == -8);
  assert(framed[9].left == 26 && framed[9].top == 0);

  reset_records();
  map_mode = false;
  plot_sub_on_chart(50910,100455);
  assert(selected_port == mini_chart_port);
  assert(framed[0].left == 0 && framed[0].top == -1);
  assert(framed[0].right == 4 && framed[0].bottom == 3);

  puts("Mac chart-marker tests passed");
  return 0;
}
