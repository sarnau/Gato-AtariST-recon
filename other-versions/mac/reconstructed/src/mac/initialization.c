/* Toolbox and menu initialization recovered from Macintosh CODE3. */

#include "gato.h"

void create_game_windows(bool protection_failed)
{
  panel_port = create_and_set_port(&panel_bounds,8,2);
  view_port = create_and_set_port(&view_bounds,7,2);
  chart_port = create_and_set_port(&chart_bounds,6,2);
  gauge_port = create_and_set_port(&gauge_bounds,5,2);
  periscope_port = create_and_set_port(&periscope_bounds,4,2);
  damage_port = create_and_set_port(&damage_bounds,3,2);
  mini_chart_port = create_and_set_port(&mini_chart_bounds,2,2);
  gauge_text_port = create_and_set_port(&gauge_text_bounds,1,2);
  copy_protection_failed = protection_failed;
}

void init_menu_resources(void)
{
  long index;

  for (index = 0; index < 8; index++) {
    menus[index] = GetRMenu(index + 200);
    InsertMenu(menus[index],0);
  }
  AddResMenu(menus[0],0x44525652L);
}

void init_menus(void)
{
  InitDialogs(0);
  InitMenus();
  TEInit();
  init_menu_resources();
  init_island_geometry();
  init_hit_regions();
}
