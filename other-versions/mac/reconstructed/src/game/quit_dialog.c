/* Quit confirmation recovered from Macintosh CODE6. */

#include "gato.h"

void quit_dialog(void)
{
  DialogPtr dialog;
  short item;

  dialog = GetNewDialog(DIALOG_QUIT,0,(WindowPtr)-1L);
  ModalDialog(0,&item);
  if (item == 1) {
    DisposDialog(dialog);
    eject_game_disks();
  }
  else if (item == 2) {
    DisposDialog(dialog);
  }
}
