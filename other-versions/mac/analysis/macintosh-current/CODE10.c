/*
 * Fresh Ghidra MCP export for CODE10.bin.
 * Evidence only: this is not yet reconstructed source code.
 * Language assertion: 68000:BE:32:Macintosh.
 */

/* ---- CODE10.bin:00010000 draw_patrol_chart ---- */

// WARNING: Globals starting with '_' overlap smaller symbols at the same address
// WARNING: Unknown calling convention

void draw_patrol_chart(void)

{
  undefined2 *puVar1;
  undefined1 *puVar2;
  undefined2 *puVar3;
  undefined1 *puVar4;
  int *piVar5;
  undefined2 auStack_36 [4];
  undefined1 auStack_2e [2];
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined2 uStack_24;
  undefined2 uStack_22;
  undefined2 uStack_20;
  undefined2 uStack_1e;
  undefined1 *puStack_1c;
  undefined4 uStack_18;
  undefined1 auStack_14 [12];
  
  puStack_1c = auStack_14;
  uStack_1e = 0;
  uStack_20 = 0;
  uStack_22 = 0x137;
  uStack_24 = 0xdd;
  __m68k_trap(0xa8a7);
  puStack_28 = auStack_14;
  __m68k_trap(0xa87b);
  uStack_2c = 0x10022;
  clear_screen();
  __m68k_trap(0xa89d);
  puVar2 = auStack_2e;
  __m68k_trap(0xa89c);
  for (uStack_18 = 0x37; uStack_18 < 0xdc; uStack_18 = uStack_18 + 0x37) {
    *(undefined2 *)(puVar2 + -2) = 0;
    *(undefined2 *)(puVar2 + -4) = uStack_18._2_2_;
    __m68k_trap(0xa893);
    *(undefined2 *)(puVar2 + -6) = 0x124;
    puVar1 = (undefined2 *)(puVar2 + -8);
    puVar2 = puVar2 + -8;
    *puVar1 = 0;
    __m68k_trap(0xa892);
  }
  for (uStack_18 = 0x49; uStack_18 < 0x122; uStack_18 = uStack_18 + 0x37) {
    *(undefined2 *)(puVar2 + -2) = uStack_18._2_2_;
    *(undefined2 *)(puVar2 + -4) = 0;
    __m68k_trap(0xa893);
    *(undefined2 *)(puVar2 + -6) = 0;
    puVar3 = (undefined2 *)(puVar2 + -8);
    puVar2 = puVar2 + -8;
    *puVar3 = 0xdc;
    __m68k_trap(0xa892);
  }
  *(undefined4 *)(puVar2 + -4) = 0x1000120;
  __m68k_trap(0xa89d);
  *(undefined1 **)(puVar2 + -8) = auStack_14;
  *(undefined2 *)(puVar2 + -10) = 0xffff;
  *(undefined2 *)(puVar2 + -0xc) = 0xffff;
  *(undefined2 *)(puVar2 + -0xe) = 0x12;
  *(undefined2 *)(puVar2 + -0x10) = 0xdd;
  __m68k_trap(0xa8a7);
  *(undefined1 **)(puVar2 + -0x14) = auStack_14;
  *(undefined4 *)(puVar2 + -0x18) = 0x1000138;
  __m68k_trap(0xa8a5);
  *(undefined1 **)(puVar2 + -0x1c) = auStack_14;
  __m68k_trap(0xa8a1);
  *(undefined1 **)(puVar2 + -0x20) = auStack_14;
  *(undefined2 *)(puVar2 + -0x22) = 0x125;
  *(undefined2 *)(puVar2 + -0x24) = 0xffff;
  *(undefined2 *)(puVar2 + -0x26) = 0x137;
  *(undefined2 *)(puVar2 + -0x28) = 0xdd;
  __m68k_trap(0xa8a7);
  *(undefined1 **)(puVar2 + -0x2c) = auStack_14;
  *(undefined4 *)(puVar2 + -0x30) = 0x1000138;
  __m68k_trap(0xa8a5);
  puVar4 = puVar2 + -0x34;
  *(undefined1 **)(puVar2 + -0x34) = auStack_14;
  __m68k_trap(0xa8a1);
  for (uStack_18 = 0; uStack_18 < 0xc; uStack_18 = uStack_18 + 1) {
    *(undefined4 *)(puVar4 + -4) = 0;
    *(short *)(puVar4 + -6) = (short)a5_globals_model.chart_picture_ids[uStack_18] + 400;
    __m68k_trap(0xa9bc);
    *(undefined4 *)(puVar4 + -6) = *(undefined4 *)(puVar4 + -6);
    piVar5 = (int *)(puVar4 + -10);
    puVar4 = puVar4 + -10;
    *piVar5 = uStack_18 * 8 + 0x1000090;
    __m68k_trap(0xa8f6);
  }
  *(undefined2 *)(puVar4 + -2) = 10;
  __m68k_trap(0xa89c);
  *(undefined1 **)(puVar4 + -6) = auStack_14;
  *(undefined2 *)(puVar4 + -8) = 0x13;
  *(undefined2 *)(puVar4 + -10) = 0;
  *(undefined2 *)(puVar4 + -0xc) = 0x124;
  *(undefined2 *)(puVar4 + -0xe) = 0xdd;
  __m68k_trap(0xa8a7);
  *(undefined1 **)(puVar4 + -0x12) = auStack_14;
  __m68k_trap(0xa87b);
  return;
}



/* ---- CODE10.bin:0001016a draw_quadrant_chart ---- */

// WARNING: Globals starting with '_' overlap smaller symbols at the same address
// WARNING: Unknown calling convention

void draw_quadrant_chart(int quadrant)

{
  undefined2 *puVar1;
  undefined2 *puVar2;
  undefined4 *puVar3;
  undefined1 *puVar4;
  undefined2 auStack_38 [8];
  undefined1 auStack_28 [8];
  undefined4 uStack_20;
  undefined4 uStack_1c;
  undefined1 auStack_18 [8];
  int iStack_10;
  
  uStack_20 = 0x10178;
  iStack_10 = quadrant;
  clear_screen();
  puVar4 = auStack_28;
  __m68k_trap(0xa8a7);
  for (uStack_1c = 0x16; uStack_1c < 0x6e; uStack_1c = uStack_1c + 0x16) {
    *(undefined2 *)(puVar4 + -2) = 0;
    *(undefined2 *)(puVar4 + -4) = uStack_1c._2_2_;
    __m68k_trap(0xa893);
    *(undefined2 *)(puVar4 + -6) = 3;
    *(undefined2 *)(puVar4 + -8) = 0;
    __m68k_trap(0xa892);
    *(undefined2 *)(puVar4 + -10) = 0x6a;
    *(undefined2 *)(puVar4 + -0xc) = uStack_1c._2_2_;
    __m68k_trap(0xa893);
    *(undefined2 *)(puVar4 + -0xe) = 3;
    puVar1 = (undefined2 *)(puVar4 + -0x10);
    puVar4 = puVar4 + -0x10;
    *puVar1 = 0;
    __m68k_trap(0xa892);
  }
  for (uStack_1c = 0x16; uStack_1c < 0x6e; uStack_1c = uStack_1c + 0x16) {
    *(undefined2 *)(puVar4 + -2) = uStack_1c._2_2_;
    *(undefined2 *)(puVar4 + -4) = 0;
    __m68k_trap(0xa893);
    *(undefined2 *)(puVar4 + -6) = 0;
    *(undefined2 *)(puVar4 + -8) = 3;
    __m68k_trap(0xa892);
    *(undefined2 *)(puVar4 + -10) = uStack_1c._2_2_;
    *(undefined2 *)(puVar4 + -0xc) = 0x6a;
    __m68k_trap(0xa893);
    *(undefined2 *)(puVar4 + -0xe) = 0;
    puVar2 = (undefined2 *)(puVar4 + -0x10);
    puVar4 = puVar4 + -0x10;
    *puVar2 = 3;
    __m68k_trap(0xa892);
  }
  for (uStack_1c = 0; uStack_1c < 0xc; uStack_1c = uStack_1c + 1) {
    if (iStack_10 == a5_globals_model.chart_picture_ids[uStack_1c]) {
      *(undefined4 *)(puVar4 + -4) = 0;
      *(short *)(puVar4 + -6) = (short)iStack_10 + 400;
      __m68k_trap(0xa9bc);
      *(undefined4 *)(puVar4 + -6) = *(undefined4 *)(puVar4 + -6);
      *(undefined1 **)(puVar4 + -10) = auStack_18;
      __m68k_trap(0xa8f6);
      *(undefined1 **)(puVar4 + -0xe) = auStack_18;
      *(short *)(puVar4 + -0x10) =
           (short)(a5_globals_model.chart_picture_rects[uStack_1c].left -
                  a5_globals_model.chart_picture_rects[uStack_1c].right) / 6;
      *(short *)(puVar4 + -0x12) =
           (short)(a5_globals_model.chart_picture_rects[uStack_1c].top -
                  a5_globals_model.chart_picture_rects[uStack_1c].bottom) / 6;
      __m68k_trap(0xa8a9);
      *(undefined4 *)(puVar4 + -0x16) = 0x1000128;
      __m68k_trap(0xa89d);
      *(undefined1 **)(puVar4 + -0x1a) = auStack_18;
      __m68k_trap(0xa8b7);
      puVar3 = (undefined4 *)(puVar4 + -0x1e);
      puVar4 = puVar4 + -0x1e;
      *puVar3 = 0x1000120;
      __m68k_trap(0xa89d);
    }
  }
  return;
}



/* ---- CODE10.bin:0001035e redraw_all ---- */

// WARNING: Unknown calling convention

void redraw_all(GameState *game)

{
  __m68k_trap(0xa874);
  redraw_port(a5_globals_model.gauge_text_port,game);
  if (a5_globals_model.periscope_mode == true) {
    redraw_port(a5_globals_model.mini_chart_port,game);
    redraw_port(a5_globals_model.damage_port,game);
    redraw_port(a5_globals_model.periscope_port,game);
  }
  if (a5_globals_model.map_mode == true) {
    redraw_port(a5_globals_model.panel_port,game);
    redraw_port(a5_globals_model.chart_port,game);
  }
  if (a5_globals_model.map_mode == false && a5_globals_model.periscope_mode == false) {
    redraw_port(a5_globals_model.mini_chart_port,game);
    redraw_port(a5_globals_model.damage_port,game);
    redraw_port(a5_globals_model.view_port,game);
  }
  redraw_port(a5_globals_model.gauge_port,game);
  __m68k_trap(0xa873);
  return;
}



/* ---- CODE10.bin:00010414 redraw_port ---- */

// WARNING: Globals starting with '_' overlap smaller symbols at the same address
// WARNING: Unknown calling convention

void redraw_port(GrafPort *port,GameState *game)

{
  undefined1 *puVar1;
  GrafPort **ppGVar2;
  undefined1 *puVar3;
  int *piVar4;
  int *piVar5;
  undefined1 *puStack_3a;
  undefined2 uStack_36;
  undefined2 uStack_34;
  undefined2 uStack_32;
  undefined2 uStack_30;
  undefined2 uStack_2e;
  undefined2 uStack_2c;
  undefined2 uStack_2a;
  undefined1 *puStack_28;
  GrafPort *pGStack_24;
  int iStack_20;
  undefined1 auStack_1c [8];
  GrafPort *pGStack_14;
  GameState *pGStack_10;
  
  ppGVar2 = &pGStack_24;
  __m68k_trap(0xa873);
  pGStack_24 = port;
  pGStack_14 = port;
  pGStack_10 = game;
  if (port == a5_globals_model.gauge_text_port) {
    puStack_28 = auStack_1c;
    uStack_2a = 0;
    uStack_2c = 0;
    uStack_2e = 0xc4;
    uStack_30 = 0x6d;
    __m68k_trap(0xa8a7);
    uStack_32 = 0;
    __m68k_trap(0xa9bc);
    uStack_36 = 1;
    uStack_34 = 0;
    puStack_3a = auStack_1c;
    __m68k_trap(0xa8f6);
    radar_draw_scope(game);
    ppGVar2 = (GrafPort **)&puStack_3a;
  }
  if (pGStack_14 == a5_globals_model.mini_chart_port) {
    iStack_20 = (int)(short)((pGStack_10->sub).x10 / 5000 + 1) +
                (short)(3 - (pGStack_10->sub).y10 / 5000) * 5;
    *(undefined1 **)((int)ppGVar2 + -4) = &LAB_000104a2;
    draw_quadrant_chart(iStack_20);
  }
  puVar3 = (undefined1 *)ppGVar2;
  if (pGStack_14 == a5_globals_model.damage_port) {
    *(undefined1 **)((int)ppGVar2 + -4) = auStack_1c;
    *(undefined2 *)((int)ppGVar2 + -6) = 0;
    *(undefined2 *)((int)ppGVar2 + -8) = 0;
    *(undefined2 *)((int)ppGVar2 + -10) = 0xc9;
    *(undefined2 *)((int)ppGVar2 + -0xc) = 0x6d;
    __m68k_trap(0xa8a7);
    *(undefined4 *)((int)ppGVar2 + -0x10) = 0;
    *(undefined2 *)((int)ppGVar2 + -0x12) = 3;
    __m68k_trap(0xa9bc);
    *(undefined4 *)((int)ppGVar2 + -0x12) = *(undefined4 *)((int)ppGVar2 + -0x12);
    puVar3 = (undefined1 *)((int)ppGVar2 + -0x16);
    *(undefined1 **)((int)ppGVar2 + -0x16) = auStack_1c;
    __m68k_trap(0xa8f6);
    for (iStack_20 = 0; iStack_20 < 0xe; iStack_20 = iStack_20 + 1) {
      *(undefined4 *)((int)ppGVar2 + -0x1a) = 0x10508;
      draw_damage_panel(&pGStack_10->sub,(DamageSystem)iStack_20);
    }
  }
  if (pGStack_14 == a5_globals_model.periscope_port) {
    *(undefined1 **)(puVar3 + -4) = auStack_1c;
    *(undefined2 *)(puVar3 + -6) = 0;
    *(undefined2 *)(puVar3 + -8) = 0;
    *(undefined2 *)(puVar3 + -10) = 0x1fc;
    *(undefined2 *)(puVar3 + -0xc) = 0x6e;
    __m68k_trap(0xa8a7);
    *(undefined1 **)(puVar3 + -0x10) = auStack_1c;
    __m68k_trap(0xa87b);
    *(undefined1 **)(puVar3 + -0x14) = auStack_1c;
    *(undefined2 *)(puVar3 + -0x16) = 0;
    *(undefined2 *)(puVar3 + -0x18) = 0;
    *(undefined2 *)(puVar3 + -0x1a) = 0x47;
    *(undefined2 *)(puVar3 + -0x1c) = 0x6e;
    __m68k_trap(0xa8a7);
    *(undefined4 *)(puVar3 + -0x20) = 0;
    *(undefined2 *)(puVar3 + -0x22) = 4;
    __m68k_trap(0xa9bc);
    *(undefined4 *)(puVar3 + -0x22) = *(undefined4 *)(puVar3 + -0x22);
    *(undefined1 **)(puVar3 + -0x26) = auStack_1c;
    __m68k_trap(0xa8f6);
    *(undefined1 **)(puVar3 + -0x2a) = auStack_1c;
    *(undefined2 *)(puVar3 + -0x2c) = 0x1b5;
    *(undefined2 *)(puVar3 + -0x2e) = 0;
    *(undefined2 *)(puVar3 + -0x30) = 0x1fc;
    *(undefined2 *)(puVar3 + -0x32) = 0x6e;
    __m68k_trap(0xa8a7);
    *(undefined4 *)(puVar3 + -0x36) = 0;
    *(undefined2 *)(puVar3 + -0x38) = 5;
    __m68k_trap(0xa9bc);
    *(undefined4 *)(puVar3 + -0x38) = *(undefined4 *)(puVar3 + -0x38);
    *(undefined1 **)(puVar3 + -0x3c) = auStack_1c;
    __m68k_trap(0xa8f6);
    *(long *)(puVar3 + -0x40) = a5_globals_model.hit_region_handles[3];
    __m68k_trap(0xa879);
    *(undefined1 **)(puVar3 + -0x44) = &LAB_00010588;
    draw_view_background(pGStack_10);
    puVar3 = puVar3 + -0x40;
  }
  if (pGStack_14 == a5_globals_model.gauge_port) {
    *(undefined1 **)(puVar3 + -4) = auStack_1c;
    *(undefined2 *)(puVar3 + -6) = 0;
    *(undefined2 *)(puVar3 + -8) = 0;
    *(undefined2 *)(puVar3 + -10) = 0x154;
    *(undefined2 *)(puVar3 + -0xc) = 99;
    __m68k_trap(0xa8a7);
    *(undefined4 *)(puVar3 + -0x10) = 0;
    *(undefined2 *)(puVar3 + -0x12) = 6;
    __m68k_trap(0xa9bc);
    *(undefined4 *)(puVar3 + -0x12) = *(undefined4 *)(puVar3 + -0x12);
    *(undefined1 **)(puVar3 + -0x16) = auStack_1c;
    __m68k_trap(0xa8f6);
    *(undefined1 **)(puVar3 + -0x1a) = auStack_1c;
    *(undefined2 *)(puVar3 + -0x1c) = 0x154;
    *(undefined2 *)(puVar3 + -0x1e) = 0;
    *(undefined2 *)(puVar3 + -0x20) = 0x1fc;
    *(undefined2 *)(puVar3 + -0x22) = 99;
    __m68k_trap(0xa8a7);
    *(undefined4 *)(puVar3 + -0x26) = 0;
    *(undefined2 *)(puVar3 + -0x28) = 7;
    __m68k_trap(0xa9bc);
    *(undefined4 *)(puVar3 + -0x28) = *(undefined4 *)(puVar3 + -0x28);
    *(undefined1 **)(puVar3 + -0x2c) = auStack_1c;
    __m68k_trap(0xa8f6);
    *(undefined4 *)(puVar3 + -0x30) = 0x105ee;
    draw_control_panel(&pGStack_10->sub);
    puVar1 = puVar3 + -0x2c;
    if (a5_globals_model.game_status.damaged_systems[3] != SYSTEM_INTACT) {
      *(undefined1 **)(puVar3 + -0x30) = auStack_1c;
      *(undefined2 *)(puVar3 + -0x32) = 0x54;
      *(undefined2 *)(puVar3 + -0x34) = 0x10;
      *(undefined2 *)(puVar3 + -0x36) = 0x94;
      *(undefined2 *)(puVar3 + -0x38) = 0x50;
      __m68k_trap(0xa8a7);
      *(undefined4 *)(puVar3 + -0x3c) = 0;
      *(undefined2 *)(puVar3 + -0x3e) = 0x457;
      __m68k_trap(0xa9bc);
      *(undefined4 *)(puVar3 + -0x3e) = *(undefined4 *)(puVar3 + -0x3e);
      *(undefined1 **)(puVar3 + -0x42) = auStack_1c;
      __m68k_trap(0xa8f6);
      puVar1 = puVar3 + -0x42;
    }
    puVar3 = puVar1;
    if (a5_globals_model.game_status.damaged_systems[5] != SYSTEM_INTACT) {
      *(undefined1 **)(puVar3 + -4) = auStack_1c;
      *(undefined2 *)(puVar3 + -6) = 0x9d;
      *(undefined2 *)(puVar3 + -8) = 0x10;
      *(undefined2 *)(puVar3 + -10) = 0xdd;
      *(undefined2 *)(puVar3 + -0xc) = 0x50;
      __m68k_trap(0xa8a7);
      *(undefined4 *)(puVar3 + -0x10) = 0;
      *(undefined2 *)(puVar3 + -0x12) = 0x457;
      __m68k_trap(0xa9bc);
      *(undefined4 *)(puVar3 + -0x12) = *(undefined4 *)(puVar3 + -0x12);
      piVar4 = (int *)(puVar3 + -0x16);
      puVar3 = puVar3 + -0x16;
      *piVar4 = (int)auStack_1c;
      __m68k_trap(0xa8f6);
    }
    if (a5_globals_model.game_status.damaged_systems[4] != SYSTEM_INTACT) {
      *(undefined1 **)(puVar3 + -4) = auStack_1c;
      *(undefined2 *)(puVar3 + -6) = 0xb;
      *(undefined2 *)(puVar3 + -8) = 0x10;
      *(undefined2 *)(puVar3 + -10) = 0x4b;
      *(undefined2 *)(puVar3 + -0xc) = 0x50;
      __m68k_trap(0xa8a7);
      *(undefined4 *)(puVar3 + -0x10) = 0;
      *(undefined2 *)(puVar3 + -0x12) = 0x457;
      __m68k_trap(0xa9bc);
      *(undefined4 *)(puVar3 + -0x12) = *(undefined4 *)(puVar3 + -0x12);
      piVar5 = (int *)(puVar3 + -0x16);
      puVar3 = puVar3 + -0x16;
      *piVar5 = (int)auStack_1c;
      __m68k_trap(0xa8f6);
    }
  }
  if (pGStack_14 == a5_globals_model.chart_port) {
    *(undefined1 **)(puVar3 + -4) = &LAB_0001068e;
    draw_patrol_chart();
  }
  if (pGStack_14 == a5_globals_model.panel_port) {
    *(undefined1 **)(puVar3 + -4) = auStack_1c;
    *(undefined2 *)(puVar3 + -6) = 0;
    *(undefined2 *)(puVar3 + -8) = 0;
    *(undefined2 *)(puVar3 + -10) = 0xc4;
    *(undefined2 *)(puVar3 + -0xc) = 0x6e;
    __m68k_trap(0xa8a7);
    *(undefined4 *)(puVar3 + -0x10) = 0;
    *(undefined2 *)(puVar3 + -0x12) = 0x20;
    __m68k_trap(0xa9bc);
    *(undefined4 *)(puVar3 + -0x12) = *(undefined4 *)(puVar3 + -0x12);
    *(undefined1 **)(puVar3 + -0x16) = auStack_1c;
    __m68k_trap(0xa8f6);
    *(undefined1 **)(puVar3 + -0x1a) = &LAB_000106ce;
    draw_mine_control_panel(&pGStack_10->sub);
    puVar3 = puVar3 + -0x16;
  }
  if (pGStack_14 == a5_globals_model.view_port) {
    *(undefined1 **)(puVar3 + -4) = auStack_1c;
    *(undefined2 *)(puVar3 + -6) = 0;
    *(undefined2 *)(puVar3 + -8) = 0;
    *(undefined2 *)(puVar3 + -10) = 0x1fe;
    *(undefined2 *)(puVar3 + -0xc) = 0x45;
    __m68k_trap(0xa8a7);
    if (a5_globals_model.game_status.daytime == 0) {
      *(undefined1 **)(puVar3 + -0x10) = auStack_1c;
      *(undefined4 *)(puVar3 + -0x14) = 0x1000120;
      __m68k_trap(0xa8a5);
    }
    else {
      *(undefined1 **)(puVar3 + -0x10) = auStack_1c;
      *(undefined4 *)(puVar3 + -0x14) = 0x1000130;
      __m68k_trap(0xa8a5);
    }
    *(undefined1 **)(puVar3 + -0x18) = auStack_1c;
    *(undefined2 *)(puVar3 + -0x1a) = 0;
    *(undefined2 *)(puVar3 + -0x1c) = 0x45;
    *(undefined2 *)(puVar3 + -0x1e) = 0x1fe;
    *(undefined2 *)(puVar3 + -0x20) = 0x6e;
    __m68k_trap(0xa8a7);
    *(undefined1 **)(puVar3 + -0x24) = auStack_1c;
    *(undefined4 *)(puVar3 + -0x28) = 0x1000128;
    __m68k_trap(0xa8a5);
  }
  return;
}


