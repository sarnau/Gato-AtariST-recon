/* Surface-ship acoustic, visual, and tender detection from CODE1:41F2. */

#include "gato.h"

void ship_detect_sub(ShipSlot *ship,Sub *sub,GameState *game)
{
  long horizontal_distance;
  long combined_distance;
  long engine_factor;
  long engine_noise;
  short random_value;
  long detection_score;
  long visibility;
  long speed_noise;

  if (ship->ship_class == SUB_TENDER)
    return;

  horizontal_distance =
      distance(game->sub.ships[0].x10,game->sub.ships[0].y10,
               ship->x10,ship->y10);
  if (horizontal_distance < 2000 && game->sub.ships[0].hit_points > 0) {
    game_status.last_known_x = game->sub.ships[0].x10;
    game_status.last_known_y = game->sub.ships[0].y10;
    game_status.detection = 18000;
    mission_progress.tender_alert = 1;
    game_status.last_known_depth = 0;

    if (horizontal_distance < 200) {
      game->sub.ships[0].hit_points = 0;
      DisableItem(special_menu,5);
      mission_progress.tender_alert = 0;
      game_status.detection = 0;
      radio_message_box("MAYDAY... MAYDAY... SUBTENDER UNDER HEAVY ATTACK",
                        true);
      UnloadSeg((ProcPtr)radio_message_box);
    }
    return;
  }

  horizontal_distance =
      distance(sub->x10,sub->y10,ship->x10,ship->y10);
  combined_distance =
      distance(0,0,horizontal_distance,sub->depth.value / 10);
  if (combined_distance > 4500)
    return;

  switch (sub->power.mode) {
  case PROP_DIESEL:
    engine_factor = 2;
    break;
  case PROP_ELECTRIC:
    engine_factor = 1;
    break;
  case PROP_OFF:
  default:
    engine_factor = 0;
    break;
  }

  engine_noise = long_abs(sub->throttle.setting) * engine_factor * 62;
  random_value = Random();
  /* The original performs this bias in a signed 16-bit short. */
  random_value += -32768;
  random_value %= 101;
  detection_score =
      (engine_noise + game_status.level * 20L + random_value) * 4500L /
      combined_distance;

  if (detection_score >= 780) {
    if (game_status.menus_enabled == true) {
      DisableItem(settings_menu,1);
      game_status.time_scale = 1;
      game_status.rapid_sub = false;
      CheckItem(special_menu,1,false);
      DisableItem(special_menu,1);
      DisableItem(mission_menu,1);
      DisableItem(mission_menu,15);
      game_status.menus_enabled = false;
    }
    game_status.detection = 18000;
    game_status.last_known_x = sub->x10;
    game_status.last_known_y = sub->y10;
    mission_progress.tender_alert = 0;
    game_status.last_known_depth = sub->depth.value;
    if (game_status.alarm_cooldown < 1) {
      play_sound(snd_alarm,true);
      game_status.alarm_cooldown = 240;
    }
    return;
  }

  if (horizontal_distance > 2500 || sub->depth.value >= 4500)
    return;

  visibility = 0;
  if (sub->depth.value > 2000 && sub->depth.value <= 5000 &&
      sub->periscope.up != PERISCOPE_DOWN)
    visibility = 200;
  if (sub->depth.value <= 2000)
    visibility = (2000 - sub->depth.value) / 7 + 200;

  speed_noise = sub->speed.value / 28;
  random_value = Random();
  random_value += -32768;
  random_value %= 151;
  detection_score =
      (random_value + speed_noise + visibility +
       game_status.level * 20L) * 2500L / horizontal_distance;
  if (!game_status.daytime)
    detection_score >>= 1;
  if (detection_score < 900)
    return;

  game_status.detection = 18000;
  game_status.last_known_x = sub->x10;
  game_status.last_known_y = sub->y10;
  mission_progress.tender_alert = 0;
  game_status.last_known_depth = sub->depth.value;
  DisableItem(settings_menu,1);
  game_status.time_scale = 1;
  game_status.rapid_sub = false;
  CheckItem(special_menu,1,false);
  DisableItem(special_menu,1);
  DisableItem(mission_menu,1);
  DisableItem(mission_menu,15);
  game_status.menus_enabled = false;
}
