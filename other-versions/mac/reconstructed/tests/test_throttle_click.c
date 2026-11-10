#include <assert.h>
#include <stdio.h>

#include "gato.h"

static Picture picture;
static PicPtr picture_pointer = &picture;
static short picture_id;
static Rect picture_rect;
static int draw_count;
static int knob_count;

void SetRect(Rect *rect,short left,short top,short right,short bottom)
{
  rect->left = left;
  rect->top = top;
  rect->right = right;
  rect->bottom = bottom;
}

PicHandle GetPicture(short id)
{
  picture_id = id;
  return &picture_pointer;
}

void DrawPicture(PicHandle handle,const Rect *rect)
{
  assert(handle == &picture_pointer);
  picture_rect = *rect;
  draw_count++;
}

void draw_throttle_knob(Throttle *throttle)
{
  assert(throttle->setting == 2);
  assert(throttle->shown == 1);
  knob_count++;
}

int main(void)
{
  Throttle throttle;
  Point click;

  throttle.setting = 1;
  throttle.shown = 1;
  click.v = 39;
  click.h = 360;
  set_throttle_from_click(&throttle,&click);
  assert(throttle.setting == 2 && throttle.shown == 2);
  assert(picture_id == 92 && draw_count == 1 && knob_count == 1);
  assert(picture_rect.left == 352 && picture_rect.top == 49);
  assert(picture_rect.right == 369 && picture_rect.bottom == 56);

  draw_count = 0;
  knob_count = 0;
  click.v = 39;
  set_throttle_from_click(&throttle,&click);
  assert(draw_count == 0 && knob_count == 0);

  puts("Mac throttle-click tests passed");
  return 0;
}
