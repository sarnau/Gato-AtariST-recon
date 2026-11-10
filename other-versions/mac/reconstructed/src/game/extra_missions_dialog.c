/* Macintosh extra-mission selector from CODE9:1784. */

#include "gato.h"

bool extra_missions_dialog(GameState *game)
{
  DialogPtr dialog;
  short selected;
  short item;
  short index;
  short used_names;

  used_names = 0;
  for (index = 0; index < SHIP_NAME_COUNT; ++index) {
    if (ship_name_usage[index] > 0)
      ++used_names;
  }
  if (used_names > 79) {
    alert("You sunk so many ships, there are not enough to start a new mission. Congratulations ... try a new game at a higher level");
    return false;
  }

  selected = 4;
  dialog = GetNewDialog(DIALOG_EXTRA_MISSIONS,0,(WindowPtr)-1L);
  set_dialog_control_value(dialog,selected,true);
  for (;;) {
    ModalDialog(0,&item);
    if (item == 1) {
      DisposDialog(dialog);
      start_mission(game,selected + 7);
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
