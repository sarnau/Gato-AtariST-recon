/*
 * Fresh Ghidra MCP export for CODE1.bin.
 * Evidence only: this is not yet reconstructed source code.
 * Language assertion: 68000:BE:32:Macintosh.
 */

/* ---- CODE1.bin:00010000 START ---- */

// WARNING: Unknown calling convention
// MacCLib START entry. Calls __GetGlobals, installs QD, initializes QuickDraw, establishes
// CatchSignal, calls main only on the initial zero result, and terminates with ExitToShell.

void START(void)

{
  long lVar1;
  
  __GetGlobals();
  a5_globals_model.QD = 0x1001532;
                    // void InitGraf(GrafPtr *global_port); Toolbox trap: Pascal stack ABI;
                    // arguments and any result slot are supplied by the caller. Verified stack
                    // model: 4 argument bytes at trap entry; 0-byte result slot.
  __m68k_trap(0xa86e);
                    // void InitFonts(void); Toolbox trap: Pascal stack ABI; arguments and any
                    // result slot are supplied by the caller. Verified stack model: 0 argument
                    // bytes at trap entry; 0-byte result slot.
  __m68k_trap(0xa8fe);
                    // void InitWindows(void); Toolbox trap: Pascal stack ABI; arguments and any
                    // result slot are supplied by the caller. Verified stack model: 0 argument
                    // bytes at trap entry; 0-byte result slot.
  __m68k_trap(0xa912);
  lVar1 = CatchSignal();
  if (lVar1 == 0) {
    main();
  }
                    // void ExitToShell(void); Non-returning Toolbox trap. Verified stack model: 0
                    // argument bytes at trap entry; 0-byte result slot.
  __m68k_trap(0xa9f4);
  return;
}



/* ---- CODE1.bin:0001002e __GetGlobals ---- */

// WARNING: Type propagation algorithm not settling
// WARNING: Globals starting with '_' overlap smaller symbols at the same address
// WARNING: Unknown calling convention
// MacCLib __GetGlobals. CODE 255 header supplies the QuickDraw/application global sizes; each
// eight-byte record encodes destination, width, relocation base, and value.

void __GetGlobals(void)

{
  uint uVar1;
  byte bVar2;
  ushort uVar3;
  short sVar4;
  byte bVar5;
  int iVar6;
  uint *puVar7;
  uint *puVar8;
  undefined *puVar9;
  int iVar10;
  ushort *puVar11;
  
                    // Handle GetResource(MacLong resource_type,short resource_id); Toolbox trap:
                    // Pascal stack ABI; arguments and any result slot are supplied by the caller.
                    // Verified stack model: 6 argument bytes at trap entry; 4-byte result slot.
  __m68k_trap(0xa9a0);
                    // Handle GetResource(MacLong resource_type,short resource_id); Toolbox trap:
                    // Pascal stack ABI; arguments and any result slot are supplied by the caller.
                    // Verified stack model: 6 argument bytes at trap entry; 4-byte result slot.
  __m68k_trap(0xa9a0);
  SEGSTART = (undefined *)((_LAB_0001434c_3 & 0xffffff) + 4);
                    // Macintosh A-line trap. OS trap: parameter block/register ABI; D0 normally
                    // carries OSErr and A0 the parameter block.
  __m68k_trap(0xa025);
  iVar6 = (_LAB_0001434c_3 & 0xffffff) - 2;
                    // Macintosh A-line trap. OS trap: parameter block/register ABI; D0 normally
                    // carries OSErr and A0 the parameter block.
  __m68k_trap(0xa029);
  uVar3 = _DAT_44450000[2];
  iVar10 = 0x1001600;
  puVar11 = (ushort *)((0x1001600 - (short)_DAT_44450000[1]) - (int)(short)uVar3);
  if ((*_DAT_44450000 & 0xe) != 0) {
                    // Macintosh A-line trap. OS trap: parameter block/register ABI; D0 normally
                    // carries OSErr and A0 the parameter block.
    __m68k_trap(0xa11e);
    if ((short)uVar3 != 0) goto LAB_000100fe;
    iVar10 = (int)(short)_DAT_44450000[1] + (int)(_DAT_44450000 + 3);
    puVar11 = _DAT_44450000 + 3;
  }
  uVar3 = uVar3 >> 1;
  while (uVar3 = uVar3 - 1, -1 < (int)((uint)uVar3 << 0x10)) {
    *puVar11 = 0;
    puVar11 = puVar11 + 1;
  }
  puVar7 = (uint *)(_DAT_44450000 + 3);
  while (iVar6 = iVar6 + -8, -1 < iVar6) {
    puVar8 = puVar7 + 1;
    uVar1 = *puVar7;
    puVar7 = puVar7 + 2;
    puVar9 = (undefined *)*puVar8;
    sVar4 = (short)uVar1;
    bVar2 = (byte)(uVar1 >> 0x18);
    bVar5 = bVar2 >> 2;
    if (bVar5 != 0) {
      if (bVar5 == 1) {
        puVar9 = (undefined *)(iVar10 + (short)puVar9);
      }
      else {
        puVar9 = puVar9 + (int)SEGSTART;
      }
    }
    if ((uVar1 & 0x3000000) == 0) {
      *(char *)(iVar10 + sVar4) = (char)puVar9;
    }
    else if ((bVar2 & 3) == 1) {
      *(short *)(iVar10 + sVar4) = (short)puVar9;
    }
    else {
      *(undefined **)(iVar10 + sVar4) = puVar9;
    }
  }
LAB_000100fe:
                    // Macintosh A-line trap. OS trap: parameter block/register ABI; D0 normally
                    // carries OSErr and A0 the parameter block.
  __m68k_trap(0xa02a);
                    // void ReleaseResource(Handle resource); Toolbox trap: Pascal stack ABI;
                    // arguments and any result slot are supplied by the caller. Verified stack
                    // model: 4 argument bytes at trap entry; 0-byte result slot.
  __m68k_trap(0xa9a3);
  return;
}



/* ---- CODE1.bin:00010112 CatchSignal ---- */

// WARNING: Unknown calling convention
// Mac C CatchSignal. Saves the caller stack/return context and initially returns zero in both D0
// and A0. The internal entry at 0x10122 performs the Signal stack unwind.

long CatchSignal(void)

{
  long lVar1;
  int unaff_A6;
  code *UNRECOVERED_JUMPTABLE;
  undefined1 uStack00000004;
  
  *(undefined1 **)(unaff_A6 + -4) = &uStack00000004;
  *(code **)(unaff_A6 + 4) = UNRECOVERED_JUMPTABLE;
                    // WARNING: Could not recover jumptable at 0x00010120. Too many branches
                    // WARNING: Treating indirect jump as call
  lVar1 = (*UNRECOVERED_JUMPTABLE)();
  return lVar1;
}



/* ---- CODE1.bin:00010122 Signal ---- */

// WARNING: Unknown calling convention
// Mac C Signal. Walks A6 frames to the latest CatchSignal continuation, restores its saved SP,
// mirrors D0 to A0, and jumps to the catcher rather than returning to the immediate caller.

void Signal(long signal)

{
  int *unaff_A6;
  
  do {
    unaff_A6 = (int *)*unaff_A6;
  } while ((code *)unaff_A6[1] == (code *)0x0);
                    // Restore the SP saved by CatchSignal in the selected A6 frame.
                    // WARNING: Could not recover jumptable at 0x00010136. Too many branches
                    // WARNING: Treating indirect jump as call
                    // Jump to CatchSignal's saved continuation; no sequential return.
  (*(code *)unaff_A6[1])();
  return;
}



/* ---- CODE1.bin:00010138 LMULS ---- */

// WARNING: Unknown calling convention
// Consulair signed-long multiply: inputs D0/D1; product returned in D1.

long LMULS(long left,long right)

{
  ulong uVar1;
  
  if (left < 0) {
    if (-1 < right) {
      left = -left;
      goto LAB_00010152;
    }
    left = -left;
    right = -right;
  }
  else if (right < 0) {
    right = -right;
LAB_00010152:
    uVar1 = LMULU(left,right);
    return -uVar1;
  }
  uVar1 = LMULU(left,right);
  return uVar1;
}



/* ---- CODE1.bin:0001015e LMULU ---- */

// WARNING: Unknown calling convention
// Consulair unsigned-long multiply core: inputs D0/D1; product returned in D1.

ulong LMULU(ulong left,ulong right)

{
  return (uint)(ushort)((short)(right >> 0x10) * (short)left + (short)(left >> 0x10) * (short)right)
         * 0x10000 + (right & 0xffff) * (left & 0xffff);
}



/* ---- CODE1.bin:00010178 LDIVS ---- */

// WARNING: Unknown calling convention
// Consulair signed-long divide: D1 dividend / D0 divisor; quotient returned in D1 and remainder in
// D0. The prototype models the primary quotient result; D0 is an additional result register.

long LDIVS(long divisor,long dividend)

{
  ulong uVar1;
  
  if (divisor < 0) {
    if (-1 < dividend) {
      divisor = -divisor;
      goto LAB_00010192;
    }
    divisor = -divisor;
    dividend = -dividend;
  }
  else if (dividend < 0) {
    dividend = -dividend;
LAB_00010192:
    uVar1 = LDIVU(divisor,dividend);
                    // Runtime divide returns quotient in D1 and remainder in D0.
    return -uVar1;
  }
  uVar1 = LDIVU(divisor,dividend);
  return uVar1;
}



/* ---- CODE1.bin:000101a0 LDIVU ---- */

// WARNING: Unknown calling convention
// Consulair unsigned-long divide core: D1 dividend / D0 divisor; quotient returned in D1 and
// remainder in D0. The prototype models the primary quotient result; D0 is an additional result
// register.

ulong LDIVU(ulong divisor,ulong dividend)

{
  ulong uVar1;
  ushort uVar2;
  bool bVar3;
  
  if (divisor == 0) {
    return 0x7fffffff;
  }
  uVar2 = 0;
  for (; divisor <= dividend; divisor = divisor << 1) {
    uVar2 = uVar2 + 1;
    if ((int)divisor < 0) goto LAB_000101be;
  }
  if (uVar2 == 0) {
    return 0;
  }
  divisor = divisor >> 1;
LAB_000101be:
  uVar1 = 0;
  while( true ) {
    uVar1 = uVar1 << 1;
    if (divisor <= dividend) {
      dividend = dividend - divisor;
      uVar1 = CONCAT22((short)(uVar1 >> 0x10),(short)uVar1 + 1);
    }
    bVar3 = SBORROW2(uVar2,1);
    uVar2 = uVar2 - 1;
    if (uVar2 == 0 || bVar3 != (int)((uint)uVar2 << 0x10) < 0) break;
    divisor = divisor >> 1;
  }
                    // Runtime divide returns quotient in D1 and remainder in D0.
  return uVar1;
}



/* ---- CODE1.bin:000101ee CtoPStr ---- */

// WARNING: Unknown calling convention

char * CtoPStr(char *text)

{
  uint uVar1;
  ushort uVar2;
  char *pcVar3;
  char *pcVar4;
  bool bVar5;
  
  pcVar3 = text;
  do {
    pcVar4 = pcVar3;
    pcVar3 = pcVar4 + 1;
  } while (*pcVar4 != '\0');
  uVar1 = (int)text - (int)pcVar4;
  if ((int)text < (int)pcVar4) {
    uVar2 = -(short)uVar1;
    uVar1 = (uint)uVar2;
    do {
      pcVar4 = pcVar4 + -1;
      pcVar3 = pcVar3 + -1;
      *pcVar3 = *pcVar4;
      bVar5 = SBORROW2(uVar2,1);
      uVar2 = uVar2 - 1;
    } while (uVar2 != 0 && bVar5 == (int)((uint)uVar2 << 0x10) < 0);
  }
  *pcVar4 = (char)uVar1;
  return pcVar4;
}



/* ---- CODE1.bin:0001020a PtoCStr ---- */

// WARNING: Unknown calling convention

char * PtoCStr(char *text)

{
  short sVar1;
  char *pcVar2;
  char *pcVar4;
  char *pcVar3;
  
  if (*text != 0) {
    sVar1 = (byte)*text - 1;
    pcVar4 = text;
    pcVar2 = text;
    do {
      pcVar2 = pcVar2 + 1;
      pcVar3 = pcVar4 + 1;
      *pcVar4 = *pcVar2;
      sVar1 = sVar1 + -1;
      pcVar4 = pcVar3;
    } while (sVar1 != -1);
    *pcVar3 = '\0';
  }
  return text;
}



/* ---- CODE1.bin:00010222 pbCall ---- */

// WARNING: Control flow encountered bad instruction data
// WARNING: Unknown calling convention
// Dynamic A-line trap bridge; intentionally self-modifying.

short pbCall(void *parameter_block,bool asynchronous,ushort trap_word)

{
  if (asynchronous) {
    trap_word = trap_word | 0x400;
  }
                    // WARNING: Read-only address (ram,0x00010232) is written
                    // Write the selected A-line opcode into the next instruction.
  uRam00010232 = trap_word;
                    // Execution point for the dynamically generated trap opcode.
                    // WARNING: Bad instruction - Truncating control flow here
  halt_baddata();
}



/* ---- CODE1.bin:0001026a play_sound ---- */

// WARNING: Unknown calling convention

void play_sound(SoundRecordHeader *sound_record,bool asynchronous)

{
                    // A5 global: game_status_sound_on
  if (a5_globals_model.game_status.sound_on != 0) {
    do {
    } while (sound_write_parameter_block.io_result != 0);
    sound_write_parameter_block.io_buffer = sound_record + 1;
    sound_write_parameter_block.io_req_count = (long)sound_record->byte_count;
                    // $A003 = _Write/PBWrite; helper adds $0400 when asynchronous.
    pbCall(&sound_write_parameter_block,asynchronous,0xa003);
  }
  return;
}



/* ---- CODE1.bin:00010300 invert_gauge_panel ---- */

// WARNING: Unknown calling convention

void invert_gauge_panel(void)

{
  __m68k_trap(0xa8a7);
  __m68k_trap(0xa873);
  __m68k_trap(0xa8a4);
  return;
}



/* ---- CODE1.bin:0001053e main ---- */

// WARNING: Globals starting with '_' overlap smaller symbols at the same address
// WARNING: Unknown calling convention

void main(void)

{
  undefined3 extraout_var;
  bool bVar1;
  code **ppcVar2;
  undefined2 *puVar3;
  undefined1 auStack_e80 [2];
  undefined2 uStack_e7e;
  long lStack_e7c;
  undefined2 uStack_e78;
  long lStack_e76;
  code *pcStack_e72;
  code *pcStack_e6e;
  code *pcStack_e6a;
  long lStack_e66;
  schar *psStack_e62;
  undefined4 local_e5e;
  int iStack_e5a;
  GameState GStack_e56;
  
                    // A5 global: copy_protection_clock
  local_e5e = 0xff;
  __m68k_trap(0xa852);
  a5_globals_model.copy_protection_clock = 0x188;
  lStack_e66 = 0x10564;
  iStack_e5a = run_copy_protection_check();
  if (iStack_e5a == 0) {
    local_e5e = 0;
  }
  lStack_e66 = 0x10576;
  lStack_e66 = run_copy_protection_check();
  __m68k_trap(0xa9f1);
  pcStack_e6a = (code *)0x1057e;
  init_menus();
  pcStack_e6a = (code *)0x10586;
  show_startup_intro(SUB41(local_e5e,0));
  __m68k_trap(0xa850);
  pcStack_e6a = (code *)0x10590;
  create_game_windows(SUB41(local_e5e,0));
  __m68k_trap(0xa032);
  pcStack_e6a = (code *)0x1059c;
  validate_game_windows();
  pcStack_e6a = init_menus;
  __m68k_trap(0xa9f1);
  pcStack_e6e = (code *)0x105ae;
  load_game(&GStack_e56,0);
  pcStack_e6e = load_game;
  __m68k_trap(0xa9f1);
  pcStack_e72 = (code *)0x105be;
  redraw_all(&GStack_e56);
  pcStack_e72 = redraw_all;
  __m68k_trap(0xa9f1);
  __m68k_trap(0xa937);
  lStack_e76 = 0x105ca;
  iStack_e5a = run_copy_protection_check();
  if (iStack_e5a != 0) {
    a5_globals_model.copy_protection_failed = 0xff;
  }
  lStack_e76 = 0x105e2;
  bVar1 = sound_hardware_unavailable();
  ppcVar2 = &pcStack_e72;
  if (CONCAT31(extraout_var,bVar1) != 0) {
    lStack_e76 = a5_globals_model.menus[5];
    uStack_e78 = 2;
    __m68k_trap(0xa93a);
    a5_globals_model.game_status.sound_on = 0;
    lStack_e7c = a5_globals_model.menus[5];
    uStack_e7e = 2;
    ppcVar2 = (code **)auStack_e80;
    auStack_e80[0] = 0;
    __m68k_trap(0xa945);
  }
  for (iStack_e5a = 1; iStack_e5a < 0x15; iStack_e5a = iStack_e5a + 1) {
    a5_globals_model.chart_quadrant_available[iStack_e5a] = 0;
  }
  for (iStack_e5a = 0; iStack_e5a < 0xc; iStack_e5a = iStack_e5a + 1) {
    a5_globals_model.chart_quadrant_available[a5_globals_model.chart_picture_ids[iStack_e5a]] = 0xff
    ;
  }
  for (iStack_e5a = 0; iStack_e5a < 0xc; iStack_e5a = iStack_e5a + 1) {
    *(undefined4 *)((int)ppcVar2 + -4) = 0x106b4;
    copy_rect(a5_globals_model.chart_picture_rects + iStack_e5a,
              a5_globals_model.chart_proximity_rects + iStack_e5a);
    *(int *)((int)ppcVar2 + -4) = iStack_e5a * 8 + 0x10013ea;
    *(undefined2 *)((int)ppcVar2 + -6) = 0xffda;
    puVar3 = (undefined2 *)((int)ppcVar2 + -8);
    ppcVar2 = (code **)((int)ppcVar2 + -8);
    *puVar3 = 0xffda;
    __m68k_trap(0xa8a9);
  }
  a5_globals_model.periscope_bitmap.base_addr = 0x1000228;
  a5_globals_model.periscope_bitmap.row_bytes = 0x40;
  *(undefined4 *)((int)ppcVar2 + -4) = 0x100020e;
  *(undefined2 *)((int)ppcVar2 + -6) = 0;
  *(undefined2 *)((int)ppcVar2 + -8) = 0;
  *(undefined2 *)((int)ppcVar2 + -10) = 0x1ff;
  *(undefined2 *)((int)ppcVar2 + -0xc) = 0x45;
  __m68k_trap(0xa8a7);
  iStack_e5a = 0xff;
  psStack_e62 = (schar *)0x7fd01;
  if (((SoundLow != -2) && (psStack_e62 = &protection_marker_2, protection_marker_2 != -3)) &&
     (psStack_e62 = &protection_marker_3, protection_marker_3 != -4)) {
    a5_globals_model.copy_protection_failed = 0xff;
  }
  *(undefined4 *)((int)ppcVar2 + -0x10) = 0x1074c;
  loadout_dialog(&GStack_e56);
  *(code **)((int)ppcVar2 + -0x10) = loadout_dialog;
  __m68k_trap(0xa9f1);
  *(undefined4 *)((int)ppcVar2 + -0x14) = 0x1075c;
  draw_torpedo_count(&GStack_e56.sub.tube_panel);
  *(undefined4 *)((int)ppcVar2 + -0x14) = 0x10766;
  draw_mines_left(&GStack_e56.sub);
  *(undefined4 *)((int)ppcVar2 + -0x14) = 0x10770;
  mission_tick(&GStack_e56);
  return;
}



/* ---- CODE1.bin:00010776 game_tick ---- */

// WARNING: Unknown calling convention

void game_tick(GameState *game)

{
  bool bVar1;
  long lVar2;
  int extraout_A0;
  int extraout_A0_00;
  Sub *sub;
  int extraout_A1;
  int local_14;
  
                    // A5 global: game_status_suspended
  if (a5_globals_model.game_status.suspended == 0) {
    for (local_14 = 0; local_14 <= (short)(char)(game->sub).mission.ship_count;
        local_14 = local_14 + 1) {
      handle_event(game);
      sub_update(game);
      lVar2 = LMULS(local_14,0xf2);
      if ('\0' < *(char *)(lVar2 + extraout_A0 + 0x5e7)) {
        lVar2 = LMULS(local_14,0xf2);
        ship_move((ShipSlot *)(lVar2 + extraout_A0_00 + 0x5c8),game);
        lVar2 = LMULS(local_14,0xf2);
        ship_detect_sub((ShipSlot *)(lVar2 + extraout_A1 + 0x5c8),sub,game);
      }
    }
    draw_periscope_view(game);
                    // A5 global: game_status_menus_enabled
                    // A5 global: game_status_detection
    if ((a5_globals_model.game_status.menus_enabled == 0) &&
       (a5_globals_model.game_status.detection < 0x3840)) {
      bVar1 = true;
    }
    else {
      bVar1 = false;
    }
    if (bVar1) {
                    // A5 global: game_status_menus_enabled
      a5_globals_model.game_status.menus_enabled = 0xff;
                    // A5 global: menus_7
      __m68k_trap(0xa939);
      __m68k_trap(0xa939);
      __m68k_trap(0xa939);
      __m68k_trap(0xa939);
    }
  }
  return;
}



/* ---- CODE1.bin:00010890 sub_update ---- */

// WARNING: Unknown calling convention

void sub_update(GameState *game)

{
  long lVar1;
  int extraout_A0;
  int extraout_A0_00;
  int extraout_A0_01;
  int extraout_A0_02;
  int extraout_A0_03;
  undefined4 *puVar2;
  undefined1 *puVar3;
  undefined4 uStack_2c;
  undefined1 auStack_28 [8];
  Sub *local_20;
  int iStack_1c;
  long lStack_14;
  GameState *local_10;
  
  local_20 = &game->sub;
  __m68k_trap(0xa975);
  lStack_14 = 0;
  a5_globals_model.delta_ticks = -a5_globals_model.last_tick;
  local_10 = game;
  if (a5_globals_model.delta_ticks < 0x15) {
    a5_globals_model.radar_delta_ticks = a5_globals_model.delta_ticks;
    a5_globals_model.delta_ticks =
         LMULS((int)(short)a5_globals_model.game_status.time_scale,a5_globals_model.delta_ticks);
  }
  else {
    a5_globals_model.radar_delta_ticks = 0x14;
    a5_globals_model.delta_ticks = (short)a5_globals_model.game_status.time_scale * 0x14;
  }
  a5_globals_model.last_tick = lStack_14;
  sub_speed(local_20);
  sub_move_position(local_10);
  sub_turn(local_20);
  sub_depth(local_20);
  sub_oxygen(local_20);
  sub_power(local_20);
  radar_update(local_10);
  torpedo_update(&(local_10->sub).tube_panel);
  mines_update(&local_10->sub,&(local_10->sub).mission);
  update_gauges(local_20);
  if ((local_10->sub).depth.value < 3000) {
    puVar2 = &uStack_2c;
    for (iStack_1c = 1; iStack_1c <= a5_globals_model.sub_condition.mine_slots_used;
        iStack_1c = iStack_1c + 1) {
      *(undefined4 *)((int)puVar2 + -4) = 0x109ce;
      lVar1 = LMULS(iStack_1c,0xc);
      puVar3 = (undefined1 *)puVar2;
      if (*(int *)(lVar1 + extraout_A0 + 0x13c) < 1) {
        *(undefined1 **)((int)puVar2 + -4) = auStack_28;
        *(undefined4 *)((int)puVar2 + -8) = 0x109ee;
        lVar1 = LMULS(iStack_1c,0xc);
        *(short *)((int)puVar2 + -6) =
             (short)*(undefined4 *)(lVar1 + extraout_A0_00 + 0x140) + -0x5b;
        *(undefined4 *)((int)puVar2 + -10) = 0x10a0e;
        lVar1 = LMULS(iStack_1c,0xc);
        *(short *)((int)puVar2 + -8) =
             (short)*(undefined4 *)(lVar1 + extraout_A0_01 + 0x144) + -0x5b;
        *(undefined4 *)((int)puVar2 + -0xc) = 0x10a2e;
        lVar1 = LMULS(iStack_1c,0xc);
        *(short *)((int)puVar2 + -10) =
             (short)*(undefined4 *)(lVar1 + extraout_A0_02 + 0x140) + 0x5b;
        *(undefined4 *)((int)puVar2 + -0xe) = 0x10a4e;
        lVar1 = LMULS(iStack_1c,0xc);
        *(short *)((int)puVar2 + -0xc) =
             (short)*(undefined4 *)(lVar1 + extraout_A0_03 + 0x144) + 0x5b;
        __m68k_trap(0xa8a7);
        *(undefined4 **)((int)puVar2 + -0x10) = &uStack_2c;
        *(short *)((int)puVar2 + -0x12) = (local_10->sub).x10;
        *(short *)((int)puVar2 + -0x14) = (local_10->sub).y10;
        __m68k_trap(0xa880);
        *(undefined1 *)((int)puVar2 + -0x16) = 0;
        *(undefined4 *)((int)puVar2 + -0x1a) = uStack_2c;
        *(undefined1 **)((int)puVar2 + -0x1e) = auStack_28;
        __m68k_trap(0xa8ad);
        puVar3 = (undefined1 *)((int)puVar2 + -0x1c);
        if (*(char *)((int)puVar2 + -0x1e) != '\0') {
          *(undefined4 *)((int)puVar2 + -0x20) = 0x10a9c;
          remove_mine(&local_10->sub,(short)iStack_1c);
          *(undefined4 *)((int)puVar2 + -0x20) = 0x10aa6;
          alert(s_Oh__so_that_s_where_you_left_tha_000160fb);
          puVar3 = (undefined1 *)((int)puVar2 + -0x1c);
          a5_globals_model.game_status.sub_afloat = SUB_LOST;
        }
      }
      puVar2 = (undefined4 *)puVar3;
    }
  }
  return;
}



/* ---- CODE1.bin:00010ab4 sub_speed ---- */

// WARNING: Unknown calling convention

void sub_speed(Sub *sub)

{
  long *plVar1;
  uint uVar2;
  char cVar3;
  long lVar4;
  undefined1 *puVar5;
  bool bVar6;
  bool bVar7;
  undefined4 local_3e;
  undefined4 local_3a;
  undefined4 local_36;
  undefined4 local_32;
  undefined1 local_2e;
  undefined1 uStack_2d;
  undefined2 local_2c;
  short local_2a;
  undefined4 *puStack_28;
  undefined4 local_24;
  int local_20;
  long local_1c;
  int local_18;
  int local_14;
  Sub *local_10;
  
  if (((sub->speed).value < 0) && ((sub->tube_panel).bow_open == DOORS_OPEN)) {
    bVar7 = true;
  }
  else {
    bVar7 = false;
  }
  bVar6 = false;
  if (!bVar7) {
    if (((sub->speed).value < 1) || ((sub->tube_panel).stern_open != DOORS_OPEN)) {
      bVar6 = false;
    }
    else {
      bVar6 = true;
    }
    bVar6 = !bVar6;
  }
  if (bVar6) {
    cVar3 = '\0';
  }
  else {
    cVar3 = '\n';
  }
  local_14 = (int)(short)cVar3;
  if ((sub->power).mode == PROP_ELECTRIC) {
    cVar3 = '2';
  }
  else {
    cVar3 = '\0';
  }
  local_18 = (int)(short)cVar3;
  if (((sub->periscope).up == PERISCOPE_DOWN) || ((sub->depth).value < 0x579)) {
    bVar7 = false;
  }
  else {
    bVar7 = true;
  }
  if (bVar7) {
    cVar3 = '\x05';
  }
  else {
    cVar3 = '\0';
  }
  local_20 = (int)(short)cVar3;
  local_1c = 0;
  if (((sub->fuel).value < 1) || ((sub->power).mode != PROP_DIESEL)) {
    bVar7 = false;
  }
  else {
    bVar7 = true;
  }
  bVar6 = false;
  if (!bVar7) {
    if (((sub->battery).value < 1) || ((sub->power).mode != PROP_ELECTRIC)) {
      bVar6 = false;
    }
    else {
      bVar6 = true;
    }
    bVar6 = !bVar6;
  }
  local_10 = sub;
  if (!bVar6) {
    puStack_28 = (undefined4 *)0x10bcc;
    lVar4 = LMULS((short)(sub->throttle).setting * 0x1ef,((100 - local_14) - local_18) - local_20);
    puStack_28 = (undefined4 *)0x10bda;
    local_1c = LDIVS(100,lVar4);
  }
  puStack_28 = &local_24;
  local_2c = 1;
  local_2a = 0xbf6;
  lVar4 = LDIVS(0x38d,local_10->x);
  local_2a = (short)lVar4 + 0x12;
  local_2e = 0;
  uStack_2d = 1;
  local_2c = 0xc10;
  lVar4 = LDIVS(0x38d,local_10->y);
  local_2c = (undefined2)lVar4;
                    // void SetPt(Point *point,short h,short v); Toolbox trap: Pascal stack ABI;
                    // arguments and any result slot are supplied by the caller. Verified stack
                    // model: 8 argument bytes at trap entry; 0-byte result slot.
  __m68k_trap(0xa880);
                    // A5 global: game_status_aground
  a5_globals_model.game_status.aground = false;
  local_2e = 0;
  local_32 = local_24;
                    // A5 global: hit_region_handles
  local_36 = a5_globals_model.hit_region_handles[0];
  uVar2 = local_36;
                    // Boolean PtInRgn(Point point,RgnHandle region); Toolbox trap: Pascal stack
                    // ABI; arguments and any result slot are supplied by the caller. Verified stack
                    // model: 8 argument bytes at trap entry; 2-byte result slot.
  __m68k_trap(0xa8e8);
  local_36._0_1_ = (char)((uint)a5_globals_model.hit_region_handles[0] >> 0x18);
  bVar7 = local_36._0_1_ != '\0';
  puVar5 = (undefined1 *)((int)&local_36 + 2);
  local_36 = uVar2;
  if (bVar7) {
    local_1c = local_1c >> 2;
                    // A5 global: game_status_aground
    a5_globals_model.game_status.aground = true;
    local_36 = a5_globals_model.hit_region_handles[0] & 0xffffff;
    local_3a = local_24;
                    // A5 global: hit_region_handles_2
    local_3e = a5_globals_model.hit_region_handles[2];
    lVar4 = local_3e;
                    // Boolean PtInRgn(Point point,RgnHandle region); Toolbox trap: Pascal stack
                    // ABI; arguments and any result slot are supplied by the caller. Verified stack
                    // model: 8 argument bytes at trap entry; 2-byte result slot.
    __m68k_trap(0xa8e8);
    local_3e._0_1_ = (char)((uint)a5_globals_model.hit_region_handles[2] >> 0x18);
    bVar7 = local_3e._0_1_ != '\0';
    puVar5 = (undefined1 *)((int)&local_3e + 2);
    local_3e = lVar4;
    if (bVar7) {
                    // A5 global: game_status_sub_afloat
      a5_globals_model.game_status.sub_afloat = SUB_LOST;
      puVar5 = (undefined1 *)((int)&local_3e + 2);
    }
  }
  if ((local_10->speed).value < local_1c) {
                    // A5 global: delta_ticks
                    // A5 global: sub_settings_acceleration
    *(undefined4 *)(puVar5 + -4) = 0x10c74;
    lVar4 = LMULS(a5_globals_model.delta_ticks,
                  (int)(short)a5_globals_model.sub_settings.acceleration);
    plVar1 = &(local_10->speed).value;
    *plVar1 = lVar4 + *plVar1;
  }
  if (local_1c < (local_10->speed).value) {
                    // A5 global: sub_settings_acceleration
                    // A5 global: delta_ticks
    *(undefined4 *)(puVar5 + -4) = 0x10c9e;
    lVar4 = LMULS((int)(short)(char)(a5_globals_model.sub_settings.acceleration + 1),
                  a5_globals_model.delta_ticks);
    plVar1 = &(local_10->speed).value;
    *plVar1 = *plVar1 - lVar4;
  }
  return;
}



/* ---- CODE1.bin:00010cae sub_move_position ---- */

// WARNING: Globals starting with '_' overlap smaller symbols at the same address
// WARNING: Unknown calling convention

void sub_move_position(GameState *game)

{
  short sVar1;
  long dividend;
  long dividend_00;
  long lVar2;
  long lVar3;
  GrafPort **ppGVar4;
  bool bVar5;
  undefined2 uStack_34;
  undefined2 uStack_32;
  GrafPort *apGStack_30 [2];
  Sub *local_28;
  long local_24;
  long local_20;
  long local_1c;
  long local_18;
  long local_14;
  GameState *local_10;
  
  local_28 = &game->sub;
  apGStack_30[0] = (GrafPort *)0x10cd8;
  local_10 = game;
  lVar2 = LMULS(0x23,(game->sub).speed.value);
                    // A5 global: delta_ticks
  apGStack_30[0] = (GrafPort *)0x10ce0;
  lVar2 = LMULS(a5_globals_model.delta_ticks,lVar2);
  apGStack_30[0] = (GrafPort *)0x10cea;
  local_14 = LDIVS(10000,lVar2);
  local_18 = local_28->x;
  local_1c = local_28->y;
  apGStack_30[0] = (GrafPort *)0x10d14;
  lVar2 = LDIVS(100,(local_28->heading).value);
  apGStack_30[0] = (GrafPort *)0x10d1a;
  sVar1 = isin((short)lVar2);
  apGStack_30[0] = (GrafPort *)0x10d24;
  lVar2 = LMULS((int)sVar1,local_14);
  apGStack_30[0] = (GrafPort *)0x10d32;
  local_20 = LDIVS(10000,lVar2);
  apGStack_30[0] = (GrafPort *)0x10d4a;
  lVar2 = LDIVS(100,(local_28->heading).value);
  apGStack_30[0] = (GrafPort *)0x10d56;
  sVar1 = isin((short)lVar2 + 0x5a);
  apGStack_30[0] = (GrafPort *)0x10d60;
  lVar2 = LMULS((int)sVar1,local_14);
  apGStack_30[0] = (GrafPort *)0x10d70;
  local_24 = LDIVS(10000,-lVar2);
  if ((local_28->x + local_20 < 1) || (249999 < local_28->x + local_20)) {
    bVar5 = false;
  }
  else {
    bVar5 = true;
  }
  if ((bVar5) && (0 < local_28->y + local_24)) {
    bVar5 = true;
  }
  else {
    bVar5 = false;
  }
  if ((bVar5) && (local_28->y + local_24 < 200000)) {
    bVar5 = true;
  }
  else {
    bVar5 = false;
  }
  if (bVar5) {
    local_28->x = local_20 + local_28->x;
    local_28->y = local_24 + local_28->y;
    apGStack_30[0] = (GrafPort *)0x10e0e;
    lVar2 = LDIVS(10,local_28->x);
    local_28->x10 = (short)lVar2;
    apGStack_30[0] = (GrafPort *)0x10e28;
    lVar2 = LDIVS(10,local_28->y);
    local_28->y10 = (short)lVar2;
    if (a5_globals_model.map_mode == false) {
      apGStack_30[0] = a5_globals_model.mini_chart_port;
      __m68k_trap(0xa873);
      uStack_34 = 1;
      uStack_32 = 0xea0;
      lVar2 = LDIVS(50000,local_18);
      uStack_34 = 1;
      uStack_32 = 0xeb4;
      lVar3 = LDIVS(50000,local_28->x);
      bVar5 = false;
      if (lVar3 == lVar2) {
        uStack_34 = 1;
        uStack_32 = 0xec8;
        lVar2 = LDIVS(50000,local_1c);
        uStack_34 = 1;
        uStack_32 = 0xedc;
        lVar3 = LDIVS(50000,local_28->y);
        bVar5 = lVar3 == lVar2;
      }
      ppGVar4 = apGStack_30;
      if (!bVar5) {
        uStack_34 = 1;
        uStack_32 = 0xef0;
        redraw_port(a5_globals_model.mini_chart_port,local_10);
        ppGVar4 = (GrafPort **)&uStack_34;
        uStack_34 = 0x100;
        uStack_32 = 0x19f2;
        __m68k_trap(0xa9f1);
      }
      *(undefined2 *)((int)ppGVar4 + -2) = 9;
      __m68k_trap(0xa89c);
      lVar2 = local_28->y;
      *(undefined4 *)((int)ppGVar4 + -6) = 0x10f10;
      LDIVS(50000,lVar2);
      *(undefined4 *)((int)ppGVar4 + -6) = 0x10f1c;
      lVar3 = LDIVS(0x1c7,dividend);
      lVar2 = local_28->x;
      *(undefined4 *)((int)ppGVar4 + -6) = 0x10f34;
      LDIVS(50000,lVar2);
      *(undefined4 *)((int)ppGVar4 + -6) = 0x10f44;
      lVar2 = LDIVS(0x1c7,dividend_00);
      *(undefined4 *)((int)ppGVar4 + -6) = 0x10f50;
      draw_dot((short)lVar2,(short)lVar3);
      *(undefined2 *)((int)ppGVar4 + -4) = 10;
      __m68k_trap(0xa89c);
    }
    else {
      apGStack_30[0] = a5_globals_model.chart_port;
      __m68k_trap(0xa873);
      uStack_32 = 9;
      __m68k_trap(0xa89c);
      uStack_34 = 0xe58;
      lVar2 = LDIVS(0x38d,local_28->y);
      uStack_34 = 0xe70;
      lVar3 = LDIVS(0x38d,local_28->x);
      uStack_34 = 0xe82;
      draw_dot((short)lVar3 + 0x12,(short)lVar2);
      __m68k_trap(0xa89c);
    }
  }
  return;
}



/* ---- CODE1.bin:00010f5c sub_turn ---- */

// WARNING: Unknown calling convention

void sub_turn(Sub *sub)

{
  long *plVar1;
  long extraout_D0;
  long lVar2;
  
                    // A5 global: sub_settings_turn_rate
  lVar2 = LMULS((short)a5_globals_model.sub_settings.turn_rate * 10 + 5,
                (int)(short)(sub->helm).rudder);
  lVar2 = LMULS((sub->speed).value,lVar2);
                    // A5 global: delta_ticks
  lVar2 = LMULS(a5_globals_model.delta_ticks,lVar2);
  lVar2 = LDIVS(10000,lVar2);
  plVar1 = &(sub->heading).value;
  *plVar1 = lVar2 + *plVar1;
  LDIVS(36000,(sub->heading).value + 36000);
  (sub->heading).value = extraout_D0;
  return;
}



/* ---- CODE1.bin:00010fd0 sub_oxygen ---- */

// WARNING: Unknown calling convention

void sub_oxygen(Sub *sub)

{
  int iVar1;
  int iVar2;
  long lVar3;
  bool bVar4;
  bool bVar5;
  
  iVar1 = (sub->depth).value;
  iVar2 = iVar1 + -0x834;
  bVar4 = iVar1 == 0x834;
  if (iVar1 >= 0x835) {
    iVar2 = (sub->oxygen).value;
    bVar4 = (sub->oxygen).value == 0;
  }
  if (!bVar4 && (iVar1 < 0x835 && SBORROW4(iVar1,0x834)) == iVar2 < 0) {
                    // A5 global: sub_settings_oxygen
                    // A5 global: delta_ticks
    lVar3 = LMULS((int)(short)a5_globals_model.sub_settings.oxygen,a5_globals_model.delta_ticks);
    (sub->oxygen).value = (sub->oxygen).value - lVar3;
    if ((sub->oxygen).value < 0) {
                    // A5 global: game_status_sub_afloat
      a5_globals_model.game_status.sub_afloat = SUB_LOST;
      alert(s_Sorry__you_and_your_crew_have_ex_00016167);
    }
  }
  iVar2 = (sub->depth).value;
  bVar5 = SBORROW4(iVar2,0x834);
  iVar1 = iVar2 + -0x834;
  bVar4 = iVar2 == 0x834;
  if (iVar2 < 0x835) {
    iVar2 = (sub->oxygen).value;
    bVar5 = SBORROW4(iVar2,100000);
    iVar1 = iVar2 + -100000;
    bVar4 = iVar2 == 100000;
  }
  if (bVar4 || bVar5 != iVar1 < 0) {
                    // A5 global: sub_settings_oxygen
                    // A5 global: delta_ticks
    lVar3 = LMULS((int)(short)(char)(a5_globals_model.sub_settings.oxygen + 6),
                  a5_globals_model.delta_ticks);
    (sub->oxygen).value = lVar3 + (sub->oxygen).value;
  }
  return;
}



/* ---- CODE1.bin:00011064 draw_oxygen_gauge ---- */

// WARNING: Unknown calling convention

void draw_oxygen_gauge(OxygenGauge *oxygen)

{
  long lVar1;
  long lVar2;
  
  lVar1 = LDIVS(0xb29,oxygen->shown_value);
  lVar2 = LDIVS(0xb29,oxygen->value);
  if (lVar2 != lVar1) {
                    // void SetRect(Rect *rect,short left,short top,short right,short bottom);
                    // Toolbox trap: Pascal stack ABI; arguments and any result slot are supplied by
                    // the caller. Verified stack model: 12 argument bytes at trap entry; 0-byte
                    // result slot.
    __m68k_trap(0xa8a7);
                    // A5 global: gauge_port
                    // void SetPort(GrafPtr port); Toolbox trap: Pascal stack ABI; arguments and any
                    // result slot are supplied by the caller. Verified stack model: 4 argument
                    // bytes at trap entry; 0-byte result slot.
    __m68k_trap(0xa873);
                    // void EraseRect(const Rect *rect); Toolbox trap: Pascal stack ABI; arguments
                    // and any result slot are supplied by the caller. Verified stack model: 4
                    // argument bytes at trap entry; 0-byte result slot.
    __m68k_trap(0xa8a3);
    draw_oxygen_bar(oxygen);
    oxygen->shown_value = oxygen->value;
  }
  return;
}



/* ---- CODE1.bin:000110d6 draw_oxygen_bar ---- */

// WARNING: Unknown calling convention

void draw_oxygen_bar(OxygenGauge *oxygen)

{
                    // A5 global: gauge_port
  __m68k_trap(0xa873);
  LDIVS(0xb29,100000 - oxygen->value);
  __m68k_trap(0xa8a7);
  __m68k_trap(0xa9bc);
  __m68k_trap(0xa8f6);
  if (oxygen->value < 0x2711) {
    __m68k_trap(0xa8bb);
  }
  else {
    __m68k_trap(0xa8bb);
  }
  return;
}



/* ---- CODE1.bin:0001116e sub_power ---- */

// WARNING: Unknown calling convention

void sub_power(Sub *sub)

{
  Propulsion PVar1;
  bool bVar2;
  long lVar3;
  long right;
  
                    // A5 global: game_status_damaged_systems_9
  if ((a5_globals_model.game_status.damaged_systems[9] == SYSTEM_INTACT) || ((sub->fuel).value < 1))
  {
    bVar2 = false;
  }
  else {
    bVar2 = true;
  }
  if (bVar2) {
                    // A5 global: delta_ticks
                    // A5 global: sub_settings_fuel
    lVar3 = LMULS(a5_globals_model.delta_ticks,(int)(short)a5_globals_model.sub_settings.fuel);
    (sub->fuel).value = (sub->fuel).value - lVar3;
  }
  PVar1 = (sub->power).mode;
  if (PVar1 == PROP_DIESEL) {
    if (0 < (sub->fuel).value) {
      lVar3 = long_abs((int)(short)(sub->throttle).setting);
                    // A5 global: sub_settings_fuel
                    // A5 global: delta_ticks
      lVar3 = LMULS((short)a5_globals_model.sub_settings.fuel + lVar3 + -1,
                    a5_globals_model.delta_ticks);
      (sub->fuel).value = (sub->fuel).value - (lVar3 >> 1);
      if ((sub->fuel).value < 1) {
        (sub->power).mode = PROP_OFF;
        draw_power_buttons(&sub->power);
      }
      else {
        if ((a5_globals_model.game_status.damaged_systems[10] == SYSTEM_INTACT) &&
           ((sub->battery).value < 1000000)) {
          bVar2 = true;
        }
        else {
          bVar2 = false;
        }
        if (bVar2) {
          lVar3 = LMULS((short)(char)(a5_globals_model.sub_settings.battery + 1) * 0x14,
                        a5_globals_model.delta_ticks);
          (sub->battery).value = lVar3 + (sub->battery).value;
          if (999999 < (sub->battery).value) {
            (sub->power_flash).kind = FLASH_OFF;
            flash_button(&sub->power_flash);
          }
        }
      }
    }
  }
  else if (PVar1 == PROP_ELECTRIC) {
                    // A5 global: game_status_damaged_systems_10
    if ((a5_globals_model.game_status.damaged_systems[10] == SYSTEM_INTACT) &&
       (0 < (sub->battery).value)) {
      bVar2 = true;
    }
    else {
      bVar2 = false;
    }
    if (bVar2) {
      lVar3 = long_abs((int)(short)(char)((sub->throttle).setting + 1));
                    // A5 global: sub_settings_battery
                    // A5 global: delta_ticks
      right = LMULS(a5_globals_model.delta_ticks,
                    (int)(short)(char)(a5_globals_model.sub_settings.battery + 3));
      lVar3 = LMULS(lVar3,right);
      (sub->battery).value = (sub->battery).value - lVar3;
      if ((sub->battery).value < 1) {
        (sub->power).mode = PROP_OFF;
        draw_power_buttons(&sub->power);
      }
    }
  }
  return;
}



/* ---- CODE1.bin:0001132c sub_depth ---- */

// WARNING: Unknown calling convention

void sub_depth(Sub *sub)

{
  long *plVar1;
  int iVar2;
  DivePlanes DVar3;
  long lVar4;
  Sub **ppSVar5;
  Sub **ppSVar6;
  bool bVar7;
  GrafPort *pGStack_14;
  Sub *local_10 [2];
  
                    // A5 global: game_status_aground
  bVar7 = false;
  if (a5_globals_model.game_status.aground == true) {
    bVar7 = (sub->helm).dive_planes == PLANES_DOWN;
  }
  local_10[0] = sub;
  if (bVar7) {
    pGStack_14 = (GrafPort *)0x11364;
    draw_helm_buttons(&sub->helm);
  }
                    // A5 global: delta_ticks
  pGStack_14 = (GrafPort *)0x11378;
  lVar4 = LMULS(a5_globals_model.delta_ticks,(int)(short)(local_10[0]->helm).dive_planes);
  pGStack_14 = (GrafPort *)0x11386;
  lVar4 = LMULS((int)(short)(char)(a5_globals_model.sub_settings.dive_rate + 1),lVar4);
  ppSVar5 = local_10;
  plVar1 = &(local_10[0]->depth).value;
  *plVar1 = lVar4 + *plVar1;
  DVar3 = (local_10[0]->helm).dive_planes;
  if (DVar3 == PLANES_DOWN) {
    if (((local_10[0]->depth).value < 0x5dd) || (a5_globals_model.map_mode != false)) {
      bVar7 = false;
    }
    else {
      bVar7 = true;
    }
    if ((bVar7) && (a5_globals_model.periscope_mode == false)) {
      bVar7 = true;
    }
    else {
      bVar7 = false;
    }
    if (bVar7) {
      ppSVar5 = (Sub **)&pGStack_14;
      pGStack_14 = a5_globals_model.periscope_port;
      __m68k_trap(0xa91f);
      a5_globals_model.periscope_mode = true;
    }
    if (((short)a5_globals_model.sub_settings.diesel_depth * 1000 < (local_10[0]->depth).value) &&
       ((local_10[0]->power).mode == PROP_DIESEL)) {
      bVar7 = true;
    }
    else {
      bVar7 = false;
    }
    if (bVar7) {
      (local_10[0]->power).mode = PROP_OFF;
      *(undefined4 *)((int)ppSVar5 + -4) = 0x11422;
      draw_power_buttons(&local_10[0]->power);
      (local_10[0]->power_flash).kind = FLASH_OFF;
      *(undefined1 **)((int)ppSVar5 + -4) = &LAB_0001143c;
      flash_button(&local_10[0]->power_flash);
    }
    iVar2 = (local_10[0]->depth).value;
    *(undefined4 *)((int)ppSVar5 + -4) = 0x11454;
    lVar4 = LMULS(iVar2 + -0x1194,0x45);
    *(undefined4 *)((int)ppSVar5 + -4) = 0x11462;
    lVar4 = LDIVS(500,lVar4);
    a5_globals_model.game_status.horizon_y = 0x45 - lVar4;
    if (0x45 < a5_globals_model.game_status.horizon_y) {
      a5_globals_model.game_status.horizon_y = 0x45;
    }
    ppSVar6 = ppSVar5;
    if (5000 < (local_10[0]->depth).value) {
      a5_globals_model.game_status.horizon_y = 0;
    }
  }
  else if (DVar3 == PLANES_UP) {
    if ((local_10[0]->depth).value < 0) {
      (local_10[0]->helm).dive_planes = PLANES_CENTRE;
      pGStack_14 = (GrafPort *)&LAB_000114c0;
      draw_helm_buttons(&local_10[0]->helm);
    }
    pGStack_14 = (GrafPort *)0x114d8;
    lVar4 = LMULS((local_10[0]->depth).value + -0x1194,0x45);
    pGStack_14 = (GrafPort *)0x114e6;
    lVar4 = LDIVS(500,lVar4);
    a5_globals_model.game_status.horizon_y = 0x45 - lVar4;
    if (0x45 < a5_globals_model.game_status.horizon_y) {
      a5_globals_model.game_status.horizon_y = 0x45;
    }
    ppSVar6 = local_10;
    if ((local_10[0]->depth).value < 0x1194) {
      a5_globals_model.game_status.horizon_y = 0x45;
      ppSVar6 = local_10;
    }
  }
  else {
    ppSVar6 = local_10;
    if (DVar3 == PLANES_CENTRE) {
      ppSVar6 = local_10;
    }
  }
  if ((local_10[0]->depth).value < 0x7531) {
    a5_globals_model.sub_condition.pressure_strain = 0;
  }
  else if (a5_globals_model.sub_condition.pressure_strain <
           (short)a5_globals_model.sub_settings.hull_strength * 0xb4) {
    a5_globals_model.sub_condition.pressure_strain =
         a5_globals_model.delta_ticks + a5_globals_model.sub_condition.pressure_strain;
  }
  else {
    *(undefined2 *)((int)ppSVar6 + -2) = 0;
    __m68k_trap(0xa861);
    *(undefined4 *)((int)ppSVar6 + -4) = 0x1157e;
    lVar4 = long_abs(*(short *)((int)ppSVar6 + -2) * 0xe);
    *(undefined4 *)((int)ppSVar6 + -4) = 0x1158a;
    lVar4 = LDIVS(0x8001,lVar4);
    *(undefined4 *)((int)ppSVar6 + -4) = 0x11596;
    damage_subsystem(local_10[0],(DamageSystem)lVar4);
    a5_globals_model.sub_condition.pressure_strain = 0;
  }
  return;
}



/* ---- CODE1.bin:000115a8 torpedo_update ---- */

// WARNING: Unknown calling convention

void torpedo_update(TubePanel *tube_panel)

{
  short sVar1;
  long lVar2;
  int extraout_A0;
  int extraout_A0_00;
  int iVar3;
  undefined1 **ppuVar4;
  undefined1 *apuStack_24 [3];
  long lStack_18;
  int local_14;
  TubePanel *local_10;
  
  ppuVar4 = apuStack_24 + 2;
  local_10 = tube_panel;
  for (local_14 = 1; local_14 < 0xb; local_14 = local_14 + 1) {
    *(undefined4 *)((int)ppuVar4 + -4) = 0x115ea;
    lVar2 = LMULS(local_14,0x26);
    if (0 < *(int *)(lVar2 + extraout_A0 + 0x14)) {
      *(undefined4 *)((int)ppuVar4 + -4) = 0x11606;
      lVar2 = LMULS(local_14,0x26);
      iVar3 = lVar2 + extraout_A0_00;
      apuStack_24[2] = (undefined1 *)(iVar3 + 6);
      *(int *)(iVar3 + 0x14) = *(int *)(iVar3 + 0x14) - a5_globals_model.delta_ticks;
      if (*(char *)(iVar3 + 7) == '\0') {
        *(undefined4 *)((int)ppuVar4 + -4) = 0x11634;
        lStack_18 = LMULS(0xe,a5_globals_model.delta_ticks);
        lVar2 = *(long *)(apuStack_24[2] + 10);
        *(undefined4 *)((int)ppuVar4 + -4) = 0x1164a;
        lVar2 = LDIVS(100,lVar2);
        *(undefined4 *)((int)ppuVar4 + -4) = 0x11650;
        sVar1 = isin((short)lVar2);
        *(undefined4 *)((int)ppuVar4 + -4) = 0x1165a;
        lVar2 = LMULS((int)sVar1,lStack_18);
        *(undefined4 *)((int)ppuVar4 + -4) = 0x11668;
        lVar2 = LDIVS(10000,lVar2);
        *(long *)(apuStack_24[2] + 0x12) = lVar2 + *(int *)(apuStack_24[2] + 0x12);
        lVar2 = *(long *)(apuStack_24[2] + 10);
        *(undefined4 *)((int)ppuVar4 + -4) = 0x11684;
        lVar2 = LDIVS(100,lVar2);
        *(undefined4 *)((int)ppuVar4 + -4) = 0x11690;
        sVar1 = isin((short)lVar2 + 0x5a);
        *(undefined4 *)((int)ppuVar4 + -4) = 0x1169a;
        lVar2 = LMULS((int)sVar1,lStack_18);
        *(undefined4 *)((int)ppuVar4 + -4) = 0x116aa;
        lVar2 = LDIVS(10000,-lVar2);
        *(long *)(apuStack_24[2] + 0x16) = lVar2 + *(int *)(apuStack_24[2] + 0x16);
        lVar2 = *(long *)(apuStack_24[2] + 0x12);
        *(undefined4 *)((int)ppuVar4 + -4) = 0x116c6;
        lVar2 = LDIVS(10,lVar2);
        *(short *)(apuStack_24[2] + 2) = (short)lVar2;
        lVar2 = *(long *)(apuStack_24[2] + 0x16);
        *(undefined4 *)((int)ppuVar4 + -4) = 0x116e0;
        lVar2 = LDIVS(10,lVar2);
        *(short *)(apuStack_24[2] + 4) = (short)lVar2;
      }
      if (*(int *)(apuStack_24[2] + 0xe) < 1) {
        *apuStack_24[2] = 0;
        apuStack_24[2][1] = 0;
        *(GrafPort **)((int)ppuVar4 + -4) = a5_globals_model.gauge_port;
        __m68k_trap(0xa873);
        *(undefined1 **)((int)ppuVar4 + -8) = &LAB_00011714;
        draw_tube_button(local_10,(short)local_14);
        ppuVar4 = (undefined1 **)((int)ppuVar4 + -4);
      }
    }
  }
  return;
}



/* ---- CODE1.bin:0001171e mines_update ---- */

// WARNING: Unknown calling convention

void mines_update(Sub *sub,MissionHeader *mission)

{
  int *piVar1;
  long lVar2;
  long lVar3;
  int unaff_D2;
  int extraout_A0;
  int extraout_A0_00;
  int extraout_A0_01;
  int extraout_A0_02;
  int extraout_A0_03;
  int extraout_A0_04;
  int extraout_A0_05;
  int extraout_A0_06;
  int extraout_A0_07;
  int extraout_A0_08;
  int extraout_A0_09;
  int extraout_A0_10;
  int extraout_A1;
  undefined2 *puVar4;
  undefined2 *puVar5;
  int *piVar6;
  bool bVar7;
  int local_1c;
  Sub *local_18;
  MissionHeader *pMStack_14;
  
  piVar6 = &local_1c;
  local_1c = 1;
  local_18 = sub;
  pMStack_14 = mission;
  do {
                    // A5 global: sub_condition_mine_slots_used
    if (a5_globals_model.sub_condition.mine_slots_used < local_1c) {
      return;
    }
    *(undefined4 *)((int)piVar6 + -4) = 0x11762;
    lVar2 = LMULS(local_1c,0xc);
    if (*(int *)(lVar2 + extraout_A0 + 0x4a) < 1) {
      if (pMStack_14->category == MISSION_MINE) {
        *(undefined4 *)((int)piVar6 + -4) = 0x1178a;
        lVar2 = LMULS(local_1c,0xc);
        if (*(int *)(lVar2 + extraout_A1 + 0x4a) == -32000) goto LAB_0001179c;
        bVar7 = true;
      }
      else {
LAB_0001179c:
        bVar7 = false;
      }
      if ((bVar7) && (a5_globals_model.mission_progress.task_done == TASK_IN_PROGRESS)) {
        bVar7 = true;
      }
      else {
        bVar7 = false;
      }
      if (bVar7) {
        *(undefined4 *)((int)piVar6 + -4) = 0x117c8;
        lVar2 = LMULS(local_1c,0xc);
        *(undefined4 *)(lVar2 + extraout_A0_00 + 0x4a) = 0xffff8300;
        *(undefined4 *)((int)piVar6 + -4) = 0x117e4;
        lVar2 = LMULS(local_1c,0xc);
        lVar2 = *(long *)(lVar2 + extraout_A0_01 + 0x52);
        *(undefined4 *)((int)piVar6 + -4) = 0x117f4;
        lVar2 = LDIVS(5000,lVar2);
        *(undefined4 *)((int)piVar6 + -4) = 0x11806;
        lVar3 = LMULS(3 - lVar2,5);
        *(undefined4 *)((int)piVar6 + -4) = 0x1181c;
        lVar2 = LMULS(0xc,local_1c);
        lVar2 = *(long *)(lVar2 + extraout_A0_02 + 0x4e);
        *(undefined4 *)((int)piVar6 + -4) = 0x11832;
        lVar2 = LDIVS(5000,lVar2);
        if ((int)(short)(char)pMStack_14->target_quadrant == lVar2 + 1 + lVar3) {
          a5_globals_model.mission_progress.mission_count =
               a5_globals_model.mission_progress.mission_count + 1;
          if ((short)(char)pMStack_14->required == a5_globals_model.mission_progress.mission_count)
          {
            if (((char)pMStack_14->hours < '\x0f') ||
               (a5_globals_model.mission_progress.mission_clock <
                (short)(char)pMStack_14->hours * 0xe10)) {
              bVar7 = true;
            }
            else {
              bVar7 = false;
            }
            if (!bVar7) goto LAB_0001189a;
            bVar7 = true;
          }
          else {
LAB_0001189a:
            bVar7 = false;
          }
          if (bVar7) {
            a5_globals_model.mission_progress.task_done = TASK_DONE;
            *(undefined1 **)((int)piVar6 + -4) = &LAB_000118b2;
            alert(s_Mines_laid_successfully__Return_t_00016020);
          }
        }
      }
      if (((char)a5_globals_model.game_status.level < '\x03') &&
         (a5_globals_model.map_mode != false)) {
        bVar7 = true;
      }
      else {
        bVar7 = false;
      }
      if (bVar7) {
        *(GrafPort **)((int)piVar6 + -4) = a5_globals_model.chart_port;
        __m68k_trap(0xa873);
        *(undefined2 *)((int)piVar6 + -6) = 2;
        *(undefined2 *)((int)piVar6 + -8) = 2;
        __m68k_trap(0xa89b);
        *(undefined4 *)((int)piVar6 + -0xc) = 0x118f0;
        lVar2 = LMULS(0xc,local_1c);
        lVar2 = *(long *)(lVar2 + extraout_A0_03 + 0x52);
        *(undefined4 *)((int)piVar6 + -0xc) = 0x11900;
        lVar3 = LDIVS(0x5b,lVar2);
        *(undefined4 *)((int)piVar6 + -0xc) = 0x11914;
        lVar2 = LMULS(local_1c,0xc);
        lVar2 = *(long *)(lVar2 + extraout_A0_04 + 0x4e);
        *(undefined4 *)((int)piVar6 + -0xc) = 0x1192a;
        lVar2 = LDIVS(0x5b,lVar2);
        *(undefined4 *)((int)piVar6 + -0xc) = 0x11938;
        draw_dot((short)lVar2 + 0x12,(short)lVar3);
        *(undefined2 *)((int)piVar6 + -10) = 1;
        puVar4 = (undefined2 *)((int)piVar6 + -0xc);
        piVar6 = (int *)((int)piVar6 + -0xc);
        *puVar4 = 1;
        __m68k_trap(0xa89b);
      }
      if (((char)a5_globals_model.game_status.level < '\x06') &&
         (a5_globals_model.map_mode == false)) {
        bVar7 = true;
      }
      else {
        bVar7 = false;
      }
      if (bVar7) {
        *(undefined4 *)((int)piVar6 + -4) = 0x11970;
        lVar2 = LMULS(local_1c,0xc);
        lVar2 = *(long *)(lVar2 + extraout_A0_05 + 0x4e);
        *(undefined4 *)((int)piVar6 + -4) = 0x11980;
        lVar2 = LDIVS(5000,lVar2);
        bVar7 = false;
        if (*(short *)(unaff_D2 + 0x390) / 5000 == lVar2) {
          *(undefined4 *)((int)piVar6 + -4) = 0x119a6;
          lVar2 = LMULS(local_1c,0xc);
          lVar2 = *(long *)(lVar2 + extraout_A0_06 + 0x52);
          *(undefined4 *)((int)piVar6 + -4) = 0x119b6;
          lVar2 = LDIVS(5000,lVar2);
          bVar7 = *(short *)(unaff_D2 + 0x392) / 5000 == lVar2;
        }
        if (bVar7) {
          *(GrafPort **)((int)piVar6 + -4) = a5_globals_model.mini_chart_port;
          __m68k_trap(0xa873);
          *(undefined2 *)((int)piVar6 + -6) = 2;
          *(undefined2 *)((int)piVar6 + -8) = 2;
          __m68k_trap(0xa89b);
          *(undefined4 *)((int)piVar6 + -0xc) = 0x119ee;
          lVar2 = LMULS(0xc,local_1c);
          lVar2 = *(long *)(lVar2 + extraout_A0_07 + 0x52);
          *(undefined4 *)((int)piVar6 + -0xc) = 0x119fe;
          lVar3 = LDIVS(0x2d,lVar2);
          *(undefined4 *)((int)piVar6 + -0xc) = 0x11a12;
          lVar2 = LMULS(local_1c,0xc);
          lVar2 = *(long *)(lVar2 + extraout_A0_08 + 0x4e);
          *(undefined4 *)((int)piVar6 + -0xc) = 0x11a28;
          lVar2 = LDIVS(0x2d,lVar2);
          *(undefined4 *)((int)piVar6 + -0xc) = 0x11a30;
          draw_dot((short)lVar2,(short)lVar3);
          *(undefined2 *)((int)piVar6 + -10) = 1;
          puVar5 = (undefined2 *)((int)piVar6 + -0xc);
          piVar6 = (int *)((int)piVar6 + -0xc);
          *puVar5 = 1;
          __m68k_trap(0xa89b);
        }
      }
    }
    else {
      *(undefined4 *)((int)piVar6 + -4) = 0x11a50;
      lVar2 = LMULS(local_1c,0xc);
      if (*(int *)(lVar2 + extraout_A0_09 + 0x4a) != -32000) {
        *(undefined4 *)((int)piVar6 + -4) = 0x11a70;
        lVar2 = LMULS(local_1c,0xc);
        piVar1 = (int *)(lVar2 + extraout_A0_10 + 0x4a);
        *piVar1 = *piVar1 - a5_globals_model.mission_delta_ticks;
      }
    }
    local_1c = local_1c + 1;
  } while( true );
}



/* ---- CODE1.bin:00011a84 create_and_set_port ---- */

// WARNING: Unknown calling convention

GrafPort * create_and_set_port(Rect *bounds,short id,short kind)

{
  undefined2 in_D1u;
  
  CtoPStr(s_Untitled_000160c1);
  __m68k_trap(0xa913);
  PtoCStr(s_Untitled_000160c1);
  __m68k_trap(0xa873);
  __m68k_trap(0xa889);
  __m68k_trap(0xa89c);
  __m68k_trap(0xa88a);
  return (GrafPort *)CONCAT22(in_D1u,id);
}



/* ---- CODE1.bin:00011af0 draw_round_gauge ---- */

// WARNING: Unknown calling convention

void draw_round_gauge(Dial *dial)

{
  long lVar1;
  
  lVar1 = LMULS(0x168,dial->needle_value);
  lVar1 = LDIVS(dial->max,lVar1);
  __m68k_trap(0xa873);
  draw_needle(dial->x,dial->y,(short)dial->needle_length,(short)lVar1 + 0x10e);
  return;
}



/* ---- CODE1.bin:00011b50 clear_screen ---- */

// WARNING: Unknown calling convention

void clear_screen(void)

{
  __m68k_trap(0xa8a7);
  __m68k_trap(0xa8a3);
  return;
}



/* ---- CODE1.bin:00011b74 launch_torpedo ---- */

// WARNING: Unknown calling convention

void launch_torpedo(Sub *sub,short tube)

{
  long *plVar1;
  undefined4 extraout_D0;
  ulong uVar2;
  int extraout_A0;
  int iVar3;
  byte local_d;
  
  local_d = (byte)tube;
  uVar2 = LMULU((uint)local_d,0x26);
  iVar3 = uVar2 + extraout_A0;
  *(undefined1 *)(iVar3 + 0xe4) = 0xff;
                    // A5 global: black_pattern
  __m68k_trap(0xa8a5);
  *(long *)(iVar3 + 0xf6) = sub->x;
  *(long *)(iVar3 + 0xfa) = sub->y;
  *(short *)(iVar3 + 0xe6) = sub->x10;
  *(short *)(iVar3 + 0xe8) = sub->y10;
  if ((char)local_d < '\a') {
    *(long *)(iVar3 + 0xee) = (sub->heading).value;
  }
  else {
    LDIVS(36000,(sub->heading).value + 18000);
    *(undefined4 *)(iVar3 + 0xee) = extraout_D0;
  }
  *(int *)(iVar3 + 0xf2) = (short)a5_globals_model.sub_settings.torpedo_speed * 0x546;
  plVar1 = &(sub->tube_panel).torpedoes;
  *plVar1 = *plVar1 + -1;
  draw_torpedo_count(&sub->tube_panel);
  return;
}



/* ---- CODE1.bin:00011c68 draw_torpedo_count ---- */

// WARNING: Unknown calling convention

void draw_torpedo_count(TubePanel *tube_panel)

{
  char acStack_16 [6];
  TubePanel *local_10;
  
                    // A5 global: gauge_port
  __m68k_trap(0xa873);
  __m68k_trap(0xa8a3);
  __m68k_trap(0xa893);
  local_10 = tube_panel;
  integer_to_string(tube_panel->torpedoes,acStack_16);
  __m68k_trap(0xa88a);
  draw_string(acStack_16);
  __m68k_trap(0xa88a);
  return;
}



/* ---- CODE1.bin:00011cc6 draw_periscope_direction_indicator ---- */

// WARNING: Unknown calling convention

void draw_periscope_direction_indicator(Periscope *periscope)

{
                    // A5 global: gauge_port
  __m68k_trap(0xa873);
  __m68k_trap(0xa8a7);
  __m68k_trap(0xa9bc);
  __m68k_trap(0xa8f6);
  return;
}



/* ---- CODE1.bin:00011d10 draw_tube_panel ---- */

// WARNING: Unknown calling convention

void draw_tube_panel(TubePanel *tube_panel)

{
  TubePanel *tube_panel_00;
  long lVar1;
  int extraout_A0;
  int extraout_A0_00;
  int extraout_A0_01;
  int extraout_A0_02;
  int extraout_A0_03;
  int extraout_A0_04;
  int extraout_A0_05;
  undefined4 *puVar2;
  undefined1 *puVar3;
  GrafPort **ppGVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  GrafPort *local_1e;
  char acStack_1a [6];
  int iStack_14;
  TubePanel *local_10;
  
  ppGVar4 = &local_1e;
                    // A5 global: gauge_port
  local_1e = a5_globals_model.gauge_port;
  __m68k_trap(0xa873);
  local_10 = tube_panel;
  for (iStack_14 = 1; iStack_14 < 0xb; iStack_14 = iStack_14 + 1) {
    *(undefined4 *)((int)ppGVar4 + -4) = 0x11d58;
    lVar1 = LMULS(iStack_14,0x26);
    if (*(int *)(lVar1 + extraout_A0 + 0x14) < 1) {
      *(undefined4 *)((int)ppGVar4 + -4) = 0x11d9a;
      lVar1 = LMULS(iStack_14,0x26);
      *(undefined2 *)((int)ppGVar4 + -2) = *(undefined2 *)(lVar1 + extraout_A0_01 + 0x2a);
      *(undefined4 *)((int)ppGVar4 + -6) = 0x11db2;
      lVar1 = LMULS(iStack_14,0x26);
      *(undefined2 *)((int)ppGVar4 + -4) = *(undefined2 *)(lVar1 + extraout_A0_02 + 0x28);
      __m68k_trap(0xa893);
      *(undefined4 *)((int)ppGVar4 + -8) = 0x11dcc;
      lVar1 = LMULS(iStack_14,0x26);
      puVar3 = (undefined1 *)((int)ppGVar4 + -4);
      if (*(char *)(lVar1 + extraout_A0_03 + 7) == '\0') {
        *(undefined4 *)((int)ppGVar4 + -8) = 0x11e30;
        integer_to_string(iStack_14,acStack_1a);
        *(undefined1 **)((int)ppGVar4 + -8) = &LAB_00011e3a;
        draw_string(acStack_1a);
        ppGVar4 = (GrafPort **)((int)ppGVar4 + -4);
      }
      else {
        if (iStack_14 == 10) {
          *(undefined4 *)((int)ppGVar4 + -8) = 0x11df4;
          lVar1 = LMULS(10,0x26);
          *(short *)((int)ppGVar4 + -6) = *(short *)(lVar1 + extraout_A0_04 + 0x2a) + 4;
          *(undefined4 *)((int)ppGVar4 + -10) = 0x11e10;
          lVar1 = LMULS(iStack_14,0x26);
          puVar3 = (undefined1 *)((int)ppGVar4 + -8);
          *(undefined2 *)((int)ppGVar4 + -8) = *(undefined2 *)(lVar1 + extraout_A0_05 + 0x28);
          __m68k_trap(0xa893);
        }
        ppGVar4 = (GrafPort **)(puVar3 + -2);
        *(undefined2 *)(puVar3 + -2) = 0x4d;
        __m68k_trap(0xa883);
      }
    }
    else {
      *(undefined4 *)((int)ppGVar4 + -4) = 0x11d74;
      lVar1 = LMULS(iStack_14,0x26);
      *(long *)((int)ppGVar4 + -4) = lVar1 + extraout_A0_00 + 0x20;
      puVar2 = (undefined4 *)((int)ppGVar4 + -8);
      ppGVar4 = (GrafPort **)((int)ppGVar4 + -8);
      *puVar2 = 0x1000120;
      __m68k_trap(0xa8a5);
    }
  }
  if (local_10->stern_open != DOORS_CLOSED) {
    *(Rect **)((int)ppGVar4 + -4) = &local_10->stern_door_lamp;
    puVar5 = (undefined4 *)((int)ppGVar4 + -8);
    ppGVar4 = (GrafPort **)((int)ppGVar4 + -8);
    *puVar5 = 0x1000120;
    __m68k_trap(0xa8bb);
  }
  if (local_10->bow_open != DOORS_CLOSED) {
    *(Rect **)((int)ppGVar4 + -4) = &local_10->bow_door_lamp;
    puVar6 = (undefined4 *)((int)ppGVar4 + -8);
    ppGVar4 = (GrafPort **)((int)ppGVar4 + -8);
    *puVar6 = 0x1000120;
    __m68k_trap(0xa8bb);
  }
  tube_panel_00 = local_10;
  *(undefined4 *)((int)ppGVar4 + -4) = 0x11e80;
  draw_torpedo_count(tube_panel_00);
  return;
}



/* ---- CODE1.bin:00011e86 draw_periscope_lamp ---- */

// WARNING: Unknown calling convention

void draw_periscope_lamp(Periscope *periscope)

{
                    // A5 global: gauge_port
  __m68k_trap(0xa873);
  __m68k_trap(0xa9bc);
  __m68k_trap(0xa8f6);
  return;
}



/* ---- CODE1.bin:00011ecc flash_button ---- */

// WARNING: Unknown calling convention

void flash_button(Flash *flash)

{
                    // A5 global: gauge_port
                    // void SetPort(GrafPtr port); Toolbox trap: Pascal stack ABI; arguments and any
                    // result slot are supplied by the caller. Verified stack model: 4 argument
                    // bytes at trap entry; 0-byte result slot.
  __m68k_trap(0xa873);
  if (flash->kind == FLASH_ON) {
    if (flash->count == 0) {
      __m68k_trap(0xa8a4);
      flash->count = 0xff;
    }
  }
  else if ((flash->kind == FLASH_OFF) && (flash->count != 0)) {
    __m68k_trap(0xa8a4);
    flash->count = 0;
  }
  return;
}



/* ---- CODE1.bin:00011f42 draw_power_buttons ---- */

// WARNING: Unknown calling convention

void draw_power_buttons(PowerPanel *power)

{
  undefined1 *puVar1;
  undefined4 *puVar2;
  undefined4 auStack_20 [2];
  undefined1 auStack_18 [4];
  int iStack_14;
  
  puVar1 = auStack_18;
  __m68k_trap(0xa873);
  for (iStack_14 = 0; iStack_14 < 3; iStack_14 = iStack_14 + 1) {
    *(Rect **)(puVar1 + -4) = power->buttons + iStack_14;
    puVar2 = (undefined4 *)(puVar1 + -8);
    puVar1 = puVar1 + -8;
    *puVar2 = 0x1000130;
    __m68k_trap(0xa8bb);
  }
  *(Rect **)(puVar1 + -4) = power->buttons + power->mode;
  *(undefined4 *)(puVar1 + -8) = 0x1000120;
  __m68k_trap(0xa8bb);
  return;
}



/* ---- CODE1.bin:00011fb4 draw_needle ---- */

// WARNING: Unknown calling convention

void draw_needle(short x,short y,short length,short degrees)

{
  short sVar1;
  long lVar2;
  undefined2 unaff_D2u;
  
  __m68k_trap(0xa893);
  sVar1 = isin(degrees + 0x5a);
  lVar2 = LMULS((int)sVar1,CONCAT22(unaff_D2u,length));
  LDIVS(10000,lVar2);
  sVar1 = isin(degrees);
  lVar2 = LMULS((int)sVar1,CONCAT22(unaff_D2u,length));
  LDIVS(10000,lVar2);
  __m68k_trap(0xa891);
  return;
}



/* ---- CODE1.bin:00012020 isin ---- */

// WARNING: Unknown calling convention

short isin(short degrees)

{
  short sVar1;
  short sVar2;
  short local_14;
  
  sVar1 = (short)(degrees + 360) % 360;
  sVar2 = sVar1 / 90;
  if (sVar2 == 0) {
    local_14 = *(short *)((int)SHORT_ARRAY_00015f54 + (int)(short)(sVar1 << 1));
  }
  else if (sVar2 == 1) {
    local_14 = *(short *)((int)SHORT_ARRAY_00015f54 + (int)(short)((0xb4 - sVar1) * 2));
  }
  else if (sVar2 == 2) {
    local_14 = -*(short *)((int)SHORT_ARRAY_00015f54 + (int)(short)((sVar1 + -0xb4) * 2));
  }
  else if (sVar2 == 3) {
    local_14 = -*(short *)((int)SHORT_ARRAY_00015f54 + (int)(short)((0x168 - sVar1) * 2));
  }
  return local_14;
}



/* ---- CODE1.bin:000120de radar_update ---- */

// WARNING: Unknown calling convention

void radar_update(GameState *game)

{
  bool bVar1;
  long extraout_D0;
  long lVar2;
  long *plVar3;
  int extraout_A0;
  Sub *sub;
  int extraout_A1;
  int iStack_18;
  
  __m68k_trap(0xa975);
  a5_globals_model.radar_tick = 0;
  a5_globals_model.radar_delta_ticks = -a5_globals_model.last_radar_tick;
  if (0x14 < a5_globals_model.radar_delta_ticks) {
    a5_globals_model.radar_delta_ticks = 0x14;
  }
  a5_globals_model.last_radar_tick = 0;
  if (a5_globals_model.game_status.damaged_systems[2] == SYSTEM_INTACT) {
    __m68k_trap(0xa873);
    plVar3 = &(game->sub).radar_angle;
    if (((game->sub).depth.value < 0x11f9) || ((game->sub).radar_on != RADAR_ON)) {
      bVar1 = false;
    }
    else {
      bVar1 = true;
    }
    if (bVar1) {
      radar_draw_scope(game);
      (game->sub).radar_on = RADAR_OFF;
    }
    if (((game->sub).depth.value < 0x11f8) && ((game->sub).radar_on == RADAR_OFF)) {
      bVar1 = true;
    }
    else {
      bVar1 = false;
    }
    if (bVar1) {
      (game->sub).radar_on = RADAR_ON;
      radar_draw_scope(game);
    }
    if ((game->sub).radar_on == RADAR_ON) {
      *plVar3 = a5_globals_model.radar_delta_ticks + *plVar3;
      LDIVS(0x168,*plVar3);
      *plVar3 = extraout_D0;
      if (*plVar3 != (game->sub).radar_drawn_angle) {
        draw_needle(0x35,0x37,0x27,(short)*plVar3);
        draw_needle(0x35,0x37,0x27,(short)(game->sub).radar_drawn_angle);
        for (iStack_18 = 0; iStack_18 <= (short)(char)(game->sub).mission.ship_count;
            iStack_18 = iStack_18 + 1) {
          lVar2 = LMULS(iStack_18,0xf2);
          if ('\0' < *(char *)(lVar2 + extraout_A0 + 0x5e7)) {
            lVar2 = LMULS(iStack_18,0xf2);
            update_ship_radar_echo((ShipSlot *)(lVar2 + extraout_A1 + 0x5c8),sub);
          }
        }
        (game->sub).radar_drawn_angle = *plVar3;
      }
    }
  }
  return;
}



/* ---- CODE1.bin:000122b2 radar_draw_scope ---- */

// WARNING: Unknown calling convention

void radar_draw_scope(GameState *game)

{
  short *psVar1;
  short sVar2;
  char *pcVar3;
  long lVar4;
  int extraout_A0;
  int extraout_A0_00;
  int extraout_A0_01;
  int extraout_A0_02;
  bool bVar5;
  bool bVar6;
  int local_18;
  
                    // A5 global: game_status_damaged_systems_2
  if ((game->sub).radar_on == RADAR_ON &&
      a5_globals_model.game_status.damaged_systems[2] == SYSTEM_INTACT) {
    draw_needle(0x35,0x37,0x27,(short)(game->sub).radar_drawn_angle);
    for (local_18 = 0; local_18 <= (short)(char)(game->sub).mission.ship_count;
        local_18 = local_18 + 1) {
      lVar4 = LMULS(local_18,0xf2);
      psVar1 = (short *)(lVar4 + extraout_A0 + 0x6ae);
      bVar5 = *psVar1 < 0;
      sVar2 = *psVar1;
      bVar6 = sVar2 == 0;
      if (0 < sVar2) {
        lVar4 = LMULS(local_18,0xf2);
        pcVar3 = (char *)(lVar4 + extraout_A0_00 + 0x5e7);
        bVar5 = *pcVar3 < '\0';
        bVar6 = *pcVar3 == '\0';
      }
      if (!bVar6 && !bVar5) {
        lVar4 = LMULS(0xf2,local_18);
        sVar2 = *(short *)(lVar4 + extraout_A0_01 + 0x6ac);
        lVar4 = LMULS(0xf2,local_18);
        draw_dot(*(short *)(lVar4 + extraout_A0_02 + 0x6aa),sVar2);
      }
    }
  }
                    // A5 global: game_status_damaged_systems_4
  if (a5_globals_model.game_status.damaged_systems[4] == SYSTEM_INTACT) {
    draw_dial_digits(&(game->sub).depth);
  }
                    // A5 global: game_status_damaged_systems_3
  if (a5_globals_model.game_status.damaged_systems[3] == SYSTEM_INTACT) {
    draw_dial_digits(&(game->sub).speed);
  }
                    // A5 global: game_status_damaged_systems_5
  if (a5_globals_model.game_status.damaged_systems[5] == SYSTEM_INTACT) {
    draw_dial_digits(&(game->sub).heading);
  }
  return;
}



/* ---- CODE1.bin:000123ec update_ship_radar_echo ---- */

// WARNING: Unknown calling convention

void update_ship_radar_echo(ShipSlot *ship,Sub *sub)

{
  bool bVar1;
  int right;
  short sVar2;
  short extraout_D0w;
  short sVar3;
  long lVar4;
  short sStack_1e;
  
                    // A5 global: radar_delta_ticks_low_word
  if ((0 < ship->echo_timer) &&
     (ship->echo_timer = ship->echo_timer - a5_globals_model.radar_delta_ticks._2_2_,
     ship->echo_timer < 1)) {
    draw_dot(ship->echo_x,ship->echo_y);
  }
  right = distance(sub->x10,sub->y10,ship->x10,ship->y10);
  if (right < 0xdac) {
    sVar2 = course_to(sub->x10,sub->y10,ship->x10,ship->y10);
    lVar4 = LDIVS(100,(sub->heading).value);
    LDIVS(0x168,(sVar2 - lVar4) + 0x168);
    if (sub->radar_angle < sub->radar_drawn_angle) {
      sStack_1e = (short)sub->radar_drawn_angle + -0x168;
    }
    else {
      sStack_1e = (short)sub->radar_drawn_angle;
    }
    sVar2 = (short)(extraout_D0w + 0x10e) % 0x168;
    if ((sub->radar_angle < (int)sVar2) || (sVar2 <= sStack_1e)) {
      bVar1 = false;
    }
    else {
      bVar1 = true;
    }
    if ((bVar1) && (ship->echo_timer < 1)) {
      bVar1 = true;
    }
    else {
      bVar1 = false;
    }
    if (bVar1) {
      sVar3 = isin(sVar2 + 0x5a);
      lVar4 = LMULS((int)sVar3,right);
      lVar4 = LDIVS(900000,lVar4);
      ship->echo_x = (short)lVar4 + 0x35;
      sVar2 = isin(sVar2 + 0xb4);
      lVar4 = LMULS((int)-sVar2,right);
      lVar4 = LDIVS(900000,lVar4);
      ship->echo_y = (short)lVar4 + 0x37;
      ship->echo_timer = 0x6e;
      draw_dot(ship->echo_x,ship->echo_y);
      play_sound(&snd_radar_echo.header,true);
    }
  }
  return;
}



/* ---- CODE1.bin:000125f0 handle_event ---- */

// WARNING: Globals starting with '_' overlap smaller symbols at the same address
// WARNING: Unknown calling convention

void handle_event(GameState *game)

{
  int extraout_D0;
  int extraout_D0_00;
  int iVar1;
  bool bVar2;
  short sStack_40;
  char cStack_38;
  EventRecord EStack_2c;
  GrafPort *apGStack_1c [2];
  short sStack_14;
  char cStack_12;
  GameState *local_10;
  
  cStack_38 = (char)((uint)&EStack_2c >> 0x18);
  __m68k_trap(0xa970);
  bVar2 = cStack_38 == '\0';
  if (!bVar2) {
    if ((a5_globals_model.copy_protection_failed == 0) ||
       (*(int *)a5_globals_model.copy_protection_clock < 0x14a3)) {
      bVar2 = true;
    }
    else {
      bVar2 = false;
    }
    bVar2 = !bVar2;
  }
  if (!bVar2) {
    local_10 = game;
    if ((EStack_2c.what == autoKey) || (EStack_2c.what == keyDown)) {
      cStack_12 = (char)EStack_2c.message;
      if ((EStack_2c.modifiers & 0x100U) == 0) {
        if (a5_globals_model.game_status.suspended == 0) {
          __m68k_trap(0xa873);
          handle_game_key(game,(char)EStack_2c.message);
          __m68k_trap(0xa9f1);
        }
      }
      else {
        __m68k_trap(0xa93e);
        handle_menu_command((uint)(ushort)(short)(char)EStack_2c.message << 0x10,game);
        __m68k_trap(0xa9f1);
      }
    }
    else if (EStack_2c.what == mouseDown) {
      sStack_40 = (short)((uint)apGStack_1c >> 0x10);
      __m68k_trap(0xa92c);
      sStack_14 = sStack_40;
      if (sStack_40 == 1) {
        __m68k_trap(0xa93d);
        handle_menu_command((int)EStack_2c.where,game);
        __m68k_trap(0xa9f1);
      }
      else if (sStack_40 == 2) {
        __m68k_trap(0xa9b3);
      }
      else if ((sStack_40 == 3) && (a5_globals_model.game_status.suspended == 0)) {
        __m68k_trap(0xa873);
        handle_content_click(apGStack_1c[0],game,&EStack_2c);
      }
    }
    else if (EStack_2c.what == updateEvt) {
      if ((GrafPort *)EStack_2c.message == a5_globals_model.gauge_text_port) {
        redraw_port((GrafPort *)EStack_2c.message,game);
        __m68k_trap(0xa9f1);
        __m68k_trap(0xa922);
        __m68k_trap(0xa923);
        iVar1 = extraout_D0_00;
      }
      else {
        __m68k_trap(0xa922);
        redraw_port((GrafPort *)EStack_2c.message,game);
        __m68k_trap(0xa9f1);
        __m68k_trap(0xa923);
        iVar1 = extraout_D0;
      }
      __m68k_trap(0xa01c);
      if (iVar1 < 10000) {
        __m68k_trap(0xa14d);
        __m68k_trap(0xa04c);
      }
    }
  }
  return;
}



/* ---- CODE1.bin:000127b4 mission_tick ---- */

// WARNING: Globals starting with '_' overlap smaller symbols at the same address
// WARNING: Unknown calling convention

void mission_tick(GameState *game)

{
  int iVar1;
  long lVar2;
  undefined1 *puVar3;
  undefined2 *puVar4;
  undefined4 *puVar5;
  bool bVar6;
  undefined2 uStack_22;
  undefined2 local_20;
  undefined1 uStack_1e;
  undefined1 uStack_1d;
  int iStack_1c;
  int iStack_18;
  int iStack_14;
  GameState *local_10;
  
  local_20 = 0;
  uStack_1e = 0;
  uStack_1d = 0;
  __m68k_trap(0xa975);
  a5_globals_model.last_tick = 0;
  iStack_18 = 0;
  puVar4 = &uStack_22;
  local_10 = game;
  do {
    while (a5_globals_model.game_status.sub_afloat != SUB_AFLOAT) {
      if ((a5_globals_model.game_status.sub_afloat != 1) &&
         (a5_globals_model.game_status.sub_afloat == SUB_LOST)) {
        *(undefined4 *)((int)puVar4 + -4) = 0x12aa2;
        show_sub_lost(local_10);
        *(code **)((int)puVar4 + -4) = show_sub_lost;
        __m68k_trap(0xa9f1);
        *(undefined4 *)((int)puVar4 + -8) = 0x12ab0;
        uStack_1e = confirm_new_game(local_10);
        *(code **)((int)puVar4 + -8) = confirm_new_game;
        __m68k_trap(0xa9f1);
        if ((bool)uStack_1e) {
          a5_globals_model.game_status.sub_afloat = SUB_AFLOAT;
          *(undefined4 *)((int)puVar4 + -0xc) = 0x12ad0;
          redraw_all(local_10);
          *(code **)((int)puVar4 + -0xc) = redraw_all;
          __m68k_trap(0xa9f1);
          a5_globals_model.sub_condition.hull_damage = 0;
          *(undefined4 *)((int)puVar4 + -0x10) = 0x12ae2;
          loadout_dialog(local_10);
          *(code **)((int)puVar4 + -0x10) = loadout_dialog;
          __m68k_trap(0xa9f1);
          *(undefined4 *)((int)puVar4 + -0x14) = 0x12af8;
          draw_torpedo_count(&(local_10->sub).tube_panel);
          *(undefined4 *)((int)puVar4 + -0x14) = 0x12b08;
          draw_mines_left(&local_10->sub);
          puVar4 = (undefined2 *)((int)puVar4 + -0x10);
        }
        else {
          *(undefined1 **)((int)puVar4 + -0xc) = &LAB_00012b10;
          eject_game_disks();
          puVar4 = (undefined2 *)((int)puVar4 + -8);
        }
      }
    }
    *(undefined4 *)((int)puVar4 + -4) = 0;
    __m68k_trap(0xa975);
    iStack_14 = *(int *)((int)puVar4 + -4);
    a5_globals_model.mission_delta_ticks = iStack_14 - iStack_18;
    if (a5_globals_model.mission_delta_ticks < 0x15) {
      *(undefined4 *)((int)puVar4 + -4) = 0x12816;
      a5_globals_model.mission_delta_ticks =
           LMULS((int)(short)a5_globals_model.game_status.time_scale,
                 a5_globals_model.mission_delta_ticks);
    }
    else {
      a5_globals_model.mission_delta_ticks = (short)a5_globals_model.game_status.time_scale * 0x14;
    }
    iStack_18 = iStack_14;
    a5_globals_model.game_status.alarm_cooldown =
         a5_globals_model.game_status.alarm_cooldown - a5_globals_model.mission_delta_ticks;
    a5_globals_model.game_status.attack_cooldown =
         a5_globals_model.game_status.attack_cooldown - a5_globals_model.mission_delta_ticks;
    a5_globals_model.game_status.detection =
         a5_globals_model.game_status.detection - a5_globals_model.mission_delta_ticks;
    if (((char)(local_10->sub).mission.hours < '\x0f') ||
       ((local_10->sub).mission.accomplished != false)) {
      bVar6 = false;
    }
    else {
      bVar6 = true;
    }
    if ((bVar6) && (a5_globals_model.game_status.suspended == 0)) {
      bVar6 = true;
    }
    else {
      bVar6 = false;
    }
    puVar3 = (undefined1 *)puVar4;
    if (bVar6) {
      iStack_1c = a5_globals_model.mission_progress.mission_clock;
      iVar1 = a5_globals_model.mission_delta_ticks + a5_globals_model.mission_progress.mission_clock
      ;
      if (((short)(char)(local_10->sub).mission.hours * 0xe10 <
           a5_globals_model.mission_progress.mission_clock) ||
         (iVar1 <= (short)(char)(local_10->sub).mission.hours * 0xe10)) {
        bVar6 = false;
      }
      else {
        bVar6 = true;
      }
      a5_globals_model.mission_progress.mission_clock = iVar1;
      if (bVar6) {
        *(undefined4 *)((int)puVar4 + -4) = 0x128be;
        alert(s_Your_time_to_complete_this_missi_0001606a);
        *(long *)((int)puVar4 + -4) = a5_globals_model.menus[4];
        puVar3 = (undefined1 *)((int)puVar4 + -6);
        *(undefined2 *)((int)puVar4 + -6) = 4;
        __m68k_trap(0xa93a);
      }
    }
    bVar6 = false;
    if ((int)(short)(char)(local_10->sub).mission.target_quadrant ==
        (int)(short)((local_10->sub).x10 / 5000 + 1) + (short)(3 - (local_10->sub).y10 / 5000) * 5)
    {
      bVar6 = (local_10->sub).mission.category == MISSION_RESCUE;
    }
    puVar4 = (undefined2 *)puVar3;
    if (bVar6) {
      if (((local_10->sub).depth.value < 0x5dc) &&
         (a5_globals_model.mission_progress.task_done == TASK_IN_PROGRESS)) {
        bVar6 = true;
      }
      else {
        bVar6 = false;
      }
      if (bVar6) {
        if (((char)(local_10->sub).mission.hours < '\x0f') ||
           (a5_globals_model.mission_progress.mission_clock <
            (short)(char)(local_10->sub).mission.hours * 0xe10)) {
          bVar6 = true;
        }
        else {
          bVar6 = false;
        }
        if (bVar6) {
          *(undefined2 **)(puVar3 + -4) = &uStack_22;
          lVar2 = (local_10->sub).x;
          *(undefined4 *)(puVar3 + -8) = 0x12978;
          lVar2 = LDIVS(0x38d,lVar2);
          *(short *)(puVar3 + -6) = (short)lVar2 + 0x12;
          lVar2 = (local_10->sub).y;
          *(undefined4 *)(puVar3 + -10) = 0x12992;
          lVar2 = LDIVS(0x38d,lVar2);
          *(short *)(puVar3 + -8) = (short)lVar2;
          __m68k_trap(0xa880);
          puVar3[-10] = 0;
          *(uint *)(puVar3 + -0xe) = CONCAT22(uStack_22,local_20);
          *(long *)(puVar3 + -0x12) = a5_globals_model.hit_region_handles[0];
          __m68k_trap(0xa8e8);
          puVar4 = (undefined2 *)(puVar3 + -0x10);
          if (puVar3[-0x12] != '\0') {
            a5_globals_model.mission_progress.task_done = TASK_DONE;
            *(undefined1 **)(puVar3 + -0x14) = &LAB_000129ba;
            alert(s_Rescue_successful__Return_to_all_00016123);
            puVar4 = (undefined2 *)(puVar3 + -0x10);
          }
        }
      }
    }
    __m68k_trap(0xa9b4);
    if ((a5_globals_model.mission_progress.task_done == TASK_IN_PROGRESS) ||
       ((local_10->sub).mission.accomplished != false)) {
      bVar6 = false;
    }
    else {
      bVar6 = true;
    }
    if (bVar6) {
      iStack_1c = (int)(short)((local_10->sub).x10 / 5000 + 1) +
                  (short)(3 - (local_10->sub).y10 / 5000) * 5;
      bVar6 = iStack_1c == 1 || iStack_1c == 2;
      if (iStack_1c != 1 && iStack_1c != 2) {
        bVar6 = iStack_1c == 6;
      }
      if (!bVar6) {
        bVar6 = iStack_1c == 7;
      }
      if (bVar6) {
        if ((a5_globals_model.mission_progress.mission_clock <
             (short)(char)(local_10->sub).mission.hours * 0xe10) ||
           ((char)(local_10->sub).mission.hours < '\x0f')) {
          bVar6 = true;
        }
        else {
          bVar6 = false;
        }
        if (!bVar6) goto LAB_00012a64;
        bVar6 = true;
      }
      else {
LAB_00012a64:
        bVar6 = false;
      }
      if (bVar6) {
        *(undefined4 *)((int)puVar4 + -4) = 0x12a74;
        mission_complete(local_10);
        puVar5 = (undefined4 *)((int)puVar4 + -4);
        puVar4 = (undefined2 *)((int)puVar4 + -4);
        *puVar5 = mission_complete;
        __m68k_trap(0xa9f1);
      }
    }
    *(undefined4 *)((int)puVar4 + -4) = 0x12a82;
    handle_event(local_10);
    *(undefined4 *)((int)puVar4 + -4) = 0x12a8a;
    game_tick(local_10);
  } while( true );
}



/* ---- CODE1.bin:00012b32 long_abs ---- */

// WARNING: Unknown calling convention
// Register helper: signed value enters D0 and its absolute value returns in D0.

long long_abs(long value)

{
  if (value < 0) {
    value = -value;
  }
  return value;
}



/* ---- CODE1.bin:00012b3a update_gauges ---- */

// WARNING: Unknown calling convention

void update_gauges(Sub *sub)

{
                    // A5 global: game_status_damaged_systems_4
  if (a5_globals_model.game_status.damaged_systems[4] == SYSTEM_INTACT) {
    draw_dial_needle(&sub->depth);
    draw_dial_value(&sub->depth);
  }
                    // A5 global: game_status_damaged_systems_3
  if (a5_globals_model.game_status.damaged_systems[3] == SYSTEM_INTACT) {
    draw_dial_needle(&sub->speed);
    draw_dial_value(&sub->speed);
  }
                    // A5 global: game_status_damaged_systems_5
  if (a5_globals_model.game_status.damaged_systems[5] == SYSTEM_INTACT) {
    draw_dial_needle(&sub->heading);
    draw_dial_value(&sub->heading);
  }
  update_level_readout(&sub->battery);
  update_level_readout(&sub->fuel);
  draw_oxygen_gauge(&sub->oxygen);
  return;
}



/* ---- CODE1.bin:00012bf2 draw_dial_value ---- */

// WARNING: Unknown calling convention

void draw_dial_value(Dial *dial)

{
  long lVar1;
  long lVar2;
  
  lVar1 = LDIVS(100,dial->value);
  lVar2 = LDIVS(100,dial->shown_value);
  if (lVar2 != lVar1) {
    __m68k_trap(0xa873);
    __m68k_trap(0xa8a3);
    draw_dial_digits(dial);
    dial->shown_value = dial->value;
  }
  return;
}



/* ---- CODE1.bin:00012c5a draw_dial_needle ---- */

// WARNING: Unknown calling convention

void draw_dial_needle(Dial *dial)

{
  long lVar1;
  long lVar2;
  
  lVar1 = LMULS(0x168,dial->needle_value);
  lVar1 = LDIVS(dial->max,lVar1);
  lVar2 = LMULS(0x168,dial->value);
  lVar2 = LDIVS(dial->max,lVar2);
  if (lVar1 + 0x10e != lVar2 + 0x10e) {
    __m68k_trap(0xa873);
    draw_needle(dial->x,dial->y,(short)dial->needle_length,(short)(lVar2 + 0x10e));
    draw_needle(dial->x,dial->y,(short)dial->needle_length,(short)(lVar1 + 0x10e));
    dial->needle_value = dial->value;
  }
  return;
}



/* ---- CODE1.bin:00012d1e update_level_readout ---- */

// WARNING: Unknown calling convention

void update_level_readout(LevelGauge *gauge)

{
  long lVar1;
  long lVar2;
  
  lVar1 = LDIVS(1000,gauge->value);
  lVar2 = LDIVS(1000,gauge->shown_value);
  if (lVar2 != lVar1) {
    __m68k_trap(0xa873);
    __m68k_trap(0xa8a3);
    draw_level_readout(gauge);
    gauge->shown_value = gauge->value;
  }
  return;
}



/* ---- CODE1.bin:00012d82 draw_dial_digits ---- */

// WARNING: Unknown calling convention

void draw_dial_digits(Dial *dial)

{
  long value;
  char acStack_1a [10];
  Dial *local_10;
  
                    // A5 global: gauge_text_port
  __m68k_trap(0xa873);
  __m68k_trap(0xa893);
  local_10 = dial;
  value = LDIVS(100,dial->value);
  integer_to_string(value,acStack_1a);
  draw_string(acStack_1a);
  return;
}



/* ---- CODE1.bin:00012dd2 draw_level_readout ---- */

// WARNING: Unknown calling convention

void draw_level_readout(LevelGauge *gauge)

{
  long value;
  char acStack_1a [10];
  LevelGauge *local_10;
  
                    // A5 global: gauge_port
  __m68k_trap(0xa873);
  __m68k_trap(0xa893);
  local_10 = gauge;
  value = LDIVS(1000,gauge->value);
  integer_to_string(value,acStack_1a);
  draw_string(acStack_1a);
  if (local_10->value < local_10->low_level) {
    __m68k_trap(0xa8bb);
  }
  else {
    __m68k_trap(0xa8bb);
  }
  return;
}



/* ---- CODE1.bin:00012e5a reverse_string ---- */

// WARNING: Unknown calling convention

void reverse_string(char *text)

{
  char cVar1;
  int local_1c;
  int local_18;
  
  local_18 = 0;
  local_1c = strlen(text);
  for (; local_1c = local_1c + -1, local_18 < local_1c; local_18 = local_18 + 1) {
    cVar1 = text[local_18];
    text[local_18] = text[local_1c];
    text[local_1c] = cVar1;
  }
  return;
}



/* ---- CODE1.bin:00012ed8 integer_to_string ---- */

// WARNING: Unknown calling convention

void integer_to_string(int value,char *buffer)

{
  int iVar1;
  char extraout_D0b;
  int local_18;
  int local_14;
  
  local_14 = value;
  if (value < 0) {
    local_14 = -value;
  }
  local_18 = 0;
  iVar1 = local_18;
  do {
    local_18 = iVar1;
    LDIVS(10,local_14);
    buffer[local_18] = extraout_D0b + '0';
    local_14 = LDIVS(10,local_14);
    iVar1 = local_18 + 1;
  } while (0 < local_14);
  if (value < 0) {
    buffer[local_18 + 1] = '-';
    iVar1 = local_18 + 2;
  }
  local_18 = iVar1;
  buffer[local_18] = '\0';
  reverse_string(buffer);
  return;
}



/* ---- CODE1.bin:00012f72 draw_view_background ---- */

// WARNING: Unknown calling convention

void draw_view_background(GameState *game)

{
  bool bVar1;
  
                    // A5 global: periscope_port
  __m68k_trap(0xa873);
  if (((game->sub).periscope.up == PERISCOPE_DOWN) ||
     (a5_globals_model.game_status.damaged_systems[0] != SYSTEM_INTACT)) {
    bVar1 = false;
  }
  else {
    bVar1 = true;
  }
  if (bVar1) {
    __m68k_trap(0xa8a7);
    if (a5_globals_model.game_status.daytime == 0) {
      __m68k_trap(0xa8a5);
    }
    else {
      __m68k_trap(0xa8a5);
    }
    draw_water_region();
    draw_crosshair();
  }
  else {
    __m68k_trap(0xa8a7);
    __m68k_trap(0xa8a5);
  }
  return;
}



/* ---- CODE1.bin:0001300e draw_control_panel ---- */

// WARNING: Unknown calling convention

void draw_control_panel(Sub *sub)

{
                    // A5 global: gauge_port
  __m68k_trap(0xa873);
  draw_helm_buttons(&sub->helm);
  if (a5_globals_model.game_status.damaged_systems[4] == SYSTEM_INTACT) {
    draw_round_gauge(&sub->depth);
  }
  if (a5_globals_model.game_status.damaged_systems[3] == SYSTEM_INTACT) {
    draw_round_gauge(&sub->speed);
  }
  if (a5_globals_model.game_status.damaged_systems[5] == SYSTEM_INTACT) {
    draw_round_gauge(&sub->heading);
  }
  draw_level_readout(&sub->battery);
  draw_level_readout(&sub->fuel);
  draw_power_buttons(&sub->power);
  draw_throttle_knob(&sub->throttle);
  (sub->power_flash).count = 0;
  flash_button(&sub->power_flash);
  (sub->damage_flash).count = 0;
  flash_button(&sub->damage_flash);
  draw_periscope_lamp(&sub->periscope);
  draw_periscope_direction_indicator(&sub->periscope);
  draw_tube_panel(&sub->tube_panel);
  draw_oxygen_bar(&sub->oxygen);
  return;
}



/* ---- CODE1.bin:0001312c distance ---- */

// WARNING: Unknown calling convention

int distance(short x1,short y1,short x2,short y2)

{
  int iVar1;
  
  iVar1 = isqrt((int)(short)(y2 - y1) * (int)(short)(y2 - y1) +
                (int)(short)(x2 - x1) * (int)(short)(x2 - x1));
  return iVar1;
}



/* ---- CODE1.bin:00013168 draw_helm_buttons ---- */

// WARNING: Unknown calling convention

void draw_helm_buttons(Helm *helm)

{
  DivePlanes DVar1;
  Rudder RVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  undefined1 *puVar6;
  bool bVar7;
  long alStack_5c [14];
  undefined1 auStack_24 [16];
  undefined1 local_14 [4];
  Helm *local_10;
  
                    // A5 global: gauge_port
  puVar6 = local_14;
  __m68k_trap(0xa873);
  DVar1 = helm->dive_planes;
  if (DVar1 == PLANES_UP) {
    __m68k_trap(0xa8d6);
    puVar6 = auStack_24;
    __m68k_trap(0xa8d6);
  }
  else if (DVar1 == PLANES_DOWN) {
    __m68k_trap(0xa8d6);
    puVar6 = auStack_24;
    __m68k_trap(0xa8d6);
  }
  else if (DVar1 == PLANES_CENTRE) {
    __m68k_trap(0xa8d6);
    puVar6 = auStack_24;
    __m68k_trap(0xa8d6);
  }
  RVar2 = helm->rudder;
  local_10 = helm;
  if (RVar2 == RUDDER_LEFT) {
    *(long *)(puVar6 + -4) = a5_globals_model.hit_region_handles[4];
    *(undefined4 *)(puVar6 + -8) = 0x1000120;
    __m68k_trap(0xa8d6);
    *(long *)(puVar6 + -0xc) = a5_globals_model.hit_region_handles[5];
    puVar3 = (undefined4 *)(puVar6 + -0x10);
    puVar6 = puVar6 + -0x10;
    *puVar3 = 0x1000130;
    __m68k_trap(0xa8d6);
  }
  else if (RVar2 == RUDDER_RIGHT) {
    *(long *)(puVar6 + -4) = a5_globals_model.hit_region_handles[5];
    *(undefined4 *)(puVar6 + -8) = 0x1000120;
    __m68k_trap(0xa8d6);
    *(long *)(puVar6 + -0xc) = a5_globals_model.hit_region_handles[4];
    puVar4 = (undefined4 *)(puVar6 + -0x10);
    puVar6 = puVar6 + -0x10;
    *puVar4 = 0x1000130;
    __m68k_trap(0xa8d6);
  }
  else if (RVar2 == RUDDER_CENTRE) {
    *(long *)(puVar6 + -4) = a5_globals_model.hit_region_handles[5];
    *(undefined4 *)(puVar6 + -8) = 0x1000130;
    __m68k_trap(0xa8d6);
    *(long *)(puVar6 + -0xc) = a5_globals_model.hit_region_handles[4];
    puVar5 = (undefined4 *)(puVar6 + -0x10);
    puVar6 = puVar6 + -0x10;
    *puVar5 = 0x1000130;
    __m68k_trap(0xa8d6);
  }
  bVar7 = false;
  if (local_10->dive_planes == PLANES_CENTRE) {
    bVar7 = local_10->rudder == RUDDER_CENTRE;
  }
  if (bVar7) {
    *(long *)(puVar6 + -4) = a5_globals_model.hit_region_handles[4];
    *(undefined4 *)(puVar6 + -8) = 0x1000130;
    __m68k_trap(0xa8d6);
    *(long *)(puVar6 + -0xc) = a5_globals_model.hit_region_handles[5];
    *(undefined4 *)(puVar6 + -0x10) = 0x1000130;
    __m68k_trap(0xa8d6);
    *(long *)(puVar6 + -0x14) = a5_globals_model.hit_region_handles[6];
    *(undefined4 *)(puVar6 + -0x18) = 0x1000130;
    __m68k_trap(0xa8d6);
    *(long *)(puVar6 + -0x1c) = a5_globals_model.hit_region_handles[7];
    *(undefined4 *)(puVar6 + -0x20) = 0x1000130;
    __m68k_trap(0xa8d6);
    *(Rect **)(puVar6 + -0x24) = &local_10->centered_lamp;
    *(undefined4 *)(puVar6 + -0x28) = 0x1000120;
    __m68k_trap(0xa8bb);
  }
  else {
    *(Rect **)(puVar6 + -4) = &local_10->centered_lamp;
    *(undefined4 *)(puVar6 + -8) = 0x1000130;
    __m68k_trap(0xa8bb);
  }
  return;
}



/* ---- CODE1.bin:000132ac draw_throttle_knob ---- */

// WARNING: Unknown calling convention

void draw_throttle_knob(Throttle *throttle)

{
  __m68k_trap(0xa8a7);
  __m68k_trap(0xa9bc);
  __m68k_trap(0xa8f6);
  return;
}



/* ---- CODE1.bin:00013302 draw_water_region ---- */

// WARNING: Unknown calling convention

void draw_water_region(void)

{
                    // A5 global: periscope_port
  __m68k_trap(0xa873);
  __m68k_trap(0xa8a7);
  __m68k_trap(0xa8a5);
  return;
}



/* ---- CODE1.bin:00013332 lay_mine ---- */

// WARNING: Unknown calling convention

void lay_mine(TubeSlot *tube,Sub *sub,int x10,int y10,int tube_number)

{
  long lVar1;
  ulong uVar2;
  int extraout_A0;
  int extraout_A0_00;
  int extraout_A0_01;
  
  tube->run_time = 3000;
  tube->active = TUBE_FIRED;
  sub->next_mine_slot = sub->next_mine_slot + 1;
  if (sub->next_mine_slot == 0xb) {
    sub->next_mine_slot = 1;
  }
                    // A5 global: sub_condition_mine_slots_used
  if (a5_globals_model.sub_condition.mine_slots_used < (short)(char)sub->next_mine_slot) {
    a5_globals_model.sub_condition.mine_slots_used = (long)(short)(char)sub->next_mine_slot;
                    // A5 global: sub_condition_mine_slots_used
  }
  lVar1 = LMULS(0xe10,tube->mine_delay);
  uVar2 = LMULU((uint)sub->next_mine_slot,0xc);
  *(long *)(uVar2 + extraout_A0 + 0x4a) = lVar1;
  uVar2 = LMULU((uint)sub->next_mine_slot,0xc);
  *(int *)(uVar2 + extraout_A0_00 + 0x4e) = x10;
  uVar2 = LMULU((uint)sub->next_mine_slot,0xc);
  *(int *)(uVar2 + extraout_A0_01 + 0x52) = y10;
  __m68k_trap(0xa8a5);
  if (sub->selected_tube == tube_number) {
    __m68k_trap(0xa873);
    __m68k_trap(0xa8bb);
  }
  return;
}



/* ---- CODE1.bin:00013464 draw_tube_button ---- */

// WARNING: Unknown calling convention

void draw_tube_button(TubePanel *tube_panel,short tube)

{
  undefined2 in_D1u;
  long lVar1;
  int extraout_A0;
  int extraout_A0_00;
  int extraout_A0_01;
  int extraout_A0_02;
  int extraout_A0_03;
  undefined2 *puVar2;
  undefined2 uStack_32;
  short sStack_30;
  undefined2 uStack_2e;
  undefined2 uStack_2c;
  int iStack_2a;
  GrafPort *local_26;
  char acStack_1e [10];
  TubePanel *local_14;
  long lStack_10;
  
  lStack_10 = CONCAT22(in_D1u,tube);
                    // A5 global: gauge_port
  local_26 = a5_globals_model.gauge_port;
  __m68k_trap(0xa873);
  iStack_2a = 0x13488;
  local_14 = tube_panel;
  lVar1 = LMULS(lStack_10,0x26);
  iStack_2a = lVar1 + extraout_A0 + 0x20;
  __m68k_trap(0xa8a3);
  uStack_2e = 1;
  uStack_2c = 0x34a6;
  lVar1 = LMULS(lStack_10,0x26);
  uStack_2c = *(undefined2 *)(lVar1 + extraout_A0_00 + 0x2a);
  sStack_30 = 1;
  uStack_2e = 0x34be;
  lVar1 = LMULS(lStack_10,0x26);
  uStack_2e = *(undefined2 *)(lVar1 + extraout_A0_01 + 0x28);
  __m68k_trap(0xa893);
  uStack_32 = 1;
  sStack_30 = 0x34d8;
  lVar1 = LMULS(lStack_10,0x26);
  puVar2 = &uStack_2e;
  if (*(char *)(lVar1 + extraout_A0_02 + 7) == '\0') {
    uStack_32 = 1;
    sStack_30 = 0x353c;
    integer_to_string(lStack_10,acStack_1e);
    uStack_32 = 1;
    sStack_30 = 0x3546;
    draw_string(acStack_1e);
  }
  else {
    if (lStack_10 == 10) {
      uStack_32 = 1;
      sStack_30 = 0x3500;
      lVar1 = LMULS(10,0x26);
      sStack_30 = *(short *)(lVar1 + extraout_A0_03 + 0x2a) + 4;
      uStack_32 = 0x351c;
      LMULS(lStack_10,0x26);
      puVar2 = &uStack_32;
      __m68k_trap(0xa893);
    }
    *(undefined2 *)((int)puVar2 + -2) = 0x4d;
    __m68k_trap(0xa883);
  }
  return;
}



/* ---- CODE1.bin:0001354c draw_mines_left ---- */

// WARNING: Unknown calling convention

void draw_mines_left(Sub *sub)

{
  char acStack_1a [10];
  Sub *local_10;
  
                    // A5 global: panel_port
  __m68k_trap(0xa873);
  __m68k_trap(0xa8a3);
  __m68k_trap(0xa893);
  local_10 = sub;
  integer_to_string((int)(short)sub->mines,acStack_1a);
  draw_string(acStack_1a);
  return;
}



/* ---- CODE1.bin:000135a0 draw_mine_control_panel ---- */

// WARNING: Unknown calling convention

void draw_mine_control_panel(Sub *sub)

{
  bool bVar1;
  long lVar2;
  int extraout_A0;
  int extraout_A0_00;
  int extraout_A0_01;
  
                    // A5 global: panel_port
  __m68k_trap(0xa873);
  lVar2 = LMULS(sub->selected_tube,0x26);
  if (*(char *)(lVar2 + extraout_A0 + 0xe5) != '\0') {
    lVar2 = LMULS(sub->selected_tube,0x26);
    if (*(char *)(lVar2 + extraout_A0_00 + 0xe4) == '\0') {
      bVar1 = true;
      goto LAB_000135f4;
    }
  }
  bVar1 = false;
LAB_000135f4:
  if (bVar1) {
    __m68k_trap(0xa8bb);
  }
  else {
    __m68k_trap(0xa8bb);
  }
  draw_mines_left(sub);
  lVar2 = LMULS(0x26,sub->selected_tube);
  draw_panel_number(&sub->mine_delay_rect,&sub->mine_delay_position,
                    *(int *)(lVar2 + extraout_A0_01 + 0xea));
  draw_panel_number(&sub->selected_tube_rect,&sub->selected_tube_position,sub->selected_tube);
  return;
}



/* ---- CODE1.bin:00013690 draw_panel_number ---- */

// WARNING: Unknown calling convention

void draw_panel_number(Rect *rect,Point *position,int value)

{
  char acStack_22 [10];
  Rect *local_18;
  Point *pPStack_14;
  
  __m68k_trap(0xa8a3);
  local_18 = rect;
  pPStack_14 = position;
  integer_to_string(value,acStack_22);
  __m68k_trap(0xa893);
  draw_string(acStack_22);
  return;
}



/* ---- CODE1.bin:000136d0 ship_init ---- */

// WARNING: Unknown calling convention

void ship_init(ShipSlot *ship)

{
  ShipClass SVar1;
  short sVar2;
  long lVar3;
  long lVar4;
  long lVar5;
  long lVar6;
  
                    // A5 global: chart_port
  __m68k_trap(0xa873);
  ship->x = ship->waypoint_x[1];
  ship->y = ship->waypoint_y[1];
  ship->next_waypoint = 2;
  ship->armed = SHIP_ARMED;
  ship->echo_timer = 0;
  ship->hit_points = 0x2d;
  lVar3 = LDIVS(10,ship->waypoint_y[2]);
  lVar4 = LDIVS(10,ship->waypoint_x[2]);
  lVar5 = LDIVS(10,ship->waypoint_y[1]);
  lVar6 = LDIVS(10,ship->waypoint_x[1]);
  sVar2 = course_to((short)lVar6,(short)lVar5,(short)lVar4,(short)lVar3);
  ship->course = sVar2 * 100;
  SVar1 = ship->ship_class;
  if (SVar1 == DESTROYER) {
    ship->speed = 0x23;
    ship->armed = SHIP_ARMED;
    ship->hit_points = 0x2d;
  }
  else if (SVar1 == PT_BOAT) {
    ship->speed = 0x1e;
    ship->armed = SHIP_ARMED;
    ship->hit_points = 0x25;
  }
  else if (SVar1 == TROOP_CARRIER) {
    ship->speed = 0x14;
    ship->armed = SHIP_UNARMED;
    ship->hit_points = 0x29;
  }
  else if (SVar1 == TANKER) {
    ship->speed = 0x14;
    ship->armed = SHIP_UNARMED;
    ship->hit_points = 0x27;
  }
  else if (SVar1 == FREIGHTER) {
    ship->speed = 0x14;
    ship->armed = SHIP_UNARMED;
    ship->hit_points = 0x2b;
  }
  return;
}



/* ---- CODE1.bin:00013882 ship_move ---- */

// WARNING: Unknown calling convention

void ship_move(ShipSlot *ship,GameState *game)

{
  short sVar2;
  int extraout_D0;
  DamageSystem system;
  int iVar1;
  int extraout_D0_00;
  long extraout_D0_01;
  long lVar3;
  long lVar4;
  int extraout_A0;
  int extraout_A0_00;
  undefined2 *puVar5;
  bool bVar6;
  undefined2 uStack_78;
  undefined2 uStack_76;
  undefined2 uStack_74;
  char cStack_72;
  undefined1 uStack_71;
  undefined2 uStack_70;
  undefined4 uStack_6e;
  undefined1 uStack_6a;
  undefined1 uStack_69;
  undefined2 uStack_68;
  short sStack_66;
  undefined4 *puStack_64;
  Sub *local_60;
  undefined1 auStack_5c [8];
  undefined4 uStack_54;
  short sStack_50;
  short sStack_4e;
  short sStack_4a;
  short sStack_44;
  short sStack_42;
  int iStack_3c;
  int iStack_38;
  int iStack_34;
  int iStack_30;
  int iStack_2c;
  long lStack_24;
  long lStack_20;
  int iStack_18;
  ShipSlot *local_14;
  GameState *local_10;
  
                    // A5 global: ship_settings_cruise_speed
  a5_globals_model.ship_settings.cruise_speed = a5_globals_model.ship_settings.cruise_speed + 3;
  ship->speed = ship->speed + 8;
  local_60 = &game->sub;
  puStack_64 = (undefined4 *)0x138ce;
  local_14 = ship;
  local_10 = game;
  lVar3 = LDIVS(10,ship->waypoint_x[ship->next_waypoint]);
  sStack_42 = (short)lVar3;
  puStack_64 = (undefined4 *)0x138f8;
  lVar3 = LDIVS(10,local_14->waypoint_y[local_14->next_waypoint]);
  sStack_44 = (short)lVar3;
  if ((*(int *)a5_globals_model.copy_protection_clock < 0x13a2) ||
     (a5_globals_model.copy_protection_failed != 0xff)) {
    bVar6 = false;
  }
  else {
    bVar6 = true;
  }
  if (bVar6) {
    (local_10->sub).mission.ship_count = 0x84;
  }
  puStack_64 = (undefined4 *)0x13946;
  lVar3 = LMULS((short)(char)(a5_globals_model.game_status.level +
                             a5_globals_model.ship_settings.cruise_speed) * 0xdac + 5000,
                a5_globals_model.mission_delta_ticks);
  puStack_64 = (undefined4 *)0x13954;
  lVar3 = LDIVS(10000,lVar3);
  sStack_4a = (short)lVar3;
  bVar6 = false;
  if (local_14->ship_class == SUB_TENDER) {
    bVar6 = local_14->next_waypoint == 0;
  }
  if (bVar6) {
    sStack_4a = sStack_4a << 1;
  }
  puStack_64 = &uStack_54;
  uStack_68 = 1;
  sStack_66 = 0x398a;
  lVar3 = LDIVS(0x38d,local_14->x);
  sStack_66 = (short)lVar3 + 0x12;
  uStack_6a = 0;
  uStack_69 = 1;
  uStack_68 = 0x39a4;
  lVar3 = LDIVS(0x38d,local_14->y);
  uStack_68 = (undefined2)lVar3;
  __m68k_trap(0xa880);
  uStack_6a = 0;
  uStack_6e = uStack_54;
  cStack_72 = (char)((uint)a5_globals_model.hit_region_handles[1] >> 0x18);
  uStack_70 = (undefined2)a5_globals_model.hit_region_handles[1];
  __m68k_trap(0xa8e8);
  if (cStack_72 == '\0') {
    if ((a5_globals_model.game_status.detection < 1) || (local_14->ship_class == SUB_TENDER)) {
      bVar6 = false;
    }
    else {
      bVar6 = true;
    }
    if (bVar6) {
      if (a5_globals_model.ship_settings.aggressive[local_14->ship_class] == 0) {
        uStack_74 = 1;
        cStack_72 = 0x3d;
        uStack_71 = 0x70;
        iVar1 = distance(local_14->x10,local_14->y10,local_60->x10,local_60->y10);
        if (iVar1 < 5000) {
          uStack_74 = 1;
          cStack_72 = 0x3d;
          uStack_71 = 0xa6;
          sVar2 = course_to(local_14->x10,local_14->y10,local_60->x10,local_60->y10);
          iStack_18 = (int)((short)(sVar2 + 0xb4) % 0x168);
          uStack_74 = 1;
          cStack_72 = 0x3d;
          uStack_71 = 0xd4;
          lVar3 = LMULS(0xdac,(int)(short)(char)a5_globals_model.game_status.level + local_14->speed
                       );
          uStack_74 = 1;
          cStack_72 = 0x3d;
          uStack_71 = 0xe2;
          lVar3 = LMULS(a5_globals_model.mission_delta_ticks,lVar3 + 5000);
          uStack_74 = 1;
          cStack_72 = 0x3d;
          uStack_71 = 0xec;
          lVar3 = LDIVS(10000,lVar3);
          sStack_4a = (short)lVar3;
        }
        else {
          uStack_74 = 1;
          cStack_72 = 0x3e;
          uStack_71 = 0x18;
          sVar2 = course_to(local_14->x10,local_14->y10,sStack_42,sStack_44);
          iStack_18 = (int)sVar2;
        }
      }
      else {
        uStack_74 = 1;
        cStack_72 = 0x3b;
        uStack_71 = 0x12;
        sVar2 = course_to(local_14->x10,local_14->y10,
                          (short)a5_globals_model.game_status.last_known_x,
                          (short)a5_globals_model.game_status.last_known_y);
        iStack_18 = (int)sVar2;
        uStack_74 = 1;
        cStack_72 = 0x3b;
        uStack_71 = 0x34;
        lVar3 = LMULS(0xdac,(int)(short)(char)a5_globals_model.game_status.level + local_14->speed);
        uStack_74 = 1;
        cStack_72 = 0x3b;
        uStack_71 = 0x42;
        lVar3 = LMULS(a5_globals_model.mission_delta_ticks,lVar3 + 5000);
        uStack_74 = 1;
        cStack_72 = 0x3b;
        uStack_71 = 0x4c;
        lVar3 = LDIVS(10000,lVar3);
        sStack_4a = (short)lVar3;
        uStack_74 = 1;
        cStack_72 = 0x3b;
        uStack_71 = 0x70;
        iStack_34 = distance(local_14->x10,local_14->y10,
                             (short)a5_globals_model.game_status.last_known_x,
                             (short)a5_globals_model.game_status.last_known_y);
        if ((iStack_34 < (short)(char)a5_globals_model.game_status.level * 0xfa + 500) &&
           (a5_globals_model.game_status.attack_cooldown < 1)) {
          bVar6 = true;
        }
        else {
          bVar6 = false;
        }
        if (bVar6) {
          a5_globals_model.game_status.attack_cooldown = 0x3c;
          uStack_74 = 1;
          cStack_72 = 0x3b;
          uStack_71 = 0xd0;
          iStack_38 = distance(local_60->x10,local_60->y10,local_14->x10,local_14->y10);
          if ((iStack_34 < 0x65) || (2999 < (local_60->depth).value)) {
            bVar6 = false;
          }
          else {
            bVar6 = true;
          }
          if (bVar6) {
            __m68k_trap(0xa975);
            uStack_74 = 1;
            cStack_72 = 0x3c;
            uStack_71 = 0xc;
            LDIVS(3,0);
            if ((extraout_D0 == 0) &&
               (iStack_38 < (short)(char)a5_globals_model.game_status.level * 0xfa + 500)) {
              bVar6 = true;
            }
            else {
              bVar6 = false;
            }
            if ((bVar6) && ('\0' < (char)a5_globals_model.game_status.level)) {
              bVar6 = true;
            }
            else {
              bVar6 = false;
            }
            if (bVar6) {
              uStack_74 = 1;
              cStack_72 = 0x3c;
              uStack_71 = 0x56;
              play_sound(&snd_gunfire.header,true);
              __m68k_trap(0xa975);
              uStack_74 = 1;
              cStack_72 = 0x3c;
              uStack_71 = 0x68;
              LDIVS(0xc,0);
              uStack_74 = 1;
              cStack_72 = 0x3c;
              uStack_71 = 0x72;
              damage_subsystem(local_60,system);
            }
          }
          if ((iStack_34 < 100) && (0x9c4 < (local_60->depth).value)) {
            bVar6 = true;
          }
          else {
            bVar6 = false;
          }
          if (bVar6) {
            uStack_74 = 1;
            cStack_72 = 0x3c;
            uStack_71 = 0xb0;
            lVar3 = LDIVS(10,a5_globals_model.game_status.last_known_depth - (local_60->depth).value
                         );
            uStack_74 = 1;
            cStack_72 = 0x3c;
            uStack_71 = 0xb6;
            lVar3 = long_abs(lVar3);
            uStack_74 = 1;
            cStack_72 = 0x3c;
            uStack_71 = 0xc4;
            iVar1 = distance(0,0,(short)iStack_38,(short)lVar3);
            uStack_74 = 1;
            cStack_72 = 0x3c;
            uStack_71 = 0xd0;
            iStack_3c = LDIVS(10,iVar1);
            if (iStack_3c < 300) {
              uStack_74 = 1;
              cStack_72 = 0x3c;
              uStack_71 = 0xf2;
              play_sound(&snd_depth_charge.header,true);
              if (iStack_3c < 0xe) {
                uStack_74 = 1;
                cStack_72 = 0x3d;
                uStack_71 = 2;
                invert_gauge_panel();
                __m68k_trap(0xa861);
                uStack_74 = 1;
                cStack_72 = 0x3d;
                uStack_71 = 0x18;
                lVar3 = LMULS(0,0xe - iStack_3c);
                uStack_74 = 1;
                cStack_72 = 0x3d;
                uStack_71 = 0x1e;
                lVar3 = long_abs(lVar3);
                uStack_74 = 1;
                cStack_72 = 0x3d;
                uStack_71 = 0x2a;
                iStack_30 = LDIVS(0x8001,lVar3);
                uStack_74 = 1;
                cStack_72 = 0x3d;
                uStack_71 = 0x34;
                invert_gauge_panel();
                uStack_74 = 1;
                cStack_72 = 0x3d;
                uStack_71 = 0x40;
                damage_subsystem(local_60,(DamageSystem)iStack_30);
              }
            }
          }
        }
      }
    }
    else {
      uStack_74 = 1;
      cStack_72 = 0x3e;
      uStack_71 = 0x46;
      sVar2 = course_to(local_14->x10,local_14->y10,sStack_42,sStack_44);
      iStack_18 = (int)sVar2;
    }
  }
  else {
    iStack_2c = (int)(short)(local_14->x10 / 5000 + 1) + (short)(3 - local_14->y10 / 5000) * 5;
    for (iStack_30 = 0; iStack_30 < 0xc; iStack_30 = iStack_30 + 1) {
      if (a5_globals_model.chart_picture_ids[iStack_30] == iStack_2c) {
        sStack_4e = (a5_globals_model.chart_picture_rects[iStack_30].left +
                     a5_globals_model.chart_picture_rects[iStack_30].right + -0x26) * 0x2e;
        sStack_50 = (a5_globals_model.chart_picture_rects[iStack_30].top +
                    a5_globals_model.chart_picture_rects[iStack_30].bottom) * 0x2e;
        uStack_74 = 1;
        cStack_72 = 0x3a;
        uStack_71 = 0x9a;
        sVar2 = course_to(local_14->x10,local_14->y10,sStack_4e,sStack_50);
        iStack_18 = (int)((short)(sVar2 + 0xb4) % 0x168);
      }
    }
  }
  puVar5 = &uStack_70;
  uStack_74 = 1;
  cStack_72 = 0x3e;
  uStack_71 = 0x5a;
  lVar3 = LMULS(100,iStack_18);
  uStack_74 = 1;
  cStack_72 = 0x3e;
  uStack_71 = 0x72;
  LDIVS(36000,(lVar3 - local_14->course) + 36000);
  if (extraout_D0_00 != 0) {
    if (extraout_D0_00 < 18000) {
      uStack_74 = 1;
      cStack_72 = 0x3e;
      uStack_71 = 0x9e;
      lVar3 = LMULS(a5_globals_model.mission_delta_ticks << 1,
                    (int)(short)a5_globals_model.ship_settings.cruise_speed);
      local_14->course = lVar3 + local_14->course;
    }
    else {
      uStack_74 = 1;
      cStack_72 = 0x3e;
      uStack_71 = 0xbe;
      lVar3 = LMULS(a5_globals_model.mission_delta_ticks << 1,
                    (int)(short)a5_globals_model.ship_settings.cruise_speed);
      local_14->course = local_14->course - lVar3;
    }
  }
  uStack_74 = 1;
  cStack_72 = 0x3e;
  uStack_71 = 0xe2;
  LDIVS(36000,local_14->course + 36000);
  local_14->course = extraout_D0_01;
  uStack_74 = 1;
  cStack_72 = 0x3e;
  uStack_71 = 0xfc;
  lVar3 = LDIVS(100,local_14->course);
  uStack_74 = 1;
  cStack_72 = 0x3f;
  uStack_71 = 2;
  sVar2 = isin((short)lVar3);
  uStack_74 = 1;
  cStack_72 = 0x3f;
  uStack_71 = 0x12;
  lVar3 = LDIVS(10000,(int)sVar2 * (int)sStack_4a);
  local_14->x = lVar3 + local_14->x;
  uStack_74 = 1;
  cStack_72 = 0x3f;
  uStack_71 = 0x2e;
  lVar3 = LDIVS(100,local_14->course);
  uStack_74 = 1;
  cStack_72 = 0x3f;
  uStack_71 = 0x3a;
  sVar2 = isin((short)lVar3 + 0x5a);
  uStack_74 = 1;
  cStack_72 = 0x3f;
  uStack_71 = 0x4c;
  lVar3 = LDIVS(10000,-((int)sVar2 * (int)sStack_4a));
  local_14->y = lVar3 + local_14->y;
  uStack_74 = 1;
  cStack_72 = 0x3f;
  uStack_71 = 0x68;
  lVar3 = LDIVS(10,local_14->x);
  local_14->x10 = (short)lVar3;
  uStack_74 = 1;
  cStack_72 = 0x3f;
  uStack_71 = 0x82;
  lVar3 = LDIVS(10,local_14->y);
  local_14->y10 = (short)lVar3;
  if (a5_globals_model.map_mode == false) {
    if (((char)a5_globals_model.game_status.level < '\x06') || (local_14->ship_class == SUB_TENDER))
    {
      bVar6 = true;
    }
    else {
      bVar6 = false;
    }
    puVar5 = &uStack_70;
    if (bVar6) {
      uStack_74 = (undefined2)((uint)a5_globals_model.mini_chart_port >> 0x10);
      cStack_72 = (char)((uint)a5_globals_model.mini_chart_port >> 8);
      uStack_71 = SUB41(a5_globals_model.mini_chart_port,0);
      __m68k_trap(0xa873);
      uStack_78 = 1;
      uStack_76 = 0x4042;
      lStack_20 = LDIVS(50000,local_60->x);
      uStack_78 = 1;
      uStack_76 = 0x4058;
      lStack_24 = LDIVS(50000,local_60->y);
      uStack_76 = 9;
      __m68k_trap(0xa89c);
      uStack_78 = 0x4074;
      lVar3 = LMULS(lStack_24,50000);
      uStack_78 = 0x4086;
      lVar3 = LDIVS(0x1c7,*(int *)(extraout_A0 + 0xce) - lVar3);
      uStack_78 = 0x409a;
      lVar4 = LMULS(50000,lStack_20);
      uStack_78 = 0x40b0;
      lVar4 = LDIVS(0x1c7,*(int *)(extraout_A0_00 + 0xca) - lVar4);
      uStack_78 = 0x40b8;
      draw_dot((short)lVar4,(short)lVar3);
      puVar5 = &uStack_78;
      uStack_78 = 10;
      __m68k_trap(0xa89c);
    }
  }
  else {
    if (((char)a5_globals_model.game_status.level < '\x03') || (local_14->ship_class == SUB_TENDER))
    {
      bVar6 = true;
    }
    else {
      bVar6 = false;
    }
    if (bVar6) {
      uStack_74 = (undefined2)((uint)a5_globals_model.chart_port >> 0x10);
      cStack_72 = (char)((uint)a5_globals_model.chart_port >> 8);
      uStack_71 = SUB41(a5_globals_model.chart_port,0);
      __m68k_trap(0xa873);
      uStack_76 = 9;
      __m68k_trap(0xa89c);
      uStack_78 = 0x3fd4;
      lVar3 = LDIVS(0x38d,local_14->y);
      uStack_78 = 0x3fec;
      lVar4 = LDIVS(0x38d,local_14->x);
      uStack_78 = 0x3ffe;
      draw_dot((short)lVar4 + 0x12,(short)lVar3);
      puVar5 = &uStack_78;
      uStack_78 = 10;
      __m68k_trap(0xa89c);
    }
  }
  *(undefined1 **)((int)puVar5 + -4) = auStack_5c;
  *(short *)((int)puVar5 + -6) = sStack_42 + -200;
  *(short *)((int)puVar5 + -8) = sStack_44 + -200;
  *(short *)((int)puVar5 + -10) = sStack_42 + 200;
  *(short *)((int)puVar5 + -0xc) = sStack_44 + 200;
  __m68k_trap(0xa8a7);
  *(undefined4 **)((int)puVar5 + -0x10) = &uStack_54;
  *(short *)((int)puVar5 + -0x12) = local_14->x10;
  *(short *)((int)puVar5 + -0x14) = local_14->y10;
  __m68k_trap(0xa880);
  *(undefined1 *)((int)puVar5 + -0x16) = 0;
  *(undefined4 *)((int)puVar5 + -0x1a) = uStack_54;
  *(undefined1 **)((int)puVar5 + -0x1e) = auStack_5c;
  __m68k_trap(0xa8ad);
  if ((*(char *)((int)puVar5 + -0x1e) != '\0') &&
     (local_14->next_waypoint = local_14->next_waypoint + 1,
     (char)local_14->waypoint_count < (char)local_14->next_waypoint)) {
    local_14->next_waypoint = local_14->loop_waypoint;
  }
  *(undefined4 *)((int)puVar5 + -0x20) = 0x14146;
  resolve_ship_contacts(local_14,local_10);
  a5_globals_model.ship_settings.cruise_speed = a5_globals_model.ship_settings.cruise_speed + -3;
  local_14->speed = local_14->speed + -8;
  return;
}



/* ---- CODE1.bin:00014158 course_to ---- */

// WARNING: Unknown calling convention

short course_to(short x1,short y1,short x2,short y2)

{
  short sVar1;
  
  sVar1 = y2 - y1;
  __m68k_trap(0xa869);
  __m68k_trap(0xa8c4);
  if ((short)(x2 - x1) < 1) {
    sVar1 = sVar1 + 0xb4;
  }
  return sVar1;
}



/* ---- CODE1.bin:000141aa isqrt ---- */

// WARNING: Unknown calling convention

int isqrt(int value)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  short sVar4;
  
  iVar1 = 0;
  iVar2 = value;
  if (0x7fff < value) {
    iVar2 = 0x7fff;
  }
  while( true ) {
    while (uVar3 = (uint)(iVar2 + iVar1) >> 1, sVar4 = (short)uVar3, value < (int)sVar4 * (int)sVar4
          ) {
      iVar2 = uVar3 - 1;
    }
    if (value < (int)(short)(sVar4 + 1) * (int)(short)(sVar4 + 1)) break;
    iVar1 = uVar3 + 1;
  }
  return uVar3;
}



/* ---- CODE1.bin:000141f2 ship_detect_sub ---- */

// WARNING: Globals starting with '_' overlap smaller symbols at the same address
// WARNING: Unknown calling convention

void ship_detect_sub(ShipSlot *ship,Sub *sub,GameState *game)

{
  Propulsion PVar1;
  long lVar2;
  int *piVar3;
  bool bVar4;
  undefined2 uStack_5c;
  long lStack_5a;
  undefined2 uStack_56;
  long lStack_54;
  undefined2 uStack_50;
  long lStack_4e;
  undefined1 uStack_4a;
  undefined2 uStack_48;
  long lStack_46;
  undefined2 uStack_42;
  long lStack_40;
  int local_3c;
  int iStack_38;
  long lStack_34;
  int iStack_30;
  undefined4 uStack_2c;
  long lStack_28;
  long lStack_24;
  long lStack_20;
  ShipSlot *local_18;
  Sub *pSStack_14;
  
  if (ship->ship_class != SUB_TENDER) {
    lStack_40 = 0x14238;
    local_18 = ship;
    pSStack_14 = sub;
    local_3c = distance((game->sub).ships[0].x10,(game->sub).ships[0].y10,ship->x10,ship->y10);
    if ((local_3c < 2000) && (0 < (game->sub).ships[0].hit_points)) {
      bVar4 = true;
    }
    else {
      bVar4 = false;
    }
    if (bVar4) {
      a5_globals_model.game_status.last_known_x = (long)(game->sub).ships[0].x10;
      a5_globals_model.game_status.last_known_y = (long)(game->sub).ships[0].y10;
      a5_globals_model.game_status.detection = 18000;
      a5_globals_model.mission_progress.tender_alert = 1;
      a5_globals_model.game_status.last_known_depth = 0;
      if (local_3c < 200) {
        (game->sub).ships[0].hit_points = 0;
        lStack_40 = a5_globals_model.menus[7];
        uStack_42 = 5;
        __m68k_trap(0xa93a);
        a5_globals_model.mission_progress.tender_alert = 0;
        a5_globals_model.game_status.detection = 0;
        lStack_46 = 0x142c4;
        radio_message_box(s_MAYDAY____MAYDAY____SUBTENDER_UN_000160ca,true);
        __m68k_trap(0xa9f1);
      }
    }
    else {
      lStack_40 = 0x142fa;
      local_3c = distance(pSStack_14->x10,pSStack_14->y10,local_18->x10,local_18->y10);
      lStack_40 = 0x14314;
      lVar2 = LDIVS(10,(pSStack_14->depth).value);
      lStack_40 = 0x14328;
      iStack_38 = distance(0,0,(short)local_3c,(short)lVar2);
      if (iStack_38 < 0x1195) {
        PVar1 = (pSStack_14->power).mode;
        if (PVar1 == PROP_DIESEL) {
          lStack_24 = 2;
        }
        else if (PVar1 == PROP_ELECTRIC) {
          lStack_24 = 1;
        }
        else if (PVar1 == PROP_OFF) {
          lStack_24 = 0;
        }
        lStack_40 = 0x1438a;
        lVar2 = long_abs((int)(short)(pSStack_14->throttle).setting);
        lStack_40 = 0x14392;
        lVar2 = LMULS(lVar2,lStack_24);
        lStack_40 = 0x1439e;
        lStack_28 = LMULS(lVar2,0x3e);
        __m68k_trap(0xa861);
        uStack_2c = 0xffffffd4;
        lStack_40 = 0x143d8;
        lVar2 = LMULS(lStack_28 + (short)(char)a5_globals_model.game_status.level * 0x14 + -0x2c,
                      0x1194);
        lStack_40 = 0x143e4;
        lStack_34 = LDIVS(iStack_38,lVar2);
        piVar3 = &local_3c;
        if (lStack_34 < 0x30c) {
          if ((local_3c < 0x9c5) && ((pSStack_14->depth).value < 0x1194)) {
            bVar4 = true;
          }
          else {
            bVar4 = false;
          }
          if (bVar4) {
            iStack_30 = 0;
            if (((pSStack_14->depth).value < 0x7d1) || (5000 < (pSStack_14->depth).value)) {
              bVar4 = false;
            }
            else {
              bVar4 = true;
            }
            bVar4 = !bVar4;
            if (!bVar4) {
              bVar4 = (pSStack_14->periscope).up == PERISCOPE_DOWN;
            }
            if (!bVar4) {
              iStack_30 = 200;
            }
            if ((pSStack_14->depth).value < 0x7d1) {
              lStack_40 = 0x14528;
              lVar2 = LDIVS(7,2000 - (pSStack_14->depth).value);
              iStack_30 = lVar2 + 200;
            }
            lStack_40 = 0x14546;
            lStack_20 = LDIVS(0x1c,(pSStack_14->speed).value);
            __m68k_trap(0xa861);
            uStack_2c = 0xffffffff;
            lStack_40 = 0x14582;
            lVar2 = LMULS(lStack_20 +
                          iStack_30 + (short)(char)a5_globals_model.game_status.level * 0x14 + -1,
                          0x9c4);
            lStack_40 = 0x1458e;
            lStack_34 = LDIVS(local_3c,lVar2);
            if (a5_globals_model.game_status.daytime == 0) {
              lStack_34 = lStack_34 >> 1;
            }
            if (899 < lStack_34) {
              a5_globals_model.game_status.detection = 18000;
              a5_globals_model.game_status.last_known_x = (long)pSStack_14->x10;
              a5_globals_model.game_status.last_known_y = (long)pSStack_14->y10;
              a5_globals_model.mission_progress.tender_alert = 0;
              a5_globals_model.game_status.last_known_depth = (pSStack_14->depth).value;
              __m68k_trap(0xa93a);
              a5_globals_model.game_status.time_scale = 1;
              a5_globals_model.game_status.rapid_sub = 0;
              __m68k_trap(0xa945);
              __m68k_trap(0xa93a);
              __m68k_trap(0xa93a);
              __m68k_trap(0xa93a);
              a5_globals_model.game_status.menus_enabled = 0;
            }
          }
        }
        else {
          if (a5_globals_model.game_status.menus_enabled == 0xff) {
            lStack_40 = a5_globals_model.menus[5];
            uStack_42 = 1;
            __m68k_trap(0xa93a);
            a5_globals_model.game_status.time_scale = 1;
            a5_globals_model.game_status.rapid_sub = 0;
            lStack_46 = a5_globals_model.menus[7];
            uStack_48 = 1;
            uStack_4a = 0;
            __m68k_trap(0xa945);
            lStack_4e = a5_globals_model.menus[7];
            uStack_50 = 1;
            __m68k_trap(0xa93a);
            lStack_54 = a5_globals_model.menus[6];
            uStack_56 = 1;
            __m68k_trap(0xa93a);
            lStack_5a = a5_globals_model.menus[6];
            piVar3 = (int *)&uStack_5c;
            uStack_5c = 0xf;
            __m68k_trap(0xa93a);
            a5_globals_model.game_status.menus_enabled = 0;
          }
          a5_globals_model.game_status.detection = 18000;
          a5_globals_model.game_status.last_known_x = (long)pSStack_14->x10;
          a5_globals_model.game_status.last_known_y = (long)pSStack_14->y10;
          a5_globals_model.mission_progress.tender_alert = 0;
          a5_globals_model.game_status.last_known_depth = (pSStack_14->depth).value;
          if (a5_globals_model.game_status.alarm_cooldown < 1) {
            *(undefined4 *)((int)piVar3 + -4) = 0x1448c;
            play_sound(&snd_alarm.header,true);
            a5_globals_model.game_status.alarm_cooldown = 0xf0;
          }
        }
      }
    }
  }
  return;
}



/* ---- CODE1.bin:0001462c draw_dot ---- */

// WARNING: Unknown calling convention

void draw_dot(short h,short v)

{
  __m68k_trap(0xa893);
  __m68k_trap(0xa891);
  return;
}



/* ---- CODE1.bin:00014652 draw_string ---- */

// WARNING: Unknown calling convention

void draw_string(char *text)

{
  char *pcVar1;
  undefined1 *puVar2;
  undefined2 *puVar3;
  undefined2 local_a;
  undefined1 local_8 [4];
  
  puVar2 = local_8;
  pcVar1 = text;
  while( true ) {
    text = (char *)CONCAT31((int3)((uint)text >> 8),*pcVar1);
    if (*pcVar1 == '\0') break;
    puVar3 = (undefined2 *)(puVar2 + -2);
    puVar2 = puVar2 + -2;
    *puVar3 = (short)text;
    __m68k_trap(0xa883);
    pcVar1 = pcVar1 + 1;
  }
  return;
}



/* ---- CODE1.bin:00014668 damage_subsystem ---- */

// WARNING: Unknown calling convention

void damage_subsystem(Sub *sub,DamageSystem system)

{
  undefined3 in_register_00000004;
  undefined4 *puVar1;
  undefined4 uStack_24;
  undefined4 uStack_20;
  GrafPort *pGStack_1c;
  undefined1 auStack_18 [4];
  Sub *pSStack_14;
  int iStack_10;
  
  iStack_10 = CONCAT31(in_register_00000004,system);
  if (a5_globals_model.game_status.damaged_systems[iStack_10] == SYSTEM_INTACT) {
    pGStack_1c = (GrafPort *)0x14692;
    pSStack_14 = sub;
    play_sound(&snd_damage.header,true);
    a5_globals_model.game_status.damaged_systems[iStack_10] = SYSTEM_DAMAGED;
    a5_globals_model.sub_condition.hull_damage =
         iStack_10 + 1 + a5_globals_model.sub_condition.hull_damage;
    if (0x32 < a5_globals_model.sub_condition.hull_damage) {
      a5_globals_model.game_status.sub_afloat = SUB_LOST;
    }
    if (iStack_10 == 0) {
      (pSStack_14->periscope).up = PERISCOPE_DOWN;
      pGStack_1c = a5_globals_model.periscope_port;
      __m68k_trap(0xa873);
      uStack_20 = 0x1000020;
      uStack_24 = 0x1000128;
      __m68k_trap(0xa8a5);
      puVar1 = &uStack_24;
    }
    else {
      puVar1 = (undefined4 *)auStack_18;
      if ((((iStack_10 != 1) && (puVar1 = (undefined4 *)auStack_18, iStack_10 != 2)) &&
          (puVar1 = (undefined4 *)auStack_18, iStack_10 != 3)) &&
         ((puVar1 = (undefined4 *)auStack_18, iStack_10 != 4 &&
          (puVar1 = (undefined4 *)auStack_18, iStack_10 != 5)))) {
        if (iStack_10 == 6) {
          (pSStack_14->tube_panel).bow_open = DOORS_CLOSED;
          puVar1 = (undefined4 *)auStack_18;
        }
        else {
          puVar1 = (undefined4 *)auStack_18;
          if ((iStack_10 != 0xd) && (puVar1 = (undefined4 *)auStack_18, iStack_10 != 0xc)) {
            if (iStack_10 == 7) {
              (pSStack_14->tube_panel).stern_open = DOORS_CLOSED;
              puVar1 = (undefined4 *)auStack_18;
            }
            else if (iStack_10 == 8) {
              pGStack_1c = (GrafPort *)a5_globals_model.menus[7];
              uStack_20 = CONCAT22(uStack_20._0_2_,5);
              __m68k_trap(0xa93a);
              puVar1 = (undefined4 *)((int)&uStack_20 + 2);
            }
            else {
              puVar1 = (undefined4 *)auStack_18;
              if (iStack_10 != 9) {
                if (iStack_10 == 10) {
                  if ((pSStack_14->power).mode == PROP_ELECTRIC) {
                    (pSStack_14->power).mode = PROP_OFF;
                    pGStack_1c = (GrafPort *)&LAB_00014748;
                    draw_power_buttons(&pSStack_14->power);
                  }
                  puVar1 = (undefined4 *)auStack_18;
                }
                else {
                  puVar1 = (undefined4 *)auStack_18;
                  if (iStack_10 == 0xb) {
                    if ((pSStack_14->power).mode == PROP_DIESEL) {
                      (pSStack_14->power).mode = PROP_OFF;
                      pGStack_1c = (GrafPort *)&LAB_00014774;
                      draw_power_buttons(&pSStack_14->power);
                    }
                    puVar1 = (undefined4 *)auStack_18;
                  }
                }
              }
            }
          }
        }
      }
    }
    *(undefined1 **)((int)puVar1 + -4) = &LAB_00014814;
    draw_damage_panel(pSStack_14,(DamageSystem)iStack_10);
  }
  return;
}



/* ---- CODE1.bin:0001481a draw_damage_panel ---- */

// WARNING: Unknown calling convention

void draw_damage_panel(Sub *sub,DamageSystem system)

{
  undefined3 in_register_00000004;
  undefined1 **ppuVar1;
  bool bVar2;
  undefined1 *puStack_4c;
  undefined2 local_48;
  undefined2 uStack_46;
  undefined2 uStack_44;
  GrafPort *local_42;
  undefined2 local_3e;
  undefined2 local_3c;
  undefined2 local_3a;
  undefined2 local_38;
  undefined1 *puStack_36;
  undefined2 local_32;
  undefined2 local_30;
  undefined2 local_2e;
  undefined2 local_2c;
  undefined1 *local_2a;
  char local_26 [2];
  undefined1 auStack_24 [8];
  undefined1 auStack_1c [8];
  Sub *local_14;
  int local_10;
  
  local_10 = CONCAT31(in_register_00000004,system);
  ppuVar1 = (undefined1 **)local_26;
  if (local_10 == 0) {
    local_2a = auStack_1c;
    local_2c = 0x11;
    local_2e = 0x3f;
    local_30 = 0x17;
    ppuVar1 = (undefined1 **)&local_32;
    local_32 = 0x45;
                    // void SetRect(Rect *rect,short left,short top,short right,short bottom);
                    // Toolbox trap: Pascal stack ABI; arguments and any result slot are supplied by
                    // the caller. Verified stack model: 12 argument bytes at trap entry; 0-byte
                    // result slot.
    __m68k_trap(0xa8a7);
  }
  else if (local_10 == 1) {
    local_2a = auStack_1c;
    local_2c = 0x11;
    local_2e = 0x57;
    local_30 = 0x17;
    ppuVar1 = (undefined1 **)&local_32;
    local_32 = 0x5d;
                    // void SetRect(Rect *rect,short left,short top,short right,short bottom);
                    // Toolbox trap: Pascal stack ABI; arguments and any result slot are supplied by
                    // the caller. Verified stack model: 12 argument bytes at trap entry; 0-byte
                    // result slot.
    __m68k_trap(0xa8a7);
  }
  else if (local_10 == 2) {
    local_2a = auStack_1c;
    local_2c = 0x73;
    local_2e = 0x3f;
    local_30 = 0x79;
    ppuVar1 = (undefined1 **)&local_32;
    local_32 = 0x45;
                    // void SetRect(Rect *rect,short left,short top,short right,short bottom);
                    // Toolbox trap: Pascal stack ABI; arguments and any result slot are supplied by
                    // the caller. Verified stack model: 12 argument bytes at trap entry; 0-byte
                    // result slot.
    __m68k_trap(0xa8a7);
  }
  else if (local_10 == 3) {
    local_2a = auStack_1c;
    local_2c = 0x11;
    local_2e = 0x33;
    local_30 = 0x17;
    ppuVar1 = (undefined1 **)&local_32;
    local_32 = 0x39;
                    // void SetRect(Rect *rect,short left,short top,short right,short bottom);
                    // Toolbox trap: Pascal stack ABI; arguments and any result slot are supplied by
                    // the caller. Verified stack model: 12 argument bytes at trap entry; 0-byte
                    // result slot.
    __m68k_trap(0xa8a7);
                    // A5 global: game_status_damaged_systems_3
    if (a5_globals_model.game_status.damaged_systems[3] != SYSTEM_INTACT) {
      puStack_36 = auStack_24;
      local_38 = 0x54;
      local_3a = 0x10;
      local_3c = 0x94;
      local_3e = 0x50;
                    // void SetRect(Rect *rect,short left,short top,short right,short bottom);
                    // Toolbox trap: Pascal stack ABI; arguments and any result slot are supplied by
                    // the caller. Verified stack model: 12 argument bytes at trap entry; 0-byte
                    // result slot.
      __m68k_trap(0xa8a7);
                    // A5 global: gauge_port
      local_42 = a5_globals_model.gauge_port;
                    // void SetPort(GrafPtr port); Toolbox trap: Pascal stack ABI; arguments and any
                    // result slot are supplied by the caller. Verified stack model: 4 argument
                    // bytes at trap entry; 0-byte result slot.
      __m68k_trap(0xa873);
      uStack_44 = 0;
                    // PicHandle GetPicture(short resource_id); Toolbox trap: Pascal stack ABI;
                    // arguments and any result slot are supplied by the caller. Verified stack
                    // model: 2 argument bytes at trap entry; 4-byte result slot.
      __m68k_trap(0xa9bc);
      local_48 = 0x457;
      uStack_46 = 0;
      puStack_4c = auStack_24;
      ppuVar1 = &puStack_4c;
                    // void DrawPicture(PicHandle picture,const Rect *destination); Toolbox trap:
                    // Pascal stack ABI; arguments and any result slot are supplied by the caller.
                    // Verified stack model: 8 argument bytes at trap entry; 0-byte result slot.
      __m68k_trap(0xa8f6);
    }
  }
  else if (local_10 == 4) {
    local_2a = auStack_1c;
    local_2c = 0x11;
    local_2e = 0x33;
    local_30 = 0x17;
    ppuVar1 = (undefined1 **)&local_32;
    local_32 = 0x39;
                    // void SetRect(Rect *rect,short left,short top,short right,short bottom);
                    // Toolbox trap: Pascal stack ABI; arguments and any result slot are supplied by
                    // the caller. Verified stack model: 12 argument bytes at trap entry; 0-byte
                    // result slot.
    __m68k_trap(0xa8a7);
                    // A5 global: game_status_damaged_systems_4
    if (a5_globals_model.game_status.damaged_systems[4] != SYSTEM_INTACT) {
      puStack_36 = auStack_24;
      local_38 = 0xb;
      local_3a = 0x10;
      local_3c = 0x4b;
      local_3e = 0x50;
                    // void SetRect(Rect *rect,short left,short top,short right,short bottom);
                    // Toolbox trap: Pascal stack ABI; arguments and any result slot are supplied by
                    // the caller. Verified stack model: 12 argument bytes at trap entry; 0-byte
                    // result slot.
      __m68k_trap(0xa8a7);
                    // A5 global: gauge_port
      local_42 = a5_globals_model.gauge_port;
                    // void SetPort(GrafPtr port); Toolbox trap: Pascal stack ABI; arguments and any
                    // result slot are supplied by the caller. Verified stack model: 4 argument
                    // bytes at trap entry; 0-byte result slot.
      __m68k_trap(0xa873);
      uStack_44 = 0;
                    // PicHandle GetPicture(short resource_id); Toolbox trap: Pascal stack ABI;
                    // arguments and any result slot are supplied by the caller. Verified stack
                    // model: 2 argument bytes at trap entry; 4-byte result slot.
      __m68k_trap(0xa9bc);
      local_48 = 0x457;
      uStack_46 = 0;
      puStack_4c = auStack_24;
      ppuVar1 = &puStack_4c;
                    // void DrawPicture(PicHandle picture,const Rect *destination); Toolbox trap:
                    // Pascal stack ABI; arguments and any result slot are supplied by the caller.
                    // Verified stack model: 8 argument bytes at trap entry; 0-byte result slot.
      __m68k_trap(0xa8f6);
    }
  }
  else if (local_10 == 5) {
    local_2a = auStack_1c;
    local_2c = 0x11;
    local_2e = 0x33;
    local_30 = 0x17;
    ppuVar1 = (undefined1 **)&local_32;
    local_32 = 0x39;
                    // void SetRect(Rect *rect,short left,short top,short right,short bottom);
                    // Toolbox trap: Pascal stack ABI; arguments and any result slot are supplied by
                    // the caller. Verified stack model: 12 argument bytes at trap entry; 0-byte
                    // result slot.
    __m68k_trap(0xa8a7);
                    // A5 global: game_status_damaged_systems_5
    if (a5_globals_model.game_status.damaged_systems[5] != SYSTEM_INTACT) {
      puStack_36 = auStack_24;
      local_38 = 0x9d;
      local_3a = 0x10;
      local_3c = 0xdd;
      local_3e = 0x50;
                    // void SetRect(Rect *rect,short left,short top,short right,short bottom);
                    // Toolbox trap: Pascal stack ABI; arguments and any result slot are supplied by
                    // the caller. Verified stack model: 12 argument bytes at trap entry; 0-byte
                    // result slot.
      __m68k_trap(0xa8a7);
                    // A5 global: gauge_port
      local_42 = a5_globals_model.gauge_port;
                    // void SetPort(GrafPtr port); Toolbox trap: Pascal stack ABI; arguments and any
                    // result slot are supplied by the caller. Verified stack model: 4 argument
                    // bytes at trap entry; 0-byte result slot.
      __m68k_trap(0xa873);
      uStack_44 = 0;
                    // PicHandle GetPicture(short resource_id); Toolbox trap: Pascal stack ABI;
                    // arguments and any result slot are supplied by the caller. Verified stack
                    // model: 2 argument bytes at trap entry; 4-byte result slot.
      __m68k_trap(0xa9bc);
      local_48 = 0x457;
      uStack_46 = 0;
      puStack_4c = auStack_24;
      ppuVar1 = &puStack_4c;
                    // void DrawPicture(PicHandle picture,const Rect *destination); Toolbox trap:
                    // Pascal stack ABI; arguments and any result slot are supplied by the caller.
                    // Verified stack model: 8 argument bytes at trap entry; 0-byte result slot.
      __m68k_trap(0xa8f6);
    }
  }
  else if ((local_10 == 0xd) || (local_10 == 0xc)) {
    local_2a = auStack_1c;
    local_2c = 0x11;
    local_2e = 0x33;
    local_30 = 0x17;
    ppuVar1 = (undefined1 **)&local_32;
    local_32 = 0x39;
                    // void SetRect(Rect *rect,short left,short top,short right,short bottom);
                    // Toolbox trap: Pascal stack ABI; arguments and any result slot are supplied by
                    // the caller. Verified stack model: 12 argument bytes at trap entry; 0-byte
                    // result slot.
    __m68k_trap(0xa8a7);
  }
  else if (local_10 == 6) {
    local_2a = auStack_1c;
    local_2c = 0x73;
    local_2e = 99;
    local_30 = 0x79;
    ppuVar1 = (undefined1 **)&local_32;
    local_32 = 0x69;
                    // void SetRect(Rect *rect,short left,short top,short right,short bottom);
                    // Toolbox trap: Pascal stack ABI; arguments and any result slot are supplied by
                    // the caller. Verified stack model: 12 argument bytes at trap entry; 0-byte
                    // result slot.
    __m68k_trap(0xa8a7);
  }
  else if (local_10 == 7) {
    local_2a = auStack_1c;
    local_2c = 0x11;
    local_2e = 99;
    local_30 = 0x17;
    ppuVar1 = (undefined1 **)&local_32;
    local_32 = 0x69;
                    // void SetRect(Rect *rect,short left,short top,short right,short bottom);
                    // Toolbox trap: Pascal stack ABI; arguments and any result slot are supplied by
                    // the caller. Verified stack model: 12 argument bytes at trap entry; 0-byte
                    // result slot.
    __m68k_trap(0xa8a7);
  }
  else if (local_10 == 8) {
    local_2a = auStack_1c;
    local_2c = 0x73;
    local_2e = 0x57;
    local_30 = 0x79;
    ppuVar1 = (undefined1 **)&local_32;
    local_32 = 0x5d;
                    // void SetRect(Rect *rect,short left,short top,short right,short bottom);
                    // Toolbox trap: Pascal stack ABI; arguments and any result slot are supplied by
                    // the caller. Verified stack model: 12 argument bytes at trap entry; 0-byte
                    // result slot.
    __m68k_trap(0xa8a7);
  }
  else if (local_10 == 9) {
    local_2a = auStack_1c;
    local_2c = 0x11;
    local_2e = 0x4b;
    local_30 = 0x17;
    ppuVar1 = (undefined1 **)&local_32;
    local_32 = 0x51;
                    // void SetRect(Rect *rect,short left,short top,short right,short bottom);
                    // Toolbox trap: Pascal stack ABI; arguments and any result slot are supplied by
                    // the caller. Verified stack model: 12 argument bytes at trap entry; 0-byte
                    // result slot.
    __m68k_trap(0xa8a7);
  }
  else if (local_10 == 10) {
    local_2a = auStack_1c;
    local_2c = 0x73;
    local_2e = 0x4b;
    local_30 = 0x79;
    ppuVar1 = (undefined1 **)&local_32;
    local_32 = 0x51;
                    // void SetRect(Rect *rect,short left,short top,short right,short bottom);
                    // Toolbox trap: Pascal stack ABI; arguments and any result slot are supplied by
                    // the caller. Verified stack model: 12 argument bytes at trap entry; 0-byte
                    // result slot.
    __m68k_trap(0xa8a7);
  }
  else if (local_10 == 0xb) {
    local_2a = auStack_1c;
    local_2c = 0x73;
    local_2e = 0x33;
    local_30 = 0x79;
    ppuVar1 = (undefined1 **)&local_32;
    local_32 = 0x39;
                    // void SetRect(Rect *rect,short left,short top,short right,short bottom);
                    // Toolbox trap: Pascal stack ABI; arguments and any result slot are supplied by
                    // the caller. Verified stack model: 12 argument bytes at trap entry; 0-byte
                    // result slot.
    __m68k_trap(0xa8a7);
  }
  bVar2 = local_10 == 3 || local_10 == 5;
  if (local_10 != 3 && local_10 != 5) {
    bVar2 = local_10 == 4;
  }
  if (!bVar2) {
    bVar2 = local_10 == 0xd;
  }
  if (!bVar2) {
    bVar2 = local_10 == 0xc;
  }
  local_26[0] = -bVar2;
                    // A5 global: damage_port
  *(GrafPort **)((int)ppuVar1 + -4) = a5_globals_model.damage_port;
                    // void SetPort(GrafPtr port); Toolbox trap: Pascal stack ABI; arguments and any
                    // result slot are supplied by the caller. Verified stack model: 4 argument
                    // bytes at trap entry; 0-byte result slot.
  __m68k_trap(0xa873);
                    // A5 global: game_status_damaged_systems
  bVar2 = false;
                    // A5 global: game_status_damaged_systems_3
                    // A5 global: game_status_damaged_systems_5
                    // A5 global: game_status_damaged_systems_4
                    // A5 global: game_status_damaged_systems_13
  if (((a5_globals_model.game_status.damaged_systems[local_10] == SYSTEM_INTACT) &&
      (bVar2 = local_26[0] == '\0', !bVar2)) &&
     (bVar2 = false,
     ((a5_globals_model.game_status.damaged_systems[3] == SYSTEM_INTACT &&
      a5_globals_model.game_status.damaged_systems[5] == SYSTEM_INTACT) &&
     a5_globals_model.game_status.damaged_systems[4] == SYSTEM_INTACT) &&
     a5_globals_model.game_status.damaged_systems[0xd] == SYSTEM_INTACT)) {
                    // A5 global: game_status_damaged_systems_12
    bVar2 = a5_globals_model.game_status.damaged_systems[0xc] == SYSTEM_INTACT;
  }
  if (bVar2) {
    *(undefined1 **)((int)ppuVar1 + -8) = auStack_1c;
                    // A5 global: white_pattern
    *(undefined4 *)((int)ppuVar1 + -0xc) = 0x1000130;
                    // void FillOval(const Rect *rect,const Pattern pattern); Toolbox trap: Pascal
                    // stack ABI; arguments and any result slot are supplied by the caller. Verified
                    // stack model: 8 argument bytes at trap entry; 0-byte result slot.
    __m68k_trap(0xa8bb);
  }
  else {
    *(undefined1 **)((int)ppuVar1 + -8) = auStack_1c;
                    // A5 global: black_pattern
    *(undefined4 *)((int)ppuVar1 + -0xc) = 0x1000120;
                    // void FillOval(const Rect *rect,const Pattern pattern); Toolbox trap: Pascal
                    // stack ABI; arguments and any result slot are supplied by the caller. Verified
                    // stack model: 8 argument bytes at trap entry; 0-byte result slot.
    __m68k_trap(0xa8bb);
    (sub->damage_flash).kind = FLASH_ON;
    *(undefined4 *)((int)ppuVar1 + -0x10) = 0x14b4e;
    local_14 = sub;
    flash_button(&sub->damage_flash);
  }
  return;
}



/* ---- CODE1.bin:00014b62 resolve_ship_contacts ---- */

// WARNING: Globals starting with '_' overlap smaller symbols at the same address
// WARNING: Unknown calling convention

void resolve_ship_contacts(ShipSlot *ship,GameState *game)

{
  int iVar1;
  int iVar2;
  short y2;
  short x2;
  short y1;
  short x1;
  PeriscopeDirection PVar3;
  bool bVar4;
  short extraout_D0w;
  short extraout_D0w_00;
  long dividend;
  long lVar5;
  int extraout_A0;
  int extraout_A0_00;
  int extraout_A0_01;
  int extraout_A0_02;
  int extraout_A0_03;
  int extraout_A0_04;
  int extraout_A0_05;
  int extraout_A0_06;
  int extraout_A0_07;
  int extraout_A0_08;
  int extraout_A0_09;
  int extraout_A0_10;
  int extraout_A0_11;
  code **ppcVar6;
  undefined1 *puVar7;
  undefined4 *puVar8;
  undefined1 *puVar9;
  undefined1 *puVar10;
  code *pcStack_3e;
  char local_3a [2];
  undefined4 local_38;
  undefined1 auStack_34 [8];
  Sub *local_2c;
  short local_26;
  int local_24;
  int local_1c;
  int local_18;
  ShipSlot *local_14;
  GameState *local_10;
  
  local_2c = &game->sub;
  pcStack_3e = (code *)0x14ba8;
  local_14 = ship;
  local_10 = game;
  local_18 = distance((game->sub).x10,(game->sub).y10,ship->x10,ship->y10);
  if ((local_2c->heading).value < local_14->course) {
    pcStack_3e = (code *)0x14be2;
    LDIVS(0x168,((local_2c->heading).value - local_14->course) + 0x168);
    local_26 = extraout_D0w;
  }
  else {
    pcStack_3e = (code *)0x14c0c;
    LDIVS(0x168,(local_14->course + 0x168) - (local_2c->heading).value);
    local_26 = extraout_D0w_00;
  }
  ppcVar6 = (code **)local_3a;
  if ((local_18 < 1000) && (local_14->ship_class == SUB_TENDER)) {
    bVar4 = true;
  }
  else {
    bVar4 = false;
  }
  if ((bVar4) && (local_26 < 0x33)) {
    bVar4 = true;
  }
  else {
    bVar4 = false;
  }
  if ((bVar4) && ((local_2c->depth).value < 0x7d1)) {
    bVar4 = true;
  }
  else {
    bVar4 = false;
  }
                    // A5 global: game_status_tender_visit
  if ((bVar4) && (a5_globals_model.game_status.tender_visit == 0)) {
    bVar4 = true;
  }
  else {
    bVar4 = false;
  }
  if (bVar4) {
                    // void PurgeMem(MacLong bytes_needed); OS trap: parameter block/register ABI;
                    // D0 normally carries OSErr and A0 the parameter block.
    __m68k_trap(0xa14d);
                    // MacLong CompactMem(MacLong bytes_needed); OS trap: parameter block/register
                    // ABI; D0 normally carries OSErr and A0 the parameter block.
    __m68k_trap(0xa04c);
    pcStack_3e = (code *)0x14c8c;
    tender_resupply(local_10);
    ppcVar6 = &pcStack_3e;
    pcStack_3e = tender_resupply;
                    // void UnloadSeg(ProcPtr routine); Toolbox trap: Pascal stack ABI; arguments
                    // and any result slot are supplied by the caller. Verified stack model: 4
                    // argument bytes at trap entry; 0-byte result slot.
    __m68k_trap(0xa9f1);
                    // A5 global: game_status_tender_visit
    a5_globals_model.game_status.tender_visit = 0xff;
  }
  if ((local_18 < 1000) || (local_14->ship_class != SUB_TENDER)) {
    bVar4 = false;
  }
  else {
    bVar4 = true;
  }
  if (bVar4) {
                    // A5 global: game_status_tender_visit
    a5_globals_model.game_status.tender_visit = 0;
  }
  if (local_18 < 0x19) {
    if ((local_2c->depth).value < 0x11f8) {
                    // A5 global: game_status_sub_afloat
      a5_globals_model.game_status.sub_afloat = SUB_LOST;
      *(undefined4 *)((int)ppcVar6 + -4) = 0x14cea;
      alert(s_Running_into_ships_can_be_hazard_000161a8);
    }
    else if ((local_2c->depth).value < 0x17d4) {
      if ((local_2c->depth).value < 0x11f8) {
        *(undefined4 *)((int)ppcVar6 + -4) = 0x14d1c;
        damage_subsystem(local_2c,SYS_RADAR);
      }
      if ((local_2c->periscope).up != PERISCOPE_DOWN) {
        *(undefined4 *)((int)ppcVar6 + -4) = 0x14d32;
        damage_subsystem(local_2c,SYS_PERISCOPE);
      }
    }
  }
                    // A5 global: resolve_ship_contacts_hit_reported
  a5_globals_model.resolve_ship_contacts_hit_reported = false;
  puVar9 = (undefined1 *)ppcVar6;
  for (local_1c = 1; local_1c < 0xb; local_1c = local_1c + 1) {
    *(undefined4 **)(puVar9 + -4) = &local_38;
    *(undefined4 *)(puVar9 + -8) = 0x14d72;
    lVar5 = LMULS(local_1c,0x26);
    *(short *)(puVar9 + -6) = *(short *)(lVar5 + extraout_A0 + 0xe6) / 0x5b + -0x12;
    *(undefined4 *)(puVar9 + -10) = 0x14d96;
    lVar5 = LMULS(local_1c,0x26);
    *(short *)(puVar9 + -8) = *(short *)(lVar5 + extraout_A0_00 + 0xe8) / 0x5b;
                    // void SetPt(Point *point,short h,short v); Toolbox trap: Pascal stack ABI;
                    // arguments and any result slot are supplied by the caller. Verified stack
                    // model: 8 argument bytes at trap entry; 0-byte result slot.
    __m68k_trap(0xa880);
    puVar9[-10] = 0;
    *(undefined4 *)(puVar9 + -0xe) = local_38;
                    // A5 global: hit_region_handles_2
    *(long *)(puVar9 + -0x12) = a5_globals_model.hit_region_handles[2];
                    // Boolean PtInRgn(Point point,RgnHandle region); Toolbox trap: Pascal stack
                    // ABI; arguments and any result slot are supplied by the caller. Verified stack
                    // model: 8 argument bytes at trap entry; 2-byte result slot.
    __m68k_trap(0xa8e8);
    if (puVar9[-0x12] != '\0') {
      *(undefined4 *)(puVar9 + -0x14) = 0x14dcc;
      lVar5 = LMULS(local_1c,0x26);
      *(undefined1 *)(lVar5 + extraout_A0_01 + 0xe4) = 0;
    }
    *(undefined4 *)(puVar9 + -0x14) = 0x14de4;
    lVar5 = LMULS(local_1c,0x26);
    puVar7 = puVar9 + -0x10;
    if (*(char *)(lVar5 + extraout_A0_02 + 0xe4) != '\0') {
      *(undefined4 *)(puVar9 + -0x14) = 0x14e00;
      lVar5 = LMULS(local_1c,0xf2);
      iVar1 = *(int *)(lVar5 + extraout_A0_03 + 0x6a2);
      iVar2 = (local_10->sub).heading.value;
      PVar3 = (local_10->sub).periscope.direction;
      *(undefined4 *)(puVar9 + -0x14) = 0x14e30;
      LDIVS(36000,(iVar1 - iVar2) + (short)(char)PVar3 * -9000 + 0x11f1c);
      *(undefined4 *)(puVar9 + -0x14) = 0x14e3c;
      lVar5 = LDIVS(3000,dividend);
      local_3a[0] = (char)lVar5;
      if ((local_3a[0] == '\0') || (local_3a[0] == '\x06')) {
        local_24 = 0x32;
      }
      else if ((((local_3a[0] == '\x01') || (local_3a[0] == '\a')) || (local_3a[0] == '\x05')) ||
              (local_3a[0] == '\v')) {
        local_24 = 100;
      }
      else if (((local_3a[0] == '\x02') || (local_3a[0] == '\x04')) ||
              ((local_3a[0] == '\b' || (local_3a[0] == '\n')))) {
        local_24 = 0x96;
      }
      else if ((local_3a[0] == '\x03') || (local_3a[0] == '\t')) {
        local_24 = 200;
      }
      else {
        local_24 = 0x32;
      }
      *(undefined4 *)(puVar9 + -0x14) = 0x14ee6;
      lVar5 = LMULS(0x26,local_1c);
      y2 = *(short *)(lVar5 + extraout_A0_04 + 0xe8);
      *(undefined4 *)(puVar9 + -0x14) = 0x14f04;
      lVar5 = LMULS(local_1c,0x26);
      x2 = *(short *)(lVar5 + extraout_A0_05 + 0xe6);
      y1 = local_14->y10;
      x1 = local_14->x10;
      *(undefined4 *)(puVar9 + -0x14) = 0x14f2a;
      local_18 = distance(x1,y1,x2,y2);
      puVar7 = puVar9 + -0x10;
      if (local_18 < local_24) {
        *(undefined4 *)(puVar9 + -0x14) = 0x14f48;
        lVar5 = LMULS(local_1c,0x26);
        puVar7 = puVar9 + -0x10;
        *(undefined1 *)(lVar5 + extraout_A0_06 + 0xe4) = 0;
        if (0x32 < local_18) {
          local_18 = 0x32;
        }
                    // A5 global: game_status_level
                    // A5 global: ship_settings_hull_hardness
        local_14->hit_points =
             local_14->hit_points -
             (('\t' - a5_globals_model.game_status.level) *
              ('\a' - a5_globals_model.ship_settings.hull_hardness[local_14->ship_class]) +
             ('3' - (char)local_18));
                    // A5 global: resolve_ship_contacts_hit_reported
        if ((local_14->hit_points < 1) &&
           (a5_globals_model.resolve_ship_contacts_hit_reported == false)) {
          bVar4 = true;
        }
        else {
          bVar4 = false;
        }
        if (bVar4) {
                    // A5 global: resolve_ship_contacts_hit_reported
          a5_globals_model.resolve_ship_contacts_hit_reported = true;
          *(undefined4 *)(puVar9 + -0x14) = 0x14fe4;
          ship_hit(local_14,&(local_10->sub).mission,local_10,HIT_SUNK);
          puVar7 = puVar9 + -0x14;
          *(code **)(puVar9 + -0x14) = ship_hit;
                    // void UnloadSeg(ProcPtr routine); Toolbox trap: Pascal stack ABI; arguments
                    // and any result slot are supplied by the caller. Verified stack model: 4
                    // argument bytes at trap entry; 0-byte result slot.
          __m68k_trap(0xa9f1);
        }
                    // A5 global: resolve_ship_contacts_hit_reported
        if (a5_globals_model.resolve_ship_contacts_hit_reported == false) {
          *(undefined4 *)(puVar7 + -4) = 0x1500c;
          ship_hit(local_14,&(local_10->sub).mission,local_10,HIT_DAMAGED);
          puVar8 = (undefined4 *)(puVar7 + -4);
          puVar7 = puVar7 + -4;
          *puVar8 = ship_hit;
                    // void UnloadSeg(ProcPtr routine); Toolbox trap: Pascal stack ABI; arguments
                    // and any result slot are supplied by the caller. Verified stack model: 4
                    // argument bytes at trap entry; 0-byte result slot.
          __m68k_trap(0xa9f1);
        }
      }
    }
    puVar9 = puVar7;
  }
                    // A5 global: resolve_ship_contacts_hit_reported
  a5_globals_model.resolve_ship_contacts_hit_reported = false;
                    // A5 global: sub_condition_mine_slots_used
  for (local_1c = 1; local_1c <= a5_globals_model.sub_condition.mine_slots_used;
      local_1c = local_1c + 1) {
    *(undefined4 *)(puVar9 + -4) = 0x15052;
    lVar5 = LMULS(local_1c,0xc);
    puVar10 = puVar9;
    if (*(int *)(lVar5 + extraout_A0_07 + 0x13c) < 1) {
      *(undefined1 **)(puVar9 + -4) = auStack_34;
      *(undefined4 *)(puVar9 + -8) = 0x15072;
      lVar5 = LMULS(local_1c,0xc);
      *(short *)(puVar9 + -6) = (short)*(undefined4 *)(lVar5 + extraout_A0_08 + 0x140) + -0x5b;
      *(undefined4 *)(puVar9 + -10) = 0x15092;
      lVar5 = LMULS(local_1c,0xc);
      *(short *)(puVar9 + -8) = (short)*(undefined4 *)(lVar5 + extraout_A0_09 + 0x144) + -0x5b;
      *(undefined4 *)(puVar9 + -0xc) = 0x150b2;
      lVar5 = LMULS(local_1c,0xc);
      *(short *)(puVar9 + -10) = (short)*(undefined4 *)(lVar5 + extraout_A0_10 + 0x140) + 0x5b;
      *(undefined4 *)(puVar9 + -0xe) = 0x150d2;
      lVar5 = LMULS(local_1c,0xc);
      *(short *)(puVar9 + -0xc) = (short)*(undefined4 *)(lVar5 + extraout_A0_11 + 0x144) + 0x5b;
                    // void SetRect(Rect *rect,short left,short top,short right,short bottom);
                    // Toolbox trap: Pascal stack ABI; arguments and any result slot are supplied by
                    // the caller. Verified stack model: 12 argument bytes at trap entry; 0-byte
                    // result slot.
      __m68k_trap(0xa8a7);
      *(undefined4 **)(puVar9 + -0x10) = &local_38;
      *(short *)(puVar9 + -0x12) = local_14->x10;
      *(short *)(puVar9 + -0x14) = local_14->y10;
                    // void SetPt(Point *point,short h,short v); Toolbox trap: Pascal stack ABI;
                    // arguments and any result slot are supplied by the caller. Verified stack
                    // model: 8 argument bytes at trap entry; 0-byte result slot.
      __m68k_trap(0xa880);
      puVar9[-0x16] = 0;
      *(undefined4 *)(puVar9 + -0x1a) = local_38;
      *(undefined1 **)(puVar9 + -0x1e) = auStack_34;
                    // Boolean PtInRect(Point point,const Rect *rect); Toolbox trap: Pascal stack
                    // ABI; arguments and any result slot are supplied by the caller. Verified stack
                    // model: 8 argument bytes at trap entry; 2-byte result slot.
      __m68k_trap(0xa8ad);
      puVar10 = puVar9 + -0x1c;
      if (puVar9[-0x1e] != '\0') {
        local_14->hit_points = 0;
        *(undefined4 *)(puVar9 + -0x20) = 0x15128;
        remove_mine(&local_10->sub,(short)local_1c);
        puVar10 = puVar9 + -0x1c;
                    // A5 global: resolve_ship_contacts_hit_reported
        if (a5_globals_model.resolve_ship_contacts_hit_reported == false) {
                    // A5 global: resolve_ship_contacts_hit_reported
          a5_globals_model.resolve_ship_contacts_hit_reported = true;
          *(undefined4 *)(puVar9 + -0x20) = 0x15154;
          ship_hit(local_14,&(local_10->sub).mission,local_10,HIT_SUNK);
          puVar10 = puVar9 + -0x20;
          *(code **)(puVar9 + -0x20) = ship_hit;
                    // void UnloadSeg(ProcPtr routine); Toolbox trap: Pascal stack ABI; arguments
                    // and any result slot are supplied by the caller. Verified stack model: 4
                    // argument bytes at trap entry; 0-byte result slot.
          __m68k_trap(0xa9f1);
        }
      }
    }
    puVar9 = puVar10;
  }
  return;
}



/* ---- CODE1.bin:00015164 delay_ticks ---- */

// WARNING: Unknown calling convention

void delay_ticks(long ticks)

{
  __m68k_trap(0xa975);
  do {
    __m68k_trap(0xa975);
  } while (-(ticks >> 4) < 0);
  return;
}



/* ---- CODE1.bin:000151b0 copy_rect ---- */

// WARNING: Unknown calling convention

void copy_rect(Rect *source,Rect *destination)

{
  short sVar1;
  
  sVar1 = source->left;
  destination->top = source->top;
  destination->left = sVar1;
  sVar1 = source->right;
  destination->bottom = source->bottom;
  destination->right = sVar1;
  return;
}



/* ---- CODE1.bin:000151ba draw_periscope_view ---- */

// WARNING: Unknown calling convention

void draw_periscope_view(GameState *game)

{
  short sVar1;
  char cVar2;
  PeriscopeDirection PVar3;
  uint uVar4;
  short sVar7;
  int extraout_D0;
  long dividend;
  long left;
  int iVar5;
  uint uVar6;
  int extraout_D0_00;
  long left_00;
  long lVar8;
  int extraout_A0;
  int extraout_A0_00;
  int extraout_A0_01;
  int extraout_A0_02;
  int extraout_A0_03;
  int extraout_A0_04;
  int extraout_A0_05;
  undefined2 *puVar9;
  undefined1 *puVar10;
  undefined1 *puVar11;
  bool bVar12;
  bool bVar13;
  int aiStack_106 [3];
  undefined2 auStack_fa [2];
  undefined4 uStack_f6;
  int aiStack_f2 [2];
  undefined4 uStack_ea;
  undefined2 auStack_e6 [2];
  undefined1 auStack_e2 [4];
  undefined1 auStack_de [4];
  undefined4 uStack_da;
  undefined2 local_d6;
  short local_d4;
  undefined4 *puStack_d2;
  GrafPort *local_ce;
  undefined4 uStack_ca;
  undefined1 auStack_c6 [14];
  Rect RStack_b8;
  int *piStack_b0;
  short sStack_ac;
  short sStack_aa;
  int iStack_a8;
  int iStack_a4;
  int local_9c;
  undefined2 auStack_96 [19];
  int aiStack_70 [10];
  int aiStack_48 [10];
  int iStack_20;
  int iStack_1c;
  uint local_18;
  int iStack_14;
  GameState *local_10;
  
  local_10 = game;
  local_9c = 0;
                    // A5 global: map_mode
  if (!a5_globals_model.map_mode) {
                    // A5 global: periscope_mode
    if (a5_globals_model.periscope_mode) {
                    // A5 global: periscope_port
      local_ce = a5_globals_model.periscope_port;
    }
    else {
                    // A5 global: view_port
      local_ce = a5_globals_model.view_port;
    }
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
    if ((bVar13) || (!a5_globals_model.periscope_mode)) {
      bVar13 = true;
    }
    else {
      bVar13 = false;
    }
    if (bVar13) {
      for (local_18 = 0; (int)local_18 <= (int)(short)(char)(local_10->sub).mission.ship_count;
          local_18 = local_18 + 1) {
        puStack_d2 = (undefined4 *)0x15272;
        lVar8 = LMULS(local_18,0xf2);
        if ('\0' < *(char *)(lVar8 + extraout_A0 + 0x5e7)) {
          puStack_d2 = (undefined4 *)0x15290;
          lVar8 = LMULS(0xf2,local_18);
          sVar7 = *(short *)(lVar8 + extraout_A0_00 + 0x6a8);
          puStack_d2 = (undefined4 *)0x152ae;
          lVar8 = LMULS(local_18,0xf2);
          puStack_d2 = (undefined4 *)0x152d4;
          iStack_14 = distance((local_10->sub).x10,(local_10->sub).y10,
                               *(short *)(lVar8 + extraout_A0_01 + 0x6a6),sVar7);
          if (iStack_14 < 0xc4e) {
            puStack_d2 = (undefined4 *)0x152f8;
            lVar8 = LMULS(0xf2,local_18);
            sVar7 = *(short *)(lVar8 + extraout_A0_02 + 0x6a8);
            puStack_d2 = (undefined4 *)0x15316;
            lVar8 = LMULS(local_18,0xf2);
            puStack_d2 = (undefined4 *)0x1533c;
            sVar7 = course_to((local_10->sub).x10,(local_10->sub).y10,
                              *(short *)(lVar8 + extraout_A0_03 + 0x6a6),sVar7);
            iStack_a4 = (int)sVar7;
            puStack_d2 = (undefined4 *)0x15354;
            lVar8 = LDIVS(100,(local_10->sub).heading.value);
            puStack_d2 = (undefined4 *)0x15382;
            LDIVS(0x168,iStack_a4 +
                        ((short)(char)(local_10->sub).periscope.direction * -0x5a - lVar8) + 0x2d0);
            if ((extraout_D0 < 0x10f) || (0x167 < extraout_D0)) {
              bVar13 = false;
            }
            else {
              bVar13 = true;
            }
            bVar12 = false;
            if (!bVar13) {
              if ((extraout_D0 < 0) || (0x59 < extraout_D0)) {
                bVar12 = false;
              }
              else {
                bVar12 = true;
              }
              bVar12 = !bVar12;
            }
            if (!bVar12) {
              aiStack_48[local_9c] = iStack_14;
              puStack_d2 = (undefined4 *)0x153e6;
              iStack_a8 = extraout_D0;
              lVar8 = LMULS(local_18,0xf2);
              cVar2 = *(char *)(lVar8 + extraout_A0_04 + 0x6b0);
              puStack_d2 = (undefined4 *)0x1540c;
              lVar8 = LMULS(0xf2,local_18);
              puStack_d2 = (undefined4 *)0x1543e;
              LDIVS(36000,(*(int *)(lVar8 + extraout_A0_05 + 0x6a2) - (local_10->sub).heading.value)
                          + (short)(char)(local_10->sub).periscope.direction * -9000 + 0x11f1c);
              puStack_d2 = (undefined4 *)0x1544e;
              lVar8 = LDIVS(3000,dividend);
              aiStack_70[local_9c + -10] = lVar8 + (short)cVar2 * 100 + 2000;
              puStack_d2 = (undefined4 *)0x15476;
              LDIVS(0x168,iStack_a8 + 0x2d);
              puStack_d2 = (undefined4 *)0x15480;
              lVar8 = LMULS(left,0x220);
              puStack_d2 = (undefined4 *)0x1548e;
              lVar8 = LDIVS(100,lVar8);
              aiStack_70[local_9c] = lVar8;
              local_9c = local_9c + 1;
            }
          }
        }
      }
      puStack_d2 = &uStack_ca;
      local_d4 = (local_10->sub).x10 / 0x5b + 0x12;
      iVar5 = (int)(local_10->sub).y10;
      uVar4 = iVar5 / 0x5b;
      uVar6 = iVar5 % 0x5b << 0x10 | uVar4 & 0xffff;
      local_d6 = (undefined2)uVar4;
      puVar9 = &local_d6;
      __m68k_trap(0xa880);
      for (local_18 = 0; (int)local_18 < 0xc; local_18 = local_18 + 1) {
        *(undefined1 *)((int)puVar9 + -2) = 0;
        *(undefined4 *)((int)puVar9 + -6) = uStack_ca;
        *(uint *)((int)puVar9 + -10) = local_18 * 8 + 0x10013ea;
        __m68k_trap(0xa8ad);
        if (*(char *)((int)puVar9 + -10) != '\0') {
          sStack_aa = (a5_globals_model.chart_picture_rects[local_18].right +
                       a5_globals_model.chart_picture_rects[local_18].left + -0x26) * 0x2e;
          sStack_ac = (a5_globals_model.chart_picture_rects[local_18].bottom +
                      a5_globals_model.chart_picture_rects[local_18].top) * 0x2e;
          sVar7 = (local_10->sub).y10;
          sVar1 = (local_10->sub).x10;
          *(undefined4 *)((int)puVar9 + -0xc) = 0x15586;
          iStack_14 = distance(sVar1,sVar7,sStack_aa,sStack_ac);
          if (iStack_14 < 0xdac) {
            sVar7 = (local_10->sub).y10;
            sVar1 = (local_10->sub).x10;
            *(undefined4 *)((int)puVar9 + -0xc) = 0x155ba;
            sVar7 = course_to(sVar1,sVar7,sStack_aa,sStack_ac);
            iStack_a4 = (int)sVar7;
            lVar8 = (local_10->sub).heading.value;
            *(undefined4 *)((int)puVar9 + -0xc) = 0x155d2;
            lVar8 = LDIVS(100,lVar8);
            PVar3 = (local_10->sub).periscope.direction;
            *(undefined4 *)((int)puVar9 + -0xc) = 0x15600;
            LDIVS(0x168,iStack_a4 + ((short)(char)PVar3 * -0x5a - lVar8) + 0x2d0);
            if ((extraout_D0_00 < 0x10f) || (0x167 < extraout_D0_00)) {
              bVar13 = false;
            }
            else {
              bVar13 = true;
            }
            bVar12 = false;
            if (!bVar13) {
              if ((extraout_D0_00 < 0) || (0x59 < extraout_D0_00)) {
                bVar12 = false;
              }
              else {
                bVar12 = true;
              }
              bVar12 = !bVar12;
            }
            if (!bVar12) {
              aiStack_48[local_9c] = iStack_14;
              aiStack_70[local_9c + -10] = a5_globals_model.chart_picture_ids[local_18] + 500;
              *(undefined4 *)((int)puVar9 + -0xc) = 0x1568a;
              LDIVS(0x168,extraout_D0_00 + 0x2d);
              *(undefined4 *)((int)puVar9 + -0xc) = 0x15694;
              lVar8 = LMULS(left_00,0x220);
              *(undefined4 *)((int)puVar9 + -0xc) = 0x156a2;
              lVar8 = LDIVS(100,lVar8);
              aiStack_70[local_9c] = lVar8;
              local_9c = local_9c + 1;
            }
          }
        }
        uVar6 = local_18;
        puVar9 = (undefined2 *)((int)puVar9 + -8);
      }
      if (local_9c == 0) {
        if (((local_10->sub).depth.value < 0x1194) || (0x13eb < (local_10->sub).depth.value)) {
          bVar13 = false;
        }
        else {
          bVar13 = true;
        }
        bVar13 = !bVar13;
        if (!bVar13) {
          bVar13 = (local_10->sub).helm.dive_planes == PLANES_CENTRE;
        }
        if (bVar13) {
          if (a5_globals_model.periscope_view_dirty != false) {
            *(GrafPort **)((int)puVar9 + -4) = local_ce;
            __m68k_trap(0xa873);
            a5_globals_model.periscope_view_dirty = false;
            if (a5_globals_model.periscope_mode == false) {
              *(Rect **)((int)puVar9 + -8) = &RStack_b8;
              *(undefined2 *)((int)puVar9 + -10) = 0;
              *(undefined2 *)((int)puVar9 + -0xc) = 0;
              *(undefined2 *)((int)puVar9 + -0xe) = 0x1fc;
              *(undefined2 *)((int)puVar9 + -0x10) = 0x45;
              __m68k_trap(0xa8a7);
            }
            else {
              *(Rect **)((int)puVar9 + -8) = &RStack_b8;
              *(undefined2 *)((int)puVar9 + -10) = 0;
              *(undefined2 *)((int)puVar9 + -0xc) = 0;
              *(undefined2 *)((int)puVar9 + -0xe) = 0x1fc;
              *(undefined2 *)((int)puVar9 + -0x10) = a5_globals_model.game_status.horizon_y._2_2_;
              __m68k_trap(0xa8a7);
            }
            if (a5_globals_model.game_status.daytime == 0) {
              *(Rect **)((int)puVar9 + -0x14) = &RStack_b8;
              *(undefined4 *)((int)puVar9 + -0x18) = 0x1000120;
              __m68k_trap(0xa8a5);
            }
            else {
              *(Rect **)((int)puVar9 + -0x14) = &RStack_b8;
              *(undefined4 *)((int)puVar9 + -0x18) = 0x1000130;
              __m68k_trap(0xa8a5);
            }
            *(undefined4 *)((int)puVar9 + -0x1c) = 0x15bce;
            draw_crosshair();
          }
        }
        else {
          *(GrafPort **)((int)puVar9 + -4) = a5_globals_model.periscope_port;
          __m68k_trap(0xa873);
          *(Rect **)((int)puVar9 + -8) = &RStack_b8;
          *(undefined2 *)((int)puVar9 + -10) = 0;
          *(undefined2 *)((int)puVar9 + -0xc) = a5_globals_model.game_status.horizon_y._2_2_;
          *(undefined2 *)((int)puVar9 + -0xe) = 0x1fe;
          *(undefined2 *)((int)puVar9 + -0x10) = 0x45;
          __m68k_trap(0xa8a7);
          *(Rect **)((int)puVar9 + -0x14) = &RStack_b8;
          *(undefined4 *)((int)puVar9 + -0x18) = 0x1000128;
          __m68k_trap(0xa8a5);
          *(Rect **)((int)puVar9 + -0x1c) = &RStack_b8;
          *(undefined2 *)((int)puVar9 + -0x1e) = 0;
          *(undefined2 *)((int)puVar9 + -0x20) = 0;
          *(undefined2 *)((int)puVar9 + -0x22) = 0x1fe;
          *(undefined2 *)((int)puVar9 + -0x24) = a5_globals_model.game_status.horizon_y._2_2_;
          __m68k_trap(0xa8a7);
          if (a5_globals_model.game_status.daytime == 0) {
            *(Rect **)((int)puVar9 + -0x28) = &RStack_b8;
            *(undefined4 *)((int)puVar9 + -0x2c) = 0x1000120;
            __m68k_trap(0xa8a5);
          }
          else {
            *(Rect **)((int)puVar9 + -0x28) = &RStack_b8;
            *(undefined4 *)((int)puVar9 + -0x2c) = 0x1000130;
            __m68k_trap(0xa8a5);
          }
          *(undefined4 *)((int)puVar9 + -0x30) = 0x15b64;
          draw_crosshair();
        }
      }
      else {
        __m68k_trap(0xa01c);
        if ((int)uVar6 < 8000) {
          __m68k_trap(0xa14d);
          __m68k_trap(0xa04c);
        }
        *(GrafPort **)((int)puVar9 + -4) = local_ce;
        __m68k_trap(0xa873);
        __m68k_trap(0xa02e);
        *(undefined4 *)((int)puVar9 + -8) = 0x1000208;
        __m68k_trap(0xa875);
        if (a5_globals_model.periscope_mode == false) {
          *(Rect **)((int)puVar9 + -0xc) = &RStack_b8;
          *(undefined2 *)((int)puVar9 + -0xe) = 0;
          *(undefined2 *)((int)puVar9 + -0x10) = 0;
          *(undefined2 *)((int)puVar9 + -0x12) = 0x1fc;
          *(undefined2 *)((int)puVar9 + -0x14) = 0x45;
          __m68k_trap(0xa8a7);
        }
        else {
          *(Rect **)((int)puVar9 + -0xc) = &RStack_b8;
          *(undefined2 *)((int)puVar9 + -0xe) = 0;
          *(undefined2 *)((int)puVar9 + -0x10) = 0;
          *(undefined2 *)((int)puVar9 + -0x12) = 0x1fc;
          *(undefined2 *)((int)puVar9 + -0x14) = a5_globals_model.game_status.horizon_y._2_2_;
          __m68k_trap(0xa8a7);
        }
        if (a5_globals_model.game_status.daytime == 0) {
          *(Rect **)((int)puVar9 + -0x18) = &RStack_b8;
          *(undefined4 *)((int)puVar9 + -0x1c) = 0x1000120;
          __m68k_trap(0xa8a5);
        }
        else {
          *(Rect **)((int)puVar9 + -0x18) = &RStack_b8;
          *(undefined4 *)((int)puVar9 + -0x1c) = 0x1000130;
          __m68k_trap(0xa8a5);
        }
        puVar11 = (undefined1 *)((int)puVar9 + -0x1c);
        for (iStack_20 = local_9c >> 1; 0 < iStack_20; iStack_20 = iStack_20 >> 1) {
          for (local_18 = iStack_20; (int)local_18 < local_9c; local_18 = local_18 + 1) {
            iStack_1c = local_18 - iStack_20;
            while( true ) {
              if ((iStack_1c < 0) || (aiStack_48[iStack_1c] <= aiStack_48[iStack_20 + iStack_1c])) {
                bVar13 = false;
              }
              else {
                bVar13 = true;
              }
              if (!bVar13) break;
              *(undefined4 *)((int)puVar9 + -0x20) = 0x1580a;
              _SWAP(aiStack_48 + iStack_1c,aiStack_48 + iStack_20 + iStack_1c);
              *(undefined4 *)((int)puVar9 + -0x20) = 0x1582e;
              _SWAP(aiStack_70 + iStack_1c + -10,aiStack_70 + iStack_20 + iStack_1c + -10);
              *(undefined4 *)((int)puVar9 + -0x20) = 0x15852;
              _SWAP(aiStack_70 + iStack_1c,aiStack_70 + iStack_20 + iStack_1c);
              iStack_1c = iStack_1c - iStack_20;
            }
          }
        }
        for (local_18 = local_9c + -1; -1 < (int)local_18; local_18 = local_18 + -1) {
          *(undefined4 *)(puVar11 + -4) = 0;
          *(undefined2 *)(puVar11 + -6) = *(undefined2 *)((int)aiStack_70 + local_18 * 4 + -0x26);
          __m68k_trap(0xa9bc);
          piStack_b0 = *(int **)(puVar11 + -6);
          iVar5 = *piStack_b0;
          *(undefined4 *)(puVar11 + -6) = 0x158b0;
          copy_rect((Rect *)(iVar5 + 2),&RStack_b8);
          if (aiStack_70[local_18 + -10] < 600) {
            RStack_b8.right = RStack_b8.right << 1;
            RStack_b8.bottom = RStack_b8.bottom << 1;
          }
          *(Rect **)(puVar11 + -6) = &RStack_b8;
          iVar5 = aiStack_48[local_18];
          *(undefined4 *)(puVar11 + -10) = 0x158f4;
          lVar8 = LMULS(iVar5 + -0x627,(int)(short)(RStack_b8.right - RStack_b8.left));
          *(undefined4 *)(puVar11 + -10) = 0x15902;
          lVar8 = LDIVS(0xc4e,lVar8);
          *(short *)(puVar11 + -8) = (short)lVar8;
          iVar5 = aiStack_48[local_18];
          *(undefined4 *)(puVar11 + -0xc) = 0x15928;
          lVar8 = LMULS(iVar5 + -0x627,(int)(short)(RStack_b8.bottom - RStack_b8.top));
          *(undefined4 *)(puVar11 + -0xc) = 0x15936;
          lVar8 = LDIVS(0xc4e,lVar8);
          *(short *)(puVar11 + -10) = (short)lVar8;
          __m68k_trap(0xa8a9);
          if (aiStack_70[local_18 + -10] < 600) {
            *(Rect **)(puVar11 + -0xe) = &RStack_b8;
            *(short *)(puVar11 + -0x10) =
                 (short)aiStack_70[local_18] -
                 ((short)(RStack_b8.left + RStack_b8.right + -0x1e) >> 1);
            sVar7 = (short)a5_globals_model.game_status.horizon_y - RStack_b8.bottom;
            iVar5 = aiStack_48[local_18];
            *(undefined4 *)(puVar11 + -0x14) = 0x159a8;
            lVar8 = LMULS(0xc4e - iVar5,0xf);
            *(undefined4 *)(puVar11 + -0x14) = 0x159ba;
            lVar8 = LDIVS(0xc4e,lVar8);
            *(short *)(puVar11 + -0x12) = (short)lVar8 + 2 + sVar7;
            __m68k_trap(0xa8a8);
          }
          else {
            *(Rect **)(puVar11 + -0xe) = &RStack_b8;
            *(short *)(puVar11 + -0x10) =
                 (short)aiStack_70[local_18] -
                 ((short)(RStack_b8.left + RStack_b8.right + -0xe) >> 1);
            sVar7 = (short)a5_globals_model.game_status.horizon_y - RStack_b8.bottom;
            iVar5 = aiStack_48[local_18];
            *(undefined4 *)(puVar11 + -0x14) = 0x15a1c;
            lVar8 = LMULS(0xc4e - iVar5,7);
            *(undefined4 *)(puVar11 + -0x14) = 0x15a2e;
            lVar8 = LDIVS(0xc4e,lVar8);
            *(short *)(puVar11 + -0x12) = (short)lVar8 + 2 + sVar7;
            __m68k_trap(0xa8a8);
          }
          puVar11[-0x14] = 0;
          *(Rect **)(puVar11 + -0x18) = &RStack_b8;
          *(long *)(puVar11 + -0x1c) = a5_globals_model.hit_region_handles[3];
          __m68k_trap(0xa8e9);
          puVar10 = puVar11 + -0x1a;
          if ((puVar11[-0x1c] == '\0') || (a5_globals_model.game_status.horizon_y <= RStack_b8.top))
          {
            bVar13 = false;
          }
          else {
            bVar13 = true;
          }
          if (bVar13) {
            *(int **)(puVar11 + -0x1e) = piStack_b0;
            puVar10 = puVar11 + -0x22;
            *(Rect **)(puVar11 + -0x22) = &RStack_b8;
            __m68k_trap(0xa8f6);
          }
          *(undefined4 *)(puVar10 + -4) = 0x15a78;
          radar_update(local_10);
          puVar11 = puVar10 + -4;
          *(GrafPort **)(puVar10 + -4) = local_ce;
          __m68k_trap(0xa873);
        }
        if (a5_globals_model.periscope_mode != false) {
          *(Rect **)(puVar11 + -4) = &RStack_b8;
          *(undefined2 *)(puVar11 + -6) = 0;
          *(undefined2 *)(puVar11 + -8) = a5_globals_model.game_status.horizon_y._2_2_;
          *(undefined2 *)(puVar11 + -10) = 0x1fe;
          *(undefined2 *)(puVar11 + -0xc) = 0x45;
          __m68k_trap(0xa8a7);
          *(Rect **)(puVar11 + -0x10) = &RStack_b8;
          *(undefined4 *)(puVar11 + -0x14) = 0x1000128;
          __m68k_trap(0xa8a5);
          *(undefined1 **)(puVar11 + -0x18) = &LAB_00015aac;
          draw_crosshair();
          puVar11 = puVar11 + -0x14;
        }
        *(undefined1 **)(puVar11 + -4) = auStack_c6;
        __m68k_trap(0xa875);
        *(undefined4 *)(puVar11 + -8) = 0x1000208;
        *(BitMap **)(puVar11 + -0xc) = &local_ce->port_bits;
        *(undefined4 *)(puVar11 + -0x10) = 0x100020e;
        *(undefined4 *)(puVar11 + -0x14) = 0x100020e;
        *(undefined2 *)(puVar11 + -0x16) = 0;
        *(undefined4 *)(puVar11 + -0x1a) = 0;
        __m68k_trap(0xa8ec);
        a5_globals_model.periscope_view_dirty = true;
      }
    }
  }
  return;
}



/* ---- CODE1.bin:00015bd4 remove_mine ---- */

// WARNING: Unknown calling convention

void remove_mine(Sub *sub,short index)

{
  undefined2 in_D1u;
  long lVar1;
  int extraout_A0;
  int extraout_A0_00;
  int extraout_A0_01;
  int extraout_A1;
  int extraout_A1_00;
  int extraout_A1_01;
  int local_18;
  
                    // A5 global: sub_condition_mine_slots_used
  for (local_18 = CONCAT22(in_D1u,index); local_18 < a5_globals_model.sub_condition.mine_slots_used;
      local_18 = local_18 + 1) {
    LMULS(local_18 + 1,0xc);
    lVar1 = LMULS(local_18,0xc);
    *(undefined4 *)(lVar1 + extraout_A1 + 0x4e) = *(undefined4 *)(extraout_A0 + 0x4e);
    LMULS(local_18 + 1,0xc);
    lVar1 = LMULS(local_18,0xc);
    *(undefined4 *)(lVar1 + extraout_A1_00 + 0x52) = *(undefined4 *)(extraout_A0_00 + 0x52);
    LMULS(local_18 + 1,0xc);
    lVar1 = LMULS(local_18,0xc);
    *(undefined4 *)(lVar1 + extraout_A1_01 + 0x4a) = *(undefined4 *)(extraout_A0_01 + 0x4a);
  }
  sub->next_mine_slot = (byte)a5_globals_model.sub_condition.mine_slots_used;
                    // A5 global: sub_condition_mine_slots_used
  a5_globals_model.sub_condition.mine_slots_used =
       a5_globals_model.sub_condition.mine_slots_used + -1;
  return;
}



/* ---- CODE1.bin:00015cac draw_crosshair ---- */

// WARNING: Unknown calling convention

void draw_crosshair(void)

{
  __m68k_trap(0xa893);
  __m68k_trap(0xa891);
  __m68k_trap(0xa893);
  __m68k_trap(0xa891);
  __m68k_trap(0xa893);
  __m68k_trap(0xa891);
  __m68k_trap(0xa893);
  __m68k_trap(0xa891);
  __m68k_trap(0xa893);
  __m68k_trap(0xa891);
  __m68k_trap(0xa893);
  __m68k_trap(0xa891);
  __m68k_trap(0xa893);
  __m68k_trap(0xa891);
  __m68k_trap(0xa893);
  __m68k_trap(0xa891);
  return;
}



/* ---- CODE1.bin:00015d58 alert ---- */

// WARNING: Unknown calling convention

void alert(char *text)

{
  __m68k_trap(0xa97c);
  CtoPStr(text);
  __m68k_trap(0xa98b);
  PtoCStr(text);
  __m68k_trap(0xa991);
  __m68k_trap(0xa983);
  return;
}



/* ---- CODE1.bin:00015da6 strlen ---- */

// WARNING: Unknown calling convention

int strlen(char *text)

{
  int iVar1;
  int local_14;
  
  local_14 = 0;
  iVar1 = local_14;
  do {
    local_14 = iVar1;
    iVar1 = local_14 + 1;
  } while (text[local_14] != '\0');
  return local_14;
}



/* ---- CODE1.bin:00015dda strcpy ---- */

// WARNING: Unknown calling convention

void strcpy(char *destination,char *source)

{
  char cVar1;
  char *local_14;
  char *local_10;
  
  local_14 = destination;
  local_10 = source;
  do {
    *local_14 = *local_10;
    cVar1 = *local_10;
    local_14 = local_14 + 1;
    local_10 = local_10 + 1;
  } while (cVar1 != '\0');
  return;
}



/* ---- CODE1.bin:00015e0e strcat ---- */

// WARNING: Unknown calling convention

void strcat(char *destination,char *source)

{
  char *pcVar1;
  int local_1c;
  int local_18;
  
  local_1c = 0;
  for (local_18 = 0; destination[local_18] != '\0'; local_18 = local_18 + 1) {
  }
  do {
    pcVar1 = source + local_1c;
    destination[local_18] = *pcVar1;
    local_1c = local_1c + 1;
    local_18 = local_18 + 1;
  } while (*pcVar1 != '\0');
  return;
}



/* ---- CODE1.bin:00015e70 fs_open ---- */

// WARNING: Unknown calling convention

short fs_open(char *name,short volume_ref,short *file_ref)

{
  short *psVar1;
  short sVar2;
  char *pcVar3;
  short *psVar4;
  short asStack_7ffffffe [1073741801];
  IOOpenParam parameters;
  
  sVar2 = 0xf;
  psVar1 = asStack_7ffffffe + 0x3ffffff9;
  do {
    psVar4 = psVar1;
    psVar4[-1] = 0;
    sVar2 = sVar2 + -1;
    psVar1 = psVar4 + -1;
  } while (sVar2 != -1);
  psVar4[-0xffffffff00000003] = 1;
  psVar4[-0xffffffff00000002] = 0x5e84;
  pcVar3 = CtoPStr(name);
  *(char **)(psVar4 + 8) = pcVar3;
  psVar4[10] = volume_ref;
  *(undefined1 *)((int)psVar4 + 0x19) = 3;
  __m68k_trap(0xa000);
  sVar2 = psVar4[7];
  *file_ref = psVar4[0xb];
  psVar4[-0xffffffff00000003] = 1;
  psVar4[-0xffffffff00000002] = 0x5ea6;
  PtoCStr(*(char **)(psVar4 + 8));
  return sVar2;
}



/* ---- CODE1.bin:00015eb4 fs_read ---- */

// WARNING: Unknown calling convention

short fs_read(short file_ref,ulong count,void *buffer)

{
  undefined1 *puVar1;
  short sVar2;
  undefined1 *puVar3;
  IOParam parameters;
  
  sVar2 = 0x18;
  puVar1 = (undefined1 *)((int)register_SP + -4);
  do {
    puVar3 = puVar1;
    *(undefined2 *)(puVar3 + -2) = 0;
    sVar2 = sVar2 + -1;
    puVar1 = puVar3 + -2;
  } while (sVar2 != -1);
  *(short *)(puVar3 + 0x16) = file_ref;
  *(ulong *)(puVar3 + 0x22) = count;
  *(void **)(puVar3 + 0x1e) = buffer;
  __m68k_trap(0xa002);
  return *(short *)(puVar3 + 0xe);
}



/* ---- CODE1.bin:00015ee0 fs_write ---- */

// WARNING: Unknown calling convention

short fs_write(short file_ref,ulong count,void *buffer)

{
  undefined1 *puVar1;
  short sVar2;
  undefined1 *puVar3;
  IOParam parameters;
  
  sVar2 = 0x18;
  puVar1 = (undefined1 *)((int)register_SP + -4);
  do {
    puVar3 = puVar1;
    *(undefined2 *)(puVar3 + -2) = 0;
    sVar2 = sVar2 + -1;
    puVar1 = puVar3 + -2;
  } while (sVar2 != -1);
  *(short *)(puVar3 + 0x16) = file_ref;
  *(ulong *)(puVar3 + 0x22) = count;
  *(void **)(puVar3 + 0x1e) = buffer;
  __m68k_trap(0xa003);
  return file_ref;
}



/* ---- CODE1.bin:00015f08 fs_close ---- */

// WARNING: Unknown calling convention

short fs_close(short file_ref)

{
  undefined1 *puVar1;
  short sVar2;
  undefined1 *puVar3;
  IOParamHeader parameters;
  
  sVar2 = 0xc;
  puVar1 = (undefined1 *)register_SP;
  do {
    puVar3 = puVar1;
    *(undefined2 *)(puVar3 + -2) = 0;
    sVar2 = sVar2 + -1;
    puVar1 = puVar3 + -2;
  } while (sVar2 != -1);
  *(short *)(puVar3 + 0x16) = file_ref;
  __m68k_trap(0xa001);
  return file_ref;
}



/* ---- CODE1.bin:00015f20 set_file_position ---- */

// WARNING: Unknown calling convention

short set_file_position(short file_ref,short position_mode,long offset)

{
  undefined1 *puVar1;
  short sVar2;
  undefined1 *puVar3;
  IOParam parameters;
  
  sVar2 = 0x18;
  puVar1 = (undefined1 *)((int)register_SP + -4);
  do {
    puVar3 = puVar1;
    *(undefined2 *)(puVar3 + -2) = 0;
    sVar2 = sVar2 + -1;
    puVar1 = puVar3 + -2;
  } while (sVar2 != -1);
  *(short *)(puVar3 + 0x16) = file_ref;
  *(short *)(puVar3 + 0x2a) = position_mode;
  *(long *)(puVar3 + 0x2c) = offset;
  __m68k_trap(0xa044);
  return *(short *)(puVar3 + 0xe);
}



/* ---- CODE1.bin:00015f48 _SWAP ---- */

// WARNING: Unknown calling convention

void _SWAP(long *left,long *right)

{
  long lVar1;
  
  lVar1 = *left;
  *left = *right;
  *right = lVar1;
  return;
}



/* ---- CODE1.bin:0001600a sound_hardware_unavailable ---- */

// WARNING: Unknown calling convention

bool sound_hardware_unavailable(void)

{
  undefined1 uVar1;
  
  if ((char)ROMVersionByte < '\0') {
    uVar1 = 0xff;
  }
  else {
    uVar1 = 0;
  }
  return (bool)uVar1;
}


