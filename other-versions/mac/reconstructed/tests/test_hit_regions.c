#include <assert.h>

#include "gato.h"

static char *region_storage[16];
static short new_count;
static short open_count;
static short close_count;
static short union_count;
static short dispose_count;
static short line_count;
static short oval_count;
static short rect_count;
static Rect ovals[38];
static Rect rectangles[1];

RgnHandle NewRgn(void) { return &region_storage[new_count++]; }
void OpenRgn(void) { ++open_count; }
void CloseRgn(RgnHandle region) { assert(region != 0); ++close_count; }
void UnionRgn(RgnHandle a,RgnHandle b,RgnHandle result)
{
  assert(a != 0 && b != 0 && result != 0);
  ++union_count;
}
void DisposRgn(RgnHandle region) { assert(region != 0); ++dispose_count; }

void SetRect(Rect *rect,short left,short top,short right,short bottom)
{
  rect->left = left;
  rect->top = top;
  rect->right = right;
  rect->bottom = bottom;
}

void FrameOval(const Rect *rect) { ovals[oval_count++] = *rect; }
void FrameRect(const Rect *rect) { rectangles[rect_count++] = *rect; }
void MoveTo(short h,short v) { (void)h; (void)v; }
void LineTo(short h,short v) { (void)h; (void)v; ++line_count; }
void InsetRect(Rect *rect,short dh,short dv)
{
  rect->left += dh;
  rect->right -= dh;
  rect->top += dv;
  rect->bottom -= dv;
}

int main(void)
{
  short index;

  for (index = 0; index < 12; ++index)
    SetRect(&chart_picture_rects[index],10,20,70,80);

  init_hit_regions();

  assert(new_count == 16);
  assert(open_count == 14 && close_count == 14);
  assert(union_count == 2 && dispose_count == 4);
  assert(line_count == 40);
  assert(rect_count == 1);
  assert(rectangles[0].left == 72 && rectangles[0].top == 0);
  assert(rectangles[0].right == 436 && rectangles[0].bottom == 110);
  assert(oval_count == 38);
  assert(ovals[0].left == 18 && ovals[0].right == 126);
  assert(ovals[1].left == 382 && ovals[1].right == 490);
  assert(ovals[2].left == 0 && ovals[2].top == 10);
  assert(ovals[2].right == 80 && ovals[2].bottom == 90);
  assert(ovals[14].left == -10 && ovals[14].top == 0);
  assert(ovals[14].right == 90 && ovals[14].bottom == 100);
  assert(ovals[26].left == 12 && ovals[26].top == 22);
  assert(ovals[26].right == 68 && ovals[26].bottom == 78);

  assert(panel_zones[PANEL_ZONE_TORPEDO].left == 236);
  assert(panel_zones[PANEL_ZONE_TORPEDO].bottom == 84);
  assert(panel_zones[PANEL_ZONE_THROTTLE].left == 340);
  assert(panel_zones[PANEL_ZONE_HELM].right == 435);
  assert(panel_zones[PANEL_ZONE_PERISCOPE].top == 17);
  assert(panel_zones[PANEL_ZONE_POWER].bottom == 81);
  assert(periscope_clip_region != 0 && shoal_region != 0);
  assert(land_region != 0 && island_core_region != 0);
  return 0;
}
