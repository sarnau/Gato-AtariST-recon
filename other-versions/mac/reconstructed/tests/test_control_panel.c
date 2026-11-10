#include <assert.h>

#include "gato.h"

static GrafPtr selected_port;
static const Rect *erased_rect;
static const Rect *filled_rect;
static const Rect *filled_ovals[4];
static Rect inverted_rect;
static short invert_count;
static short filled_oval_count;
static short move_h[32];
static short move_v[32];
static short move_count;
static long converted_values[32];
static short converted_count;
static short drawn_char;
static short text_sizes[4];
static short text_size_count;
static short needle_count;
static short needle_x;
static short needle_y;
static short needle_length;
static short needle_degrees;
static Rect picture_rect;
static short picture_id;
static short string_count;

static Helm *helm_call;
static LevelGauge *level_calls[2];
static short level_count;
static PowerPanel *power_call;
static Flash *flash_calls[2];
static short flash_count;
static Periscope *lamp_call;
static Periscope *indicator_call;
static OxygenGauge *oxygen_call;

void SetPort(GrafPtr port) { selected_port = port; }
void EraseRect(const Rect *rect) { erased_rect = rect; }
void InvertRect(const Rect *rect)
{
  inverted_rect = *rect;
  ++invert_count;
}
void MoveTo(short h,short v)
{
  move_h[move_count] = h;
  move_v[move_count] = v;
  ++move_count;
}
void integer_to_string(int value,char *text)
{
  converted_values[converted_count++] = value;
  text[0] = 'X';
  text[1] = 0;
}
void TextSize(short size) { text_sizes[text_size_count++] = size; }
void draw_string(char *text) { assert(text[0] == 'X'); ++string_count; }
void FillRect(const Rect *rect,const Pattern pattern)
{
  assert(pattern == black_pattern);
  filled_rect = rect;
}
void FillOval(const Rect *rect,const Pattern pattern)
{
  assert(pattern == black_pattern);
  filled_ovals[filled_oval_count++] = rect;
}
void DrawChar(short character) { drawn_char = character; }
void draw_needle(short x,short y,short length,short degrees)
{
  ++needle_count;
  needle_x = x;
  needle_y = y;
  needle_length = length;
  needle_degrees = degrees;
}
void SetRect(Rect *rect,short left,short top,short right,short bottom)
{
  rect->left = left;
  rect->top = top;
  rect->right = right;
  rect->bottom = bottom;
}
PicHandle GetPicture(short resource_id)
{
  picture_id = resource_id;
  return (PicHandle)&picture_id;
}
void DrawPicture(PicHandle picture,const Rect *destination)
{
  assert(picture == (PicHandle)&picture_id);
  picture_rect = *destination;
}

void draw_helm_buttons(Helm *helm) { helm_call = helm; }
void draw_level_readout(LevelGauge *gauge)
{
  level_calls[level_count++] = gauge;
}
void draw_power_buttons(PowerPanel *power) { power_call = power; }
void flash_button(Flash *flash) { flash_calls[flash_count++] = flash; }
void draw_periscope_lamp(Periscope *periscope) { lamp_call = periscope; }
void draw_periscope_direction_indicator(Periscope *periscope)
{
  indicator_call = periscope;
}
void draw_oxygen_bar(OxygenGauge *oxygen) { oxygen_call = oxygen; }

static void reset_calls(void)
{
  selected_port = 0;
  erased_rect = 0;
  filled_rect = 0;
  filled_oval_count = 0;
  invert_count = 0;
  move_count = 0;
  converted_count = 0;
  drawn_char = 0;
  text_size_count = 0;
  needle_count = 0;
  picture_id = 0;
  string_count = 0;
  helm_call = 0;
  level_count = 0;
  power_call = 0;
  flash_count = 0;
  lamp_call = 0;
  indicator_call = 0;
  oxygen_call = 0;
}

int main(void)
{
  Dial dial = {0};
  TubePanel panel = {0};
  Throttle throttle = {0};
  Sub sub = {0};
  char port_storage;
  short tube;

  gauge_port = (GrafPtr)&port_storage;

  invert_gauge_panel();
  assert(selected_port == gauge_port && invert_count == 1);
  assert(inverted_rect.left == 0 && inverted_rect.top == 0);
  assert(inverted_rect.right == 512 && inverted_rect.bottom == 200);

  reset_calls();
  dial.needle_value = 90;
  dial.max = 360;
  dial.x = 21;
  dial.y = 32;
  dial.needle_length = 17;
  draw_round_gauge(&dial);
  assert(selected_port == gauge_port);
  assert(needle_count == 1);
  assert(needle_x == 21 && needle_y == 32 && needle_length == 17);
  assert(needle_degrees == 360);

  reset_calls();
  panel.torpedoes = 23;
  panel.torpedo_text_x = 44;
  panel.torpedo_text_y = 55;
  draw_torpedo_count(&panel);
  assert(selected_port == gauge_port);
  assert(erased_rect == &panel.torpedo_count_rect);
  assert(move_count == 1 && move_h[0] == 44 && move_v[0] == 55);
  assert(converted_count == 1 && converted_values[0] == 23);
  assert(text_size_count == 2);
  assert(text_sizes[0] == 12 && text_sizes[1] == 9);

  reset_calls();
  for (tube = 1; tube < 11; ++tube) {
    panel.tubes[tube].text_x = (short)(100 + tube);
    panel.tubes[tube].text_y = (short)(200 + tube);
    panel.tubes[tube].load = LOAD_TORPEDO;
  }
  panel.tubes[2].run_time = 1;
  panel.tubes[10].load = LOAD_MINE;
  panel.stern_open = DOORS_OPEN;
  panel.bow_open = DOORS_OPEN;
  draw_tube_panel(&panel);
  assert(filled_rect == &panel.tubes[2].rect);
  assert(drawn_char == 'M');
  assert(move_h[9] == 110 && move_v[9] == 214);
  assert(filled_oval_count == 2);
  assert(filled_ovals[0] == &panel.stern_door_lamp);
  assert(filled_ovals[1] == &panel.bow_door_lamp);
  assert(converted_values[0] == 1);
  assert(converted_values[converted_count - 1] == panel.torpedoes);

  reset_calls();
  throttle.setting = 3;
  draw_throttle_knob(&throttle);
  assert(picture_id == 91);
  assert(picture_rect.left == 352 && picture_rect.right == 369);
  assert(picture_rect.top == 31 && picture_rect.bottom == 38);

  reset_calls();
  sub.depth.max = 360;
  sub.speed.max = 360;
  sub.heading.max = 360;
  sub.power_flash.count = 7;
  sub.damage_flash.count = 8;
  game_status.damaged_systems[SYS_DEPTH_GAUGE] = SYSTEM_INTACT;
  game_status.damaged_systems[SYS_SPEED_GAUGE] = SYSTEM_DAMAGED;
  game_status.damaged_systems[SYS_HEADING_GAUGE] = SYSTEM_INTACT;
  draw_control_panel(&sub);
  assert(helm_call == &sub.helm);
  assert(needle_count == 2);
  assert(level_count == 2);
  assert(level_calls[0] == &sub.battery && level_calls[1] == &sub.fuel);
  assert(power_call == &sub.power);
  assert(picture_id == 91);
  assert(sub.power_flash.count == 0 && sub.damage_flash.count == 0);
  assert(flash_count == 2);
  assert(flash_calls[0] == &sub.power_flash);
  assert(flash_calls[1] == &sub.damage_flash);
  assert(lamp_call == &sub.periscope);
  assert(indicator_call == &sub.periscope);
  assert(oxygen_call == &sub.oxygen);
  return 0;
}
