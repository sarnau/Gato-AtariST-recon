#include <assert.h>

#include "gato.h"

static short modal_item;
static short load_calls;
static short save_calls;
static short disposed;
static short disabled_item;
static short new_dialog_id;
static long purged;
static long compacted;

void integer_to_string(int value,char *text)
{
  text[0] = (char)('0' + value);
  text[1] = 0;
}
char *CtoPStr(char *text) { return text; }
char *PtoCStr(char *text) { return text; }
DialogPtr GetNewDialog(short id,void *storage,WindowPtr behind)
{
  (void)storage;
  assert(behind == (WindowPtr)-1L);
  new_dialog_id = id;
  return (DialogPtr)&new_dialog_id;
}
void ParamText(char *a,char *b,char *c,char *d)
{
  assert(a[0] >= '0' && a[0] <= '9');
  assert(b == 0 && c == 0 && d == 0);
}
void ModalDialog(void *filter,short *item)
{
  assert(filter == 0);
  *item = modal_item;
}
void DisposDialog(DialogPtr dialog)
{
  assert(dialog == (DialogPtr)&new_dialog_id);
  ++disposed;
}
void load_game(GameState *game,short slot)
{
  (void)game;
  assert(slot == 0 || slot == 3);
  ++load_calls;
}
void save_game(GameState *game,short slot)
{
  (void)game;
  assert(slot == 3);
  ++save_calls;
}
void DisableItem(MenuHandle menu,short item)
{
  assert(menu == reports_menu);
  disabled_item = item;
}
void PurgeMem(MacLong bytes) { purged = bytes; }
MacLong CompactMem(MacLong bytes) { compacted = bytes; return bytes; }

int main(void)
{
  GameState game = {0};
  char *reports_storage;

  reports_menu = &reports_storage;
  modal_item = 1;
  assert(save_load_dialog(&game,3) == true);
  assert(new_dialog_id == 5000 && load_calls == 1 && disposed == 1);
  modal_item = 3;
  assert(save_load_dialog(&game,3) == false);
  assert(save_calls == 1 && disposed == 2);
  modal_item = 2;
  assert(save_load_dialog(&game,3) == false);
  assert(load_calls == 1 && save_calls == 1);

  modal_item = 1;
  assert(confirm_new_game(&game) == true);
  assert(new_dialog_id == 5001 && load_calls == 2);
  assert(purged == 0x800000L && compacted == 0x800000L);
  assert(disabled_item == 4);
  return 0;
}
