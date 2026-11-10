/* Startup logo sequence recovered from Macintosh CODE3. */

#include "gato.h"

void show_startup_intro(bool protection_failed)
{
  static char title[] = "";
  WindowPtr window;
  long index;

  CtoPStr(title);
  window = NewWindow(0,&view_rect,title,true,2,(WindowPtr)-1L,false,11);
  PtoCStr(title);
  SetPort(window);

  for (index = 0; index < 8; index++)
    black_pattern[index] = 0xff;

  for (index = 0; index < 7; index += 2) {
    gray_pattern[index] = 0x55;
    gray_pattern[index + 1] = 0xaa;
    copy_protection_failed = protection_failed;
    chart_border_pattern[index] = 0xaa;
    chart_border_pattern[index + 1] = 0;
  }

  draw_spectrum_holobyte_logo();
  animate_intro_wipe();
  delay_ticks(1000);
  draw_presents_card();
  delay_ticks(1500);
  clear_screen();
  scroll_gato_title();
  DisposWindow(window);
}

static void draw_intro_picture(short picture_id,short left,short top,
                               short right,short bottom)
{
  Rect destination;
  PicHandle picture;

  SetRect(&destination,left,top,right,bottom);
  picture = GetPicture(picture_id);
  DrawPicture(picture,&destination);
  KillPicture(picture);
}

void draw_spectrum_holobyte_logo(void)
{
  draw_intro_picture(PICTURE_SPECTRUM_HOLOBYTE,53,60,458,161);
}

void draw_presents_card(void)
{
  draw_intro_picture(PICTURE_PRESENTS,156,250,356,292);
}

void animate_intro_wipe(void)
{
  long step;
  long pause;

  PenMode(8);
  PenPat(black_pattern);
  MoveTo(248,194);
  LineTo(232,226);
  LineTo(264,226);
  LineTo(248,194);
  PenSize(2,2);
  MoveTo(40,210);
  for (step = 1; step < 200; step++) {
    Line(1,0);
    for (pause = 1; pause < 100; pause++) {
    }
  }

  PenSize(2,2);
  for (step = 1; step < 29; step++) {
    PenPat(black_pattern);
    MoveTo(256,210);
    LineTo(500,182 - step);
    PenPat(gray_pattern);
    MoveTo(256,210);
    LineTo(500,182 + step);
    for (pause = 1; pause < 400; pause++) {
    }
  }
}

void scroll_gato_title(void)
{
  Rect destination;
  Rect scroll_area;
  PicHandle picture;
  RgnHandle update_region;
  long line;

  update_region = NewRgn();
  SetRect(&destination,48,79,464,271);
  picture = GetPicture(PICTURE_GATO_TITLE);
  DrawPicture(picture,&destination);
  SetRect(&scroll_area,48,79,464,342);
  delay_ticks(1900);
  for (line = 0; line < 264; line++) {
    ScrollRect(&scroll_area,0,1,update_region);
  }
  KillPicture(picture);
  DisposRgn(update_region);
}
