/* Radio windows and message-entry dialog recovered from Macintosh CODE9. */

#include "gato.h"

static void wait_for_radio_button(void)
{
  while (!Button()) {
  }
  FlushEvents((short)-1,0);
}

void radio_message_page(char *text,bool wrap,bool send_morse)
{
  static char to_growler[] = "  TO: GROWLER";
  static char from_comsubpac[] = "FROM: COMSUBPAC";
  Rect bounds;
  WindowPtr window;
  bool interrupted;
  bool morse_enabled;

  SetRect(&bounds,50,60,450,210);
  window = create_and_set_port(&bounds,12,1);
  SetPort(window);
  MoveTo(3,20);
  TextFont(4);
  TextSize(12);

  morse_enabled = game_status.sound_on && send_morse ? true : false;
  interrupted = radio_message(to_growler,wrap,morse_enabled);
  if (!interrupted) {
    MoveTo(3,34);
    interrupted = radio_message(from_comsubpac,wrap,morse_enabled);
    if (!interrupted) {
      MoveTo(3,62);
      radio_message(text,wrap,morse_enabled);
    }
  }

  wait_for_radio_button();
  DisposWindow(window);
}

void radio_message_box(char *text,bool send_morse)
{
  Rect bounds;
  WindowPtr window;

  SetRect(&bounds,50,60,450,100);
  window = create_and_set_port(&bounds,12,1);
  SetPort(window);
  MoveTo(3,20);
  TextFont(4);
  TextSize(12);
  MoveTo(3,20);
  radio_message(text,game_status.level < 8 ? true : false,
                game_status.sound_on && send_morse ? true : false);
  wait_for_radio_button();
  DisposWindow(window);
}

void send_radio_message_dialog(void)
{
  DialogPtr dialog;
  Handle text_item;
  Rect item_box;
  short item_kind;
  short item_hit;
  char text[256];

  dialog = GetNewDialog(DIALOG_RADIO,0,(WindowPtr)-1L);
  GetDItem(dialog,3,&item_kind,&text_item,&item_box);
  do {
    ModalDialog(0,&item_hit);
    if (item_hit == 1 || item_hit == 3) {
      GetIText(text_item,text);
      PtoCStr(text);
      radio_message(text,false,true);
      CtoPStr(text);
    }
  } while (item_hit != 2);
  DisposDialog(dialog);
}
