/*
 * periscope.c - The periscope and bridge view: sky, sea, targets, islands and the view mask
 *
 * Reconstructed from GATO.PRG with Ghidra. Function bodies retain the
 * decompiler's control flow and the project's hand-applied names, types,
 * local names, comments, call fixups, and switch overrides. Functions are
 * in the original's address order. See ../../README.md.
 */

#include "gato.h"

/* Ghidra address 0x00017290: draw_crosshair */
/* Periscope crosshair */

void draw_crosshair(void)

{
  if (g_periscope_mode == VIEW_BRIDGE) {
    return;
  }
  vswr_mode(vdi_handle,MD_REPLACE);
  if (g_status.daytime == NIGHT_TIME) {
    vsl_color(vdi_handle,COLOR_WHITE);
  }
  else {
    vsl_color(vdi_handle,COLOR_BLACK);
  }
  vsl_type(vdi_handle,SOLID);
  MoveTo(267,35);
  LineTo(306,35);
  MoveTo(323,35);
  LineTo(362,35);
  MoveTo(315,30);
  LineTo(315,22);
  MoveTo(307,26);
  LineTo(322,26);
  MoveTo(292,32);
  LineTo(292,38);
  MoveTo(336,38);
  LineTo(336,32);
  MoveTo(280,33);
  LineTo(280,37);
  MoveTo(348,33);
  LineTo(348,37);
  vswr_mode(vdi_handle,MD_REPLACE);
}

/* Ghidra address 0x000175e6: draw_view_background */
void draw_view_background(GameState *gs)

{
  Rect r;
  Sub *sub;
  
  if (g_map_mode == MAIN_SCREEN) {
    xbios(Setscreen,back_screen.fd_addr,-1,-1);
    sub = &gs->sub;
    SetPort(port_view);
    if (g_periscope_mode == VIEW_BRIDGE) {
      draw_sky();
      draw_sea();
    }
    else if (((sub->periscope).up == PERISCOPE_DOWN) || (g_status.damaged_systems[SYS_PERISCOPE] == SYSTEM_DAMAGED)) {
      SetRect(&r,0,0,639,64);
      vswr_mode(vdi_handle,MD_REPLACE);
      vsf_interior(vdi_handle,FIS_PATTERN);
      vsf_style(vdi_handle,PAT_SHADE_4);
      set_fill_color(COLOR_BLUE);
      FillRect(&r,qd->gray);
      xbios(Setscreen,phys_screen,-1,-1);
      radar_update(gs);
      SetPort(port_view);
      xbios(Setscreen,back_screen.fd_addr,-1,-1);
      draw_periscope_mask_upper_left();
      xbios(Setscreen,phys_screen,-1,-1);
      radar_update(gs);
      SetPort(port_view);
      xbios(Setscreen,back_screen.fd_addr,-1,-1);
      draw_periscope_mask_lower_left();
      xbios(Setscreen,phys_screen,-1,-1);
      radar_update(gs);
      SetPort(port_view);
      xbios(Setscreen,back_screen.fd_addr,-1,-1);
      draw_periscope_mask_upper_right();
      xbios(Setscreen,phys_screen,-1,-1);
      radar_update(gs);
      SetPort(port_view);
      xbios(Setscreen,back_screen.fd_addr,-1,-1);
      draw_periscope_mask_lower_right();
      xbios(Setscreen,phys_screen,-1,-1);
    }
    else {
      draw_sky();
      draw_sea();
      draw_crosshair();
      xbios(Setscreen,phys_screen,-1,-1);
      radar_update(gs);
      SetPort(port_view);
      xbios(Setscreen,back_screen.fd_addr,-1,-1);
      draw_periscope_mask_upper_left();
      xbios(Setscreen,phys_screen,-1,-1);
      radar_update(gs);
      SetPort(port_view);
      xbios(Setscreen,back_screen.fd_addr,-1,-1);
      draw_periscope_mask_lower_left();
      xbios(Setscreen,phys_screen,-1,-1);
      radar_update(gs);
      SetPort(port_view);
      xbios(Setscreen,back_screen.fd_addr,-1,-1);
      draw_periscope_mask_upper_right();
      xbios(Setscreen,phys_screen,-1,-1);
      radar_update(gs);
      SetPort(port_view);
      xbios(Setscreen,back_screen.fd_addr,-1,-1);
      draw_periscope_mask_lower_right();
      xbios(Setscreen,phys_screen,-1,-1);
    }
    xbios(Setscreen,phys_screen,-1,-1);
    copy_mfdb(&screen_mfdb,&back_screen,port_rects + 3);
  }
}

/* Ghidra address 0x00017e28: draw_sea */
/* Fill the lower part of the view */

void draw_sea(void)

{
  Rect r;
  
  SetPort(port_view);
  SetRect(&r,0,g_status.horizon_y,639,64);
  vswr_mode(vdi_handle,MD_REPLACE);
  vsf_interior(vdi_handle,FIS_SOLID);
  set_fill_color(COLOR_BLUE);
  FillRect(&r,qd->gray);
}

/* Ghidra address 0x00018154: draw_sky */
/* Fill the upper part of the view, differently by day and by night */

void draw_sky(void)

{
  Rect r;
  
  SetRect(&r,0,0,639,g_status.horizon_y + -1);
  if (g_status.daytime == NIGHT_TIME) {
    vswr_mode(vdi_handle,MD_REPLACE);
    vsf_interior(vdi_handle,FIS_SOLID);
    set_fill_color(COLOR_BLACK);
    FillRect(&r,qd->black);
  }
  else {
    vswr_mode(vdi_handle,MD_REPLACE);
    vsf_interior(vdi_handle,FIS_SOLID);
    vsf_color(vdi_handle,COLOR_WHITE);
    FillRect(&r,qd->gray);
    vswr_mode(vdi_handle,MD_TRANS);
    vsf_interior(vdi_handle,FIS_PATTERN);
    vsf_style(vdi_handle,PAT_SHADE_4);
    set_fill_color(COLOR_BLUE);
    FillRect(&r,qd->gray);
  }
}

/* Ghidra address 0x0001ef6e: swap_periscope_target_stub */
/* Empty (rts only). sort_periscope_targets_by_distance calls it to swap entries, so the periscope list is never
   actually sorted */

void swap_periscope_target_stub(int *param_1,int *param_2)

{
}

/* Ghidra address 0x00022ad0: collect_visible_ships */
/* Collect ships within 3150 of the sub, if the periscope is up, above 51 ft and intact */

void collect_visible_ships(GameState *gs)

{
  int dist;
  short course;
  int rel_bearing;
  int i;
  int slot;
  
  if ((g_map_mode == MAIN_SCREEN) &&
     (((((gs->sub).periscope.up != PERISCOPE_DOWN && ((gs->sub).depth.value < 5101)) &&
       (g_status.damaged_systems[SYS_PERISCOPE] == SYSTEM_INTACT)) || (g_periscope_mode == VIEW_BRIDGE)))) {
    for (i = 0; i <= (char)(gs->sub).mission.ship_count; i = i + 1) {
      handle_event(gs);
      radar_update(gs);
      if (0 < (gs->sub).ships[i].hit_points) {
        dist = distance((gs->sub).x10,(gs->sub).y10,(gs->sub).ships[i].x10,
                        (gs->sub).ships[i].y10);
        if (dist < 3150) {
          course = course_to((gs->sub).x10,(gs->sub).y10,(gs->sub).ships[i].x10,
                             (gs->sub).ships[i].y10);
          slot = view_count;
          rel_bearing = ((course -
                         ((char)(gs->sub).periscope.direction * 90 +
                         (gs->sub).heading.value / 100)) + 360) % 360;
          if (((270 < rel_bearing) && (rel_bearing < 360)) ||
             ((-46 < rel_bearing && (rel_bearing < 46)))) {
            view_distance[view_count] = dist;
            view_object[slot] =
                 ((((gs->sub).ships[i].course - (gs->sub).heading.value) +
                   (char)(gs->sub).periscope.direction * -9000 + 73500) % 36000) / 3000 +
                 (char)(gs->sub).ships[i].ship_class * 12;
            if (rel_bearing < 181) {
              view_bearing[view_count] = rel_bearing;
            }
            else {
              view_bearing[slot] = rel_bearing + -360;
            }
            view_count = view_count + 1;
          }
        }
      }
    }
  }
}

/* Ghidra address 0x00022d68: collect_visible_islands */
/* Collect islands in view */

void collect_visible_islands(GameState *gs)

{
  short course;
  int i;
  Point pt;
  int rel_bearing;
  int course_int;
  bool inside;
  int island_x;
  int island_y;
  int slot;
  int dist;
  
  SetPt(&pt,(gs->sub).x / 721 + 22,(gs->sub).y / 1590);
  for (i = 0; i < 12; i = i + 1) {
    handle_event(gs);
    radar_update(gs);
    inside = PtInRect(&pt,island_rects + i);
    if (inside) {
      island_x = island_rects[i].left +
                 (island_rects[i].right - island_rects[i].left) / 2;
      island_y = island_rects[i].top +
                 (island_rects[i].bottom - island_rects[i].top) / 2;
      dist = distance((gs->sub).x10,(gs->sub).y10,(island_x + -22) * 72,island_y * 159);
      if (dist < 6000) {
        course = course_to((gs->sub).x10,(gs->sub).y10,(island_x + -22) * 72,
                           island_y * 159);
        slot = view_count;
        course_int = course;
        rel_bearing = ((course_int -
                       ((char)(gs->sub).periscope.direction * 90 +
                       (gs->sub).heading.value / 100)) + 360) % 360;
        if (((270 < rel_bearing) && (rel_bearing < 360)) ||
           ((-46 < rel_bearing && (rel_bearing < 46)))) {
          view_distance[view_count] = dist;
          view_object[slot] = i + VIEW_ISLAND_Q2;
          if (rel_bearing < 181) {
            view_bearing[view_count] = rel_bearing;
          }
          else {
            view_bearing[slot] = rel_bearing + -360;
          }
          view_count = view_count + 1;
        }
      }
    }
  }
}

/* Ghidra address 0x0002300e: sort_periscope_targets_by_distance */
/* Shell sort of the periscope target list */

void sort_periscope_targets_by_distance(void)

{
  int gap;
  int j;
  int i;
  
  if (view_count != 0) {
    gap = view_count;
    while (gap = gap / 2, 0 < gap) {
      for (i = gap; i < view_count; i = i + 1) {
        for (j = i - gap; (-1 < j && (view_distance[gap + j] < view_distance[j])); j = j - gap) {
          swap_periscope_target_stub(&view_distance[j],&view_distance[gap + j]);
          swap_periscope_target_stub((int *)&view_object[j],(int *)&view_object[gap + j]);
          swap_periscope_target_stub((int *)&view_bearing[j],(int *)&view_bearing[gap + j]);
        }
      }
    }
  }
}

/* Ghidra address 0x0002310a: draw_periscope_view */

void draw_periscope_view(GameState *gs)

{
  int pic_w;
  int pic_h;
  int slot;
  int local_1c;
  int width;
  Rect r [2];
  
  if (g_map_mode == MAIN_SCREEN) {
    if (view_count != 0) {
      SetPort(port_view);
      xbios(Setscreen,back_screen.fd_addr,-1,-1);
      SetRect(r,0,0,639,64);
      vswr_mode(vdi_handle,MD_REPLACE);
      vsf_interior(vdi_handle,FIS_SOLID);
      set_fill_color(COLOR_WHITE);
      FillRect(r,qd->black);
      draw_sky();
      draw_sea();
      slot = view_count;
      while (slot = slot + -1, -1 < slot) {
        xbios(Setscreen,phys_screen,-1,-1);
        handle_event(gs);
        radar_update(gs);
        SetPort(port_view);
        xbios(Setscreen,back_screen.fd_addr,-1,-1);
        copy_rect(r,&view_pictures[view_object[slot]].frame);
        if (VIEW_SUB_TENDER_330 < view_object[slot]) {
          r[0].right = r[0].right << 2;
          r[0].bottom = r[0].bottom << 2;
        }
        local_1c = view_distance[slot];
        pic_w = r[0].right;
        pic_h = r[0].bottom;
        if (1600 < local_1c) {
          pic_w = (pic_w * 1600) / local_1c;
          pic_h = (pic_h * 1600) / local_1c;
        }
        width = (pic_w * 1600) / local_1c;
        local_1c = (pic_h * 1600) / local_1c;
        r[0].left = ((short)((view_bearing[slot] * 319) / 45) + 319) - (short)((width / 4) / 2);
        r[0].bottom = g_status.horizon_y;
        r[0].top = r[0].bottom - local_1c / 4;
        r[0].right = width / 4 + r[0].left;
        DrawPicture(view_pictures + view_object[slot],r);
      }
    }
    if (g_periscope_mode != VIEW_BRIDGE) {
      draw_crosshair();
      xbios(Setscreen,phys_screen,-1,-1);
      radar_update(gs);
      SetPort(port_view);
      xbios(Setscreen,back_screen.fd_addr,-1,-1);
      draw_periscope_mask_upper_left();
      xbios(Setscreen,phys_screen,-1,-1);
      radar_update(gs);
      SetPort(port_view);
      xbios(Setscreen,back_screen.fd_addr,-1,-1);
      draw_periscope_mask_lower_left();
      xbios(Setscreen,phys_screen,-1,-1);
      radar_update(gs);
      SetPort(port_view);
      xbios(Setscreen,back_screen.fd_addr,-1,-1);
      draw_periscope_mask_upper_right();
      xbios(Setscreen,phys_screen,-1,-1);
      radar_update(gs);
      SetPort(port_view);
      xbios(Setscreen,back_screen.fd_addr,-1,-1);
      draw_periscope_mask_lower_right();
      xbios(Setscreen,phys_screen,-1,-1);
    }
    xbios(Setscreen,phys_screen,-1,-1);
    if ((g_map_mode == MAIN_SCREEN) &&
       (((((gs->sub).periscope.up != PERISCOPE_DOWN && ((gs->sub).depth.value < 5101)) &&
         (g_status.damaged_systems[SYS_PERISCOPE] == SYSTEM_INTACT)) || (g_periscope_mode == VIEW_BRIDGE)))) {
      copy_mfdb(&screen_mfdb,&back_screen,port_rects + 3);
    }
    if (view_count == 0) {
      draw_view_background(gs);
    }
  }
  view_count = 0;
}

/* Ghidra address 0x0002361a: draw_periscope_mask_upper_left */
/* Black out the upper-left corner outside the circular periscope view */

void draw_periscope_mask_upper_left(void)

{
  short list [4];
  
  vsl_color(vdi_handle,COLOR_BLACK);
  vswr_mode(vdi_handle,MD_REPLACE);
  list[0] = 0;
  list[1] = 75;
  list[2] = 94;
  list[3] = 75;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 76;
  list[2] = 74;
  list[3] = 76;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 77;
  list[2] = 63;
  list[3] = 77;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 78;
  list[2] = 56;
  list[3] = 78;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 79;
  list[2] = 51;
  list[3] = 79;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 80;
  list[2] = 46;
  list[3] = 80;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 81;
  list[2] = 43;
  list[3] = 81;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 82;
  list[2] = 40;
  list[3] = 82;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 83;
  list[2] = 37;
  list[3] = 83;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 84;
  list[2] = 34;
  list[3] = 84;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 85;
  list[2] = 32;
  list[3] = 85;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 86;
  list[2] = 30;
  list[3] = 86;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 87;
  list[2] = 28;
  list[3] = 87;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 88;
  list[2] = 27;
  list[3] = 88;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 89;
  list[2] = 26;
  list[3] = 89;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 90;
  list[2] = 24;
  list[3] = 90;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 91;
  list[2] = 23;
  list[3] = 91;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 92;
  list[2] = 21;
  list[3] = 92;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 93;
  list[2] = 20;
  list[3] = 93;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 94;
  list[2] = 19;
  list[3] = 94;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 95;
  list[2] = 18;
  list[3] = 95;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 96;
  list[2] = 17;
  list[3] = 96;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 97;
  list[2] = 16;
  list[3] = 97;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 98;
  list[2] = 15;
  list[3] = 98;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 99;
  list[2] = 14;
  list[3] = 99;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 100;
  list[2] = 14;
  list[3] = 100;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 101;
  list[2] = 13;
  list[3] = 101;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 102;
  list[2] = 13;
  list[3] = 102;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 103;
  list[2] = 13;
  list[3] = 103;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 104;
  list[2] = 13;
  list[3] = 104;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 105;
  list[2] = 13;
  list[3] = 105;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 106;
  list[2] = 13;
  list[3] = 106;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 107;
  list[2] = 13;
  list[3] = 107;
  v_pline(vdi_handle,2,list);
}

/* Ghidra address 0x00023c7c: draw_periscope_mask_lower_left */
/* Black out the lower-left corner outside the circular periscope view */
void draw_periscope_mask_lower_left(void)

{
  short list [4];
  
  vsl_color(vdi_handle,COLOR_BLACK);
  vswr_mode(vdi_handle,MD_REPLACE);
  list[0] = 0;
  list[1] = 140;
  list[2] = 94;
  list[3] = 140;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 139;
  list[2] = 94;
  list[3] = 139;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 138;
  list[2] = 74;
  list[3] = 138;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 137;
  list[2] = 63;
  list[3] = 137;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 136;
  list[2] = 56;
  list[3] = 136;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 135;
  list[2] = 51;
  list[3] = 135;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 134;
  list[2] = 46;
  list[3] = 134;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 133;
  list[2] = 43;
  list[3] = 133;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 132;
  list[2] = 40;
  list[3] = 132;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 131;
  list[2] = 37;
  list[3] = 131;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 130;
  list[2] = 34;
  list[3] = 130;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 129;
  list[2] = 32;
  list[3] = 129;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 128;
  list[2] = 30;
  list[3] = 128;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 127;
  list[2] = 29;
  list[3] = 127;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 126;
  list[2] = 28;
  list[3] = 126;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 125;
  list[2] = 26;
  list[3] = 125;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 124;
  list[2] = 24;
  list[3] = 124;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 123;
  list[2] = 23;
  list[3] = 123;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 122;
  list[2] = 21;
  list[3] = 122;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 121;
  list[2] = 20;
  list[3] = 121;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 120;
  list[2] = 19;
  list[3] = 120;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 119;
  list[2] = 18;
  list[3] = 119;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 118;
  list[2] = 17;
  list[3] = 118;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 117;
  list[2] = 16;
  list[3] = 117;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 116;
  list[2] = 15;
  list[3] = 116;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 115;
  list[2] = 14;
  list[3] = 115;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 114;
  list[2] = 14;
  list[3] = 114;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 113;
  list[2] = 13;
  list[3] = 113;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 112;
  list[2] = 13;
  list[3] = 112;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 111;
  list[2] = 13;
  list[3] = 111;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 110;
  list[2] = 13;
  list[3] = 110;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 109;
  list[2] = 13;
  list[3] = 109;
  v_pline(vdi_handle,2,list);
  list[0] = 0;
  list[1] = 108;
  list[2] = 13;
  list[3] = 108;
  v_pline(vdi_handle,2,list);
}

/* Ghidra address 0x000242f8: draw_periscope_mask_upper_right */
/* Black out the upper-right corner outside the circular periscope view */
void draw_periscope_mask_upper_right(void)

{
  short list [4];
  
  vsl_color(vdi_handle,COLOR_BLACK);
  vswr_mode(vdi_handle,MD_REPLACE);
  list[0] = 545;
  list[1] = 75;
  list[2] = 639;
  list[3] = 75;
  v_pline(vdi_handle,2,list);
  list[0] = 565;
  list[1] = 76;
  list[2] = 639;
  list[3] = 76;
  v_pline(vdi_handle,2,list);
  list[0] = 576;
  list[1] = 77;
  list[2] = 639;
  list[3] = 77;
  v_pline(vdi_handle,2,list);
  list[0] = 583;
  list[1] = 78;
  list[2] = 639;
  list[3] = 78;
  v_pline(vdi_handle,2,list);
  list[0] = 588;
  list[1] = 79;
  list[2] = 639;
  list[3] = 79;
  v_pline(vdi_handle,2,list);
  list[0] = 593;
  list[1] = 80;
  list[2] = 639;
  list[3] = 80;
  v_pline(vdi_handle,2,list);
  list[0] = 596;
  list[1] = 81;
  list[2] = 639;
  list[3] = 81;
  v_pline(vdi_handle,2,list);
  list[0] = 599;
  list[1] = 82;
  list[2] = 639;
  list[3] = 82;
  v_pline(vdi_handle,2,list);
  list[0] = 602;
  list[1] = 83;
  list[2] = 639;
  list[3] = 83;
  v_pline(vdi_handle,2,list);
  list[0] = 605;
  list[1] = 84;
  list[2] = 639;
  list[3] = 84;
  v_pline(vdi_handle,2,list);
  list[0] = 607;
  list[1] = 85;
  list[2] = 639;
  list[3] = 85;
  v_pline(vdi_handle,2,list);
  list[0] = 609;
  list[1] = 86;
  list[2] = 639;
  list[3] = 86;
  v_pline(vdi_handle,2,list);
  list[0] = 610;
  list[1] = 87;
  list[2] = 639;
  list[3] = 87;
  v_pline(vdi_handle,2,list);
  list[0] = 611;
  list[1] = 88;
  list[2] = 639;
  list[3] = 88;
  v_pline(vdi_handle,2,list);
  list[0] = 613;
  list[1] = 89;
  list[2] = 639;
  list[3] = 89;
  v_pline(vdi_handle,2,list);
  list[0] = 615;
  list[1] = 90;
  list[2] = 639;
  list[3] = 90;
  v_pline(vdi_handle,2,list);
  list[0] = 616;
  list[1] = 91;
  list[2] = 639;
  list[3] = 91;
  v_pline(vdi_handle,2,list);
  list[0] = 618;
  list[1] = 92;
  list[2] = 639;
  list[3] = 92;
  v_pline(vdi_handle,2,list);
  list[0] = 619;
  list[1] = 93;
  list[2] = 639;
  list[3] = 93;
  v_pline(vdi_handle,2,list);
  list[0] = 620;
  list[1] = 94;
  list[2] = 639;
  list[3] = 94;
  v_pline(vdi_handle,2,list);
  list[0] = 621;
  list[1] = 95;
  list[2] = 639;
  list[3] = 95;
  v_pline(vdi_handle,2,list);
  list[0] = 622;
  list[1] = 96;
  list[2] = 639;
  list[3] = 96;
  v_pline(vdi_handle,2,list);
  list[0] = 623;
  list[1] = 97;
  list[2] = 639;
  list[3] = 97;
  v_pline(vdi_handle,2,list);
  list[0] = 624;
  list[1] = 98;
  list[2] = 639;
  list[3] = 98;
  v_pline(vdi_handle,2,list);
  list[0] = 625;
  list[1] = 99;
  list[2] = 639;
  list[3] = 99;
  v_pline(vdi_handle,2,list);
  list[0] = 625;
  list[1] = 100;
  list[2] = 639;
  list[3] = 100;
  v_pline(vdi_handle,2,list);
  list[0] = 626;
  list[1] = 101;
  list[2] = 639;
  list[3] = 101;
  v_pline(vdi_handle,2,list);
  list[0] = 626;
  list[1] = 102;
  list[2] = 639;
  list[3] = 102;
  v_pline(vdi_handle,2,list);
  list[0] = 626;
  list[1] = 103;
  list[2] = 639;
  list[3] = 103;
  v_pline(vdi_handle,2,list);
  list[0] = 626;
  list[1] = 104;
  list[2] = 639;
  list[3] = 104;
  v_pline(vdi_handle,2,list);
  list[0] = 626;
  list[1] = 105;
  list[2] = 639;
  list[3] = 105;
  v_pline(vdi_handle,2,list);
  list[0] = 626;
  list[1] = 106;
  list[2] = 639;
  list[3] = 106;
  v_pline(vdi_handle,2,list);
  list[0] = 626;
  list[1] = 107;
  list[2] = 639;
  list[3] = 107;
  v_pline(vdi_handle,2,list);
}

/* Ghidra address 0x0002499c: draw_periscope_mask_lower_right */
/* Black out the lower-right corner outside the circular periscope view */
void draw_periscope_mask_lower_right(void)

{
  short list [4];
  
  vsl_color(vdi_handle,COLOR_BLACK);
  vswr_mode(vdi_handle,MD_REPLACE);
  list[0] = 545;
  list[1] = 140;
  list[2] = 639;
  list[3] = 140;
  v_pline(vdi_handle,2,list);
  list[0] = 545;
  list[1] = 139;
  list[2] = 639;
  list[3] = 139;
  v_pline(vdi_handle,2,list);
  list[0] = 565;
  list[1] = 138;
  list[2] = 639;
  list[3] = 138;
  v_pline(vdi_handle,2,list);
  list[0] = 576;
  list[1] = 137;
  list[2] = 639;
  list[3] = 137;
  v_pline(vdi_handle,2,list);
  list[0] = 583;
  list[1] = 136;
  list[2] = 639;
  list[3] = 136;
  v_pline(vdi_handle,2,list);
  list[0] = 588;
  list[1] = 135;
  list[2] = 639;
  list[3] = 135;
  v_pline(vdi_handle,2,list);
  list[0] = 593;
  list[1] = 134;
  list[2] = 639;
  list[3] = 134;
  v_pline(vdi_handle,2,list);
  list[0] = 596;
  list[1] = 133;
  list[2] = 639;
  list[3] = 133;
  v_pline(vdi_handle,2,list);
  list[0] = 599;
  list[1] = 132;
  list[2] = 639;
  list[3] = 132;
  v_pline(vdi_handle,2,list);
  list[0] = 602;
  list[1] = 131;
  list[2] = 639;
  list[3] = 131;
  v_pline(vdi_handle,2,list);
  list[0] = 605;
  list[1] = 130;
  list[2] = 639;
  list[3] = 130;
  v_pline(vdi_handle,2,list);
  list[0] = 607;
  list[1] = 129;
  list[2] = 639;
  list[3] = 129;
  v_pline(vdi_handle,2,list);
  list[0] = 609;
  list[1] = 128;
  list[2] = 639;
  list[3] = 128;
  v_pline(vdi_handle,2,list);
  list[0] = 610;
  list[1] = 127;
  list[2] = 639;
  list[3] = 127;
  v_pline(vdi_handle,2,list);
  list[0] = 611;
  list[1] = 126;
  list[2] = 639;
  list[3] = 126;
  v_pline(vdi_handle,2,list);
  list[0] = 613;
  list[1] = 125;
  list[2] = 639;
  list[3] = 125;
  v_pline(vdi_handle,2,list);
  list[0] = 615;
  list[1] = 124;
  list[2] = 639;
  list[3] = 124;
  v_pline(vdi_handle,2,list);
  list[0] = 616;
  list[1] = 123;
  list[2] = 639;
  list[3] = 123;
  v_pline(vdi_handle,2,list);
  list[0] = 618;
  list[1] = 122;
  list[2] = 639;
  list[3] = 122;
  v_pline(vdi_handle,2,list);
  list[0] = 619;
  list[1] = 121;
  list[2] = 639;
  list[3] = 121;
  v_pline(vdi_handle,2,list);
  list[0] = 620;
  list[1] = 120;
  list[2] = 639;
  list[3] = 120;
  v_pline(vdi_handle,2,list);
  list[0] = 621;
  list[1] = 119;
  list[2] = 639;
  list[3] = 119;
  v_pline(vdi_handle,2,list);
  list[0] = 622;
  list[1] = 118;
  list[2] = 639;
  list[3] = 118;
  v_pline(vdi_handle,2,list);
  list[0] = 623;
  list[1] = 117;
  list[2] = 639;
  list[3] = 117;
  v_pline(vdi_handle,2,list);
  list[0] = 624;
  list[1] = 116;
  list[2] = 639;
  list[3] = 116;
  v_pline(vdi_handle,2,list);
  list[0] = 625;
  list[1] = 115;
  list[2] = 639;
  list[3] = 115;
  v_pline(vdi_handle,2,list);
  list[0] = 625;
  list[1] = 114;
  list[2] = 639;
  list[3] = 114;
  v_pline(vdi_handle,2,list);
  list[0] = 626;
  list[1] = 113;
  list[2] = 639;
  list[3] = 113;
  v_pline(vdi_handle,2,list);
  list[0] = 626;
  list[1] = 112;
  list[2] = 639;
  list[3] = 112;
  v_pline(vdi_handle,2,list);
  list[0] = 626;
  list[1] = 111;
  list[2] = 639;
  list[3] = 111;
  v_pline(vdi_handle,2,list);
  list[0] = 626;
  list[1] = 110;
  list[2] = 639;
  list[3] = 110;
  v_pline(vdi_handle,2,list);
  list[0] = 626;
  list[1] = 109;
  list[2] = 639;
  list[3] = 109;
  v_pline(vdi_handle,2,list);
  list[0] = 626;
  list[1] = 108;
  list[2] = 639;
  list[3] = 108;
  v_pline(vdi_handle,2,list);
  vsl_color(vdi_handle,COLOR_WHITE);
  list[0] = 0;
  list[1] = 75;
  list[2] = 0;
  list[3] = 140;
  v_pline(vdi_handle,2,list);
  list[0] = 639;
  list[1] = 75;
  list[2] = 639;
  list[3] = 140;
  v_pline(vdi_handle,2,list);
}
