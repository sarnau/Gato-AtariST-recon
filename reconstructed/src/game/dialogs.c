/*
 * dialogs.c - Dialogs: About, level, date, submarine and ship settings, loadout, quit, sub lost
 *
 * Reconstructed from GATO.PRG with Ghidra. Function bodies retain the
 * decompiler's control flow and the project's hand-applied names, types,
 * local names, comments, call fixups, and switch overrides. Functions are
 * in the original's address order. See ../../README.md.
 */

#include "gato.h"

/* Ghidra address 0x00018c22: about_dialog */
void about_dialog(void)

{
  int exit_object;
  Dialog *dlg_mem;
  
  dlg_mem = open_dialog(TREE_ABOUT);
  /* The original passes a null pointer here (clr.l -(a7)); do_dialog does not read it */
  do_dialog((Dialog *)0x0,&exit_object);
  close_dialog(dlg_mem);
}

/* Ghidra address 0x00018c5c: level_dialog */
/* Select Level, 0-9 into 0x1BACA */

int level_dialog(void)

{
  int exit_obj;
  short w;
  short h;
  short y;
  short x;
  int obj;
  OBJECT *ob;
  int selected;
  OBJECT *tree;
  
  rsrc_gaddr(R_TREE,1,&tree);
  form_center(tree,&x,&y,&w,&h);
  form_dial(FMD_START,0,0,0,0,x,y,w,h);
  objc_draw(tree,0,10,x,y,w,h);
  exit_obj = form_do(tree,0);
  level_choice = exit_obj;
  objc_change(tree,level_choice,0,x,y,w,h,0,0);
  form_dial(FMD_FINISH,0,0,0,0,x,y,w,h);
  if (level_choice == 9) {
    update_pending = UPDATE_REQUESTED;
    return 0;
  }
  if (level_choice != 8) {
    update_pending = UPDATE_REQUESTED;
    return 1;
  }
  obj = tree->ob_head;
  exit_obj = obj;
  for (; ob = tree + exit_obj, obj <= tree->ob_tail; obj = obj + 1) {
    if ((ob->ob_state & 1) != 0) {
      selected = obj;
    }
    exit_obj = ob->ob_next;
  }
  if (1 < selected) {
    switch(selected) {
    case 2:
      g_status.level = LEVEL_0;
      break;
    case 3:
      g_status.level = LEVEL_5;
      break;
    case 4:
      g_status.level = LEVEL_6;
      break;
    case 5:
      g_status.level = LEVEL_7;
      break;
    case 6:
      g_status.level = LEVEL_8;
      break;
    case 7:
      g_status.level = LEVEL_9;
      break;
    case 8:
      break;
    case 9:
      break;
    case 10:
      g_status.level = LEVEL_1;
      break;
    case 0xb:
      g_status.level = LEVEL_2;
      break;
    case 0xc:
      g_status.level = LEVEL_3;
      break;
    case 0xd:
      g_status.level = LEVEL_4;
    }
  }
  update_pending = UPDATE_REQUESTED;
  return 1;
}

/* Ghidra address 0x0001972c: ask_date */
/* Please enter the month and day */

void ask_date(void)

{
  char month_tens;
  char month_ones;
  char day_tens;
  char day_ones;
  int value;
  Rect r;
  char str [5];
  
  SetPort(screen_port);
  do {
    MoveTo(180,75);
    DrawString("Please enter the month and day");
    MoveTo(270,90);
    DrawChar(L'_');
    DrawChar(L'_');
    DrawChar(L'/');
    DrawChar(L'_');
    DrawChar(L'_');
    do {
      do {
        value = gemdos(Crawcin);
        month_tens = value;
      } while ((_ctype[month_tens + 1] & _N) == _NONE);
    } while (L'1' < month_tens);
    MoveTo(270,90);
    DrawChar(month_tens);
    DrawChar(L'_');
    DrawChar(L'/');
    DrawChar(L'_');
    DrawChar(L'_');
    do {
      do {
        value = gemdos(Crawcin);
        month_ones = value;
      } while ((_ctype[month_ones + 1] & _N) == _NONE);
    } while ((month_tens != '0') && ((month_tens != '1' || (L'2' < month_ones))));
    MoveTo(270,90);
    DrawChar(month_tens);
    DrawChar(month_ones);
    DrawChar(L'/');
    DrawChar(L'_');
    DrawChar(L'_');
    do {
      do {
        value = gemdos(Crawcin);
        day_tens = value;
      } while ((_ctype[day_tens + 1] & _N) == _NONE);
    } while (L'3' < day_tens);
    MoveTo(270,90);
    DrawChar(month_tens);
    DrawChar(month_ones);
    DrawChar(L'/');
    DrawChar(day_tens);
    DrawChar(L'_');
    do {
      do {
        value = gemdos(Crawcin);
        day_ones = value;
      } while ((_ctype[day_ones + 1] & _N) == _NONE);
    } while ((day_tens == '3') && (L'1' < day_ones));
    MoveTo(270,90);
    DrawChar(month_tens);
    DrawChar(month_ones);
    DrawChar(L'/');
    DrawChar(day_tens);
    DrawChar(day_ones);
    MoveTo(240,130);
    DrawString("Correct (Y/N) ?");
    while( true ) {
      value = gemdos(Crawcin);
      if ((char)value == 'n') break;
      if ((char)value == 'y') {
        str[4] = 0;
        str[0] = month_tens;
        str[1] = month_ones;
        str[2] = day_tens;
        str[3] = day_ones;
        value = parse_number(str);
        g_date = value;
        return;
      }
    }
    SetRect(&r,0,0,640,200);
    EraseRect(&r);
  } while( true );
}

/* Ghidra address 0x00019b54: sub_settings_dialog */
/* Submarine Settings (tree 10). Bug: Turn Rate Medium/Fast swapped */

void sub_settings_dialog(void)

{
  /* Declared in the original's frame order (Lattice C allocates from -4(a6) down): x at -2(a6) ...
     selected_count at -0xca(a6). The walk below collects up to 43 entries into selected[40], so
     selected[40..42] overwrite last_obj, first_obj and i, which is what ends the walk in the
     original. With another order the overflow hits other variables and the dialog stores other
     settings. */
  short x;
  short y;
  short h;
  short w;
  OBJECT *tree;
  short exit_button;
  OBJECT *box;
  OBJECT *child_ob;
  int i;
  int first_obj;
  int last_obj;
  int selected [40];
  int child;
  int selected_count;
  int exit_obj;

  selected_count = 0;
  rsrc_gaddr(R_TREE,10,&tree);
  form_center(tree,&x,&y,&w,&h);
  form_dial(FMD_START,0,0,0,0,x,y,w,h);
  objc_draw(tree,0,10,x,y,w,h);
  exit_obj = form_do(tree,0);
  exit_button = exit_obj;
  objc_change(tree,exit_button,0,x,y,w,h,0,0);
  form_dial(FMD_FINISH,0,0,0,0,x,y,w,h);
  if ((exit_button != 1) && (exit_button == 2)) {
    i = tree->ob_head;
    first_obj = i;
    last_obj = tree->ob_tail;
    box = tree + i;
    for (; i <= last_obj; i = i + 1) {
      child = box->ob_head;
      if (child != -1) {
        for (; child <= box->ob_tail; child = child + 1) {
          child_ob = tree + child;
          if ((child_ob->ob_state & 1) != 0) {
            selected[selected_count] = child;
            selected_count = selected_count + 1;
          }
        }
      }
      box = tree + box->ob_next;
    }
    for (i = 0; i < 12; i = i + 1) {
      if (4 < selected[i]) {
        switch(selected[i]) {
        case 5:
          g_sub_settings.hull_strength = 1;
          break;
        case 6:
          g_sub_settings.hull_strength = 2;
          break;
        case 7:
          g_sub_settings.hull_strength = 3;
          break;
        case 8:
          break;
        case 9:
          break;
        case 10:
          g_sub_settings.diesel_depth = 1;
          break;
        case 0xb:
          g_sub_settings.diesel_depth = 2;
          break;
        case 0xc:
          g_sub_settings.diesel_depth = 3;
          break;
        case 0xd:
          break;
        case 0xe:
          break;
        case 0xf:
          g_sub_settings.oxygen = 1;
          break;
        case 0x10:
          g_sub_settings.oxygen = 2;
          break;
        case 0x11:
          g_sub_settings.oxygen = 3;
          break;
        case 0x12:
          break;
        case 0x13:
          break;
        case 0x14:
          g_sub_settings.fuel = 1;
          break;
        case 0x15:
          g_sub_settings.fuel = 2;
          break;
        case 0x16:
          g_sub_settings.fuel = 3;
          break;
        case 0x17:
          break;
        case 0x18:
          break;
        case 0x19:
          g_sub_settings.dive_rate = 1;
          break;
        case 0x1a:
          g_sub_settings.dive_rate = 2;
          break;
        case 0x1b:
          g_sub_settings.dive_rate = 3;
          break;
        case 0x1c:
          break;
        case 0x1d:
          break;
        case 0x1e:
          g_sub_settings.turn_rate = 1;
          break;
        case 0x1f:
          g_sub_settings.turn_rate = 3;
          break;
        case 0x20:
          g_sub_settings.turn_rate = 2;
          break;
        case 0x21:
          break;
        case 0x22:
          break;
        case 0x23:
          g_sub_settings.acceleration = 1;
          break;
        case 0x24:
          g_sub_settings.acceleration = 2;
          break;
        case 0x25:
          g_sub_settings.acceleration = 3;
          break;
        case 0x26:
          break;
        case 0x27:
          break;
        case 0x28:
          break;
        case 0x29:
          break;
        case 0x2a:
          break;
        case 0x2b:
          break;
        case 0x2c:
          g_sub_settings.battery = 1;
          break;
        case 0x2d:
          g_sub_settings.battery = 2;
          break;
        case 0x2e:
          g_sub_settings.battery = 3;
        }
      }
    }
  }
  update_pending = UPDATE_REQUESTED;
}

/* Ghidra address 0x00019f52: ship_settings_dialog */
/* Ship Settings (tree 11). Bug: Tanker battle speed writes the PT Boat byte */

void ship_settings_dialog(void)

{
  int exit_obj;
  int selected_count;
  int child;
  int selected [100];
  int last_obj;
  int first_obj;
  int i;
  OBJECT *child_ob;
  OBJECT *box;
  short exit_button;
  OBJECT *tree;
  short w;
  short h;
  short y;
  short x;
  
  selected_count = 0;
  rsrc_gaddr(R_TREE,0xb,&tree);
  form_center(tree,&x,&y,&w,&h);
  form_dial(FMD_START,0,0,0,0,x,y,w,h);
  objc_draw(tree,0,10,x,y,w,h);
  exit_obj = form_do(tree,0);
  exit_button = exit_obj;
  objc_change(tree,exit_button,0,x,y,w,h,0,0);
  form_dial(FMD_FINISH,0,0,0,0,x,y,w,h);
  g_ship_settings.aggressive[0] = 0;
  g_ship_settings.aggressive[1] = 0;
  g_ship_settings.aggressive[2] = 0;
  g_ship_settings.aggressive[3] = 0;
  g_ship_settings.aggressive[4] = 0;
  if ((exit_button != 44) && (exit_button == 43)) {
    i = tree->ob_head;
    first_obj = i;
    last_obj = tree->ob_tail;
    box = tree + i;
    for (; i <= last_obj; i = i + 1) {
      child = box->ob_head;
      if (child != -1) {
        for (; child <= box->ob_tail; child = child + 1) {
          child_ob = tree + child;
          if ((tree[child].ob_state & 1) != 0) {
            selected[selected_count] = child;
            selected_count = selected_count + 1;
          }
        }
      }
      box = tree + box->ob_next;
    }
    for (i = 0; i < selected_count; i = i + 1) {
      if (6 < selected[i]) {
        switch(selected[i]) {
        case 7:
          g_ship_settings.battle_speed[0] = 8;
          break;
        case 8:
          g_ship_settings.battle_speed[0] = 15;
          break;
        case 9:
          g_ship_settings.battle_speed[0] = 30;
          break;
        case 10:
          break;
        case 0xb:
          g_ship_settings.battle_speed[1] = 8;
          break;
        case 0xc:
          g_ship_settings.battle_speed[1] = 15;
          break;
        case 0xd:
          g_ship_settings.battle_speed[1] = 30;
          break;
        case 0xe:
          break;
        case 0xf:
          g_ship_settings.battle_speed[2] = 8;
          break;
        case 0x10:
          g_ship_settings.battle_speed[2] = 15;
          break;
        case 0x11:
          g_ship_settings.battle_speed[2] = 30;
          break;
        case 0x12:
          break;
        case 0x13:
          g_ship_settings.battle_speed[3] = 8;
          break;
        case 0x14:
          g_ship_settings.battle_speed[3] = 15;
          break;
        case 0x15:
          g_ship_settings.battle_speed[3] = 30;
          break;
        case 0x16:
          break;
        case 0x17:
          g_ship_settings.battle_speed[0] = 8;
          break;
        case 0x18:
          g_ship_settings.battle_speed[0] = 15;
          break;
        case 0x19:
          g_ship_settings.battle_speed[0] = 30;
          break;
        case 0x1a:
          g_ship_settings.aggressive[0] = 0xff;
          break;
        case 0x1b:
          g_ship_settings.aggressive[1] = 0xff;
          break;
        case 0x1c:
          g_ship_settings.aggressive[2] = 0xff;
          break;
        case 0x1d:
          g_ship_settings.aggressive[3] = 0xff;
          break;
        case 0x1e:
          g_ship_settings.aggressive[4] = 0xff;
          break;
        case 0x1f:
          break;
        case 0x20:
          break;
        case 0x21:
          g_ship_settings.turn_rate = 2;
          break;
        case 0x22:
          g_ship_settings.turn_rate = 3;
          break;
        case 0x23:
          g_ship_settings.turn_rate = 1;
          break;
        case 0x24:
          break;
        case 0x25:
          break;
        case 0x26:
          g_ship_settings.cruise_speed = 10;
          break;
        case 0x27:
          g_ship_settings.cruise_speed = 24;
          break;
        case 0x28:
          g_ship_settings.cruise_speed = 8;
        }
      }
    }
  }
  update_pending = UPDATE_REQUESTED;
}

/* Ghidra address 0x0001a366: loadout_dialog */
/* Torpedo:mine 24:0 23:2 22:4 21:6 20:8 19:10 into state 0x1D2 / 0xF2. Sets the mine store
   outright, ignoring mines already loaded in tubes; Cancel keeps the old mix */

void loadout_dialog(GameState *gs)

{
  int exit_obj;
  short choice;
  int selected;
  int obj;
  OBJECT *o;
  OBJECT *tree;
  short w;
  short h;
  short y;
  short x;
  
  rsrc_gaddr(R_TREE,0xc,&tree);
  form_center(tree,&x,&y,&w,&h);
  form_dial(FMD_START,0,0,0,0,x,y,w,h);
  objc_draw(tree,0,10,x,y,w,h);
  exit_obj = form_do(tree,0);
  choice = exit_obj;
  objc_change(tree,choice,0,x,y,w,h,0,0);
  form_dial(FMD_FINISH,0,0,0,0,x,y,w,h);
  if ((choice != 9) && (choice == 5)) {
    obj = tree->ob_head;
    exit_obj = obj;
    for (; o = tree + exit_obj, obj <= tree->ob_tail; obj = obj + 1) {
      if ((o->ob_state & 1) != 0) {
        selected = obj;
      }
      exit_obj = o->ob_next;
    }
    if (0 < selected) {
      switch(selected) {
      case 1:
        (gs->sub).tube_panel.torpedoes = 23;
        (gs->sub).mines = 2;
        break;
      case 2:
        (gs->sub).tube_panel.torpedoes = 22;
        (gs->sub).mines = 4;
        break;
      case 3:
        (gs->sub).tube_panel.torpedoes = 20;
        (gs->sub).mines = 8;
        break;
      case 4:
        (gs->sub).tube_panel.torpedoes = 19;
        (gs->sub).mines = 10;
        break;
      case 5:
        break;
      case 6:
        (gs->sub).tube_panel.torpedoes = 21;
        (gs->sub).mines = 6;
        break;
      case 7:
        (gs->sub).tube_panel.torpedoes = 24;
        (gs->sub).mines = 0;
      }
    }
  }
  update_pending = UPDATE_REQUESTED;
}

/* Ghidra address 0x0001bcf4: quit_dialog */
/* Confirm, restore the palette, close VDI and AES, exit */

void quit_dialog(void)

{
  int exit_object;
  Dialog *dlg_mem;
  
  dlg_mem = open_dialog(TREE_QUIT);
  do_dialog(dlg_mem,&exit_object);
  if (exit_object != 3) {
    if (exit_object != 2) {
      return;
    }
    close_dialog(dlg_mem);
    restore_palette();
    v_clsvwk(vdi_handle);
    appl_exit();
    exit(0);
  }
  close_dialog(dlg_mem);
}

/* Ghidra address 0x0001bd76: confirm_new_game */
/* Ask whether to start a new game; OK reloads GAME0 */

bool confirm_new_game(GameState *gs)

{
  int exit_object;
  Dialog *dlg_mem;
  
  dlg_mem = open_dialog(TREE_CONFIRM);
  do_dialog(dlg_mem,&exit_object);
  if (exit_object == 1) {
    load_game(gs,0);
    DisableItem(menu_reports,4);
  }
  close_dialog(dlg_mem);
  return (bool)(exit_object == 1);
}

/* Ghidra address 0x0001c2ae: show_sub_lost */
/* Sub lost: back to the main screen and the periscope view, then the crack across the view
   (pic_cracked_view) and the screen wipe */

void show_sub_lost(GameState *gs)

{
  int j;
  int i;
  Rect dst;
  
  if (g_map_mode != MAIN_SCREEN) {
    g_map_mode = MAIN_SCREEN;
    g_periscope_mode = VIEW_PERISCOPE;
    redraw_port(port_view,gs);
    redraw_port(port_minichart,gs);
    redraw_port(port_damage,gs);
  }
  if (g_periscope_mode == VIEW_BRIDGE) {
    g_map_mode = MAIN_SCREEN;
    g_periscope_mode = VIEW_PERISCOPE;
    redraw_port(port_view,gs);
  }
  SetPort(port_view);
  copy_rect(&dst,&pic_cracked_view.frame);
  OffsetRect(&dst,50,15);
  DrawPicture(&pic_cracked_view,&dst);
  SetPort(port_panel);
  if (g_status.damaged_systems[SYS_SPEED_GAUGE] == SYSTEM_INTACT) {
    SetRect(&dst,84,16,148,80);
  }
  SetPort(screen_port);
  set_line_color(COLOR_BLUE);
  vswr_mode(vdi_handle,MD_ERASE);
  vsl_type(vdi_handle,USERLINE);
  vsl_udsty(vdi_handle,-0x5556);
  for (i = 199; -1 < i; i = i + -1) {
    MoveTo(0,i);
    LineTo(639,i);
    DELAY_LOOP(j,2000);
  }
}

/* Ghidra address 0x0001ea96: init_dialog_states */
/* Set the dialogs' radio buttons from the current settings */

void init_dialog_states(void)

{
  short w;
  short h;
  short y;
  short x;
  OBJECT *tree;
  
  /* x, y, w and h are never set, in the original too: with redraw 0, objc_change does not use its
     clipping rectangle */
  rsrc_gaddr(R_TREE,1,&tree);
  objc_change(tree,2,0,x,y,w,h,1,0);
  rsrc_gaddr(R_TREE,10,&tree);
  objc_change(tree,0x24,0,x,y,w,h,1,0);
  objc_change(tree,0x1f,0,x,y,w,h,1,0);
  objc_change(tree,0x1a,0,x,y,w,h,1,0);
  objc_change(tree,0x2d,0,x,y,w,h,1,0);
  objc_change(tree,0x15,0,x,y,w,h,1,0);
  objc_change(tree,0x10,0,x,y,w,h,1,0);
  objc_change(tree,0xb,0,x,y,w,h,1,0);
  objc_change(tree,6,0,x,y,w,h,1,0);
  rsrc_gaddr(R_TREE,0xb,&tree);
  objc_change(tree,0x26,0,x,y,w,h,1,0);
  objc_change(tree,0x21,0,x,y,w,h,1,0);
  objc_change(tree,8,0,x,y,w,h,1,0);
  objc_change(tree,0xc,0,x,y,w,h,1,0);
  objc_change(tree,0x10,0,x,y,w,h,1,0);
  objc_change(tree,0x14,0,x,y,w,h,1,0);
  objc_change(tree,0x18,0,x,y,w,h,1,0);
  objc_change(tree,0x1a,0,x,y,w,h,1,0);
  objc_change(tree,0x1b,0,x,y,w,h,1,0);
  rsrc_gaddr(R_TREE,0xc,&tree);
  objc_change(tree,4,0,x,y,w,h,1,0);
}
