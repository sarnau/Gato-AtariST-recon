#include <assert.h>

#include "gato.h"

static short requested_picture;
static Rect destination;
static GrafPtr selected_port;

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
  requested_picture = resource_id;
  return (PicHandle)&requested_picture;
}
void DrawPicture(PicHandle picture,const Rect *rect)
{
  (void)picture;
  destination = *rect;
}

int main(void)
{
  Periscope periscope = {0};
  char port_storage;

  gauge_port = (GrafPtr)&port_storage;
  periscope.direction = LOOK_ASTERN;
  draw_periscope_direction_indicator(&periscope);
  assert(selected_port == gauge_port);
  assert(requested_picture == 98);
  assert(destination.left == 441 && destination.top == 17);
  assert(destination.right == 466 && destination.bottom == 42);

  periscope.button.left = 12;
  periscope.button.top = 13;
  periscope.up = PERISCOPE_UP;
  draw_periscope_lamp(&periscope);
  assert(requested_picture == 94);
  assert(destination.left == 12 && destination.top == 13);
  periscope.up = PERISCOPE_DOWN;
  draw_periscope_lamp(&periscope);
  assert(requested_picture == 93);
  return 0;
}
