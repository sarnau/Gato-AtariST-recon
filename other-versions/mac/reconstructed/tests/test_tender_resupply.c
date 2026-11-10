#include <assert.h>
#include <stdio.h>

#include "gato.h"

enum Event {
  EV_SET_PORT,
  EV_SOUND,
  EV_LEVEL,
  EV_DELAY,
  EV_FLASH,
  EV_DAMAGE,
  EV_LOADOUT,
  EV_PURGE,
  EV_COMPACT,
  EV_REDRAW,
  EV_UNLOAD,
  EV_TORPEDO_COUNT,
  EV_ENABLE
};

static int events[128];
static int event_count;
static int damage_count;
static long delays[8];
static int delay_count;
static int sound_count;
static byte expected_sound[14] = {
  0x00,0x0e,0xff,0xff,0x05,0x6f,0x00,0x25,
  0x00,0x03,0x00,0x00,0x00,0x00
};

static void record(int event)
{
  events[event_count++] = event;
}

static void clear_bytes(void *memory,unsigned long count)
{
  byte *bytes;

  bytes = memory;
  while (count-- != 0) {
    *bytes++ = 0;
  }
}

void SetPort(GrafPtr port)
{
  assert(port == gauge_port);
  record(EV_SET_PORT);
}

void play_sound(byte *sound_record,bool asynchronous)
{
  const byte *bytes;
  int i;

  assert(asynchronous == true);
  bytes = sound_record;
  for (i = 0; i < 14; i++) {
    assert(bytes[i] == expected_sound[i]);
  }
  sound_count++;
  record(EV_SOUND);
}

void update_level_readout(LevelGauge *gauge)
{
  assert(gauge != 0);
  record(EV_LEVEL);
}

void delay_ticks(long delay)
{
  delays[delay_count++] = delay;
  record(EV_DELAY);
}

void flash_button(Flash *flash)
{
  assert(flash->kind == FLASH_OFF);
  record(EV_FLASH);
}

void draw_damage_panel(Sub *sub,DamageSystem system)
{
  assert(sub != 0);
  assert(system == damage_count);
  assert(game_status.damaged_systems[system] == SYSTEM_INTACT);
  damage_count++;
  record(EV_DAMAGE);
}

bool loadout_dialog(GameState *game)
{
  game->sub.mines = 4;
  game->sub.tube_panel.torpedoes = 7;
  record(EV_LOADOUT);
  return true;
}

void PurgeMem(MacLong bytes_needed)
{
  assert(bytes_needed == 0x800000L);
  record(EV_PURGE);
}

MacLong CompactMem(MacLong bytes_needed)
{
  assert(bytes_needed == 0x800000L);
  record(EV_COMPACT);
  return bytes_needed;
}

void redraw_all(GameState *game)
{
  assert(game != 0);
  record(EV_REDRAW);
}

void UnloadSeg(ProcPtr routine)
{
  assert(routine == redraw_all);
  record(EV_UNLOAD);
}

void draw_torpedo_count(TubePanel *panel)
{
  assert(panel != 0);
  record(EV_TORPEDO_COUNT);
}

void EnableItem(MenuHandle menu,short item)
{
  assert(menu == special_menu);
  assert(item == 5);
  record(EV_ENABLE);
}

int main(void)
{
  GameState game;
  int i;
  int cursor;

  clear_bytes(&game,sizeof(game));
  clear_bytes(&game_status,sizeof(game_status));
  for (i = 0; i < DAMAGE_SYSTEM_COUNT; i++) {
    game_status.damaged_systems[i] = SYSTEM_DAMAGED;
  }
  sub_condition.hull_damage = 77;
  gauge_port = (GrafPtr)1;
  special_menu = (MenuHandle)2;
  game.sub.fuel.value = 380000L;
  game.sub.battery.value = 980000L;
  game.sub.tube_panel.torpedoes = 5;
  game.sub.power_flash.kind = FLASH_ON;
  game.sub.damage_flash.kind = FLASH_ON;
  game.sub.ships[0].next_waypoint = 0;

  tender_resupply(&game);

  assert(game.sub.fuel.value == 400000L);
  assert(game.sub.battery.value == 1000000L);
  assert(game.sub.tube_panel.torpedoes == 7);
  assert(game.sub.mines == 4);
  assert(game.sub.power_flash.kind == FLASH_OFF);
  assert(game.sub.damage_flash.kind == FLASH_OFF);
  assert(game.sub.ships[0].next_waypoint == 1);
  assert(sub_condition.hull_damage == 0);
  assert(damage_count == DAMAGE_SYSTEM_COUNT);
  for (i = 0; i < DAMAGE_SYSTEM_COUNT; i++) {
    assert(game_status.damaged_systems[i] == SYSTEM_INTACT);
  }
  assert(sound_count == 4);
  assert(delay_count == 4);
  assert(delays[0] == 500L);
  assert(delays[1] == 250L);
  assert(delays[2] == 350L);
  assert(delays[3] == 350L);

  cursor = 0;
  assert(events[cursor++] == EV_SET_PORT);
  assert(events[cursor++] == EV_SOUND);
  assert(events[cursor++] == EV_LEVEL);
  assert(events[cursor++] == EV_DELAY);
  assert(events[cursor++] == EV_LEVEL);
  assert(events[cursor++] == EV_SOUND);
  assert(events[cursor++] == EV_LEVEL);
  assert(events[cursor++] == EV_DELAY);
  assert(events[cursor++] == EV_LEVEL);
  assert(events[cursor++] == EV_FLASH);
  for (i = 0; i < DAMAGE_SYSTEM_COUNT; i++) {
    assert(events[cursor++] == EV_DAMAGE);
  }
  assert(events[cursor++] == EV_LOADOUT);
  assert(events[cursor++] == EV_PURGE);
  assert(events[cursor++] == EV_COMPACT);
  assert(events[cursor++] == EV_REDRAW);
  assert(events[cursor++] == EV_UNLOAD);
  assert(events[cursor++] == EV_SET_PORT);
  for (i = 0; i < 2; i++) {
    assert(events[cursor++] == EV_SOUND);
    assert(events[cursor++] == EV_TORPEDO_COUNT);
    assert(events[cursor++] == EV_DELAY);
  }
  assert(events[cursor++] == EV_TORPEDO_COUNT);
  assert(events[cursor++] == EV_ENABLE);
  assert(cursor == event_count);

  puts("Mac tender-resupply tests passed");
  return 0;
}
