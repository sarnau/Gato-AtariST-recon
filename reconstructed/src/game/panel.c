/*
 * panel.c - The control room: dials, gauges, readouts, buttons and the damage panel
 *
 * Reconstructed from GATO.PRG with Ghidra. Function bodies retain the
 * decompiler's control flow and the project's hand-applied names, types,
 * local names, comments, call fixups, and switch overrides. Functions are
 * in the original's address order. See ../../README.md.
 */

#include "gato.h"

/* Ghidra address 0x00013c68: draw_oxygen_gauge */

void draw_oxygen_gauge(OxygenGauge *g)

{
  Rect r;
  
  if (g->shown_value / 2857 != g->value / 2857) {
    SetRect(&r,611,7,620,44);
    SetPort(port_panel);
    EraseRect(&r);
    draw_oxygen_bar(g);
    g->shown_value = g->value;
  }
}

/* Ghidra address 0x00013cea: draw_oxygen_bar */
/* Oxygen bar plus the warning lamp below 10000 */

void draw_oxygen_bar(OxygenGauge *g)

{
  Rect r;
  Rect r2;
  int bar_y;
  
  SetPort(port_panel);
  SetRect(&r,21,18,28,24);
  bar_y = (100000 - g->value) / 2777;
  SetRect(&r2,613,bar_y + 4,620,bar_y + 10);
  CopyBits(&pic_map_screen,&r2,&r);
  if (g->value < 10001) {
    CopyBits(&pic_map_screen,&g->lamp_rect,&lamp_lit);
  }
  else {
    CopyBits(&pic_main_screen,&g->lamp_rect,&lamp_unlit);
  }
}

/* Ghidra address 0x000145b0: create_and_set_port */
/* Allocate a GrafPort, make it current, and return it */

GrafPort * create_and_set_port(Rect *bounds,int id,int kind)

{
  GrafPort *port;
  
  port = NewPort(0,bounds);
  SetPort(port);
  return port;
}

/* Ghidra address 0x000145fa: draw_round_gauge */
/* Needle at value / max x 360 + 270 degrees */

void draw_round_gauge(Dial *d)

{
  int max_value;
  int needle_value;
  
  needle_value = d->needle_value;
  max_value = d->max;
  SetPort(port_panel);
  draw_needle(d->x,d->y,d->needle_length,(needle_value * 360) / max_value + 270);
}

/* Ghidra address 0x00014774: draw_torpedo_count */
void draw_torpedo_count(TubePanel *tp)

{
  Rect r;
  char num_str [5];
  
  SetPort(port_panel);
  SetRect(&r,387,22,414,37);
  EraseRect(&r);
  MoveTo(394,32);
  DrawNumber(tp->torpedoes,num_str);
  DrawString(num_str);
}

/* Ghidra address 0x000147ea: draw_periscope_direction_indicator */
/* Highlight the periscope direction button: ahead, starboard, astern, port */

void draw_periscope_direction_indicator(Periscope *p)

{
  Rect r;
  Rect r2;
  
  SetPort(port_panel);
  SetRect(&r,547,8,583,26);
  switch(p->direction) {
  case LOOK_AHEAD:
    SetRect(&r2,168,6,204,24);
    break;
  case LOOK_STARBOARD:
    SetRect(&r2,234,6,270,24);
    break;
  case LOOK_ASTERN:
    SetRect(&r2,300,6,336,24);
    break;
  case LOOK_PORT:
    SetRect(&r2,366,6,403,24);
  }
  CopyBits(&pic_map_screen,&r,&r2);
}

/* Ghidra address 0x000148ec: draw_tube_panel */
/* Torpedo tubes, doors and torpedo count */

void draw_tube_panel(TubePanel *tp)

{
  int n;
  char num_str [9];
  
  SetPort(port_panel);
  for (n = 1; n < 11; n = n + 1) {
    EraseRect(tube_rects + n);
    vsf_color(vdi_handle,COLOR_WHITE);
    vsf_style(vdi_handle,PAT_SHADE_1);
    vsl_color(vdi_handle,COLOR_WHITE);
    vsm_color(vdi_handle,COLOR_WHITE);
    vsf_interior(vdi_handle,FIS_SOLID);
    if (tp->tubes[n].run_time < 1) {
      MoveTo(tube_rects[n].left + 4,tube_rects[n].bottom + -1);
      if (tp->tubes[n].is_mine == LOAD_TORPEDO) {
        DrawNumber(n,num_str);
        MoveTo(tube_rects[n].left + 12,tube_rects[n].bottom + -1);
        if (n == 10) {
          MoveTo(tube_rects[10].left + 8,tube_rects[10].bottom + -1);
        }
        DrawString(num_str);
      }
      else {
        if (n == 10) {
          MoveTo(tube_rects[10].left + 4,tube_rects[10].bottom + -1);
        }
        DrawChar('M');
      }
    }
    else {
      set_fill_color(COLOR_BLUE);
      FillRect(tube_rects + n,qd->black);
    }
  }
  if (tp->stern_open == DOORS_OPEN) {
    CopyBits(&pic_map_screen,&stern_doors_rect,&door_button_lit);
  }
  else {
    CopyBits(&pic_main_screen,&stern_doors_rect,&door_button_unlit);
  }
  if (tp->bow_open == DOORS_OPEN) {
    CopyBits(&pic_map_screen,&bow_doors_rect,&door_button_lit);
  }
  else {
    CopyBits(&pic_main_screen,&bow_doors_rect,&door_button_unlit);
  }
  draw_torpedo_count(tp);
}

/* Ghidra address 0x00014ba0: draw_periscope_lamp */
/* Periscope up/down lamp */

void draw_periscope_lamp(Periscope *p)

{
  Rect r2;
  Rect r;
  
  SetPort(port_panel);
  SetRect(&r,587,9,608,25);
  if (p->up == PERISCOPE_DOWN) {
    SetRect(&r2,192,32,213,48);
  }
  else {
    SetRect(&r2,166,32,187,48);
  }
  CopyBits(&pic_map_screen,&r,&r2);
}

/* Ghidra address 0x00014c40: flash_button */
/* Highlight a panel button: FLASH_ON inverts it (in red) unless already inverted, FLASH_OFF inverts
   it back if it is. Flash.count holds the current state (1 = inverted) */

void flash_button(Flash *f)

{
  SetPort(port_panel);
  vsf_interior(vdi_handle,FIS_SOLID);
  if (f->kind == FLASH_OFF) {
    if (f->count == 1) {
      set_line_color(COLOR_RED);
      InvertRect(&f->rect);
      f->count = 0;
    }
  }
  else if ((f->kind == FLASH_ON) && (f->count == 0)) {
    set_fill_color(COLOR_RED);
    InvertRect(&f->rect);
    f->count = 1;
  }
}

/* Ghidra address 0x00014cea: draw_power_buttons */
/* Electric / off / diesel buttons, selected one highlighted */

void draw_power_buttons(PowerPanel *pp)

{
  int i;
  
  SetPort(port_panel);
  for (i = 0; i < 3; i = i + 1) {
    CopyBits(&pic_main_screen,pp->buttons + i,&power_button_unlit);
  }
  CopyBits(&pic_map_screen,pp->buttons + (char)pp->mode,&power_button_lit);
}

/* Ghidra address 0x00014d62: draw_needle */
/* Line from (x, y) of the given length at the given angle */

void draw_needle(int x,int y,int length,int degrees)

{
  short sine;
  short sine2;
  
  vsl_type(vdi_handle,SOLID);
  MoveTo(x,y);
  sine = isin(degrees + 90);
  sine2 = isin(degrees);
  LineTo((sine * length * 2) / 10000 + x,(sine2 * length) / 10000 + y);
}

/* Ghidra address 0x00015b0e: draw_damage_panel */
/* Marks system n on the damage panel; 3/4/5 are the speed/depth/heading gauges */

void draw_damage_panel(Sub *sub,DamageSystem sys)

{
  Rect dst;
  Rect r;
  bool instruments_damaged;
  bool on_control_lamp;
  
  on_control_lamp = false;
  instruments_damaged = false;
  if (g_map_mode == MAIN_SCREEN) {
    switch(sys) {
    case SYS_PERISCOPE:
      SetRect(&r,8,32,21,39);
      break;
    case SYS_CONTROL_ROOM:
      SetRect(&r,8,25,21,32);
      on_control_lamp = true;
      break;
    case SYS_RADAR:
      SetRect(&r,150,32,163,39);
      break;
    case SYS_SPEED_GAUGE:
      SetRect(&r,8,25,21,32);
      on_control_lamp = true;
      if (g_status.damaged_systems[SYS_SPEED_GAUGE] == SYSTEM_DAMAGED) {
        SetPort(port_panel);
        copy_rect(&dst,&pic_cracked_gauge.frame);
        OffsetRect(&dst,114,15);
        DrawPicture(&pic_cracked_gauge,&dst);
      }
      break;
    case SYS_DEPTH_GAUGE:
      SetRect(&r,8,25,21,32);
      on_control_lamp = true;
      if (g_status.damaged_systems[SYS_DEPTH_GAUGE] == SYSTEM_DAMAGED) {
        SetPort(port_panel);
        copy_rect(&dst,&pic_cracked_gauge.frame);
        OffsetRect(&dst,20,15);
        DrawPicture(&pic_cracked_gauge,&dst);
      }
      break;
    case SYS_HEADING_GAUGE:
      SetRect(&r,8,25,21,32);
      on_control_lamp = true;
      if (g_status.damaged_systems[SYS_HEADING_GAUGE] == SYSTEM_DAMAGED) {
        SetPort(port_panel);
        copy_rect(&dst,&pic_cracked_gauge.frame);
        OffsetRect(&dst,208,15);
        DrawPicture(&pic_cracked_gauge,&dst);
      }
      break;
    case SYS_AFT_TORPEDO:
      SetRect(&r,150,53,163,60);
      break;
    case SYS_FORWARD_TORPEDO:
      SetRect(&r,8,53,21,60);
      break;
    case SYS_RADIO:
      on_control_lamp = true;
      SetRect(&r,8,25,21,32);
      break;
    case SYS_FUEL_TANK:
      SetRect(&r,8,39,21,46);
      break;
    case SYS_BATTERY:
      SetRect(&r,150,41,163,46);
      break;
    case SYS_ENGINE_ROOM:
      SetRect(&r,150,25,163,32);
      break;
    case SYS_RUDDER:
      SetRect(&r,150,46,163,53);
      break;
    case SYS_DIVE_PLANES:
      SetRect(&r,8,46,21,53);
    }
    if ((((g_status.damaged_systems[SYS_SPEED_GAUGE] == SYSTEM_DAMAGED) || (g_status.damaged_systems[SYS_HEADING_GAUGE] == SYSTEM_DAMAGED)) ||
        (g_status.damaged_systems[SYS_DEPTH_GAUGE] == SYSTEM_DAMAGED)) ||
       ((g_status.damaged_systems[SYS_RADIO] == SYSTEM_DAMAGED || (g_status.damaged_systems[SYS_CONTROL_ROOM] == SYSTEM_DAMAGED)))) {
      instruments_damaged = true;
    }
    SetPort(port_damage);
    if ((g_status.damaged_systems[sys] == SYSTEM_DAMAGED) || ((instruments_damaged && (on_control_lamp)))) {
      CopyBits(&pic_map_screen,&r,&lamp_lit);
      (sub->damage_flash).kind = FLASH_ON;
      flash_button(&sub->damage_flash);
    }
    else {
      CopyBits(&pic_main_screen,&r,&lamp_unlit);
    }
  }
}

/* Ghidra address 0x00017432: draw_dial_digits */
/* A dial's value / 100 as digits in its readout box: depth, speed or heading */

void draw_dial_digits(Dial *d)

{
  char str [10];
  
  SetPort(port_instruments);
  MoveTo(d->text_x,d->text_y);
  DrawNumber(d->value / 100,str);
  DrawString(str);
}

/* Ghidra address 0x0001748c: draw_level_readout */
/* Value / 1000 as digits, plus the low-warning lamp */

void draw_level_readout(LevelGauge *g)

{
  char value_text [10];
  
  SetPort(port_panel);
  MoveTo(g->text_x,g->text_y);
  DrawNumber(g->value / 1000,value_text);
  DrawString(value_text);
  if (g->value < g->low_level) {
    CopyBits(&pic_map_screen,&g->lamp_rect,&lamp_lit);
  }
  else {
    CopyBits(&pic_main_screen,&g->lamp_rect,&lamp_unlit);
  }
}

/* Ghidra address 0x00017576: DrawNumber */
/* Convert a signed number to decimal in a buffer and draw it */

void DrawNumber(int n,char *buf)

{
  int last;
  int i;
  char *p;
  int orig;
  
  orig = n;
  if (n < 0) {
    n = -n;
  }
  i = 0;
  do {
    last = i;
    i = last + 1;
    buf[last] = (char)(n % 10) + 48;
    n = n / 10;
  } while (0 < n);
  if (orig < 0) {
    p = buf + i;
    i = last + 2;
    *p = '-';
  }
  buf[i] = 0;
  reverse_string(buf);
}

/* Ghidra address 0x00017a08: draw_control_panel */
void draw_control_panel(Sub *sub)

{
  SetPort(port_panel);
  draw_helm_buttons(&sub->helm);
  if (g_status.damaged_systems[SYS_DEPTH_GAUGE] == SYSTEM_INTACT) {
    draw_round_gauge(&sub->depth);
  }
  if (g_status.damaged_systems[SYS_SPEED_GAUGE] == SYSTEM_INTACT) {
    draw_round_gauge(&sub->speed);
  }
  if (g_status.damaged_systems[SYS_HEADING_GAUGE] == SYSTEM_INTACT) {
    draw_round_gauge(&sub->heading);
  }
  draw_level_readout(&sub->battery);
  draw_level_readout(&sub->fuel);
  draw_power_buttons(&sub->power);
  draw_throttle_knob(&sub->throttle);
  (sub->power_flash).count = 0;
  flash_button(&sub->power_flash);
  (sub->damage_flash).count = 0;
  flash_button(&sub->damage_flash);
  draw_periscope_lamp(&sub->periscope);
  draw_periscope_direction_indicator(&sub->periscope);
  draw_tube_panel(&sub->tube_panel);
  draw_oxygen_bar(&sub->oxygen);
}

/* Ghidra address 0x00017b34: draw_helm_buttons */
/* Dive-plane and rudder buttons, lit for the current setting */

void draw_helm_buttons(Helm *helm)

{
  DivePlanes planes;
  Rudder rudder;
  
  SetPort(port_panel);
  planes = helm->dive_planes;
  if (planes == PLANES_CENTRE) {
    CopyBits(&pic_main_screen,&helm_down_pos,&helm_down_unlit);
    CopyBits(&pic_main_screen,&helm_up_pos,&helm_up_unlit);
  }
  else if (planes == PLANES_DOWN) {
    CopyBits(&pic_map_screen,&helm_down_pos,&helm_down_lit);
    CopyBits(&pic_main_screen,&helm_up_pos,&helm_up_unlit);
  }
  else if (planes == PLANES_UP) {
    CopyBits(&pic_map_screen,&helm_up_pos,&helm_up_lit);
    CopyBits(&pic_main_screen,&helm_down_pos,&helm_down_unlit);
  }
  rudder = helm->rudder;
  if (rudder == RUDDER_CENTRE) {
    CopyBits(&pic_main_screen,&helm_right_pos,&helm_right_unlit);
    CopyBits(&pic_main_screen,&helm_left_pos,&helm_left_unlit);
  }
  else if (rudder == RUDDER_RIGHT) {
    CopyBits(&pic_map_screen,&helm_right_pos,&helm_right_lit);
    CopyBits(&pic_main_screen,&helm_left_pos,&helm_left_unlit);
  }
  else if (rudder == RUDDER_LEFT) {
    CopyBits(&pic_map_screen,&helm_left_pos,&helm_left_lit);
    CopyBits(&pic_main_screen,&helm_right_pos,&helm_right_unlit);
  }
  if ((helm->dive_planes == PLANES_CENTRE) && (helm->rudder == RUDDER_CENTRE)) {
    CopyBits(&pic_main_screen,&helm_right_pos,&helm_right_unlit);
    CopyBits(&pic_main_screen,&helm_left_pos,&helm_left_unlit);
    CopyBits(&pic_main_screen,&helm_up_pos,&helm_up_unlit);
    CopyBits(&pic_main_screen,&helm_down_pos,&helm_down_unlit);
    CopyBits(&pic_map_screen,&helm_centre_pos,&helm_centre_lit);
  }
  else {
    CopyBits(&pic_main_screen,&helm_centre_pos,&helm_centre_unlit);
  }
}

/* Ghidra address 0x00017da8: draw_throttle_knob */

void draw_throttle_knob(Throttle *t)

{
  int knob_offset;
  Rect r;
  Rect r2;
  int knob_y;
  
  SetRect(&r,15,29,30,33);
  knob_offset = (4 - t->setting) * 7;
  knob_y = knob_offset + 11;
  SetRect(&r2,435,knob_y,450,knob_offset + 15);
  CopyBits(&pic_map_screen,&r2,&r);
}

/* Ghidra address 0x00017fe8: draw_tube_button */
/* Tube number, or M for a tube loaded with a mine */

void draw_tube_button(TubePanel *tp,int tube)

{
  char tubes_str [10];
  
  SetPort(port_panel);
  EraseRect(tube_rects + tube);
  MoveTo(tube_rects[tube].left + 9,tube_rects[tube].bottom + -1);
  if (tp->tubes[tube].is_mine == LOAD_TORPEDO) {
    DrawNumber(tube,tubes_str);
    DrawString(tubes_str);
  }
  else {
    if (tube == 10) {
      MoveTo(tube_rects[10].left + 3,tube_rects[10].bottom + -1);
    }
    DrawChar(L'M');
  }
}

/* Ghidra address 0x000180c8: draw_mines_left */
/* MINES LEFT counter on the mine-control screen */

void draw_mines_left(Sub *sub)

{
  char mines_str [10];
  
  if (g_periscope_mode == VIEW_BRIDGE) {
    SetPort(port_mine_control);
    EraseRect(&mines_left_rect);
    MoveTo(mines_left_rect.left,mines_left_rect.bottom);
    DrawNumber((char)sub->mines,mines_str);
    DrawString(mines_str);
  }
}

/* Ghidra address 0x00018134: redraw_mines_left */
/* Select the mine-control port and redraw its MINES LEFT counter */
void redraw_mines_left(Sub *sub)

{
  SetPort(port_mine_control);
  draw_mines_left(sub);
}

/* Ghidra address 0x000189d2: update_gauges */
/* Depth, speed and heading dials, battery and fuel bars, oxygen */

void update_gauges(Sub *sub)

{
  if (g_status.damaged_systems[SYS_DEPTH_GAUGE] == SYSTEM_INTACT) {
    draw_dial_needle(&sub->depth);
    draw_dial_value(&sub->depth);
  }
  if (g_status.damaged_systems[SYS_SPEED_GAUGE] == SYSTEM_INTACT) {
    draw_dial_needle(&sub->speed);
    draw_dial_value(&sub->speed);
  }
  if (g_status.damaged_systems[SYS_HEADING_GAUGE] == SYSTEM_INTACT) {
    draw_dial_needle(&sub->heading);
    draw_dial_value(&sub->heading);
  }
  update_level_readout(&sub->battery);
  update_level_readout(&sub->fuel);
  draw_oxygen_gauge(&sub->oxygen);
}

/* Ghidra address 0x00018a80: draw_dial_value */

void draw_dial_value(Dial *d)

{
  if (d->value / 100 != d->shown_value / 100) {
    SetPort(port_instruments);
    EraseRect(&d->text_rect);
    draw_dial_digits(d);
    d->shown_value = d->value;
  }
}

/* Ghidra address 0x00018ae6: draw_dial_needle */

void draw_dial_needle(Dial *d)

{
  int degrees;
  int degrees_00;
  
  degrees = (d->needle_value * 360) / d->max + 270;
  degrees_00 = (d->value * 360) / d->max + 270;
  if (degrees != degrees_00) {
    SetPort(port_panel);
    vswr_mode(vdi_handle,MD_XOR);
    draw_needle(d->x,d->y,d->needle_length,degrees_00);
    draw_needle(d->x,d->y,d->needle_length,degrees);
    d->needle_value = d->value;
  }
}

/* Ghidra address 0x00018bb8: update_level_readout */
/* Battery or fuel: redraw the figure and lamp when value / 1000 changes */

void update_level_readout(LevelGauge *g)

{
  if (g->value / 1000 != g->shown_value / 1000) {
    SetPort(port_panel);
    EraseRect(&g->bar_rect);
    draw_level_readout(g);
    g->shown_value = g->value;
  }
}
