/*
 * Fresh Ghidra MCP export for CODE5.bin.
 * Evidence only: this is not yet reconstructed source code.
 * Language assertion: 68000:BE:32:Macintosh.
 */

/* ---- CODE5.bin:00010000 sub_settings_dialog ---- */

// WARNING: Globals starting with '_' overlap smaller symbols at the same address
// WARNING: Unknown calling convention

bool sub_settings_dialog(void)

{
  int *piVar1;
  int aiStack_38 [4];
  undefined2 uStack_28;
  undefined4 uStack_26;
  int index;
  char settings_bytes [12];
  short item;
  GrafPort *dialog;
  
  for (index = 0; index < 0xb; index = index + 1) {
                    // A5 global: sub_settings_acceleration
    settings_bytes[index] = a5_globals_model.chart_quadrant_available[index + 0x15];
  }
  uStack_26 = 0;
  uStack_28 = 0x13f6;
  piVar1 = aiStack_38 + 3;
  aiStack_38[3] = 0;
  __m68k_trap(0xa97c);
  dialog = (GrafPort *)0xffffffff;
  for (index = 0; index < 0xb; index = index + 1) {
    set_dialog_control_value
              (dialog,(short)(char)a5_globals_model.chart_quadrant_available[index + 0x15] +
                      (short)index * 3 + 2,0xff);
  }
  do {
    *(undefined4 *)((int)piVar1 + -4) = 0;
    *(short **)((int)piVar1 + -8) = &item;
    __m68k_trap(0xa991);
    if (item / 3 == 0) {
      if (item % 3 == 1) {
        for (index = 0; index < 0xb; index = index + 1) {
          a5_globals_model.chart_quadrant_available[index + 0x15] = settings_bytes[index];
        }
        *(GrafPort **)((int)piVar1 + -0xc) = dialog;
        __m68k_trap(0xa983);
        return true;
      }
      if (item % 3 == 2) {
        *(GrafPort **)((int)piVar1 + -0xc) = dialog;
        __m68k_trap(0xa983);
        return false;
      }
    }
    else {
      *(undefined4 *)((int)piVar1 + -0xc) = 0x10154;
      set_dialog_control_value(dialog,(item / 3) * 3,0);
      *(undefined4 *)((int)piVar1 + -0xc) = 0x10172;
      set_dialog_control_value(dialog,(item / 3) * 3 + 1,0);
      *(undefined4 *)((int)piVar1 + -0xc) = 0x10190;
      set_dialog_control_value(dialog,(item / 3) * 3 + 2,0);
      *(undefined4 *)((int)piVar1 + -0xc) = 0x101a4;
      set_dialog_control_value(dialog,item,0xff);
      settings_bytes[(short)(item / 3 + -1)] = (char)((int)item % 3) + '\x01';
    }
    piVar1 = (int *)((int)piVar1 + -8);
  } while( true );
}



/* ---- CODE5.bin:000101e0 ship_settings_dialog ---- */

// WARNING: Globals starting with '_' overlap smaller symbols at the same address
// WARNING: Unknown calling convention

bool ship_settings_dialog(GameState *game)

{
  long lVar1;
  char *extraout_A0;
  int extraout_A1;
  int *piVar2;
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
  GrafPort *pGStack_14;
  GameState *pGStack_10;
  
  iStack_30 = 0;
                    // A5 global: ship_settings
  __m68k_trap(0xa02e);
  uStack_34 = 0;
  uStack_36 = 0x145a;
  uStack_3a = 0;
  __m68k_trap(0xa97c);
  pGStack_14 = (GrafPort *)0xffffffff;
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
  set_dialog_control_value
            ((GrafPort *)0xffffffff,(short)(char)((SStack_28.cruise_speed >> 3) + '\a'),0xff);
  set_dialog_control_value(pGStack_14,(short)(char)(SStack_28.turn_rate + 10),0xff);
  update_ship_settings_controls(pGStack_14,3,&SStack_28);
  piVar2 = aiStack_5a + 3;
  while( true ) {
    *(undefined4 *)((int)piVar2 + -4) = 0;
    *(short **)((int)piVar2 + -8) = &sStack_16;
    __m68k_trap(0xa991);
    if (sStack_16 == 1) {
      __m68k_trap(0xa02e);
      for (iStack_2c = 1; iStack_2c <= (short)(char)(pGStack_10->sub).mission.ship_count;
          iStack_2c = iStack_2c + 1) {
        *(undefined4 *)((int)piVar2 + -0xc) = 0x102e2;
        LMULS(iStack_2c,0xf2);
        *(undefined4 *)((int)piVar2 + -0xc) = 0x1030a;
        lVar1 = LMULS(iStack_2c,0xf2);
        *(int *)(lVar1 + extraout_A1 + 0x6b6) = (int)(short)*extraout_A0;
      }
      *(GrafPort **)((int)piVar2 + -0xc) = pGStack_14;
      __m68k_trap(0xa983);
      return true;
    }
    if (sStack_16 == 2) break;
    if ((((sStack_16 == 3) || (sStack_16 == 4)) || (sStack_16 == 5)) ||
       ((sStack_16 == 6 || (sStack_16 == 7)))) {
      iStack_30 = (int)(short)(sStack_16 + -3);
      *(undefined4 *)((int)piVar2 + -0xc) = 0x10358;
      update_ship_settings_controls(pGStack_14,sStack_16,&SStack_28);
    }
    else if (((sStack_16 == 8) || (sStack_16 == 9)) || (sStack_16 == 10)) {
      *(undefined4 *)((int)piVar2 + -0xc) = 0x1036c;
      set_dialog_control_value(pGStack_14,8,0);
      *(undefined4 *)((int)piVar2 + -0xc) = 0x1037c;
      set_dialog_control_value(pGStack_14,9,0);
      *(undefined4 *)((int)piVar2 + -0xc) = 0x1038c;
      set_dialog_control_value(pGStack_14,10,0);
      *(undefined4 *)((int)piVar2 + -0xc) = 0x103a0;
      set_dialog_control_value(pGStack_14,sStack_16,0xff);
      SStack_28.cruise_speed = ((char)sStack_16 + -7) * '\b';
    }
    else if (((sStack_16 == 0xb) || (sStack_16 == 0xc)) || (sStack_16 == 0xd)) {
      *(undefined4 *)((int)piVar2 + -0xc) = 0x103c0;
      set_dialog_control_value(pGStack_14,0xb,0);
      *(undefined4 *)((int)piVar2 + -0xc) = 0x103d0;
      set_dialog_control_value(pGStack_14,0xc,0);
      *(undefined4 *)((int)piVar2 + -0xc) = 0x103e0;
      set_dialog_control_value(pGStack_14,0xd,0);
      *(undefined4 *)((int)piVar2 + -0xc) = 0x103f4;
      set_dialog_control_value(pGStack_14,sStack_16,0xff);
      SStack_28.turn_rate = (char)sStack_16 + -10;
    }
    else if (((sStack_16 == 0xe) || (sStack_16 == 0xf)) ||
            (((sStack_16 == 0x10 || ((sStack_16 == 0x11 || (sStack_16 == 0x12)))) ||
             (sStack_16 == 0x13)))) {
      *(undefined4 *)((int)piVar2 + -0xc) = 0x10414;
      set_dialog_control_value(pGStack_14,0xe,0);
      *(undefined4 *)((int)piVar2 + -0xc) = 0x10424;
      set_dialog_control_value(pGStack_14,0xf,0);
      *(undefined4 *)((int)piVar2 + -0xc) = 0x10434;
      set_dialog_control_value(pGStack_14,0x10,0);
      *(undefined4 *)((int)piVar2 + -0xc) = 0x10444;
      set_dialog_control_value(pGStack_14,0x11,0);
      *(undefined4 *)((int)piVar2 + -0xc) = 0x10454;
      set_dialog_control_value(pGStack_14,0x12,0);
      *(undefined4 *)((int)piVar2 + -0xc) = 0x10464;
      set_dialog_control_value(pGStack_14,0x13,0);
      *(undefined4 *)((int)piVar2 + -0xc) = 0x10478;
      set_dialog_control_value(pGStack_14,sStack_16,0xff);
      SStack_28.battle_speed[iStack_30] = ((char)sStack_16 + -0xb) * '\x05';
    }
    else if (sStack_16 == 0x14) {
      if (SStack_28.aggressive[iStack_30] == 0) {
        SStack_28.aggressive[iStack_30] = 0xff;
        *(undefined1 **)((int)piVar2 + -0xc) = &LAB_000104de;
        set_dialog_control_value(pGStack_14,0x14,0xff);
      }
      else {
        SStack_28.aggressive[iStack_30] = 0;
        *(undefined4 *)((int)piVar2 + -0xc) = 0x104ba;
        set_dialog_control_value(pGStack_14,0x14,0);
      }
    }
    else if (((sStack_16 == 0x15) || (sStack_16 == 0x16)) || (sStack_16 == 0x17)) {
      *(undefined4 *)((int)piVar2 + -0xc) = 0x104f2;
      set_dialog_control_value(pGStack_14,0x15,0);
      *(undefined4 *)((int)piVar2 + -0xc) = 0x10502;
      set_dialog_control_value(pGStack_14,0x16,0);
      *(undefined4 *)((int)piVar2 + -0xc) = 0x10512;
      set_dialog_control_value(pGStack_14,0x17,0);
      *(undefined4 *)((int)piVar2 + -0xc) = 0x10526;
      set_dialog_control_value(pGStack_14,sStack_16,0xff);
      SStack_28.hull_hardness[iStack_30] = (char)sStack_16 - 0x14;
    }
    piVar2 = (int *)((int)piVar2 + -8);
  }
  *(GrafPort **)((int)piVar2 + -0xc) = pGStack_14;
  __m68k_trap(0xa983);
  return false;
}



/* ---- CODE5.bin:00010602 update_ship_settings_controls ---- */

// WARNING: Globals starting with '_' overlap smaller symbols at the same address
// WARNING: Unknown calling convention

void update_ship_settings_controls(GrafPort *dialog,short selected_ship,ShipSettings *settings)

{
  short sStack_1a;
  
  for (sStack_1a = 3; sStack_1a < 8; sStack_1a = sStack_1a + 1) {
    set_dialog_control_value(dialog,sStack_1a,0);
  }
  for (sStack_1a = 0xe; sStack_1a < 0x18; sStack_1a = sStack_1a + 1) {
    set_dialog_control_value(dialog,sStack_1a,0);
  }
  set_dialog_control_value(dialog,selected_ship,0xff);
  set_dialog_control_value
            (dialog,(short)(char)settings->battle_speed[(short)(selected_ship + -3)] / 5 + 0xb,0xff)
  ;
  if (settings->aggressive[(short)(selected_ship + -3)] == 0) {
    set_dialog_control_value(dialog,0x14,0);
  }
  else {
    set_dialog_control_value(dialog,0x14,0xff);
  }
  set_dialog_control_value
            (dialog,(short)(char)(settings->hull_hardness[(short)(selected_ship + -3)] + 0x14),0xff)
  ;
  return;
}


