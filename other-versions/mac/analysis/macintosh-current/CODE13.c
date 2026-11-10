/*
 * Fresh Ghidra MCP export for CODE13.bin.
 * Evidence only: this is not yet reconstructed source code.
 * Language assertion: 68000:BE:32:Macintosh.
 */

/* ---- CODE13.bin:00010000 handle_content_click ---- */

// WARNING: Globals starting with '_' overlap smaller symbols at the same address
// WARNING: Unknown calling convention

void handle_content_click(GrafPort *window,GameState *game,EventRecord *event)

{
  bool bVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  code **ppcVar7;
  code *apcStack_40 [10];
  GrafPort *pGStack_18;
  GameState *pGStack_14;
  
  ppcVar7 = apcStack_40 + 10;
                    // A5 global: gauge_text_port
  pGStack_18 = window;
  pGStack_14 = game;
  if (window == a5_globals_model.gauge_text_port) {
    apcStack_40[9] = (code *)0x10020;
    sonar_report(game);
    ppcVar7 = apcStack_40 + 9;
    apcStack_40[9] = sonar_report;
    __m68k_trap(0xa9f1);
  }
                    // A5 global: mini_chart_port
  if (pGStack_18 == a5_globals_model.mini_chart_port) {
                    // A5 global: map_mode
    a5_globals_model.map_mode = true;
                    // A5 global: periscope_mode
    a5_globals_model.periscope_mode = false;
                    // A5 global: chart_port
    *(GrafPort **)((int)ppcVar7 + -4) = a5_globals_model.chart_port;
    __m68k_trap(0xa91f);
    puVar2 = (undefined4 *)((int)ppcVar7 + -8);
    ppcVar7 = (code **)((int)ppcVar7 + -8);
    *puVar2 = a5_globals_model.panel_port;
    __m68k_trap(0xa91f);
  }
                    // A5 global: damage_port
  if (pGStack_18 == a5_globals_model.damage_port) {
    *(undefined4 *)((int)ppcVar7 + -4) = 0x1005c;
    xo_report(pGStack_14);
    puVar3 = (undefined4 *)((int)ppcVar7 + -4);
    ppcVar7 = (code **)((int)ppcVar7 + -4);
    *puVar3 = xo_report;
    __m68k_trap(0xa9f1);
  }
                    // A5 global: periscope_port
  if ((pGStack_18 == a5_globals_model.periscope_port) && ((pGStack_14->sub).depth.value < 0x5dc)) {
    bVar1 = true;
  }
  else {
    bVar1 = false;
  }
  if (bVar1) {
                    // A5 global: periscope_mode
    a5_globals_model.periscope_mode = false;
                    // A5 global: map_mode
    a5_globals_model.map_mode = false;
    puVar4 = (undefined4 *)((int)ppcVar7 + -4);
    ppcVar7 = (code **)((int)ppcVar7 + -4);
                    // A5 global: view_port
    *puVar4 = a5_globals_model.view_port;
    __m68k_trap(0xa91f);
  }
                    // A5 global: view_port
  if (pGStack_18 == a5_globals_model.view_port) {
    puVar5 = (undefined4 *)((int)ppcVar7 + -4);
    ppcVar7 = (code **)((int)ppcVar7 + -4);
                    // A5 global: periscope_port
    *puVar5 = a5_globals_model.periscope_port;
    __m68k_trap(0xa91f);
    a5_globals_model.periscope_mode = true;
  }
                    // A5 global: chart_port
  if (pGStack_18 == a5_globals_model.chart_port) {
                    // A5 global: map_mode
    a5_globals_model.map_mode = false;
                    // A5 global: periscope_mode
    a5_globals_model.periscope_mode = true;
                    // A5 global: mini_chart_port
    *(GrafPort **)((int)ppcVar7 + -4) = a5_globals_model.mini_chart_port;
    __m68k_trap(0xa91f);
    *(GrafPort **)((int)ppcVar7 + -8) = a5_globals_model.damage_port;
    __m68k_trap(0xa91f);
    puVar6 = (undefined4 *)((int)ppcVar7 + -0xc);
    ppcVar7 = (code **)((int)ppcVar7 + -0xc);
    *puVar6 = a5_globals_model.periscope_port;
    __m68k_trap(0xa91f);
  }
                    // A5 global: panel_port
  if (pGStack_18 == a5_globals_model.panel_port) {
    *(undefined4 *)((int)ppcVar7 + -4) = 0x100fe;
    handle_mine_panel_click(&pGStack_14->sub,&event->where);
  }
                    // A5 global: gauge_port
  if (pGStack_18 == a5_globals_model.gauge_port) {
    *(undefined4 *)((int)ppcVar7 + -4) = 0x1011e;
    click_control_panel(pGStack_14,&event->where);
  }
  return;
}



/* ---- CODE13.bin:00010124 click_control_panel ---- */

// WARNING: Unknown calling convention

void click_control_panel(GameState *game,Point *point)

{
  char *pcVar1;
  Point **ppPVar2;
  int iStack_2a;
  undefined1 auStack_26 [4];
  undefined1 auStack_22 [2];
  Point *pPStack_20;
  int iStack_1c;
  int iStack_18;
  GameState *pGStack_14;
  Point *pPStack_10;
  
  ppPVar2 = &pPStack_20;
  __m68k_trap(0xa871);
  iStack_1c = -1;
  pPStack_20 = point;
  for (iStack_18 = 0; iStack_18 < 5; iStack_18 = iStack_18 + 1) {
    *(undefined1 *)((int)ppPVar2 + -2) = 0;
    *(Point *)((int)ppPVar2 + -6) = *point;
    pcVar1 = (char *)((int)ppPVar2 + -10);
    *(int *)((int)ppPVar2 + -10) = iStack_18 * 8 + 0x1000068;
    __m68k_trap(0xa8ad);
    ppPVar2 = (Point **)((int)ppPVar2 + -8);
    if (*pcVar1 != '\0') {
      iStack_1c = iStack_18;
    }
  }
  pGStack_14 = game;
  pPStack_10 = point;
  if (iStack_1c == 0) {
    *(undefined4 *)((int)ppPVar2 + -4) = 0x101a6;
    handle_torpedo_panel_click(&game->sub,point);
  }
  else if (iStack_1c == 1) {
    *(undefined4 *)((int)ppPVar2 + -4) = 0x101be;
    set_throttle_from_click(&(game->sub).throttle,point);
  }
  else if (iStack_1c == 2) {
    *(undefined4 *)((int)ppPVar2 + -4) = 0x101d6;
    click_rudder_planes(&game->sub,point);
  }
  else if (iStack_1c == 3) {
    *(undefined4 *)((int)ppPVar2 + -4) = 0x101e6;
    handle_periscope_control_click(game,point);
  }
  else if (iStack_1c == 4) {
    *(undefined4 *)((int)ppPVar2 + -4) = 0x101fe;
    click_power_buttons(&game->sub,point);
  }
  return;
}



/* ---- CODE13.bin:00010234 handle_torpedo_panel_click ---- */

// WARNING: Globals starting with '_' overlap smaller symbols at the same address
// WARNING: Unknown calling convention

void handle_torpedo_panel_click(Sub *sub,Point *point)

{
  short sVar1;
  short sVar2;
  bool bVar3;
  ulong uVar4;
  short sVar5;
  Rect *pRVar6;
  int extraout_A0;
  int extraout_A0_00;
  int extraout_A0_01;
  int extraout_A0_02;
  undefined2 *puVar7;
  undefined1 *puVar8;
  char *pcVar9;
  bool bVar10;
  undefined2 uStack_28;
  char cStack_26;
  undefined1 uStack_25;
  undefined2 uStack_24;
  Point PStack_22;
  undefined1 uStack_1e;
  byte bStack_1c;
  byte bStack_1a;
  TubePanel *pTStack_18;
  Sub *pSStack_14;
  Point *pPStack_10;
  
  pTStack_18 = &sub->tube_panel;
  uStack_1e = 0;
  PStack_22 = *point;
  pRVar6 = &(sub->tube_panel).stern_door_lamp;
  cStack_26 = (char)((uint)pRVar6 >> 0x18);
  uStack_25 = (undefined1)((uint)pRVar6 >> 0x10);
  uStack_24 = SUB42(pRVar6,0);
  __m68k_trap(0xa8ad);
  puVar7 = &uStack_24;
  if ((cStack_26 == '\0') || (a5_globals_model.game_status.damaged_systems[7] != SYSTEM_INTACT)) {
    bVar3 = false;
  }
  else {
    bVar3 = true;
  }
  pSStack_14 = sub;
  pPStack_10 = point;
  if (bVar3) {
    pTStack_18->stern_open = -(pTStack_18->stern_open == DOORS_CLOSED);
    pRVar6 = &(sub->tube_panel).stern_door_lamp;
    uStack_28 = (undefined2)((uint)pRVar6 >> 0x10);
    cStack_26 = (char)((uint)pRVar6 >> 8);
    uStack_25 = SUB41(pRVar6,0);
    __m68k_trap(0xa8ba);
    play_sound(&snd_torpedo_door.header,true);
    puVar7 = &uStack_28;
  }
  *(undefined1 *)((int)puVar7 + -2) = 0;
  *(Point *)((int)puVar7 + -6) = *pPStack_10;
  *(Rect **)((int)puVar7 + -10) = &pTStack_18->bow_door_lamp;
  __m68k_trap(0xa8ad);
  puVar8 = (undefined1 *)((int)puVar7 + -8);
  if ((*(char *)((int)puVar7 + -10) == '\0') ||
     (a5_globals_model.game_status.damaged_systems[6] != SYSTEM_INTACT)) {
    bVar3 = false;
  }
  else {
    bVar3 = true;
  }
  if (bVar3) {
    pTStack_18->bow_open = -(pTStack_18->bow_open == DOORS_CLOSED);
    *(Rect **)((int)puVar7 + -0xc) = &pTStack_18->bow_door_lamp;
    __m68k_trap(0xa8ba);
    *(undefined1 **)((int)puVar7 + -0x10) = &LAB_0001030a;
    play_sound(&snd_torpedo_door.header,true);
    puVar8 = (undefined1 *)((int)puVar7 + -0xc);
  }
  if (5999 < (pSStack_14->depth).value) {
    return;
  }
  bStack_1a = 0;
  for (bStack_1c = 1; (char)bStack_1c < '\v'; bStack_1c = bStack_1c + 1) {
    puVar8[-2] = 0;
    *(Point *)(puVar8 + -6) = *pPStack_10;
    *(undefined4 *)(puVar8 + -10) = 0x10364;
    uVar4 = LMULU((uint)bStack_1c,0x26);
    pcVar9 = puVar8 + -10;
    *(ulong *)(puVar8 + -10) = uVar4 + extraout_A0 + 0x20;
    __m68k_trap(0xa8ad);
    puVar8 = puVar8 + -8;
    if (*pcVar9 != '\0') {
      bStack_1a = bStack_1c;
    }
  }
  if (bStack_1a == 0) {
    return;
  }
  *(undefined4 *)(puVar8 + -4) = 0x103a6;
  uVar4 = LMULU((uint)bStack_1a,0x26);
  if (*(int *)(uVar4 + extraout_A0_00 + 0x14) < 1) {
    if ((pTStack_18->bow_open == DOORS_OPEN) && ('\x06' < (char)bStack_1a)) {
      bVar3 = true;
    }
    else {
      bVar3 = false;
    }
    bVar10 = false;
    if (!bVar3) {
      if ((pTStack_18->stern_open == DOORS_OPEN) && ((char)bStack_1a < '\a')) {
        bVar10 = true;
      }
      else {
        bVar10 = false;
      }
      bVar10 = !bVar10;
    }
    if (!bVar10) {
      bVar3 = true;
      goto LAB_000103f4;
    }
  }
  bVar3 = false;
LAB_000103f4:
  if (bVar3) {
    *(undefined4 *)(puVar8 + -4) = 0x10416;
    uVar4 = LMULU((uint)bStack_1a,0x26);
    if (*(char *)(uVar4 + extraout_A0_01 + 7) == '\0') {
      if (0 < pTStack_18->torpedoes) {
        *(undefined4 *)(puVar8 + -4) = 0x10486;
        launch_torpedo(pSStack_14,(short)(char)bStack_1a);
        *(undefined1 **)(puVar8 + -4) = &LAB_00010496;
        play_sound(&snd_torpedo_launch.header,true);
      }
    }
    else {
      sVar5 = (short)(char)bStack_1a;
      sVar1 = pSStack_14->y10;
      sVar2 = pSStack_14->x10;
      *(undefined4 *)(puVar8 + -4) = 0x10458;
      uVar4 = LMULU((uint)bStack_1a,0x26);
      *(undefined4 *)(puVar8 + -4) = 0x10466;
      lay_mine((TubeSlot *)(uVar4 + extraout_A0_02 + 6),pSStack_14,(int)sVar2,(int)sVar1,(int)sVar5)
      ;
    }
  }
  return;
}



/* ---- CODE13.bin:0001049c handle_periscope_control_click ---- */

// WARNING: Globals starting with '_' overlap smaller symbols at the same address
// WARNING: Unknown calling convention

void handle_periscope_control_click(GameState *game,Point *point)

{
  undefined2 *puVar1;
  undefined1 *puVar2;
  bool bVar3;
  char cStack_2e;
  undefined2 uStack_2c;
  Point PStack_2a;
  undefined1 uStack_26;
  undefined1 auStack_24 [8];
  undefined4 uStack_1c;
  Periscope *pPStack_18;
  GameState *pGStack_14;
  Point *pPStack_10;
  
  pPStack_18 = &(game->sub).periscope;
  uStack_26 = 0;
  PStack_2a = *point;
  cStack_2e = (char)((uint)pPStack_18 >> 0x18);
  uStack_2c = SUB42(pPStack_18,0);
  __m68k_trap(0xa8ad);
  if ((cStack_2e == '\0') || (a5_globals_model.game_status.damaged_systems[0] != SYSTEM_INTACT)) {
    bVar3 = false;
  }
  else {
    bVar3 = true;
  }
  pGStack_14 = game;
  pPStack_10 = point;
  if (bVar3) {
    (game->sub).periscope.up = -((game->sub).periscope.up == PERISCOPE_DOWN);
    draw_periscope_lamp(pPStack_18);
    draw_view_background(pGStack_14);
  }
  else {
    puVar1 = &uStack_2c;
    for (uStack_1c = 0; uStack_1c < 4; uStack_1c = uStack_1c + 1) {
      *(undefined1 *)((int)puVar1 + -2) = 0;
      *(Point *)((int)puVar1 + -6) = *pPStack_10;
      *(long *)((int)puVar1 + -10) = a5_globals_model.hit_region_handles[uStack_1c + 8];
      __m68k_trap(0xa8e8);
      puVar2 = (undefined1 *)((int)puVar1 + -8);
      bVar3 = *(char *)((int)puVar1 + -10) == '\0';
      if (!bVar3) {
        bVar3 = (short)(char)pPStack_18->direction == uStack_1c;
      }
      if (!bVar3) {
        pPStack_18->direction = (PeriscopeDirection)uStack_1c;
        *(undefined4 *)((int)puVar1 + -0xc) = 0x1056a;
        draw_periscope_direction_indicator(pPStack_18);
        if (a5_globals_model.periscope_mode != false) {
          *(undefined1 **)((int)puVar1 + -0xc) = &LAB_0001057a;
          draw_view_background(pGStack_14);
        }
        puVar2 = (undefined1 *)((int)puVar1 + -8);
        if (a5_globals_model.periscope_mode == false && a5_globals_model.map_mode == false) {
          *(GrafPort **)((int)puVar1 + -0xc) = a5_globals_model.view_port;
          __m68k_trap(0xa873);
          *(undefined1 **)((int)puVar1 + -0x10) = auStack_24;
          *(undefined2 *)((int)puVar1 + -0x12) = 0;
          *(undefined2 *)((int)puVar1 + -0x14) = 0;
          *(undefined2 *)((int)puVar1 + -0x16) = 0x1fe;
          *(undefined2 *)((int)puVar1 + -0x18) = 0x45;
          __m68k_trap(0xa8a7);
          *(undefined1 **)((int)puVar1 + -0x1c) = auStack_24;
          puVar2 = (undefined1 *)((int)puVar1 + -0x20);
          *(undefined4 *)((int)puVar1 + -0x20) = 0x1000130;
          __m68k_trap(0xa8a5);
        }
      }
      puVar1 = (undefined2 *)puVar2;
    }
  }
  return;
}



/* ---- CODE13.bin:000105b4 click_power_buttons ---- */

// WARNING: Globals starting with '_' overlap smaller symbols at the same address
// WARNING: Unknown calling convention

void click_power_buttons(Sub *sub,Point *point)

{
  int iVar1;
  int iVar2;
  int iVar3;
  short sVar4;
  bool bVar5;
  
  sVar4 = (short)(point->v + -0x2f) / 0xc;
  if (sVar4 == 2) {
                    // A5 global: sub_settings_diesel_depth
    iVar2 = (short)a5_globals_model.sub_settings.diesel_depth * 1000 + 100;
    iVar1 = (sub->depth).value;
    iVar3 = iVar2 - iVar1;
    bVar5 = iVar2 == iVar1;
    if (iVar2 > iVar1) {
      iVar3 = (sub->fuel).value;
      bVar5 = (sub->fuel).value == 0;
    }
                    // A5 global: game_status_damaged_systems_11
    if ((bVar5 || (iVar2 <= iVar1 && SBORROW4(iVar2,iVar1)) != iVar3 < 0) ||
       (a5_globals_model.game_status.damaged_systems[0xb] != SYSTEM_INTACT)) {
      bVar5 = false;
    }
    else {
      bVar5 = true;
    }
    if (bVar5) {
      (sub->power).mode = PROP_DIESEL;
                    // A5 global: game_status_damaged_systems_10
      if (((sub->battery).value < 1000000) &&
         (a5_globals_model.game_status.damaged_systems[10] == SYSTEM_INTACT)) {
        bVar5 = true;
      }
      else {
        bVar5 = false;
      }
      if (bVar5) {
        (sub->power_flash).kind = FLASH_ON;
        flash_button(&sub->power_flash);
      }
    }
  }
  else if (sVar4 == 0) {
                    // A5 global: game_status_damaged_systems_10
    if (((sub->battery).value < 1) ||
       (a5_globals_model.game_status.damaged_systems[10] != SYSTEM_INTACT)) {
      bVar5 = false;
    }
    else {
      bVar5 = true;
    }
    if (bVar5) {
      (sub->power).mode = PROP_ELECTRIC;
      (sub->power_flash).kind = FLASH_OFF;
      flash_button(&sub->power_flash);
    }
  }
  else if (sVar4 == 1) {
    (sub->power).mode = PROP_OFF;
    (sub->power_flash).kind = FLASH_OFF;
    flash_button(&sub->power_flash);
  }
  draw_power_buttons(&sub->power);
  return;
}



/* ---- CODE13.bin:00010702 handle_mine_panel_click ---- */

// WARNING: Globals starting with '_' overlap smaller symbols at the same address
// WARNING: Unknown calling convention

void handle_mine_panel_click(Sub *sub,Point *point)

{
  int *piVar1;
  long lVar2;
  int extraout_A0;
  int extraout_A0_00;
  int extraout_A0_01;
  int extraout_A0_02;
  int extraout_A0_03;
  int extraout_A0_04;
  int extraout_A0_05;
  int extraout_A0_06;
  char *pcVar3;
  Point **ppPVar4;
  char acStack_32 [4];
  undefined1 auStack_2e [4];
  undefined1 auStack_2a [2];
  Point *pPStack_28;
  GrafPort *pGStack_24;
  int iStack_20;
  Sub *pSStack_1c;
  int iStack_18;
  Sub *pSStack_14;
  Point *pPStack_10;
  
  iStack_18 = 0;
                    // A5 global: panel_port
  pGStack_24 = a5_globals_model.panel_port;
  __m68k_trap(0xa873);
  ppPVar4 = &pPStack_28;
  __m68k_trap(0xa871);
  pPStack_28 = point;
  for (iStack_20 = 1; iStack_20 < 6; iStack_20 = iStack_20 + 1) {
    *(undefined1 *)((int)ppPVar4 + -2) = 0;
    *(Point *)((int)ppPVar4 + -6) = *point;
    pcVar3 = (char *)((int)ppPVar4 + -10);
    *(byte **)((int)ppPVar4 + -10) = sub->padding_002 + iStack_20 * 8;
    __m68k_trap(0xa8ad);
    ppPVar4 = (Point **)((int)ppPVar4 + -8);
    if (*pcVar3 != '\0') {
      iStack_18 = iStack_20;
    }
  }
  pSStack_1c = sub;
  pSStack_14 = sub;
  pPStack_10 = point;
  if (iStack_18 == 1) {
    if (sub->selected_tube < 10) {
      sub->selected_tube = sub->selected_tube + 1;
      *(undefined1 **)((int)ppPVar4 + -4) = &LAB_000107a2;
      draw_mine_control_panel(sub);
    }
  }
  else if (iStack_18 == 2) {
    if (1 < sub->selected_tube) {
      sub->selected_tube = sub->selected_tube + -1;
      *(undefined1 **)((int)ppPVar4 + -4) = &LAB_000107c6;
      draw_mine_control_panel(sub);
    }
  }
  else if (iStack_18 == 3) {
    lVar2 = sub->selected_tube;
    *(undefined4 *)((int)ppPVar4 + -4) = 0x107e0;
    lVar2 = LMULS(lVar2,0x26);
    if (*(int *)(lVar2 + extraout_A0 + 0xea) < 10) {
      lVar2 = pSStack_1c->selected_tube;
      *(undefined4 *)((int)ppPVar4 + -4) = 0x10804;
      lVar2 = LMULS(lVar2,0x26);
      piVar1 = (int *)(lVar2 + extraout_A0_00 + 0xea);
      *piVar1 = *piVar1 + 1;
      *(undefined1 **)((int)ppPVar4 + -4) = &LAB_00010812;
      draw_mine_control_panel(pSStack_14);
    }
  }
  else if (iStack_18 == 4) {
    lVar2 = sub->selected_tube;
    *(undefined4 *)((int)ppPVar4 + -4) = 0x1082c;
    lVar2 = LMULS(lVar2,0x26);
    if (1 < *(int *)(lVar2 + extraout_A0_01 + 0xea)) {
      lVar2 = pSStack_1c->selected_tube;
      *(undefined4 *)((int)ppPVar4 + -4) = 0x10850;
      lVar2 = LMULS(lVar2,0x26);
      piVar1 = (int *)(lVar2 + extraout_A0_02 + 0xea);
      *piVar1 = *piVar1 + -1;
      *(undefined1 **)((int)ppPVar4 + -4) = &LAB_0001085e;
      draw_mine_control_panel(pSStack_14);
    }
  }
  else if (iStack_18 == 5) {
    lVar2 = sub->selected_tube;
    *(undefined4 *)((int)ppPVar4 + -4) = 0x10878;
    lVar2 = LMULS(lVar2,0x26);
    if (*(int *)(lVar2 + extraout_A0_03 + 0xf2) < 1) {
      lVar2 = pSStack_1c->selected_tube;
      *(undefined4 *)((int)ppPVar4 + -4) = 0x10898;
      lVar2 = LMULS(lVar2,0x26);
      if (*(char *)(lVar2 + extraout_A0_04 + 0xe5) == -1) {
        lVar2 = pSStack_1c->selected_tube;
        *(undefined4 *)((int)ppPVar4 + -4) = 0x108ba;
        lVar2 = LMULS(lVar2,0x26);
        *(undefined1 *)(lVar2 + extraout_A0_05 + 0xe5) = 0;
        pSStack_1c->mines = pSStack_1c->mines + 1;
      }
      else if (0 < pSStack_1c->mines) {
        lVar2 = pSStack_1c->selected_tube;
        *(undefined4 *)((int)ppPVar4 + -4) = 0x108ea;
        lVar2 = LMULS(lVar2,0x26);
        *(undefined1 *)(lVar2 + extraout_A0_06 + 0xe5) = 0xff;
        pSStack_1c->mines = pSStack_1c->mines + -1;
      }
      lVar2 = pSStack_1c->selected_tube;
      *(undefined4 *)((int)ppPVar4 + -4) = 0x10910;
      draw_tube_button(&pSStack_14->tube_panel,(short)lVar2);
      *(undefined4 *)((int)ppPVar4 + -4) = 0x10918;
      draw_mine_control_panel(pSStack_14);
      *(undefined1 **)((int)ppPVar4 + -4) = &LAB_00010920;
      draw_mines_left(pSStack_1c);
    }
  }
  return;
}



/* ---- CODE13.bin:00010960 click_rudder_planes ---- */

// WARNING: Globals starting with '_' overlap smaller symbols at the same address
// WARNING: Unknown calling convention

void click_rudder_planes(Sub *sub,Point *point)

{
  bool bVar1;
  Helm *pHVar2;
  Sub **ppSVar3;
  undefined1 *puVar4;
  undefined1 auStack_40 [6];
  Point PStack_3a;
  char acStack_36 [18];
  undefined2 uStack_24;
  short sStack_22;
  short sStack_20;
  char cStack_1e;
  undefined1 uStack_1d;
  undefined2 uStack_1c;
  Point PStack_1a;
  undefined1 uStack_16;
  Sub *pSStack_14;
  Point *pPStack_10;
  
  pSStack_14 = sub;
  pPStack_10 = point;
                    // A5 global: game_status_damaged_systems_13
  ppSVar3 = &pSStack_14;
  if (a5_globals_model.game_status.damaged_systems[0xd] == SYSTEM_INTACT) {
    uStack_16 = 0;
    PStack_1a = *point;
                    // A5 global: hit_region_handles_6
    cStack_1e = (char)((uint)a5_globals_model.hit_region_handles[6] >> 0x18);
    uStack_1d = (undefined1)((uint)a5_globals_model.hit_region_handles[6] >> 0x10);
    uStack_1c = (undefined2)a5_globals_model.hit_region_handles[6];
    __m68k_trap(0xa8e8);
    if ((cStack_1e == '\0') || ((sub->depth).value < 1)) {
      bVar1 = false;
    }
    else {
      bVar1 = true;
    }
    if (bVar1) {
      (sub->helm).dive_planes = PLANES_UP;
      sStack_20 = 1;
      cStack_1e = 9;
      uStack_1d = 0xba;
      draw_helm_buttons(&sub->helm);
    }
    cStack_1e = 0;
    sStack_22 = (*pPStack_10).v;
    sStack_20 = (*pPStack_10).h;
    acStack_36[0x10] = (char)((uint)a5_globals_model.hit_region_handles[7] >> 0x18);
    uStack_24 = (undefined2)a5_globals_model.hit_region_handles[7];
    __m68k_trap(0xa8e8);
    ppSVar3 = (Sub **)&uStack_24;
    if ((acStack_36[0x10] != '\0') &&
       (ppSVar3 = (Sub **)&uStack_24, a5_globals_model.game_status.aground == false)) {
      (pSStack_14->helm).dive_planes = PLANES_DOWN;
      draw_helm_buttons(&pSStack_14->helm);
      ppSVar3 = (Sub **)&uStack_24;
      if ((pSStack_14->depth).value < 1000) {
        play_sound(&snd_dive_warning.header,true);
        ppSVar3 = (Sub **)&uStack_24;
      }
    }
  }
                    // A5 global: game_status_damaged_systems_12
  puVar4 = (undefined1 *)ppSVar3;
  if (a5_globals_model.game_status.damaged_systems[0xc] == SYSTEM_INTACT) {
    *(undefined1 *)((int)ppSVar3 + -2) = 0;
    *(Point *)((int)ppSVar3 + -6) = *pPStack_10;
                    // A5 global: hit_region_handles_4
    *(long *)((int)ppSVar3 + -10) = a5_globals_model.hit_region_handles[4];
    __m68k_trap(0xa8e8);
    if (*(char *)((int)ppSVar3 + -10) != '\0') {
      (pSStack_14->helm).rudder = RUDDER_LEFT;
      pHVar2 = &pSStack_14->helm;
      *(undefined1 **)((int)ppSVar3 + -0xc) = &LAB_00010a4a;
      draw_helm_buttons(pHVar2);
    }
    *(undefined1 *)((int)ppSVar3 + -10) = 0;
    *(Point *)((int)ppSVar3 + -0xe) = *pPStack_10;
    *(long *)((int)ppSVar3 + -0x12) = a5_globals_model.hit_region_handles[5];
    __m68k_trap(0xa8e8);
    puVar4 = (undefined1 *)((int)ppSVar3 + -0x10);
    if (*(char *)((int)ppSVar3 + -0x12) != '\0') {
      (pSStack_14->helm).rudder = RUDDER_RIGHT;
      *(undefined4 *)((int)ppSVar3 + -0x14) = 0x10a7a;
      draw_helm_buttons(&pSStack_14->helm);
      puVar4 = (undefined1 *)((int)ppSVar3 + -0x10);
    }
  }
  puVar4[-2] = 0;
  *(Point *)(puVar4 + -6) = *pPStack_10;
  *(Rect **)(puVar4 + -10) = &(pSStack_14->helm).centered_lamp;
  __m68k_trap(0xa8ad);
  if (puVar4[-10] != '\0') {
    if (a5_globals_model.game_status.damaged_systems[0xc] == SYSTEM_INTACT) {
      (pSStack_14->helm).rudder = RUDDER_CENTRE;
    }
    if (a5_globals_model.game_status.damaged_systems[0xd] == SYSTEM_INTACT) {
      (pSStack_14->helm).dive_planes = PLANES_CENTRE;
    }
    pHVar2 = &pSStack_14->helm;
    *(undefined1 **)(puVar4 + -0xc) = &LAB_00010ac8;
    draw_helm_buttons(pHVar2);
  }
  return;
}



/* ---- CODE13.bin:00010ace set_throttle_from_click ---- */

// WARNING: Globals starting with '_' overlap smaller symbols at the same address
// WARNING: Unknown calling convention

void set_throttle_from_click(Throttle *throttle,Point *point)

{
  throttle->setting = 4 - (char)((int)(short)(point->v + -0x15) / 9);
  if (throttle->setting != throttle->shown) {
    __m68k_trap(0xa8a7);
    __m68k_trap(0xa9bc);
    __m68k_trap(0xa8f6);
    draw_throttle_knob(throttle);
    throttle->shown = throttle->setting;
  }
  return;
}


