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

// WARNING: Unknown calling convention

bool level_dialog(void)

{
  ushort uVar1;
  int *piVar2;
  int aiStack_2e [4];
  undefined2 uStack_1e;
  undefined4 uStack_1c;
  char cStack_18;
  ushort uStack_14;
  ushort uStack_12;
  undefined4 uStack_10;
  
  cStack_18 = -1;
  uStack_12 = 0xff;
                    // A5 global: game_status_level
  uStack_14 = (ushort)(char)(a5_globals_model.game_status.level + 3);
  uStack_1c = 0;
  uStack_1e = 0x12d;
  aiStack_2e[3] = 0;
  __m68k_trap(0xa97c);
  uStack_10 = 0xffffffff;
  uVar1 = (*pcRam0100198a)();
  piVar2 = aiStack_2e + 3;
  while( true ) {
    if (cStack_18 == '\0') {
      return SUB21(uVar1,0);
    }
    *(undefined4 *)((int)piVar2 + -4) = 0;
    *(ushort **)((int)piVar2 + -8) = &uStack_12;
    __m68k_trap(0xa991);
    if (uStack_12 == 1) break;
    if (uStack_12 == 2) {
      *(undefined4 *)((int)piVar2 + -0xc) = uStack_10;
      __m68k_trap(0xa983);
      return false;
    }
    if (((((((uStack_12 == 3) || (uStack_12 == 4)) || (uStack_12 == 5)) ||
          ((uStack_12 == 6 || (uStack_12 == 7)))) ||
         ((uStack_12 == 8 || ((uStack_12 == 9 || (uStack_12 == 10)))))) ||
        ((uStack_12 == 0xb || (uVar1 = uStack_12, uStack_12 == 0xc)))) &&
       (uVar1 = uStack_14, uStack_14 != uStack_12)) {
      *(undefined4 *)((int)piVar2 + -0xc) = 0x100e0;
      (*pcRam0100198a)();
      *(undefined4 *)((int)piVar2 + -0xc) = 0x100f4;
      uVar1 = (*pcRam0100198a)();
      uStack_14 = uStack_12;
    }
    piVar2 = (int *)((int)piVar2 + -8);
  }
  *(undefined4 *)((int)piVar2 + -0xc) = uStack_10;
  __m68k_trap(0xa983);
  a5_globals_model.game_status.level = (char)uStack_14 - 3;
  return true;
}



/* ---- CODE4.bin:00010156 show_target_book ---- */

// WARNING: Removing unreachable block (ram,0x0001031c)
// WARNING: Unknown calling convention

void show_target_book(void)

{
  undefined4 extraout_A0;
  undefined1 auStack_18 [16];
  
  __m68k_trap(0xa8a7);
  (*pcRam010016f2)(0x122,0x1ea,0x50,0x14,auStack_18);
  __m68k_trap(0xa873);
  __m68k_trap(0xa88a);
  __m68k_trap(0xa887);
  __m68k_trap(0xa888);
  __m68k_trap(0xa8a7);
  __m68k_trap(0xa9bc);
  __m68k_trap(0xa8f6);
  __m68k_trap(0xa893);
  (*pcRam0100175a)(0x5f,10,auStack_18,0x7d3,0,0,0x4e,0x92,0x2d,10,auStack_18,1,2,0xc,extraout_A0);
  __m68k_trap(0xa8a7);
  __m68k_trap(0xa9bc);
  __m68k_trap(0xa8f6);
  __m68k_trap(0xa893);
  (*pcRam0100175a)(0x5f,0xa7,auStack_18,0x837,0,0,0x4e,0x12f,0x14,0xa7,auStack_18);
  __m68k_trap(0xa8a7);
  __m68k_trap(0xa9bc);
  __m68k_trap(0xa8f6);
  __m68k_trap(0xa893);
  (*pcRam0100175a)(0x5f,0x144,auStack_18,0x89b,0,0,0x4e,0x1c2,0x19,0x14e,auStack_18);
  __m68k_trap(0xa8a7);
  __m68k_trap(0xa9bc);
  __m68k_trap(0xa8f6);
  __m68k_trap(0xa893);
  (*pcRam0100175a)(0xcc,10,auStack_18,0x8ff,0,0,0xbb,0x92,0x90,10,auStack_18);
  __m68k_trap(0xa8a7);
  __m68k_trap(0xa9bc);
  __m68k_trap(0xa8f6);
  __m68k_trap(0xa893);
  (*pcRam0100175a)(0xcc,0xa7,auStack_18,0x963,0,0,0xbb,0x12f,0x86,0xa7,auStack_18);
  __m68k_trap(0xa8a7);
  __m68k_trap(0xa9bc);
  __m68k_trap(0xa8f6);
  __m68k_trap(0xa893);
  (*pcRam0100175a)(0xcc,0x144,auStack_18,0x9c7,0,0,0xbb,0x1cc,0x86,0x144,auStack_18);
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
// WARNING: Unknown calling convention

void show_shortcuts(void)

{
  undefined1 auStack_14 [12];
  
  __m68k_trap(0xa8a7);
  (*pcRam010016f2)(0x139,0x1af,0x28,0x42,auStack_14);
  __m68k_trap(0xa9bc);
  __m68k_trap(0xa873);
  __m68k_trap(0xa8f6);
  do {
    __m68k_trap(0xa974);
  } while( true );
}



/* ---- CODE4.bin:0001044c mission_time_alert ---- */

// WARNING: Unknown calling convention

void mission_time_alert(GameState *game)

{
  undefined4 extraout_A0;
  undefined4 extraout_A0_00;
  undefined4 extraout_A0_01;
  
  __m68k_trap(0xa97c);
  (*pcRam0100167a)(0,0x14be,0);
  (*pcRam010017d2)();
  (*pcRam0100167a)();
  (*pcRam010017d2)();
  (*pcRam0100167a)();
  (*pcRam010016a2)();
  (*pcRam010016a2)(extraout_A0);
  (*pcRam010016a2)(extraout_A0_00);
  __m68k_trap(0xa98b);
  (*pcRam01001632)(0,extraout_A0_01);
  (*pcRam01001632)();
  (*pcRam01001632)();
  __m68k_trap(0xa991);
  __m68k_trap(0xa98b);
  __m68k_trap(0xa983);
  return;
}


