/*
 * Fresh Ghidra MCP export for CODE14.bin.
 * Evidence only: this is not yet reconstructed source code.
 * Language assertion: 68000:BE:32:Macintosh.
 */

/* ---- CODE14.bin:00010000 show_sub_lost ---- */

// WARNING: Globals starting with '_' overlap smaller symbols at the same address
// WARNING: Unknown calling convention

void show_sub_lost(GameState *game)

{
  int iVar1;
  undefined4 *puVar2;
  code **ppcVar3;
  int *piVar4;
  int *piVar5;
  undefined1 *puVar6;
  undefined1 *puVar7;
  undefined2 *puVar8;
  undefined1 *puVar9;
  undefined2 *puVar10;
  undefined1 *puVar11;
  code *pcStack_2c;
  GrafPort *pGStack_28;
  GrafPort *pGStack_24;
  GrafPort *local_20;
  undefined4 uStack_1c;
  undefined1 auStack_18 [8];
  GameState *local_10;
  
  ppcVar3 = (code **)&uStack_1c;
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
    pGStack_24 = a5_globals_model.mini_chart_port;
    __m68k_trap(0xa91f);
    pGStack_28 = a5_globals_model.damage_port;
    __m68k_trap(0xa91f);
    pcStack_2c = (code *)0x1003c;
    redraw_port(a5_globals_model.periscope_port,game);
    pcStack_2c = (code *)0x10048;
    redraw_port(a5_globals_model.mini_chart_port,local_10);
    pcStack_2c = (code *)0x10054;
    redraw_port(a5_globals_model.damage_port,local_10);
    ppcVar3 = &pcStack_2c;
    pcStack_2c = redraw_port;
    __m68k_trap(0xa9f1);
  }
                    // A5 global: periscope_mode
  if (a5_globals_model.periscope_mode == false) {
                    // A5 global: map_mode
    a5_globals_model.map_mode = false;
                    // A5 global: periscope_mode
    a5_globals_model.periscope_mode = true;
                    // A5 global: periscope_port
    *(GrafPort **)((int)ppcVar3 + -4) = a5_globals_model.periscope_port;
    __m68k_trap(0xa91f);
    *(undefined4 *)((int)ppcVar3 + -8) = 0x1007e;
    redraw_port(a5_globals_model.periscope_port,local_10);
    puVar2 = (undefined4 *)((int)ppcVar3 + -8);
    ppcVar3 = (code **)((int)ppcVar3 + -8);
    *puVar2 = redraw_port;
    __m68k_trap(0xa9f1);
  }
  *(undefined4 *)((int)ppcVar3 + -4) = 0x10094;
  play_sound(&snd_sub_lost.header,true);
                    // A5 global: periscope_port
  *(GrafPort **)((int)ppcVar3 + -4) = a5_globals_model.periscope_port;
  __m68k_trap(0xa873);
  *(undefined1 **)((int)ppcVar3 + -8) = auStack_18;
  *(undefined2 *)((int)ppcVar3 + -10) = 1;
  *(undefined2 *)((int)ppcVar3 + -0xc) = 1;
  *(undefined2 *)((int)ppcVar3 + -0xe) = 0x1fe;
  *(undefined2 *)((int)ppcVar3 + -0x10) = 0x6d;
  __m68k_trap(0xa8a7);
  *(undefined4 *)((int)ppcVar3 + -0x14) = 0;
  *(undefined2 *)((int)ppcVar3 + -0x16) = 0x458;
  __m68k_trap(0xa9bc);
  *(undefined4 *)((int)ppcVar3 + -0x16) = *(undefined4 *)((int)ppcVar3 + -0x16);
  *(undefined1 **)((int)ppcVar3 + -0x1a) = auStack_18;
  __m68k_trap(0xa8f6);
  puVar6 = (undefined1 *)((int)ppcVar3 + -0x1e);
  *(GrafPort **)((int)ppcVar3 + -0x1e) = a5_globals_model.gauge_port;
  __m68k_trap(0xa873);
  if (a5_globals_model.game_status.damaged_systems[3] == SYSTEM_INTACT) {
    *(undefined4 *)((int)ppcVar3 + -0x22) = 0x100e0;
    play_sound(&snd_sub_lost.header,true);
    *(undefined1 **)((int)ppcVar3 + -0x22) = auStack_18;
    *(undefined2 *)((int)ppcVar3 + -0x24) = 0x54;
    *(undefined2 *)((int)ppcVar3 + -0x26) = 0x10;
    *(undefined2 *)((int)ppcVar3 + -0x28) = 0x94;
    *(undefined2 *)((int)ppcVar3 + -0x2a) = 0x50;
    __m68k_trap(0xa8a7);
    *(undefined4 *)((int)ppcVar3 + -0x2e) = 0;
    *(undefined2 *)((int)ppcVar3 + -0x30) = 0x457;
    __m68k_trap(0xa9bc);
    *(undefined4 *)((int)ppcVar3 + -0x30) = *(undefined4 *)((int)ppcVar3 + -0x30);
    puVar6 = (undefined1 *)((int)ppcVar3 + -0x34);
    *(undefined1 **)((int)ppcVar3 + -0x34) = auStack_18;
    __m68k_trap(0xa8f6);
  }
  if (a5_globals_model.game_status.damaged_systems[5] == SYSTEM_INTACT) {
    *(undefined4 *)(puVar6 + -4) = 0x10120;
    play_sound(&snd_sub_lost.header,true);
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
    play_sound(&snd_sub_lost.header,true);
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
    iVar1 = LDIVS();
    if (iVar1 == 0) {
      *(undefined4 *)(puVar7 + -4) = 0x101dc;
      play_sound(&snd_sub_lost.header,true);
      *(undefined4 *)(puVar7 + -4) = 0x101e6;
      delay_ticks(300);
      *(undefined1 **)(puVar7 + -4) = &LAB_000101f6;
      play_sound(&snd_sub_lost.header,true);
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
  *(GrafPort **)(puVar7 + -10) = a5_globals_model.periscope_port;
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
    iVar1 = LDIVS();
    if (iVar1 == 0) {
      *(undefined4 *)(puVar9 + -4) = 0x10278;
      play_sound(&snd_sub_lost.header,true);
      *(undefined4 *)(puVar9 + -4) = 0x10282;
      delay_ticks(300);
      *(undefined1 **)(puVar9 + -4) = &LAB_00010292;
      play_sound(&snd_sub_lost.header,true);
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
  *(GrafPort **)(puVar9 + -10) = a5_globals_model.gauge_text_port;
  __m68k_trap(0xa873);
  *(undefined2 *)(puVar9 + -0xc) = 8;
  __m68k_trap(0xa89c);
  *(undefined4 *)(puVar9 + -0x10) = 0x1000128;
  __m68k_trap(0xa89d);
  *(GrafPort **)(puVar9 + -0x14) = a5_globals_model.mini_chart_port;
  __m68k_trap(0xa873);
  *(undefined2 *)(puVar9 + -0x16) = 8;
  __m68k_trap(0xa89c);
  *(undefined4 *)(puVar9 + -0x1a) = 0x1000128;
  __m68k_trap(0xa89d);
  *(GrafPort **)(puVar9 + -0x1e) = a5_globals_model.damage_port;
  __m68k_trap(0xa873);
  *(undefined2 *)(puVar9 + -0x20) = 8;
  __m68k_trap(0xa89c);
  puVar11 = puVar9 + -0x24;
  *(undefined4 *)(puVar9 + -0x24) = 0x1000128;
  __m68k_trap(0xa89d);
  for (uStack_1c = 0x6c; -1 < uStack_1c; uStack_1c = uStack_1c + -1) {
    *(GrafPort **)(puVar11 + -4) = a5_globals_model.gauge_text_port;
    __m68k_trap(0xa873);
    *(undefined2 *)(puVar11 + -6) = 0;
    *(undefined2 *)(puVar11 + -8) = uStack_1c._2_2_;
    __m68k_trap(0xa893);
    *(undefined2 *)(puVar11 + -10) = 0xc3;
    *(undefined2 *)(puVar11 + -0xc) = uStack_1c._2_2_;
    __m68k_trap(0xa891);
    *(GrafPort **)(puVar11 + -0x10) = a5_globals_model.mini_chart_port;
    __m68k_trap(0xa873);
    *(undefined2 *)(puVar11 + -0x12) = 0;
    *(undefined2 *)(puVar11 + -0x14) = uStack_1c._2_2_;
    __m68k_trap(0xa893);
    *(undefined2 *)(puVar11 + -0x16) = 0x6c;
    *(undefined2 *)(puVar11 + -0x18) = uStack_1c._2_2_;
    __m68k_trap(0xa891);
    *(GrafPort **)(puVar11 + -0x1c) = a5_globals_model.damage_port;
    __m68k_trap(0xa873);
    *(undefined2 *)(puVar11 + -0x1e) = 0;
    *(undefined2 *)(puVar11 + -0x20) = uStack_1c._2_2_;
    __m68k_trap(0xa893);
    *(undefined2 *)(puVar11 + -0x22) = 200;
    *(undefined2 *)(puVar11 + -0x24) = uStack_1c._2_2_;
    __m68k_trap(0xa891);
    *(undefined4 *)(puVar11 + -0x28) = 0x10362;
    iVar1 = LDIVS();
    if (iVar1 == 0) {
      *(undefined4 *)(puVar11 + -0x28) = 0x1037a;
      play_sound(&snd_sub_lost.header,true);
      *(undefined4 *)(puVar11 + -0x28) = 0x10384;
      delay_ticks(300);
      *(undefined1 **)(puVar11 + -0x28) = &LAB_00010394;
      play_sound(&snd_sub_lost.header,true);
    }
    puVar11 = puVar11 + -0x24;
  }
  *(GrafPort **)(puVar11 + -4) = a5_globals_model.gauge_text_port;
  __m68k_trap(0xa873);
  *(undefined2 *)(puVar11 + -6) = 10;
  __m68k_trap(0xa89c);
  *(undefined4 *)(puVar11 + -10) = 0x1000120;
  __m68k_trap(0xa89d);
  *(GrafPort **)(puVar11 + -0xe) = a5_globals_model.mini_chart_port;
  __m68k_trap(0xa873);
  *(undefined2 *)(puVar11 + -0x10) = 10;
  __m68k_trap(0xa89c);
  *(undefined4 *)(puVar11 + -0x14) = 0x1000120;
  __m68k_trap(0xa89d);
  *(GrafPort **)(puVar11 + -0x18) = a5_globals_model.damage_port;
  __m68k_trap(0xa873);
  *(undefined2 *)(puVar11 + -0x1a) = 10;
  __m68k_trap(0xa89c);
  *(undefined4 *)(puVar11 + -0x1e) = 0x1000120;
  __m68k_trap(0xa89d);
  return;
}



/* ---- CODE14.bin:000103e6 ship_hit ---- */

// WARNING: Globals starting with '_' overlap smaller symbols at the same address
// WARNING: Unknown calling convention

void ship_hit(ShipSlot *ship,MissionHeader *mission,GameState *game,HitResult kind)

{
  int iVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  ShipClass SVar5;
  short sVar6;
  long lVar7;
  int extraout_A0;
  undefined1 *puVar8;
  undefined4 *puVar9;
  undefined2 *puVar10;
  undefined4 *puVar11;
  undefined1 *puVar12;
  undefined4 *puVar13;
  undefined1 *puVar14;
  undefined4 *puVar15;
  bool bVar16;
  bool bVar17;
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
  GrafPort *pGStack_74;
  int *piStack_70;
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
  long local_40;
  int local_3c;
  int local_38;
  int local_34;
  int local_30;
  undefined4 uStack_2c;
  Rect RStack_24;
  ShipSlot *local_1c;
  MissionHeader *local_18;
  
  local_30 = 0;
  puVar10 = (undefined2 *)auStack_82;
  local_1c = ship;
  local_18 = mission;
  if (kind == HIT_SUNK) {
    ship->hit_points = 99;
    local_86 = 0x10416;
    draw_periscope_view(game);
    local_1c->hit_points = 0;
    puVar10 = (undefined2 *)auStack_82;
    if (local_1c->ship_class != SUB_TENDER) {
      __m68k_trap(0xa039);
      __m68k_trap(0xa9c6);
      a5_globals_model.ship_name_usage[local_1c->name_index] = sStack_7e + sStack_80 * 0x100;
      for (uStack_2c = 1; uStack_2c <= (short)(char)(game->sub).mission.ship_count;
          uStack_2c = uStack_2c + 1) {
        local_86 = 0x10498;
        lVar7 = LMULS(uStack_2c,0xf2);
        if (*(char *)(lVar7 + extraout_A0 + 0x5e7) < '\x01') {
          local_30 = local_30 + 1;
        }
      }
      puVar10 = (undefined2 *)auStack_82;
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
        puVar10 = &uStack_9a;
        uStack_9a = 0xf;
        __m68k_trap(0xa939);
      }
    }
  }
                    // A5 global: map_mode
  if (a5_globals_model.map_mode == false) {
    if (((game->sub).periscope.up == PERISCOPE_DOWN) || (0x13ec < (game->sub).depth.value)) {
      bVar17 = false;
    }
    else {
      bVar17 = true;
    }
                    // A5 global: game_status_damaged_systems
    if ((bVar17) && (a5_globals_model.game_status.damaged_systems[0] == SYSTEM_INTACT)) {
      bVar17 = true;
    }
    else {
      bVar17 = false;
    }
                    // A5 global: periscope_mode
    if ((bVar17) || (a5_globals_model.periscope_mode == false)) {
      bVar17 = true;
    }
    else {
      bVar17 = false;
    }
    if (bVar17) {
      sVar6 = local_1c->y10;
      sVar2 = local_1c->x10;
      sVar3 = (game->sub).y10;
      sVar4 = (game->sub).x10;
      *(undefined4 *)((int)puVar10 + -4) = 0x1056a;
      local_34 = distance(sVar4,sVar3,sVar2,sVar6);
      if (local_34 < 0xc4e) {
        sVar6 = local_1c->y10;
        sVar2 = local_1c->x10;
        sVar3 = (game->sub).y10;
        sVar4 = (game->sub).x10;
        *(undefined4 *)((int)puVar10 + -4) = 0x105a6;
        sVar6 = course_to(sVar4,sVar3,sVar2,sVar6);
        local_38 = (int)sVar6;
        lVar7 = (game->sub).heading.value;
        *(undefined4 *)((int)puVar10 + -4) = 0x105be;
        LDIVS(100,lVar7);
        *(undefined4 *)((int)puVar10 + -4) = 0x105ec;
        local_3c = LDIVS();
        if ((local_3c < 0x10f) || (0x167 < local_3c)) {
          bVar17 = false;
        }
        else {
          bVar17 = true;
        }
        bVar16 = false;
        if (!bVar17) {
          if ((local_3c < 0) || (0x59 < local_3c)) {
            bVar16 = false;
          }
          else {
            bVar16 = true;
          }
          bVar16 = !bVar16;
        }
        if (!bVar16) {
          SVar5 = local_1c->ship_class;
          *(undefined4 *)((int)puVar10 + -4) = 0x10674;
          lVar7 = LDIVS();
          *(undefined4 *)((int)puVar10 + -4) = 0x10684;
          lVar7 = LDIVS(3000,lVar7);
          local_68 = lVar7 + (short)(char)SVar5 * 100 + 2000;
          *(undefined4 *)((int)puVar10 + -4) = 0x106a2;
          lVar7 = LDIVS();
          *(undefined4 *)((int)puVar10 + -4) = 0x106ac;
          lVar7 = LMULS(lVar7,0x220);
          *(undefined4 *)((int)puVar10 + -4) = 0x106ba;
          local_40 = LDIVS(100,lVar7);
          *(undefined4 *)((int)puVar10 + -4) = 0;
          *(undefined2 *)((int)puVar10 + -6) = local_68._2_2_;
          __m68k_trap(0xa9bc);
          piStack_70 = *(int **)((int)puVar10 + -6);
          iVar1 = *piStack_70;
          *(undefined4 *)((int)puVar10 + -6) = 0x106e2;
          copy_rect((Rect *)(iVar1 + 2),&RStack_24);
          *(Rect **)((int)puVar10 + -6) = &RStack_24;
          *(undefined4 *)((int)puVar10 + -10) = 0x106fe;
          lVar7 = LMULS(local_34 + -0x627,(int)(short)(RStack_24.right - RStack_24.left));
          *(undefined4 *)((int)puVar10 + -10) = 0x1070c;
          lVar7 = LDIVS(0xc4e,lVar7);
          *(short *)((int)puVar10 + -8) = (short)lVar7;
          *(undefined4 *)((int)puVar10 + -0xc) = 0x10728;
          lVar7 = LMULS(local_34 + -0x627,(int)(short)(RStack_24.bottom - RStack_24.top));
          *(undefined4 *)((int)puVar10 + -0xc) = 0x10736;
          lVar7 = LDIVS(0xc4e,lVar7);
          *(short *)((int)puVar10 + -10) = (short)lVar7;
          __m68k_trap(0xa8a9);
          *(Rect **)((int)puVar10 + -0xe) = &RStack_24;
          *(short *)((int)puVar10 + -0x10) =
               (short)local_40 - ((short)(RStack_24.left + RStack_24.right + -0xe) >> 1);
          sVar6 = (short)a5_globals_model.game_status.horizon_y - RStack_24.bottom;
          *(undefined4 *)((int)puVar10 + -0x14) = 0x1077a;
          lVar7 = LMULS(0xc4e - local_34,7);
          *(undefined4 *)((int)puVar10 + -0x14) = 0x1078c;
          lVar7 = LDIVS(0xc4e,lVar7);
          *(short *)((int)puVar10 + -0x12) = (short)lVar7 + 2 + sVar6;
          __m68k_trap(0xa8a8);
          if (a5_globals_model.periscope_mode == false) {
            pGStack_74 = a5_globals_model.view_port;
          }
          else {
            pGStack_74 = a5_globals_model.periscope_port;
          }
          *(GrafPort **)((int)puVar10 + -0x16) = pGStack_74;
          __m68k_trap(0xa873);
          *(undefined2 *)((int)puVar10 + -0x18) = 8;
          __m68k_trap(0xa89c);
          puVar8 = (undefined1 *)((int)puVar10 + -0x1c);
          *(undefined4 *)((int)puVar10 + -0x1c) = 0x1000128;
          __m68k_trap(0xa89d);
          if (kind == HIT_DAMAGED) {
            *(Rect **)((int)puVar10 + -0x20) = &RStack_24;
            *(short *)((int)puVar10 + -0x22) = (short)(RStack_24.right - RStack_24.left) >> 2;
            puVar8 = (undefined1 *)((int)puVar10 + -0x24);
            *(short *)((int)puVar10 + -0x24) = (short)(RStack_24.bottom - RStack_24.top) >> 2;
            __m68k_trap(0xa8a9);
          }
          iStack_4c = a5_globals_model.game_status.horizon_y -
                      ((a5_globals_model.game_status.horizon_y - RStack_24.top) * 3 >> 2);
          iStack_64 = (int)((short)(RStack_24.left + RStack_24.right + -0xe) >> 1);
          iStack_50 = iStack_64 - (short)(RStack_24.right - RStack_24.left) / 0xc;
          iStack_54 = (short)(RStack_24.right - RStack_24.left) / 0xc + iStack_64;
          iStack_58 = iStack_54 - iStack_50;
          iStack_5c = a5_globals_model.game_status.horizon_y - RStack_24.top;
          *(undefined4 *)(puVar8 + -4) = 0x10876;
          lVar7 = LDIVS(iStack_58,iStack_5c);
          iStack_60 = lVar7 << 2;
          iStack_48 = 0;
          iStack_44 = 0;
          for (uStack_2c = a5_globals_model.game_status.horizon_y; iStack_4c <= uStack_2c;
              uStack_2c = uStack_2c + -1) {
            if (iStack_48 == iStack_60) {
              iStack_44 = iStack_44 + 1;
              iStack_48 = 0;
            }
            *(short *)(puVar8 + -2) = (short)iStack_44 + (short)iStack_50;
            *(undefined2 *)(puVar8 + -4) = uStack_2c._2_2_;
            __m68k_trap(0xa893);
            *(short *)(puVar8 + -6) = (short)iStack_54 - (short)iStack_44;
            *(undefined2 *)(puVar8 + -8) = uStack_2c._2_2_;
            __m68k_trap(0xa891);
            *(GrafPort **)(puVar8 + -0xc) = a5_globals_model.gauge_text_port;
            __m68k_trap(0xa873);
            *(undefined4 *)(puVar8 + -0x10) = 0x108fa;
            radar_update(game);
            puVar9 = (undefined4 *)(puVar8 + -0x10);
            puVar8 = puVar8 + -0x10;
            *puVar9 = pGStack_74;
            __m68k_trap(0xa873);
            iStack_48 = iStack_48 + 1;
          }
          if (a5_globals_model.game_status.daytime == 0) {
            *(undefined4 *)(puVar8 + -4) = 0x1000120;
            __m68k_trap(0xa89d);
          }
          else {
            *(undefined4 *)(puVar8 + -4) = 0x1000130;
            __m68k_trap(0xa89d);
          }
          puVar10 = (undefined2 *)(puVar8 + -4);
          iStack_48 = iStack_60;
          iStack_44 = iStack_44 + -1;
          for (uStack_2c = iStack_4c; uStack_2c < a5_globals_model.game_status.horizon_y;
              uStack_2c = uStack_2c + 1) {
            if (iStack_48 == iStack_60) {
              iStack_44 = iStack_44 + -1;
              iStack_48 = 0;
            }
            *(short *)((int)puVar10 + -2) = (short)iStack_44 + (short)iStack_50;
            *(undefined2 *)((int)puVar10 + -4) = uStack_2c._2_2_;
            __m68k_trap(0xa893);
            *(short *)((int)puVar10 + -6) = (short)iStack_54 - (short)iStack_44;
            *(undefined2 *)((int)puVar10 + -8) = uStack_2c._2_2_;
            __m68k_trap(0xa891);
            *(GrafPort **)((int)puVar10 + -0xc) = a5_globals_model.gauge_text_port;
            __m68k_trap(0xa873);
            *(undefined4 *)((int)puVar10 + -0x10) = 0x109a2;
            radar_update(game);
            puVar11 = (undefined4 *)((int)puVar10 + -0x10);
            puVar10 = (undefined2 *)((int)puVar10 + -0x10);
            *puVar11 = pGStack_74;
            __m68k_trap(0xa873);
            iStack_48 = iStack_48 + 1;
          }
          if (kind == HIT_SUNK) {
            *(undefined4 *)((int)puVar10 + -4) = 0x109c6;
            play_sound(&snd_ship_explosion.header,true);
            puVar12 = (undefined1 *)((int)puVar10 + -2);
            *(undefined2 *)((int)puVar10 + -2) = 8;
            __m68k_trap(0xa89c);
            for (uStack_2c = 0; uStack_2c < 0x46; uStack_2c = uStack_2c + 1) {
              *(undefined2 *)(puVar12 + -2) = 0;
              __m68k_trap(0xa861);
              *(undefined4 *)(puVar12 + -4) = 0x109fa;
              lVar7 = long_abs((int)*(short *)(puVar12 + -2));
              if (lVar7 < 0x4098) {
                *(undefined4 *)(puVar12 + -4) = 0x1000130;
                __m68k_trap(0xa89d);
              }
              else {
                *(undefined4 *)(puVar12 + -4) = 0x1000120;
                __m68k_trap(0xa89d);
              }
              *(undefined2 *)(puVar12 + -6) = 0;
              __m68k_trap(0xa861);
              *(undefined4 *)(puVar12 + -8) = 0x10a20;
              lVar7 = long_abs((int)*(short *)(puVar12 + -6));
              *(undefined4 *)(puVar12 + -8) = 0x10a2e;
              lVar7 = LMULS(lVar7,(int)(short)(RStack_24.right - RStack_24.left));
              *(undefined4 *)(puVar12 + -8) = 0x10a3c;
              lVar7 = LDIVS(0x30000,lVar7);
              *(short *)(puVar12 + -6) = (short)iStack_50 + (short)lVar7;
              *(undefined2 *)(puVar12 + -8) = a5_globals_model.game_status.horizon_y._2_2_;
              __m68k_trap(0xa893);
              *(undefined2 *)(puVar12 + -10) = 0;
              __m68k_trap(0xa861);
              *(undefined4 *)(puVar12 + -0xc) = 0x10a56;
              lVar7 = long_abs((int)*(short *)(puVar12 + -10));
              *(undefined4 *)(puVar12 + -0xc) = 0x10a64;
              lVar7 = LMULS(lVar7,(int)(short)(RStack_24.right - RStack_24.left));
              *(undefined4 *)(puVar12 + -0xc) = 0x10a72;
              lVar7 = LDIVS(0x8000,lVar7);
              *(short *)(puVar12 + -10) = RStack_24.left + (short)lVar7;
              *(undefined2 *)(puVar12 + -0xc) = 0;
              __m68k_trap(0xa861);
              *(undefined4 *)(puVar12 + -0xe) = 0x10a8a;
              lVar7 = long_abs((int)*(short *)(puVar12 + -0xc));
              *(undefined4 *)(puVar12 + -0xe) = 0x10a92;
              lVar7 = LMULS(lVar7,iStack_5c);
              *(undefined4 *)(puVar12 + -0xe) = 0x10aa2;
              lVar7 = LDIVS(0x8000,lVar7 >> 2);
              *(short *)(puVar12 + -0xc) = (RStack_24.top + (short)lVar7) - (short)(iStack_5c >> 2);
              __m68k_trap(0xa891);
              *(GrafPort **)(puVar12 + -0x10) = a5_globals_model.gauge_text_port;
              __m68k_trap(0xa873);
              *(undefined4 *)(puVar12 + -0x14) = 0x10ac6;
              radar_update(game);
              puVar13 = (undefined4 *)(puVar12 + -0x14);
              puVar12 = puVar12 + -0x14;
              *puVar13 = pGStack_74;
              __m68k_trap(0xa873);
            }
            puVar14 = puVar12 + -2;
            *(undefined2 *)(puVar12 + -2) = 8;
            __m68k_trap(0xa89c);
            for (uStack_2c = 0; uStack_2c < 0x46; uStack_2c = uStack_2c + 1) {
              *(undefined2 *)(puVar14 + -2) = 0;
              __m68k_trap(0xa861);
              *(undefined4 *)(puVar14 + -4) = 0x10b04;
              lVar7 = long_abs((int)*(short *)(puVar14 + -2));
              if (lVar7 < 0x4098) {
                *(undefined4 *)(puVar14 + -4) = 0x1000130;
                __m68k_trap(0xa89d);
              }
              else {
                *(undefined4 *)(puVar14 + -4) = 0x1000120;
                __m68k_trap(0xa89d);
              }
              *(undefined2 *)(puVar14 + -6) = 0;
              __m68k_trap(0xa861);
              *(undefined4 *)(puVar14 + -8) = 0x10b2a;
              lVar7 = long_abs((int)*(short *)(puVar14 + -6));
              *(undefined4 *)(puVar14 + -8) = 0x10b38;
              lVar7 = LMULS(lVar7,(int)(short)(RStack_24.right - RStack_24.left));
              *(undefined4 *)(puVar14 + -8) = 0x10b46;
              lVar7 = LDIVS(0x30000,lVar7);
              *(short *)(puVar14 + -6) = (short)iStack_50 + (short)lVar7;
              *(undefined2 *)(puVar14 + -8) = a5_globals_model.game_status.horizon_y._2_2_;
              __m68k_trap(0xa893);
              *(undefined2 *)(puVar14 + -10) = 0;
              __m68k_trap(0xa861);
              *(undefined4 *)(puVar14 + -0xc) = 0x10b60;
              lVar7 = long_abs((int)*(short *)(puVar14 + -10));
              *(undefined4 *)(puVar14 + -0xc) = 0x10b6e;
              lVar7 = LMULS(lVar7,(int)(short)(RStack_24.right - RStack_24.left));
              *(undefined4 *)(puVar14 + -0xc) = 0x10b7c;
              lVar7 = LDIVS(0x8000,lVar7);
              *(short *)(puVar14 + -10) = RStack_24.left + (short)lVar7;
              *(undefined2 *)(puVar14 + -0xc) = 0;
              __m68k_trap(0xa861);
              *(undefined4 *)(puVar14 + -0xe) = 0x10b94;
              lVar7 = long_abs((int)*(short *)(puVar14 + -0xc));
              *(undefined4 *)(puVar14 + -0xe) = 0x10b9c;
              lVar7 = LMULS(lVar7,iStack_5c);
              *(undefined4 *)(puVar14 + -0xe) = 0x10bac;
              lVar7 = LDIVS(0x8000,lVar7 >> 2);
              *(short *)(puVar14 + -0xc) = (RStack_24.top + (short)lVar7) - (short)(iStack_5c >> 2);
              __m68k_trap(0xa891);
              *(GrafPort **)(puVar14 + -0x10) = a5_globals_model.gauge_text_port;
              __m68k_trap(0xa873);
              *(undefined4 *)(puVar14 + -0x14) = 0x10bd0;
              radar_update(game);
              puVar15 = (undefined4 *)(puVar14 + -0x14);
              puVar14 = puVar14 + -0x14;
              *puVar15 = pGStack_74;
              __m68k_trap(0xa873);
            }
            puVar10 = (undefined2 *)(puVar14 + -4);
            *(undefined4 *)(puVar14 + -4) = 0x1000120;
            __m68k_trap(0xa89d);
          }
        }
      }
    }
  }
  else {
    *(undefined4 *)((int)puVar10 + -4) = 0x10bf4;
    play_sound(&snd_ship_explosion.header,true);
  }
  if (local_1c->ship_class == SUB_TENDER && kind == HIT_SUNK) {
    *(undefined4 *)((int)puVar10 + -4) = 0x10c14;
    alert(msg_sub_tender_hit);
  }
  if ((local_1c->ship_class == SUB_TENDER) || (kind != HIT_SUNK)) {
    bVar17 = false;
  }
  else {
    bVar17 = true;
  }
                    // A5 global: mission_progress_task_done
  if ((bVar17) &&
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
      bVar17 = true;
    }
    else {
      bVar17 = false;
    }
    bVar17 = !bVar17;
    if (!bVar17) {
                    // A5 global: mission_progress_mission_clock
      if (((char)local_18->hours < '\x0f') ||
         (a5_globals_model.mission_progress.mission_clock < (short)(char)local_18->hours * 0xe10)) {
        bVar17 = true;
      }
      else {
        bVar17 = false;
      }
      bVar17 = !bVar17;
    }
    if (!bVar17) {
      *(undefined4 *)((int)puVar10 + -4) = 0x10cbc;
      alert(msg_required_ships_sunk);
                    // A5 global: mission_progress_task_done
      a5_globals_model.mission_progress.task_done = TASK_DONE;
    }
  }
                    // A5 global: gauge_text_port
  *(GrafPort **)((int)puVar10 + -4) = a5_globals_model.gauge_text_port;
  __m68k_trap(0xa873);
  *(undefined2 *)((int)puVar10 + -6) = 8;
  __m68k_trap(0xa89c);
  *(undefined4 *)((int)puVar10 + -10) = 0x1000120;
  __m68k_trap(0xa89d);
  sVar6 = local_1c->echo_y;
  sVar2 = local_1c->echo_x;
  *(undefined4 *)((int)puVar10 + -0xe) = 0x10cec;
  draw_dot(sVar2,sVar6);
  *(undefined2 *)((int)puVar10 + -0xc) = 10;
  __m68k_trap(0xa89c);
  *(GrafPort **)((int)puVar10 + -0x10) = a5_globals_model.periscope_port;
  __m68k_trap(0xa873);
  *(undefined2 *)((int)puVar10 + -0x12) = 10;
  __m68k_trap(0xa89c);
  *(undefined4 *)((int)puVar10 + -0x16) = 0x1000120;
  __m68k_trap(0xa89d);
  if (kind == HIT_SUNK) {
    if (a5_globals_model.periscope_mode != false) {
      *(undefined1 **)((int)puVar10 + -0x1a) = &LAB_00010d1e;
      draw_view_background(game);
    }
    if (a5_globals_model.periscope_mode == false && a5_globals_model.map_mode == false) {
      *(Rect **)((int)puVar10 + -0x1a) = &RStack_24;
      *(undefined2 *)((int)puVar10 + -0x1c) = 0;
      *(undefined2 *)((int)puVar10 + -0x1e) = 0;
      *(undefined2 *)((int)puVar10 + -0x20) = 0x1fe;
      *(undefined2 *)((int)puVar10 + -0x22) = 0x45;
      __m68k_trap(0xa8a7);
      *(Rect **)((int)puVar10 + -0x26) = &RStack_24;
      *(undefined4 *)((int)puVar10 + -0x2a) = 0x1000130;
      __m68k_trap(0xa8a5);
    }
  }
  else {
    *(undefined1 **)((int)puVar10 + -0x1a) = &LAB_00010d54;
    draw_periscope_view(game);
  }
  return;
}


