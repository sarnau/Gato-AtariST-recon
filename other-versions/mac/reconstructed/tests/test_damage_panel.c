#include <assert.h>

#include "gato.h"

static GrafPtr selected_port;
static Rect picture_rect;
static short picture_id;
static Rect oval_rect;
static const unsigned char *oval_pattern;
static short flash_calls;

void SetRect(Rect *r,short left,short top,short right,short bottom)
{
  r->left = left; r->top = top; r->right = right; r->bottom = bottom;
}
void SetPort(GrafPtr port) { selected_port = port; }
PicHandle GetPicture(short id)
{
  picture_id = id;
  return (PicHandle)&picture_id;
}
void DrawPicture(PicHandle picture,const Rect *destination)
{
  assert(picture == (PicHandle)&picture_id);
  picture_rect = *destination;
}
void FillOval(const Rect *rect,const Pattern pattern)
{
  oval_rect = *rect;
  oval_pattern = pattern;
}
void flash_button(Flash *flash) { (void)flash; ++flash_calls; }

int main(void)
{
  Sub sub = {0};
  char gauge_storage;
  char damage_storage;

  gauge_port = (GrafPtr)&gauge_storage;
  damage_port = (GrafPtr)&damage_storage;

  game_status.damaged_systems[SYS_RADIO] = SYSTEM_INTACT;
  draw_damage_panel(&sub,SYS_RADIO);
  assert(selected_port == damage_port);
  assert(oval_rect.left == 115 && oval_rect.top == 87);
  assert(oval_rect.right == 121 && oval_rect.bottom == 93);
  assert(oval_pattern == white_pattern && flash_calls == 0);

  game_status.damaged_systems[SYS_DEPTH_GAUGE] = SYSTEM_DAMAGED;
  draw_damage_panel(&sub,SYS_DEPTH_GAUGE);
  assert(picture_id == 1111);
  assert(picture_rect.left == 11 && picture_rect.top == 16);
  assert(picture_rect.right == 75 && picture_rect.bottom == 80);
  assert(selected_port == damage_port);
  assert(oval_rect.left == 17 && oval_rect.top == 51);
  assert(oval_pattern == black_pattern);
  assert(sub.damage_flash.kind == FLASH_ON && flash_calls == 1);

  game_status.damaged_systems[SYS_DEPTH_GAUGE] = SYSTEM_INTACT;
  draw_damage_panel(&sub,SYS_RUDDER);
  assert(oval_pattern == white_pattern);
  return 0;
}
