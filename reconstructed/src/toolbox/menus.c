/*
 * menus.c - The menu bar: drawing, tracking, pull-down menus and item states
 *
 * Reconstructed from GATO.PRG with Ghidra. Function bodies retain the
 * decompiler's control flow and the project's hand-applied names, types,
 * local names, comments, call fixups, and switch overrides. Functions are
 * in the original's address order. See ../../README.md.
 */

#include "gato.h"

/* Ghidra address 0x00010502: DrawMenuBar */
/* Draw the 9-entry menu table at 0x1AE10 (0x158 bytes per menu); '-' items are separators. */

void DrawMenuBar(void)

{
  int len;
  int x;
  GrafPort *port;
  int j;
  int len2;
  int i;
  bool found_end;
  
  x = 15;
  found_end = false;
  GetPort(&port);
  SetPort(screen_port);
  for (i = 0; i < 9; i = i + 1) {
    len = strlen(menus[i].title);
    if ((len == 0) && (!found_end)) {
      menu_count = i;
      found_end = true;
    }
  }
  for (i = 0; i < menu_count; i = i + 1) {
    for (j = 0; j < 20; j = j + 1) {
      if (*menus[i].items[j].text == '-') {
        menus[i].disabled[j] = 1;
      }
    }
  }
  for (i = 0; i < menu_count; i = i + 1) {
    if (i == 0) {
      MoveTo(15,9);
      len2 = strlen(menus[i].title);
      SetRect(&menus[i].titleRect,15,0,len2 * 10 + 15,10);
      x = len2 * 10 + 15;
    }
    else {
      MoveTo(x,9);
      len2 = strlen(menus[i].title);
      SetRect(&menus[i].titleRect,x,0,x + len2 * 10,10);
      x = len2 * 10 + x;
    }
    DrawString(menus[i].title);
  }
  SetPort(port);
}

/* Ghidra address 0x00010758: MenuSelect */
/* Store the clicked point as the menu hit (0x1BA4C / 0x1BA50) */

int MenuSelect(Point *where)

{
  int result;
  
  menu_hit_menu = where->h;
  menu_hit_item = where->v;
  /* result is never set, in the original too; handle_menu_command, which gets it, does not read it */
  return result;
}

/* Ghidra address 0x0001077e: HiliteMenu */
/* Invert the highlighted menu title */

void HiliteMenu(MenuId menu)

{
  GrafPort *port;
  
  GetPort(&port);
  SetPort(screen_port);
  if ((menu == MENU_DESK) && (menu_hit_menu != MENU_NONE)) {
    vsf_color(vdi_handle,COLOR_WHITE);
    vsf_style(vdi_handle,PAT_SHADE_1);
    vsl_color(vdi_handle,COLOR_WHITE);
    vsm_color(vdi_handle,COLOR_WHITE);
    vsf_interior(vdi_handle,FIS_SOLID);
    InvertRect(&menus[menu_hit_menu].titleRect);
  }
  SetPort(port);
}

/* Ghidra address 0x00010858: EnableItem */
/* menu, item: clear the item's disabled flag. Item numbers here are 1-based */

void EnableItem(MenuId menu,int item)

{
  menus[menu].disabled[item - 1] = 0;
}

/* Ghidra address 0x00010888: DisableItem */
/* menu, item: set the item's disabled flag (drawn greyed, like separators). Item numbers here are
   1-based */

void DisableItem(MenuId menu,int item)

{
  menus[menu].disabled[item - 1] = 1;
}

/* Ghidra address 0x000108ba: CheckItem */
/* menu, item, checked: mark char 8 (tick) or space. Item numbers here are 1-based */

void CheckItem(MenuId menu,int item,int checked)

{
  if (checked == 0) {
    *menus[menu].items[item - 1].text = 0x20;
    menus[menu].checked[item - 1] = 0;
  }
  else {
    *menus[menu].items[item - 1].text = 8;
    menus[menu].checked[item - 1] = 1;
  }
}

/* Ghidra address 0x000124fe: track_menu_bar */
/* WARNING: Removing unreachable block (ram,0x0001262e) */
/* Mouse in the menu bar: highlight titles and pull down menus */

void track_menu_bar(EventRecord *ev)

{
  bool hit;
  GrafPort *port;
  Point pt;
  int local_14;
  MenuId i;
  short kstate;
  short mstate;
  short my;
  short mx;
  MenuId last_hit;
  
  last_hit = MENU_NONE;
  GetPort(&port);
  SetPort(screen_port);
  vsf_color(vdi_handle,COLOR_WHITE);
  vsf_style(vdi_handle,PAT_SHADE_1);
  vsl_color(vdi_handle,COLOR_WHITE);
  vsm_color(vdi_handle,COLOR_WHITE);
  vsf_interior(vdi_handle,FIS_SOLID);
  graf_mkstate(&mx,&my,&mstate,&kstate);
  while (my < 11) {
    graf_mkstate(&mx,&my,&mstate,&kstate);
    for (i = MENU_DESK; i < menu_count; i = i + MENU_FILE) {
      pt.h = mx;
      pt.v = my;
      hit = PtInRect(&pt,&menus[i].titleRect);
      if (hit && (i != last_hit)) {
        /* last_hit is MENU_NONE again after every pull_down_menu, so this never runs */
        if (last_hit != MENU_NONE) {
          InvertRect(&menus[last_hit].titleRect);
        }
        InvertRect(&menus[i].titleRect);
        last_hit = i;
        pull_down_menu(i,ev);
        last_hit = MENU_NONE;
        local_14 = 0;
        graf_mkstate(&mx,&my,&mstate,&kstate);
      }
    }
  }
  SetPort(port);
}

/* Ghidra address 0x000126c4: pull_down_menu */
/* Draw a menu, track the mouse over its items, restore the screen. */

void pull_down_menu(MenuId menu,EventRecord *ev)

{
  int tmp;
  char item_text [50];
  int hilite_item;
  short kstate;
  short mstate;
  Point pt;                      /* the mouse, as graf_mkstate leaves it */
  int item;
  int y;
  int x;
  int i;
  int bottom;
  int right;
  int top;
  int left;
  Rect r2;
  Rect r;
  bool chosen;
  
  hilite_item = -1;
  chosen = false;
  left = menus[menu].titleRect.left;
  right = left + 160;
  bottom = menus[menu].item_count * 8 + 11;
  top = 11;
  SetRect(&r,left,11,right,bottom);
  copy_mfdb(&menu_save_mfdb,&screen_mfdb,&r);
  EraseRect(&r);
  x = menus[menu].titleRect.left;
  y = 18;
  for (i = 0; i < menus[menu].item_count; i = i + 1) {
    MoveTo(x,y);
    if (*menus[menu].items[i].text == '-') {
      strcpy(item_text,"--------------------");
    }
    else {
      strcpy(item_text,menus[menu].items[i].text);
    }
    if (menus[menu].disabled[i] == 1) {
      vst_effects(vdi_handle,TXT_LIGHT);
    }
    else {
      vst_effects(vdi_handle,TXT_NORMAL);
    }
    DrawString(item_text);
    tmp = strlen(menus[menu].items[i].shortcut);
    if (tmp != 0) {
      MoveTo(left + 150,y);
      DrawString(menus[menu].items[i].shortcut);
    }
    y = y + 8;
  }
  vst_effects(vdi_handle,TXT_NORMAL);
  graf_mkstate(&pt.h,&pt.v,&mstate,&kstate);
  while ((PtInRect(&pt,&r) || PtInRect(&pt,&menus[menu].titleRect)) && !chosen) {
    item = (pt.v + -11) / 8;
    if (((item != hilite_item) && (11 < pt.v)) && (pt.v < bottom + -1)) {
      if (hilite_item != -1) {
        InvertRect(&r2);
      }
      if (menus[menu].disabled[item] == 0) {
        if (item == 0) {
          SetRect(&r2,left,11,right,19);
        }
        else {
          SetRect(&r2,left,item * 8 + 12,right,item * 8 + 19);
        }
        InvertRect(&r2);
        hilite_item = item;
      }
      else {
        hilite_item = -1;
      }
    }
    graf_mkstate(&pt.h,&pt.v,&mstate,&kstate);
    if ((mstate == 1) && (11 < pt.v)) {
      ev->what = mouseDown;
      (ev->where).h = menu;
      (ev->where).v = hilite_item + 1;
      tmp = TickCount();
      ev->when = tmp;
      chosen = true;
      mouse_latch = MOUSE_HELD;
    }
  }
  copy_mfdb(&screen_mfdb,&menu_save_mfdb,&r);
  if (!chosen) {
    vsf_color(vdi_handle,COLOR_WHITE);
    vsf_style(vdi_handle,PAT_SHADE_1);
    vsl_color(vdi_handle,COLOR_WHITE);
    vsm_color(vdi_handle,COLOR_WHITE);
    vsf_interior(vdi_handle,FIS_SOLID);
    vswr_mode(vdi_handle,MD_REPLACE);
    InvertRect(&menus[menu].titleRect);
  }
}
