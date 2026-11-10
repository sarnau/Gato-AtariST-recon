#include <assert.h>

#include "gato.h"

static short modal_items[6];
static short modal_index;
static short dialog_id;
static short dispose_count;
static short control_count;
static short control_items[8];
static short control_values[8];
static short start_count;
static short started_mission;
static GameState *started_game;
static short alert_count;

DialogPtr GetNewDialog(short resource_id,void *storage,WindowPtr behind)
{
  static char dialog_storage;

  assert(storage == 0);
  assert(behind == (WindowPtr)-1L);
  dialog_id = resource_id;
  return (DialogPtr)&dialog_storage;
}

void ModalDialog(void *filter_proc,short *item_hit)
{
  assert(filter_proc == 0);
  *item_hit = modal_items[modal_index++];
}

void DisposDialog(DialogPtr dialog)
{
  assert(dialog != 0);
  ++dispose_count;
}

void set_dialog_control_value(void *dialog,short item,short value)
{
  assert(dialog != 0);
  control_items[control_count] = item;
  control_values[control_count] = value;
  ++control_count;
}

void start_mission(GameState *game,short mission_number)
{
  started_game = game;
  started_mission = mission_number;
  ++start_count;
}

void alert(char *text)
{
  assert(text[0] == 'Y');
  ++alert_count;
}

static void reset_case(void)
{
  short index;

  for (index = 0; index < SHIP_NAME_COUNT; ++index)
    ship_name_usage[index] = 0;
  modal_index = dialog_id = dispose_count = control_count = 0;
  start_count = started_mission = alert_count = 0;
  started_game = 0;
}

int main(void)
{
  GameState game;
  short index;

  reset_case();
  modal_items[0] = 2;
  assert(extra_missions_dialog(&game) == false);
  assert(dialog_id == 5610 && dispose_count == 1);
  assert(control_count == 1);
  assert(control_items[0] == 4 && control_values[0] == true);
  assert(start_count == 0);

  reset_case();
  modal_items[0] = 4;
  modal_items[1] = 7;
  modal_items[2] = 1;
  assert(extra_missions_dialog(&game) == true);
  assert(modal_index == 3 && dispose_count == 1);
  assert(control_count == 3);
  assert(control_items[0] == 4 && control_values[0] == true);
  assert(control_items[1] == 4 && control_values[1] == false);
  assert(control_items[2] == 7 && control_values[2] == true);
  assert(start_count == 1 && started_game == &game);
  assert(started_mission == 14);

  reset_case();
  for (index = 0; index < 80; ++index)
    ship_name_usage[index] = 1;
  assert(extra_missions_dialog(&game) == false);
  assert(alert_count == 1 && dialog_id == 0);
  assert(dispose_count == 0 && start_count == 0);
  return 0;
}
