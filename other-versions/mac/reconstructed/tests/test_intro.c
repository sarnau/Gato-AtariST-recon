#include <assert.h>
#include <stdio.h>

#include "gato.h"

static short last_picture_id;
static short picture_ids[8];
static Rect picture_rects[8];
static int picture_count;
static int kill_count;
static short pen_modes[4];
static int pen_mode_count;
static const byte *pen_patterns[64];
static int pen_pattern_count;
static Point moves[64];
static int move_count;
static Point endpoints[64];
static int endpoint_count;
static Point relative_lines[256];
static int relative_count;
static Point pen_sizes[4];
static int pen_size_count;
static Rect scroll_rects[300];
static int scroll_count;
static long delays[8];
static int delay_count;
static int new_region_count;
static int dispose_region_count;
static int clear_count;
static int dispose_window_count;
static int CtoPStr_count;
static int PtoCStr_count;
static GrafPtr selected_port;
static short region_token;
static short window_token;
static Picture picture;
static PicPtr picture_pointer = &picture;

static void reset_records(void)
{
  picture_count = 0;
  kill_count = 0;
  pen_mode_count = 0;
  pen_pattern_count = 0;
  move_count = 0;
  endpoint_count = 0;
  relative_count = 0;
  pen_size_count = 0;
  scroll_count = 0;
  delay_count = 0;
  new_region_count = 0;
  dispose_region_count = 0;
  clear_count = 0;
  dispose_window_count = 0;
  CtoPStr_count = 0;
  PtoCStr_count = 0;
  selected_port = 0;
}

char *CtoPStr(char *text)
{
  CtoPStr_count++;
  return text;
}

char *PtoCStr(char *text)
{
  PtoCStr_count++;
  return text;
}

WindowPtr NewWindow(void *storage,const Rect *bounds,char *title,
                    Boolean visible,short proc_id,WindowPtr behind,
                    Boolean go_away,MacLong reference)
{
  assert(storage == 0 && bounds == &view_rect && title[0] == 0);
  assert(visible == true && proc_id == 2);
  assert(behind == (WindowPtr)-1L && go_away == false && reference == 11);
  return (WindowPtr)&window_token;
}

void SetPort(GrafPtr port) { selected_port = port; }

void DisposWindow(WindowPtr window)
{
  assert(window == (WindowPtr)&window_token);
  dispose_window_count++;
}

void clear_screen(void) { clear_count++; }

void SetRect(Rect *rect,short left,short top,short right,short bottom)
{
  rect->left = left;
  rect->top = top;
  rect->right = right;
  rect->bottom = bottom;
}

PicHandle GetPicture(short resource_id)
{
  last_picture_id = resource_id;
  return &picture_pointer;
}

void DrawPicture(PicHandle handle,const Rect *destination)
{
  assert(handle == &picture_pointer);
  picture_ids[picture_count] = last_picture_id;
  picture_rects[picture_count] = *destination;
  picture_count++;
}

void KillPicture(PicHandle handle)
{
  assert(handle == &picture_pointer);
  kill_count++;
}

void PenMode(short mode) { pen_modes[pen_mode_count++] = mode; }
void PenPat(const Pattern pattern) { pen_patterns[pen_pattern_count++] = pattern; }

void MoveTo(short h,short v)
{
  moves[move_count].h = h;
  moves[move_count].v = v;
  move_count++;
}

void LineTo(short h,short v)
{
  endpoints[endpoint_count].h = h;
  endpoints[endpoint_count].v = v;
  endpoint_count++;
}

void Line(short dh,short dv)
{
  relative_lines[relative_count].h = dh;
  relative_lines[relative_count].v = dv;
  relative_count++;
}

void PenSize(short width,short height)
{
  pen_sizes[pen_size_count].h = width;
  pen_sizes[pen_size_count].v = height;
  pen_size_count++;
}

RgnHandle NewRgn(void)
{
  new_region_count++;
  return (RgnHandle)&region_token;
}

void ScrollRect(const Rect *rect,short dh,short dv,RgnHandle region)
{
  assert(dh == 0 && dv == 1);
  assert(region == (RgnHandle)&region_token);
  scroll_rects[scroll_count++] = *rect;
}

void DisposRgn(RgnHandle region)
{
  assert(region == (RgnHandle)&region_token);
  dispose_region_count++;
}

void delay_ticks(long delay) { delays[delay_count++] = delay; }

int main(void)
{
  reset_records();
  draw_spectrum_holobyte_logo();
  assert(picture_count == 1 && picture_ids[0] == 20 && kill_count == 1);
  assert(picture_rects[0].left == 53 && picture_rects[0].top == 60);
  assert(picture_rects[0].right == 458 && picture_rects[0].bottom == 161);

  reset_records();
  draw_presents_card();
  assert(picture_ids[0] == 21);
  assert(picture_rects[0].left == 156 && picture_rects[0].top == 250);
  assert(picture_rects[0].right == 356 && picture_rects[0].bottom == 292);

  reset_records();
  animate_intro_wipe();
  assert(pen_mode_count == 1 && pen_modes[0] == 8);
  assert(pen_size_count == 2);
  assert(pen_sizes[0].h == 2 && pen_sizes[0].v == 2);
  assert(move_count == 58);
  assert(moves[0].h == 248 && moves[0].v == 194);
  assert(moves[1].h == 40 && moves[1].v == 210);
  assert(endpoint_count == 59);
  assert(endpoints[0].h == 232 && endpoints[0].v == 226);
  assert(endpoints[2].h == 248 && endpoints[2].v == 194);
  assert(endpoints[3].h == 500 && endpoints[3].v == 181);
  assert(endpoints[4].h == 500 && endpoints[4].v == 183);
  assert(relative_count == 199);
  assert(relative_lines[0].h == 1 && relative_lines[0].v == 0);
  assert(pen_pattern_count == 57);
  assert(pen_patterns[0] == black_pattern);
  assert(pen_patterns[1] == black_pattern);
  assert(pen_patterns[2] == gray_pattern);

  reset_records();
  scroll_gato_title();
  assert(new_region_count == 1 && dispose_region_count == 1);
  assert(picture_count == 1 && picture_ids[0] == 22 && kill_count == 1);
  assert(picture_rects[0].left == 48 && picture_rects[0].top == 79);
  assert(picture_rects[0].right == 464 && picture_rects[0].bottom == 271);
  assert(delay_count == 1 && delays[0] == 1900);
  assert(scroll_count == 264);
  assert(scroll_rects[0].left == 48 && scroll_rects[0].top == 79);
  assert(scroll_rects[0].right == 464 && scroll_rects[0].bottom == 342);

  reset_records();
  show_startup_intro(true);
  assert(CtoPStr_count == 1 && PtoCStr_count == 1);
  assert(selected_port == (GrafPtr)&window_token && dispose_window_count == 1);
  assert(copy_protection_failed == true);
  assert(clear_count == 1);
  assert(delay_count == 3);
  assert(delays[0] == 1000 && delays[1] == 1500 && delays[2] == 1900);
  assert(picture_count == 3);
  assert(picture_ids[0] == 20 && picture_ids[1] == 21 && picture_ids[2] == 22);
  for (kill_count = 0; kill_count < 8; kill_count++) {
    assert(black_pattern[kill_count] == 0xff);
    assert(gray_pattern[kill_count] == (kill_count % 2 == 0 ? 0x55 : 0xaa));
    assert(chart_border_pattern[kill_count] ==
           (kill_count % 2 == 0 ? 0xaa : 0));
  }

  puts("Mac startup-intro tests passed");
  return 0;
}
