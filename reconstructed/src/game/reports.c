/*
 * reports.c - The Reports menu: target book, history, captain's log, flag, XO and sonar
 *
 * Reconstructed from GATO.PRG with Ghidra. Function bodies retain the
 * decompiler's control flow and the project's hand-applied names, types,
 * local names, comments, call fixups, and switch overrides. Functions are
 * in the original's address order. See ../../README.md.
 */

#include "gato.h"

/* Ghidra address 0x00018eee: show_target_book */
/* Ship identification book: PT Boat, Destroyer, Freighter, Troop Carrier, Tanker, Subtender */

void show_target_book(void)

{
  int key_status;
  short key;
  Rect r;
  GrafPort *port;
  
  HideCursor();
  GetPort(&port);
  SetPort(screen_port);
  SetRect(&r,0,0,639,199);
  EraseRect(&r);
  MoveTo(265,10);
  DrawString("Target Book");
  SetRect(&r,view_pictures[VIEW_PT_090].frame.left,view_pictures[VIEW_PT_090].frame.top + 20,
          view_pictures[VIEW_PT_090].frame.right,view_pictures[VIEW_PT_090].frame.bottom + 20);
  DrawPicture(view_pictures + VIEW_PT_090,&r);
  MoveTo(12,50);
  DrawString("PT Boat");
  SetRect(&r,view_pictures[VIEW_DESTROYER_090].frame.left + 300,view_pictures[VIEW_DESTROYER_090].frame.top + 16,
          view_pictures[VIEW_DESTROYER_090].frame.right + 300,view_pictures[VIEW_DESTROYER_090].frame.bottom + 16);
  DrawPicture(view_pictures + VIEW_DESTROYER_090,&r);
  MoveTo(320,50);
  DrawString("Destroyer");
  SetRect(&r,view_pictures[VIEW_FREIGHTER_090].frame.left,view_pictures[VIEW_FREIGHTER_090].frame.top + 84,
          view_pictures[VIEW_FREIGHTER_090].frame.right / 2,view_pictures[VIEW_FREIGHTER_090].frame.bottom / 2 + 84);
  DrawPicture(view_pictures + VIEW_FREIGHTER_090,&r);
  MoveTo(12,115);
  DrawString("Freighter");
  SetRect(&r,view_pictures[VIEW_TROOP_CARRIER_090].frame.left + 320,view_pictures[VIEW_TROOP_CARRIER_090].frame.top + 81,
          view_pictures[VIEW_TROOP_CARRIER_090].frame.right / 2 + 320,
          view_pictures[VIEW_TROOP_CARRIER_090].frame.bottom / 2 + 81);
  DrawPicture(view_pictures + VIEW_TROOP_CARRIER_090,&r);
  MoveTo(320,115);
  DrawString("Troop Carrier");
  SetRect(&r,view_pictures[VIEW_TANKER_090].frame.left,view_pictures[VIEW_TANKER_090].frame.top + 147,
          view_pictures[VIEW_TANKER_090].frame.right / 2,view_pictures[VIEW_TANKER_090].frame.bottom / 2 + 147);
  DrawPicture(view_pictures + VIEW_TANKER_090,&r);
  MoveTo(12,180);
  DrawString("Tanker");
  SetRect(&r,view_pictures[VIEW_SUB_TENDER_090].frame.left + 320,view_pictures[VIEW_SUB_TENDER_090].frame.top + 152,
          view_pictures[VIEW_SUB_TENDER_090].frame.right / 2 + 320,
          view_pictures[VIEW_SUB_TENDER_090].frame.bottom / 2 + 152);
  DrawPicture(view_pictures + VIEW_SUB_TENDER_090,&r);
  MoveTo(320,180);
  DrawString("Subtender");
  key = 0;
  while (key == 0) {
    key_status = gemdos(Cconis);
    key = key_status;
  }
  SetRect(&r,0,0,640,200);
  EraseRect(&r);
  DrawMenuBar();
  HiliteMenu(MENU_DESK);
  update_pending = UPDATE_REQUESTED;
  SetPort(port);
  ShowCursor();
}

/* Ghidra address 0x00019346: show_history */
/* Page through the text file H */

void show_history(void)

{
  int key_status;
  int fd;
  Rect r;
  short key;
  char *mem;
  GrafPort *port;
  
  HideCursor();
  mem = (char *)malloc(0xeca);
  GetPort(&port);
  SetPort(screen_port);
  SetRect(&r,0,0,639,199);
  EraseRect(&r);
  MoveTo(3,20);
  FSOpen("H",0,&fd);
  FSRead(fd,0xeca,mem);
  show_text_page(mem);
  FSClose(fd);
  key = 0;
  while (key == 0) {
    key_status = gemdos(Cconis);
    key = key_status;
  }
  EraseRect(&r);
  DrawMenuBar();
  HiliteMenu(MENU_DESK);
  update_pending = UPDATE_REQUESTED;
  SetPort(port);
  free(mem);
  ShowCursor();
}

/* Ghidra address 0x000195c2: show_text_page */
/* Text page with 'press a key to continue' */

int show_text_page(char *text)

{
  int ret;
  Rect r;
  int line_count;
  short key;
  short abort_key;
  Point pt;
  
  line_count = 0;
  key = 0;
  abort_key = 0;
  while( true ) {
    if (*text == 0) {
      MoveTo(215,195);
      DrawString("[press a key to continue]");
      return 0;
    }
    ret = gemdos(Cconis);
    abort_key = ret;
    if (abort_key != 0) break;
    GetPen(&pt);
    if (*text == '\n') {
      MoveTo(3,pt.v + 10);
      line_count = line_count + 1;
      if (0x10 < line_count) {
        MoveTo(140,195);
        DrawString("[press a key to continue or esc to exit]");
        line_count = 0;
        key = 0;
        while (key == 0) {
          ret = gemdos(Cconis);
          key = ret;
        }
        ret = gemdos(Crawcin);
        if ((char)ret == '\x1b') {
          return 1;
        }
        SetRect(&r,0,0,639,199);
        EraseRect(&r);
        MoveTo(3,20);
      }
    }
    else if (*text != 0xd) {
      DrawChar(*text);
    }
    text = text + 1;
  }
  return 1;
}

/* Ghidra address 0x00020774: show_captains_log */
/* Captain's log: missions and ships sunk with dates. The original passes the address of
   Sub.captains_log, at GameState+0x5C4, and never reads it. sunk_count is never set to 0, also in the
   original (-0x14(a6)), so the count starts from what is on the stack. */

void show_captains_log(byte *log)

{
  int key_status;
  ShipClass SVar1;
  short key;
  Rect r;
  char date_text [30];
  char total_text [200];
  char text [20];
  int rec;
  char rec_name [32];
  int fd;
  int sunk_count;
  int shown;
  int total_tons;
  int line;
  int i;
  
  shown = 0;
  total_tons = 0;
  line = 0;
  FSOpen("ShipList",0,&fd);
  SetPort(screen_port);
  SetRect(&r,0,0,639,199);
  EraseRect(&r);
  draw_log_frame();
  for (i = 0; i < SHIP_NAME_COUNT; i = i + 1) {
    if (0 < g_name_used[i]) {
      sunk_count = sunk_count + 1;
    }
  }
  for (i = 0; i < SHIP_NAME_COUNT; i = i + 1) {
    if ((line == 10) && (shown < sunk_count + 1)) {
      line = 0;
      MoveTo(215,195);
      DrawString("[press a key to continue]");
      key = 0;
      while (key == 0) {
        key_status = gemdos(Cconis);
        key = key_status;
      }
      gemdos(Crawcin);
      SetRect(&r,0,0,639,199);
      EraseRect(&r);
      draw_log_frame();
    }
    if (0 < g_name_used[i]) {
      line = line + 1;
      shown = shown + 1;
      SetFPos(fd,fsFromStart,i * 38);
      FSRead(fd,0x26,&rec);
      MoveTo(12,line * 14 + 20);
      SVar1 = ship_class_from_name_index(i);
      switch(SVar1) {
      case PT_BOAT:
        strcat(rec_name," - PT");
        break;
      case DESTROYER:
        strcat(rec_name," - DS");
        break;
      case FREIGHTER:
        strcat(rec_name," - FR");
        break;
      case TROOP_CARRIER:
        strcat(rec_name," - TC");
        break;
      case TANKER:
        strcat(rec_name," - TK");
      }
      DrawString(rec_name);
      MoveTo(250,line * 14 + 20);
      DrawNumber(rec,text);
      total_tons = rec + total_tons;
      DrawString(text);
      MoveTo(425,line * 14 + 20);
      DrawNumber(g_name_used[i],date_text);
      text[0] = date_text[0];
      text[1] = date_text[1];
      text[2] = 0;
      strcat(text,"-");
      DrawString(text);
      DrawNumber(g_name_used[i],date_text);
      text[0] = date_text[2];
      text[1] = date_text[3];
      text[2] = 0;
      MoveTo(450,line * 14 + 20);
      DrawString(text);
      MoveTo(470,line * 14 + 20);
      DrawString("-1943");
    }
  }
  MoveTo(12,195);
  strcpy(total_text,"Total tonnage sunk    ");
  DrawNumber(total_tons,text);
  strcat(total_text,text);
  DrawString(total_text);
  MoveTo(375,195);
  strcpy(total_text,"Total Ships    ");
  DrawNumber(shown,text);
  strcat(total_text,text);
  DrawString(total_text);
  FSClose(fd);
  key = 0;
  while (key == 0) {
    key_status = gemdos(Cconis);
    key = key_status;
  }
  gemdos(Crawcin);
  EraseRect(&r);
  DrawMenuBar();
  HiliteMenu(MENU_DESK);
  update_pending = UPDATE_REQUESTED;
}

/* Ghidra address 0x00020c20: draw_log_frame */
void draw_log_frame(void)

{
  MoveTo(12,12);
  DrawString("Ship Name");
  MoveTo(250,12);
  DrawString("Tonnage");
  MoveTo(437,12);
  DrawString("Date Sunk");
  MoveTo(0,16);
  LineTo(639,16);
  MoveTo(225,16);
  LineTo(225,185);
  MoveTo(412,16);
  LineTo(412,185);
  MoveTo(0,185);
  LineTo(639,185);
}

/* Ghidra address 0x00020d0e: show_growlers_flag */
/* Reports > Growler's Flag: missions completed per type */

void show_growlers_flag(void)

{
  int len;
  char str [500];
  char plural_text [255];
  char summary_text [255];
  char mine_text [255];
  char rescue_text [255];
  char destroy_text [255];
  char total_text [255];
  
  DrawNumber(g_progress.destroy_done,destroy_text);
  DrawNumber(g_progress.rescue_done,rescue_text);
  DrawNumber(g_progress.mine_done,mine_text);
  if (g_progress.mine_done + g_progress.rescue_done + g_progress.destroy_done < 1) {
    strcpy(summary_text,"No missions completed.");
  }
  else {
    strcpy(summary_text,"You have completed ");
    DrawNumber(g_progress.mine_done + g_progress.rescue_done + g_progress.destroy_done,total_text);
    strcat(summary_text,total_text);
    if (g_progress.mine_done + g_progress.rescue_done + g_progress.destroy_done < 2) {
      strcpy(plural_text," mission");
    }
    else {
      strcpy(plural_text," missions");
    }
    strcat(summary_text,plural_text);
  }
  strcpy(str,"[0][    Growler\'s Flag|");
  strcat(str,"Destroy : ");
  strcat(str,destroy_text);
  len = strlen(rescue_text);
  if (0 < len) {
    strcat(str,"|");
    strcat(str,"Rescue  : ");
    strcat(str,rescue_text);
    len = strlen(mine_text);
    if (0 < len) {
      strcat(str,"|");
      strcat(str,"Mine    : ");
      strcat(str,mine_text);
      len = strlen(summary_text);
      if (0 < len) {
        strcat(str,"|");
        strcat(str,summary_text);
      }
    }
  }
  strcat(str,"][OK]");
  form_alert(1,str);
}

/* Ghidra address 0x00021610: xo_report */
/* Executive Officer's status report */

void xo_report(GameState *gs)

{
  int len;
  char alert_str [500];
  char str [99];
  char str_hull [99];
  char str_gas [99];
  char str_fuel [99];
  char str_bat [99];
  
  alert_str[0] = 0;
  str_hull[0] = 0;
  str_gas[0] = 0;
  str_fuel[0] = 0;
  str_bat[0] = 0;
  if ((gs->sub).power_flash.count == 0) {
    if ((gs->sub).battery.value < 1) {
      strcpy(str_bat,"Battery dead ");
    }
    else if ((gs->sub).battery.low_level < (gs->sub).battery.value) {
      if (g_status.damaged_systems[SYS_BATTERY] == SYSTEM_DAMAGED) {
        strcpy(str_bat,"Battery damaged ");
      }
    }
    else {
      strcpy(str_bat,"Battery low ");
    }
  }
  else {
    strcpy(str_bat,"Battery charging ");
  }
  if ((gs->sub).fuel.value < 1) {
    strcpy(str_fuel,"Fuel empty ");
  }
  else if (g_status.damaged_systems[SYS_FUEL_TANK] == SYSTEM_INTACT) {
    if ((gs->sub).fuel.value <= (gs->sub).fuel.low_level) {
      strcpy(str_fuel,"Fuel low ");
    }
  }
  else {
    strcpy(str_fuel,"Fuel leaking ");
  }
  if ((gs->sub).oxygen.value < 10001) {
    strcpy(str_gas,"O2 low.");
  }
  strcat(str_bat,str_fuel);
  strcat(str_bat,str_gas);
  str_gas[0] = 0;
  str_fuel[0] = 0;
  if (g_status.damaged_systems[SYS_DIVE_PLANES] == SYSTEM_DAMAGED) {
    strcpy(str_fuel,"D-planes damaged ");
  }
  if (g_status.damaged_systems[SYS_RUDDER] == SYSTEM_DAMAGED) {
    strcpy(str_gas,"Rudder damaged");
  }
  strcat(str_fuel,str_gas);
  str_gas[0] = 0;
  if (((g_status.detection < 9001) || (29999 < (gs->sub).depth.value)) ||
     (g_progress.tender_alert != 0)) {
    if (((g_status.detection < 1) || (29999 < (gs->sub).depth.value)) ||
       (g_progress.tender_alert != 0)) {
      if (29999 < (gs->sub).depth.value) {
        strcpy(str_gas,"Extreme Pressure on hull");
      }
    }
    else {
      strcpy(str_gas,"We might have lost them ");
    }
  }
  else {
    strcpy(str_gas,"We\'ve been detected ");
  }
  if ((g_condition.hull_damage < 1) || (19 < g_condition.hull_damage)) {
    if ((g_condition.hull_damage < 20) || (29 < g_condition.hull_damage)) {
      if ((g_condition.hull_damage < 30) || (39 < g_condition.hull_damage)) {
        if (39 < g_condition.hull_damage) {
          strcpy(str_hull,"Extreme damage to sub");
        }
      }
      else {
        strcpy(str_hull,"Sub heavily damaged");
      }
    }
    else {
      strcpy(str_hull,"Sub moderately damaged");
    }
  }
  else {
    strcpy(str_hull,"Sub lightly damaged");
  }
  if ((((str_bat[0] == 0) && (str_fuel[0] == 0)) && (str_gas[0] == 0)) &&
     (str_hull[0] == 0)) {
    strcpy(str_bat,"All secure Captain.");
  }
  while (str_bat[0] == 0) {
    strcpy(str_bat,str_fuel);
    strcpy(str_fuel,str_gas);
    strcpy(str_gas,str_hull);
    str_hull[0] = 0;
  }
  strcpy(str,str_fuel);
  strcat(str,str_gas);
  strcat(str,str_hull);
  if (str[0] != 0) {
    while (str_fuel[0] == 0) {
      strcpy(str_fuel,str_gas);
      strcpy(str_gas,str_hull);
      str_hull[0] = 0;
    }
  }
  str[0] = 0;
  strcat(str,str_gas);
  strcat(str,str_hull);
  if (str[0] != 0) {
    while (str_gas[0] == 0) {
      strcpy(str_gas,str_hull);
      str_hull[0] = 0;
    }
  }
  strcpy(alert_str,"[0][Executive Officer reports..|");
  strcat(alert_str,str_bat);
  len = strlen(str_fuel);
  if (0 < len) {
    strcat(alert_str,"|");
    strcat(alert_str,str_fuel);
    len = strlen(str_gas);
    if (0 < len) {
      strcat(alert_str,"|");
      strcat(alert_str,str_gas);
      len = strlen(str_hull);
      if (0 < len) {
        strcat(alert_str,"|");
        strcat(alert_str,str_hull);
      }
    }
  }
  strcat(alert_str,"][Carry On]");
  form_alert(1,alert_str);
}

/* Ghidra address 0x00021aac: sonar_report */
/* Contact report: distance, speed, level-dependent detail */

void sonar_report(GameState *gs)

{
  int i;
  char alert_str [500];
  char unit_text [255];
  char range_line [255];
  char speed_line [255];
  char heading_line [255];
  char count_line [255];
  char part_text [259];
  int speed;
  int dist;
  int nearest;
  int nearest_dist;
  int contact_count;
  
  nearest_dist = 4000;
  speed = 0;
  contact_count = 0;
  nearest = 0;
  if (g_status.damaged_systems[SYS_RADAR] == SYSTEM_INTACT) {
    if ((gs->sub).depth.value < 4600) {
      for (i = 0; i <= (char)(gs->sub).mission.ship_count; i = i + 1) {
        dist = distance((gs->sub).x10,(gs->sub).y10,(gs->sub).ships[i].x10,
                        (gs->sub).ships[i].y10);
        if ((dist < 3500) && (0 < (gs->sub).ships[i].hit_points)) {
          contact_count = contact_count + 1;
          if (dist < nearest_dist) {
            nearest = i;
            nearest_dist = dist;
          }
        }
      }
      if (contact_count < 1) {
        strcpy(count_line,"No objects on the scope");
        strcpy(heading_line,"");
        strcpy(speed_line,"");
        strcpy(range_line,"");
      }
      else {
        if (contact_count < 2) {
          strcpy(part_text," object on the scope.");
        }
        else {
          strcpy(part_text," objects on the scope.");
        }
        DrawNumber(contact_count,count_line);
        strcat(count_line,part_text);
        strcpy(heading_line,"Nearest: Heading ");
        DrawNumber((gs->sub).ships[nearest].course / 100,part_text);
        strcat(heading_line,part_text);
        strcpy(speed_line,"Speed ");
        if (g_status.detection < 1) {
          speed = (char)g_status.level + g_ship_settings.cruise_speed;
        }
        else if (nearest != 0) {
          speed = (char)g_status.level +
                  (char)g_ship_settings.battle_speed
                                    [(char)(gs->sub).ships[nearest].ship_class];
        }
        if (nearest == 0) {
          speed = g_ship_settings.cruise_speed + (char)g_status.level;
          if ((gs->sub).ships[0].next_waypoint == 0) {
            speed = speed * 2;
          }
        }
        DrawNumber(speed,part_text);
        strcpy(unit_text," knots...");
        strcat(speed_line,part_text);
        strcat(speed_line,unit_text);
        strcpy(range_line,"Range ");
        DrawNumber(nearest_dist,part_text);
        strcat(range_line,part_text);
        strcpy(unit_text," units.");
        strcat(range_line,unit_text);
      }
    }
    else {
      strcpy(count_line,"Sub too deep for radar");
      strcpy(heading_line,"");
      strcpy(speed_line,"");
      strcpy(range_line,"");
    }
  }
  else {
    strcpy(count_line,"Radar damaged.");
    strcpy(heading_line,"");
    strcpy(speed_line,"");
    strcpy(range_line,"");
  }
  strcpy(alert_str,"[0][Radar Operator reports..|");
  strcat(alert_str,count_line);
  i = strlen(heading_line);
  if (0 < i) {
    strcat(alert_str,"|");
    strcat(alert_str,heading_line);
    i = strlen(speed_line);
    if (0 < i) {
      strcat(alert_str,"|");
      strcat(alert_str,speed_line);
      i = strlen(range_line);
      if (0 < i) {
        strcat(alert_str,"|");
        strcat(alert_str,range_line);
      }
    }
  }
  strcat(alert_str,"][Carry On]");
  form_alert(1,alert_str);
}
