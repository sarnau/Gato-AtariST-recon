/*
 * savegame.c - Saving and loading games
 *
 * Reconstructed from GATO.PRG with Ghidra. Function bodies retain the
 * decompiler's control flow and the project's hand-applied names, types,
 * local names, comments, call fixups, and switch overrides. Functions are
 * in the original's address order. See ../../README.md.
 */

#include "gato.h"

/* Ghidra address 0x0001bc72: save_load_dialog */
bool save_load_dialog(GameState *gs,int slot)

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

/* Ghidra address 0x0001bde6: save_game */
/* GAMEn: state 3658, 0x1BAA8 52, 0x1BA80 40, 0x1CCC3 11, 0x1BB04 17, 0x1CD30 178, 0x1BADC 26. A
   missing GAMEn is created (dopen falls back to Fcreate) */

void save_game(GameState *gs,int slot)

{
  static char save_name[6] = {'G','A','M','E',' ',0}; /* 00029cde */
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

void load_game(GameState *gs,int slot)

{
  static char load_name[6] = {'G','A','M','E',' ',0}; /* 00029ce4 */
  static byte unused_flag; /* 00029f4e */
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
