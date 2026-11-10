#include <assert.h>
#include <stdio.h>

#include "gato.h"

static Rect created_bounds;
static short created_id;
static short created_kind;
static short window_token;
static GrafPtr selected_port;
static Point moves[8];
static int move_count;
static short font_value;
static short size_value;
static char message_texts[8][64];
static bool wraps[8];
static bool morses[8];
static bool message_results[8];
static int message_count;
static int button_count;
static int flush_count;
static int dispose_window_count;
static short dialog_token;
static short item_token;
static short modal_items[8];
static int modal_count;
static int modal_index;
static int get_text_count;
static int to_c_count;
static int to_pascal_count;
static int dispose_dialog_count;

static bool same_text(const char *left,const char *right)
{
  while (*left == *right) {
    if (*left == 0)
      return true;
    left++;
    right++;
  }
  return false;
}

static void copy_text(char *destination,const char *source)
{
  do {
    *destination++ = *source;
  } while (*source++ != 0);
}

static void reset_records(void)
{
  move_count = 0;
  message_count = 0;
  button_count = 0;
  flush_count = 0;
  dispose_window_count = 0;
  modal_count = 0;
  modal_index = 0;
  get_text_count = 0;
  to_c_count = 0;
  to_pascal_count = 0;
  dispose_dialog_count = 0;
}

void SetRect(Rect *rect,short left,short top,short right,short bottom)
{
  rect->left = left;
  rect->top = top;
  rect->right = right;
  rect->bottom = bottom;
}

WindowPtr create_and_set_port(Rect *bounds,short id,short kind)
{
  created_bounds = *bounds;
  created_id = id;
  created_kind = kind;
  return (WindowPtr)&window_token;
}

void SetPort(GrafPtr port) { selected_port = port; }
void MoveTo(short h,short v)
{
  moves[move_count].h = h;
  moves[move_count].v = v;
  move_count++;
}
void TextFont(short font) { font_value = font; }
void TextSize(short size) { size_value = size; }

bool radio_message(char *text,bool wrap,bool send_morse)
{
  int index;

  index = message_count++;
  copy_text(message_texts[index],text);
  wraps[index] = wrap;
  morses[index] = send_morse;
  return message_results[index];
}

Boolean Button(void)
{
  button_count++;
  return true;
}

void FlushEvents(short mask,long stop)
{
  assert(mask == -1 && stop == 0);
  flush_count++;
}

void DisposWindow(WindowPtr window)
{
  assert(window == (WindowPtr)&window_token);
  dispose_window_count++;
}

DialogPtr GetNewDialog(short id,void *storage,WindowPtr behind)
{
  assert(id == 2300 && storage == 0 && behind == (WindowPtr)-1L);
  return (DialogPtr)&dialog_token;
}

void GetDItem(DialogPtr dialog,short item,short *kind,Handle *item_handle,
              Rect *box)
{
  assert(dialog == (DialogPtr)&dialog_token && item == 3);
  *kind = 16;
  *item_handle = (Handle)&item_token;
  SetRect(box,1,2,3,4);
}

void ModalDialog(void *filter,short *item_hit)
{
  assert(filter == 0);
  *item_hit = modal_items[modal_index++];
  modal_count++;
}

void GetIText(Handle item_handle,char *text)
{
  assert(item_handle == (Handle)&item_token);
  copy_text(text,get_text_count == 0 ? "FIRST" : "SECOND");
  get_text_count++;
}

char *PtoCStr(char *text) { to_c_count++; return text; }
char *CtoPStr(char *text) { to_pascal_count++; return text; }

void DisposDialog(DialogPtr dialog)
{
  assert(dialog == (DialogPtr)&dialog_token);
  dispose_dialog_count++;
}

int main(void)
{
  reset_records();
  game_status.sound_on = true;
  message_results[0] = false;
  message_results[1] = false;
  message_results[2] = false;
  radio_message_page("ORDERS",true,true);
  assert(created_bounds.left == 50 && created_bounds.top == 60);
  assert(created_bounds.right == 450 && created_bounds.bottom == 210);
  assert(created_id == 12 && created_kind == 1);
  assert(selected_port == (GrafPtr)&window_token);
  assert(font_value == 4 && size_value == 12);
  assert(move_count == 3);
  assert(moves[0].h == 3 && moves[0].v == 20);
  assert(moves[1].v == 34 && moves[2].v == 62);
  assert(message_count == 3);
  assert(same_text(message_texts[0],"  TO: GROWLER"));
  assert(same_text(message_texts[1],"FROM: COMSUBPAC"));
  assert(same_text(message_texts[2],"ORDERS"));
  assert(wraps[0] == true && morses[0] == true);
  assert(button_count == 1 && flush_count == 1 && dispose_window_count == 1);

  reset_records();
  game_status.sound_on = false;
  message_results[0] = true;
  radio_message_page("IGNORED",false,true);
  assert(message_count == 1 && wraps[0] == false && morses[0] == false);

  reset_records();
  game_status.level = 7;
  game_status.sound_on = true;
  message_results[0] = false;
  radio_message_box("BOX",true);
  assert(created_bounds.bottom == 100);
  assert(move_count == 2 && message_count == 1);
  assert(wraps[0] == true && morses[0] == true);

  reset_records();
  modal_items[0] = 3;
  modal_items[1] = 1;
  modal_items[2] = 2;
  message_results[0] = false;
  message_results[1] = false;
  send_radio_message_dialog();
  assert(modal_count == 3 && message_count == 2);
  assert(same_text(message_texts[0],"FIRST") &&
         same_text(message_texts[1],"SECOND"));
  assert(wraps[0] == false && morses[0] == true);
  assert(get_text_count == 2 && to_c_count == 2 && to_pascal_count == 2);
  assert(dispose_dialog_count == 1);

  puts("Mac radio-window tests passed");
  return 0;
}
