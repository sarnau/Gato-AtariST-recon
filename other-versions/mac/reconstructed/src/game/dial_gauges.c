/* Dial and level readouts recovered from Macintosh CODE1:2BF2-2DD2. */

#include "gato.h"

void draw_dial_value(Dial *dial)
{
  if (dial->shown_value / 100 == dial->value / 100)
    return;
  SetPort(gauge_text_port);
  EraseRect(&dial->text_rect);
  draw_dial_digits(dial);
  dial->shown_value = dial->value;
}

void draw_dial_needle(Dial *dial)
{
  long old_degrees;
  long new_degrees;

  old_degrees = 360 * dial->needle_value / dial->max + 270;
  new_degrees = 360 * dial->value / dial->max + 270;
  if (old_degrees == new_degrees)
    return;
  SetPort(gauge_port);
  draw_needle(dial->x,dial->y,(short)dial->needle_length,
              (short)new_degrees);
  draw_needle(dial->x,dial->y,(short)dial->needle_length,
              (short)old_degrees);
  dial->needle_value = dial->value;
}

void update_level_readout(LevelGauge *gauge)
{
  if (gauge->shown_value / 1000 == gauge->value / 1000)
    return;
  SetPort(gauge_port);
  EraseRect(&gauge->bar_rect);
  draw_level_readout(gauge);
  gauge->shown_value = gauge->value;
}

void draw_dial_digits(Dial *dial)
{
  char text[10];

  SetPort(gauge_text_port);
  MoveTo(dial->text_x,dial->text_y);
  integer_to_string(dial->value / 100,text);
  draw_string(text);
}

void draw_level_readout(LevelGauge *gauge)
{
  char text[10];

  SetPort(gauge_port);
  MoveTo(gauge->text_x,gauge->text_y);
  integer_to_string(gauge->value / 1000,text);
  draw_string(text);
  if (gauge->value < gauge->low_level)
    FillOval(&gauge->lamp_rect,black_pattern);
  else
    FillOval(&gauge->lamp_rect,white_pattern);
}
