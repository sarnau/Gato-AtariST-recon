/* Report and information dialogs recovered from Macintosh CODE4. */

#include "gato.h"

void about_dialog(void)
{
  DialogPtr dialog;
  short item;

  dialog = GetNewDialog(DIALOG_ABOUT,0,(WindowPtr)-1L);
  SetPort(dialog);
  TextFont(2);
  ModalDialog(0,&item);
  DisposDialog(dialog);
}

bool level_dialog(void)
{
  DialogPtr dialog;
  short selected;
  short item;

  selected = game_status.level + 3;
  dialog = GetNewDialog(DIALOG_LEVEL,0,(WindowPtr)-1L);
  set_dialog_control_value(dialog,selected,true);
  for (;;) {
    ModalDialog(0,&item);
    if (item == 1) {
      game_status.level = selected - 3;
      DisposDialog(dialog);
      return true;
    }
    if (item == 2) {
      DisposDialog(dialog);
      return false;
    }
    if (item >= 3 && item <= 12 && item != selected) {
      set_dialog_control_value(dialog,selected,false);
      set_dialog_control_value(dialog,item,true);
      selected = item;
    }
  }
}

static void draw_target(short picture_id,short left,short top,
                        short right,short bottom,short text_h,
                        char *name)
{
  Rect destination;

  SetRect(&destination,left,top,right,bottom);
  DrawPicture(GetPicture(picture_id),&destination);
  MoveTo(text_h,95 + (top > 100 ? 109 : 0));
  draw_string(name);
}

void show_target_book(void)
{
  Rect bounds;
  WindowPtr window;

  SetRect(&bounds,20,80,490,290);
  window = create_and_set_port(&bounds,13,1);
  SetPort(window);
  TextSize(12);
  TextFont(2);
  TextFace(1);

  draw_target(PICTURE_PT_BOAT_BASE + 3,10,45,146,78,10,"PT Boat");
  draw_target(PICTURE_DESTROYER_BASE + 3,167,20,303,78,167,"Destroyer");
  draw_target(PICTURE_FREIGHTER_BASE + 3,334,25,450,78,324,"Freighter");
  draw_target(PICTURE_TROOP_CARRIER_BASE + 3,10,144,146,187,10,"Troop Carrier");
  draw_target(PICTURE_TANKER_BASE + 3,167,134,303,187,167,"Tanker");
  draw_target(PICTURE_SUB_TENDER_BASE + 3,324,134,460,187,324,"Subtender");

  while (!Button()) {
  }
  SystemTask();
  FlushEvents(-1,0L);
  DisposWindow(window);
}

void show_history(void)
{
  long page;
  DialogPtr dialog;
  short item;

  page = 0;
  while (page < 7) {
    dialog = GetNewDialog((short)(DIALOG_HISTORY_FIRST + page),0,(WindowPtr)-1L);
    SetPort(dialog);
    TextFont(2);
    ModalDialog(0,&item);
    if (item == 1) {
      page++;
      DisposDialog(dialog);
    }
    else if (item == 2) {
      DisposDialog(dialog);
      return;
    }
    else if (item == 3) {
      page--;
      DisposDialog(dialog);
    }
  }
}

void show_shortcuts(void)
{
  Rect bounds;
  WindowPtr window;
  PicHandle picture;

  SetRect(&bounds,66,40,431,313);
  window = create_and_set_port(&bounds,12,1);
  picture = GetPicture(PICTURE_SHORTCUTS);
  SetPort(window);
  DrawPicture(picture,&(**picture).pic_frame);
  while (!Button()) {
  }
  SystemTask();
  FlushEvents(-1,0L);
  DisposWindow(window);
}

void mission_time_alert(GameState *game)
{
  DialogPtr dialog;
  short item;
  long elapsed_hours;
  char allowed[16];
  char elapsed[16];
  char remaining[16];

  dialog = GetNewDialog(DIALOG_MISSION_TIME,0,(WindowPtr)-1L);
  integer_to_string(game->sub.mission.hours,allowed);
  elapsed_hours = mission_progress.mission_clock / 3600L;
  integer_to_string(elapsed_hours,elapsed);
  integer_to_string(game->sub.mission.hours - elapsed_hours,remaining);
  ParamText(CtoPStr(allowed),CtoPStr(elapsed),
            CtoPStr(remaining),0);
  PtoCStr(allowed);
  PtoCStr(elapsed);
  PtoCStr(remaining);
  ModalDialog(0,&item);
  ParamText(0,0,0,0);
  DisposDialog(dialog);
}
