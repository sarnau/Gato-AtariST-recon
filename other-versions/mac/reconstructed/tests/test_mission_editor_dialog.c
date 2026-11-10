#include <assert.h>
#include <stdio.h>

#include "gato.h"

static MissionHeader disk_header;
static MissionHeader written_header;
static short written_mission;
static int write_count;
static short modal_items[16];
static short modal_count;
static short modal_index;
static short current_item;
static short control_values[64];
static short control_hilites[64];
static char item_text[64][256];
static int dispose_count;
static int line_count;

static void clear_state(void)
{
  short item;
  short index;

  write_count = 0;
  written_mission = 0;
  modal_count = 0;
  modal_index = 0;
  dispose_count = 0;
  line_count = 0;
  for (item = 0; item < 64; ++item) {
    control_values[item] = -1;
    control_hilites[item] = -1;
    for (index = 0; index < 256; ++index) {
      item_text[item][index] = 0;
    }
  }
  for (item = 0; item < 21; ++item) {
    chart_quadrant_available[item] = false;
  }
}

void read_mission_header(MissionHeader *header,short mission_number)
{
  (void)mission_number;
  *header = disk_header;
}

void write_mission_header(MissionHeader *header,short mission_number)
{
  written_header = *header;
  written_mission = mission_number;
  ++write_count;
}

DialogPtr GetNewDialog(short resource_id,void *storage,WindowPtr behind)
{
  (void)storage;
  assert(resource_id == 5010);
  assert(behind == (WindowPtr)-1L);
  return (DialogPtr)1;
}

void SetPort(GrafPtr port) { assert(port == (GrafPtr)1); }
void PenPat(const Pattern pattern)
{
  assert(pattern == gray_pattern || pattern == black_pattern);
}
void MoveTo(short h,short v) { assert(h == 35 && v == 296); }
void LineTo(short h,short v)
{
  assert(h == 247 && v == 296);
  ++line_count;
}
void DisposDialog(DialogPtr dialog)
{
  assert(dialog == (DialogPtr)1);
  ++dispose_count;
}

void ModalDialog(void *filter_proc,short *item_hit)
{
  (void)filter_proc;
  assert(modal_index < modal_count);
  *item_hit = modal_items[modal_index++];
}

void GetDItem(DialogPtr dialog,short item,short *kind,Handle *item_handle,
              Rect *box)
{
  assert(dialog == (DialogPtr)1);
  current_item = item;
  *kind = 0;
  *item_handle = (Handle)1;
  box->top = box->left = box->bottom = box->right = 0;
}

void SetCtlValue(Handle control,short value)
{
  (void)control;
  control_values[current_item] = value;
}

void HiliteControl(Handle control,short state)
{
  (void)control;
  control_hilites[current_item] = state;
}

void SetIText(Handle item_handle,char *text)
{
  short index;
  short length;

  (void)item_handle;
  length = (unsigned char)text[0];
  for (index = 0; index <= length; ++index) {
    item_text[current_item][index] = text[index];
  }
}

void GetIText(Handle item_handle,char *text)
{
  short index;
  short length;

  (void)item_handle;
  length = (unsigned char)item_text[current_item][0];
  for (index = 0; index <= length; ++index) {
    text[index] = item_text[current_item][index];
  }
}

char *CtoPStr(char *text)
{
  short length;
  short index;

  length = 0;
  while (text[length]) {
    ++length;
  }
  for (index = length; index > 0; --index) {
    text[index] = text[index - 1];
  }
  text[0] = (char)length;
  return text;
}

char *PtoCStr(char *text)
{
  short length;
  short index;

  length = (unsigned char)text[0];
  for (index = 0; index < length; ++index) {
    text[index] = text[index + 1];
  }
  text[length] = 0;
  return text;
}

void strcpy(char *destination,const char *source)
{
  while ((*destination++ = *source++) != 0) {
  }
}

static void set_c_string(char *destination,const char *source)
{
  strcpy(destination,source);
}

static void test_control_groups(void)
{
  MissionHeader mission = {0};

  clear_state();
  mission.category = MISSION_DESTROY;
  mission.target_quadrant = 4;
  mission.required = 2;
  mission.ship_count = 3;
  mission.hours = 30;
  update_mission_editor_controls(&mission,(DialogPtr)1);
  assert(control_values[5] == true);
  assert(control_values[11] == false);
  assert(control_values[37] == true);
  assert(control_values[30] == true);
  assert(control_values[46] == true);
  assert(control_hilites[36] == MAC_CONTROL_ACTIVE);
  assert(control_hilites[8] == MAC_CONTROL_INACTIVE);

  clear_state();
  mission.category = MISSION_RESCUE;
  mission.target_quadrant = 3;
  mission.required = 2;
  chart_quadrant_available[2] = true;
  chart_quadrant_available[19] = true;
  update_mission_editor_controls(&mission,(DialogPtr)1);
  assert(mission.target_quadrant == 19);
  assert(control_values[6] == true);
  assert(control_values[26] == true);
  assert(control_values[37] == false);
  assert(control_hilites[9] == MAC_CONTROL_ACTIVE);
  assert(control_hilites[10] == MAC_CONTROL_INACTIVE);
  assert(control_hilites[36] == MAC_CONTROL_INACTIVE);

  clear_state();
  mission.category = MISSION_MINE;
  mission.target_quadrant = 10;
  mission.required = 4;
  update_mission_editor_controls(&mission,(DialogPtr)1);
  assert(control_values[7] == true);
  assert(control_values[17] == true);
  assert(control_values[39] == true);
  assert(control_hilites[36] == MAC_CONTROL_ACTIVE);
  assert(control_hilites[8] == MAC_CONTROL_ACTIVE);
}

static void test_edit_and_continue(void)
{
  sbyte result;

  clear_state();
  set_c_string(disk_header.orders,"Original orders");
  disk_header.category = MISSION_DESTROY;
  disk_header.target_quadrant = 2;
  disk_header.required = 1;
  disk_header.ship_count = 1;
  disk_header.hours = 15;
  chart_quadrant_available[2] = true;
  modal_items[0] = 7;
  modal_items[1] = 12;
  modal_items[2] = 30;
  modal_items[3] = 38;
  modal_items[4] = 46;
  modal_items[5] = 3;
  modal_count = 6;

  result = edit_mission_dialog(0,14);
  assert(result == 3);
  assert(write_count == 1 && written_mission == 14);
  assert(written_header.category == MISSION_MINE);
  assert(written_header.target_quadrant == 5);
  assert(written_header.ship_count == 3);
  assert(written_header.required == 3);
  assert(written_header.hours == 30);
  assert(dispose_count == 1 && line_count == 1);
}

static void test_cancel(void)
{
  clear_state();
  disk_header.category = MISSION_DESTROY;
  disk_header.target_quadrant = 2;
  disk_header.required = 1;
  disk_header.ship_count = 1;
  disk_header.hours = 15;
  modal_items[0] = 2;
  modal_count = 1;
  assert(edit_mission_dialog(0,9) == 0);
  assert(write_count == 0);
  assert(dispose_count == 1);
}

int main(void)
{
  test_control_groups();
  test_edit_and_continue();
  test_cancel();
  puts("Mac mission-editor-dialog tests passed");
  return 0;
}
