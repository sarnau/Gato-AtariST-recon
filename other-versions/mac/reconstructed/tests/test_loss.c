#include <assert.h>

#include "gato.h"

static GrafPtr selected_ports[400];
static short selected_count;
static GrafPtr selected_windows[4];
static short window_count;
static GrafPtr redrawn_ports[4];
static short redraw_count;
static short unload_count;
static short sound_count;
static short delay_count;
static short pen_modes[16];
static short pen_mode_count;
static const byte *pen_patterns[16];
static short pen_pattern_count;
static short picture_ids[8];
static Rect picture_rects[8];
static PicPtr picture_storage[8];
static short picture_count;
static short line_count;
static short first_line_h;
static short first_line_v;
static short last_line_h;
static short last_line_v;
static short move_h;
static short move_v;
static const Rect *clip_rect;

void SelectWindow(WindowPtr window)
{
  selected_windows[window_count++] = window;
}

void redraw_port(GrafPtr port,GameState *game)
{
  (void)game;
  redrawn_ports[redraw_count++] = port;
}

void UnloadSeg(ProcPtr routine) { (void)routine; ++unload_count; }

void play_sound(void *record,bool asynchronous)
{
  assert(record == snd_sub_lost && asynchronous == true);
  ++sound_count;
}

void delay_ticks(long ticks)
{
  assert(ticks == 300);
  ++delay_count;
}

void SetPort(GrafPtr port)
{
  selected_ports[selected_count++] = port;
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
  picture_ids[picture_count] = resource_id;
  return &picture_storage[picture_count];
}

void DrawPicture(PicHandle picture,const Rect *destination)
{
  assert(picture == &picture_storage[picture_count]);
  picture_rects[picture_count++] = *destination;
}

void PenMode(short mode) { pen_modes[pen_mode_count++] = mode; }
void PenPat(const Pattern pattern)
{
  pen_patterns[pen_pattern_count++] = pattern;
}
void MoveTo(short h,short v) { move_h = h; move_v = v; }
void LineTo(short h,short v)
{
  if (line_count == 0) {
    first_line_h = move_h;
    first_line_v = move_v;
  }
  last_line_h = h;
  last_line_v = v;
  ++line_count;
}
void ClipRect(const Rect *rect) { clip_rect = rect; }

int main(void)
{
  GameState game = {0};
  char ports[8];

  panel_port = (GrafPtr)&ports[0];
  view_port = (GrafPtr)&ports[1];
  chart_port = (GrafPtr)&ports[2];
  gauge_port = (GrafPtr)&ports[3];
  periscope_port = (GrafPtr)&ports[4];
  damage_port = (GrafPtr)&ports[5];
  mini_chart_port = (GrafPtr)&ports[6];
  gauge_text_port = (GrafPtr)&ports[7];
  map_mode = true;
  periscope_mode = false;
  game_status.damaged_systems[SYS_SPEED_GAUGE] = SYSTEM_INTACT;
  game_status.damaged_systems[SYS_HEADING_GAUGE] = SYSTEM_INTACT;
  game_status.damaged_systems[SYS_DEPTH_GAUGE] = SYSTEM_INTACT;

  show_sub_lost(&game);

  assert(map_mode == false && periscope_mode == true);
  assert(window_count == 3);
  assert(selected_windows[0] == periscope_port);
  assert(selected_windows[1] == mini_chart_port);
  assert(selected_windows[2] == damage_port);
  assert(redraw_count == 3 && unload_count == 1);
  assert(redrawn_ports[0] == periscope_port);
  assert(redrawn_ports[1] == mini_chart_port);
  assert(redrawn_ports[2] == damage_port);

  assert(picture_count == 4);
  assert(picture_ids[0] == 1112);
  assert(picture_rects[0].left == 1 && picture_rects[0].top == 1);
  assert(picture_rects[0].right == 510 && picture_rects[0].bottom == 109);
  assert(picture_ids[1] == 1111 && picture_ids[2] == 1111);
  assert(picture_ids[3] == 1111);
  assert(picture_rects[1].left == 16 && picture_rects[1].top == 84);
  assert(picture_rects[2].top == 157 && picture_rects[3].top == 11);

  assert(sound_count == 70 && delay_count == 33);
  assert(line_count == 538);
  assert(first_line_h == 0 && first_line_v == 98);
  assert(last_line_h == 200 && last_line_v == 0);
  assert(clip_rect == &periscope_bounds);
  assert(pen_mode_count == 10 && pen_pattern_count == 10);
  assert(pen_modes[0] == 8 && pen_modes[1] == 10);
  assert(pen_patterns[0] == gray_pattern);
  assert(pen_patterns[1] == black_pattern);
  assert(selected_ports[selected_count - 1] == damage_port);

  assert(snd_sub_lost[0] == 0x00 && snd_sub_lost[1] == 0x0e);
  assert(snd_sub_lost[4] == 0x20 && snd_sub_lost[5] == 0x99);
  assert(snd_ship_explosion[0] == 0x02 && snd_ship_explosion[1] == 0x06);
  assert(snd_ship_explosion[6] == 0x05 && snd_ship_explosion[7] == 0xe6);
  assert(snd_ship_explosion[518] == 0x80 &&
         snd_ship_explosion[519] == 0x80);
  return 0;
}
