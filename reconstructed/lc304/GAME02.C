/*
 * game.c - Gato game logic and user interface
 *
 * Reconstructed from GATO.PRG with Ghidra. Function bodies retain the
 * decompiler's control flow and the project's hand-applied names, types,
 * local names, comments, call fixups, and switch overrides. See ../README.md.
 */

#include <GATO.H>

/* Ghidra address 0x0001972c: ask_date */
/* Please enter the month and day */

void ask_date()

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
    DrawChar('_');
    DrawChar('_');
    DrawChar('/');
    DrawChar('_');
    DrawChar('_');
    do {
      do {
        value = gemdos(Crawcin);
        month_tens = value;
      } while ((_ctype[month_tens + 1] & _N) == _NONE);
    } while ('1' < month_tens);
    MoveTo(270,90);
    DrawChar(month_tens);
    DrawChar('_');
    DrawChar('/');
    DrawChar('_');
    DrawChar('_');
    do {
      do {
        value = gemdos(Crawcin);
        month_ones = value;
      } while ((_ctype[month_ones + 1] & _N) == _NONE);
    } while ((month_tens != '0') && ((month_tens != '1' || ('2' < month_ones))));
    MoveTo(270,90);
    DrawChar(month_tens);
    DrawChar(month_ones);
    DrawChar('/');
    DrawChar('_');
    DrawChar('_');
    do {
      do {
        value = gemdos(Crawcin);
        day_tens = value;
      } while ((_ctype[day_tens + 1] & _N) == _NONE);
    } while ('3' < day_tens);
    MoveTo(270,90);
    DrawChar(month_tens);
    DrawChar(month_ones);
    DrawChar('/');
    DrawChar(day_tens);
    DrawChar('_');
    do {
      do {
        value = gemdos(Crawcin);
        day_ones = value;
      } while ((_ctype[day_ones + 1] & _N) == _NONE);
    } while ((day_tens == '3') && ('1' < day_ones));
    MoveTo(270,90);
    DrawChar(month_tens);
    DrawChar(month_ones);
    DrawChar('/');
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

/* Ghidra address 0x00019af4: parse_number */
/* Decimal digits to int */

int parse_number(s)
char *s;

{
  int value;
  int i;
  
  value = 0;
  for (i = 0; ('/' < s[i] && (s[i] < ':')); i = i + 1) {
    value = s[i] + value * 10 + -0x30;
  }
  return value;
}

/* Ghidra address 0x00019b54: sub_settings_dialog */
/* Submarine Settings (tree 10). Bug: Turn Rate Medium/Fast swapped */

void sub_settings_dialog()

{
  int exit_obj;
  int selected_count;
  int child;
  int selected [40];
  int last_obj;
  int i;
  OBJECT *box;
  short exit_button;
  OBJECT *tree;
  short w;
  short h;
  short y;
  short x;
  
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
    last_obj = tree->ob_tail;
    box = tree + i;
    for (; i <= last_obj; i = i + 1) {
      child = box->ob_head;
      if (child != -1) {
        for (; child <= box->ob_tail; child = child + 1) {
          if ((tree[child].ob_state & 1) != 0) {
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

void ship_settings_dialog()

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

void loadout_dialog(gs)
GameState *gs;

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

/* Ghidra address 0x0001a5b8: island_at */
/* Terrain at a point on the map, from the colour of the map picture P.1 there: colour 3
   TERRAIN_SHOAL (the shallows round an island: the sub runs aground, ships steer away, rescues
   happen here), 0 TERRAIN_LAND (the sub is lost), 1/2 TERRAIN_WATER */

Terrain island_at(x,y)
int x;
int y;

{
  Terrain terrain;
  short index;
  short pel;
  
  xbios(Setscreen,pic_map_screen.fd_addr,-1,-1);
  v_get_pixel(vdi_handle,x + 248,y + 70,&pel,&index);
  xbios(Setscreen,phys_screen,-1,-1);
  if (index == 3) {
    terrain = TERRAIN_SHOAL;
  }
  if (index == 2) {
    terrain = TERRAIN_WATER;
  }
  if (index == 1) {
    terrain = TERRAIN_WATER;
  }
  if (index == 0) {
    terrain = TERRAIN_LAND;
  }
  return terrain;
}

/* Ghidra address 0x0001a662: draw_patrol_chart */
/* Patrol area chart with islands and traces */

void draw_patrol_chart()

{
  Rect r;
  Rect r2;
  
  SetRect(&r,0,0,19,129);
  SetRect(&r2,248,70,268,199);
  CopyBits(&pic_map_screen,&r,&r2);
  SetRect(&r,371,0,391,129);
  SetRect(&r2,619,70,639,199);
  CopyBits(&pic_map_screen,&r,&r2);
  SetRect(&r,20,1,370,128);
  vswr_mode(vdi_handle,MD_REPLACE);
  vsf_interior(vdi_handle,FIS_SOLID);
  set_fill_color(COLOR_BLUE);
  FillRect(&r,qd->black);
  vsl_color(vdi_handle,COLOR_WHITE);
  vsl_type(vdi_handle,USERLINE);
  vsl_udsty(vdi_handle,0xaaaa);
  MoveTo(20,32);
  LineTo(370,32);
  MoveTo(20,64);
  LineTo(370,64);
  MoveTo(20,96);
  LineTo(370,96);
  MoveTo(20,128);
  LineTo(370,128);
  vsl_type(vdi_handle,SOLID);
  MoveTo(0,0);
  LineTo(391,0);
  MoveTo(90,1);
  LineTo(90,128);
  MoveTo(160,1);
  LineTo(160,128);
  MoveTo(230,1);
  LineTo(230,128);
  MoveTo(300,1);
  LineTo(300,128);
  MoveTo(370,1);
  LineTo(370,128);
  MoveTo(440,1);
  LineTo(440,128);
  SetRect(&r,chart_pictures[CHART_ISLAND_Q16].frame.left + 37,chart_pictures[CHART_ISLAND_Q16].frame.top + 8,
          chart_pictures[CHART_ISLAND_Q16].frame.right / 2 + 37,
          chart_pictures[CHART_ISLAND_Q16].frame.bottom / 2 + 8);
  DrawPicture(chart_pictures + CHART_ISLAND_Q16,&r);
  SetRect(&r,chart_pictures[CHART_ISLAND_Q18].frame.left + 178,chart_pictures[CHART_ISLAND_Q18].frame.top + 6,
          chart_pictures[CHART_ISLAND_Q18].frame.right / 2 + 178,
          chart_pictures[CHART_ISLAND_Q18].frame.bottom / 2 + 6);
  DrawPicture(chart_pictures + CHART_ISLAND_Q18,&r);
  SetRect(&r,chart_pictures[CHART_ISLAND_Q19].frame.left + 245,chart_pictures[CHART_ISLAND_Q19].frame.top + 10,
          chart_pictures[CHART_ISLAND_Q19].frame.right / 2 + 245,
          chart_pictures[CHART_ISLAND_Q19].frame.bottom / 2 + 10);
  DrawPicture(chart_pictures + CHART_ISLAND_Q19,&r);
  SetRect(&r,chart_pictures[CHART_ISLAND_Q11].frame.left + 45,chart_pictures[CHART_ISLAND_Q11].frame.top + 42,
          chart_pictures[CHART_ISLAND_Q11].frame.right / 2 + 45,chart_pictures[CHART_ISLAND_Q11].frame.bottom / 2 + 42);
  DrawPicture(chart_pictures + CHART_ISLAND_Q11,&r);
  SetRect(&r,chart_pictures[CHART_ISLAND_Q13].frame.left + 180,chart_pictures[CHART_ISLAND_Q13].frame.top + 40,
          chart_pictures[CHART_ISLAND_Q13].frame.right / 2 + 180,
          chart_pictures[CHART_ISLAND_Q13].frame.bottom / 2 + 40);
  DrawPicture(chart_pictures + CHART_ISLAND_Q13,&r);
  SetRect(&r,chart_pictures[CHART_ISLAND_Q14].frame.left + 250,chart_pictures[CHART_ISLAND_Q14].frame.top + 40,
          chart_pictures[CHART_ISLAND_Q14].frame.right / 2 + 250,
          chart_pictures[CHART_ISLAND_Q14].frame.bottom / 2 + 40);
  DrawPicture(chart_pictures + CHART_ISLAND_Q14,&r);
  SetRect(&r,chart_pictures[CHART_ISLAND_Q6].frame.left + 35,chart_pictures[CHART_ISLAND_Q6].frame.top + 74,
          chart_pictures[CHART_ISLAND_Q6].frame.right / 2 + 35,chart_pictures[CHART_ISLAND_Q6].frame.bottom / 2 + 74);
  DrawPicture(chart_pictures + CHART_ISLAND_Q6,&r);
  SetRect(&r,chart_pictures[CHART_ISLAND_Q9].frame.left + 245,chart_pictures[CHART_ISLAND_Q9].frame.top + 72,
          chart_pictures[CHART_ISLAND_Q9].frame.right / 2 + 245,chart_pictures[CHART_ISLAND_Q9].frame.bottom / 2 + 72)
  ;
  DrawPicture(chart_pictures + CHART_ISLAND_Q9,&r);
  SetRect(&r,chart_pictures[CHART_ISLAND_Q10].frame.left + 315,chart_pictures[CHART_ISLAND_Q10].frame.top + 79,
          chart_pictures[CHART_ISLAND_Q10].frame.right / 2 + 315,chart_pictures[CHART_ISLAND_Q10].frame.bottom / 2 + 79)
  ;
  DrawPicture(chart_pictures + CHART_ISLAND_Q10,&r);
  SetRect(&r,chart_pictures[CHART_ISLAND_Q2].frame.left + 110,chart_pictures[CHART_ISLAND_Q2].frame.top + 106,
          chart_pictures[CHART_ISLAND_Q2].frame.right / 2 + 110,chart_pictures[CHART_ISLAND_Q2].frame.bottom / 2 + 106
         );
  DrawPicture(chart_pictures + CHART_ISLAND_Q2,&r);
  SetRect(&r,chart_pictures[CHART_ISLAND_Q4].frame.left + 255,chart_pictures[CHART_ISLAND_Q4].frame.top + 101,
          chart_pictures[CHART_ISLAND_Q4].frame.right / 2 + 255,chart_pictures[CHART_ISLAND_Q4].frame.bottom / 2 + 101
         );
  DrawPicture(chart_pictures + CHART_ISLAND_Q4,&r);
  SetRect(&r,chart_pictures[CHART_ISLAND_Q5].frame.left + 320,chart_pictures[CHART_ISLAND_Q5].frame.top + 108,
          chart_pictures[CHART_ISLAND_Q5].frame.right / 2 + 320,chart_pictures[CHART_ISLAND_Q5].frame.bottom / 2 + 108
         );
  DrawPicture(chart_pictures + CHART_ISLAND_Q5,&r);
}

/* Ghidra address 0x0001b01e: draw_quadrant_chart */

void draw_quadrant_chart(quadrant)
int quadrant;

{
  int i;
  Rect r;
  short centre_h;
  short centre_v;
  bool has_island;
  short port_left;
  short port_top;
  
  has_island = false;
  copy_mfdb(&screen_mfdb,&pic_main_screen,port_rects + 1);
  if (1 < quadrant) {
    switch(quadrant) {
    case 2:
      SetRect(&r,chart_pictures[CHART_ISLAND_Q2].frame.left + 40,chart_pictures[CHART_ISLAND_Q2].frame.top + 20,
              chart_pictures[CHART_ISLAND_Q2].frame.right + 40,chart_pictures[CHART_ISLAND_Q2].frame.bottom + 20);
      DrawPicture(chart_pictures + CHART_ISLAND_Q2,&r);
      has_island = true;
      break;
    case 3:
      break;
    case 4:
      SetRect(&r,chart_pictures[CHART_ISLAND_Q4].frame.left + 50,chart_pictures[CHART_ISLAND_Q4].frame.top + 10,
              chart_pictures[CHART_ISLAND_Q4].frame.right + 50,chart_pictures[CHART_ISLAND_Q4].frame.bottom + 10);
      DrawPicture(chart_pictures + CHART_ISLAND_Q4,&r);
      has_island = true;
      break;
    case 5:
      SetRect(&r,chart_pictures[CHART_ISLAND_Q5].frame.left + 40,chart_pictures[CHART_ISLAND_Q5].frame.top + 24,
              chart_pictures[CHART_ISLAND_Q5].frame.right + 40,chart_pictures[CHART_ISLAND_Q5].frame.bottom + 24);
      DrawPicture(chart_pictures + CHART_ISLAND_Q5,&r);
      has_island = true;
      break;
    case 6:
      SetRect(&r,chart_pictures[CHART_ISLAND_Q6].frame.left + 30,chart_pictures[CHART_ISLAND_Q6].frame.top + 20,
              chart_pictures[CHART_ISLAND_Q6].frame.right + 30,chart_pictures[CHART_ISLAND_Q6].frame.bottom + 20);
      DrawPicture(chart_pictures + CHART_ISLAND_Q6,&r);
      has_island = true;
      break;
    case 7:
      break;
    case 8:
      break;
    case 9:
      SetRect(&r,chart_pictures[CHART_ISLAND_Q9].frame.left + 30,chart_pictures[CHART_ISLAND_Q9].frame.top + 16,
              chart_pictures[CHART_ISLAND_Q9].frame.right + 30,chart_pictures[CHART_ISLAND_Q9].frame.bottom + 16);
      DrawPicture(chart_pictures + CHART_ISLAND_Q9,&r);
      has_island = true;
      break;
    case 10:
      SetRect(&r,chart_pictures[CHART_ISLAND_Q10].frame.left + 30,chart_pictures[CHART_ISLAND_Q10].frame.top + 30,
              chart_pictures[CHART_ISLAND_Q10].frame.right + 30,chart_pictures[CHART_ISLAND_Q10].frame.bottom + 30);
      DrawPicture(chart_pictures + CHART_ISLAND_Q10,&r);
      has_island = true;
      break;
    case 0xb:
      SetRect(&r,chart_pictures[CHART_ISLAND_Q11].frame.left + 50,chart_pictures[CHART_ISLAND_Q11].frame.top + 20,
              chart_pictures[CHART_ISLAND_Q11].frame.right + 50,chart_pictures[CHART_ISLAND_Q11].frame.bottom + 20);
      DrawPicture(chart_pictures + CHART_ISLAND_Q11,&r);
      has_island = true;
      break;
    case 0xc:
      break;
    case 0xd:
      SetRect(&r,chart_pictures[CHART_ISLAND_Q13].frame.left + 40,chart_pictures[CHART_ISLAND_Q13].frame.top + 16,
              chart_pictures[CHART_ISLAND_Q13].frame.right + 40,chart_pictures[CHART_ISLAND_Q13].frame.bottom + 16);
      DrawPicture(chart_pictures + CHART_ISLAND_Q13,&r);
      has_island = true;
      break;
    case 0xe:
      SetRect(&r,chart_pictures[CHART_ISLAND_Q14].frame.left + 40,chart_pictures[CHART_ISLAND_Q14].frame.top + 16,
              chart_pictures[CHART_ISLAND_Q14].frame.right + 40,chart_pictures[CHART_ISLAND_Q14].frame.bottom + 16);
      DrawPicture(chart_pictures + CHART_ISLAND_Q14,&r);
      has_island = true;
      break;
    case 0xf:
      break;
    case 0x10:
      SetRect(&r,chart_pictures[CHART_ISLAND_Q16].frame.left + 34,chart_pictures[CHART_ISLAND_Q16].frame.top + 16,
              chart_pictures[CHART_ISLAND_Q16].frame.right + 34,chart_pictures[CHART_ISLAND_Q16].frame.bottom + 16);
      DrawPicture(chart_pictures + CHART_ISLAND_Q16,&r);
      has_island = true;
      break;
    case 0x11:
      break;
    case 0x12:
      SetRect(&r,chart_pictures[CHART_ISLAND_Q18].frame.left + 36,chart_pictures[CHART_ISLAND_Q18].frame.top + 12,
              chart_pictures[CHART_ISLAND_Q18].frame.right + 36,chart_pictures[CHART_ISLAND_Q18].frame.bottom + 12);
      DrawPicture(chart_pictures + CHART_ISLAND_Q18,&r);
      has_island = true;
      break;
    case 0x13:
      SetRect(&r,chart_pictures[CHART_ISLAND_Q19].frame.left + 30,chart_pictures[CHART_ISLAND_Q19].frame.top + 20,
              chart_pictures[CHART_ISLAND_Q19].frame.right + 30,chart_pictures[CHART_ISLAND_Q19].frame.bottom + 20);
      DrawPicture(chart_pictures + CHART_ISLAND_Q19,&r);
      has_island = true;
    }
  }
  if (has_island) {
    vswr_mode(vdi_handle,MD_XOR);
    vsf_interior(vdi_handle,FIS_HOLLOW);
    vsl_type(vdi_handle,DOT);
    vsl_color(vdi_handle,COLOR_WHITE);
    centre_h = (r.right - r.left) / 2 + r.left;
    centre_v = (r.bottom - r.top) / 2 + r.top;
    port_left = (qd->thePort->portRect).left;
    port_top = (qd->thePort->portRect).top;
    HideCursor();
    v_ellipse(vdi_handle,port_left + centre_h,port_top + centre_v,
              (r.right - r.left) / 2 + 10,(r.bottom - r.top) / 2 + 5);
    ShowCursor();
  }
  vswr_mode(vdi_handle,MD_REPLACE);
  vsl_type(vdi_handle,SOLID);
  vsl_color(vdi_handle,COLOR_WHITE);
  for (i = 27; i < 130; i = i + 27) {
    MoveTo(i,0);
    LineTo(i,2);
    MoveTo(i,63);
    LineTo(i,61);
    MoveTo(i + 1,0);
    LineTo(i + 1,2);
    MoveTo(i + 1,63);
    LineTo(i + 1,61);
  }
  for (i = 13; i < 58; i = i + 13) {
    MoveTo(0,i);
    LineTo(4,i);
    MoveTo(136,i);
    LineTo(132,i);
  }
}

/* Ghidra address 0x0001b7e4: redraw_all */
/* Redraw every visible port */

void redraw_all(gs)
GameState *gs;

{
  GrafPort *port;
  
  GetPort(&port);
  redraw_port(port_instruments,gs);
  if (g_periscope_mode != VIEW_BRIDGE) {
    redraw_port(port_minichart,gs);
    redraw_port(port_damage,gs);
    redraw_port(port_view,gs);
  }
  if (g_map_mode != MAIN_SCREEN) {
    redraw_port(port_mine_control,gs);
    redraw_port(port_map,gs);
  }
  if ((g_map_mode == MAIN_SCREEN) && (g_periscope_mode == VIEW_BRIDGE)) {
    redraw_port(port_minichart,gs);
    redraw_port(port_damage,gs);
    redraw_port(port_view,gs);
  }
  redraw_port(port_panel,gs);
  SetPort(port);
}

/* Ghidra address 0x0001b8bc: redraw_port */
/* Redraw one window: control panel, charts, periscope or radar */

void redraw_port(port,gs)
GrafPort *port;
GameState *gs;

{
  DamageSystem i;
  Rect dst;
  Rect r2;
  Rect r;
  
  SetPort(port);
  if (port == port_instruments) {
    copy_mfdb(&screen_mfdb,&pic_main_screen,port_rects);
    radar_draw_scope(gs);
    if (g_status.damaged_systems[SYS_DEPTH_GAUGE] == SYSTEM_INTACT) {
      draw_dial_digits(&(gs->sub).depth);
    }
    if (g_status.damaged_systems[SYS_SPEED_GAUGE] == SYSTEM_INTACT) {
      draw_dial_digits(&(gs->sub).speed);
    }
    if (g_status.damaged_systems[SYS_HEADING_GAUGE] == SYSTEM_INTACT) {
      draw_dial_digits(&(gs->sub).heading);
    }
  }
  if (port == port_minichart) {
    draw_quadrant_chart((gs->sub).x10 / 5000 + 1 + (3 - (gs->sub).y10 / 5000) * 5);
  }
  if (port == port_damage) {
    copy_mfdb(&screen_mfdb,&pic_main_screen,port_rects + 2);
    for (i = SYS_PERISCOPE; i < DAMAGE_SYSTEM_COUNT; i = i + SYS_CONTROL_ROOM) {
      draw_damage_panel(&gs->sub,i);
    }
  }
  if (port == port_view) {
    draw_view_background(gs);
  }
  if (port == port_panel) {
    copy_mfdb(&screen_mfdb,&pic_main_screen,port_rects + 4);
    draw_control_panel(&gs->sub);
    if (g_status.damaged_systems[SYS_SPEED_GAUGE] == SYSTEM_DAMAGED) {
      copy_rect(&dst,&pic_cracked_gauge.frame);
      OffsetRect(&dst,114,15);
      DrawPicture(&pic_cracked_gauge,&dst);
    }
    if (g_status.damaged_systems[SYS_HEADING_GAUGE] == SYSTEM_DAMAGED) {
      copy_rect(&dst,&pic_cracked_gauge.frame);
      OffsetRect(&dst,208,15);
      DrawPicture(&pic_cracked_gauge,&dst);
    }
    if (g_status.damaged_systems[SYS_DEPTH_GAUGE] == SYSTEM_DAMAGED) {
      copy_rect(&dst,&pic_cracked_gauge.frame);
      OffsetRect(&dst,20,15);
      DrawPicture(&pic_cracked_gauge,&dst);
    }
  }
  if (port == port_map) {
    draw_patrol_chart();
  }
  if (port == port_mine_control) {
    SetRect(&r,0,0,247,65);
    SetRect(&r2,0,133,247,199);
    CopyBits(&pic_map_screen,&r,&r2);
    for (i = 1; i < 11; i = i + 1) {
      if (((gs->sub).tube_panel.tubes[i].is_mine == LOAD_MINE) &&
         ((gs->sub).tube_panel.tubes[i].run_time < 1)) {
        vsf_color(vdi_handle,COLOR_BLUE);
        vsf_style(vdi_handle,PAT_SHADE_1);
        vsl_color(vdi_handle,COLOR_BLUE);
        vsm_color(vdi_handle,COLOR_BLUE);
        vsf_interior(vdi_handle,FIS_SOLID);
        InvertRect(mine_rects + i);
      }
    }
    redraw_mines_left(&gs->sub);
  }
}

/* Ghidra address 0x0001bc72: save_load_dialog */
bool save_load_dialog(gs,slot)
GameState *gs;
int slot;

{
  bool loaded;
  int exit_object;
  Dialog *dlg_mem;
  
  loaded = false;
  dlg_mem = open_dialog(TREE_LOAD_SAVE);
  do_dialog(dlg_mem,&exit_object);
  if (exit_object == 2) {
    save_game(gs,slot);
  }
  else if ((exit_object != 3) && (exit_object == 1)) {
    load_game(gs,slot);
    loaded = true;
  }
  close_dialog(dlg_mem);
  return loaded;
}

/* Ghidra address 0x0001bcf4: quit_dialog */
/* Confirm, restore the palette, close VDI and AES, exit */

void quit_dialog()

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

bool confirm_new_game(gs)
GameState *gs;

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
  return exit_object == 1;
}

/* Ghidra address 0x0001bde6: save_game */
/* GAMEn: state 3658, 0x1BAA8 52, 0x1BA80 40, 0x1CCC3 11, 0x1BB04 17, 0x1CD30 178, 0x1BADC 26. A
   missing GAMEn is created (dopen falls back to Fcreate) */

void save_game(gs,slot)
GameState *gs;
int slot;

{
  int i;
  int fd;
  
  save_name[4] = (char)slot + 48;
  FSOpen(save_name,0,&fd);
  FSWrite(fd,0xe4a,gs);
  FSWrite(fd,0x34,&g_status);
  FSWrite(fd,0x28,&g_condition);
  FSWrite(fd,0xb,&g_sub_settings);
  FSWrite(fd,0x11,&g_ship_settings);
  FSWrite(fd,0xb2,g_name_used);
  FSWrite(fd,0x1a,&g_progress);
  FSClose(fd);
  for (i = 0; i < 400000; i = i + 1) {
  }
}

/* Ghidra address 0x0001beec: load_game */
/* Read GAMEn's seven blocks; a missing file is created empty (dopen falls back to Fcreate) and
   nothing is loaded */

void load_game(gs,slot)
GameState *gs;
int slot;

{
  int j;
  int sunk_count;
  int i;
  int fd;
  
  load_name[4] = (char)slot + 48;
  sunk_count = 0;
  FSOpen(load_name,0,&fd);
  FSRead(fd,0xe4a,gs);
  FSRead(fd,0x34,&g_status);
  FSRead(fd,0x28,&g_condition);
  FSRead(fd,0xb,&g_sub_settings);
  FSRead(fd,0x11,&g_ship_settings);
  FSRead(fd,0xb2,g_name_used);
  FSRead(fd,0x1a,&g_progress);
  FSClose(fd);
  unused_flag = 0;
  if (!(gs->sub).mission.accomplished && (slot != 0)) {
    EnableItem(menu_mission,2);
  }
  else {
    DisableItem(menu_mission,2);
  }
  if ((g_status.detection < 14400) || (g_progress.task_done != TASK_IN_PROGRESS)) {
    EnableItem(menu_settings,1);
    EnableItem(menu_special,1);
    EnableItem(menu_mission,1);
    EnableItem(menu_mission,15);
    if (g_status.time_scale == 10) {
      CheckItem(menu_special,1,1);
    }
    else {
      CheckItem(menu_special,1,0);
    }
  }
  else {
    DisableItem(menu_settings,1);
    CheckItem(menu_special,1,0);
    DisableItem(menu_special,1);
    DisableItem(menu_mission,1);
    DisableItem(menu_mission,15);
  }
  if (g_status.daytime == NIGHT_TIME) {
    DisableItem(menu_settings,5);
    EnableItem(menu_settings,4);
  }
  else {
    DisableItem(menu_settings,4);
    EnableItem(menu_settings,5);
  }
  CheckItem(menu_settings,2,(char)g_status.sound_on);
  if (g_status.suspended == GAME_RUNNING) {
    DisableItem(menu_game,2);
    EnableItem(menu_game,1);
  }
  else {
    DisableItem(menu_game,1);
    EnableItem(menu_game,2);
  }
  for (i = 0; i < SHIP_NAME_COUNT; i = i + 1) {
    if (0 < g_name_used[i]) {
      sunk_count = sunk_count + 1;
    }
  }
  if (79 < sunk_count) {
    DisableItem(menu_mission,1);
    DisableItem(menu_mission,15);
  }
  if ((char)(gs->sub).mission.hours < 15) {
    DisableItem(menu_reports,4);
  }
  else {
    EnableItem(menu_reports,4);
  }
  if (g_status.damaged_systems[SYS_RADIO] == SYSTEM_DAMAGED) {
    DisableItem(menu_special,3);
  }
  else {
    EnableItem(menu_special,3);
  }
  for (j = 0; j < 400000; j = j + 1) {
  }
}

/* Ghidra address 0x0001c2ae: show_sub_lost */
/* Sub lost: back to the main screen and the periscope view, then the crack across the view
   (pic_cracked_view) and the screen wipe */

void show_sub_lost(gs)
GameState *gs;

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
    for (j = 0; j < 2000; j = j + 1) {
    }
  }
}

/* Ghidra address 0x0001c468: ship_hit */
/* A torpedo or mine hit on a ship: water-plume animation on the periscope view (bigger for HIT_SUNK
   than HIT_DAMAGED), the sinking date into the name table, the subtender message, the
   Destroy-mission check */

void ship_hit(ship,mission,gs,kind)
ShipSlot *ship;
MissionHeader *mission;
GameState *gs;
HitResult kind;

{
  short course;
  int j;
  int k;
  int i;
  int delay;
  int dist;
  int width;
  int count;
  int inset;
  int bearing;
  Rect plume;
  int plume_left;
  int rows_per_step;
  int line_y;
  int top_y;
  
  k = 0;
  SetPort(port_view);
  if (kind == HIT_SUNK) {
    ship->hit_points = 99;
    collect_visible_ships(gs);
    collect_visible_islands(gs);
    sort_periscope_targets_by_distance();
    draw_periscope_view(gs);
    ship->hit_points = 0;
    if (ship->ship_class != SUB_TENDER) {
      g_name_used[ship->name_index] = g_date;
      for (i = 1; i <= (char)(gs->sub).mission.ship_count; i = i + 1) {
        if ((gs->sub).ships[i].hit_points < 1) {
          k = k + 1;
        }
      }
      if ((char)(gs->sub).mission.ship_count <= k) {
        EnableItem(menu_special,1);
        EnableItem(menu_settings,1);
        EnableItem(menu_mission,1);
        EnableItem(menu_mission,15);
      }
    }
  }
  if (g_map_mode == MAIN_SCREEN) {
    if ((((((gs->sub).periscope.up != PERISCOPE_DOWN) && ((gs->sub).depth.value < 5101)) &&
         (g_status.damaged_systems[SYS_PERISCOPE] == SYSTEM_INTACT)) || (g_periscope_mode == VIEW_BRIDGE)) &&
       (dist = distance((gs->sub).x10,(gs->sub).y10,ship->x10,ship->y10),
       dist < 3150)) {
      course = course_to((gs->sub).x10,(gs->sub).y10,ship->x10,ship->y10);
      bearing = ((course -
                 ((char)(gs->sub).periscope.direction * 90 + (gs->sub).heading.value / 100))
                + 360) % 360;
      if (((270 < bearing) && (bearing < 360)) || ((-46 < bearing && (bearing < 46)))) {
        if (180 < bearing) {
          bearing = bearing + -360;
        }
        copy_rect(&plume,&view_pictures
                          [(((ship->course - (gs->sub).heading.value) +
                             (char)(gs->sub).periscope.direction * -9000 + 73500) % 36000) /
                           3000 + (char)ship->ship_class * 12].frame);
        k = plume.right;
        i = plume.bottom;
        if (1600 < dist) {
          k = (k * 1600) / dist;
          i = (i * 1600) / dist;
        }
        width = (k * 1600) / dist;
        dist = (i * 1600) / dist;
        plume.left = ((short)((bearing * 319) / 45) + 319) - (short)((width / 4) / 2);
        plume.bottom = (dist / 4);
        plume.top = ((short)g_status.horizon_y + -1) - plume.bottom;
        plume.right = width / 4 + plume.left;
        plume.bottom = plume.bottom + plume.top;
        if (kind == HIT_DAMAGED) {
          InsetRect(&plume,(plume.right - plume.left) / 4,
                    (plume.bottom - plume.top) / 4);
        }
        i = g_status.horizon_y - ((g_status.horizon_y - plume.top) * 3) / 4;
        j = (plume.left + plume.right + -14) / 2;
        k = (plume.right - plume.left) / 12;
        plume_left = j - k;
        k = k + j;
        rows_per_step = (g_status.horizon_y - plume.top) / (k - plume_left) << 2;
        inset = 0;
        count = 0;
        for (j = g_status.horizon_y; i <= j; j = j + -1) {
          if (count == rows_per_step) {
            inset = inset + 1;
            count = 0;
          }
          vsl_color(vdi_handle,COLOR_BLUE);
          vswr_mode(vdi_handle,MD_REPLACE);
          xbios(Setscreen,back_screen.fd_addr,-1,-1);
          MoveTo(inset + plume_left,j);
          LineTo(k - inset,j);
          if ((g_periscope_mode != VIEW_BRIDGE) &&
             (((inset + plume_left < 94 || (k - inset < 94)) ||
              ((545 < inset + plume_left || (545 < k - inset)))))) {
            xbios(Setscreen,back_screen.fd_addr,-1,-1);
            draw_periscope_mask_upper_left();
            draw_periscope_mask_lower_left();
            draw_periscope_mask_upper_right();
            draw_periscope_mask_lower_right();
          }
          xbios(Setscreen,phys_screen,-1,-1);
          copy_mfdb(&screen_mfdb,&back_screen,port_rects + 3);
          SetPort(port_instruments);
          radar_update(gs);
          SetPort(port_view);
          count = count + 1;
        }
        inset = inset + -1;
        count = rows_per_step;
        for (; i < g_status.horizon_y; i = i + 1) {
          if (count == rows_per_step) {
            inset = inset + -1;
            count = 0;
          }
          vsl_color(vdi_handle,COLOR_WHITE);
          vswr_mode(vdi_handle,MD_REPLACE);
          xbios(Setscreen,back_screen.fd_addr,-1,-1);
          MoveTo(inset + plume_left,i);
          LineTo(k - inset,i);
          if ((g_periscope_mode != VIEW_BRIDGE) &&
             ((((inset + plume_left < 94 || (k - inset < 94)) || (545 < inset + plume_left)) ||
              (545 < k - inset)))) {
            xbios(Setscreen,back_screen.fd_addr,-1,-1);
            draw_periscope_mask_upper_left();
            draw_periscope_mask_lower_left();
            draw_periscope_mask_upper_right();
            draw_periscope_mask_lower_right();
            xbios(Setscreen,phys_screen,-1,-1);
          }
          xbios(Setscreen,phys_screen,-1,-1);
          copy_mfdb(&screen_mfdb,&back_screen,port_rects + 3);
          SetPort(port_instruments);
          radar_update(gs);
          SetPort(port_view);
          count = count + 1;
        }
        if (kind == HIT_SUNK) {
          play_sound((char *)snd_explosion_1);
          for (delay = 0; delay < 16000; delay = delay + 1) {
          }
          play_sound((char *)snd_explosion_2);
          set_line_color(COLOR_RED);
          vswr_mode(vdi_handle,MD_REPLACE);
          for (k = 0; k < 30; k = k + 1) {
            xbios(Setscreen,back_screen.fd_addr,-1,-1);
            line_y = g_status.horizon_y;
            i = plume.left + (plume.right - plume.left) / 2;
            j = xbios(Random);
            if (j < 0) {
              j = xbios(Random);
              j = -j;
            }
            else {
              j = xbios(Random);
            }
            j = plume.left + j % (plume.right - plume.left);
            top_y = plume.top;
            MoveTo(i,line_y);
            LineTo(j,top_y);
            if ((g_periscope_mode != VIEW_BRIDGE) &&
               (((i < 94 || (j < 94)) || ((545 < i || (545 < j)))))) {
              xbios(Setscreen,back_screen.fd_addr,-1,-1);
              draw_periscope_mask_upper_left();
              draw_periscope_mask_lower_left();
              draw_periscope_mask_upper_right();
              draw_periscope_mask_lower_right();
            }
            xbios(Setscreen,phys_screen,-1,-1);
            copy_mfdb(&screen_mfdb,&back_screen,port_rects + 3);
            SetPort(port_instruments);
            radar_update(gs);
            SetPort(port_view);
          }
        }
      }
    }
  }
  else {
    play_sound((char *)snd_explosion_1);
    for (delay = 0; delay < 16000; delay = delay + 1) {
    }
    play_sound((char *)snd_explosion_2);
  }
  if ((ship->ship_class == SUB_TENDER) && (kind == HIT_SUNK)) {
    alert("That was a good shot");
    alert("Too bad it was your subtender!");
  }
  if (((((ship->ship_class != SUB_TENDER) && (kind == HIT_SUNK)) &&
       (mission->category == MISSION_DESTROY)) &&
      ((g_progress.task_done == TASK_IN_PROGRESS &&
       ((g_progress.mission_count = g_progress.mission_count + 1,
        (char)mission->required == g_progress.mission_count ||
        ((char)mission->ship_count <= g_progress.mission_count)))))) &&
     (((char)mission->hours < 15 ||
      (g_progress.mission_clock < (char)mission->hours * 3600)))) {
    alert("Required number of ships have been sunk.");
    alert("Return to allied area.");
    g_progress.task_done = TASK_DONE;
  }
  SetPort(port_instruments);
  if ((0 < ship->echo_timer) && ((gs->sub).depth.value < 4600)) {
    draw_dot(ship->echo_x,ship->echo_y);
  }
  SetPort(port_view);
  if (kind == HIT_SUNK) {
    if (g_map_mode == MAIN_SCREEN) {
      draw_view_background(gs);
    }
  }
  else {
    collect_visible_ships(gs);
    collect_visible_islands(gs);
    sort_periscope_targets_by_distance();
    draw_periscope_view(gs);
  }
}

