/*
 * screens.c - Screen redraws and the map screens: patrol chart and quadrant chart
 *
 * Reconstructed from GATO.PRG with Ghidra. Function bodies retain the
 * decompiler's control flow and the project's hand-applied names, types,
 * local names, comments, call fixups, and switch overrides. Functions are
 * in the original's address order. See ../../README.md.
 */

#include "gato.h"

/* Ghidra address 0x0001a662: draw_patrol_chart */
/* Patrol area chart with islands and traces */

void draw_patrol_chart(void)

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

void draw_quadrant_chart(int quadrant)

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

void redraw_all(GameState *gs)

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

void redraw_port(GrafPort *port,GameState *gs)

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

/* Ghidra address 0x000205e8: plot_sub_on_chart */

void plot_sub_on_chart(int x,int y)

{
  short py;
  short px;
  short i;
  
  if (g_map_mode == MAIN_SCREEN) {
    SetPort(port_minichart);
    px = ((x % 50000) / 368);
    py = ((y % 50000) / 794);
  }
  else {
    SetPort(port_map);
    px = x / 727 + 22;
    py = (y / 1590);
  }
  vswr_mode(vdi_handle,MD_XOR);
  vsl_type(vdi_handle,SOLID);
  vsl_color(vdi_handle,COLOR_WHITE);
  px = (qd->thePort->portRect).left + px;
  py = (qd->thePort->portRect).top + py;
  for (i = 1; i < 6; i = i + 2) {
    v_ellipse(vdi_handle,px,py,i << 1,i);
  }
  for (i = 5; 0 < i; i = i + -2) {
    v_ellipse(vdi_handle,px,py,i << 1,i);
  }
}
