/*
 * Fresh Ghidra MCP export for CODE12.bin.
 * Evidence only: this is not yet reconstructed source code.
 * Language assertion: 68000:BE:32:Macintosh.
 */

/* ---- CODE12.bin:00010000 tender_resupply ---- */

// WARNING: Globals starting with '_' overlap smaller symbols at the same address
// WARNING: Unknown calling convention

void tender_resupply(GameState *game)

{
  long *plVar1;
  long lVar2;
  int iVar3;
  LevelGauge *pLVar4;
  int iStack_14;
  
                    // A5 global: gauge_port
  __m68k_trap(0xa873);
  while ((game->sub).fuel.value < 390000) {
    pLVar4 = &(game->sub).fuel;
    pLVar4->value = pLVar4->value + 10000;
    play_sound(&snd_pump.header,true);
    update_level_readout(&(game->sub).fuel);
    delay_ticks(500);
  }
  (game->sub).fuel.value = 400000;
  update_level_readout(&(game->sub).fuel);
  while ((game->sub).battery.value < 990000) {
    pLVar4 = &(game->sub).battery;
    pLVar4->value = pLVar4->value + 10000;
    play_sound(&snd_pump.header,true);
    update_level_readout(&(game->sub).battery);
    delay_ticks(0xfa);
  }
  (game->sub).battery.value = 1000000;
  update_level_readout(&(game->sub).battery);
  (game->sub).power_flash.kind = FLASH_OFF;
  flash_button(&(game->sub).power_flash);
  for (iStack_14 = 0; iStack_14 < 0xe; iStack_14 = iStack_14 + 1) {
    a5_globals_model.game_status.damaged_systems[iStack_14] = SYSTEM_INTACT;
    draw_damage_panel(&game->sub,(DamageSystem)iStack_14);
  }
  a5_globals_model.sub_condition.hull_damage = 0;
  lVar2 = (game->sub).tube_panel.torpedoes;
  loadout_dialog(game);
  iVar3 = (game->sub).tube_panel.torpedoes;
  (game->sub).tube_panel.torpedoes = lVar2;
  (game->sub).damage_flash.kind = FLASH_OFF;
  if ((game->sub).ships[0].next_waypoint == 0) {
    (game->sub).ships[0].next_waypoint = 1;
  }
  __m68k_trap(0xa14d);
  __m68k_trap(0xa04c);
  redraw_all(game);
  __m68k_trap(0xa9f1);
  __m68k_trap(0xa873);
  while ((game->sub).tube_panel.torpedoes < iVar3) {
    plVar1 = &(game->sub).tube_panel.torpedoes;
    *plVar1 = *plVar1 + 1;
    play_sound(&snd_pump.header,true);
    draw_torpedo_count(&(game->sub).tube_panel);
    delay_ticks(0x15e);
  }
  (game->sub).tube_panel.torpedoes = iVar3;
  draw_torpedo_count(&(game->sub).tube_panel);
  __m68k_trap(0xa939);
  return;
}



/* ---- CODE12.bin:00010236 loadout_dialog ---- */

// WARNING: Globals starting with '_' overlap smaller symbols at the same address
// WARNING: Unknown calling convention

bool loadout_dialog(GameState *game)

{
  int *piVar1;
  int aiStack_2e [4];
  undefined2 uStack_1e;
  undefined4 uStack_1c;
  short sStack_18;
  short sStack_16;
  GrafPort *pGStack_14;
  GameState *pGStack_10;
  
  sStack_18 = 4;
  uStack_1c = 0;
  uStack_1e = 0x1586;
  aiStack_2e[3] = 0;
  __m68k_trap(0xa97c);
  pGStack_14 = (GrafPort *)0xffffffff;
  pGStack_10 = game;
  set_dialog_control_value((GrafPort *)0xffffffff,4,0xff);
  piVar1 = aiStack_2e + 3;
  while( true ) {
    *(undefined4 *)((int)piVar1 + -4) = 0;
    *(short **)((int)piVar1 + -8) = &sStack_16;
    __m68k_trap(0xa991);
    if (sStack_16 == 1) {
      *(GrafPort **)((int)piVar1 + -0xc) = pGStack_14;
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
      set_dialog_control_value(pGStack_14,sStack_18,0);
      *(undefined4 *)((int)piVar1 + -0xc) = 0x102f4;
      set_dialog_control_value(pGStack_14,sStack_16,0xff);
      sStack_18 = sStack_16;
    }
    piVar1 = (int *)((int)piVar1 + -8);
  }
  *(GrafPort **)((int)piVar1 + -0xc) = pGStack_14;
  __m68k_trap(0xa983);
  return false;
}


