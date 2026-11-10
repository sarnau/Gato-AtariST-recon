#include <assert.h>
#include <stdio.h>

#include "gato.h"

static short menu_tokens[8];
static short resource_ids[8];
static MenuHandle inserted[8];
static int get_count;
static int insert_count;
static int add_count;
static int init_dialogs_count;
static int init_menus_count;
static int text_edit_count;
static int island_count;
static int regions_count;
static Rect *created_bounds[8];
static short created_ids[8];
static int create_count;
static short window_tokens[8];

WindowPtr create_and_set_port(Rect *bounds,short id,short kind)
{
  int index;

  index = create_count++;
  assert(kind == 2);
  created_bounds[index] = bounds;
  created_ids[index] = id;
  window_tokens[index] = id;
  return (WindowPtr)&window_tokens[index];
}

MenuHandle GetRMenu(short resource_id)
{
  int index;

  index = get_count++;
  resource_ids[index] = resource_id;
  menu_tokens[index] = resource_id;
  return (MenuHandle)&menu_tokens[index];
}

void InsertMenu(MenuHandle menu,short before_id)
{
  assert(before_id == 0);
  inserted[insert_count++] = menu;
}

void AddResMenu(MenuHandle menu,MacLong resource_type)
{
  assert(menu == menus[0]);
  assert(resource_type == 0x44525652L);
  add_count++;
}

void InitDialogs(void *resume_proc)
{
  assert(resume_proc == 0);
  init_dialogs_count++;
}

void InitMenus(void) { init_menus_count++; }
void TEInit(void) { text_edit_count++; }
void init_island_geometry(void) { island_count++; }
void init_hit_regions(void) { regions_count++; }

int main(void)
{
  int index;
  Rect *expected_bounds[8];

  expected_bounds[0] = &panel_bounds;
  expected_bounds[1] = &view_bounds;
  expected_bounds[2] = &chart_bounds;
  expected_bounds[3] = &gauge_bounds;
  expected_bounds[4] = &periscope_bounds;
  expected_bounds[5] = &damage_bounds;
  expected_bounds[6] = &mini_chart_bounds;
  expected_bounds[7] = &gauge_text_bounds;

  create_game_windows(true);
  assert(create_count == 8 && copy_protection_failed == true);
  for (index = 0; index < 8; index++) {
    assert(created_bounds[index] == expected_bounds[index]);
    assert(created_ids[index] == 8 - index);
  }
  assert(panel_port == (GrafPtr)&window_tokens[0]);
  assert(view_port == (GrafPtr)&window_tokens[1]);
  assert(chart_port == (GrafPtr)&window_tokens[2]);
  assert(gauge_port == (GrafPtr)&window_tokens[3]);
  assert(periscope_port == (GrafPtr)&window_tokens[4]);
  assert(damage_port == (GrafPtr)&window_tokens[5]);
  assert(mini_chart_port == (GrafPtr)&window_tokens[6]);
  assert(gauge_text_port == (GrafPtr)&window_tokens[7]);

  init_menus();
  assert(init_dialogs_count == 1);
  assert(init_menus_count == 1);
  assert(text_edit_count == 1);
  assert(island_count == 1);
  assert(regions_count == 1);
  assert(get_count == 8 && insert_count == 8 && add_count == 1);
  for (index = 0; index < 8; index++) {
    assert(resource_ids[index] == index + 200);
    assert(menus[index] == (MenuHandle)&menu_tokens[index]);
    assert(inserted[index] == menus[index]);
  }
  assert(game_menu == menus[3]);
  assert(reports_menu == menus[4]);
  assert(settings_menu == menus[5]);
  assert(mission_menu == menus[6]);
  assert(special_menu == menus[7]);

  puts("Mac initialization tests passed");
  return 0;
}
