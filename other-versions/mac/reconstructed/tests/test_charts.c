#include <assert.h>
#include <stdio.h>

#include "gato.h"

static Point moves[32];
static Point lines[32];
static int move_count;
static int line_count;
static Rect clips[8];
static int clip_count;
static short pen_modes[8];
static int pen_mode_count;
static const byte *pen_patterns[8];
static int pen_pattern_count;
static Rect fills[8];
static const byte *fill_patterns[8];
static int fill_count;
static Rect frames[8];
static int frame_count;
static short picture_ids[16];
static Rect picture_rects[16];
static int picture_count;
static short last_picture_id;
static int clear_count;
static short inset_h;
static short inset_v;
static int inset_count;
static Rect oval;
static int oval_count;
static Picture picture;
static PicPtr picture_pointer = &picture;

static void reset_records(void)
{
  move_count = 0;
  line_count = 0;
  clip_count = 0;
  pen_mode_count = 0;
  pen_pattern_count = 0;
  fill_count = 0;
  frame_count = 0;
  picture_count = 0;
  clear_count = 0;
  inset_count = 0;
  oval_count = 0;
}

void SetRect(Rect *rect,short left,short top,short right,short bottom)
{
  rect->left = left;
  rect->top = top;
  rect->right = right;
  rect->bottom = bottom;
}

void ClipRect(const Rect *rect) { clips[clip_count++] = *rect; }
void clear_screen(void) { clear_count++; }
void PenPat(const Pattern pattern) { pen_patterns[pen_pattern_count++] = pattern; }
void PenMode(short mode) { pen_modes[pen_mode_count++] = mode; }

void MoveTo(short h,short v)
{
  moves[move_count].h = h;
  moves[move_count].v = v;
  move_count++;
}

void Line(short dh,short dv)
{
  lines[line_count].h = dh;
  lines[line_count].v = dv;
  line_count++;
}

void FillRect(const Rect *rect,const Pattern pattern)
{
  fills[fill_count] = *rect;
  fill_patterns[fill_count] = pattern;
  fill_count++;
}

void FrameRect(const Rect *rect) { frames[frame_count++] = *rect; }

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

void InsetRect(Rect *rect,short dh,short dv)
{
  inset_h = dh;
  inset_v = dv;
  inset_count++;
  rect->left += dh;
  rect->right -= dh;
  rect->top += dv;
  rect->bottom -= dv;
}

void FrameOval(const Rect *rect)
{
  oval = *rect;
  oval_count++;
}

int main(void)
{
  int index;

  for (index = 0; index < 12; index++) {
    chart_picture_ids[index] = index + 2;
    SetRect(&chart_picture_rects[index],index,index + 1,index + 2,index + 3);
  }

  reset_records();
  draw_patrol_chart();
  assert(clear_count == 1);
  assert(clip_count == 2);
  assert(clips[0].left == 0 && clips[0].top == 0);
  assert(clips[0].right == 311 && clips[0].bottom == 221);
  assert(clips[1].left == 19 && clips[1].right == 292);
  assert(move_count == 7 && line_count == 7);
  assert(moves[0].h == 0 && moves[0].v == 55);
  assert(lines[0].h == 292 && lines[0].v == 0);
  assert(moves[3].v == 0 && moves[3].h == 73);
  assert(lines[3].h == 0 && lines[3].v == 220);
  assert(fill_count == 2 && frame_count == 2);
  assert(fills[0].left == -1 && fills[0].right == 18);
  assert(fills[1].left == 293 && fills[1].right == 311);
  assert(fill_patterns[0] == chart_border_pattern);
  assert(picture_count == 12);
  for (index = 0; index < 12; index++) {
    assert(picture_ids[index] == index + 402);
    assert(picture_rects[index].left == index);
  }
  assert(pen_modes[0] == 8 && pen_modes[1] == 10);
  assert(pen_patterns[0] == gray_pattern);
  assert(pen_patterns[1] == black_pattern);

  chart_picture_ids[0] = 2;
  SetRect(&chart_picture_rects[0],98,181,114,202);
  reset_records();
  draw_quadrant_chart(2);
  assert(clear_count == 1);
  assert(move_count == 16 && line_count == 16);
  assert(moves[0].h == 0 && moves[0].v == 22);
  assert(lines[0].h == 3 && lines[0].v == 0);
  assert(moves[1].h == 106 && moves[1].v == 22);
  assert(moves[8].h == 22 && moves[8].v == 0);
  assert(lines[8].h == 0 && lines[8].v == 3);
  assert(picture_count == 1 && picture_ids[0] == 402);
  assert(picture_rects[0].left == 50 && picture_rects[0].top == 32);
  assert(picture_rects[0].right == 82 && picture_rects[0].bottom == 74);
  assert(inset_count == 1 && inset_h == -2 && inset_v == -3);
  assert(oval_count == 1);
  assert(oval.left == 48 && oval.top == 29);
  assert(oval.right == 84 && oval.bottom == 77);
  assert(pen_patterns[0] == gray_pattern);
  assert(pen_patterns[1] == black_pattern);

  reset_records();
  draw_quadrant_chart(99);
  assert(picture_count == 0 && inset_count == 0 && oval_count == 0);

  puts("Mac chart-rendering tests passed");
  return 0;
}
