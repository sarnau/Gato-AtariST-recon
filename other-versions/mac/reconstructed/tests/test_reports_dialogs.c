#include <assert.h>
#include <stdio.h>

#include "gato.h"

static short dialog_ids[16];
static int dialog_count;
static short modal_items[16];
static int modal_count;
static int modal_index;
static int dispose_count;
static short control_items[16];
static short control_values[16];
static int control_count;
static short picture_ids[16];
static Rect picture_rects[16];
static int picture_count;
static char *drawn_names[8];
static int name_count;
static int button_count;
static int system_task_count;
static int flush_count;
static int window_count;
static int font_count;
static Picture picture;
static PicPtr picture_pointer = &picture;
static short dialog_token;
static short window_token;

static int text_equal(const char *left,const char *right)
{
  while (*left == *right) {
    if (*left == 0) {
      return 1;
    }
    left++;
    right++;
  }
  return 0;
}

static void set_modal_items(short first,short second,short third,short fourth)
{
  modal_items[0] = first;
  modal_items[1] = second;
  modal_items[2] = third;
  modal_items[3] = fourth;
  modal_count = 4;
  modal_index = 0;
}

DialogPtr GetNewDialog(short resource_id,void *storage,WindowPtr behind)
{
  assert(storage == 0);
  assert(behind == (WindowPtr)-1L);
  dialog_ids[dialog_count++] = resource_id;
  dialog_token = resource_id;
  return (DialogPtr)&dialog_token;
}

void SetPort(GrafPtr port)
{
  assert(port != 0);
}

void TextFont(short font)
{
  assert(font == 2);
  font_count++;
}

void TextSize(short size) { assert(size == 12); }
void TextFace(short face) { assert(face == 1); }

void ModalDialog(void *filter_proc,short *item_hit)
{
  assert(filter_proc == 0);
  assert(modal_index < modal_count);
  *item_hit = modal_items[modal_index++];
}

void DisposDialog(DialogPtr dialog)
{
  assert(dialog == (DialogPtr)&dialog_token);
  dispose_count++;
}

void set_dialog_control_value(void *dialog,short item,short value)
{
  assert(dialog == (void *)&dialog_token);
  control_items[control_count] = item;
  control_values[control_count] = value;
  control_count++;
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
  if (window_count == 0) {
    assert(bounds->left == 20 && bounds->top == 80);
    assert(bounds->right == 490 && bounds->bottom == 290);
    assert(id == 13 && kind == 1);
  }
  else {
    assert(bounds->left == 66 && bounds->top == 40);
    assert(bounds->right == 431 && bounds->bottom == 313);
    assert(id == 12 && kind == 1);
  }
  window_count++;
  button_count = 0;
  window_token = id;
  return (WindowPtr)&window_token;
}

PicHandle GetPicture(short resource_id)
{
  picture_ids[picture_count] = resource_id;
  picture.pic_frame.top = 7;
  picture.pic_frame.left = 8;
  picture.pic_frame.bottom = 9;
  picture.pic_frame.right = 10;
  return &picture_pointer;
}

void DrawPicture(PicHandle handle,const Rect *destination)
{
  assert(handle == &picture_pointer);
  if (picture_ids[picture_count] == 1113) {
    assert(destination == &picture.pic_frame);
  }
  picture_rects[picture_count] = *destination;
  picture_count++;
}

void MoveTo(short h,short v)
{
  if (name_count < 3) {
    assert(v == 95);
  }
  else {
    assert(v == 204);
  }
  (void)h;
}

void draw_string(char *text)
{
  drawn_names[name_count++] = text;
}

Boolean Button(void)
{
  return button_count++ != 0;
}

void SystemTask(void) { system_task_count++; }

void FlushEvents(short which_mask,long stop_mask)
{
  assert(which_mask == -1);
  assert(stop_mask == 0);
  flush_count++;
}

void DisposWindow(WindowPtr window)
{
  assert(window == (WindowPtr)&window_token);
}

void integer_to_string(int value,char *buffer)
{
  assert(value >= 0 && value <= 9);
  buffer[0] = (char)('0' + value);
  buffer[1] = 0;
}

char *CtoPStr(char *text) { return text; }
char *PtoCStr(char *text) { return text; }

void ParamText(char *a,char *b,char *c,char *d)
{
  if (a != 0) {
    assert(text_equal(a,"8"));
    assert(text_equal(b,"2"));
    assert(text_equal(c,"6"));
    assert(d == 0);
  }
  else {
    assert(b == 0 && c == 0 && d == 0);
  }
}

int main(void)
{
  GameState game = { 0 };

  set_modal_items(1,0,0,0);
  modal_count = 1;
  about_dialog();
  assert(dialog_ids[0] == 257);
  assert(dispose_count == 1);

  game_status.level = 2;
  set_modal_items(8,1,0,0);
  modal_count = 2;
  assert(level_dialog() == true);
  assert(game_status.level == 5);
  assert(control_count == 3);
  assert(control_items[0] == 5 && control_values[0] == true);
  assert(control_items[1] == 5 && control_values[1] == false);
  assert(control_items[2] == 8 && control_values[2] == true);

  set_modal_items(2,0,0,0);
  modal_count = 1;
  assert(level_dialog() == false);
  assert(game_status.level == 5);

  set_modal_items(1,1,3,2);
  show_history();
  assert(dialog_ids[3] == 2020);
  assert(dialog_ids[4] == 2021);
  assert(dialog_ids[5] == 2022);
  assert(dialog_ids[6] == 2021);

  show_target_book();
  assert(picture_count == 6);
  assert(picture_ids[0] == 2003 && picture_ids[5] == 2503);
  assert(picture_rects[0].left == 10 && picture_rects[0].top == 45);
  assert(picture_rects[5].right == 460 && picture_rects[5].bottom == 187);
  assert(name_count == 6);
  assert(text_equal(drawn_names[0],"PT Boat"));
  assert(text_equal(drawn_names[5],"Subtender"));

  show_shortcuts();
  assert(picture_count == 7);
  assert(picture_ids[6] == 1113);
  assert(system_task_count == 2 && flush_count == 2);

  game.sub.mission.hours = 8;
  mission_progress.mission_clock = 7200;
  set_modal_items(1,0,0,0);
  modal_count = 1;
  mission_time_alert(&game);
  assert(dialog_ids[7] == 5310);
  assert(font_count == 6);

  puts("Mac report-dialog tests passed");
  return 0;
}
