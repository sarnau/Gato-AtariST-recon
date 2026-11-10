/* Subsystem damage state changes recovered from Macintosh CODE1. */

#include "gato.h"

void damage_subsystem(Sub *sub,DamageSystem system)
{
  if (game_status.damaged_systems[system] != SYSTEM_INTACT)
    return;

  play_sound(snd_damage,true);
  game_status.damaged_systems[system] = SYSTEM_DAMAGED;
  sub_condition.hull_damage += system + 1;
  if (sub_condition.hull_damage > 50)
    game_status.sub_afloat = SUB_LOST;

  switch (system) {
  case SYS_PERISCOPE:
    sub->periscope.up = PERISCOPE_DOWN;
    SetPort(view_window);
    FillRect(&view_rect,gray_pattern);
    break;
  case SYS_AFT_TORPEDO:
    sub->tube_panel.bow_open = DOORS_CLOSED;
    break;
  case SYS_FORWARD_TORPEDO:
    sub->tube_panel.stern_open = DOORS_CLOSED;
    break;
  case SYS_RADIO:
    DisableItem(special_menu,5);
    break;
  case SYS_BATTERY:
    if (sub->power.mode == PROP_ELECTRIC) {
      sub->power.mode = PROP_OFF;
      draw_power_buttons(&sub->power);
    }
    break;
  case SYS_ENGINE_ROOM:
    if (sub->power.mode == PROP_DIESEL) {
      sub->power.mode = PROP_OFF;
      draw_power_buttons(&sub->power);
    }
    break;
  default:
    break;
  }
  draw_damage_panel(sub,system);
}
