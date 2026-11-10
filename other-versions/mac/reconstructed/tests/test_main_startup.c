#include <assert.h>
#include <stdio.h>

#include "gato.h"

int gato_program_main(void);

static sbyte footprint[5];
static sbyte sound_status;
static short protection_calls;
static short unload_calls;
static short load_calls;
static short redraw_calls;
static short loadout_calls;
static short mission_loop_calls;
static short disable_calls;
static short check_calls;

short run_copy_protection_check(void)
{
  ++protection_calls;
  return 0;
}
void HideCursor(void) {}
void InitCursor(void) {}
void init_menus(void)
{
  short index;
  static const long ids[12] = {2,4,5,6,9,10,11,13,14,16,18,19};

  settings_menu = (MenuHandle)5;
  for (index = 0; index < 12; ++index) {
    chart_picture_ids[index] = ids[index];
    chart_picture_rects[index].top = index + 10;
    chart_picture_rects[index].left = index + 20;
    chart_picture_rects[index].bottom = index + 30;
    chart_picture_rects[index].right = index + 40;
  }
}
void show_startup_intro(bool failed) { assert(failed == false); }
void create_game_windows(bool failed)
{
  assert(failed == false);
  copy_protection_failed = failed;
}
void FlushEvents(short mask,long stop)
{
  assert(mask == MAC_EVERY_EVENT && stop == 0);
}
void validate_game_windows(void) {}
void UnloadSeg(ProcPtr routine)
{
  assert(routine != 0);
  ++unload_calls;
}
void load_game(GameState *game,short slot)
{
  (void)game;
  assert(slot == 0);
  ++load_calls;
}
void redraw_all(GameState *game) { (void)game; ++redraw_calls; }
void DrawMenuBar(void) {}
void DisableItem(MenuHandle menu,short item)
{
  assert(menu == settings_menu && item == 2);
  ++disable_calls;
}
void CheckItem(MenuHandle menu,short item,Boolean checked)
{
  assert(menu == settings_menu && item == 2 && checked == false);
  ++check_calls;
}
void copy_rect(const Rect *source,Rect *destination) { *destination = *source; }
void InsetRect(Rect *rect,short dh,short dv)
{
  rect->left += dh;
  rect->right -= dh;
  rect->top += dv;
  rect->bottom -= dv;
}
void SetRect(Rect *rect,short left,short top,short right,short bottom)
{
  rect->left = left;
  rect->top = top;
  rect->right = right;
  rect->bottom = bottom;
}
bool loadout_dialog(GameState *game)
{
  (void)game;
  ++loadout_calls;
  return true;
}
void draw_torpedo_count(TubePanel *panel) { (void)panel; }
void draw_mines_left(Sub *sub) { (void)sub; }
void mission_tick(GameState *game) { (void)game; ++mission_loop_calls; }

int main(void)
{
  short index;

  footprint[0] = -2;
  footprint[2] = 0;
  footprint[4] = 0;
  sound_status = -1;
  copy_protection_footprint = footprint;
  sound_hardware_status = &sound_status;

  assert(gato_program_main() == 0);
  assert(protection_calls == 2);
  assert(unload_calls == 5);
  assert(load_calls == 1 && redraw_calls == 1 && loadout_calls == 1);
  assert(mission_loop_calls == 1);
  assert(copy_protection_failed == false);
  assert(game_status.sound_on == false);
  assert(disable_calls == 1 && check_calls == 1);
  assert(copy_protection_clock == (volatile int32 *)0x188L);
  assert(periscope_bitmap.base_addr == (Ptr)periscope_bitmap_data);
  assert(periscope_bitmap.row_bytes == 64);
  assert(periscope_bitmap.bounds.right == 511);
  assert(periscope_bitmap.bounds.bottom == 69);
  for (index = 0; index < 12; ++index) {
    assert(chart_quadrant_available[chart_picture_ids[index]] == true);
    assert(chart_proximity_rects[index].left ==
           chart_picture_rects[index].left - 38);
    assert(chart_proximity_rects[index].right ==
           chart_picture_rects[index].right + 38);
  }
  puts("Mac startup-main tests passed");
  return 0;
}
