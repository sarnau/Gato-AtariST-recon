#include <assert.h>
#include <stdio.h>

#include "gato.h"

static GrafPort view_storage;
static GrafPort periscope_storage;
static Picture picture_storage;
static PicPtr picture_pointer = &picture_storage;
static long test_distance;
static short test_course;
static bool rect_visible;
static short selected_picture;
static short draw_picture_count;
static short fill_count;
static Rect filled_rects[4];
static const unsigned char *filled_patterns[4];
static short crosshair_count;
static short radar_count;
static short set_bits_count;
static short copy_bits_count;

static void clear_state(void)
{
  short index;

  map_mode = false;
  periscope_mode = false;
  periscope_view_dirty = false;
  rect_visible = true;
  selected_picture = 0;
  draw_picture_count = fill_count = crosshair_count = radar_count = 0;
  set_bits_count = copy_bits_count = 0;
  view_port = &view_storage;
  periscope_port = &periscope_storage;
  periscope_clip_region = (RgnHandle)1;
  periscope_bitmap.bounds.top = 0;
  periscope_bitmap.bounds.left = 0;
  periscope_bitmap.bounds.bottom = 69;
  periscope_bitmap.bounds.right = 511;
  for (index = 0; index < 12; ++index) {
    chart_proximity_rects[index].top = 1;
    chart_proximity_rects[index].left = 1;
    chart_proximity_rects[index].bottom = 0;
    chart_proximity_rects[index].right = 0;
  }
}

int distance(short x1,short y1,short x2,short y2)
{
  (void)x1; (void)y1; (void)x2; (void)y2;
  return test_distance;
}
short course_to(short x1,short y1,short x2,short y2)
{
  (void)x1; (void)y1; (void)x2; (void)y2;
  return test_course;
}
void _SWAP(mac_long *left,mac_long *right)
{
  mac_long value = *left;
  *left = *right;
  *right = value;
}
void copy_rect(const Rect *source,Rect *destination)
{
  *destination = *source;
}
void SetPt(Point *point,short h,short v)
{
  point->h = h;
  point->v = v;
}
Boolean PtInRect(Point point,const Rect *rect)
{
  (void)point;
  return rect->left <= rect->right && rect->top <= rect->bottom;
}
void SetPort(GrafPtr port)
{
  assert(port == view_port || port == periscope_port);
}
void SetRect(Rect *rect,short left,short top,short right,short bottom)
{
  rect->left = left;
  rect->top = top;
  rect->right = right;
  rect->bottom = bottom;
}
void FillRect(const Rect *rect,const Pattern pattern)
{
  filled_rects[fill_count] = *rect;
  filled_patterns[fill_count] = pattern;
  ++fill_count;
}
void draw_crosshair(void) { ++crosshair_count; }
MacLong FreeMem(void) { return 9000; }
void PurgeMem(MacLong amount) { (void)amount; assert(0); }
MacLong CompactMem(MacLong amount) { (void)amount; assert(0); return 0; }
void SetPortBits(const BitMap *bits)
{
  assert(bits != 0);
  ++set_bits_count;
}
PicHandle GetPicture(short resource_id)
{
  selected_picture = resource_id;
  return &picture_pointer;
}
void InsetRect(Rect *rect,short dh,short dv)
{
  rect->left += dh;
  rect->right -= dh;
  rect->top += dv;
  rect->bottom -= dv;
}
void OffsetRect(Rect *rect,short dh,short dv)
{
  rect->left += dh;
  rect->right += dh;
  rect->top += dv;
  rect->bottom += dv;
}
Boolean RectInRgn(const Rect *rect,RgnHandle region)
{
  (void)rect;
  assert(region == periscope_clip_region);
  return rect_visible;
}
void DrawPicture(PicHandle picture,const Rect *destination)
{
  assert(picture == &picture_pointer);
  assert(destination->left == 236);
  assert(destination->right == 266);
  assert(destination->top == 38);
  assert(destination->bottom == 54);
  ++draw_picture_count;
}
void radar_update(GameState *game) { (void)game; ++radar_count; }
void CopyBits(const BitMap *source,const BitMap *destination,
              const Rect *source_rect,const Rect *destination_rect,
              short mode,RgnHandle mask)
{
  assert(source == &periscope_bitmap);
  assert(destination == &view_storage.port_bits);
  assert(source_rect == &periscope_bitmap.bounds);
  assert(destination_rect == &periscope_bitmap.bounds);
  assert(mode == 0 && mask == 0);
  ++copy_bits_count;
}

static void test_empty_view_cleanup(void)
{
  GameState game = {0};

  clear_state();
  game_status.daytime = true;
  game_status.horizon_y = 40;
  periscope_view_dirty = true;
  draw_periscope_view(&game);
  assert(fill_count == 1);
  assert(filled_rects[0].left == 0 && filled_rects[0].top == 0);
  assert(filled_rects[0].right == 508 && filled_rects[0].bottom == 69);
  assert(filled_patterns[0] == white_pattern);
  assert(crosshair_count == 1);
  assert(periscope_view_dirty == false);
}

static void test_diving_empty_view(void)
{
  GameState game = {0};

  clear_state();
  periscope_mode = true;
  game.sub.periscope.up = PERISCOPE_UP;
  game.sub.depth.value = 4700;
  game.sub.helm.dive_planes = PLANES_DOWN;
  game_status.horizon_y = 35;
  game_status.daytime = false;
  draw_periscope_view(&game);
  assert(fill_count == 2);
  assert(filled_rects[0].top == 35 && filled_rects[0].bottom == 69);
  assert(filled_patterns[0] == gray_pattern);
  assert(filled_rects[1].top == 0 && filled_rects[1].bottom == 35);
  assert(filled_patterns[1] == black_pattern);
  assert(crosshair_count == 1);
}

static void test_visible_ship(void)
{
  GameState game = {0};

  clear_state();
  test_distance = 2000;
  test_course = 0;
  game.sub.mission.ship_count = 0;
  game.sub.ships[0].hit_points = 1;
  game.sub.ships[0].ship_class = DESTROYER;
  game.sub.ships[0].course = 6000;
  game_status.horizon_y = 50;
  picture_storage.pic_frame.top = 0;
  picture_storage.pic_frame.left = 0;
  picture_storage.pic_frame.bottom = 20;
  picture_storage.pic_frame.right = 40;
  draw_periscope_view(&game);
  assert(selected_picture == 2102);
  assert(draw_picture_count == 1 && radar_count == 1);
  assert(set_bits_count == 2 && copy_bits_count == 1);
  assert(periscope_view_dirty == true);
}

int main(void)
{
  test_empty_view_cleanup();
  test_diving_empty_view();
  test_visible_ship();
  puts("Mac periscope-view tests passed");
  return 0;
}
