/*
 * Fresh Ghidra MCP export for CODE15.bin.
 * Evidence only: this is not yet reconstructed source code.
 * Language assertion: 68000:BE:32:Macintosh.
 */

/* ---- CODE15.bin:00010000 handle_game_key ---- */

// WARNING: Unknown calling convention

void handle_game_key(GameState *game,char key)

{
  undefined3 in_register_00000004;
  int extraout_D1;
  int extraout_D1_00;
  int extraout_D1_01;
  int extraout_D1_02;
  bool bVar1;
  undefined1 auStack_18 [4];
  GameState *local_14;
  undefined4 uStack_10;
  
  uStack_10 = CONCAT31(in_register_00000004,key);
  local_14 = game;
  if (key == '7') {
    __m68k_trap(0xa880);
    (*pcRam01001a22)(0x2f,0x10b,auStack_18);
  }
  else if (key == '8') {
    __m68k_trap(0xa880);
    (*pcRam01001a22)(0x2f,0x124,auStack_18);
  }
  else if (key == '9') {
    __m68k_trap(0xa880);
    (*pcRam01001a22)(0x39,0x10b,auStack_18);
  }
  else if (key == '0') {
    __m68k_trap(0xa880);
    (*pcRam01001a22)(0x39,0x124,auStack_18);
  }
  else if (key == '1') {
    __m68k_trap(0xa880);
    (*pcRam01001a22)(0x45,0x10b,auStack_18);
  }
  else if (key == '2') {
    __m68k_trap(0xa880);
    (*pcRam01001a22)(0x45,0x124,auStack_18);
  }
  else if (key == '3') {
    __m68k_trap(0xa880);
    (*pcRam01001a22)(0x45,0x13d,auStack_18);
  }
  else if (key == '4') {
    __m68k_trap(0xa880);
    (*pcRam01001a22)(0x4f,0x10b,auStack_18);
  }
  else if (key == '5') {
    __m68k_trap(0xa880);
    (*pcRam01001a22)(0x4f,0x124,auStack_18);
  }
  else if (key == '6') {
    __m68k_trap(0xa880);
    (*pcRam01001a22)(0x4f,0x13e,auStack_18);
  }
  else if (key == '-') {
    __m68k_trap(0xa880);
    (*pcRam01001a22)(0x34,0xf4,auStack_18);
  }
  else if (key == '`') {
    __m68k_trap(0xa880);
    (*pcRam01001a22)(0x4a,0xf4,auStack_18);
  }
  else if (key == 'I') {
    __m68k_trap(0xa880);
    (*pcRam01001a1a)(0x16,0x1c5,auStack_18);
  }
  else if (key == 'J') {
    __m68k_trap(0xa880);
    (*pcRam01001a1a)(0x1d,0x1be,auStack_18);
  }
  else if (key == 'K') {
    __m68k_trap(0xa880);
    (*pcRam01001a1a)(0x1e,0x1db,auStack_18);
  }
  else if (key == 'L') {
    __m68k_trap(0xa880);
    (*pcRam01001a1a)(0x1d,0x1cc,auStack_18);
  }
  else if (key == '<') {
    __m68k_trap(0xa880);
    (*pcRam01001a1a)(0x25,0x1c5,auStack_18);
  }
  else if (key == 'i') {
    __m68k_trap(0xa880);
    (*pcRam01001a42)(0x1c,0x194,auStack_18);
  }
  else if (key == 'j') {
    __m68k_trap(0xa880);
    (*pcRam01001a42)(0x31,0x17f,auStack_18);
  }
  else if (key == 'k') {
    __m68k_trap(0xa880);
    (*pcRam01001a42)(0x30,0x194,auStack_18);
  }
  else if (key == 'l') {
    __m68k_trap(0xa880);
    (*pcRam01001a42)(0x31,0x1aa,auStack_18);
  }
  else if (key == ',') {
    __m68k_trap(0xa880);
    (*pcRam01001a42)(0x45,0x194,auStack_18);
  }
  else if ((key == 'q') || (key == 'Q')) {
    __m68k_trap(0xa880);
    (*pcRam01001a32)(0x46,0x168,auStack_18);
  }
  else if ((key == 'w') || (key == 'W')) {
    __m68k_trap(0xa880);
    (*pcRam01001a32)(0x3d,0x168,auStack_18);
  }
  else if ((key == 'e') || (key == 'E')) {
    __m68k_trap(0xa880);
    (*pcRam01001a32)(0x34,0x168,auStack_18);
  }
  else if ((key == 'r') || (key == 'R')) {
    __m68k_trap(0xa880);
    (*pcRam01001a32)(0x2b,0x168,auStack_18);
  }
  else if ((key == 't') || (key == 'T')) {
    __m68k_trap(0xa880);
    (*pcRam01001a32)(0x22,0x168,auStack_18);
  }
  else if ((key == 'y') || (key == 'Y')) {
    __m68k_trap(0xa880);
    (*pcRam01001a32)(0x19,0x168,auStack_18);
  }
  else if ((key == 'b') || (key == 'B')) {
    __m68k_trap(0xa880);
    (*pcRam01001a2a)(0x35,0x1cc,auStack_18);
  }
  else if ((key == 'o') || (key == 'O')) {
    __m68k_trap(0xa880);
    (*pcRam01001a2a)(0x41,0x1cc,auStack_18);
  }
  else if ((key == 'd') || (key == 'D')) {
    __m68k_trap(0xa880);
    (*pcRam01001a2a)(0x4d,0x1cc,auStack_18);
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
    (*pcRam010017d2)();
    (*pcRam010017d2)();
    bVar1 = false;
    if (extraout_D1_00 == extraout_D1) {
      (*pcRam010017d2)();
      (*pcRam010017d2)();
      bVar1 = extraout_D1_02 == extraout_D1_01;
    }
                    // A5 global: map_mode
    if ((bVar1) || (a5_globals_model.map_mode != false)) {
      bVar1 = true;
    }
    else {
      bVar1 = false;
    }
    if (bVar1) {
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

// WARNING: Unknown calling convention

void plot_sub_on_chart(int x,int y)

{
  short sVar1;
  short extraout_D1w;
  short extraout_D1w_00;
  short extraout_D1w_01;
  short extraout_D1w_02;
  int *piVar2;
  undefined1 *puVar3;
  int *piVar4;
  int iStack_3a;
  short asStack_36 [4];
  int iStack_2e;
  undefined1 auStack_2a [2];
  long local_28;
  short sStack_24;
  short sStack_22;
  int iStack_20;
  undefined1 auStack_1c [8];
  int local_14;
  int iStack_10;
  
  local_14 = x;
  iStack_10 = y;
                    // A5 global: map_mode
  if (a5_globals_model.map_mode) {
                    // A5 global: chart_port
    local_28 = a5_globals_model.chart_port;
    __m68k_trap(0xa873);
    (*pcRam010017d2)();
    sStack_22 = extraout_D1w + 0x12;
    (*pcRam010017d2)();
    sStack_24 = extraout_D1w_00;
  }
  else {
                    // A5 global: mini_chart_port
    local_28 = a5_globals_model.mini_chart_port;
    __m68k_trap(0xa873);
    (*pcRam010017c2)();
    (*pcRam010017d2)();
    sStack_22 = extraout_D1w_01;
    (*pcRam010017c2)();
    (*pcRam010017d2)();
    sStack_24 = extraout_D1w_02;
  }
  puVar3 = auStack_2a;
  __m68k_trap(0xa89c);
  for (iStack_20 = 2; iStack_20 < 0xc; iStack_20 = iStack_20 + 2) {
    *(undefined1 **)(puVar3 + -4) = auStack_1c;
    sVar1 = (short)iStack_20;
    *(short *)(puVar3 + -6) = sStack_22 - sVar1;
    *(short *)(puVar3 + -8) = sStack_24 - sVar1;
    *(short *)(puVar3 + -10) = sVar1 + sStack_22;
    *(short *)(puVar3 + -0xc) = sVar1 + sStack_24;
    __m68k_trap(0xa8a7);
    piVar2 = (int *)(puVar3 + -0x10);
    puVar3 = puVar3 + -0x10;
    *piVar2 = (int)auStack_1c;
    __m68k_trap(0xa8b7);
  }
  for (iStack_20 = 10; 0 < iStack_20; iStack_20 = iStack_20 + -2) {
    *(undefined1 **)(puVar3 + -4) = auStack_1c;
    sVar1 = (short)iStack_20;
    *(short *)(puVar3 + -6) = sStack_22 - sVar1;
    *(short *)(puVar3 + -8) = sStack_24 - sVar1;
    *(short *)(puVar3 + -10) = sVar1 + sStack_22;
    *(short *)(puVar3 + -0xc) = sVar1 + sStack_24;
    __m68k_trap(0xa8a7);
    piVar4 = (int *)(puVar3 + -0x10);
    puVar3 = puVar3 + -0x10;
    *piVar4 = (int)auStack_1c;
    __m68k_trap(0xa8b7);
  }
  *(undefined2 *)(puVar3 + -2) = 8;
  __m68k_trap(0xa89c);
  return;
}


