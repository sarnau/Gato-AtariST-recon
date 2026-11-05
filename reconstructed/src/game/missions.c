/*
 * missions.c - Missions: choosing, loading, ship names, time limit and completion
 *
 * Reconstructed from GATO.PRG with Ghidra. Function bodies retain the
 * decompiler's control flow and the project's hand-applied names, types,
 * local names, comments, call fixups, and switch overrides. Functions are
 * in the original's address order. See ../../README.md.
 */

#include "gato.h"

/* Ghidra address 0x0001945e: mission_time_alert */
/* Mission time: total limit, elapsed, left */

void mission_time_alert(GameState *gs)

{
  char alert_str [500];
  char time_left_str [99];
  char elapsed_time_str [99];
  char total_time_str [99];
  
  DrawNumber((char)(gs->sub).mission.hours,total_time_str);
  DrawNumber(g_progress.mission_clock / 3600,elapsed_time_str);
  DrawNumber((char)(gs->sub).mission.hours - g_progress.mission_clock / 3600,
             time_left_str);
  strcpy(alert_str,"[0][Mission Time|");
  strcat(alert_str,"Total Limit  ");
  strcat(alert_str,total_time_str);
  strcat(alert_str," min");
  strcat(alert_str,"|");
  strcat(alert_str,"Time elapsed ");
  strcat(alert_str,elapsed_time_str);
  strcat(alert_str," min");
  strcat(alert_str,"|");
  strcat(alert_str,"Time Left    ");
  strcat(alert_str,time_left_str);
  strcat(alert_str," min");
  strcat(alert_str,"][OK]");
  form_alert(1,alert_str);
}

/* Ghidra address 0x0001ef6a: level_passthrough_stub */
/* The original is a single rts.  Both callers have just loaded g_status.level
   into D0 and only call this function when that byte is at least 8. */

int level_passthrough_stub(void)

{
  int level;

  level = g_status.level;
  return level;
}

/* Ghidra address 0x00021f4c: extra_missions_dialog */
/* Mission > Extra Missions: needs the additional missions disk (file SEANH); then picks a mission
   1-20 from the tick count */

void extra_missions_dialog(GameState *gs)

{
  int fd;
  int exit_object;
  Dialog *dlg_mem;
  
  dlg_mem = open_dialog(TREE_EXTRA_MISSIONS);
  do_dialog(dlg_mem,&exit_object);
  close_dialog(dlg_mem);
  if (exit_object == 6) {
    fd = open("SEANH",O_RAW);
    if (fd == -1) {
      return;
    }
    fd = TickCount();
    start_mission(gs,fd % 20 + 1);
  }
}

/* Ghidra address 0x00021fce: start_mission */
/* Load mission n, name its ships, reset clock and flags, loadout dialog */

void start_mission(GameState *gs,int mission)

{
  int j;
  int sunk_count;
  int i;
  
  sunk_count = 0;
  HideCursor();
  for (i = 0; i < SHIP_NAME_COUNT; i = i + 1) {
    if (0 < g_name_used[i]) {
      sunk_count = sunk_count + 1;
    }
  }
  if (sunk_count < 80) {
    release_names();
    load_mission(&(gs->sub).mission,(gs->sub).ships + 1,mission);
    i = 1;
    while( true ) {
      if ((char)(gs->sub).mission.ship_count < i) break;
      assign_ship_name((gs->sub).ships + i);
      ship_init((gs->sub).ships + i);
      i = i + 1;
    }
    for (j = 0; j < 400000; j = j + 1) {
    }
    radio_message_page((gs->sub).mission.orders,(char)g_status.level < 8,true);
    g_progress.mission_clock = 0;
    g_progress.mission_count = 0;
    g_progress.task_done = TASK_IN_PROGRESS;
    if ((gs->sub).mission.category == MISSION_MINE) {
      ShowCursor();
      loadout_dialog(gs);
      draw_torpedo_count(&(gs->sub).tube_panel);
      draw_mines_left(&gs->sub);
    }
    if ((char)(gs->sub).mission.hours < 15) {
      DisableItem(menu_reports,4);
    }
    else {
      EnableItem(menu_reports,4);
    }
    EnableItem(menu_mission,2);
  }
  else {
    alert("You sunk the entire enemy fleet");
  }
  ShowCursor();
}

/* Ghidra address 0x000225e6: read_mission_header */
/* Read the 264-byte header of mission n from M */

void read_mission_header(MissionHeader *hdr,int mission)

{
  int fd;
  
  FSOpen("M",0,&fd);
  SetFPos(fd,fsFromStart,(mission + -1) * 2200);
  FSRead(fd,0x108,hdr);
  FSClose(fd);
}

/* Ghidra address 0x00022650: load_mission */
/* Read one 2200-byte record from M */

void load_mission(MissionHeader *hdr,ShipSlot *ships,int mission)

{
  int fd;
  
  FSOpen("M",0,&fd);
  SetFPos(fd,fsFromStart,(mission + -1) * 2200);
  FSRead(fd,0x108,hdr);
  FSRead(fd,0x790,ships);
  FSClose(fd);
}

/* Ghidra address 0x000226d4: assign_ship_name */
/* First unused SHIPLIST name in the class's range, wrapping to the start of the list. */

void assign_ship_name(ShipSlot *ship)

{
  ShipClass SVar1;
  ShipName name;
  
  switch(ship->ship_class) {
  case PT_BOAT:
    name = PT_T14_538;
    break;
  case DESTROYER:
    name = DD_AKIGUMO;
    break;
  case FREIGHTER:
    name = FR_AIYO_MARU;
    break;
  case TROOP_CARRIER:
    name = TC_AYATOSAN;
    break;
  case TANKER:
    name = TK_GENYO_MARU;
  }
  while (g_name_used[name] != 0) {
    name = name + FR_ASAHI_MARU;
    if (name == SHIP_NAME_COUNT) {
      name = FR_AIYO_MARU;
    }
  }
  g_name_used[name] = -1;
  SVar1 = ship_class_from_name_index(name);
  ship->ship_class = SVar1;
  ship->name_index = name;
}

/* Ghidra address 0x0002277c: release_names */
/* Turn 'in use' (-1) name entries back to free (0) */

void release_names(void)

{
  int i;
  
  for (i = 0; i < SHIP_NAME_COUNT; i = i + 1) {
    if (g_name_used[i] == -1) {
      g_name_used[i] = 0;
    }
  }
}

/* Ghidra address 0x000227b4: ship_class_from_name_index */
/* Map a ShipList name-table index to its ship class */
ShipClass ship_class_from_name_index(ShipName index)

{
  if (index < TK_GENYO_MARU) {
    return FREIGHTER;
  }
  if ((FR_YAMAURA_MARU < index) && (index < TC_AYATOSAN)) {
    return TANKER;
  }
  if ((TK_YOSHIDA_MARU < index) && (index < PT_T14_538)) {
    return TROOP_CARRIER;
  }
  if ((TC_IKUSHIMA < index) && (index < DD_AKIGUMO)) {
    return PT_BOAT;
  }
  if (index < DD_AKIGUMO) {
    return (ShipClass)index;
  }
  return DESTROYER;
}

/* Ghidra address 0x0002282a: read_ship_slot */
/* Read ship slot n of mission m from M */

void read_ship_slot(ShipSlot *ship,int mission,int slot)

{
  int fd;
  
  FSOpen("M",0,&fd);
  SetFPos(fd,fsFromStart,(slot + -1) * 242 + (mission + -1) * 2200 + 264);
  FSRead(fd,0xf2,ship);
  FSClose(fd);
}

/* Ghidra address 0x000228f2: mission_complete */
/* 'Congratulations, mission complete'; counts the mission in the Growler's Flag tally */

void mission_complete(GameState *gs)

{
  MissionCategory MVar1;
  
  alert("Congratulations, mission complete");
  EnableItem(menu_settings,1);
  EnableItem(menu_special,1);
  EnableItem(menu_mission,1);
  EnableItem(menu_mission,15);
  (gs->sub).mission.accomplished = true;
  MVar1 = (gs->sub).mission.category;
  if (MVar1 == MISSION_MINE) {
    g_progress.mine_done = g_progress.mine_done + 1;
  }
  else if (MVar1 == MISSION_RESCUE) {
    g_progress.rescue_done = g_progress.rescue_done + 1;
  }
  else if (MVar1 == MISSION_DESTROY) {
    g_progress.destroy_done = g_progress.destroy_done + 1;
  }
}
