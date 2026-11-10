/* Mission-header editor recovered from Macintosh CODE9:05DE-0CE8. */

#include "gato.h"

#define MISSION_EDITOR_DIALOG 5010
#define EDITOR_ORDERS_ITEM 4


void set_dialog_text(DialogPtr dialog,short item,char *text)
{
  short kind;
  Handle item_handle;
  Rect box;

  GetDItem(dialog,item,&kind,&item_handle,&box);
  SetIText(item_handle,CtoPStr(text));
  PtoCStr(text);
}


void get_dialog_text(DialogPtr dialog,short item,char *text)
{
  short kind;
  Handle item_handle;
  Rect box;
  char item_text[256];

  GetDItem(dialog,item,&kind,&item_handle,&box);
  GetIText(item_handle,item_text);
  PtoCStr(item_text);
  strcpy(text,item_text);
  CtoPStr(item_text);
}


void set_dialog_control_hilite(DialogPtr dialog,short item,
                               short hilite_state)
{
  short kind;
  Handle control;
  Rect box;

  GetDItem(dialog,item,&kind,&control,&box);
  HiliteControl(control,hilite_state);
}


void update_mission_editor_controls(MissionHeader *mission,DialogPtr dialog)
{
  short item;

  switch (mission->category) {
  case MISSION_DESTROY:
    set_dialog_control_value(dialog,mission->target_quadrant + 7,false);
    set_dialog_control_value(dialog,5,true);
    set_dialog_control_value(dialog,6,false);
    set_dialog_control_value(dialog,7,false);
    for (item = 36; item < 44; ++item) {
      set_dialog_control_hilite(dialog,item,MAC_CONTROL_ACTIVE);
    }
    for (item = 8; item < 28; ++item) {
      set_dialog_control_hilite(dialog,item,MAC_CONTROL_INACTIVE);
    }
    set_dialog_control_value(dialog,mission->required + 35,true);
    break;

  case MISSION_RESCUE:
    if (!chart_quadrant_available[mission->target_quadrant]) {
      set_dialog_control_value(dialog,mission->target_quadrant + 7,false);
      mission->target_quadrant = 19;
    }
    set_dialog_control_value(dialog,6,true);
    set_dialog_control_value(dialog,5,false);
    set_dialog_control_value(dialog,7,false);
    set_dialog_control_value(dialog,mission->target_quadrant + 7,true);
    for (item = 36; item < 44; ++item) {
      set_dialog_control_hilite(dialog,item,MAC_CONTROL_INACTIVE);
    }
    set_dialog_control_value(dialog,mission->required + 35,false);
    for (item = 1; item < 21; ++item) {
      set_dialog_control_hilite(dialog,item + 7,
          chart_quadrant_available[item] ? MAC_CONTROL_ACTIVE :
                                           MAC_CONTROL_INACTIVE);
    }
    break;

  case MISSION_MINE:
    set_dialog_control_value(dialog,mission->required + 35,false);
    set_dialog_control_value(dialog,7,true);
    set_dialog_control_value(dialog,5,false);
    set_dialog_control_value(dialog,6,false);
    set_dialog_control_value(dialog,mission->target_quadrant + 7,true);
    for (item = 36; item < 44; ++item) {
      set_dialog_control_hilite(dialog,item,MAC_CONTROL_ACTIVE);
    }
    for (item = 8; item < 28; ++item) {
      set_dialog_control_hilite(dialog,item,MAC_CONTROL_ACTIVE);
    }
    set_dialog_control_value(dialog,mission->required + 35,true);
    break;
  }

  set_dialog_control_value(dialog,mission->ship_count + 27,true);
  set_dialog_control_value(dialog,mission->hours / 15 + 44,true);
}


sbyte edit_mission_dialog(GameState *game,short mission_number)
{
  MissionHeader mission;
  DialogPtr dialog;
  short item;

  (void)game;
  read_mission_header(&mission,mission_number);
  dialog = GetNewDialog(MISSION_EDITOR_DIALOG,0,(WindowPtr)-1L);
  SetPort(dialog);
  PenPat(gray_pattern);
  MoveTo(35,296);
  LineTo(247,296);
  PenPat(black_pattern);
  update_mission_editor_controls(&mission,dialog);
  set_dialog_text(dialog,EDITOR_ORDERS_ITEM,mission.orders);

  for (;;) {
    ModalDialog(0,&item);
    if (item >= 5 && item <= 7) {
      mission_editor_select_category(&mission,item);
      update_mission_editor_controls(&mission,dialog);
    }
    if (item >= 8 && item <= 27) {
      set_dialog_control_value(dialog,mission.target_quadrant + 7,false);
      set_dialog_control_value(dialog,item,true);
      mission_editor_select_quadrant(&mission,item);
    }
    if (item >= 28 && item <= 35) {
      set_dialog_control_value(dialog,mission.ship_count + 27,false);
      set_dialog_control_value(dialog,item,true);
      mission_editor_select_ship_count(&mission,item);
    }
    if (item >= 36 && item <= 43) {
      set_dialog_control_value(dialog,mission.required + 35,false);
      set_dialog_control_value(dialog,item,true);
      mission_editor_select_required(&mission,item);
    }
    if (item >= 44 && item <= 49) {
      set_dialog_control_value(dialog,mission.hours / 15 + 44,false);
      set_dialog_control_value(dialog,item,true);
      mission_editor_select_time_limit(&mission,item);
    }

    if (item == 1 || item == 3) {
      get_dialog_text(dialog,EDITOR_ORDERS_ITEM,mission.orders);
      write_mission_header(&mission,mission_number);
      DisposDialog(dialog);
      return item == 3 ? mission.ship_count : 0;
    }
    if (item == 2) {
      DisposDialog(dialog);
      return 0;
    }
  }
}
