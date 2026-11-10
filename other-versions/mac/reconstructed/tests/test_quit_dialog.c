#include <assert.h>
#include <stdio.h>

#include "gato.h"

static short modal_item;
static short dialog_id;
static int dispose_count;
static int eject_count;
static int reset_count;

DialogPtr GetNewDialog(short resource_id,void *storage,WindowPtr behind)
{
  assert(resource_id == 5003);
  assert(storage == 0);
  assert(behind == (WindowPtr)-1L);
  dialog_id = resource_id;
  return (DialogPtr)&dialog_id;
}

void ModalDialog(void *filter_proc,short *item_hit)
{
  assert(filter_proc == 0);
  *item_hit = modal_item;
}

void DisposDialog(DialogPtr dialog)
{
  assert(dialog == (DialogPtr)&dialog_id);
  dispose_count++;
}

OSErr PBEject(CntrlParam *parameters)
{
  eject_count++;
  assert(parameters->q_link == 0);
  assert(parameters->q_type == 0);
  assert(parameters->io_trap == 0);
  assert(parameters->io_cmd_addr == 0);
  assert(parameters->io_completion == 0);
  assert(parameters->io_result == 0);
  assert(parameters->io_name_ptr == 0);
  assert(parameters->io_vref_num == eject_count);
  assert(parameters->io_cref_num == -5);
  assert(parameters->cs_code == 7);
  return 0;
}

void reset(void)
{
  reset_count++;
}

int main(void)
{
  modal_item = 2;
  quit_dialog();
  assert(dispose_count == 1);
  assert(eject_count == 0);
  assert(reset_count == 0);

  modal_item = 1;
  quit_dialog();
  assert(dispose_count == 2);
  assert(eject_count == 2);
  assert(reset_count == 1);

  puts("Mac quit/eject tests passed");
  return 0;
}
