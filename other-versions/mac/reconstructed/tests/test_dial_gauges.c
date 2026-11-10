#include <assert.h>

#include "gato.h"

static GrafPtr selected_port;
static const Rect *erased_rect;
static short move_h;
static short move_v;
static long converted_value;
static short string_calls;
static short needle_count;
static short needle_degrees[2];
static const unsigned char *oval_pattern;

void SetPort(GrafPtr port) { selected_port = port; }
void EraseRect(const Rect *rect) { erased_rect = rect; }
void MoveTo(short h,short v) { move_h = h; move_v = v; }
void integer_to_string(int value,char *text)
{
  converted_value = value;
  text[0] = 'X';
  text[1] = 0;
}
void draw_string(char *text) { assert(text[0] == 'X'); ++string_calls; }
void draw_needle(short x,short y,short length,short degrees)
{
  assert(x == 20 && y == 30 && length == 12);
  needle_degrees[needle_count++] = degrees;
}
void FillOval(const Rect *rect,const Pattern pattern)
{
  (void)rect;
  oval_pattern = pattern;
}

int main(void)
{
  Dial dial = {0};
  LevelGauge gauge = {0};
  char gauge_storage;
  char text_storage;

  gauge_port = (GrafPtr)&gauge_storage;
  gauge_text_port = (GrafPtr)&text_storage;
  dial.shown_value = 100;
  dial.value = 299;
  dial.text_x = 44;
  dial.text_y = 55;
  draw_dial_value(&dial);
  assert(selected_port == gauge_text_port);
  assert(erased_rect == &dial.text_rect);
  assert(move_h == 44 && move_v == 55);
  assert(converted_value == 2 && string_calls == 1);
  assert(dial.shown_value == 299);

  dial.max = 360;
  dial.needle_value = 0;
  dial.value = 90;
  dial.x = 20;
  dial.y = 30;
  dial.needle_length = 12;
  draw_dial_needle(&dial);
  assert(selected_port == gauge_port);
  assert(needle_count == 2);
  assert(needle_degrees[0] == 360 && needle_degrees[1] == 270);
  assert(dial.needle_value == 90);

  gauge.value = 9999;
  gauge.shown_value = 0;
  gauge.low_level = 10000;
  gauge.text_x = 66;
  gauge.text_y = 77;
  update_level_readout(&gauge);
  assert(erased_rect == &gauge.bar_rect);
  assert(move_h == 66 && move_v == 77);
  assert(converted_value == 9);
  assert(oval_pattern == black_pattern);
  assert(gauge.shown_value == gauge.value);

  gauge.value = 11000;
  draw_level_readout(&gauge);
  assert(oval_pattern == white_pattern);
  return 0;
}
