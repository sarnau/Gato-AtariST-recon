#include <assert.h>

#include "gato.h"

static char window_storage;
static short text_mode;
static short pen_mode;
static short text_size;
static GrafPtr selected_port;

char *CtoPStr(char *text) { assert(text[0] == 'U'); return text; }
char *PtoCStr(char *text) { return text; }
WindowPtr NewWindow(void *storage,const Rect *bounds,char *title,
                    Boolean visible,short proc_id,WindowPtr behind,
                    Boolean go_away,MacLong ref_con)
{
  assert(storage == 0 && bounds != 0 && title != 0);
  assert(visible == true && proc_id == 12);
  assert(behind == (WindowPtr)-1L && go_away == false);
  assert(ref_con == 77);
  return (WindowPtr)&window_storage;
}
void SetPort(GrafPtr port) { selected_port = port; }
void TextMode(short mode) { text_mode = mode; }
void PenMode(short mode) { pen_mode = mode; }
void TextSize(short size) { text_size = size; }

int main(void)
{
  Rect bounds = {1,2,3,4};
  WindowPtr window;

  window = create_and_set_port(&bounds,77,12);
  assert(window == (WindowPtr)&window_storage);
  assert(selected_port == window);
  assert(text_mode == 9 && pen_mode == 10 && text_size == 9);
  return 0;
}
