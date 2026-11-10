/* Difficulty settings dialogs recovered from Macintosh CODE5. */

#include "gato.h"

bool sub_settings_dialog(void)
{
  SubSettings settings;
  DialogPtr dialog;
  short item;
  long index;
  short group;

  settings = sub_settings;
  dialog = GetNewDialog(DIALOG_SUB_SETTINGS,0,(WindowPtr)-1L);
  for (index = 0; index < 11; index++) {
    set_dialog_control_value(dialog,
      (short)(index * 3 + ((sbyte *)&sub_settings)[index] + 2),true);
  }

  for (;;) {
    ModalDialog(0,&item);
    if (item == 1) {
      sub_settings = settings;
      DisposDialog(dialog);
      return true;
    }
    if (item == 2) {
      DisposDialog(dialog);
      return false;
    }

    group = (short)(item / 3);
    set_dialog_control_value(dialog,(short)(group * 3),false);
    set_dialog_control_value(dialog,(short)(group * 3 + 1),false);
    set_dialog_control_value(dialog,(short)(group * 3 + 2),false);
    set_dialog_control_value(dialog,item,true);
    ((sbyte *)&settings)[group - 1] = (sbyte)(item % 3 + 1);
  }
}

void update_ship_settings_controls(void *dialog,short selected_ship,
                                   ShipSettings *settings)
{
  short item;
  short index;

  for (item = 3; item < 8; item++) {
    set_dialog_control_value(dialog,item,false);
  }
  for (item = 14; item < 24; item++) {
    set_dialog_control_value(dialog,item,false);
  }

  set_dialog_control_value(dialog,selected_ship,true);
  index = selected_ship - 3;
  set_dialog_control_value(dialog,
    (short)(settings->battle_speed[index] / 5 + 11),true);
  set_dialog_control_value(dialog,20,settings->aggressive[index]);
  set_dialog_control_value(dialog,
    (short)(settings->hull_hardness[index] + 20),true);
}

bool ship_settings_dialog(GameState *game)
{
  ShipSettings settings;
  DialogPtr dialog;
  short item;
  long selected_class;
  long ship;

  selected_class = 0;
  settings = ship_settings;
  dialog = GetNewDialog(DIALOG_SHIP_SETTINGS,0,(WindowPtr)-1L);
  SetPort(dialog);
  PenPat(gray_pattern);
  MoveTo(10,86);
  LineTo(420,86);
  PenPat(white_pattern);

  set_dialog_control_value(dialog,
    (short)(settings.cruise_speed / 8 + 7),true);
  set_dialog_control_value(dialog,(short)(settings.turn_rate + 10),true);
  update_ship_settings_controls(dialog,3,&settings);

  for (;;) {
    ModalDialog(0,&item);
    if (item == 1) {
      ship_settings = settings;
      for (ship = 1; ship <= game->sub.mission.ship_count; ship++) {
        game->sub.ships[ship].speed =
          settings.battle_speed[game->sub.ships[ship].ship_class];
      }
      DisposDialog(dialog);
      return true;
    }
    if (item == 2) {
      DisposDialog(dialog);
      return false;
    }
    if (item >= 3 && item <= 7) {
      selected_class = item - 3;
      update_ship_settings_controls(dialog,item,&settings);
    }
    else if (item >= 8 && item <= 10) {
      set_dialog_control_value(dialog,8,false);
      set_dialog_control_value(dialog,9,false);
      set_dialog_control_value(dialog,10,false);
      set_dialog_control_value(dialog,item,true);
      settings.cruise_speed = (sbyte)((item - 7) * 8);
    }
    else if (item >= 11 && item <= 13) {
      set_dialog_control_value(dialog,11,false);
      set_dialog_control_value(dialog,12,false);
      set_dialog_control_value(dialog,13,false);
      set_dialog_control_value(dialog,item,true);
      settings.turn_rate = (sbyte)(item - 10);
    }
    else if (item >= 14 && item <= 19) {
      set_dialog_control_value(dialog,14,false);
      set_dialog_control_value(dialog,15,false);
      set_dialog_control_value(dialog,16,false);
      set_dialog_control_value(dialog,17,false);
      set_dialog_control_value(dialog,18,false);
      set_dialog_control_value(dialog,19,false);
      set_dialog_control_value(dialog,item,true);
      settings.battle_speed[selected_class] = (byte)((item - 11) * 5);
    }
    else if (item == 20) {
      settings.aggressive[selected_class] =
        settings.aggressive[selected_class] == 0 ? 0xff : 0;
      set_dialog_control_value(dialog,20,
        settings.aggressive[selected_class]);
    }
    else if (item >= 21 && item <= 23) {
      set_dialog_control_value(dialog,21,false);
      set_dialog_control_value(dialog,22,false);
      set_dialog_control_value(dialog,23,false);
      set_dialog_control_value(dialog,item,true);
      settings.hull_hardness[selected_class] = (byte)(item - 20);
    }
  }
}
