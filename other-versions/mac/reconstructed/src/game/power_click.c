/* Propulsion-mode click handling recovered from Macintosh CODE13:05B4. */

#include "gato.h"

void click_power_buttons(Sub *sub,Point *point)
{
  long diesel_depth;
  int row;

  row = (point->v - 47) / 12;
  switch (row) {
  case 0:
    if (sub->battery.value > 0 &&
        game_status.damaged_systems[SYS_BATTERY] == SYSTEM_INTACT) {
      sub->power.mode = PROP_ELECTRIC;
      sub->power_flash.kind = FLASH_OFF;
      flash_button(&sub->power_flash);
    }
    break;
  case 1:
    sub->power.mode = PROP_OFF;
    sub->power_flash.kind = FLASH_OFF;
    flash_button(&sub->power_flash);
    break;
  case 2:
    diesel_depth = (long)sub_settings.diesel_depth * 1000 + 100;
    if (diesel_depth > sub->depth.value && sub->fuel.value > 0 &&
        game_status.damaged_systems[SYS_ENGINE_ROOM] == SYSTEM_INTACT) {
      sub->power.mode = PROP_DIESEL;
      if (sub->battery.value < 1000000 &&
          game_status.damaged_systems[SYS_BATTERY] == SYSTEM_INTACT) {
        sub->power_flash.kind = FLASH_ON;
        flash_button(&sub->power_flash);
      }
    }
    break;
  }
  draw_power_buttons(&sub->power);
}
