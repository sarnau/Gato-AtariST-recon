/*
 * Fresh Ghidra MCP export for CODE8.bin.
 * Evidence only: this is not yet reconstructed source code.
 * Language assertion: 68000:BE:32:Macintosh.
 */

/* ---- CODE8.bin:00010000 sonar_report ---- */

// WARNING: Unknown calling convention

void sonar_report(GameState *game)

{
  bool bVar1;
  int iVar2;
  int extraout_D1;
  int extraout_A0;
  undefined4 extraout_A0_00;
  undefined4 extraout_A0_01;
  undefined4 extraout_A0_02;
  undefined4 extraout_A0_03;
  int iStack_26;
  int iStack_22;
  int iStack_1e;
  int iStack_1a;
  
  iStack_22 = 0;
  iStack_1a = 0;
  iStack_1e = 4000;
  __m68k_trap(0xa97c);
  __m68k_trap(0xa873);
  if (a5_globals_model.game_status.damaged_systems[2] == SYSTEM_INTACT) {
    if ((game->sub).depth.value < 5000) {
      for (iStack_26 = 0; iStack_26 <= (short)(char)(game->sub).mission.ship_count;
          iStack_26 = iStack_26 + 1) {
        (*pcRam010016e2)();
        (*pcRam010016e2)();
        iVar2 = (*pcRam01001712)();
        if ((iVar2 < 0xdac) &&
           ((*pcRam010016e2)(), '\0' < *(char *)(extraout_D1 + extraout_A0 + 0x5e7))) {
          bVar1 = true;
        }
        else {
          bVar1 = false;
        }
        if ((bVar1) && (iStack_1a = iStack_1a + 1, iVar2 < iStack_1e)) {
          iStack_22 = iStack_26;
          iStack_1e = iVar2;
        }
      }
      if (iStack_1a < 1) {
        (*pcRam0100178a)();
      }
      else {
        if (iStack_1a < 2) {
          (*pcRam0100178a)();
        }
        else {
          (*pcRam0100178a)();
        }
        (*pcRam0100167a)();
        (*pcRam01001662)();
        (*pcRam0100178a)();
        (*pcRam010016e2)();
        (*pcRam010017d2)();
        (*pcRam0100167a)();
        (*pcRam0100178a)();
        (*pcRam01001662)();
        (*pcRam01001662)();
        (*pcRam0100178a)();
        if ((0 < a5_globals_model.game_status.detection) && (iStack_22 != 0)) {
          (*pcRam010016e2)();
        }
        (*pcRam0100167a)();
        (*pcRam0100178a)();
        (*pcRam01001662)();
        (*pcRam01001662)();
        (*pcRam0100178a)();
        (*pcRam0100167a)();
        (*pcRam01001662)();
        (*pcRam0100178a)();
        (*pcRam01001662)();
      }
    }
    else {
      (*pcRam0100178a)();
    }
  }
  else {
    (*pcRam0100178a)(0xffffffff,0,0x7d4,0);
  }
  (*pcRam010016a2)();
  (*pcRam010016a2)(extraout_A0_00);
  (*pcRam010016a2)(extraout_A0_01);
  (*pcRam010016a2)(extraout_A0_02);
  __m68k_trap(0xa98b);
  (*pcRam01001632)(extraout_A0_03);
  (*pcRam01001632)();
  (*pcRam01001632)();
  (*pcRam01001632)();
  __m68k_trap(0xa991);
  __m68k_trap(0xa98b);
  __m68k_trap(0xa983);
  return;
}



/* ---- CODE8.bin:000103f0 xo_report ---- */

// WARNING: Removing unreachable block (ram,0x00010802)
// WARNING: Removing unreachable block (ram,0x0001080a)
// WARNING: Removing unreachable block (ram,0x0001076e)
// WARNING: Removing unreachable block (ram,0x000107a6)
// WARNING: Removing unreachable block (ram,0x000107ae)
// WARNING: Removing unreachable block (ram,0x000107d6)
// WARNING: Removing unreachable block (ram,0x00010822)
// WARNING: Unknown calling convention

void xo_report(GameState *game)

{
  bool bVar1;
  
  __m68k_trap(0xa97c);
  __m68k_trap(0xa873);
  if ((game->sub).power_flash.count == 0) {
    if ((game->sub).battery.value < 1) {
      (*pcRam0100178a)();
    }
    else if ((game->sub).battery.low_level < (game->sub).battery.value) {
      if (a5_globals_model.game_status.damaged_systems[10] != SYSTEM_INTACT) {
        (*pcRam0100178a)(0xffffffff,0,0x7d2,0,0);
      }
    }
    else {
      (*pcRam0100178a)();
    }
  }
  else {
    (*pcRam0100178a)();
  }
  if ((game->sub).fuel.value < 1) {
    (*pcRam0100178a)();
  }
  else if (a5_globals_model.game_status.damaged_systems[9] == SYSTEM_INTACT) {
    if ((game->sub).fuel.value <= (game->sub).fuel.low_level) {
      (*pcRam0100178a)();
    }
  }
  else {
    (*pcRam0100178a)();
  }
  if ((game->sub).oxygen.value < 0x2711) {
    (*pcRam0100178a)();
  }
  (*pcRam01001662)();
  (*pcRam01001662)();
  if (a5_globals_model.game_status.damaged_systems[0xd] != SYSTEM_INTACT) {
    (*pcRam0100178a)();
  }
  if (a5_globals_model.game_status.damaged_systems[0xc] != SYSTEM_INTACT) {
    (*pcRam0100178a)();
  }
  (*pcRam01001662)();
  if ((a5_globals_model.game_status.detection < 0x2329) || (29999 < (game->sub).depth.value)) {
    bVar1 = false;
  }
  else {
    bVar1 = true;
  }
  if ((bVar1) && (a5_globals_model.mission_progress.tender_alert == 0)) {
    bVar1 = true;
  }
  else {
    bVar1 = false;
  }
  if (bVar1) {
    (*pcRam0100178a)();
  }
  else {
    if ((a5_globals_model.game_status.detection < 1) || (29999 < (game->sub).depth.value)) {
      bVar1 = false;
    }
    else {
      bVar1 = true;
    }
    if ((bVar1) && (a5_globals_model.mission_progress.tender_alert == 0)) {
      bVar1 = true;
    }
    else {
      bVar1 = false;
    }
    if (bVar1) {
      (*pcRam0100178a)();
    }
    else if (29999 < (game->sub).depth.value) {
      (*pcRam0100178a)();
    }
  }
  if ((a5_globals_model.sub_condition.hull_damage < 1) ||
     (0x13 < a5_globals_model.sub_condition.hull_damage)) {
    bVar1 = false;
  }
  else {
    bVar1 = true;
  }
  if (bVar1) {
    (*pcRam0100178a)();
  }
  else {
    if ((a5_globals_model.sub_condition.hull_damage < 0x14) ||
       (0x1d < a5_globals_model.sub_condition.hull_damage)) {
      bVar1 = false;
    }
    else {
      bVar1 = true;
    }
    if (bVar1) {
      (*pcRam0100178a)();
    }
    else {
      if ((a5_globals_model.sub_condition.hull_damage < 0x1e) ||
         (0x27 < a5_globals_model.sub_condition.hull_damage)) {
        bVar1 = false;
      }
      else {
        bVar1 = true;
      }
      if (bVar1) {
        (*pcRam0100178a)();
      }
      else if (0x27 < a5_globals_model.sub_condition.hull_damage) {
        (*pcRam0100178a)();
      }
    }
  }
  (*pcRam0100178a)();
  do {
    (*pcRam0100178a)();
    (*pcRam0100178a)();
    (*pcRam0100178a)();
  } while( true );
}


