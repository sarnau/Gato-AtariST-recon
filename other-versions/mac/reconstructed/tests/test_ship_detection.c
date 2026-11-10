#include <assert.h>

#include "gato.h"

static long distance_results[4];
static short distance_index;
static short random_results[2];
static short random_index;
static short disable_count;
static MenuHandle disabled_menus[8];
static short disabled_items[8];
static short check_count;
static MenuHandle checked_menu;
static short checked_item;
static Boolean checked_value;
static short sound_count;
static const byte *played_sound;
static short message_count;
static char *message_text;
static bool message_morse;
static short unload_count;

static void clear_bytes(void *value,unsigned long size)
{
  byte *bytes;
  unsigned long index;

  bytes = value;
  for (index = 0; index < size; ++index)
    bytes[index] = 0;
}

static void reset_case(GameState *game,ShipSlot **ship)
{
  static char menu_storage[3];

  clear_bytes(game,sizeof(*game));
  clear_bytes(&game_status,sizeof(game_status));
  clear_bytes(&mission_progress,sizeof(mission_progress));
  *ship = &game->sub.ships[1];
  (*ship)->ship_class = DESTROYER;
  (*ship)->x10 = 3000;
  (*ship)->y10 = 4000;
  game->sub.ships[0].x10 = 100;
  game->sub.ships[0].y10 = 200;
  game->sub.ships[0].hit_points = 20;
  game->sub.x10 = 500;
  game->sub.y10 = 600;
  game->sub.depth.value = 1000;
  game->sub.speed.value = 28;
  game->sub.power.mode = PROP_OFF;
  game_status.daytime = true;
  settings_menu = (MenuHandle)&menu_storage[0];
  mission_menu = (MenuHandle)&menu_storage[1];
  special_menu = (MenuHandle)&menu_storage[2];
  distance_index = random_index = 0;
  disable_count = check_count = sound_count = message_count = 0;
  unload_count = 0;
  played_sound = 0;
}

int distance(short x1,short y1,short x2,short y2)
{
  (void)x1;
  (void)y1;
  (void)x2;
  (void)y2;
  return distance_results[distance_index++];
}

long long_abs(long value) { return value < 0 ? -value : value; }
short Random(void) { return random_results[random_index++]; }

void DisableItem(MenuHandle menu,short item)
{
  disabled_menus[disable_count] = menu;
  disabled_items[disable_count] = item;
  ++disable_count;
}

void CheckItem(MenuHandle menu,short item,Boolean checked)
{
  checked_menu = menu;
  checked_item = item;
  checked_value = checked;
  ++check_count;
}

void play_sound(byte *sound,bool asynchronous)
{
  assert(asynchronous == true);
  played_sound = sound;
  ++sound_count;
}

void radio_message_box(char *text,bool send_morse)
{
  message_text = text;
  message_morse = send_morse;
  ++message_count;
}

void UnloadSeg(ProcPtr routine)
{
  assert(routine == (ProcPtr)radio_message_box);
  ++unload_count;
}

int main(void)
{
  GameState game;
  ShipSlot *ship;

  reset_case(&game,&ship);
  distance_results[0] = 1500;
  ship_detect_sub(ship,&game.sub,&game);
  assert(distance_index == 1);
  assert(game_status.detection == 18000);
  assert(game_status.last_known_x == 100);
  assert(game_status.last_known_y == 200);
  assert(game_status.last_known_depth == 0);
  assert(mission_progress.tender_alert == 1);

  reset_case(&game,&ship);
  distance_results[0] = 100;
  ship_detect_sub(ship,&game.sub,&game);
  assert(game.sub.ships[0].hit_points == 0);
  assert(game_status.detection == 0);
  assert(mission_progress.tender_alert == 0);
  assert(disable_count == 1);
  assert(disabled_menus[0] == special_menu && disabled_items[0] == 5);
  assert(message_count == 1 && message_morse == true);
  assert(message_text[0] == 'M' && unload_count == 1);

  reset_case(&game,&ship);
  distance_results[0] = 3000;
  distance_results[1] = 1000;
  distance_results[2] = 1000;
  random_results[0] = -32768;
  game.sub.power.mode = PROP_DIESEL;
  game.sub.throttle.setting = -10;
  game_status.menus_enabled = true;
  game_status.rapid_sub = true;
  game_status.time_scale = 10;
  ship_detect_sub(ship,&game.sub,&game);
  assert(game_status.detection == 18000);
  assert(game_status.last_known_x == 500);
  assert(game_status.last_known_y == 600);
  assert(game_status.last_known_depth == 1000);
  assert(game_status.menus_enabled == false);
  assert(game_status.time_scale == 1 && game_status.rapid_sub == false);
  assert(disable_count == 4 && check_count == 1);
  assert(disabled_menus[0] == settings_menu && disabled_items[0] == 1);
  assert(checked_menu == special_menu && checked_item == 1);
  assert(checked_value == false);
  assert(sound_count == 1 && played_sound == snd_alarm);
  assert(game_status.alarm_cooldown == 240);

  reset_case(&game,&ship);
  distance_results[0] = 3000;
  distance_results[1] = 800;
  distance_results[2] = 1000;
  random_results[0] = -32768;
  random_results[1] = -32768;
  game_status.menus_enabled = false;
  ship_detect_sub(ship,&game.sub,&game);
  assert(game_status.detection == 18000);
  assert(disable_count == 4 && check_count == 1);
  assert(sound_count == 0 && game_status.alarm_cooldown == 0);

  reset_case(&game,&ship);
  distance_results[0] = 3000;
  distance_results[1] = 800;
  distance_results[2] = 1000;
  random_results[0] = -32768;
  random_results[1] = -32768;
  game_status.daytime = false;
  ship_detect_sub(ship,&game.sub,&game);
  assert(game_status.detection == 0);
  assert(disable_count == 0 && sound_count == 0);

  /* CODE1 uses signed 16-bit wrap for Random()+32768: 0 becomes -32768. */
  reset_case(&game,&ship);
  distance_results[0] = 3000;
  distance_results[1] = 3000;
  distance_results[2] = 200;
  random_results[0] = 0;
  ship_detect_sub(ship,&game.sub,&game);
  assert(game_status.detection == 0);
  assert(random_index == 1 && disable_count == 0 && sound_count == 0);

  reset_case(&game,&ship);
  ship->ship_class = SUB_TENDER;
  ship_detect_sub(ship,&game.sub,&game);
  assert(distance_index == 0 && game_status.detection == 0);

  assert(sizeof(snd_alarm) == 22);
  assert(snd_alarm[0] == 0 && snd_alarm[1] == 0x14);
  assert(snd_alarm[20] == 0 && snd_alarm[21] == 0);
  return 0;
}
