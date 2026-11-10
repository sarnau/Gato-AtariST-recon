#include <assert.h>
#include <stdio.h>

#include "gato.h"

static short modal_items[16];
static int modal_count;
static int modal_index;
static int dispose_count;
static short dialog_id;
static int control_count;
static int line_count;

static void set_items(short *items,int count)
{
  int i;

  for (i = 0; i < count; i++) {
    modal_items[i] = items[i];
  }
  modal_count = count;
  modal_index = 0;
}

DialogPtr GetNewDialog(short resource_id,void *storage,WindowPtr behind)
{
  assert(resource_id == 5110 || resource_id == 5210);
  assert(storage == 0);
  assert(behind == (WindowPtr)-1L);
  dialog_id = resource_id;
  return (DialogPtr)&dialog_id;
}

void ModalDialog(void *filter_proc,short *item_hit)
{
  assert(filter_proc == 0);
  assert(modal_index < modal_count);
  *item_hit = modal_items[modal_index++];
}

void DisposDialog(DialogPtr dialog)
{
  assert(dialog == (DialogPtr)&dialog_id);
  dispose_count++;
}

void set_dialog_control_value(void *dialog,short item,short value)
{
  assert(dialog == (void *)&dialog_id);
  assert(item >= 3 && item <= 35);
  assert(value == 0 || value == 0xff);
  control_count++;
}

void SetPort(GrafPtr port) { assert(port == (GrafPtr)&dialog_id); }
void PenPat(const Pattern pattern)
{
  assert(pattern == gray_pattern || pattern == white_pattern);
}
void MoveTo(short h,short v) { assert(h == 10 && v == 86); }
void LineTo(short h,short v)
{
  assert(h == 420 && v == 86);
  line_count++;
}

int main(void)
{
  GameState game = { 0 };
  short sub_accept[] = { 7,1 };
  short sub_cancel[] = { 2 };
  short ship_accept[] = { 7,19,20,23,10,13,1 };
  short ship_cancel[] = { 2 };
  int i;

  for (i = 0; i < 11; i++) {
    ((sbyte *)&sub_settings)[i] = 1;
  }
  set_items(sub_accept,2);
  assert(sub_settings_dialog() == true);
  assert(sub_settings.turn_rate == 2);
  assert(dispose_count == 1);

  set_items(sub_cancel,1);
  assert(sub_settings_dialog() == false);
  assert(sub_settings.turn_rate == 2);
  assert(dispose_count == 2);

  ship_settings.turn_rate = 2;
  ship_settings.cruise_speed = 16;
  for (i = 0; i < 5; i++) {
    ship_settings.battle_speed[i] = (byte)(15 + i * 5);
    ship_settings.aggressive[i] = 0;
    ship_settings.hull_hardness[i] = 1;
  }
  game.sub.mission.ship_count = 2;
  game.sub.ships[1].ship_class = DESTROYER;
  game.sub.ships[2].ship_class = TANKER;
  set_items(ship_accept,7);
  assert(ship_settings_dialog(&game) == true);
  assert(ship_settings.turn_rate == 3);
  assert(ship_settings.cruise_speed == 24);
  assert(ship_settings.battle_speed[TANKER] == 40);
  assert(ship_settings.aggressive[TANKER] == 0xff);
  assert(ship_settings.hull_hardness[TANKER] == 3);
  assert(game.sub.ships[1].speed == 20);
  assert(game.sub.ships[2].speed == 40);
  assert(line_count == 1);

  set_items(ship_cancel,1);
  assert(ship_settings_dialog(&game) == false);
  assert(dispose_count == 4);
  assert(line_count == 2);
  assert(control_count > 0);

  puts("Mac settings-dialog tests passed");
  return 0;
}
