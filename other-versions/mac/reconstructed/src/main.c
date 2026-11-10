/* Macintosh application startup recovered from CODE1:053E. */

#include "gato.h"


int main(void)
{
  GameState game;
  bool protection_failed;
  short quadrant;
  short index;

  copy_protection_clock = (volatile int32 *)0x188L;
  protection_failed = true;
  HideCursor();
  if (run_copy_protection_check() == 0) {
    protection_failed = false;
  }
  UnloadSeg((ProcPtr)run_copy_protection_check);

  init_menus();
  show_startup_intro(protection_failed);
  InitCursor();
  create_game_windows(protection_failed);
  FlushEvents(MAC_EVERY_EVENT,0);
  validate_game_windows();
  UnloadSeg((ProcPtr)init_menus);

  load_game(&game,0);
  UnloadSeg((ProcPtr)load_game);
  redraw_all(&game);
  UnloadSeg((ProcPtr)redraw_all);
  DrawMenuBar();

  if (run_copy_protection_check() != 0) {
    copy_protection_failed = true;
  }
  if (sound_hardware_unavailable()) {
    DisableItem(settings_menu,2);
    game_status.sound_on = false;
    CheckItem(settings_menu,2,false);
  }

  for (quadrant = 1; quadrant <= 20; ++quadrant) {
    chart_quadrant_available[quadrant] = false;
  }
  for (index = 0; index < 12; ++index) {
    chart_quadrant_available[chart_picture_ids[index]] = true;
    copy_rect(&chart_picture_rects[index],&chart_proximity_rects[index]);
    InsetRect(&chart_proximity_rects[index],-38,-38);
  }

  periscope_bitmap.base_addr = (Ptr)periscope_bitmap_data;
  periscope_bitmap.row_bytes = 64;
  SetRect(&periscope_bitmap.bounds,0,0,511,69);

  if (copy_protection_footprint[0] != -2 &&
      copy_protection_footprint[2] != -3 &&
      copy_protection_footprint[4] != -4) {
    copy_protection_failed = true;
  }

  loadout_dialog(&game);
  UnloadSeg((ProcPtr)loadout_dialog);
  draw_torpedo_count(&game.sub.tube_panel);
  draw_mines_left(&game.sub);
  mission_tick(&game);
  return 0;
}
