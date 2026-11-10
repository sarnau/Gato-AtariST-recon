#include <assert.h>

#include "gato.h"

static short button_call;
static short abort_on_call;
static short draw_count;
static short morse_count;
static short move_h;
static short move_v;
static short flush_count;

Boolean Button(void)
{
  ++button_call;
  return button_call == abort_on_call;
}
void GetPen(Point *point)
{
  point->h = 391;
  point->v = 20;
}
void MoveTo(short h,short v) { move_h = h; move_v = v; }
void DrawChar(short character) { assert(character != 0); ++draw_count; }
void morse_char(char character) { assert(character != 0); ++morse_count; }
void FlushEvents(short mask,long stop)
{
  assert(mask == -1 && stop == 0);
  ++flush_count;
}

int main(void)
{
  char text[] = "AB";

  abort_on_call = 99;
  assert(radio_message(text,true,true) == false);
  assert(draw_count == 2 && morse_count == 2);
  assert(move_h == 3 && move_v == 34);

  button_call = 0;
  draw_count = 0;
  morse_count = 0;
  abort_on_call = 1;
  assert(radio_message(text,true,true) == true);
  assert(draw_count == 0 && morse_count == 0 && flush_count == 1);

  button_call = 0;
  abort_on_call = 99;
  assert(radio_message(text,false,false) == false);
  assert(draw_count == 0 && morse_count == 0);
  return 0;
}
