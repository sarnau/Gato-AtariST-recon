/*
 * Fresh Ghidra MCP export for CODE14.bin.
 * Evidence only: this is not yet reconstructed source code.
 * Language assertion: 68000:BE:32:Macintosh.
 */

/* ---- CODE14.bin:00010000 show_sub_lost ---- */

// WARNING: Unknown calling convention

void show_sub_lost(GameState *game)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  int *piVar4;
  int *piVar5;
  undefined1 *puVar6;
  undefined1 *puVar7;
  undefined2 *puVar8;
  undefined1 *puVar9;
  undefined2 *puVar10;
  undefined1 *puVar11;
  undefined4 uStack_2c;
  long lStack_28;
  long lStack_24;
  long local_20;
  undefined4 uStack_1c;
  undefined1 auStack_18 [8];
  GameState *local_10;
  
  puVar3 = &uStack_1c;
                    // A5 global: map_mode
  local_10 = game;
  if (a5_globals_model.map_mode == true) {
                    // A5 global: map_mode
    a5_globals_model.map_mode = false;
                    // A5 global: periscope_mode
    a5_globals_model.periscope_mode = true;
                    // A5 global: periscope_port
    local_20 = a5_globals_model.periscope_port;
    __m68k_trap(0xa91f);
    lStack_24 = a5_globals_model.mini_chart_port;
    __m68k_trap(0xa91f);
    lStack_28 = a5_globals_model.damage_port;
    __m68k_trap(0xa91f);
    uStack_2c = 0x1003c;
    (*pcRam010019f2)();
    uStack_2c = 0x10048;
    (*pcRam010019f2)();
    uStack_2c = 0x10054;
    (*pcRam010019f2)();
    puVar3 = &uStack_2c;
    uStack_2c = 0x10019f2;
    __m68k_trap(0xa9f1);
  }
                    // A5 global: periscope_mode
  if (a5_globals_model.periscope_mode == false) {
                    // A5 global: map_mode
    a5_globals_model.map_mode = false;
                    // A5 global: periscope_mode
    a5_globals_model.periscope_mode = true;
                    // A5 global: periscope_port
    *(long *)((int)puVar3 + -4) = a5_globals_model.periscope_port;
    __m68k_trap(0xa91f);
    *(undefined4 *)((int)puVar3 + -8) = 0x1007e;
    (*pcRam010019f2)();
    puVar2 = (undefined4 *)((int)puVar3 + -8);
    puVar3 = (undefined4 *)((int)puVar3 + -8);
    *puVar2 = 0x10019f2;
    __m68k_trap(0xa9f1);
  }
  *(undefined4 *)((int)puVar3 + -4) = 0x10094;
  (*pcRam010016ca)();
                    // A5 global: periscope_port
  *(long *)((int)puVar3 + -4) = a5_globals_model.periscope_port;
  __m68k_trap(0xa873);
  *(undefined1 **)((int)puVar3 + -8) = auStack_18;
  *(undefined2 *)((int)puVar3 + -10) = 1;
  *(undefined2 *)((int)puVar3 + -0xc) = 1;
  *(undefined2 *)((int)puVar3 + -0xe) = 0x1fe;
  *(undefined2 *)((int)puVar3 + -0x10) = 0x6d;
  __m68k_trap(0xa8a7);
  *(undefined4 *)((int)puVar3 + -0x14) = 0;
  *(undefined2 *)((int)puVar3 + -0x16) = 0x458;
  __m68k_trap(0xa9bc);
  *(undefined4 *)((int)puVar3 + -0x16) = *(undefined4 *)((int)puVar3 + -0x16);
  *(undefined1 **)((int)puVar3 + -0x1a) = auStack_18;
  __m68k_trap(0xa8f6);
  puVar6 = (undefined1 *)((int)puVar3 + -0x1e);
  *(long *)((int)puVar3 + -0x1e) = a5_globals_model.gauge_port;
  __m68k_trap(0xa873);
  if (a5_globals_model.game_status.damaged_systems[3] == SYSTEM_INTACT) {
    *(undefined4 *)((int)puVar3 + -0x22) = 0x100e0;
    (*pcRam010016ca)();
    *(undefined1 **)((int)puVar3 + -0x22) = auStack_18;
    *(undefined2 *)((int)puVar3 + -0x24) = 0x54;
    *(undefined2 *)((int)puVar3 + -0x26) = 0x10;
    *(undefined2 *)((int)puVar3 + -0x28) = 0x94;
    *(undefined2 *)((int)puVar3 + -0x2a) = 0x50;
    __m68k_trap(0xa8a7);
    *(undefined4 *)((int)puVar3 + -0x2e) = 0;
    *(undefined2 *)((int)puVar3 + -0x30) = 0x457;
    __m68k_trap(0xa9bc);
    *(undefined4 *)((int)puVar3 + -0x30) = *(undefined4 *)((int)puVar3 + -0x30);
    puVar6 = (undefined1 *)((int)puVar3 + -0x34);
    *(undefined1 **)((int)puVar3 + -0x34) = auStack_18;
    __m68k_trap(0xa8f6);
  }
  if (a5_globals_model.game_status.damaged_systems[5] == SYSTEM_INTACT) {
    *(undefined4 *)(puVar6 + -4) = 0x10120;
    (*pcRam010016ca)();
    *(undefined1 **)(puVar6 + -4) = auStack_18;
    *(undefined2 *)(puVar6 + -6) = 0x9d;
    *(undefined2 *)(puVar6 + -8) = 0x10;
    *(undefined2 *)(puVar6 + -10) = 0xdd;
    *(undefined2 *)(puVar6 + -0xc) = 0x50;
    __m68k_trap(0xa8a7);
    *(undefined4 *)(puVar6 + -0x10) = 0;
    *(undefined2 *)(puVar6 + -0x12) = 0x457;
    __m68k_trap(0xa9bc);
    *(undefined4 *)(puVar6 + -0x12) = *(undefined4 *)(puVar6 + -0x12);
    piVar4 = (int *)(puVar6 + -0x16);
    puVar6 = puVar6 + -0x16;
    *piVar4 = (int)auStack_18;
    __m68k_trap(0xa8f6);
  }
  if (a5_globals_model.game_status.damaged_systems[4] == SYSTEM_INTACT) {
    *(undefined4 *)(puVar6 + -4) = 0x10160;
    (*pcRam010016ca)();
    *(undefined1 **)(puVar6 + -4) = auStack_18;
    *(undefined2 *)(puVar6 + -6) = 0xb;
    *(undefined2 *)(puVar6 + -8) = 0x10;
    *(undefined2 *)(puVar6 + -10) = 0x4b;
    *(undefined2 *)(puVar6 + -0xc) = 0x50;
    __m68k_trap(0xa8a7);
    *(undefined4 *)(puVar6 + -0x10) = 0;
    *(undefined2 *)(puVar6 + -0x12) = 0x457;
    __m68k_trap(0xa9bc);
    *(undefined4 *)(puVar6 + -0x12) = *(undefined4 *)(puVar6 + -0x12);
    piVar5 = (int *)(puVar6 + -0x16);
    puVar6 = puVar6 + -0x16;
    *piVar5 = (int)auStack_18;
    __m68k_trap(0xa8f6);
  }
  *(undefined2 *)(puVar6 + -2) = 8;
  __m68k_trap(0xa89c);
  puVar7 = puVar6 + -6;
  *(undefined4 *)(puVar6 + -6) = 0x1000128;
  __m68k_trap(0xa89d);
  for (uStack_1c = 0x62; -1 < uStack_1c; uStack_1c = uStack_1c + -1) {
    *(undefined4 *)(puVar7 + -4) = 0x101c4;
    iVar1 = (*pcRam010017c2)();
    if (iVar1 == 0) {
      *(undefined4 *)(puVar7 + -4) = 0x101dc;
      (*pcRam010016ca)();
      *(undefined4 *)(puVar7 + -4) = 0x101e6;
      (*pcRam010017da)();
      *(undefined1 **)(puVar7 + -4) = &LAB_000101f6;
      (*pcRam010016ca)();
    }
    *(undefined2 *)(puVar7 + -2) = 0;
    *(undefined2 *)(puVar7 + -4) = uStack_1c._2_2_;
    __m68k_trap(0xa893);
    *(undefined2 *)(puVar7 + -6) = 0x1ff;
    puVar8 = (undefined2 *)(puVar7 + -8);
    puVar7 = puVar7 + -8;
    *puVar8 = uStack_1c._2_2_;
    __m68k_trap(0xa891);
  }
  *(undefined2 *)(puVar7 + -2) = 10;
  __m68k_trap(0xa89c);
  *(undefined4 *)(puVar7 + -6) = 0x1000120;
  __m68k_trap(0xa89d);
  *(long *)(puVar7 + -10) = a5_globals_model.periscope_port;
  __m68k_trap(0xa873);
  *(undefined2 *)(puVar7 + -0xc) = 8;
  __m68k_trap(0xa89c);
  *(undefined4 *)(puVar7 + -0x10) = 0x1000128;
  __m68k_trap(0xa89d);
  puVar9 = puVar7 + -0x14;
  *(undefined4 *)(puVar7 + -0x14) = 0x1000020;
  __m68k_trap(0xa87b);
  for (uStack_1c = 0x6f; -1 < uStack_1c; uStack_1c = uStack_1c + -1) {
    *(undefined4 *)(puVar9 + -4) = 0x10260;
    iVar1 = (*pcRam010017c2)();
    if (iVar1 == 0) {
      *(undefined4 *)(puVar9 + -4) = 0x10278;
      (*pcRam010016ca)();
      *(undefined4 *)(puVar9 + -4) = 0x10282;
      (*pcRam010017da)();
      *(undefined1 **)(puVar9 + -4) = &LAB_00010292;
      (*pcRam010016ca)();
    }
    *(undefined2 *)(puVar9 + -2) = 0;
    *(undefined2 *)(puVar9 + -4) = uStack_1c._2_2_;
    __m68k_trap(0xa893);
    *(undefined2 *)(puVar9 + -6) = 0x1ff;
    puVar10 = (undefined2 *)(puVar9 + -8);
    puVar9 = puVar9 + -8;
    *puVar10 = uStack_1c._2_2_;
    __m68k_trap(0xa891);
  }
  *(undefined2 *)(puVar9 + -2) = 10;
  __m68k_trap(0xa89c);
  *(undefined4 *)(puVar9 + -6) = 0x1000120;
  __m68k_trap(0xa89d);
  *(long *)(puVar9 + -10) = a5_globals_model.gauge_text_port;
  __m68k_trap(0xa873);
  *(undefined2 *)(puVar9 + -0xc) = 8;
  __m68k_trap(0xa89c);
  *(undefined4 *)(puVar9 + -0x10) = 0x1000128;
  __m68k_trap(0xa89d);
  *(long *)(puVar9 + -0x14) = a5_globals_model.mini_chart_port;
  __m68k_trap(0xa873);
  *(undefined2 *)(puVar9 + -0x16) = 8;
  __m68k_trap(0xa89c);
  *(undefined4 *)(puVar9 + -0x1a) = 0x1000128;
  __m68k_trap(0xa89d);
  *(long *)(puVar9 + -0x1e) = a5_globals_model.damage_port;
  __m68k_trap(0xa873);
  *(undefined2 *)(puVar9 + -0x20) = 8;
  __m68k_trap(0xa89c);
  puVar11 = puVar9 + -0x24;
  *(undefined4 *)(puVar9 + -0x24) = 0x1000128;
  __m68k_trap(0xa89d);
  for (uStack_1c = 0x6c; -1 < uStack_1c; uStack_1c = uStack_1c + -1) {
    *(long *)(puVar11 + -4) = a5_globals_model.gauge_text_port;
    __m68k_trap(0xa873);
    *(undefined2 *)(puVar11 + -6) = 0;
    *(undefined2 *)(puVar11 + -8) = uStack_1c._2_2_;
    __m68k_trap(0xa893);
    *(undefined2 *)(puVar11 + -10) = 0xc3;
    *(undefined2 *)(puVar11 + -0xc) = uStack_1c._2_2_;
    __m68k_trap(0xa891);
    *(long *)(puVar11 + -0x10) = a5_globals_model.mini_chart_port;
    __m68k_trap(0xa873);
    *(undefined2 *)(puVar11 + -0x12) = 0;
    *(undefined2 *)(puVar11 + -0x14) = uStack_1c._2_2_;
    __m68k_trap(0xa893);
    *(undefined2 *)(puVar11 + -0x16) = 0x6c;
    *(undefined2 *)(puVar11 + -0x18) = uStack_1c._2_2_;
    __m68k_trap(0xa891);
    *(long *)(puVar11 + -0x1c) = a5_globals_model.damage_port;
    __m68k_trap(0xa873);
    *(undefined2 *)(puVar11 + -0x1e) = 0;
    *(undefined2 *)(puVar11 + -0x20) = uStack_1c._2_2_;
    __m68k_trap(0xa893);
    *(undefined2 *)(puVar11 + -0x22) = 200;
    *(undefined2 *)(puVar11 + -0x24) = uStack_1c._2_2_;
    __m68k_trap(0xa891);
    *(undefined4 *)(puVar11 + -0x28) = 0x10362;
    iVar1 = (*pcRam010017c2)();
    if (iVar1 == 0) {
      *(undefined4 *)(puVar11 + -0x28) = 0x1037a;
      (*pcRam010016ca)();
      *(undefined4 *)(puVar11 + -0x28) = 0x10384;
      (*pcRam010017da)();
      *(undefined1 **)(puVar11 + -0x28) = &LAB_00010394;
      (*pcRam010016ca)();
    }
    puVar11 = puVar11 + -0x24;
  }
  *(long *)(puVar11 + -4) = a5_globals_model.gauge_text_port;
  __m68k_trap(0xa873);
  *(undefined2 *)(puVar11 + -6) = 10;
  __m68k_trap(0xa89c);
  *(undefined4 *)(puVar11 + -10) = 0x1000120;
  __m68k_trap(0xa89d);
  *(long *)(puVar11 + -0xe) = a5_globals_model.mini_chart_port;
  __m68k_trap(0xa873);
  *(undefined2 *)(puVar11 + -0x10) = 10;
  __m68k_trap(0xa89c);
  *(undefined4 *)(puVar11 + -0x14) = 0x1000120;
  __m68k_trap(0xa89d);
  *(long *)(puVar11 + -0x18) = a5_globals_model.damage_port;
  __m68k_trap(0xa873);
  *(undefined2 *)(puVar11 + -0x1a) = 10;
  __m68k_trap(0xa89c);
  *(undefined4 *)(puVar11 + -0x1e) = 0x1000120;
  __m68k_trap(0xa89d);
  return;
}



/* ---- CODE14.bin:000103e6 ship_hit ---- */

// WARNING: Unknown calling convention

void ship_hit(ShipSlot *ship,MissionHeader *mission,GameState *game,HitResult kind)

{
  ShipClass SVar1;
  short sVar3;
  int iVar2;
  int extraout_D1;
  int extraout_D1_00;
  undefined4 extraout_D1_01;
  undefined2 extraout_D1w;
  undefined2 extraout_D1w_00;
  short extraout_D1w_01;
  int extraout_D1_02;
  short extraout_D1w_02;
  short extraout_D1w_03;
  short extraout_D1w_04;
  short extraout_D1w_05;
  short extraout_D1w_06;
  short extraout_D1w_07;
  int extraout_A0;
  undefined1 *puVar4;
  long *plVar5;
  undefined2 *puVar6;
  long *plVar7;
  undefined1 *puVar8;
  long *plVar9;
  undefined1 *puVar10;
  long *plVar11;
  bool bVar12;
  bool bVar13;
  undefined2 uStack_9a;
  long lStack_98;
  undefined2 uStack_94;
  long lStack_92;
  undefined2 uStack_8e;
  long lStack_8c;
  undefined2 local_88;
  long local_86;
  undefined1 auStack_82 [2];
  short sStack_80;
  short sStack_7e;
  long lStack_74;
  undefined4 uStack_70;
  undefined4 local_68;
  int iStack_64;
  int iStack_60;
  int iStack_5c;
  int iStack_58;
  int iStack_54;
  int iStack_50;
  int iStack_4c;
  int iStack_48;
  int iStack_44;
  undefined4 local_40;
  int local_3c;
  int local_38;
  int local_34;
  int local_30;
  undefined4 uStack_2c;
  short sStack_24;
  short sStack_22;
  short sStack_20;
  short sStack_1e;
  ShipSlot *local_1c;
  MissionHeader *local_18;
  
  local_30 = 0;
  puVar6 = (undefined2 *)auStack_82;
  local_1c = ship;
  local_18 = mission;
  if (kind == HIT_SUNK) {
    ship->hit_points = 99;
    local_86 = 0x10416;
    (*pcRam01001722)();
    local_1c->hit_points = 0;
    puVar6 = (undefined2 *)auStack_82;
    if (local_1c->ship_class != SUB_TENDER) {
      __m68k_trap(0xa039);
      __m68k_trap(0xa9c6);
      a5_globals_model.ship_name_usage[local_1c->name_index] = sStack_7e + sStack_80 * 0x100;
      for (uStack_2c = 1; uStack_2c <= (short)(char)(game->sub).mission.ship_count;
          uStack_2c = uStack_2c + 1) {
        local_86 = 0x10498;
        (*pcRam010016e2)();
        if (*(char *)(extraout_D1 + extraout_A0 + 0x5e7) < '\x01') {
          local_30 = local_30 + 1;
        }
      }
      puVar6 = (undefined2 *)auStack_82;
      if ((short)(char)(game->sub).mission.ship_count <= local_30) {
        local_86 = a5_globals_model.menus[7];
        local_88 = 1;
        __m68k_trap(0xa939);
        lStack_8c = a5_globals_model.menus[5];
        uStack_8e = 1;
        __m68k_trap(0xa939);
        lStack_92 = a5_globals_model.menus[6];
        uStack_94 = 1;
        __m68k_trap(0xa939);
        lStack_98 = a5_globals_model.menus[6];
        puVar6 = &uStack_9a;
        uStack_9a = 0xf;
        __m68k_trap(0xa939);
      }
    }
  }
                    // A5 global: map_mode
  if (a5_globals_model.map_mode == false) {
    if (((game->sub).periscope.up == PERISCOPE_DOWN) || (0x13ec < (game->sub).depth.value)) {
      bVar13 = false;
    }
    else {
      bVar13 = true;
    }
                    // A5 global: game_status_damaged_systems
    if ((bVar13) && (a5_globals_model.game_status.damaged_systems[0] == SYSTEM_INTACT)) {
      bVar13 = true;
    }
    else {
      bVar13 = false;
    }
                    // A5 global: periscope_mode
    if ((bVar13) || (a5_globals_model.periscope_mode == false)) {
      bVar13 = true;
    }
    else {
      bVar13 = false;
    }
    if (bVar13) {
      *(undefined4 *)((int)puVar6 + -4) = 0x1056a;
      local_34 = (*pcRam01001712)();
      if (local_34 < 0xc4e) {
        *(undefined4 *)((int)puVar6 + -4) = 0x105a6;
        sVar3 = (*pcRam0100176a)();
        local_38 = (int)sVar3;
        *(undefined4 *)((int)puVar6 + -4) = 0x105be;
        (*pcRam010017d2)();
        *(undefined4 *)((int)puVar6 + -4) = 0x105ec;
        local_3c = (*pcRam010017c2)();
        if ((local_3c < 0x10f) || (0x167 < local_3c)) {
          bVar13 = false;
        }
        else {
          bVar13 = true;
        }
        bVar12 = false;
        if (!bVar13) {
          if ((local_3c < 0) || (0x59 < local_3c)) {
            bVar12 = false;
          }
          else {
            bVar12 = true;
          }
          bVar12 = !bVar12;
        }
        if (!bVar12) {
          SVar1 = local_1c->ship_class;
          *(undefined4 *)((int)puVar6 + -4) = 0x10674;
          (*pcRam010017c2)();
          *(undefined4 *)((int)puVar6 + -4) = 0x10684;
          (*pcRam010017d2)();
          local_68 = extraout_D1_00 + (short)(char)SVar1 * 100 + 2000;
          *(undefined4 *)((int)puVar6 + -4) = 0x106a2;
          (*pcRam010017c2)();
          *(undefined4 *)((int)puVar6 + -4) = 0x106ac;
          (*pcRam010016e2)();
          *(undefined4 *)((int)puVar6 + -4) = 0x106ba;
          (*pcRam010017d2)();
          *(undefined4 *)((int)puVar6 + -4) = 0;
          *(undefined2 *)((int)puVar6 + -6) = local_68._2_2_;
          __m68k_trap(0xa9bc);
          uStack_70 = *(undefined4 *)((int)puVar6 + -6);
          *(undefined4 *)((int)puVar6 + -6) = 0x106e2;
          local_40 = extraout_D1_01;
          (*pcRam01001672)();
          *(short **)((int)puVar6 + -6) = &sStack_24;
          *(undefined4 *)((int)puVar6 + -10) = 0x106fe;
          (*pcRam010016e2)();
          *(undefined4 *)((int)puVar6 + -10) = 0x1070c;
          (*pcRam010017d2)();
          *(undefined2 *)((int)puVar6 + -8) = extraout_D1w;
          *(undefined4 *)((int)puVar6 + -0xc) = 0x10728;
          (*pcRam010016e2)();
          *(undefined4 *)((int)puVar6 + -0xc) = 0x10736;
          (*pcRam010017d2)();
          *(undefined2 *)((int)puVar6 + -10) = extraout_D1w_00;
          __m68k_trap(0xa8a9);
          *(short **)((int)puVar6 + -0xe) = &sStack_24;
          *(short *)((int)puVar6 + -0x10) =
               (short)local_40 - ((short)(sStack_22 + sStack_1e + -0xe) >> 1);
          sVar3 = (short)a5_globals_model.game_status.horizon_y - sStack_20;
          *(undefined4 *)((int)puVar6 + -0x14) = 0x1077a;
          (*pcRam010016e2)();
          *(undefined4 *)((int)puVar6 + -0x14) = 0x1078c;
          (*pcRam010017d2)();
          *(short *)((int)puVar6 + -0x12) = extraout_D1w_01 + 2 + sVar3;
          __m68k_trap(0xa8a8);
          if (a5_globals_model.periscope_mode == false) {
            lStack_74 = a5_globals_model.view_port;
          }
          else {
            lStack_74 = a5_globals_model.periscope_port;
          }
          *(long *)((int)puVar6 + -0x16) = lStack_74;
          __m68k_trap(0xa873);
          *(undefined2 *)((int)puVar6 + -0x18) = 8;
          __m68k_trap(0xa89c);
          puVar4 = (undefined1 *)((int)puVar6 + -0x1c);
          *(undefined4 *)((int)puVar6 + -0x1c) = 0x1000128;
          __m68k_trap(0xa89d);
          if (kind == HIT_DAMAGED) {
            *(short **)((int)puVar6 + -0x20) = &sStack_24;
            *(short *)((int)puVar6 + -0x22) = (short)(sStack_1e - sStack_22) >> 2;
            puVar4 = (undefined1 *)((int)puVar6 + -0x24);
            *(short *)((int)puVar6 + -0x24) = (short)(sStack_20 - sStack_24) >> 2;
            __m68k_trap(0xa8a9);
          }
          iStack_4c = a5_globals_model.game_status.horizon_y -
                      ((a5_globals_model.game_status.horizon_y - sStack_24) * 3 >> 2);
          iStack_64 = (int)((short)(sStack_22 + sStack_1e + -0xe) >> 1);
          iStack_50 = iStack_64 - (short)(sStack_1e - sStack_22) / 0xc;
          iStack_54 = (short)(sStack_1e - sStack_22) / 0xc + iStack_64;
          iStack_58 = iStack_54 - iStack_50;
          iStack_5c = a5_globals_model.game_status.horizon_y - sStack_24;
          *(undefined4 *)(puVar4 + -4) = 0x10876;
          (*pcRam010017d2)();
          iStack_60 = extraout_D1_02 << 2;
          iStack_48 = 0;
          iStack_44 = 0;
          for (uStack_2c = a5_globals_model.game_status.horizon_y; iStack_4c <= uStack_2c;
              uStack_2c = uStack_2c + -1) {
            if (iStack_48 == iStack_60) {
              iStack_44 = iStack_44 + 1;
              iStack_48 = 0;
            }
            *(short *)(puVar4 + -2) = (short)iStack_44 + (short)iStack_50;
            *(undefined2 *)(puVar4 + -4) = uStack_2c._2_2_;
            __m68k_trap(0xa893);
            *(short *)(puVar4 + -6) = (short)iStack_54 - (short)iStack_44;
            *(undefined2 *)(puVar4 + -8) = uStack_2c._2_2_;
            __m68k_trap(0xa891);
            *(long *)(puVar4 + -0xc) = a5_globals_model.gauge_text_port;
            __m68k_trap(0xa873);
            *(undefined4 *)(puVar4 + -0x10) = 0x108fa;
            (*pcRam0100163a)();
            plVar5 = (long *)(puVar4 + -0x10);
            puVar4 = puVar4 + -0x10;
            *plVar5 = lStack_74;
            __m68k_trap(0xa873);
            iStack_48 = iStack_48 + 1;
          }
          if (a5_globals_model.game_status.daytime == 0) {
            *(undefined4 *)(puVar4 + -4) = 0x1000120;
            __m68k_trap(0xa89d);
          }
          else {
            *(undefined4 *)(puVar4 + -4) = 0x1000130;
            __m68k_trap(0xa89d);
          }
          puVar6 = (undefined2 *)(puVar4 + -4);
          iStack_48 = iStack_60;
          iStack_44 = iStack_44 + -1;
          for (uStack_2c = iStack_4c; uStack_2c < a5_globals_model.game_status.horizon_y;
              uStack_2c = uStack_2c + 1) {
            if (iStack_48 == iStack_60) {
              iStack_44 = iStack_44 + -1;
              iStack_48 = 0;
            }
            *(short *)((int)puVar6 + -2) = (short)iStack_44 + (short)iStack_50;
            *(undefined2 *)((int)puVar6 + -4) = uStack_2c._2_2_;
            __m68k_trap(0xa893);
            *(short *)((int)puVar6 + -6) = (short)iStack_54 - (short)iStack_44;
            *(undefined2 *)((int)puVar6 + -8) = uStack_2c._2_2_;
            __m68k_trap(0xa891);
            *(long *)((int)puVar6 + -0xc) = a5_globals_model.gauge_text_port;
            __m68k_trap(0xa873);
            *(undefined4 *)((int)puVar6 + -0x10) = 0x109a2;
            (*pcRam0100163a)();
            plVar7 = (long *)((int)puVar6 + -0x10);
            puVar6 = (undefined2 *)((int)puVar6 + -0x10);
            *plVar7 = lStack_74;
            __m68k_trap(0xa873);
            iStack_48 = iStack_48 + 1;
          }
          if (kind == HIT_SUNK) {
            *(undefined4 *)((int)puVar6 + -4) = 0x109c6;
            (*pcRam010016ca)();
            puVar8 = (undefined1 *)((int)puVar6 + -2);
            *(undefined2 *)((int)puVar6 + -2) = 8;
            __m68k_trap(0xa89c);
            for (uStack_2c = 0; uStack_2c < 0x46; uStack_2c = uStack_2c + 1) {
              *(undefined2 *)(puVar8 + -2) = 0;
              __m68k_trap(0xa861);
              *(undefined4 *)(puVar8 + -4) = 0x109fa;
              iVar2 = (*pcRam01001732)();
              if (iVar2 < 0x4098) {
                *(undefined4 *)(puVar8 + -4) = 0x1000130;
                __m68k_trap(0xa89d);
              }
              else {
                *(undefined4 *)(puVar8 + -4) = 0x1000120;
                __m68k_trap(0xa89d);
              }
              *(undefined2 *)(puVar8 + -6) = 0;
              __m68k_trap(0xa861);
              *(undefined4 *)(puVar8 + -8) = 0x10a20;
              (*pcRam01001732)();
              *(undefined4 *)(puVar8 + -8) = 0x10a2e;
              (*pcRam010016e2)();
              *(undefined4 *)(puVar8 + -8) = 0x10a3c;
              (*pcRam010017d2)();
              *(short *)(puVar8 + -6) = (short)iStack_50 + extraout_D1w_02;
              *(undefined2 *)(puVar8 + -8) = a5_globals_model.game_status.horizon_y._2_2_;
              __m68k_trap(0xa893);
              *(undefined2 *)(puVar8 + -10) = 0;
              __m68k_trap(0xa861);
              *(undefined4 *)(puVar8 + -0xc) = 0x10a56;
              (*pcRam01001732)();
              *(undefined4 *)(puVar8 + -0xc) = 0x10a64;
              (*pcRam010016e2)();
              *(undefined4 *)(puVar8 + -0xc) = 0x10a72;
              (*pcRam010017d2)();
              *(short *)(puVar8 + -10) = sStack_22 + extraout_D1w_03;
              *(undefined2 *)(puVar8 + -0xc) = 0;
              __m68k_trap(0xa861);
              *(undefined4 *)(puVar8 + -0xe) = 0x10a8a;
              (*pcRam01001732)();
              *(undefined4 *)(puVar8 + -0xe) = 0x10a92;
              (*pcRam010016e2)();
              *(undefined4 *)(puVar8 + -0xe) = 0x10aa2;
              (*pcRam010017d2)();
              *(short *)(puVar8 + -0xc) = (sStack_24 + extraout_D1w_04) - (short)(iStack_5c >> 2);
              __m68k_trap(0xa891);
              *(long *)(puVar8 + -0x10) = a5_globals_model.gauge_text_port;
              __m68k_trap(0xa873);
              *(undefined4 *)(puVar8 + -0x14) = 0x10ac6;
              (*pcRam0100163a)();
              plVar9 = (long *)(puVar8 + -0x14);
              puVar8 = puVar8 + -0x14;
              *plVar9 = lStack_74;
              __m68k_trap(0xa873);
            }
            puVar10 = puVar8 + -2;
            *(undefined2 *)(puVar8 + -2) = 8;
            __m68k_trap(0xa89c);
            for (uStack_2c = 0; uStack_2c < 0x46; uStack_2c = uStack_2c + 1) {
              *(undefined2 *)(puVar10 + -2) = 0;
              __m68k_trap(0xa861);
              *(undefined4 *)(puVar10 + -4) = 0x10b04;
              iVar2 = (*pcRam01001732)();
              if (iVar2 < 0x4098) {
                *(undefined4 *)(puVar10 + -4) = 0x1000130;
                __m68k_trap(0xa89d);
              }
              else {
                *(undefined4 *)(puVar10 + -4) = 0x1000120;
                __m68k_trap(0xa89d);
              }
              *(undefined2 *)(puVar10 + -6) = 0;
              __m68k_trap(0xa861);
              *(undefined4 *)(puVar10 + -8) = 0x10b2a;
              (*pcRam01001732)();
              *(undefined4 *)(puVar10 + -8) = 0x10b38;
              (*pcRam010016e2)();
              *(undefined4 *)(puVar10 + -8) = 0x10b46;
              (*pcRam010017d2)();
              *(short *)(puVar10 + -6) = (short)iStack_50 + extraout_D1w_05;
              *(undefined2 *)(puVar10 + -8) = a5_globals_model.game_status.horizon_y._2_2_;
              __m68k_trap(0xa893);
              *(undefined2 *)(puVar10 + -10) = 0;
              __m68k_trap(0xa861);
              *(undefined4 *)(puVar10 + -0xc) = 0x10b60;
              (*pcRam01001732)();
              *(undefined4 *)(puVar10 + -0xc) = 0x10b6e;
              (*pcRam010016e2)();
              *(undefined4 *)(puVar10 + -0xc) = 0x10b7c;
              (*pcRam010017d2)();
              *(short *)(puVar10 + -10) = sStack_22 + extraout_D1w_06;
              *(undefined2 *)(puVar10 + -0xc) = 0;
              __m68k_trap(0xa861);
              *(undefined4 *)(puVar10 + -0xe) = 0x10b94;
              (*pcRam01001732)();
              *(undefined4 *)(puVar10 + -0xe) = 0x10b9c;
              (*pcRam010016e2)();
              *(undefined4 *)(puVar10 + -0xe) = 0x10bac;
              (*pcRam010017d2)();
              *(short *)(puVar10 + -0xc) = (sStack_24 + extraout_D1w_07) - (short)(iStack_5c >> 2);
              __m68k_trap(0xa891);
              *(long *)(puVar10 + -0x10) = a5_globals_model.gauge_text_port;
              __m68k_trap(0xa873);
              *(undefined4 *)(puVar10 + -0x14) = 0x10bd0;
              (*pcRam0100163a)();
              plVar11 = (long *)(puVar10 + -0x14);
              puVar10 = puVar10 + -0x14;
              *plVar11 = lStack_74;
              __m68k_trap(0xa873);
            }
            puVar6 = (undefined2 *)(puVar10 + -4);
            *(undefined4 *)(puVar10 + -4) = 0x1000120;
            __m68k_trap(0xa89d);
          }
        }
      }
    }
  }
  else {
    *(undefined4 *)((int)puVar6 + -4) = 0x10bf4;
    (*pcRam010016ca)();
  }
  if (local_1c->ship_class == SUB_TENDER && kind == HIT_SUNK) {
    *(undefined4 *)((int)puVar6 + -4) = 0x10c14;
    (*pcRam0100177a)();
  }
  if ((local_1c->ship_class == SUB_TENDER) || (kind != HIT_SUNK)) {
    bVar13 = false;
  }
  else {
    bVar13 = true;
  }
                    // A5 global: mission_progress_task_done
  if ((bVar13) &&
     (local_18->category == MISSION_DESTROY &&
      a5_globals_model.mission_progress.task_done == TASK_IN_PROGRESS)) {
                    // A5 global: mission_progress_mission_count
    a5_globals_model.mission_progress.mission_count =
         a5_globals_model.mission_progress.mission_count + 1;
                    // A5 global: mission_progress_mission_count
                    // A5 global: mission_progress_mission_count
                    // A5 global: mission_progress_mission_count
    if (((short)(char)local_18->required == a5_globals_model.mission_progress.mission_count) ||
       ((short)(char)local_18->ship_count <= a5_globals_model.mission_progress.mission_count)) {
      bVar13 = true;
    }
    else {
      bVar13 = false;
    }
    bVar13 = !bVar13;
    if (!bVar13) {
                    // A5 global: mission_progress_mission_clock
      if (((char)local_18->hours < '\x0f') ||
         (a5_globals_model.mission_progress.mission_clock < (short)(char)local_18->hours * 0xe10)) {
        bVar13 = true;
      }
      else {
        bVar13 = false;
      }
      bVar13 = !bVar13;
    }
    if (!bVar13) {
      *(undefined4 *)((int)puVar6 + -4) = 0x10cbc;
      (*pcRam0100177a)();
                    // A5 global: mission_progress_task_done
      a5_globals_model.mission_progress.task_done = TASK_DONE;
    }
  }
                    // A5 global: gauge_text_port
  *(long *)((int)puVar6 + -4) = a5_globals_model.gauge_text_port;
  __m68k_trap(0xa873);
  *(undefined2 *)((int)puVar6 + -6) = 8;
  __m68k_trap(0xa89c);
  *(undefined4 *)((int)puVar6 + -10) = 0x1000120;
  __m68k_trap(0xa89d);
  *(undefined4 *)((int)puVar6 + -0xe) = 0x10cec;
  (*pcRam01001652)();
  *(undefined2 *)((int)puVar6 + -0xc) = 10;
  __m68k_trap(0xa89c);
  *(long *)((int)puVar6 + -0x10) = a5_globals_model.periscope_port;
  __m68k_trap(0xa873);
  *(undefined2 *)((int)puVar6 + -0x12) = 10;
  __m68k_trap(0xa89c);
  *(undefined4 *)((int)puVar6 + -0x16) = 0x1000120;
  __m68k_trap(0xa89d);
  if (kind == HIT_SUNK) {
    if (a5_globals_model.periscope_mode != false) {
      *(undefined1 **)((int)puVar6 + -0x1a) = &LAB_00010d1e;
      (*pcRam0100172a)();
    }
    if (a5_globals_model.periscope_mode == false && a5_globals_model.map_mode == false) {
      *(short **)((int)puVar6 + -0x1a) = &sStack_24;
      *(undefined2 *)((int)puVar6 + -0x1c) = 0;
      *(undefined2 *)((int)puVar6 + -0x1e) = 0;
      *(undefined2 *)((int)puVar6 + -0x20) = 0x1fe;
      *(undefined2 *)((int)puVar6 + -0x22) = 0x45;
      __m68k_trap(0xa8a7);
      *(short **)((int)puVar6 + -0x26) = &sStack_24;
      *(undefined4 *)((int)puVar6 + -0x2a) = 0x1000130;
      __m68k_trap(0xa8a5);
    }
  }
  else {
    *(undefined1 **)((int)puVar6 + -0x1a) = &LAB_00010d54;
    (*pcRam01001722)();
  }
  return;
}


