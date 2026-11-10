/* Damage-panel indicators recovered from Macintosh CODE1. */

#include "gato.h"

static void draw_broken_gauge(short left,short right)
{
  Rect destination;

  SetRect(&destination,left,16,right,80);
  SetPort(gauge_port);
  DrawPicture(GetPicture(PICTURE_CRACKED_GAUGE),&destination);
}

void draw_damage_panel(Sub *sub,DamageSystem system)
{
  Rect lamp;
  bool linked_controls;
  bool controls_intact;

  switch (system) {
  case SYS_PERISCOPE:       SetRect(&lamp,17,63,23,69); break;
  case SYS_CONTROL_ROOM:    SetRect(&lamp,17,87,23,93); break;
  case SYS_RADAR:           SetRect(&lamp,115,63,121,69); break;
  case SYS_SPEED_GAUGE:
    SetRect(&lamp,17,51,23,57);
    if (game_status.damaged_systems[system] != SYSTEM_INTACT)
      draw_broken_gauge(84,148);
    break;
  case SYS_DEPTH_GAUGE:
    SetRect(&lamp,17,51,23,57);
    if (game_status.damaged_systems[system] != SYSTEM_INTACT)
      draw_broken_gauge(11,75);
    break;
  case SYS_HEADING_GAUGE:
    SetRect(&lamp,17,51,23,57);
    if (game_status.damaged_systems[system] != SYSTEM_INTACT)
      draw_broken_gauge(157,221);
    break;
  case SYS_AFT_TORPEDO:     SetRect(&lamp,115,99,121,105); break;
  case SYS_FORWARD_TORPEDO: SetRect(&lamp,17,99,23,105); break;
  case SYS_RADIO:           SetRect(&lamp,115,87,121,93); break;
  case SYS_FUEL_TANK:       SetRect(&lamp,17,75,23,81); break;
  case SYS_BATTERY:         SetRect(&lamp,115,75,121,81); break;
  case SYS_ENGINE_ROOM:     SetRect(&lamp,115,51,121,57); break;
  case SYS_RUDDER:
  case SYS_DIVE_PLANES:     SetRect(&lamp,17,51,23,57); break;
  }

  linked_controls = system == SYS_SPEED_GAUGE ||
                    system == SYS_DEPTH_GAUGE ||
                    system == SYS_HEADING_GAUGE ||
                    system == SYS_RUDDER || system == SYS_DIVE_PLANES;
  controls_intact =
      game_status.damaged_systems[SYS_SPEED_GAUGE] == SYSTEM_INTACT &&
      game_status.damaged_systems[SYS_DEPTH_GAUGE] == SYSTEM_INTACT &&
      game_status.damaged_systems[SYS_HEADING_GAUGE] == SYSTEM_INTACT &&
      game_status.damaged_systems[SYS_RUDDER] == SYSTEM_INTACT &&
      game_status.damaged_systems[SYS_DIVE_PLANES] == SYSTEM_INTACT;

  SetPort(damage_port);
  if (game_status.damaged_systems[system] == SYSTEM_INTACT &&
      (!linked_controls || controls_intact)) {
    FillOval(&lamp,white_pattern);
  }
  else {
    FillOval(&lamp,black_pattern);
    sub->damage_flash.kind = FLASH_ON;
    flash_button(&sub->damage_flash);
  }
}
