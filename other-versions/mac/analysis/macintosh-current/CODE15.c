/*
 * Fresh Ghidra MCP export for CODE15.bin.
 * Evidence only: this is not yet reconstructed source code.
 * Language assertion: 68000:BE:32:Macintosh.
 */

/* ---- CODE15.bin:00010000 handle_game_key ---- */

// WARNING: Globals starting with '_' overlap smaller symbols at the same address
// WARNING: Unknown calling convention

void handle_game_key(GameState *game,char key)

{
  undefined3 in_register_00000004;
  long lVar1;
  long lVar2;
  bool bVar3;
  Point PStack_18;
  GameState *local_14;
  undefined4 uStack_10;
  
  uStack_10 = CONCAT31(in_register_00000004,key);
  local_14 = game;
  if (key == '7') {
    __m68k_trap(0xa880);
    handle_torpedo_panel_click(&game->sub,&PStack_18);
  }
  else if (key == '8') {
    __m68k_trap(0xa880);
    handle_torpedo_panel_click(&game->sub,&PStack_18);
  }
  else if (key == '9') {
    __m68k_trap(0xa880);
    handle_torpedo_panel_click(&game->sub,&PStack_18);
  }
  else if (key == '0') {
    __m68k_trap(0xa880);
    handle_torpedo_panel_click(&game->sub,&PStack_18);
  }
  else if (key == '1') {
    __m68k_trap(0xa880);
    handle_torpedo_panel_click(&game->sub,&PStack_18);
  }
  else if (key == '2') {
    __m68k_trap(0xa880);
    handle_torpedo_panel_click(&game->sub,&PStack_18);
  }
  else if (key == '3') {
    __m68k_trap(0xa880);
    handle_torpedo_panel_click(&game->sub,&PStack_18);
  }
  else if (key == '4') {
    __m68k_trap(0xa880);
    handle_torpedo_panel_click(&game->sub,&PStack_18);
  }
  else if (key == '5') {
    __m68k_trap(0xa880);
    handle_torpedo_panel_click(&game->sub,&PStack_18);
  }
  else if (key == '6') {
    __m68k_trap(0xa880);
    handle_torpedo_panel_click(&game->sub,&PStack_18);
  }
  else if (key == '-') {
    __m68k_trap(0xa880);
    handle_torpedo_panel_click(&game->sub,&PStack_18);
  }
  else if (key == '`') {
    __m68k_trap(0xa880);
    handle_torpedo_panel_click(&game->sub,&PStack_18);
  }
  else if (key == 'I') {
    __m68k_trap(0xa880);
    handle_periscope_control_click(game,&PStack_18);
  }
  else if (key == 'J') {
    __m68k_trap(0xa880);
    handle_periscope_control_click(game,&PStack_18);
  }
  else if (key == 'K') {
    __m68k_trap(0xa880);
    handle_periscope_control_click(game,&PStack_18);
  }
  else if (key == 'L') {
    __m68k_trap(0xa880);
    handle_periscope_control_click(game,&PStack_18);
  }
  else if (key == '<') {
    __m68k_trap(0xa880);
    handle_periscope_control_click(game,&PStack_18);
  }
  else if (key == 'i') {
    __m68k_trap(0xa880);
    click_rudder_planes(&game->sub,&PStack_18);
  }
  else if (key == 'j') {
    __m68k_trap(0xa880);
    click_rudder_planes(&game->sub,&PStack_18);
  }
  else if (key == 'k') {
    __m68k_trap(0xa880);
    click_rudder_planes(&game->sub,&PStack_18);
  }
  else if (key == 'l') {
    __m68k_trap(0xa880);
    click_rudder_planes(&game->sub,&PStack_18);
  }
  else if (key == ',') {
    __m68k_trap(0xa880);
    click_rudder_planes(&game->sub,&PStack_18);
  }
  else if ((key == 'q') || (key == 'Q')) {
    __m68k_trap(0xa880);
    set_throttle_from_click(&(game->sub).throttle,&PStack_18);
  }
  else if ((key == 'w') || (key == 'W')) {
    __m68k_trap(0xa880);
    set_throttle_from_click(&(game->sub).throttle,&PStack_18);
  }
  else if ((key == 'e') || (key == 'E')) {
    __m68k_trap(0xa880);
    set_throttle_from_click(&(game->sub).throttle,&PStack_18);
  }
  else if ((key == 'r') || (key == 'R')) {
    __m68k_trap(0xa880);
    set_throttle_from_click(&(game->sub).throttle,&PStack_18);
  }
  else if ((key == 't') || (key == 'T')) {
    __m68k_trap(0xa880);
    set_throttle_from_click(&(game->sub).throttle,&PStack_18);
  }
  else if ((key == 'y') || (key == 'Y')) {
    __m68k_trap(0xa880);
    set_throttle_from_click(&(game->sub).throttle,&PStack_18);
  }
  else if ((key == 'b') || (key == 'B')) {
    __m68k_trap(0xa880);
    click_power_buttons(&game->sub,&PStack_18);
  }
  else if ((key == 'o') || (key == 'O')) {
    __m68k_trap(0xa880);
    click_power_buttons(&game->sub,&PStack_18);
  }
  else if ((key == 'd') || (key == 'D')) {
    __m68k_trap(0xa880);
    click_power_buttons(&game->sub,&PStack_18);
  }
  else if ((key == 'P') || (key == 'p')) {
                    // A5 global: mini_chart_port
    __m68k_trap(0xa91f);
    __m68k_trap(0xa91f);
    __m68k_trap(0xa91f);
    a5_globals_model.periscope_mode = true;
    a5_globals_model.map_mode = false;
  }
  else if ((key == 'M') || (key == 'm')) {
                    // A5 global: chart_port
    __m68k_trap(0xa91f);
    __m68k_trap(0xa91f);
    a5_globals_model.periscope_mode = false;
    a5_globals_model.map_mode = true;
  }
  else if ((key == 'C') || (key == 'c')) {
    if ((game->sub).depth.value < 0x5dc) {
                    // A5 global: mini_chart_port
      __m68k_trap(0xa91f);
      __m68k_trap(0xa91f);
      __m68k_trap(0xa91f);
      a5_globals_model.periscope_mode = false;
      a5_globals_model.map_mode = false;
    }
  }
  else if ((key == 'G') || (key == 'g')) {
    plot_sub_on_chart((game->sub).x,(game->sub).y);
  }
  else if ((key == 'S') || (key == 's')) {
    lVar1 = LDIVS(50000,(game->sub).ships[0].x);
    lVar2 = LDIVS(50000,(local_14->sub).x);
    bVar3 = false;
    if (lVar2 == lVar1) {
      lVar1 = LDIVS(50000,(local_14->sub).ships[0].y);
      lVar2 = LDIVS(50000,(local_14->sub).y);
      bVar3 = lVar2 == lVar1;
    }
                    // A5 global: map_mode
    if ((bVar3) || (a5_globals_model.map_mode != false)) {
      bVar3 = true;
    }
    else {
      bVar3 = false;
    }
    if (bVar3) {
      if ((local_14->sub).ships[0].hit_points < 1) {
        __m68k_trap(0xa9c8);
      }
      else {
        plot_sub_on_chart((local_14->sub).ships[0].x,(local_14->sub).ships[0].y);
      }
    }
  }
  return;
}



/* ---- CODE15.bin:00010778 plot_sub_on_chart ---- */

// WARNING: Globals starting with '_' overlap smaller symbols at the same address
// WARNING: Unknown calling convention

void plot_sub_on_chart(int x,int y)

{
  short sVar1;
  long lVar2;
  int *piVar3;
  undefined1 *puVar4;
  int *piVar5;
  int iStack_3a;
  short asStack_36 [4];
  int iStack_2e;
  undefined1 auStack_2a [2];
  GrafPort *local_28;
  short sStack_24;
  short sStack_22;
  int iStack_20;
  undefined1 auStack_1c [8];
  int local_14;
  long lStack_10;
  
  local_14 = x;
  lStack_10 = y;
                    // A5 global: map_mode
  if (a5_globals_model.map_mode) {
                    // A5 global: chart_port
    local_28 = a5_globals_model.chart_port;
    __m68k_trap(0xa873);
    lVar2 = LDIVS(0x38d,x);
    sStack_22 = (short)lVar2 + 0x12;
    lVar2 = LDIVS(0x38d,lStack_10);
    sStack_24 = (short)lVar2;
  }
  else {
                    // A5 global: mini_chart_port
    local_28 = a5_globals_model.mini_chart_port;
    __m68k_trap(0xa873);
    lVar2 = LDIVS();
    lVar2 = LDIVS(0x1c7,lVar2);
    sStack_22 = (short)lVar2;
    lVar2 = LDIVS();
    lVar2 = LDIVS(0x1c7,lVar2);
    sStack_24 = (short)lVar2;
  }
  puVar4 = auStack_2a;
  __m68k_trap(0xa89c);
  for (iStack_20 = 2; iStack_20 < 0xc; iStack_20 = iStack_20 + 2) {
    *(undefined1 **)(puVar4 + -4) = auStack_1c;
    sVar1 = (short)iStack_20;
    *(short *)(puVar4 + -6) = sStack_22 - sVar1;
    *(short *)(puVar4 + -8) = sStack_24 - sVar1;
    *(short *)(puVar4 + -10) = sVar1 + sStack_22;
    *(short *)(puVar4 + -0xc) = sVar1 + sStack_24;
    __m68k_trap(0xa8a7);
    piVar3 = (int *)(puVar4 + -0x10);
    puVar4 = puVar4 + -0x10;
    *piVar3 = (int)auStack_1c;
    __m68k_trap(0xa8b7);
  }
  for (iStack_20 = 10; 0 < iStack_20; iStack_20 = iStack_20 + -2) {
    *(undefined1 **)(puVar4 + -4) = auStack_1c;
    sVar1 = (short)iStack_20;
    *(short *)(puVar4 + -6) = sStack_22 - sVar1;
    *(short *)(puVar4 + -8) = sStack_24 - sVar1;
    *(short *)(puVar4 + -10) = sVar1 + sStack_22;
    *(short *)(puVar4 + -0xc) = sVar1 + sStack_24;
    __m68k_trap(0xa8a7);
    piVar5 = (int *)(puVar4 + -0x10);
    puVar4 = puVar4 + -0x10;
    *piVar5 = (int)auStack_1c;
    __m68k_trap(0xa8b7);
  }
  *(undefined2 *)(puVar4 + -2) = 8;
  __m68k_trap(0xa89c);
  return;
}


