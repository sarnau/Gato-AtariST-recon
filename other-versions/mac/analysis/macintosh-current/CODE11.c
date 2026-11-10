/*
 * Fresh Ghidra MCP export for CODE11.bin.
 * Evidence only: this is not yet reconstructed source code.
 * Language assertion: 68000:BE:32:Macintosh.
 */

/* ---- CODE11.bin:00010000 show_captains_log ---- */

// WARNING: Unknown calling convention

void show_captains_log(uchar *captains_log)

{
  bool bVar1;
  undefined4 extraout_D1;
  short extraout_D1w;
  short extraout_D1w_00;
  short extraout_D1w_01;
  undefined2 *puVar2;
  undefined2 uStack_74;
  undefined2 uStack_72;
  undefined4 uStack_70;
  undefined4 uStack_6c;
  undefined2 uStack_68;
  undefined4 uStack_66;
  int iStack_4e;
  int iStack_26;
  int iStack_22;
  int iStack_1e;
  int iStack_1a;
  int iStack_16;
  undefined1 auStack_12 [2];
  undefined4 uStack_10;
  
  iStack_1a = 0;
  iStack_1e = 0;
  iStack_22 = 0;
  uStack_66 = 0x10030;
  (*pcRam01001792)();
  uStack_66 = 0;
  uStack_68 = 0x7d1;
  uStack_6c = 0;
  __m68k_trap(0xa97c);
  uStack_10 = 0xffffffff;
  uStack_70 = 0xffffffff;
  __m68k_trap(0xa873);
  uStack_72 = 2;
  __m68k_trap(0xa887);
  uStack_74 = 0xc;
  __m68k_trap(0xa88a);
  draw_log_frame();
  puVar2 = &uStack_74;
  for (iStack_16 = 0; iStack_16 < 0x59; iStack_16 = iStack_16 + 1) {
    if (0 < a5_globals_model.ship_name_usage[iStack_16]) {
      iStack_26 = iStack_26 + 1;
    }
  }
  for (iStack_16 = 0; iStack_16 < 0x59; iStack_16 = iStack_16 + 1) {
    if ((iStack_1a == 10) && (iStack_22 < iStack_26 + 1)) {
      bVar1 = true;
    }
    else {
      bVar1 = false;
    }
    if (bVar1) {
      *(undefined4 *)((int)puVar2 + -4) = 0;
      *(undefined1 **)((int)puVar2 + -8) = auStack_12;
      __m68k_trap(0xa991);
      iStack_1a = 0;
      *(undefined1 **)((int)puVar2 + -0xc) = &LAB_000100f4;
      draw_log_frame();
      puVar2 = (undefined2 *)((int)puVar2 + -8);
    }
    if (0 < a5_globals_model.ship_name_usage[iStack_16]) {
      iStack_1a = iStack_1a + 1;
      iStack_22 = iStack_22 + 1;
      *(undefined4 *)((int)puVar2 + -4) = 0x1012a;
      (*pcRam010016e2)();
      *(undefined4 *)((int)puVar2 + -4) = extraout_D1;
      *(undefined4 *)((int)puVar2 + -4) = 0x10144;
      (*pcRam01001782)();
      *(undefined4 *)((int)puVar2 + -4) = 0x1015a;
      (*pcRam0100165a)();
      *(undefined2 *)((int)puVar2 + -2) = 10;
      *(undefined4 *)((int)puVar2 + -6) = 0x1016c;
      (*pcRam010016e2)();
      *(short *)((int)puVar2 + -4) = extraout_D1w + 0x14;
      __m68k_trap(0xa893);
      *(undefined4 *)((int)puVar2 + -8) = 0x10180;
      (*pcRam0100175a)();
      *(undefined2 *)((int)puVar2 + -6) = 200;
      *(undefined4 *)((int)puVar2 + -10) = 0x10192;
      (*pcRam010016e2)();
      *(short *)((int)puVar2 + -8) = extraout_D1w_00 + 0x14;
      __m68k_trap(0xa893);
      *(undefined4 *)((int)puVar2 + -0xc) = 0x101aa;
      (*pcRam0100167a)();
      iStack_1e = iStack_4e + iStack_1e;
      *(undefined4 *)((int)puVar2 + -0xc) = 0x101bc;
      (*pcRam0100175a)();
      *(undefined2 *)((int)puVar2 + -10) = 0x15e;
      *(undefined4 *)((int)puVar2 + -0xe) = 0x101ce;
      (*pcRam010016e2)();
      *(short *)((int)puVar2 + -0xc) = extraout_D1w_01 + 0x14;
      __m68k_trap(0xa893);
      *(undefined4 *)((int)puVar2 + -0x10) = 0x101f4;
      (*pcRam0100167a)();
      *(undefined4 *)((int)puVar2 + -0x10) = 0x101fe;
      (*pcRam0100175a)();
      *(undefined4 *)((int)puVar2 + -0x10) = 0x10208;
      (*pcRam0100175a)();
      *(undefined4 *)((int)puVar2 + -0x10) = 0x10226;
      (*pcRam0100167a)();
      *(undefined4 *)((int)puVar2 + -0x10) = 0x10230;
      (*pcRam0100175a)();
      *(undefined1 **)((int)puVar2 + -0x10) = &LAB_0001023a;
      (*pcRam0100175a)();
      puVar2 = (undefined2 *)((int)puVar2 + -0xc);
    }
  }
  *(undefined2 *)((int)puVar2 + -2) = 10;
  *(undefined2 *)((int)puVar2 + -4) = 200;
  __m68k_trap(0xa893);
  *(undefined4 *)((int)puVar2 + -8) = 0x10252;
  (*pcRam0100175a)();
  *(undefined4 *)((int)puVar2 + -8) = 0x10260;
  (*pcRam0100167a)();
  *(undefined4 *)((int)puVar2 + -8) = 0x1026a;
  (*pcRam0100175a)();
  *(undefined2 *)((int)puVar2 + -6) = 300;
  *(undefined2 *)((int)puVar2 + -8) = 200;
  __m68k_trap(0xa893);
  *(undefined4 *)((int)puVar2 + -0xc) = 0x1027e;
  (*pcRam0100175a)();
  *(undefined4 *)((int)puVar2 + -0xc) = 0x1028c;
  (*pcRam0100167a)();
  *(undefined4 *)((int)puVar2 + -0xc) = 0x10296;
  (*pcRam0100175a)();
  *(undefined4 *)((int)puVar2 + -0xc) = 0;
  *(undefined1 **)((int)puVar2 + -0x10) = auStack_12;
  __m68k_trap(0xa991);
  *(undefined4 *)((int)puVar2 + -0x14) = uStack_10;
  __m68k_trap(0xa983);
  *(undefined4 *)((int)puVar2 + -0x18) = 0x102ae;
  (*pcRam010017ba)();
  return;
}



/* ---- CODE11.bin:000102b4 draw_log_frame ---- */

// WARNING: Unknown calling convention

void draw_log_frame(void)

{
  undefined1 auStack_14 [12];
  
  __m68k_trap(0xa89c);
  __m68k_trap(0xa89d);
  __m68k_trap(0xa8a7);
  __m68k_trap(0xa8a3);
  __m68k_trap(0xa893);
  (*pcRam0100175a)(0xc,10,auStack_14,0xd7,0x200,0,0,auStack_14,0x1000128,8);
  __m68k_trap(0xa893);
  (*pcRam0100175a)(0xc,200);
  __m68k_trap(0xa893);
  (*pcRam0100175a)(0xc,0x15e);
  __m68k_trap(0xa893);
  __m68k_trap(0xa891);
  __m68k_trap(0xa893);
  __m68k_trap(0xa891);
  __m68k_trap(0xa893);
  __m68k_trap(0xa891);
  __m68k_trap(0xa893);
  __m68k_trap(0xa891);
  __m68k_trap(0xa89d);
  __m68k_trap(0xa89c);
  return;
}



/* ---- CODE11.bin:00010378 show_growlers_flag ---- */

// WARNING: Unknown calling convention

void show_growlers_flag(void)

{
  undefined4 extraout_A0;
  undefined4 extraout_A0_00;
  undefined4 extraout_A0_01;
  undefined4 extraout_A0_02;
  
  __m68k_trap(0xa97c);
  (*pcRam0100167a)(0,0x1522,0);
  (*pcRam0100167a)();
  (*pcRam0100167a)();
  if (a5_globals_model.mission_progress.mine_done +
      a5_globals_model.mission_progress.rescue_done + a5_globals_model.mission_progress.destroy_done
      < 1) {
    (*pcRam0100178a)();
  }
  else {
    (*pcRam0100178a)();
    (*pcRam0100167a)();
    (*pcRam01001662)();
    if (a5_globals_model.mission_progress.mine_done +
        a5_globals_model.mission_progress.rescue_done +
        a5_globals_model.mission_progress.destroy_done < 2) {
      (*pcRam0100178a)();
    }
    else {
      (*pcRam0100178a)();
    }
    (*pcRam01001662)();
  }
  (*pcRam010016a2)();
  (*pcRam010016a2)(extraout_A0);
  (*pcRam010016a2)(extraout_A0_00);
  (*pcRam010016a2)(extraout_A0_01);
  __m68k_trap(0xa98b);
  (*pcRam01001632)(extraout_A0_02);
  (*pcRam01001632)();
  (*pcRam01001632)();
  (*pcRam01001632)();
  __m68k_trap(0xa991);
  __m68k_trap(0xa98b);
  __m68k_trap(0xa983);
  return;
}


