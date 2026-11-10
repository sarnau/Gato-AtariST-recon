#include <assert.h>

#include "gato.h"

static Rect erased_rect;
static Rect picture_rect;
static const Rect *filled_oval;
static const unsigned char *filled_pattern;
static short picture_id;
static GrafPtr selected_port;

void SetPort(GrafPtr port) { selected_port = port; }
void SetRect(Rect *rect,short left,short top,short right,short bottom)
{
  rect->left = left;
  rect->top = top;
  rect->right = right;
  rect->bottom = bottom;
}
void EraseRect(const Rect *rect) { erased_rect = *rect; }
PicHandle GetPicture(short resource_id)
{
  picture_id = resource_id;
  return (PicHandle)&picture_id;
}
void DrawPicture(PicHandle picture,const Rect *destination)
{
  (void)picture;
  picture_rect = *destination;
}
void FillOval(const Rect *rect,const Pattern pattern)
{
  filled_oval = rect;
  filled_pattern = pattern;
}

int main(void)
{
  OxygenGauge oxygen = {0};
  char port_storage;

  gauge_port = (GrafPtr)&port_storage;
  oxygen.value = 100000;
  oxygen.shown_value = 0;
  draw_oxygen_gauge(&oxygen);
  assert(selected_port == gauge_port);
  assert(erased_rect.left == 486 && erased_rect.top == 15);
  assert(erased_rect.right == 494 && erased_rect.bottom == 61);
  assert(picture_id == 95);
  assert(picture_rect.left == 489 && picture_rect.top == 16);
  assert(picture_rect.right == 495 && picture_rect.bottom == 27);
  assert(filled_oval == &oxygen.lamp_rect);
  assert(filled_pattern == white_pattern);
  assert(oxygen.shown_value == oxygen.value);

  oxygen.value = 10000;
  draw_oxygen_gauge(&oxygen);
  assert(filled_pattern == black_pattern);
  return 0;
}
