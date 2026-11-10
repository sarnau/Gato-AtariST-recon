#include <assert.h>

#include "gato.h"

static short move_h;
static short move_v;
static short line_h;
static short line_v;
static short move_count;
static short line_count;
static short first_move_h;
static short first_move_v;
static char drawn[8];
static short drawn_count;
static Rect erased_rect;
static short erase_count;

short isin(short degrees)
{
  if (degrees == 90)
    return 10000;
  if (degrees == 0)
    return 0;
  return -10000;
}
void MoveTo(short h,short v)
{
  if (move_count == 0) { first_move_h = h; first_move_v = v; }
  ++move_count;
  move_h = h;
  move_v = v;
}
void LineTo(short h,short v) { ++line_count; line_h = h; line_v = v; }
void DrawChar(short character) { drawn[drawn_count++] = (char)character; }
void SetRect(Rect *r,short left,short top,short right,short bottom)
{
  r->left = left;
  r->top = top;
  r->right = right;
  r->bottom = bottom;
}
void EraseRect(const Rect *r) { erased_rect = *r; ++erase_count; }

int main(void)
{
  char text[] = "Mac";

  clear_screen();
  assert(erase_count == 1);
  assert(erased_rect.left == 0 && erased_rect.top == 0);
  assert(erased_rect.right == 512 && erased_rect.bottom == 342);

  draw_needle(10,20,7,0);
  assert(move_h == 10 && move_v == 20);
  assert(line_h == 17 && line_v == 20);

  draw_dot(4,5);
  assert(move_h == 4 && move_v == 5);
  assert(line_h == 4 && line_v == 5);

  draw_string(text);
  assert(drawn_count == 3);
  assert(drawn[0] == 'M' && drawn[1] == 'a' && drawn[2] == 'c');

  move_count = 0;
  line_count = 0;
  draw_crosshair();
  assert(move_count == 8 && line_count == 8);
  assert(first_move_h == 214 && first_move_v == 61);
  assert(move_h == 279 && move_v == 58);
  assert(line_h == 279 && line_v == 64);
  return 0;
}
