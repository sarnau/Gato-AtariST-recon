/*
 * Fresh Ghidra MCP export for CODE4.bin.
 * Evidence only: this is not yet reconstructed source code.
 * Language assertion: 68000:BE:32:Macintosh.
 */

/* ---- CODE4.bin:00010000 about_dialog ---- */

// WARNING: Unknown calling convention

void about_dialog(void)

{
  __m68k_trap(0xa97c);
  __m68k_trap(0xa873);
  __m68k_trap(0xa887);
  __m68k_trap(0xa991);
  __m68k_trap(0xa983);
  return;
}



/* ---- CODE4.bin:0001003c level_dialog ---- */

// WARNING: Globals starting with '_' overlap smaller symbols at the same address
// WARNING: Unknown calling convention

bool level_dialog(void)

{
  uint extraout_D0;
  uint uVar1;
  uint extraout_D0_00;
  int *piVar2;
  int aiStack_2e [4];
  undefined2 uStack_1e;
  undefined4 uStack_1c;
  char cStack_18;
  ushort uStack_14;
  ushort uStack_12;
  GrafPort *pGStack_10;
  
  cStack_18 = -1;
  uStack_12 = 0xff;
                    // A5 global: game_status_level
  uStack_14 = (ushort)(char)(a5_globals_model.game_status.level + 3);
  uStack_1c = 0;
  uStack_1e = 0x12d;
  aiStack_2e[3] = 0;
  __m68k_trap(0xa97c);
  pGStack_10 = (GrafPort *)0xffffffff;
  set_dialog_control_value((GrafPort *)0xffffffff,uStack_14,0xff);
  piVar2 = aiStack_2e + 3;
  uVar1 = extraout_D0;
  while( true ) {
    if (cStack_18 == '\0') {
      return SUB41(uVar1,0);
    }
    *(undefined4 *)((int)piVar2 + -4) = 0;
    *(ushort **)((int)piVar2 + -8) = &uStack_12;
    __m68k_trap(0xa991);
    uVar1 = (uint)uStack_12;
    if (uStack_12 == 1) break;
    if (uStack_12 == 2) {
      *(GrafPort **)((int)piVar2 + -0xc) = pGStack_10;
      __m68k_trap(0xa983);
      return false;
    }
    if (((((((uStack_12 == 3) || (uStack_12 == 4)) || (uStack_12 == 5)) ||
          ((uStack_12 == 6 || (uStack_12 == 7)))) ||
         ((uStack_12 == 8 || ((uStack_12 == 9 || (uStack_12 == 10)))))) ||
        ((uStack_12 == 0xb || (uStack_12 == 0xc)))) &&
       (uVar1 = (uint)uStack_14, uStack_14 != uStack_12)) {
      *(undefined4 *)((int)piVar2 + -0xc) = 0x100e0;
      set_dialog_control_value(pGStack_10,uStack_14,0);
      *(undefined4 *)((int)piVar2 + -0xc) = 0x100f4;
      set_dialog_control_value(pGStack_10,uStack_12,0xff);
      uStack_14 = uStack_12;
      uVar1 = extraout_D0_00;
    }
    piVar2 = (int *)((int)piVar2 + -8);
  }
  *(GrafPort **)((int)piVar2 + -0xc) = pGStack_10;
  __m68k_trap(0xa983);
  a5_globals_model.game_status.level = (char)uStack_14 - 3;
  return true;
}



/* ---- CODE4.bin:00010156 show_target_book ---- */

// WARNING: Removing unreachable block (ram,0x0001031c)
// WARNING: Globals starting with '_' overlap smaller symbols at the same address
// WARNING: Unknown calling convention

void show_target_book(void)

{
  Rect RStack_18;
  GrafPort *pGStack_10;
  
  __m68k_trap(0xa8a7);
  pGStack_10 = create_and_set_port(&RStack_18,0xd,1);
  __m68k_trap(0xa873);
  __m68k_trap(0xa88a);
  __m68k_trap(0xa887);
  __m68k_trap(0xa888);
  __m68k_trap(0xa8a7);
  __m68k_trap(0xa9bc);
  __m68k_trap(0xa8f6);
  __m68k_trap(0xa893);
  draw_string(s_PT_Boat_0001054f);
  __m68k_trap(0xa8a7);
  __m68k_trap(0xa9bc);
  __m68k_trap(0xa8f6);
  __m68k_trap(0xa893);
  draw_string(s_Destroyer_00010530);
  __m68k_trap(0xa8a7);
  __m68k_trap(0xa9bc);
  __m68k_trap(0xa8f6);
  __m68k_trap(0xa893);
  draw_string(s_Freighter_00010557);
  __m68k_trap(0xa8a7);
  __m68k_trap(0xa9bc);
  __m68k_trap(0xa8f6);
  __m68k_trap(0xa893);
  draw_string(s_Troop_Carrier_00010541);
  __m68k_trap(0xa8a7);
  __m68k_trap(0xa9bc);
  __m68k_trap(0xa8f6);
  __m68k_trap(0xa893);
  draw_string(s_Tanker_0001053a);
  __m68k_trap(0xa8a7);
  __m68k_trap(0xa9bc);
  __m68k_trap(0xa8f6);
  __m68k_trap(0xa893);
  draw_string(s_Subtender_00010526);
  do {
    __m68k_trap(0xa974);
  } while( true );
}



/* ---- CODE4.bin:00010332 show_history ---- */

// WARNING: Unknown calling convention

void show_history(void)

{
  undefined4 uVar1;
  int *piVar2;
  undefined1 *puVar3;
  int iStack_16;
  short asStack_12 [5];
  
  iStack_16 = 0;
  piVar2 = &iStack_16;
  while( true ) {
    while( true ) {
      puVar3 = (undefined1 *)piVar2;
      if (6 < iStack_16) {
        return;
      }
      *(undefined4 *)(puVar3 + -4) = 0;
      *(short *)(puVar3 + -6) = (short)iStack_16 + 0x7e4;
      *(undefined4 *)(puVar3 + -10) = 0;
      *(undefined4 *)(puVar3 + -0xe) = 0xffffffff;
      __m68k_trap(0xa97c);
      uVar1 = *(undefined4 *)(puVar3 + -0xe);
      *(undefined4 *)(puVar3 + -0xe) = uVar1;
      __m68k_trap(0xa873);
      *(undefined2 *)(puVar3 + -0x10) = 2;
      __m68k_trap(0xa887);
      *(undefined4 *)(puVar3 + -0x14) = 0;
      *(short **)(puVar3 + -0x18) = asStack_12;
      __m68k_trap(0xa991);
      if (asStack_12[0] != 1) break;
      iStack_16 = iStack_16 + 1;
      *(undefined4 *)(puVar3 + -0x1c) = uVar1;
      __m68k_trap(0xa983);
      piVar2 = (int *)(puVar3 + -0x1c);
    }
    if (asStack_12[0] == 2) break;
    piVar2 = (int *)(puVar3 + -0x18);
    if (asStack_12[0] == 3) {
      iStack_16 = iStack_16 + -1;
      *(undefined4 *)(puVar3 + -0x1c) = uVar1;
      __m68k_trap(0xa983);
      piVar2 = (int *)(puVar3 + -0x1c);
    }
  }
  *(undefined4 *)(puVar3 + -0x1c) = uVar1;
  __m68k_trap(0xa983);
  return;
}



/* ---- CODE4.bin:000103cc show_shortcuts ---- */

// WARNING: Removing unreachable block (ram,0x00010436)
// WARNING: Globals starting with '_' overlap smaller symbols at the same address
// WARNING: Unknown calling convention

void show_shortcuts(void)

{
  Rect RStack_14;
  
  __m68k_trap(0xa8a7);
  create_and_set_port(&RStack_14,0xc,1);
  __m68k_trap(0xa9bc);
  __m68k_trap(0xa873);
  __m68k_trap(0xa8f6);
  do {
    __m68k_trap(0xa974);
  } while( true );
}



/* ---- CODE4.bin:0001044c mission_time_alert ---- */

// WARNING: Globals starting with '_' overlap smaller symbols at the same address
// WARNING: Unknown calling convention

void mission_time_alert(GameState *game)

{
  long lVar1;
  int extraout_A0;
  char acStack_46 [16];
  char acStack_36 [16];
  char acStack_26 [18];
  undefined4 uStack_14;
  GameState *pGStack_10;
  
  __m68k_trap(0xa97c);
  uStack_14 = 0xffffffff;
  pGStack_10 = game;
  integer_to_string((int)(short)(char)(game->sub).mission.hours,acStack_26);
  lVar1 = LDIVS(0xe10,a5_globals_model.mission_progress.mission_clock);
  integer_to_string(lVar1,acStack_36);
  lVar1 = LDIVS(0xe10,a5_globals_model.mission_progress.mission_clock);
  integer_to_string((short)*(char *)(extraout_A0 + 0x5c1) - lVar1,acStack_46);
  CtoPStr(acStack_26);
  CtoPStr(acStack_36);
  CtoPStr(acStack_46);
  __m68k_trap(0xa98b);
  PtoCStr(acStack_26);
  PtoCStr(acStack_36);
  PtoCStr(acStack_46);
  __m68k_trap(0xa991);
  __m68k_trap(0xa98b);
  __m68k_trap(0xa983);
  return;
}


