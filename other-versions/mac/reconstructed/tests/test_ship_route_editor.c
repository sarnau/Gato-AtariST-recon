#include <assert.h>
#include <stdio.h>

#include "gato.h"

static bool point_in_land;
static bool dialog_selected;
static bool dialog_event;
static short selected_item;
static short controls[16];
static short beep_count;
static short line_count;
static short dot_count;
static short write_count;
static short written_mission;
static short written_slot;
static ShipSlot written_ship;
static short dispose_count;

static void clear_state(void)
{
  short item;

  point_in_land = false;
  dialog_selected = false;
  dialog_event = false;
  selected_item = 0;
  beep_count = line_count = dot_count = write_count = dispose_count = 0;
  for (item = 0; item < 16; ++item) {
    controls[item] = -1;
  }
}

void set_dialog_control_value(void *dialog,short item,short value)
{
  assert(dialog == (void *)2);
  controls[item] = value;
}

void SetPort(GrafPtr port)
{
  assert(port == chart_port || port == (GrafPtr)2);
}
void PenMode(short mode) { assert(mode == 8); }
void TextMode(short mode) { assert(mode == 8); }
void GlobalToLocal(Point *point) { (void)point; }
Boolean PtInRgn(Point point,RgnHandle region)
{
  (void)point;
  assert(region == land_region);
  return point_in_land;
}
void LineTo(short h,short v)
{
  (void)h;
  (void)v;
  ++line_count;
}
void MoveTo(short h,short v)
{
  assert((h == 48 && v == 106) || (h == 104 && v == 99));
}
void SysBeep(short duration)
{
  assert(duration == 10);
  ++beep_count;
}
void draw_dot(short h,short v)
{
  (void)h;
  (void)v;
  ++dot_count;
}
void draw_string(char *text) { (void)text; }
void integer_to_string(int value,char *buffer)
{
  buffer[0] = (char)('0' + value);
  buffer[1] = 0;
}

Boolean DialogSelect(EventRecord *event,DialogPtr *dialog,short *item_hit)
{
  (void)event;
  *dialog = (DialogPtr)2;
  *item_hit = selected_item;
  return dialog_selected;
}

void write_ship_slot(ShipSlot *ship,short mission_number,short slot)
{
  written_ship = *ship;
  written_mission = mission_number;
  written_slot = slot;
  ++write_count;
}

void PurgeMem(MacLong bytes_needed) { assert(bytes_needed == 0x800000L); }
MacLong CompactMem(MacLong bytes_needed)
{
  assert(bytes_needed == 0x800000L);
  return 0;
}
DialogPtr GetNewDialog(short resource_id,void *storage,WindowPtr behind)
{
  (void)storage;
  assert(resource_id == 5710);
  assert(behind == (WindowPtr)-1L);
  return (DialogPtr)2;
}
void SystemTask(void) {}
Boolean GetNextEvent(short mask,EventRecord *event)
{
  assert(mask == MAC_EVERY_EVENT);
  event->what = 0;
  return true;
}
Boolean IsDialogEvent(EventRecord *event)
{
  (void)event;
  return dialog_event;
}
short FindWindow(Point point,WindowPtr *window)
{
  (void)point;
  *window = chart_port;
  return MAC_IN_CONTENT;
}
void SystemClick(EventRecord *event,WindowPtr window)
{
  (void)event;
  (void)window;
}
void DisposDialog(DialogPtr dialog)
{
  assert(dialog == (DialogPtr)2);
  ++dispose_count;
}

static void test_route_click(void)
{
  ShipSlot ship = {0};
  EventRecord event = {0};
  sbyte current_ship;

  clear_state();
  chart_port = (GrafPtr)1;
  land_region = (RgnHandle)3;
  current_ship = 2;
  event.where.h = 100;
  event.where.v = 50;
  handle_ship_route_click(&ship,&event,&current_ship,(DialogPtr)2);
  assert(dot_count == 1 && line_count == 1 && beep_count == 0);
  assert(ship.waypoint_count == 1);
  assert(ship.waypoint_x[1] == 82L * 909L);
  assert(ship.waypoint_y[1] == 50L * 909L);
  assert(controls[5] == false);

  point_in_land = true;
  handle_ship_route_click(&ship,&event,&current_ship,(DialogPtr)2);
  assert(ship.waypoint_count == 1 && line_count == 1);

  point_in_land = false;
  ship.waypoint_count = WAYPOINT_COUNT;
  handle_ship_route_click(&ship,&event,&current_ship,(DialogPtr)2);
  assert(beep_count == 1 && ship.waypoint_count == WAYPOINT_COUNT);
}

static void test_dialog_items(void)
{
  ShipSlot ship = {0};
  EventRecord event = {0};
  sbyte current_ship;

  clear_state();
  dialog_selected = true;
  selected_item = 9;
  handle_ship_editor_dialog_event(&ship,&event,&current_ship,(DialogPtr)2,
                                  2,14);
  assert(ship.ship_class == TROOP_CARRIER);
  assert(controls[6] == false && controls[9] == true);

  ship.waypoint_count = 4;
  selected_item = 5;
  handle_ship_editor_dialog_event(&ship,&event,&current_ship,(DialogPtr)2,
                                  2,14);
  assert(ship.loop_waypoint == 4 && controls[5] == true);

  current_ship = 1;
  selected_item = 1;
  assert(!handle_ship_editor_dialog_event(&ship,&event,&current_ship,
                                          (DialogPtr)2,2,14));
  assert(write_count == 1 && written_mission == 14 && written_slot == 1);
  assert(written_ship.waypoint_count == 4);
  assert(current_ship == 2);
  assert(ship.waypoint_count == 0 && ship.loop_waypoint == 1);
  assert(ship.ship_class == PT_BOAT);
  assert(handle_ship_editor_dialog_event(&ship,&event,&current_ship,
                                         (DialogPtr)2,2,14));
  assert(write_count == 1);
}

static void test_editor_entry(void)
{
  clear_state();
  chart_port = (GrafPtr)1;
  dialog_event = true;
  dialog_selected = true;
  selected_item = 1;
  edit_mission_ships(0,1,7);
  assert(dispose_count == 1);
  assert(write_count == 0);
}

int main(void)
{
  test_route_click();
  test_dialog_items();
  test_editor_entry();
  puts("Mac ship-route-editor tests passed");
  return 0;
}
