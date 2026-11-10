#include <assert.h>
#include <stdio.h>

#include "gato.h"

static int set_rect_count;

void SetRect(Rect *rect,short left,short top,short right,short bottom)
{
  rect->left = left;
  rect->top = top;
  rect->right = right;
  rect->bottom = bottom;
  set_rect_count++;
}

static void check_rect(int index,short left,short top,short right,short bottom)
{
  assert(chart_picture_rects[index].left == left);
  assert(chart_picture_rects[index].top == top);
  assert(chart_picture_rects[index].right == right);
  assert(chart_picture_rects[index].bottom == bottom);
}

int main(void)
{
  static const long expected_ids[12] = {
    2,4,5,6,9,10,11,13,14,16,18,19
  };
  int index;

  init_island_geometry();
  assert(set_rect_count == 12);
  check_rect(0,98,181,114,202);
  check_rect(1,201,179,218,199);
  check_rect(2,255,193,278,210);
  check_rect(3,47,137,63,155);
  check_rect(4,189,125,206,143);
  check_rect(5,251,130,269,151);
  check_rect(6,32,81,51,100);
  check_rect(7,155,81,172,100);
  check_rect(8,204,73,220,92);
  check_rect(9,42,11,62,31);
  check_rect(10,147,26,166,45);
  check_rect(11,191,12,205,35);
  for (index = 0; index < 12; index++) {
    assert(chart_picture_ids[index] == expected_ids[index]);
    assert(chart_quadrant_available[expected_ids[index]] == true);
  }
  for (index = 1; index <= 20; index++) {
    int picture;
    int expected;

    expected = false;
    for (picture = 0; picture < 12; picture++) {
      if (expected_ids[picture] == index) {
        expected = true;
      }
    }
    assert(chart_quadrant_available[index] == expected);
  }

  puts("Mac island-geometry tests passed");
  return 0;
}
