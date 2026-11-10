#include <assert.h>

#include "gato.h"

static char dialog_storage;
static char control_storage[16];
static short modal_items[8];
static short modal_count;
static short modal_index;
static short control_items[8];
static short control_values[8];
static short control_count;
static short disposed;

DialogPtr GetNewDialog(short resource_id,void *storage,WindowPtr behind)
{
  assert(resource_id == 5510 && storage == 0 && behind == (WindowPtr)-1);
  return (DialogPtr)&dialog_storage;
}
void GetDItem(DialogPtr dialog,short item,short *kind,Handle *control,Rect *box)
{
  assert(dialog == (DialogPtr)&dialog_storage);
  *kind = 0;
  *control = (Handle)&control_storage[item];
  (void)box;
  control_items[control_count] = item;
}
void SetCtlValue(Handle control,short value)
{
  assert(control == (Handle)&control_storage[control_items[control_count]]);
  control_values[control_count++] = value;
}
void ModalDialog(void *filter_proc,short *item)
{
  assert(filter_proc == 0 && modal_index < modal_count);
  *item = modal_items[modal_index++];
}
void DisposDialog(DialogPtr dialog)
{
  assert(dialog == (DialogPtr)&dialog_storage);
  ++disposed;
}

static void reset_dialog(void)
{
  modal_index = 0;
  control_count = 0;
  disposed = 0;
}

int main(void)
{
  GameState game = {0};

  modal_items[0] = 7;
  modal_items[1] = 13;
  modal_items[2] = 1;
  modal_count = 3;
  assert(loadout_dialog(&game) == true);
  assert(disposed == 1);
  assert(game.sub.mines == 18);
  assert(game.sub.tube_panel.torpedoes == 15);
  assert(control_count == 5);
  assert(control_items[0] == 4 && control_values[0] == true);
  assert(control_items[1] == 4 && control_values[1] == false);
  assert(control_items[2] == 7 && control_values[2] == true);
  assert(control_items[3] == 7 && control_values[3] == false);
  assert(control_items[4] == 13 && control_values[4] == true);

  reset_dialog();
  game.sub.mines = 9;
  game.sub.tube_panel.torpedoes = 19;
  modal_items[0] = 2;
  modal_count = 1;
  assert(loadout_dialog(&game) == false);
  assert(disposed == 1);
  assert(game.sub.mines == 9 && game.sub.tube_panel.torpedoes == 19);
  return 0;
}
