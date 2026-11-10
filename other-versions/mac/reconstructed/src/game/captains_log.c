/* Captain's log and Growler's flag reports recovered from Macintosh CODE11. */

#include "gato.h"

typedef struct ShipListRecord {
  int32 tonnage;
  short reserved;
  char name[32];
} ShipListRecord;

void draw_log_frame(void)
{
  Rect rectangle;

  PenMode(8);
  PenPat(gray_pattern);
  SetRect(&rectangle,0,0,512,215);
  EraseRect(&rectangle);

  MoveTo(10,12);
  draw_string("Ship Name");
  MoveTo(200,12);
  draw_string("Tonnage");
  MoveTo(350,12);
  draw_string("Date Sunk");

  MoveTo(0,16);
  LineTo(512,16);
  MoveTo(180,16);
  LineTo(180,185);
  MoveTo(330,16);
  LineTo(330,185);
  MoveTo(0,185);
  LineTo(512,185);

  PenPat(white_pattern);
  PenMode(8);
}

void show_captains_log(byte *captains_log)
{
  ShipListRecord record;
  DialogPtr dialog;
  short file_ref;
  short item;
  long index;
  long line;
  long total_tons;
  long shown;
  long sunk_count;
  char number[20];

  (void)captains_log;
  line = 0;
  total_tons = 0;
  shown = 0;
  /* CODE11 deliberately does not initialize sunk_count before incrementing it. */
  fs_open("Ship List",0,&file_ref);
  dialog = GetNewDialog(DIALOG_CAPTAINS_LOG,0,(WindowPtr)-1L);
  SetPort(dialog);
  TextFont(2);
  TextSize(12);
  draw_log_frame();

  for (index = 0; index < SHIP_NAME_COUNT; index++) {
    if (ship_name_usage[index] > 0) {
      sunk_count++;
    }
  }

  for (index = 0; index < SHIP_NAME_COUNT; index++) {
    if (line == 10 && shown < sunk_count + 1) {
      ModalDialog(0,&item);
      line = 0;
      draw_log_frame();
    }
    if (ship_name_usage[index] > 0) {
      line++;
      shown++;
      set_file_position(file_ref,1,index * 38L);
      fs_read(file_ref,38,&record);

      MoveTo(10,(short)(line * 14 + 20));
      draw_string(record.name);
      MoveTo(200,(short)(line * 14 + 20));
      integer_to_string(record.tonnage,number);
      total_tons += record.tonnage;
      draw_string(number);
      MoveTo(350,(short)(line * 14 + 20));
      integer_to_string(ship_name_usage[index] >> 8,number);
      draw_string(number);
      draw_string("-");
      integer_to_string(ship_name_usage[index] & 0xff,number);
      draw_string(number);
      draw_string("-1943");
    }
  }

  MoveTo(10,200);
  draw_string("Total tonnage sunk    ");
  integer_to_string(total_tons,number);
  draw_string(number);
  MoveTo(300,200);
  draw_string("Total Ships    ");
  integer_to_string(shown,number);
  draw_string(number);

  ModalDialog(0,&item);
  DisposDialog(dialog);
  fs_close(file_ref);
}

void show_growlers_flag(void)
{
  DialogPtr dialog;
  short item;
  long completed;
  char destroy[256];
  char rescue[256];
  char mines[256];
  char message[256];
  char count[256];

  dialog = GetNewDialog(DIALOG_GROWLERS_FLAG,0,(WindowPtr)-1L);
  integer_to_string(mission_progress.destroy_done,destroy);
  integer_to_string(mission_progress.rescue_done,rescue);
  integer_to_string(mission_progress.mine_done,mines);
  completed = mission_progress.destroy_done + mission_progress.rescue_done +
              mission_progress.mine_done;
  if (completed > 0) {
    strcpy(message,"You have completed ");
    integer_to_string(completed,count);
    strcat(message,count);
    if (completed > 1) {
      strcpy(count," missions.");
    }
    else {
      strcpy(count," mission.");
    }
    strcat(message,count);
  }
  else {
    strcpy(message,"No missions have been completed.");
  }

  ParamText(CtoPStr(destroy),CtoPStr(rescue),
            CtoPStr(mines),CtoPStr(message));
  PtoCStr(destroy);
  PtoCStr(rescue);
  PtoCStr(mines);
  PtoCStr(message);
  ModalDialog(0,&item);
  ParamText(0,0,0,0);
  DisposDialog(dialog);
}
