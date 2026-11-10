#include <assert.h>

#include "gato.h"

#define SAVE_IMAGE_SIZE 3983
#define MAX_MENU_CALLS 32

enum MenuAction { MENU_ENABLE, MENU_DISABLE, MENU_CHECK };

typedef struct MenuCall {
  enum MenuAction action;
  MenuHandle menu;
  short item;
  Boolean checked;
} MenuCall;

static unsigned char save_image[SAVE_IMAGE_SIZE];
static unsigned long file_position;
static char opened_name[6];
static short open_count;
static short close_count;
static MenuCall menu_calls[MAX_MENU_CALLS];
static short menu_call_count;

static GameState game;
static GameState expected_game;
static GameStatus expected_status;
static SubCondition expected_condition;
static SubSettings expected_sub_settings;
static ShipSettings expected_ship_settings;
static short expected_name_usage[SHIP_NAME_COUNT];
static MissionProgress expected_progress;

static char *game_menu_storage;
static char *reports_menu_storage;
static char *settings_menu_storage;
static char *mission_menu_storage;
static char *special_menu_storage;

static void copy_bytes(void *destination,const void *source,
                       unsigned long count)
{
  unsigned char *to;
  const unsigned char *from;
  unsigned long i;

  to = destination;
  from = source;
  for (i = 0; i < count; ++i)
    to[i] = from[i];
}

static void clear_bytes(void *memory,unsigned long count)
{
  unsigned char *bytes;
  unsigned long i;

  bytes = memory;
  for (i = 0; i < count; ++i)
    bytes[i] = 0;
}

static short bytes_equal(const void *left,const void *right,
                         unsigned long count)
{
  const unsigned char *a;
  const unsigned char *b;
  unsigned long i;

  a = left;
  b = right;
  for (i = 0; i < count; ++i) {
    if (a[i] != b[i])
      return 0;
  }
  return 1;
}

short fs_open(char *name,short volume_ref,short *file_ref)
{
  short i;

  assert(volume_ref == 0);
  for (i = 0; i < 6; ++i)
    opened_name[i] = name[i];
  file_position = 0;
  *file_ref = 12;
  ++open_count;
  return 0;
}

short fs_write(short file_ref,unsigned long count,void *buffer)
{
  assert(file_ref == 12);
  assert(file_position + count <= SAVE_IMAGE_SIZE);
  copy_bytes(save_image + file_position,buffer,count);
  file_position += count;
  return 0;
}

short fs_read(short file_ref,unsigned long count,void *buffer)
{
  assert(file_ref == 12);
  assert(file_position + count <= SAVE_IMAGE_SIZE);
  copy_bytes(buffer,save_image + file_position,count);
  file_position += count;
  return 0;
}

short fs_close(short file_ref)
{
  assert(file_ref == 12);
  ++close_count;
  return 0;
}

static void record_menu_call(enum MenuAction action,MenuHandle menu,
                             short item,Boolean checked)
{
  assert(menu_call_count < MAX_MENU_CALLS);
  menu_calls[menu_call_count].action = action;
  menu_calls[menu_call_count].menu = menu;
  menu_calls[menu_call_count].item = item;
  menu_calls[menu_call_count].checked = checked;
  ++menu_call_count;
}

void EnableItem(MenuHandle menu,short item)
{
  record_menu_call(MENU_ENABLE,menu,item,0);
}

void DisableItem(MenuHandle menu,short item)
{
  record_menu_call(MENU_DISABLE,menu,item,0);
}

void CheckItem(MenuHandle menu,short item,Boolean checked)
{
  record_menu_call(MENU_CHECK,menu,item,checked);
}

static void fill_bytes(void *memory,unsigned long count,unsigned char seed)
{
  unsigned char *bytes;
  unsigned long i;

  bytes = memory;
  for (i = 0; i < count; ++i)
    bytes[i] = (unsigned char)(seed + i);
}

static void prepare_saved_state(void)
{
  short i;

  fill_bytes(&game,sizeof(game),3);
  fill_bytes(&game_status,sizeof(game_status),5);
  fill_bytes(&sub_condition,sizeof(sub_condition),7);
  fill_bytes(&sub_settings,sizeof(sub_settings),11);
  fill_bytes(&ship_settings,sizeof(ship_settings),13);
  fill_bytes(ship_name_usage,sizeof(ship_name_usage),17);
  fill_bytes(&mission_progress,sizeof(mission_progress),19);

  game.sub.mission.accomplished = false;
  game.sub.mission.hours = 15;
  game_status.detection = 100;
  game_status.time_scale = 10;
  game_status.daytime = 0;
  game_status.sound_on = true;
  game_status.suspended = 0;
  game_status.damaged_systems[SYS_RADIO] = SYSTEM_DAMAGED;
  for (i = 0; i < SHIP_NAME_COUNT; ++i)
    ship_name_usage[i] = i < 80 ? 1 : 0;

  copy_bytes(&expected_game,&game,sizeof(game));
  copy_bytes(&expected_status,&game_status,sizeof(game_status));
  copy_bytes(&expected_condition,&sub_condition,sizeof(sub_condition));
  copy_bytes(&expected_sub_settings,&sub_settings,sizeof(sub_settings));
  copy_bytes(&expected_ship_settings,&ship_settings,sizeof(ship_settings));
  copy_bytes(expected_name_usage,ship_name_usage,sizeof(ship_name_usage));
  copy_bytes(&expected_progress,&mission_progress,sizeof(mission_progress));
}

static void erase_state(void)
{
  clear_bytes(&game,sizeof(game));
  clear_bytes(&game_status,sizeof(game_status));
  clear_bytes(&sub_condition,sizeof(sub_condition));
  clear_bytes(&sub_settings,sizeof(sub_settings));
  clear_bytes(&ship_settings,sizeof(ship_settings));
  clear_bytes(ship_name_usage,sizeof(ship_name_usage));
  clear_bytes(&mission_progress,sizeof(mission_progress));
}

static short saw_menu_call(enum MenuAction action,MenuHandle menu,short item)
{
  short i;

  for (i = 0; i < menu_call_count; ++i) {
    if (menu_calls[i].action == action && menu_calls[i].menu == menu &&
        menu_calls[i].item == item)
      return 1;
  }
  return 0;
}

int main(void)
{
  game_menu = &game_menu_storage;
  reports_menu = &reports_menu_storage;
  settings_menu = &settings_menu_storage;
  mission_menu = &mission_menu_storage;
  special_menu = &special_menu_storage;

  prepare_saved_state();
  save_game(&game,7);
  assert(opened_name[0] == 'G' && opened_name[1] == 'a');
  assert(opened_name[2] == 'm' && opened_name[3] == 'e');
  assert(opened_name[4] == '7' && opened_name[5] == 0);
  assert(file_position == SAVE_IMAGE_SIZE);
  assert(open_count == 1 && close_count == 1);

  erase_state();
  periscope_view_dirty = true;
  load_game(&game,7);
  assert(file_position == SAVE_IMAGE_SIZE);
  assert(open_count == 2 && close_count == 2);
  assert(bytes_equal(&game,&expected_game,sizeof(game)));
  assert(bytes_equal(&game_status,&expected_status,sizeof(game_status)));
  assert(bytes_equal(&sub_condition,&expected_condition,
                     sizeof(sub_condition)));
  assert(bytes_equal(&sub_settings,&expected_sub_settings,
                     sizeof(sub_settings)));
  assert(bytes_equal(&ship_settings,&expected_ship_settings,
                     sizeof(ship_settings)));
  assert(bytes_equal(ship_name_usage,expected_name_usage,
                     sizeof(ship_name_usage)));
  assert(bytes_equal(&mission_progress,&expected_progress,
                     sizeof(mission_progress)));
  assert(periscope_view_dirty == false);

  assert(saw_menu_call(MENU_ENABLE,mission_menu,2));
  assert(saw_menu_call(MENU_DISABLE,mission_menu,1));
  assert(saw_menu_call(MENU_DISABLE,mission_menu,15));
  assert(saw_menu_call(MENU_ENABLE,reports_menu,4));
  assert(saw_menu_call(MENU_DISABLE,special_menu,5));
  assert(!saw_menu_call(MENU_DISABLE,special_menu,3));
  return 0;
}
