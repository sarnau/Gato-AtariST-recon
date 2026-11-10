#include <assert.h>
#include <stdio.h>

#include "gato.h"

static short dialog_id;
static int modal_count;
static int dispose_count;
static int frame_lines;
static int drawn_count;
static int file_closed;
static char *flag_message;

static int text_equal(const char *left,const char *right)
{
  while (*left == *right) {
    if (*left == 0) return 1;
    left++;
    right++;
  }
  return 0;
}

DialogPtr GetNewDialog(short id,void *storage,WindowPtr behind)
{
  assert(id == 2001 || id == 5410);
  assert(storage == 0 && behind == (WindowPtr)-1L);
  dialog_id = id;
  return (DialogPtr)&dialog_id;
}
void SetPort(GrafPtr port) { assert(port == (GrafPtr)&dialog_id); }
void TextFont(short font) { assert(font == 2); }
void TextSize(short size) { assert(size == 12); }
void ModalDialog(void *filter,short *item)
{
  assert(filter == 0);
  *item = 1;
  modal_count++;
}
void DisposDialog(DialogPtr dialog)
{
  assert(dialog == (DialogPtr)&dialog_id);
  dispose_count++;
}
void PenMode(short mode) { assert(mode == 8); }
void PenPat(const Pattern pattern)
{
  assert(pattern == gray_pattern || pattern == white_pattern);
}
void SetRect(Rect *rect,short left,short top,short right,short bottom)
{
  rect->left = left; rect->top = top;
  rect->right = right; rect->bottom = bottom;
}
void EraseRect(const Rect *rect)
{
  assert(rect->left == 0 && rect->top == 0);
  assert(rect->right == 512 && rect->bottom == 215);
}
void MoveTo(short h,short v) { (void)h; (void)v; }
void LineTo(short h,short v)
{
  (void)h; (void)v;
  frame_lines++;
}
void draw_string(char *text)
{
  assert(text != 0);
  drawn_count++;
}

short fs_open(char *name,short volume_ref,short *file_ref)
{
  assert(text_equal(name,"Ship List"));
  assert(volume_ref == 0);
  *file_ref = 4;
  return 0;
}
short set_file_position(short file_ref,short mode,long offset)
{
  assert(file_ref == 4 && mode == 1 && offset == 0);
  return 0;
}
short fs_read(short file_ref,unsigned long count,void *buffer)
{
  char *bytes;

  assert(file_ref == 4 && count == 38);
  *(int32 *)buffer = 1234;
  bytes = buffer;
  bytes[4] = 0;
  bytes[5] = 0;
  bytes[6] = 'A'; bytes[7] = 'k'; bytes[8] = 'a';
  bytes[9] = 'g'; bytes[10] = 'i'; bytes[11] = 0;
  return 0;
}
short fs_close(short file_ref)
{
  assert(file_ref == 4);
  file_closed++;
  return 0;
}

void integer_to_string(int value,char *buffer)
{
  char reverse[16];
  int count;
  int i;

  if (value == 0) {
    buffer[0] = '0'; buffer[1] = 0; return;
  }
  count = 0;
  while (value > 0) {
    reverse[count++] = (char)('0' + value % 10);
    value /= 10;
  }
  for (i = 0; i < count; i++) buffer[i] = reverse[count - i - 1];
  buffer[count] = 0;
}
void strcpy(char *destination,const char *source)
{
  while ((*destination++ = *source++) != 0) { }
}
void strcat(char *destination,const char *source)
{
  while (*destination != 0) destination++;
  strcpy(destination,source);
}
char *CtoPStr(char *text) { return text; }
char *PtoCStr(char *text) { return text; }
void ParamText(char *a,char *b,char *c,char *d)
{
  if (a == 0) {
    assert(b == 0 && c == 0 && d == 0);
  }
  else {
    assert(text_equal(a,"1"));
    assert(text_equal(b,"1"));
    assert(text_equal(c,"0"));
    flag_message = d;
  }
}

int main(void)
{
  byte log[4] = { 0,0,0,0 };

  ship_name_usage[0] = 0x0304;
  show_captains_log(log);
  assert(modal_count == 1);
  assert(dispose_count == 1);
  assert(file_closed == 1);
  assert(frame_lines == 4);
  assert(drawn_count > 10);

  mission_progress.destroy_done = 1;
  mission_progress.rescue_done = 1;
  mission_progress.mine_done = 0;
  show_growlers_flag();
  assert(text_equal(flag_message,"You have completed 2 missions."));
  assert(modal_count == 2);
  assert(dispose_count == 2);

  puts("Mac captain-report tests passed");
  return 0;
}
