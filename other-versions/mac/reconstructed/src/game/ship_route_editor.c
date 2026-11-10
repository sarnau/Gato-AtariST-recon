/* Graphical mission ship-route editor recovered from Macintosh CODE9. */

#include "gato.h"

#define SHIP_EDITOR_DIALOG 5710
#define SHIP_EDITOR_X_MIN 18
#define SHIP_EDITOR_X_MAX 291
#define SHIP_EDITOR_SCALE 909L


void handle_ship_route_click(ShipSlot *ship,EventRecord *event,
                             sbyte *current_ship,DialogPtr dialog)
{
  char number[10];
  byte waypoint;

  SetPort(chart_port);
  PenMode(8);
  GlobalToLocal(&event->where);
  if (PtInRgn(event->where,land_region)) {
    return;
  }

  if (ship->waypoint_count == 0) {
    draw_dot(event->where.h,event->where.v);
    set_dialog_control_value(dialog,5,true);
  }
  if (ship->waypoint_count == WAYPOINT_COUNT ||
      event->where.h < SHIP_EDITOR_X_MIN ||
      event->where.h > SHIP_EDITOR_X_MAX) {
    SysBeep(10);
  }
  else {
    LineTo(event->where.h,event->where.v);
    waypoint = ++ship->waypoint_count;
    ship->waypoint_x[waypoint] =
        (event->where.h - SHIP_EDITOR_X_MIN) * SHIP_EDITOR_SCALE;
    ship->waypoint_y[waypoint] = event->where.v * SHIP_EDITOR_SCALE;
    set_dialog_control_value(dialog,5,false);
  }

  SetPort(dialog);
  MoveTo(48,106);
  integer_to_string(ship->waypoint_count,number);
  draw_string(number);
  MoveTo(104,99);
  integer_to_string(*current_ship,number);
  draw_string(number);
}


bool handle_ship_editor_dialog_event(ShipSlot *ship,EventRecord *event,
                                     sbyte *current_ship,DialogPtr dialog,
                                     sbyte ship_count,short mission_number)
{
  DialogPtr selected_dialog;
  short item;
  short class_item;
  char number[10];

  if (!DialogSelect(event,&selected_dialog,&item)) {
    return false;
  }

  switch (item) {
  case 1:
    if (ship->waypoint_count > 0) {
      write_ship_slot(ship,mission_number,*current_ship);
    }
    if (*current_ship == ship_count) {
      return true;
    }
    ++*current_ship;
    set_dialog_control_value(dialog,5,true);
    for (class_item = 6; class_item < 11; ++class_item) {
      set_dialog_control_value(dialog,class_item,false);
    }
    set_dialog_control_value(dialog,6,true);
    ship->waypoint_count = 0;
    ship->ship_class = PT_BOAT;
    ship->loop_waypoint = 1;
    SetPort(dialog);
    MoveTo(48,106);
    draw_string("-");
    MoveTo(104,99);
    integer_to_string(*current_ship,number);
    draw_string(number);
    break;

  case 5:
    ship->loop_waypoint = ship->waypoint_count;
    set_dialog_control_value(dialog,5,true);
    break;

  case 6:
  case 7:
  case 8:
  case 9:
  case 10:
    set_dialog_control_value(dialog,ship->ship_class + 6,false);
    ship->ship_class = item - 6;
    set_dialog_control_value(dialog,item,true);
    break;
  }
  return false;
}


void edit_mission_ships(GameState *game,sbyte ship_count,
                        short mission_number)
{
  ShipSlot ship;
  EventRecord event;
  DialogPtr dialog;
  WindowPtr window;
  sbyte current_ship;
  short window_part;
  char number[10];

  (void)game;
  current_ship = 1;
  PurgeMem(0x800000L);
  CompactMem(0x800000L);
  dialog = GetNewDialog(SHIP_EDITOR_DIALOG,0,(WindowPtr)-1L);
  set_dialog_control_value(dialog,6,true);
  ship.waypoint_count = 0;
  ship.ship_class = PT_BOAT;
  ship.loop_waypoint = 1;
  SetPort(dialog);
  TextMode(8);
  MoveTo(48,106);
  draw_string("-");
  MoveTo(104,99);
  integer_to_string(current_ship,number);
  draw_string(number);

  for (;;) {
    PurgeMem(0x800000L);
    CompactMem(0x800000L);
    SystemTask();
    if (!GetNextEvent(MAC_EVERY_EVENT,&event)) {
      continue;
    }
    if (IsDialogEvent(&event)) {
      if (handle_ship_editor_dialog_event(&ship,&event,&current_ship,
                                          dialog,ship_count,
                                          mission_number)) {
        DisposDialog(dialog);
        return;
      }
      continue;
    }

    switch (event.what) {
    case MAC_AUTO_KEY:
    case MAC_KEY_DOWN:
      SysBeep(10);
      break;

    case MAC_MOUSE_DOWN:
      window_part = FindWindow(event.where,&window);
      switch (window_part) {
      case MAC_IN_MENU_BAR:
        SysBeep(10);
        break;
      case MAC_IN_SYSTEM_WINDOW:
        SystemClick(&event,window);
        break;
      case MAC_IN_CONTENT:
        if (window == chart_port) {
          handle_ship_route_click(&ship,&event,&current_ship,dialog);
        }
        else {
          SysBeep(10);
        }
        break;
      }
      break;
    }
  }
}
