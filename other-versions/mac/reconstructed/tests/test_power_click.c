#include <assert.h>
#include <stdio.h>

#include "gato.h"

static Flash *flashed;
static PowerPanel *drawn;
static int flash_count;
static int draw_count;

void flash_button(Flash *flash)
{
  flashed = flash;
  flash_count++;
}

void draw_power_buttons(PowerPanel *power)
{
  drawn = power;
  draw_count++;
}

static void reset_records(void)
{
  flashed = 0;
  drawn = 0;
  flash_count = 0;
  draw_count = 0;
}

int main(void)
{
  static Sub sub;
  Point point;

  sub_settings.diesel_depth = 5;
  sub.depth.value = 4000;
  sub.fuel.value = 100;
  sub.battery.value = 900000;
  game_status.damaged_systems[SYS_ENGINE_ROOM] = SYSTEM_INTACT;
  game_status.damaged_systems[SYS_BATTERY] = SYSTEM_INTACT;

  reset_records();
  point.v = 71;
  point.h = 0;
  click_power_buttons(&sub,&point);
  assert(sub.power.mode == PROP_DIESEL);
  assert(sub.power_flash.kind == FLASH_ON);
  assert(flash_count == 1 && flashed == &sub.power_flash);
  assert(draw_count == 1 && drawn == &sub.power);

  reset_records();
  point.v = 47;
  click_power_buttons(&sub,&point);
  assert(sub.power.mode == PROP_ELECTRIC);
  assert(sub.power_flash.kind == FLASH_OFF && flash_count == 1);

  reset_records();
  point.v = 59;
  click_power_buttons(&sub,&point);
  assert(sub.power.mode == PROP_OFF);
  assert(sub.power_flash.kind == FLASH_OFF && flash_count == 1);

  reset_records();
  sub.power.mode = PROP_OFF;
  game_status.damaged_systems[SYS_ENGINE_ROOM] = SYSTEM_DAMAGED;
  point.v = 71;
  click_power_buttons(&sub,&point);
  assert(sub.power.mode == PROP_OFF && flash_count == 0);
  assert(draw_count == 1);

  puts("Mac propulsion-click tests passed");
  return 0;
}
