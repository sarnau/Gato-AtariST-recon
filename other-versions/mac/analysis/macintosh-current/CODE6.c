/*
 * Fresh Ghidra MCP export for CODE6.bin.
 * Evidence only: this is not yet reconstructed source code.
 * Language assertion: 68000:BE:32:Macintosh.
 */

/* ---- CODE6.bin:00010000 save_load_dialog ---- */

// WARNING: Unknown calling convention

bool save_load_dialog(GameState *game,short slot)

{
  undefined4 extraout_A0;
  undefined1 uStack_1e;
  short sStack_1c;
  
  uStack_1e = 0;
  (*pcRam0100167a)();
  __m68k_trap(0xa97c);
  (*pcRam010016a2)(0,5000,0);
  __m68k_trap(0xa98b);
  (*pcRam01001632)(0,0,0,extraout_A0);
  __m68k_trap(0xa991);
  if (sStack_1c == 1) {
    load_game(game,slot);
    uStack_1e = 0xff;
  }
  else if ((sStack_1c != 2) && (sStack_1c == 3)) {
    save_game(game,slot);
  }
  __m68k_trap(0xa983);
  return (bool)uStack_1e;
}



/* ---- CODE6.bin:000100ae quit_dialog ---- */

// WARNING: Unknown calling convention

void quit_dialog(void)

{
  short sStack_12;
  
  __m68k_trap(0xa97c);
  __m68k_trap(0xa991);
  if (sStack_12 == 1) {
    __m68k_trap(0xa983);
    eject_game_disks();
  }
  else if (sStack_12 == 2) {
    __m68k_trap(0xa983);
  }
  return;
}



/* ---- CODE6.bin:00010104 confirm_new_game ---- */

// WARNING: Unknown calling convention

bool confirm_new_game(GameState *game)

{
  short **ppsVar1;
  undefined1 auStack_30 [2];
  undefined4 uStack_2e;
  short *psStack_2a;
  undefined4 uStack_26;
  undefined4 uStack_22;
  undefined2 uStack_1e;
  undefined4 uStack_1c;
  undefined1 uStack_18;
  short sStack_16;
  undefined4 uStack_14;
  GameState *pGStack_10;
  
  uStack_18 = 0;
  uStack_1c = 0;
  uStack_1e = 0x1389;
  uStack_22 = 0;
  __m68k_trap(0xa97c);
  uStack_14 = 0xffffffff;
  uStack_26 = 0;
  psStack_2a = &sStack_16;
  ppsVar1 = &psStack_2a;
  __m68k_trap(0xa991);
  if (sStack_16 == 1) {
    __m68k_trap(0xa14d);
    __m68k_trap(0xa04c);
    uStack_2e = 0x10152;
    pGStack_10 = game;
    load_game(game,0);
    uStack_18 = 0xff;
    ppsVar1 = (short **)auStack_30;
    __m68k_trap(0xa93a);
  }
  *(undefined4 *)((int)ppsVar1 + -4) = uStack_14;
  __m68k_trap(0xa983);
  return (bool)uStack_18;
}



/* ---- CODE6.bin:00010180 save_game ---- */

// WARNING: Unknown calling convention

void save_game(GameState *game,short slot)

{
  char cStack_d;
  
  cStack_d = (char)slot;
  s_Game_00010576[4] = cStack_d + '0';
  (*pcRam01001792)();
  (*pcRam010016aa)();
                    // A5 global: game_status_alarm_cooldown
  (*pcRam010016aa)();
                    // A5 global: sub_condition_hull_damage
  (*pcRam010016aa)();
                    // A5 global: sub_settings_acceleration
  (*pcRam010016aa)();
                    // A5 global: ship_settings
  (*pcRam010016aa)();
                    // A5 global: ship_name_usage
  (*pcRam010016aa)();
                    // A5 global: mission_progress_mission_clock
  (*pcRam010016aa)();
  (*pcRam010017ba)();
  return;
}



/* ---- CODE6.bin:0001025c load_game ---- */

// WARNING: Unknown calling convention

void load_game(GameState *game,short slot)

{
  bool bVar1;
  undefined2 in_D1u;
  undefined1 *puVar2;
  undefined1 auStack_78 [12];
  undefined1 auStack_6c [66];
  undefined4 uStack_2a;
  int iStack_22;
  int iStack_1e;
  char *pcStack_1a;
  GameState *pGStack_14;
  undefined4 uStack_10;
  
  iStack_22 = 0;
  pcStack_1a = s_Game_00010576;
  uStack_10._3_1_ = (char)slot;
  s_Game_00010576[4] = (char)uStack_10 + '0';
  uStack_2a = 0x10298;
  pGStack_14 = game;
  uStack_10 = CONCAT22(in_D1u,slot);
  (*pcRam01001792)();
  uStack_2a = 0x102ac;
  (*pcRam0100165a)();
                    // A5 global: game_status_alarm_cooldown
  uStack_2a = 0x102c2;
  (*pcRam0100165a)();
                    // A5 global: sub_condition_hull_damage
  uStack_2a = 0x102d8;
  (*pcRam0100165a)();
                    // A5 global: sub_settings_acceleration
  uStack_2a = 0x102ee;
  (*pcRam0100165a)();
                    // A5 global: ship_settings
  uStack_2a = 0x10304;
  (*pcRam0100165a)();
                    // A5 global: ship_name_usage
  uStack_2a = 0x1031a;
  (*pcRam0100165a)();
                    // A5 global: mission_progress_mission_clock
  uStack_2a = 0x10330;
  (*pcRam0100165a)();
  uStack_2a = 0x1033a;
  (*pcRam010017ba)();
                    // A5 global: periscope_view_dirty
  a5_globals_model.periscope_view_dirty = false;
  if (((pGStack_14->sub).mission.accomplished == false) && (uStack_10 != 0)) {
    bVar1 = false;
  }
  else {
    bVar1 = true;
  }
  if (bVar1) {
                    // A5 global: menus_6
    __m68k_trap(0xa93a);
  }
  else {
                    // A5 global: menus_6
    __m68k_trap(0xa939);
  }
  if (a5_globals_model.game_status.detection < 0x3840) {
    __m68k_trap(0xa939);
    __m68k_trap(0xa939);
    __m68k_trap(0xa939);
    __m68k_trap(0xa939);
    if (a5_globals_model.game_status.time_scale == 10) {
      __m68k_trap(0xa945);
    }
    else {
      __m68k_trap(0xa945);
    }
  }
  else {
    __m68k_trap(0xa93a);
    __m68k_trap(0xa945);
    __m68k_trap(0xa93a);
    __m68k_trap(0xa93a);
    __m68k_trap(0xa93a);
  }
  if (a5_globals_model.game_status.daytime == 0) {
    __m68k_trap(0xa93a);
    __m68k_trap(0xa939);
  }
  else {
    __m68k_trap(0xa93a);
    __m68k_trap(0xa939);
  }
  __m68k_trap(0xa945);
  if (a5_globals_model.game_status.suspended == 0) {
    __m68k_trap(0xa93a);
    __m68k_trap(0xa939);
  }
  else {
    __m68k_trap(0xa93a);
    __m68k_trap(0xa939);
  }
  puVar2 = auStack_6c;
  for (iStack_1e = 0; iStack_1e < 0x59; iStack_1e = iStack_1e + 1) {
    if (0 < a5_globals_model.ship_name_usage[iStack_1e]) {
      iStack_22 = iStack_22 + 1;
    }
  }
  if (0x4f < iStack_22) {
    __m68k_trap(0xa93a);
    puVar2 = auStack_78;
    __m68k_trap(0xa93a);
  }
  if ((char)(pGStack_14->sub).mission.hours < '\x0f') {
    *(long *)(puVar2 + -4) = a5_globals_model.menus[4];
    *(undefined2 *)(puVar2 + -6) = 4;
    __m68k_trap(0xa93a);
  }
  else {
    *(long *)(puVar2 + -4) = a5_globals_model.menus[4];
    *(undefined2 *)(puVar2 + -6) = 4;
    __m68k_trap(0xa939);
  }
  if (a5_globals_model.game_status.damaged_systems[8] == SYSTEM_DAMAGED) {
    *(long *)(puVar2 + -10) = a5_globals_model.menus[7];
    *(undefined2 *)(puVar2 + -0xc) = 5;
    __m68k_trap(0xa93a);
  }
  else {
    *(long *)(puVar2 + -10) = a5_globals_model.menus[7];
    *(undefined2 *)(puVar2 + -0xc) = 5;
    __m68k_trap(0xa939);
  }
  return;
}



/* ---- CODE6.bin:0001052e eject_game_disks ---- */

// WARNING: Unknown calling convention

void eject_game_disks(void)

{
  undefined1 *puVar1;
  short sVar2;
  undefined1 *puVar3;
  undefined1 *puVar4;
  
  sVar2 = 0x18;
  puVar1 = (undefined1 *)register_SP;
  do {
    puVar3 = puVar1;
    *(undefined2 *)(puVar3 + -2) = 0;
    sVar2 = sVar2 + -1;
    puVar1 = puVar3 + -2;
  } while (sVar2 != -1);
  *(undefined2 *)(puVar3 + 0x16) = 0xfffb;
  *(undefined2 *)(puVar3 + 0x14) = 1;
  *(undefined2 *)(puVar3 + 0x18) = 7;
  __m68k_trap(0xa017);
  sVar2 = 0x18;
  puVar1 = puVar3 + 0x30;
  do {
    puVar4 = puVar1;
    *(undefined2 *)(puVar4 + -2) = 0;
    sVar2 = sVar2 + -1;
    puVar1 = puVar4 + -2;
  } while (sVar2 != -1);
  *(undefined2 *)(puVar4 + 0x16) = 0xfffb;
  *(undefined2 *)(puVar4 + 0x14) = 2;
  *(undefined2 *)(puVar4 + 0x18) = 7;
  __m68k_trap(0xa017);
  reset();
  return;
}


