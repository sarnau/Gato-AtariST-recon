/* Torpedo/mine loadout dialog recovered from Macintosh CODE12. */

#include "gato.h"

bool loadout_dialog(GameState *game)
{
  DialogPtr dialog;
  short selected;
  short item;

  selected = 4;
  dialog = GetNewDialog(DIALOG_LOADOUT,0,(WindowPtr)-1);
  set_dialog_control_value(dialog,selected,true);
  for (;;) {
    ModalDialog(0,&item);
    if (item == 1) {
      DisposDialog(dialog);
      game->sub.mines = (selected - 4) * 2;
      game->sub.tube_panel.torpedoes = 28 - selected;
      return true;
    }
    if (item == 2) {
      DisposDialog(dialog);
      return false;
    }
    if (item >= 4 && item <= 13 && item != selected) {
      set_dialog_control_value(dialog,selected,false);
      set_dialog_control_value(dialog,item,true);
      selected = item;
    }
  }
}
