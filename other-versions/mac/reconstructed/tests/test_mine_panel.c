#include <assert.h>

#include "gato.h"

static GrafPtr selected_port;
static const Rect *erased[8];
static short erase_count;
static short move_h;
static short move_v;
static long converted[8];
static short converted_count;
static short drawn_char;
static const unsigned char *oval_pattern;
static const Rect *oval_rect;

void SetPort(GrafPtr port) { selected_port = port; }
void EraseRect(const Rect *rect) { erased[erase_count++] = rect; }
void MoveTo(short h,short v) { move_h = h; move_v = v; }
void integer_to_string(int value,char *text)
{
  converted[converted_count++] = value;
  text[0] = 'X';
  text[1] = 0;
}
void draw_string(char *text) { assert(text[0] == 'X'); }
void DrawChar(short character) { drawn_char = character; }
void FillOval(const Rect *rect,const Pattern pattern)
{
  oval_rect = rect;
  oval_pattern = pattern;
}

int main(void)
{
  TubePanel panel = {0};
  Sub sub = {0};
  char gauge_storage;
  char panel_storage;

  gauge_port = (GrafPtr)&gauge_storage;
  panel_port = (GrafPtr)&panel_storage;
  panel.tubes[3].text_x = 41;
  panel.tubes[3].text_y = 52;
  draw_tube_button(&panel,3);
  assert(selected_port == gauge_port);
  assert(erased[0] == &panel.tubes[3].rect);
  assert(move_h == 41 && move_v == 52);
  assert(converted[0] == 3);

  panel.tubes[10].load = LOAD_MINE;
  panel.tubes[10].text_x = 61;
  panel.tubes[10].text_y = 72;
  draw_tube_button(&panel,10);
  assert(drawn_char == 'M');
  assert(move_h == 61 && move_v == 76);

  sub.mines = 7;
  sub.mines_left_position.h = 81;
  sub.mines_left_position.v = 92;
  draw_mines_left(&sub);
  assert(selected_port == panel_port);
  assert(erased[2] == &sub.mines_left_rect);
  assert(move_h == 81 && move_v == 92);
  assert(converted[1] == 7);

  sub.selected_tube = 5;
  sub.tube_panel.tubes[5].load = LOAD_MINE;
  sub.tube_panel.tubes[5].active = TUBE_IDLE;
  sub.tube_panel.tubes[5].mine_delay = 240;
  sub.mine_delay_position.h = 101;
  sub.mine_delay_position.v = 112;
  sub.selected_tube_position.h = 121;
  sub.selected_tube_position.v = 132;
  draw_mine_control_panel(&sub);
  assert(oval_rect == &sub.mine_ready_lamp);
  assert(oval_pattern == black_pattern);
  assert(converted[converted_count - 2] == 240);
  assert(converted[converted_count - 1] == 5);
  assert(erased[erase_count - 2] == &sub.mine_delay_rect);
  assert(erased[erase_count - 1] == &sub.selected_tube_rect);
  assert(move_h == 121 && move_v == 132);

  sub.tube_panel.tubes[5].active = TUBE_FIRED;
  draw_mine_control_panel(&sub);
  assert(oval_pattern == white_pattern);
  return 0;
}
