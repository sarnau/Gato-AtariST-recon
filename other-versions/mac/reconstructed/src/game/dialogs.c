/* Save/load and new-game dialogs recovered from Macintosh CODE6. */

#include "gato.h"

bool save_load_dialog(GameState *game,short slot)
{
  char slot_text[8];
  DialogPtr dialog;
  short item;
  bool loaded;

  loaded = false;
  integer_to_string(slot,slot_text);
  dialog = GetNewDialog(DIALOG_SAVE_LOAD,0,(WindowPtr)-1L);
  ParamText(CtoPStr(slot_text),0,0,0);
  PtoCStr(slot_text);
  ModalDialog(0,&item);
  if (item == 1) {
    load_game(game,slot);
    loaded = true;
  }
  else if (item == 3) {
    save_game(game,slot);
  }
  DisposDialog(dialog);
  return loaded;
}

bool confirm_new_game(GameState *game)
{
  DialogPtr dialog;
  short item;
  bool confirmed;

  confirmed = false;
  dialog = GetNewDialog(DIALOG_NEW_GAME,0,(WindowPtr)-1L);
  ModalDialog(0,&item);
  if (item == 1) {
    PurgeMem(0x800000L);
    CompactMem(0x800000L);
    load_game(game,0);
    confirmed = true;
    DisableItem(reports_menu,4);
  }
  DisposDialog(dialog);
  return confirmed;
}

