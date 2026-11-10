/*
 * Fresh Ghidra MCP export for CODE12.bin.
 * Evidence only: this is not yet reconstructed source code.
 * Language assertion: 68000:BE:32:Macintosh.
 */

/* ---- CODE12.bin:00010000 tender_resupply ---- */

// WARNING: Unknown calling convention

void tender_resupply(GameState *game)

{
  long *plVar1;
  int iVar2;
  LevelGauge *pLVar3;
  long lVar4;
  undefined4 uVar5;
  int iStack_14;
  
                    // A5 global: gauge_port
  __m68k_trap(0xa873);
  lVar4 = a5_globals_model.gauge_port;
  while ((game->sub).fuel.value < 390000) {
    pLVar3 = &(game->sub).fuel;
    pLVar3->value = pLVar3->value + 10000;
    (*pcRam010016ca)();
    (*pcRam010016c2)();
    (*pcRam010017da)();
  }
  (game->sub).fuel.value = 400000;
  (*pcRam010016c2)(lVar4);
  while ((game->sub).battery.value < 990000) {
    pLVar3 = &(game->sub).battery;
    pLVar3->value = pLVar3->value + 10000;
    (*pcRam010016ca)();
    (*pcRam010016c2)();
    (*pcRam010017da)();
  }
  (game->sub).battery.value = 1000000;
  (*pcRam010016c2)();
  (game->sub).power_flash.kind = FLASH_OFF;
  (*pcRam01001702)();
  for (iStack_14 = 0; iStack_14 < 0xe; iStack_14 = iStack_14 + 1) {
    a5_globals_model.game_status.damaged_systems[iStack_14] = SYSTEM_INTACT;
    (*pcRam010016ba)();
  }
  a5_globals_model.sub_condition.hull_damage = 0;
  lVar4 = (game->sub).tube_panel.torpedoes;
  loadout_dialog(game);
  iVar2 = (game->sub).tube_panel.torpedoes;
  (game->sub).tube_panel.torpedoes = lVar4;
  (game->sub).damage_flash.kind = FLASH_OFF;
  if ((game->sub).ships[0].next_waypoint == 0) {
    (game->sub).ships[0].next_waypoint = 1;
  }
  __m68k_trap(0xa14d);
  __m68k_trap(0xa04c);
  (*pcRam010019ea)();
  uVar5 = 0x10019ea;
  __m68k_trap(0xa9f1);
  __m68k_trap(0xa873);
  lVar4 = a5_globals_model.gauge_port;
  while ((game->sub).tube_panel.torpedoes < iVar2) {
    plVar1 = &(game->sub).tube_panel.torpedoes;
    *plVar1 = *plVar1 + 1;
    (*pcRam010016ca)();
    (*pcRam01001642)();
    (*pcRam010017da)();
  }
  (game->sub).tube_panel.torpedoes = iVar2;
  (*pcRam01001642)(lVar4,uVar5);
  __m68k_trap(0xa939);
  return;
}



/* ---- CODE12.bin:00010236 loadout_dialog ---- */

// WARNING: Unknown calling convention

bool loadout_dialog(GameState *game)

{
  int *piVar1;
  int aiStack_2e [4];
  undefined2 uStack_1e;
  undefined4 uStack_1c;
  short sStack_18;
  short sStack_16;
  undefined4 uStack_14;
  GameState *pGStack_10;
  
  sStack_18 = 4;
  uStack_1c = 0;
  uStack_1e = 0x1586;
  aiStack_2e[3] = 0;
  __m68k_trap(0xa97c);
  uStack_14 = 0xffffffff;
  pGStack_10 = game;
  (*pcRam0100198a)();
  piVar1 = aiStack_2e + 3;
  while( true ) {
    *(undefined4 *)((int)piVar1 + -4) = 0;
    *(short **)((int)piVar1 + -8) = &sStack_16;
    __m68k_trap(0xa991);
    if (sStack_16 == 1) {
      *(undefined4 *)((int)piVar1 + -0xc) = uStack_14;
      __m68k_trap(0xa983);
      (pGStack_10->sub).mines = ((char)sStack_18 + -4) * '\x02';
      (pGStack_10->sub).tube_panel.torpedoes = (int)(short)(0x1c - sStack_18);
      return true;
    }
    if (sStack_16 == 2) break;
    if (((((((sStack_16 == 4) || (sStack_16 == 5)) || (sStack_16 == 6)) ||
          ((sStack_16 == 7 || (sStack_16 == 8)))) ||
         ((sStack_16 == 9 || ((sStack_16 == 10 || (sStack_16 == 0xb)))))) ||
        ((sStack_16 == 0xc || (sStack_16 == 0xd)))) && (sStack_18 != sStack_16)) {
      *(undefined4 *)((int)piVar1 + -0xc) = 0x102e0;
      (*pcRam0100198a)();
      *(undefined4 *)((int)piVar1 + -0xc) = 0x102f4;
      (*pcRam0100198a)();
      sStack_18 = sStack_16;
    }
    piVar1 = (int *)((int)piVar1 + -8);
  }
  *(undefined4 *)((int)piVar1 + -0xc) = uStack_14;
  __m68k_trap(0xa983);
  return false;
}


