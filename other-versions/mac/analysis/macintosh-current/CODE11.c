/*
 * Fresh Ghidra MCP export for CODE11.bin.
 * Evidence only: this is not yet reconstructed source code.
 * Language assertion: 68000:BE:32:Macintosh.
 */

/* ---- CODE11.bin:00010000 show_captains_log ---- */

// WARNING: Globals starting with '_' overlap smaller symbols at the same address
// WARNING: Unknown calling convention

void show_captains_log(uchar *captains_log)

{
  short sVar1;
  ushort uVar2;
  bool bVar3;
  long lVar4;
  undefined2 *puVar5;
  undefined2 uStack_74;
  undefined2 uStack_72;
  undefined4 uStack_70;
  undefined4 uStack_6c;
  undefined2 uStack_68;
  undefined4 uStack_66;
  char acStack_62 [20];
  int iStack_4e;
  char acStack_48 [32];
  short sStack_28;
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
  fs_open(s_Ship_List_00010535,0,&sStack_28);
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
  puVar5 = &uStack_74;
  for (iStack_16 = 0; iStack_16 < 0x59; iStack_16 = iStack_16 + 1) {
    if (0 < a5_globals_model.ship_name_usage[iStack_16]) {
      iStack_26 = iStack_26 + 1;
    }
  }
  for (iStack_16 = 0; iStack_16 < 0x59; iStack_16 = iStack_16 + 1) {
    if ((iStack_1a == 10) && (iStack_22 < iStack_26 + 1)) {
      bVar3 = true;
    }
    else {
      bVar3 = false;
    }
    if (bVar3) {
      *(undefined4 *)((int)puVar5 + -4) = 0;
      *(undefined1 **)((int)puVar5 + -8) = auStack_12;
      __m68k_trap(0xa991);
      iStack_1a = 0;
      *(undefined1 **)((int)puVar5 + -0xc) = &LAB_000100f4;
      draw_log_frame();
      puVar5 = (undefined2 *)((int)puVar5 + -8);
    }
    if (0 < a5_globals_model.ship_name_usage[iStack_16]) {
      iStack_1a = iStack_1a + 1;
      iStack_22 = iStack_22 + 1;
      *(undefined4 *)((int)puVar5 + -4) = 0x1012a;
      lVar4 = LMULS(iStack_16,0x26);
      *(long *)((int)puVar5 + -4) = lVar4;
      lVar4 = *(long *)((int)puVar5 + -4);
      *(undefined4 *)((int)puVar5 + -4) = 0x10144;
      set_file_position(sStack_28,1,lVar4);
      *(undefined4 *)((int)puVar5 + -4) = 0x1015a;
      fs_read(sStack_28,0x26,&iStack_4e);
      *(undefined2 *)((int)puVar5 + -2) = 10;
      *(undefined4 *)((int)puVar5 + -6) = 0x1016c;
      lVar4 = LMULS(0xe,iStack_1a);
      *(short *)((int)puVar5 + -4) = (short)lVar4 + 0x14;
      __m68k_trap(0xa893);
      *(undefined4 *)((int)puVar5 + -8) = 0x10180;
      draw_string(acStack_48);
      *(undefined2 *)((int)puVar5 + -6) = 200;
      *(undefined4 *)((int)puVar5 + -10) = 0x10192;
      lVar4 = LMULS(0xe,iStack_1a);
      *(short *)((int)puVar5 + -8) = (short)lVar4 + 0x14;
      __m68k_trap(0xa893);
      *(undefined4 *)((int)puVar5 + -0xc) = 0x101aa;
      integer_to_string(iStack_4e,acStack_62);
      iStack_1e = iStack_4e + iStack_1e;
      *(undefined4 *)((int)puVar5 + -0xc) = 0x101bc;
      draw_string(acStack_62);
      *(undefined2 *)((int)puVar5 + -10) = 0x15e;
      *(undefined4 *)((int)puVar5 + -0xe) = 0x101ce;
      lVar4 = LMULS(0xe,iStack_1a);
      *(short *)((int)puVar5 + -0xc) = (short)lVar4 + 0x14;
      __m68k_trap(0xa893);
      sVar1 = a5_globals_model.ship_name_usage[iStack_16];
      *(undefined4 *)((int)puVar5 + -0x10) = 0x101f4;
      integer_to_string((int)(sVar1 >> 8),acStack_62);
      *(undefined4 *)((int)puVar5 + -0x10) = 0x101fe;
      draw_string(acStack_62);
      *(undefined4 *)((int)puVar5 + -0x10) = 0x10208;
      draw_string(s___00010533);
      uVar2 = a5_globals_model.ship_name_usage[iStack_16];
      *(undefined4 *)((int)puVar5 + -0x10) = 0x10226;
      integer_to_string((int)(short)(uVar2 & 0xff),acStack_62);
      *(undefined4 *)((int)puVar5 + -0x10) = 0x10230;
      draw_string(acStack_62);
      *(undefined1 **)((int)puVar5 + -0x10) = &LAB_0001023a;
      draw_string(s__1943_00010513);
      puVar5 = (undefined2 *)((int)puVar5 + -0xc);
    }
  }
  *(undefined2 *)((int)puVar5 + -2) = 10;
  *(undefined2 *)((int)puVar5 + -4) = 200;
  __m68k_trap(0xa893);
  *(undefined4 *)((int)puVar5 + -8) = 0x10252;
  draw_string(s_Total_tonnage_sunk_0001053f);
  *(undefined4 *)((int)puVar5 + -8) = 0x10260;
  integer_to_string(iStack_1e,acStack_62);
  *(undefined4 *)((int)puVar5 + -8) = 0x1026a;
  draw_string(acStack_62);
  *(undefined2 *)((int)puVar5 + -6) = 300;
  *(undefined2 *)((int)puVar5 + -8) = 200;
  __m68k_trap(0xa893);
  *(undefined4 *)((int)puVar5 + -0xc) = 0x1027e;
  draw_string(s_Total_Ships_00010519);
  *(undefined4 *)((int)puVar5 + -0xc) = 0x1028c;
  integer_to_string(iStack_22,acStack_62);
  *(undefined4 *)((int)puVar5 + -0xc) = 0x10296;
  draw_string(acStack_62);
  *(undefined4 *)((int)puVar5 + -0xc) = 0;
  *(undefined1 **)((int)puVar5 + -0x10) = auStack_12;
  __m68k_trap(0xa991);
  *(undefined4 *)((int)puVar5 + -0x14) = uStack_10;
  __m68k_trap(0xa983);
  *(undefined4 *)((int)puVar5 + -0x18) = 0x102ae;
  fs_close(sStack_28);
  return;
}



/* ---- CODE11.bin:000102b4 draw_log_frame ---- */

// WARNING: Globals starting with '_' overlap smaller symbols at the same address
// WARNING: Unknown calling convention

void draw_log_frame(void)

{
  __m68k_trap(0xa89c);
  __m68k_trap(0xa89d);
  __m68k_trap(0xa8a7);
  __m68k_trap(0xa8a3);
  __m68k_trap(0xa893);
  draw_string(s_Ship_Name_000104fe);
  __m68k_trap(0xa893);
  draw_string(s_Tonnage_00010556);
  __m68k_trap(0xa893);
  draw_string(s_Date_Sunk_000104e0);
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

// WARNING: Globals starting with '_' overlap smaller symbols at the same address
// WARNING: Unknown calling convention

void show_growlers_flag(void)

{
  char acStack_62e [256];
  char acStack_52e [256];
  char acStack_42e [256];
  char acStack_32e [256];
  char acStack_22e [256];
  char acStack_12e [282];
  undefined4 uStack_14;
  
  __m68k_trap(0xa97c);
  uStack_14 = 0xffffffff;
  integer_to_string(a5_globals_model.mission_progress.destroy_done,acStack_22e);
  integer_to_string(a5_globals_model.mission_progress.rescue_done,acStack_32e);
  integer_to_string(a5_globals_model.mission_progress.mine_done,acStack_42e);
  if (a5_globals_model.mission_progress.mine_done +
      a5_globals_model.mission_progress.rescue_done + a5_globals_model.mission_progress.destroy_done
      < 1) {
    strcpy(acStack_52e,s_No_missions_have_been_completed__0001055e);
  }
  else {
    strcpy(acStack_52e,s_You_have_completed_000104ea);
    integer_to_string(a5_globals_model.mission_progress.mine_done +
                      a5_globals_model.mission_progress.rescue_done +
                      a5_globals_model.mission_progress.destroy_done,acStack_12e);
    strcat(acStack_52e,acStack_12e);
    if (a5_globals_model.mission_progress.mine_done +
        a5_globals_model.mission_progress.rescue_done +
        a5_globals_model.mission_progress.destroy_done < 2) {
      strcpy(acStack_62e,s_mission__00010529);
    }
    else {
      strcpy(acStack_62e,s_missions__00010508);
    }
    strcat(acStack_52e,acStack_62e);
  }
  CtoPStr(acStack_22e);
  CtoPStr(acStack_32e);
  CtoPStr(acStack_42e);
  CtoPStr(acStack_52e);
  __m68k_trap(0xa98b);
  PtoCStr(acStack_22e);
  PtoCStr(acStack_32e);
  PtoCStr(acStack_42e);
  PtoCStr(acStack_52e);
  __m68k_trap(0xa991);
  __m68k_trap(0xa98b);
  __m68k_trap(0xa983);
  return;
}


