/* Submarine tender resupply recovered from Macintosh CODE12. */

#include "gato.h"

static SoundRecord16 snd_pump = {
  0x00,0x0e,0xff,0xff,0x05,0x6f,0x00,0x25,
  0x00,0x03,0x00,0x00,0x00,0x00,0x00,0x00
};

void tender_resupply(GameState *game)
{
  Sub *sub;
  short system;
  long old_torpedoes;
  long new_torpedoes;

  sub = &game->sub;
  SetPort(gauge_port);

  while (sub->fuel.value < 390000L) {
    sub->fuel.value += 10000L;
    play_sound(snd_pump,true);
    update_level_readout(&sub->fuel);
    delay_ticks(500L);
  }
  sub->fuel.value = 400000L;
  update_level_readout(&sub->fuel);

  while (sub->battery.value < 990000L) {
    sub->battery.value += 10000L;
    play_sound(snd_pump,true);
    update_level_readout(&sub->battery);
    delay_ticks(250L);
  }
  sub->battery.value = 1000000L;
  update_level_readout(&sub->battery);

  sub->power_flash.kind = FLASH_OFF;
  flash_button(&sub->power_flash);
  for (system = 0; system < DAMAGE_SYSTEM_COUNT; system++) {
    game_status.damaged_systems[system] = SYSTEM_INTACT;
    draw_damage_panel(sub,system);
  }
  sub_condition.hull_damage = 0;

  old_torpedoes = sub->tube_panel.torpedoes;
  loadout_dialog(game);
  new_torpedoes = sub->tube_panel.torpedoes;
  sub->tube_panel.torpedoes = old_torpedoes;
  sub->damage_flash.kind = FLASH_OFF;
  if (sub->ships[0].next_waypoint == 0) {
    sub->ships[0].next_waypoint = 1;
  }

  PurgeMem(0x800000L);
  CompactMem(0x800000L);
  redraw_all(game);
  UnloadSeg(redraw_all);

  SetPort(gauge_port);
  while (sub->tube_panel.torpedoes < new_torpedoes) {
    sub->tube_panel.torpedoes++;
    play_sound(snd_pump,true);
    draw_torpedo_count(&sub->tube_panel);
    delay_ticks(350L);
  }
  sub->tube_panel.torpedoes = new_torpedoes;
  draw_torpedo_count(&sub->tube_panel);
  EnableItem(special_menu,5);
}
