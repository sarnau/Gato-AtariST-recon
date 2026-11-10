/*
 * Fresh Ghidra MCP export for CODE13.bin.
 * Evidence only: this is not yet reconstructed source code.
 * Language assertion: 68000:BE:32:Macintosh.
 */

/* ---- CODE13.bin:00010000 handle_content_click ---- */

// WARNING: Unknown calling convention

void handle_content_click(void *window,GameState *game,EventRecord *event)

{
  bool bVar1;
  long *plVar2;
  undefined4 *puVar3;
  long *plVar4;
  long *plVar5;
  long *plVar6;
  void **ppvVar7;
  long alStack_40 [10];
  void *pvStack_18;
  GameState *pGStack_14;
  
  ppvVar7 = &pvStack_18;
                    // A5 global: gauge_text_port
  pvStack_18 = window;
  pGStack_14 = game;
  if (window == (void *)a5_globals_model.gauge_text_port) {
    alStack_40[9] = 0x10020;
    (*pcRam01001992)();
    ppvVar7 = (void **)(alStack_40 + 9);
    alStack_40[9] = 0x1001992;
    __m68k_trap(0xa9f1);
  }
                    // A5 global: mini_chart_port
  if (pvStack_18 == (void *)a5_globals_model.mini_chart_port) {
                    // A5 global: map_mode
    a5_globals_model.map_mode = true;
                    // A5 global: periscope_mode
    a5_globals_model.periscope_mode = false;
                    // A5 global: chart_port
    *(long *)((int)ppvVar7 + -4) = a5_globals_model.chart_port;
    __m68k_trap(0xa91f);
    plVar2 = (long *)((int)ppvVar7 + -8);
    ppvVar7 = (void **)((int)ppvVar7 + -8);
    *plVar2 = a5_globals_model.panel_port;
    __m68k_trap(0xa91f);
  }
                    // A5 global: damage_port
  if (pvStack_18 == (void *)a5_globals_model.damage_port) {
    *(undefined4 *)((int)ppvVar7 + -4) = 0x1005c;
    (*pcRam0100199a)();
    puVar3 = (undefined4 *)((int)ppvVar7 + -4);
    ppvVar7 = (void **)((int)ppvVar7 + -4);
    *puVar3 = 0x100199a;
    __m68k_trap(0xa9f1);
  }
                    // A5 global: periscope_port
  if ((pvStack_18 == (void *)a5_globals_model.periscope_port) &&
     ((pGStack_14->sub).depth.value < 0x5dc)) {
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
    plVar4 = (long *)((int)ppvVar7 + -4);
    ppvVar7 = (void **)((int)ppvVar7 + -4);
                    // A5 global: view_port
    *plVar4 = a5_globals_model.view_port;
    __m68k_trap(0xa91f);
  }
                    // A5 global: view_port
  if (pvStack_18 == (void *)a5_globals_model.view_port) {
    plVar5 = (long *)((int)ppvVar7 + -4);
    ppvVar7 = (void **)((int)ppvVar7 + -4);
                    // A5 global: periscope_port
    *plVar5 = a5_globals_model.periscope_port;
    __m68k_trap(0xa91f);
    a5_globals_model.periscope_mode = true;
  }
                    // A5 global: chart_port
  if (pvStack_18 == (void *)a5_globals_model.chart_port) {
                    // A5 global: map_mode
    a5_globals_model.map_mode = false;
                    // A5 global: periscope_mode
    a5_globals_model.periscope_mode = true;
                    // A5 global: mini_chart_port
    *(long *)((int)ppvVar7 + -4) = a5_globals_model.mini_chart_port;
    __m68k_trap(0xa91f);
    *(long *)((int)ppvVar7 + -8) = a5_globals_model.damage_port;
    __m68k_trap(0xa91f);
    plVar6 = (long *)((int)ppvVar7 + -0xc);
    ppvVar7 = (void **)((int)ppvVar7 + -0xc);
    *plVar6 = a5_globals_model.periscope_port;
    __m68k_trap(0xa91f);
  }
                    // A5 global: panel_port
  if (pvStack_18 == (void *)a5_globals_model.panel_port) {
    *(undefined4 *)((int)ppvVar7 + -4) = 0x100fe;
    handle_mine_panel_click(&pGStack_14->sub,&event->where);
  }
                    // A5 global: gauge_port
  if (pvStack_18 == (void *)a5_globals_model.gauge_port) {
    *(undefined4 *)((int)ppvVar7 + -4) = 0x1011e;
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

// WARNING: Unknown calling convention

void handle_torpedo_panel_click(Sub *sub,Point *point)

{
  bool bVar1;
  int extraout_D1;
  int extraout_D1_00;
  int extraout_D1_01;
  Rect *pRVar2;
  int extraout_A0;
  int extraout_A0_00;
  int extraout_A0_01;
  undefined2 *puVar3;
  undefined1 *puVar4;
  char *pcVar5;
  bool bVar6;
  undefined2 uStack_28;
  char cStack_26;
  undefined1 uStack_25;
  undefined2 uStack_24;
  Point PStack_22;
  undefined1 uStack_1e;
  char cStack_1c;
  char cStack_1a;
  TubePanel *pTStack_18;
  Sub *pSStack_14;
  Point *pPStack_10;
  
  pTStack_18 = &sub->tube_panel;
  uStack_1e = 0;
  PStack_22 = *point;
  pRVar2 = &(sub->tube_panel).stern_door_lamp;
  cStack_26 = (char)((uint)pRVar2 >> 0x18);
  uStack_25 = (undefined1)((uint)pRVar2 >> 0x10);
  uStack_24 = SUB42(pRVar2,0);
  __m68k_trap(0xa8ad);
  puVar3 = &uStack_24;
  if ((cStack_26 == '\0') || (a5_globals_model.game_status.damaged_systems[7] != SYSTEM_INTACT)) {
    bVar1 = false;
  }
  else {
    bVar1 = true;
  }
  pSStack_14 = sub;
  pPStack_10 = point;
  if (bVar1) {
    pTStack_18->stern_open = -(pTStack_18->stern_open == DOORS_CLOSED);
    pRVar2 = &(sub->tube_panel).stern_door_lamp;
    uStack_28 = (undefined2)((uint)pRVar2 >> 0x10);
    cStack_26 = (char)((uint)pRVar2 >> 8);
    uStack_25 = SUB41(pRVar2,0);
    __m68k_trap(0xa8ba);
    (*pcRam010016ca)();
    puVar3 = &uStack_28;
  }
  *(undefined1 *)((int)puVar3 + -2) = 0;
  *(Point *)((int)puVar3 + -6) = *pPStack_10;
  *(Rect **)((int)puVar3 + -10) = &pTStack_18->bow_door_lamp;
  __m68k_trap(0xa8ad);
  puVar4 = (undefined1 *)((int)puVar3 + -8);
  if ((*(char *)((int)puVar3 + -10) == '\0') ||
     (a5_globals_model.game_status.damaged_systems[6] != SYSTEM_INTACT)) {
    bVar1 = false;
  }
  else {
    bVar1 = true;
  }
  if (bVar1) {
    pTStack_18->bow_open = -(pTStack_18->bow_open == DOORS_CLOSED);
    *(Rect **)((int)puVar3 + -0xc) = &pTStack_18->bow_door_lamp;
    __m68k_trap(0xa8ba);
    *(undefined1 **)((int)puVar3 + -0x10) = &LAB_0001030a;
    (*pcRam010016ca)();
    puVar4 = (undefined1 *)((int)puVar3 + -0xc);
  }
  if (5999 < (pSStack_14->depth).value) {
    return;
  }
  cStack_1a = '\0';
  for (cStack_1c = '\x01'; cStack_1c < '\v'; cStack_1c = cStack_1c + '\x01') {
    puVar4[-2] = 0;
    *(Point *)(puVar4 + -6) = *pPStack_10;
    *(undefined4 *)(puVar4 + -10) = 0x10364;
    (*pcRam010016fa)();
    pcVar5 = puVar4 + -10;
    *(int *)(puVar4 + -10) = extraout_D1 + extraout_A0 + 0x20;
    __m68k_trap(0xa8ad);
    puVar4 = puVar4 + -8;
    if (*pcVar5 != '\0') {
      cStack_1a = cStack_1c;
    }
  }
  if (cStack_1a == '\0') {
    return;
  }
  *(undefined4 *)(puVar4 + -4) = 0x103a6;
  (*pcRam010016fa)();
  if (*(int *)(extraout_D1_00 + extraout_A0_00 + 0x14) < 1) {
    if ((pTStack_18->bow_open == DOORS_OPEN) && ('\x06' < cStack_1a)) {
      bVar1 = true;
    }
    else {
      bVar1 = false;
    }
    bVar6 = false;
    if (!bVar1) {
      if ((pTStack_18->stern_open == DOORS_OPEN) && (cStack_1a < '\a')) {
        bVar6 = true;
      }
      else {
        bVar6 = false;
      }
      bVar6 = !bVar6;
    }
    if (!bVar6) {
      bVar1 = true;
      goto LAB_000103f4;
    }
  }
  bVar1 = false;
LAB_000103f4:
  if (bVar1) {
    *(undefined4 *)(puVar4 + -4) = 0x10416;
    (*pcRam010016fa)();
    if (*(char *)(extraout_D1_01 + extraout_A0_01 + 7) == '\0') {
      if (0 < pTStack_18->torpedoes) {
        *(undefined4 *)(puVar4 + -4) = 0x10486;
        (*pcRam01001772)();
        *(undefined1 **)(puVar4 + -4) = &LAB_00010496;
        (*pcRam010016ca)();
      }
    }
    else {
      *(undefined4 *)(puVar4 + -4) = 0x10458;
      (*pcRam010016fa)();
      *(undefined4 *)(puVar4 + -4) = 0x10466;
      (*pcRam01001742)();
    }
  }
  return;
}



/* ---- CODE13.bin:0001049c handle_periscope_control_click ---- */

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
    (*pcRam010017e2)();
    (*pcRam0100172a)();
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
        (*pcRam0100171a)();
        if (a5_globals_model.periscope_mode != false) {
          *(undefined1 **)((int)puVar1 + -0xc) = &LAB_0001057a;
          (*pcRam0100172a)();
        }
        puVar2 = (undefined1 *)((int)puVar1 + -8);
        if (a5_globals_model.periscope_mode == false && a5_globals_model.map_mode == false) {
          *(long *)((int)puVar1 + -0xc) = a5_globals_model.view_port;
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
        (*pcRam01001702)();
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
      (*pcRam01001702)();
    }
  }
  else if (sVar4 == 1) {
    (sub->power).mode = PROP_OFF;
    (sub->power_flash).kind = FLASH_OFF;
    (*pcRam01001702)();
  }
  (*pcRam010016da)();
  return;
}



/* ---- CODE13.bin:00010702 handle_mine_panel_click ---- */

// WARNING: Unknown calling convention

void handle_mine_panel_click(Sub *sub,Point *point)

{
  int *piVar1;
  int extraout_D1;
  int extraout_D1_00;
  int extraout_D1_01;
  int extraout_D1_02;
  int extraout_D1_03;
  int extraout_D1_04;
  int extraout_D1_05;
  int extraout_D1_06;
  int extraout_A0;
  int extraout_A0_00;
  int extraout_A0_01;
  int extraout_A0_02;
  int extraout_A0_03;
  int extraout_A0_04;
  int extraout_A0_05;
  int extraout_A0_06;
  char *pcVar2;
  Point **ppPVar3;
  char acStack_32 [4];
  undefined1 auStack_2e [4];
  undefined1 auStack_2a [2];
  Point *pPStack_28;
  long lStack_24;
  int iStack_20;
  Sub *pSStack_1c;
  int iStack_18;
  Sub *pSStack_14;
  Point *pPStack_10;
  
  iStack_18 = 0;
                    // A5 global: panel_port
  lStack_24 = a5_globals_model.panel_port;
  __m68k_trap(0xa873);
  ppPVar3 = &pPStack_28;
  __m68k_trap(0xa871);
  pPStack_28 = point;
  for (iStack_20 = 1; iStack_20 < 6; iStack_20 = iStack_20 + 1) {
    *(undefined1 *)((int)ppPVar3 + -2) = 0;
    *(Point *)((int)ppPVar3 + -6) = *point;
    pcVar2 = (char *)((int)ppPVar3 + -10);
    *(byte **)((int)ppPVar3 + -10) = sub->padding_002 + iStack_20 * 8;
    __m68k_trap(0xa8ad);
    ppPVar3 = (Point **)((int)ppPVar3 + -8);
    if (*pcVar2 != '\0') {
      iStack_18 = iStack_20;
    }
  }
  pSStack_1c = sub;
  pSStack_14 = sub;
  pPStack_10 = point;
  if (iStack_18 == 1) {
    if (sub->selected_tube < 10) {
      sub->selected_tube = sub->selected_tube + 1;
      *(undefined1 **)((int)ppPVar3 + -4) = &LAB_000107a2;
      (*pcRam0100169a)();
    }
  }
  else if (iStack_18 == 2) {
    if (1 < sub->selected_tube) {
      sub->selected_tube = sub->selected_tube + -1;
      *(undefined1 **)((int)ppPVar3 + -4) = &LAB_000107c6;
      (*pcRam0100169a)();
    }
  }
  else if (iStack_18 == 3) {
    *(undefined4 *)((int)ppPVar3 + -4) = 0x107e0;
    (*pcRam010016e2)();
    if (*(int *)(extraout_D1 + extraout_A0 + 0xea) < 10) {
      *(undefined4 *)((int)ppPVar3 + -4) = 0x10804;
      (*pcRam010016e2)();
      piVar1 = (int *)(extraout_D1_00 + extraout_A0_00 + 0xea);
      *piVar1 = *piVar1 + 1;
      *(undefined1 **)((int)ppPVar3 + -4) = &LAB_00010812;
      (*pcRam0100169a)();
    }
  }
  else if (iStack_18 == 4) {
    *(undefined4 *)((int)ppPVar3 + -4) = 0x1082c;
    (*pcRam010016e2)();
    if (1 < *(int *)(extraout_D1_01 + extraout_A0_01 + 0xea)) {
      *(undefined4 *)((int)ppPVar3 + -4) = 0x10850;
      (*pcRam010016e2)();
      piVar1 = (int *)(extraout_D1_02 + extraout_A0_02 + 0xea);
      *piVar1 = *piVar1 + -1;
      *(undefined1 **)((int)ppPVar3 + -4) = &LAB_0001085e;
      (*pcRam0100169a)();
    }
  }
  else if (iStack_18 == 5) {
    *(undefined4 *)((int)ppPVar3 + -4) = 0x10878;
    (*pcRam010016e2)();
    if (*(int *)(extraout_D1_03 + extraout_A0_03 + 0xf2) < 1) {
      *(undefined4 *)((int)ppPVar3 + -4) = 0x10898;
      (*pcRam010016e2)();
      if (*(char *)(extraout_D1_04 + extraout_A0_04 + 0xe5) == -1) {
        *(undefined4 *)((int)ppPVar3 + -4) = 0x108ba;
        (*pcRam010016e2)();
        *(undefined1 *)(extraout_D1_05 + extraout_A0_05 + 0xe5) = 0;
        pSStack_1c->mines = pSStack_1c->mines + 1;
      }
      else if (0 < pSStack_1c->mines) {
        *(undefined4 *)((int)ppPVar3 + -4) = 0x108ea;
        (*pcRam010016e2)();
        *(undefined1 *)(extraout_D1_06 + extraout_A0_06 + 0xe5) = 0xff;
        pSStack_1c->mines = pSStack_1c->mines + -1;
      }
      *(undefined4 *)((int)ppPVar3 + -4) = 0x10910;
      (*pcRam0100166a)();
      *(undefined4 *)((int)ppPVar3 + -4) = 0x10918;
      (*pcRam0100169a)();
      *(undefined1 **)((int)ppPVar3 + -4) = &LAB_00010920;
      (*pcRam0100168a)();
    }
  }
  return;
}



/* ---- CODE13.bin:00010960 click_rudder_planes ---- */

// WARNING: Unknown calling convention

void click_rudder_planes(Sub *sub,Point *point)

{
  bool bVar1;
  Sub **ppSVar2;
  undefined1 *puVar3;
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
  ppSVar2 = &pSStack_14;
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
      (*pcRam010017b2)();
    }
    cStack_1e = 0;
    sStack_22 = (*pPStack_10).v;
    sStack_20 = (*pPStack_10).h;
    acStack_36[0x10] = (char)((uint)a5_globals_model.hit_region_handles[7] >> 0x18);
    uStack_24 = (undefined2)a5_globals_model.hit_region_handles[7];
    __m68k_trap(0xa8e8);
    ppSVar2 = (Sub **)&uStack_24;
    if ((acStack_36[0x10] != '\0') &&
       (ppSVar2 = (Sub **)&uStack_24, a5_globals_model.game_status.aground == false)) {
      (pSStack_14->helm).dive_planes = PLANES_DOWN;
      (*pcRam010017b2)();
      ppSVar2 = (Sub **)&uStack_24;
      if ((pSStack_14->depth).value < 1000) {
        (*pcRam010016ca)();
        ppSVar2 = (Sub **)&uStack_24;
      }
    }
  }
                    // A5 global: game_status_damaged_systems_12
  puVar3 = (undefined1 *)ppSVar2;
  if (a5_globals_model.game_status.damaged_systems[0xc] == SYSTEM_INTACT) {
    *(undefined1 *)((int)ppSVar2 + -2) = 0;
    *(Point *)((int)ppSVar2 + -6) = *pPStack_10;
                    // A5 global: hit_region_handles_4
    *(long *)((int)ppSVar2 + -10) = a5_globals_model.hit_region_handles[4];
    __m68k_trap(0xa8e8);
    if (*(char *)((int)ppSVar2 + -10) != '\0') {
      (pSStack_14->helm).rudder = RUDDER_LEFT;
      *(undefined1 **)((int)ppSVar2 + -0xc) = &LAB_00010a4a;
      (*pcRam010017b2)();
    }
    *(undefined1 *)((int)ppSVar2 + -10) = 0;
    *(Point *)((int)ppSVar2 + -0xe) = *pPStack_10;
    *(long *)((int)ppSVar2 + -0x12) = a5_globals_model.hit_region_handles[5];
    __m68k_trap(0xa8e8);
    puVar3 = (undefined1 *)((int)ppSVar2 + -0x10);
    if (*(char *)((int)ppSVar2 + -0x12) != '\0') {
      (pSStack_14->helm).rudder = RUDDER_RIGHT;
      *(undefined4 *)((int)ppSVar2 + -0x14) = 0x10a7a;
      (*pcRam010017b2)();
      puVar3 = (undefined1 *)((int)ppSVar2 + -0x10);
    }
  }
  puVar3[-2] = 0;
  *(Point *)(puVar3 + -6) = *pPStack_10;
  *(Rect **)(puVar3 + -10) = &(pSStack_14->helm).centered_lamp;
  __m68k_trap(0xa8ad);
  if (puVar3[-10] != '\0') {
    if (a5_globals_model.game_status.damaged_systems[0xc] == SYSTEM_INTACT) {
      (pSStack_14->helm).rudder = RUDDER_CENTRE;
    }
    if (a5_globals_model.game_status.damaged_systems[0xd] == SYSTEM_INTACT) {
      (pSStack_14->helm).dive_planes = PLANES_CENTRE;
    }
    *(undefined1 **)(puVar3 + -0xc) = &LAB_00010ac8;
    (*pcRam010017b2)();
  }
  return;
}



/* ---- CODE13.bin:00010ace set_throttle_from_click ---- */

// WARNING: Unknown calling convention

void set_throttle_from_click(Throttle *throttle,Point *point)

{
  undefined1 auStack_20 [8];
  undefined4 uStack_18;
  Throttle *pTStack_14;
  Point *pPStack_10;
  
  throttle->setting = 4 - (char)((int)(short)(point->v + -0x15) / 9);
  if (throttle->setting != throttle->shown) {
    uStack_18 = (short)(char)('\x04' - throttle->shown) * 9 + 0x16;
    __m68k_trap(0xa8a7);
    __m68k_trap(0xa9bc);
    __m68k_trap(0xa8f6);
    pTStack_14 = throttle;
    pPStack_10 = point;
    (*pcRam0100164a)(auStack_20,0x5c,0,0,uStack_18._2_2_ + 7,0x171,uStack_18._2_2_,0x160,auStack_20)
    ;
    pTStack_14->shown = pTStack_14->setting;
  }
  return;
}


