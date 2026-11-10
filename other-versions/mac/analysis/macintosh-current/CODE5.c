/*
 * Fresh Ghidra MCP export for CODE5.bin.
 * Evidence only: this is not yet reconstructed source code.
 * Language assertion: 68000:BE:32:Macintosh.
 */

/* ---- CODE5.bin:00010000 sub_settings_dialog ---- */

// WARNING: Unknown calling convention

bool sub_settings_dialog(void)

{
  int *piVar1;
  int aiStack_38 [4];
  undefined2 uStack_28;
  undefined4 uStack_26;
  int iStack_22;
  byte abStack_1e [12];
  short sStack_12;
  undefined4 uStack_10;
  
  for (iStack_22 = 0; iStack_22 < 0xb; iStack_22 = iStack_22 + 1) {
                    // A5 global: sub_settings_acceleration
    abStack_1e[iStack_22] = a5_globals_model.chart_quadrant_available[iStack_22 + 0x15];
  }
  uStack_26 = 0;
  uStack_28 = 0x13f6;
  piVar1 = aiStack_38 + 3;
  aiStack_38[3] = 0;
  __m68k_trap(0xa97c);
  uStack_10 = 0xffffffff;
  for (iStack_22 = 0; iStack_22 < 0xb; iStack_22 = iStack_22 + 1) {
    (*pcRam0100198a)();
  }
  do {
    *(undefined4 *)((int)piVar1 + -4) = 0;
    *(short **)((int)piVar1 + -8) = &sStack_12;
    __m68k_trap(0xa991);
    if (sStack_12 / 3 == 0) {
      if (sStack_12 % 3 == 1) {
        for (iStack_22 = 0; iStack_22 < 0xb; iStack_22 = iStack_22 + 1) {
          a5_globals_model.chart_quadrant_available[iStack_22 + 0x15] = abStack_1e[iStack_22];
        }
        *(undefined4 *)((int)piVar1 + -0xc) = uStack_10;
        __m68k_trap(0xa983);
        return true;
      }
      if (sStack_12 % 3 == 2) {
        *(undefined4 *)((int)piVar1 + -0xc) = uStack_10;
        __m68k_trap(0xa983);
        return false;
      }
    }
    else {
      *(undefined4 *)((int)piVar1 + -0xc) = 0x10154;
      (*pcRam0100198a)();
      *(undefined4 *)((int)piVar1 + -0xc) = 0x10172;
      (*pcRam0100198a)();
      *(undefined4 *)((int)piVar1 + -0xc) = 0x10190;
      (*pcRam0100198a)();
      *(undefined4 *)((int)piVar1 + -0xc) = 0x101a4;
      (*pcRam0100198a)();
      abStack_1e[(short)(sStack_12 / 3 + -1)] = (char)((int)sStack_12 % 3) + 1;
    }
    piVar1 = (int *)((int)piVar1 + -8);
  } while( true );
}



/* ---- CODE5.bin:000101e0 ship_settings_dialog ---- */

// WARNING: Unknown calling convention

bool ship_settings_dialog(GameState *game)

{
  int extraout_D1;
  char *extraout_A0;
  int extraout_A1;
  int *piVar1;
  int aiStack_5a [4];
  undefined2 uStack_4a;
  undefined2 uStack_48;
  undefined2 uStack_46;
  undefined2 uStack_44;
  undefined4 uStack_42;
  undefined4 uStack_3e;
  undefined4 uStack_3a;
  undefined2 uStack_36;
  undefined4 uStack_34;
  int iStack_30;
  int iStack_2c;
  ShipSettings SStack_28;
  short sStack_16;
  void *pvStack_14;
  GameState *pGStack_10;
  
  iStack_30 = 0;
                    // A5 global: ship_settings
  __m68k_trap(0xa02e);
  uStack_34 = 0;
  uStack_36 = 0x145a;
  uStack_3a = 0;
  __m68k_trap(0xa97c);
  pvStack_14 = (void *)0xffffffff;
  uStack_3e = 0xffffffff;
  __m68k_trap(0xa873);
  uStack_42 = 0x1000128;
  __m68k_trap(0xa89d);
  uStack_44 = 10;
  uStack_46 = 0x56;
  __m68k_trap(0xa893);
  uStack_48 = 0x1a4;
  uStack_4a = 0x56;
  __m68k_trap(0xa891);
  aiStack_5a[3] = 0x1000120;
  __m68k_trap(0xa89d);
  pGStack_10 = game;
  (*pcRam0100198a)();
  (*pcRam0100198a)();
  update_ship_settings_controls(pvStack_14,3,&SStack_28);
  piVar1 = aiStack_5a + 3;
  while( true ) {
    *(undefined4 *)((int)piVar1 + -4) = 0;
    *(short **)((int)piVar1 + -8) = &sStack_16;
    __m68k_trap(0xa991);
    if (sStack_16 == 1) {
      __m68k_trap(0xa02e);
      for (iStack_2c = 1; iStack_2c <= (short)(char)(pGStack_10->sub).mission.ship_count;
          iStack_2c = iStack_2c + 1) {
        *(undefined4 *)((int)piVar1 + -0xc) = 0x102e2;
        (*pcRam010016e2)();
        *(undefined4 *)((int)piVar1 + -0xc) = 0x1030a;
        (*pcRam010016e2)();
        *(int *)(extraout_D1 + extraout_A1 + 0x6b6) = (int)(short)*extraout_A0;
      }
      *(void **)((int)piVar1 + -0xc) = pvStack_14;
      __m68k_trap(0xa983);
      return true;
    }
    if (sStack_16 == 2) break;
    if ((((sStack_16 == 3) || (sStack_16 == 4)) || (sStack_16 == 5)) ||
       ((sStack_16 == 6 || (sStack_16 == 7)))) {
      iStack_30 = (int)(short)(sStack_16 + -3);
      *(undefined4 *)((int)piVar1 + -0xc) = 0x10358;
      update_ship_settings_controls(pvStack_14,sStack_16,&SStack_28);
    }
    else if (((sStack_16 == 8) || (sStack_16 == 9)) || (sStack_16 == 10)) {
      *(undefined4 *)((int)piVar1 + -0xc) = 0x1036c;
      (*pcRam0100198a)();
      *(undefined4 *)((int)piVar1 + -0xc) = 0x1037c;
      (*pcRam0100198a)();
      *(undefined4 *)((int)piVar1 + -0xc) = 0x1038c;
      (*pcRam0100198a)();
      *(undefined4 *)((int)piVar1 + -0xc) = 0x103a0;
      (*pcRam0100198a)();
      SStack_28.cruise_speed = ((char)sStack_16 + -7) * '\b';
    }
    else if (((sStack_16 == 0xb) || (sStack_16 == 0xc)) || (sStack_16 == 0xd)) {
      *(undefined4 *)((int)piVar1 + -0xc) = 0x103c0;
      (*pcRam0100198a)();
      *(undefined4 *)((int)piVar1 + -0xc) = 0x103d0;
      (*pcRam0100198a)();
      *(undefined4 *)((int)piVar1 + -0xc) = 0x103e0;
      (*pcRam0100198a)();
      *(undefined4 *)((int)piVar1 + -0xc) = 0x103f4;
      (*pcRam0100198a)();
      SStack_28.turn_rate = (char)sStack_16 + -10;
    }
    else if (((sStack_16 == 0xe) || (sStack_16 == 0xf)) ||
            (((sStack_16 == 0x10 || ((sStack_16 == 0x11 || (sStack_16 == 0x12)))) ||
             (sStack_16 == 0x13)))) {
      *(undefined4 *)((int)piVar1 + -0xc) = 0x10414;
      (*pcRam0100198a)();
      *(undefined4 *)((int)piVar1 + -0xc) = 0x10424;
      (*pcRam0100198a)();
      *(undefined4 *)((int)piVar1 + -0xc) = 0x10434;
      (*pcRam0100198a)();
      *(undefined4 *)((int)piVar1 + -0xc) = 0x10444;
      (*pcRam0100198a)();
      *(undefined4 *)((int)piVar1 + -0xc) = 0x10454;
      (*pcRam0100198a)();
      *(undefined4 *)((int)piVar1 + -0xc) = 0x10464;
      (*pcRam0100198a)();
      *(undefined4 *)((int)piVar1 + -0xc) = 0x10478;
      (*pcRam0100198a)();
      SStack_28.battle_speed[iStack_30] = ((char)sStack_16 + -0xb) * '\x05';
    }
    else if (sStack_16 == 0x14) {
      if (SStack_28.aggressive[iStack_30] == 0) {
        SStack_28.aggressive[iStack_30] = 0xff;
        *(undefined1 **)((int)piVar1 + -0xc) = &LAB_000104de;
        (*pcRam0100198a)();
      }
      else {
        SStack_28.aggressive[iStack_30] = 0;
        *(undefined4 *)((int)piVar1 + -0xc) = 0x104ba;
        (*pcRam0100198a)();
      }
    }
    else if (((sStack_16 == 0x15) || (sStack_16 == 0x16)) || (sStack_16 == 0x17)) {
      *(undefined4 *)((int)piVar1 + -0xc) = 0x104f2;
      (*pcRam0100198a)();
      *(undefined4 *)((int)piVar1 + -0xc) = 0x10502;
      (*pcRam0100198a)();
      *(undefined4 *)((int)piVar1 + -0xc) = 0x10512;
      (*pcRam0100198a)();
      *(undefined4 *)((int)piVar1 + -0xc) = 0x10526;
      (*pcRam0100198a)();
      SStack_28.hull_hardness[iStack_30] = (char)sStack_16 - 0x14;
    }
    piVar1 = (int *)((int)piVar1 + -8);
  }
  *(void **)((int)piVar1 + -0xc) = pvStack_14;
  __m68k_trap(0xa983);
  return false;
}



/* ---- CODE5.bin:00010602 update_ship_settings_controls ---- */

// WARNING: Unknown calling convention

void update_ship_settings_controls(void *dialog,short selected_ship,ShipSettings *settings)

{
  short sVar1;
  
  for (sVar1 = 3; sVar1 < 8; sVar1 = sVar1 + 1) {
    (*pcRam0100198a)();
  }
  for (sVar1 = 0xe; sVar1 < 0x18; sVar1 = sVar1 + 1) {
    (*pcRam0100198a)();
  }
  (*pcRam0100198a)(sVar1,dialog);
  (*pcRam0100198a)();
  if (settings->aggressive[(short)(selected_ship + -3)] == 0) {
    (*pcRam0100198a)();
  }
  else {
    (*pcRam0100198a)();
  }
  (*pcRam0100198a)();
  return;
}


