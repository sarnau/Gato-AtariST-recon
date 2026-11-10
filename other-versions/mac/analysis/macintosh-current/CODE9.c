/*
 * Fresh Ghidra MCP export for CODE9.bin.
 * Evidence only: this is not yet reconstructed source code.
 * Language assertion: 68000:BE:32:Macintosh.
 */

/* ---- CODE9.bin:00010000 start_mission ---- */

// WARNING: Unknown calling convention

void start_mission(GameState *game,short mission_number)

{
  undefined2 in_D1u;
  int extraout_D1;
  int extraout_A0;
  int *piVar1;
  undefined4 uStack_24;
  int aiStack_20 [2];
  int iStack_18;
  GameState *pGStack_14;
  undefined4 uStack_10;
  
  uStack_10 = CONCAT22(in_D1u,mission_number);
  aiStack_20[0] = 0;
  for (iStack_18 = 0; iStack_18 < 0x59; iStack_18 = iStack_18 + 1) {
                    // A5 global: ship_name_usage
    if (0 < a5_globals_model.ship_name_usage[iStack_18]) {
      aiStack_20[0] = aiStack_20[0] + 1;
    }
  }
  pGStack_14 = game;
  if (aiStack_20[0] < 0x50) {
    uStack_24 = 0x10070;
    release_names();
    uStack_24 = 0x10090;
    load_mission(&(pGStack_14->sub).mission,(pGStack_14->sub).ships + 1,(short)uStack_10);
    piVar1 = aiStack_20;
    for (iStack_18 = 1; iStack_18 <= (short)(char)(pGStack_14->sub).mission.ship_count;
        iStack_18 = iStack_18 + 1) {
      uStack_24 = 0x100d0;
      (*pcRam010016e2)();
      uStack_24 = 0x100de;
      assign_ship_name((ShipSlot *)(extraout_D1 + extraout_A0 + 0x5c8));
      uStack_24 = 0x100f0;
      (*pcRam010016e2)();
      uStack_24 = 0x100fe;
      (*pcRam010017ca)();
    }
                    // A5 global: game_status_level
    uStack_24 = 0x10124;
    radio_message_page((pGStack_14->sub).mission.orders,
                       (bool)-((char)a5_globals_model.game_status.level < '\b'),true);
                    // A5 global: mission_progress_mission_clock
    a5_globals_model.mission_progress.mission_clock = 0;
                    // A5 global: mission_progress_mission_count
    a5_globals_model.mission_progress.mission_count = 0;
                    // A5 global: mission_progress_task_done
    a5_globals_model.mission_progress.task_done = TASK_IN_PROGRESS;
    if ((pGStack_14->sub).mission.category == MISSION_MINE) {
      uStack_24 = 0x10146;
      (*pcRam01001a12)();
      uStack_24 = 0x1001a12;
      __m68k_trap(0xa9f1);
      (*pcRam01001642)();
      (*pcRam0100168a)();
      piVar1 = &uStack_24;
    }
    if ((char)(pGStack_14->sub).mission.hours < '\x0f') {
                    // A5 global: menus_4
      *(long *)((int)piVar1 + -4) = a5_globals_model.menus[4];
      *(undefined2 *)((int)piVar1 + -6) = 4;
      __m68k_trap(0xa93a);
    }
    else {
                    // A5 global: menus_4
      *(long *)((int)piVar1 + -4) = a5_globals_model.menus[4];
      *(undefined2 *)((int)piVar1 + -6) = 4;
      __m68k_trap(0xa939);
    }
    *(long *)((int)piVar1 + -10) = a5_globals_model.menus[6];
    *(undefined2 *)((int)piVar1 + -0xc) = 2;
    __m68k_trap(0xa939);
  }
  else {
    uStack_24 = 0x10068;
    (*pcRam0100177a)();
  }
  return;
}



/* ---- CODE9.bin:000101a2 radio_message ---- */

// WARNING: Unknown calling convention

bool radio_message(char *text,bool wrap,bool send_morse)

{
  char character;
  bool bVar1;
  undefined1 *puVar2;
  undefined3 in_register_00000004;
  undefined3 unaff_00000008;
  short *psVar3;
  short *psVar4;
  short sStack_20;
  short sStack_1e;
  char *pcStack_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  
  uStack_10 = CONCAT31(unaff_00000008,send_morse);
  uStack_14 = CONCAT31(in_register_00000004,wrap);
  psVar3 = &sStack_20;
  pcStack_18 = text;
  while( true ) {
    if (*pcStack_18 == '\0') {
      return false;
    }
    *(undefined1 *)((int)psVar3 + -2) = 0;
    __m68k_trap(0xa974);
    if (*(char *)((int)psVar3 + -2) != '\0') break;
    *(short **)((int)psVar3 + -4) = &sStack_20;
    __m68k_trap(0xa89a);
    if ((sStack_1e < 0x187) || ((char)uStack_14 == '\0')) {
      bVar1 = false;
    }
    else {
      bVar1 = true;
    }
    puVar2 = (undefined1 *)((int)psVar3 + -4);
    if (bVar1) {
      *(undefined2 *)((int)psVar3 + -6) = 3;
      *(short *)((int)psVar3 + -8) = sStack_20 + 0xe;
      __m68k_trap(0xa893);
      puVar2 = (undefined1 *)((int)psVar3 + -8);
    }
    psVar3 = (short *)puVar2;
    if ((char)uStack_14 != '\0') {
      psVar4 = (short *)((int)psVar3 + -2);
      psVar3 = (short *)((int)psVar3 + -2);
      *psVar4 = (short)*pcStack_18;
      __m68k_trap(0xa883);
    }
    if ((char)uStack_10 != '\0') {
      character = *pcStack_18;
      *(undefined1 **)((int)psVar3 + -4) = &LAB_00010232;
      morse_char(character);
    }
    pcStack_18 = pcStack_18 + 1;
  }
  __m68k_trap(0xa032);
  return true;
}



/* ---- CODE9.bin:00010246 radio_message_page ---- */

// WARNING: Unknown calling convention

void radio_message_page(char *text,bool wrap,bool send_morse)

{
  undefined3 in_register_00000004;
  undefined3 unaff_00000008;
  undefined4 extraout_A0;
  undefined4 *puVar1;
  bool bVar2;
  undefined4 uStack_48;
  undefined4 uStack_44;
  undefined4 uStack_40;
  undefined2 uStack_3c;
  undefined2 uStack_3a;
  undefined2 uStack_38;
  undefined2 uStack_36;
  undefined4 uStack_34;
  undefined2 uStack_30;
  undefined2 uStack_2e;
  undefined2 uStack_2c;
  undefined2 uStack_2a;
  undefined1 *puStack_28;
  undefined4 uStack_24;
  undefined1 auStack_20 [8];
  char *pcStack_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  
  uStack_10 = CONCAT31(unaff_00000008,send_morse);
  uStack_14 = CONCAT31(in_register_00000004,wrap);
  puStack_28 = auStack_20;
  uStack_2a = 0x32;
  uStack_2c = 0x3c;
  uStack_2e = 0x1c2;
  uStack_30 = 0xd2;
  __m68k_trap(0xa8a7);
  uStack_34 = 0x1027e;
  pcStack_18 = text;
  (*pcRam010016f2)();
  __m68k_trap(0xa873);
  uStack_36 = 3;
  uStack_38 = 0x14;
  __m68k_trap(0xa893);
  uStack_3a = 4;
  __m68k_trap(0xa887);
  uStack_3c = 0xc;
  __m68k_trap(0xa88a);
  bVar2 = a5_globals_model.game_status.sound_on == 0;
  if (!bVar2) {
    bVar2 = (char)uStack_10 == '\0';
  }
  uStack_40 = 0x102c0;
  uStack_24 = extraout_A0;
  bVar2 = radio_message(s_TO__GROWLER_00011a97,uStack_14._3_1_,(bool)-!bVar2);
  puVar1 = (undefined4 *)&uStack_3c;
  if (!bVar2) {
    uStack_40 = 0x220003;
    __m68k_trap(0xa893);
    bVar2 = a5_globals_model.game_status.sound_on == 0;
    if (!bVar2) {
      bVar2 = (char)uStack_10 == '\0';
    }
    uStack_44 = 0x102f2;
    bVar2 = radio_message(s_FROM__COMSUBPAC_00011b1f,uStack_14._3_1_,(bool)-!bVar2);
    puVar1 = &uStack_40;
    if (!bVar2) {
      uStack_44 = 0x3e0003;
      __m68k_trap(0xa893);
      bVar2 = a5_globals_model.game_status.sound_on == 0;
      if (!bVar2) {
        bVar2 = (char)uStack_10 == '\0';
      }
      radio_message(pcStack_18,uStack_14._3_1_,(bool)-!bVar2);
      puVar1 = &uStack_44;
    }
  }
  do {
    *(undefined1 *)((int)puVar1 + -2) = 0;
    __m68k_trap(0xa974);
  } while (*(char *)((int)puVar1 + -2) == '\0');
  __m68k_trap(0xa032);
  *(undefined4 *)((int)puVar1 + -4) = uStack_24;
  __m68k_trap(0xa914);
  return;
}



/* ---- CODE9.bin:00010346 radio_message_box ---- */

// WARNING: Removing unreachable block (ram,0x000103dc)
// WARNING: Unknown calling convention

void radio_message_box(char *text,bool send_morse)

{
  undefined3 in_register_00000004;
  bool bVar1;
  undefined1 auStack_1c [8];
  char *pcStack_14;
  undefined4 uStack_10;
  
  uStack_10 = CONCAT31(in_register_00000004,send_morse);
  __m68k_trap(0xa8a7);
  pcStack_14 = text;
  (*pcRam010016f2)(100,0x1c2,0x3c,0x32,auStack_1c);
  __m68k_trap(0xa873);
  __m68k_trap(0xa893);
  __m68k_trap(0xa887);
  __m68k_trap(0xa88a);
  __m68k_trap(0xa893);
  bVar1 = a5_globals_model.game_status.sound_on == 0;
  if (!bVar1) {
    bVar1 = (char)uStack_10 == '\0';
  }
  radio_message(pcStack_14,(bool)-((char)a5_globals_model.game_status.level < '\b'),(bool)-!bVar1);
  do {
    __m68k_trap(0xa974);
  } while( true );
}



/* ---- CODE9.bin:000103f0 send_radio_message_dialog ---- */

// WARNING: Unknown calling convention

void send_radio_message_dialog(void)

{
  undefined1 **ppuVar1;
  char *text;
  undefined1 *puVar2;
  undefined1 *puStack_13c;
  undefined4 *puStack_138;
  undefined1 *puStack_134;
  undefined2 uStack_130;
  undefined4 uStack_12e;
  undefined4 uStack_12a;
  undefined2 uStack_126;
  undefined4 uStack_124;
  undefined1 auStack_120 [256];
  undefined1 auStack_20 [2];
  undefined4 uStack_1e;
  undefined1 auStack_1a [8];
  short sStack_12;
  undefined4 uStack_10;
  
  uStack_124 = 0;
  uStack_126 = 0x8fc;
  uStack_12a = 0;
  __m68k_trap(0xa97c);
  uStack_10 = 0xffffffff;
  uStack_12e = 0xffffffff;
  uStack_130 = 3;
  puStack_134 = auStack_20;
  puStack_138 = &uStack_1e;
  puStack_13c = auStack_1a;
  __m68k_trap(0xa98d);
  ppuVar1 = &puStack_13c;
  do {
    while( true ) {
      puVar2 = (undefined1 *)ppuVar1;
      *(undefined4 *)(puVar2 + -4) = 0;
      *(short **)(puVar2 + -8) = &sStack_12;
      __m68k_trap(0xa991);
      if ((sStack_12 != 3) && (sStack_12 != 1)) break;
      *(undefined4 *)(puVar2 + -0xc) = uStack_1e;
      *(undefined1 **)(puVar2 + -0x10) = auStack_120;
      __m68k_trap(0xa990);
      *(undefined4 *)(puVar2 + -0x14) = 0x10446;
      text = (char *)(*pcRam01001632)();
      *(undefined4 *)(puVar2 + -0x14) = 0x10452;
      radio_message(text,false,true);
      *(undefined4 *)(puVar2 + -0x14) = 0x1045c;
      (*pcRam010016a2)();
      ppuVar1 = (undefined1 **)(puVar2 + -0x10);
    }
    ppuVar1 = (undefined1 **)(puVar2 + -8);
  } while (sStack_12 != 2);
  *(undefined4 *)(puVar2 + -0xc) = uStack_10;
  __m68k_trap(0xa983);
  return;
}



/* ---- CODE9.bin:0001048e morse_char ---- */

// WARNING: Unknown calling convention

void morse_char(char character)

{
  char character_00;
  bool bVar3;
  uint uVar1;
  uint uVar2;
  char cStack_18;
  
  character_00 = to_upper_ascii(character);
  bVar3 = is_ascii_alphanumeric(character_00);
  if (bVar3) {
    uVar1 = extract_bit_field(morse_table[(byte)(character_00 - 0x30U)],7,3);
    for (cStack_18 = '\0'; (int)(short)cStack_18 < (int)uVar1; cStack_18 = cStack_18 + '\x01') {
      uVar2 = extract_bit_field(morse_table[(byte)(character_00 - 0x30U)],
                                (int)(short)(char)('\x04' - cStack_18),1);
      if (uVar2 == 0) {
        (*pcRam010016ca)();
      }
      else {
        (*pcRam010016ca)();
      }
      (*pcRam010017da)();
    }
    (*pcRam010017da)();
                    // A5 global: game_status_level
    if ('\a' < (char)a5_globals_model.game_status.level) {
      (*pcRam010017da)();
    }
  }
  return;
}



/* ---- CODE9.bin:000105a6 extract_bit_field ---- */

// WARNING: Unknown calling convention

uint extract_bit_field(uchar value,int end_bit,int width)

{
  return ~(-1 << (width & 0x3fU)) & (uint)(int)(short)(char)value >> ((end_bit + 1) - width & 0x3fU)
  ;
}



/* ---- CODE9.bin:000105de edit_mission_dialog ---- */

// WARNING: Unknown calling convention

schar edit_mission_dialog(GameState *game,short mission_number)

{
  bool bVar1;
  int *piVar2;
  undefined2 in_D1u;
  undefined1 *puVar3;
  int aiStack_14c [4];
  undefined2 uStack_13c;
  undefined2 uStack_13a;
  undefined2 uStack_138;
  undefined2 uStack_136;
  undefined4 uStack_134;
  undefined4 uStack_130;
  undefined4 uStack_12c;
  undefined2 uStack_128;
  undefined4 uStack_126;
  MissionHeader MStack_122;
  short sStack_1a;
  void *pvStack_18;
  GameState *pGStack_14;
  undefined4 uStack_10;
  
  uStack_10 = CONCAT22(in_D1u,mission_number);
  uStack_126 = 0x105f8;
  pGStack_14 = game;
  read_mission_header(&MStack_122,mission_number);
  uStack_126 = 0;
  uStack_128 = 0x1392;
  uStack_12c = 0;
  __m68k_trap(0xa97c);
  pvStack_18 = (void *)0xffffffff;
  uStack_130 = 0xffffffff;
  __m68k_trap(0xa873);
  uStack_134 = 0x1000128;
  __m68k_trap(0xa89d);
  uStack_136 = 0x128;
  uStack_138 = 0x23;
  __m68k_trap(0xa893);
  uStack_13a = 0x128;
  uStack_13c = 0xf7;
  __m68k_trap(0xa891);
  aiStack_14c[3] = 0x1000120;
  __m68k_trap(0xa89d);
  update_mission_editor_controls(&MStack_122,(void *)0xffffffff);
  set_dialog_text(pvStack_18,4,MStack_122.orders);
  piVar2 = aiStack_14c + 3;
  do {
    puVar3 = (undefined1 *)piVar2;
    *(undefined4 *)(puVar3 + -4) = 0;
    *(short **)(puVar3 + -8) = &sStack_1a;
    __m68k_trap(0xa991);
    if ((sStack_1a < 5) || (7 < sStack_1a)) {
      bVar1 = false;
    }
    else {
      bVar1 = true;
    }
    if (bVar1) {
      MStack_122.category = (char)sStack_1a + ~MISSION_MINE;
      *(undefined1 **)(puVar3 + -0xc) = &LAB_00010694;
      update_mission_editor_controls(&MStack_122,pvStack_18);
    }
    if ((sStack_1a < 8) || (0x1b < sStack_1a)) {
      bVar1 = false;
    }
    else {
      bVar1 = true;
    }
    if (bVar1) {
      *(undefined4 *)(puVar3 + -0xc) = 0x106c6;
      (*pcRam0100198a)();
      *(undefined4 *)(puVar3 + -0xc) = 0x106da;
      (*pcRam0100198a)();
      MStack_122.target_quadrant = (char)sStack_1a - 7;
    }
    if ((sStack_1a < 0x1c) || (0x23 < sStack_1a)) {
      bVar1 = false;
    }
    else {
      bVar1 = true;
    }
    if (bVar1) {
      *(undefined4 *)(puVar3 + -0xc) = 0x10718;
      (*pcRam0100198a)();
      *(undefined4 *)(puVar3 + -0xc) = 0x1072c;
      (*pcRam0100198a)();
      MStack_122.ship_count = (char)sStack_1a - 0x1b;
    }
    if ((sStack_1a < 0x24) || (0x2b < sStack_1a)) {
      bVar1 = false;
    }
    else {
      bVar1 = true;
    }
    if (bVar1) {
      *(undefined4 *)(puVar3 + -0xc) = 0x1076c;
      (*pcRam0100198a)();
      *(undefined4 *)(puVar3 + -0xc) = 0x10780;
      (*pcRam0100198a)();
      MStack_122.required = (char)sStack_1a - 0x23;
    }
    if ((sStack_1a < 0x2c) || (0x31 < sStack_1a)) {
      bVar1 = false;
    }
    else {
      bVar1 = true;
    }
    if (bVar1) {
      *(undefined4 *)(puVar3 + -0xc) = 0x107c6;
      (*pcRam0100198a)();
      *(undefined4 *)(puVar3 + -0xc) = 0x107da;
      (*pcRam0100198a)();
      MStack_122.hours = ((char)sStack_1a + -0x2c) * '\x0f';
    }
    if (sStack_1a == 1) {
      *(undefined4 *)(puVar3 + -0xc) = 0x10808;
      get_dialog_text(pvStack_18,4,MStack_122.orders);
      *(undefined4 *)(puVar3 + -0xc) = 0x10816;
      write_mission_header(&MStack_122,(short)uStack_10);
      *(void **)(puVar3 + -0xc) = pvStack_18;
      __m68k_trap(0xa983);
      return '\0';
    }
    if (sStack_1a == 2) {
      *(void **)(puVar3 + -0xc) = pvStack_18;
      __m68k_trap(0xa983);
      return '\0';
    }
    piVar2 = (int *)(puVar3 + -8);
  } while (sStack_1a != 3);
  *(undefined4 *)(puVar3 + -0xc) = 0x1085a;
  get_dialog_text(pvStack_18,4,MStack_122.orders);
  *(undefined4 *)(puVar3 + -0xc) = 0x10868;
  write_mission_header(&MStack_122,(short)uStack_10);
  *(void **)(puVar3 + -0xc) = pvStack_18;
  __m68k_trap(0xa983);
  return MStack_122.ship_count;
}



/* ---- CODE9.bin:00010882 update_mission_editor_controls ---- */

// WARNING: Unknown calling convention

void update_mission_editor_controls(MissionHeader *mission,void *dialog)

{
  MissionCategory MVar1;
  int iStack_18;
  
  MVar1 = mission->category;
  if (MVar1 == MISSION_DESTROY) {
    (*pcRam0100198a)();
    (*pcRam0100198a)();
    (*pcRam0100198a)();
    (*pcRam0100198a)();
    for (iStack_18 = 0x24; iStack_18 < 0x2c; iStack_18 = iStack_18 + 1) {
      set_dialog_control_hilite(dialog,(short)iStack_18,0);
    }
    for (iStack_18 = 8; iStack_18 < 0x1c; iStack_18 = iStack_18 + 1) {
      set_dialog_control_hilite(dialog,(short)iStack_18,0xff);
    }
    (*pcRam0100198a)();
  }
  else if (MVar1 == MISSION_RESCUE) {
                    // A5 global: chart_quadrant_available
    if (a5_globals_model.chart_quadrant_available[mission->target_quadrant] == 0) {
      (*pcRam0100198a)();
      mission->target_quadrant = 0x13;
    }
    (*pcRam0100198a)();
    (*pcRam0100198a)();
    (*pcRam0100198a)();
    (*pcRam0100198a)();
    for (iStack_18 = 0x24; iStack_18 < 0x2c; iStack_18 = iStack_18 + 1) {
      set_dialog_control_hilite(dialog,(short)iStack_18,0xff);
    }
    (*pcRam0100198a)();
    for (iStack_18 = 1; iStack_18 < 0x15; iStack_18 = iStack_18 + 1) {
                    // A5 global: chart_quadrant_available
      if (a5_globals_model.chart_quadrant_available[iStack_18] == 0) {
        set_dialog_control_hilite(dialog,(short)iStack_18 + 7,0xff);
      }
      else {
        set_dialog_control_hilite(dialog,(short)iStack_18 + 7,0);
      }
    }
  }
  else if (MVar1 == MISSION_MINE) {
    (*pcRam0100198a)();
    (*pcRam0100198a)();
    (*pcRam0100198a)();
    (*pcRam0100198a)();
    (*pcRam0100198a)();
    for (iStack_18 = 0x24; iStack_18 < 0x2c; iStack_18 = iStack_18 + 1) {
      set_dialog_control_hilite(dialog,(short)iStack_18,0);
    }
    for (iStack_18 = 8; iStack_18 < 0x1c; iStack_18 = iStack_18 + 1) {
      set_dialog_control_hilite(dialog,(short)iStack_18,0);
    }
    (*pcRam0100198a)();
  }
  (*pcRam0100198a)();
  (*pcRam0100198a)();
  return;
}



/* ---- CODE9.bin:00010c22 set_dialog_text ---- */

// WARNING: Unknown calling convention

void set_dialog_text(void *dialog,short item,char *text)

{
  undefined4 extraout_A0;
  
  __m68k_trap(0xa98d);
  (*pcRam010016a2)();
  __m68k_trap(0xa98f);
  (*pcRam01001632)(extraout_A0);
  return;
}



/* ---- CODE9.bin:00010c62 get_dialog_text ---- */

// WARNING: Unknown calling convention

void get_dialog_text(void *dialog,short item,char *text)

{
  undefined2 in_D1u;
  undefined1 auStack_126 [270];
  void *pvStack_18;
  undefined4 uStack_14;
  
  uStack_14 = CONCAT22(in_D1u,item);
  __m68k_trap(0xa98d);
  __m68k_trap(0xa990);
  pvStack_18 = dialog;
  (*pcRam01001632)(auStack_126);
  (*pcRam0100178a)();
  (*pcRam010016a2)();
  return;
}



/* ---- CODE9.bin:00010cb6 set_dialog_control_hilite ---- */

// WARNING: Unknown calling convention

void set_dialog_control_hilite(void *dialog,short item,short hilite_state)

{
  __m68k_trap(0xa98d);
  __m68k_trap(0xa95d);
  return;
}



/* ---- CODE9.bin:00010ce8 read_mission_header ---- */

// WARNING: Unknown calling convention

void read_mission_header(MissionHeader *header,short mission_number)

{
  (*pcRam01001792)();
  (*pcRam010016e2)();
  (*pcRam01001782)();
  (*pcRam0100165a)();
  (*pcRam010017ba)();
  return;
}



/* ---- CODE9.bin:00010d4e write_mission ---- */

// WARNING: Unknown calling convention

void write_mission(MissionHeader *header,ShipSlot *ships,short mission_number)

{
  (*pcRam01001792)();
  (*pcRam010016e2)();
  (*pcRam01001782)();
  (*pcRam010016aa)();
  (*pcRam010016aa)();
  (*pcRam010017ba)();
  return;
}



/* ---- CODE9.bin:00010dc8 load_mission ---- */

// WARNING: Unknown calling convention

void load_mission(MissionHeader *header,ShipSlot *ships,short mission_number)

{
  (*pcRam01001792)();
  (*pcRam010016e2)();
  (*pcRam01001782)();
  (*pcRam0100165a)();
  (*pcRam0100165a)();
  (*pcRam010017ba)();
  return;
}



/* ---- CODE9.bin:00010e42 write_mission_header ---- */

// WARNING: Unknown calling convention

void write_mission_header(MissionHeader *header,short mission_number)

{
  (*pcRam01001792)();
  (*pcRam010016e2)();
  (*pcRam01001782)();
  (*pcRam010016aa)();
  (*pcRam010017ba)();
  return;
}



/* ---- CODE9.bin:00010ea8 to_upper_ascii ---- */

// WARNING: Unknown calling convention

char to_upper_ascii(char character)

{
  bool bVar1;
  
  if ((character < '{') && ('`' < character)) {
    bVar1 = true;
  }
  else {
    bVar1 = false;
  }
  if (bVar1) {
    character = character + -0x20;
  }
  return character;
}



/* ---- CODE9.bin:00010ee2 is_ascii_alphanumeric ---- */

// WARNING: Unknown calling convention

bool is_ascii_alphanumeric(char character)

{
  bool bVar1;
  bool bVar2;
  
  if ((character < '0') || ('9' < character)) {
    bVar2 = false;
  }
  else {
    bVar2 = true;
  }
  bVar1 = false;
  if (!bVar2) {
    if ((character < 'a') || ('z' < character)) {
      bVar1 = false;
    }
    else {
      bVar1 = true;
    }
    bVar1 = !bVar1;
  }
  bVar2 = false;
  if (bVar1) {
    if ((character < 'A') || ('Z' < character)) {
      bVar2 = false;
    }
    else {
      bVar2 = true;
    }
    bVar2 = !bVar2;
  }
  return (bool)-!bVar2;
}



/* ---- CODE9.bin:00010f6a assign_ship_name ---- */

// WARNING: Unknown calling convention

int assign_ship_name(ShipSlot *ship)

{
  ShipClass SVar1;
  int iStack_14;
  
  SVar1 = ship->ship_class;
  if (SVar1 == PT_BOAT) {
    iStack_14 = 0x2d;
  }
  else if (SVar1 == DESTROYER) {
    iStack_14 = 0x41;
  }
  else if (SVar1 == FREIGHTER) {
    iStack_14 = 0;
  }
  else if (SVar1 == TROOP_CARRIER) {
    iStack_14 = 0x23;
  }
  else if (SVar1 == TANKER) {
    iStack_14 = 0x19;
  }
                    // A5 global: ship_name_usage
  while (a5_globals_model.ship_name_usage[iStack_14] != 0) {
    iStack_14 = iStack_14 + 1;
    if (iStack_14 == 0x59) {
      iStack_14 = 0;
    }
  }
                    // A5 global: ship_name_usage
  a5_globals_model.ship_name_usage[iStack_14] = -1;
  SVar1 = ship_class_from_name_index(iStack_14);
  ship->ship_class = SVar1;
  ship->name_index = iStack_14;
  return iStack_14;
}



/* ---- CODE9.bin:0001103e release_names ---- */

// WARNING: Unknown calling convention

void release_names(void)

{
  int iStack_10;
  
  for (iStack_10 = 0; iStack_10 < 0x59; iStack_10 = iStack_10 + 1) {
                    // A5 global: ship_name_usage
    if (a5_globals_model.ship_name_usage[iStack_10] == -1) {
                    // A5 global: ship_name_usage
      a5_globals_model.ship_name_usage[iStack_10] = 0;
    }
  }
  return;
}



/* ---- CODE9.bin:00011092 ship_class_from_name_index ---- */

// WARNING: Unknown calling convention

ShipClass ship_class_from_name_index(int name_index)

{
  bool bVar1;
  
  if (name_index < 0x19) {
    return FREIGHTER;
  }
  if ((name_index < 0x19) || (0x22 < name_index)) {
    bVar1 = false;
  }
  else {
    bVar1 = true;
  }
  if (bVar1) {
    return TANKER;
  }
  if ((name_index < 0x23) || (0x2c < name_index)) {
    bVar1 = false;
  }
  else {
    bVar1 = true;
  }
  if (bVar1) {
    return TROOP_CARRIER;
  }
  if ((name_index < 0x2d) || (0x40 < name_index)) {
    bVar1 = false;
  }
  else {
    bVar1 = true;
  }
  if (bVar1) {
    return PT_BOAT;
  }
  if (name_index < 0x41) {
    return PT_BOAT;
  }
  return DESTROYER;
}



/* ---- CODE9.bin:00011150 read_ship_slot ---- */

// WARNING: Unknown calling convention

void read_ship_slot(ShipSlot *ship,short mission_number,short slot)

{
  (*pcRam01001792)();
  (*pcRam010016e2)();
  (*pcRam010016e2)();
  (*pcRam01001782)();
  (*pcRam0100165a)();
  (*pcRam010017ba)();
  return;
}



/* ---- CODE9.bin:000111d0 write_ship_slot ---- */

// WARNING: Unknown calling convention

void write_ship_slot(ShipSlot *ship,short mission_number,short slot)

{
  (*pcRam01001792)();
  (*pcRam010016e2)();
  (*pcRam010016e2)();
  (*pcRam01001782)();
  (*pcRam010016aa)();
  (*pcRam010017ba)();
  return;
}



/* ---- CODE9.bin:00011250 edit_mission_ships ---- */

// WARNING: Unknown calling convention

void edit_mission_ships(GameState *game,schar ship_count,short mission_number)

{
  undefined4 *puVar1;
  bool bVar2;
  undefined3 in_register_00000004;
  undefined2 unaff_D2u;
  undefined1 *puVar3;
  undefined4 uStack_148;
  undefined2 uStack_144;
  undefined2 uStack_142;
  undefined2 uStack_140;
  void *pvStack_13e;
  undefined4 uStack_13a;
  undefined2 uStack_136;
  undefined4 uStack_134;
  schar asStack_126 [2];
  ShipSlot SStack_124;
  EventRecord EStack_32;
  int iStack_22;
  short sStack_1e;
  void *pvStack_1c;
  GameState *pGStack_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  
  uStack_10 = CONCAT22(unaff_D2u,mission_number);
  uStack_14 = CONCAT31(in_register_00000004,ship_count);
  asStack_126[0] = '\x01';
  __m68k_trap(0xa14d);
  __m68k_trap(0xa04c);
  uStack_134 = 0;
  uStack_136 = 0x164e;
  uStack_13a = 0;
  __m68k_trap(0xa97c);
  pvStack_1c = (void *)0xffffffff;
  pvStack_13e = (void *)0x112a0;
  pGStack_18 = game;
  (*pcRam0100198a)();
  SStack_124.waypoint_count = 0;
  SStack_124.ship_class = PT_BOAT;
  SStack_124.loop_waypoint = 1;
  pvStack_13e = pvStack_1c;
  __m68k_trap(0xa873);
  uStack_140 = 8;
  __m68k_trap(0xa889);
  uStack_142 = 0x6a;
  uStack_144 = 0x30;
  __m68k_trap(0xa893);
  uStack_148 = 0x112ce;
  (*pcRam0100175a)();
  uStack_148 = 0x680063;
  __m68k_trap(0xa893);
  (*pcRam0100167a)();
  (*pcRam0100175a)();
  __m68k_trap(0xa14d);
  __m68k_trap(0xa04c);
  puVar1 = &uStack_148;
  do {
    while( true ) {
      do {
        puVar3 = (undefined1 *)puVar1;
        __m68k_trap(0xa9b4);
        puVar3[-2] = 0;
        *(undefined2 *)(puVar3 + -4) = 0xffff;
        *(EventRecord **)(puVar3 + -8) = &EStack_32;
        __m68k_trap(0xa970);
        puVar1 = (undefined4 *)(puVar3 + -6);
      } while (puVar3[-8] == '\0');
      puVar3[-8] = 0;
      *(EventRecord **)(puVar3 + -0xc) = &EStack_32;
      __m68k_trap(0xa97f);
      if (puVar3[-0xc] != '\0') break;
      if ((EStack_32.what == autoKey) || (EStack_32.what == keyDown)) {
        *(undefined2 *)(puVar3 + -0xc) = 10;
        __m68k_trap(0xa9c8);
        puVar1 = (undefined4 *)(puVar3 + -0xc);
      }
      else {
        puVar1 = (undefined4 *)(puVar3 + -10);
        if (EStack_32.what == mouseDown) {
          *(undefined2 *)(puVar3 + -0xc) = 0;
          *(Point *)(puVar3 + -0x10) = EStack_32.where;
          *(int **)(puVar3 + -0x14) = &iStack_22;
          __m68k_trap(0xa92c);
          sStack_1e = *(short *)(puVar3 + -0x14);
          if (sStack_1e == 1) {
            *(undefined2 *)(puVar3 + -0x14) = 10;
            __m68k_trap(0xa9c8);
            puVar1 = (undefined4 *)(puVar3 + -0x14);
          }
          else if (sStack_1e == 2) {
            *(EventRecord **)(puVar3 + -0x16) = &EStack_32;
            *(int *)(puVar3 + -0x1a) = iStack_22;
            __m68k_trap(0xa9b3);
            puVar1 = (undefined4 *)(puVar3 + -0x1a);
          }
          else {
            puVar1 = (undefined4 *)(puVar3 + -0x12);
            if (sStack_1e == 3) {
              if (iStack_22 == a5_globals_model.chart_port) {
                *(undefined4 *)(puVar3 + -0x16) = 0x113d2;
                handle_ship_route_click(&SStack_124,&EStack_32,asStack_126,pvStack_1c);
                puVar1 = (undefined4 *)(puVar3 + -0x12);
              }
              else {
                *(undefined2 *)(puVar3 + -0x14) = 10;
                __m68k_trap(0xa9c8);
                puVar1 = (undefined4 *)(puVar3 + -0x14);
              }
            }
          }
        }
      }
    }
    *(undefined4 *)(puVar3 + -0xe) = 0x11350;
    bVar2 = handle_ship_editor_dialog_event
                      (&SStack_124,&EStack_32,asStack_126,pvStack_1c,(schar)uStack_14,
                       (short)uStack_10);
    puVar1 = (undefined4 *)(puVar3 + -10);
  } while (!bVar2);
  *(void **)(puVar3 + -0xe) = pvStack_1c;
  __m68k_trap(0xa983);
  return;
}



/* ---- CODE9.bin:00011418 handle_ship_route_click ---- */

// WARNING: Unknown calling convention

void handle_ship_route_click(ShipSlot *ship,EventRecord *event,schar *current_ship,void *dialog)

{
  short sVar1;
  bool bVar2;
  short *psVar3;
  short sStack_3c;
  char cStack_3a;
  undefined1 uStack_39;
  undefined2 uStack_38;
  Point PStack_36;
  undefined1 uStack_32;
  Point *pPStack_30;
  undefined2 uStack_2c;
  long lStack_2a;
  ShipSlot *pSStack_1c;
  EventRecord *pEStack_18;
  
                    // A5 global: chart_port
  lStack_2a = a5_globals_model.chart_port;
  __m68k_trap(0xa873);
  uStack_2c = 8;
  __m68k_trap(0xa89c);
  pPStack_30 = &event->where;
  __m68k_trap(0xa871);
  uStack_32 = 0;
  PStack_36 = event->where;
  cStack_3a = (char)((uint)a5_globals_model.hit_region_handles[1] >> 0x18);
  uStack_38 = (undefined2)a5_globals_model.hit_region_handles[1];
  __m68k_trap(0xa8e8);
  if (cStack_3a == '\0') {
    pSStack_1c = ship;
    pEStack_18 = event;
    if (ship->waypoint_count == 0) {
      sStack_3c = 1;
      cStack_3a = '\x14';
      uStack_39 = 0x7a;
      (*pcRam01001652)();
      sStack_3c = 1;
      cStack_3a = '\x14';
      uStack_39 = 0x8e;
      (*pcRam0100198a)();
    }
    if ((pSStack_1c->waypoint_count == 0x14) || ((pEStack_18->where).h < 0x12)) {
      bVar2 = true;
    }
    else {
      bVar2 = false;
    }
    if ((bVar2) || (0x123 < (pEStack_18->where).h)) {
      bVar2 = true;
    }
    else {
      bVar2 = false;
    }
    if (bVar2) {
      psVar3 = (short *)&cStack_3a;
      cStack_3a = '\0';
      uStack_39 = 10;
      __m68k_trap(0xa9c8);
    }
    else {
      sVar1 = (pEStack_18->where).h;
      cStack_3a = (char)((ushort)sVar1 >> 8);
      uStack_39 = (undefined1)sVar1;
      sStack_3c = (pEStack_18->where).v;
      __m68k_trap(0xa891);
      pSStack_1c->waypoint_count = pSStack_1c->waypoint_count + 1;
      pSStack_1c->waypoint_x[pSStack_1c->waypoint_count] =
           (short)((pEStack_18->where).h + -0x12) * 0x38d;
      pSStack_1c->waypoint_y[pSStack_1c->waypoint_count] = (pEStack_18->where).v * 0x38d;
      (*pcRam0100198a)();
      psVar3 = &sStack_3c;
    }
    *(void **)((int)psVar3 + -4) = dialog;
    __m68k_trap(0xa873);
    *(undefined2 *)((int)psVar3 + -6) = 0x6a;
    *(undefined2 *)((int)psVar3 + -8) = 0x30;
    __m68k_trap(0xa893);
    *(undefined4 *)((int)psVar3 + -0xc) = 0x11584;
    (*pcRam0100167a)();
    *(undefined4 *)((int)psVar3 + -0xc) = 0x1158e;
    (*pcRam0100175a)();
    *(undefined2 *)((int)psVar3 + -10) = 99;
    *(undefined2 *)((int)psVar3 + -0xc) = 0x68;
    __m68k_trap(0xa893);
    *(undefined4 *)((int)psVar3 + -0x10) = 0x115ac;
    (*pcRam0100167a)();
    *(undefined1 **)((int)psVar3 + -0x10) = &LAB_000115b6;
    (*pcRam0100175a)();
  }
  return;
}



/* ---- CODE9.bin:000115bc handle_ship_editor_dialog_event ---- */

// WARNING: Unknown calling convention

bool handle_ship_editor_dialog_event
               (ShipSlot *ship,EventRecord *event,schar *current_ship,void *dialog,schar ship_count,
               short mission_number)

{
  char cStack_64;
  undefined2 uVar1;
  undefined1 *puVar2;
  int iStack_2e;
  short sStack_2a;
  undefined1 auStack_28 [4];
  ShipSlot *pSStack_24;
  EventRecord *pEStack_20;
  
  puVar2 = auStack_28;
  cStack_64 = (char)((uint)&sStack_2a >> 0x18);
  uVar1 = SUB42(&sStack_2a,0);
  __m68k_trap(0xa980);
  if (cStack_64 != '\0') {
    pSStack_24 = ship;
    pEStack_20 = event;
    if (sStack_2a == 1) {
      if ('\0' < (char)ship->waypoint_count) {
        write_ship_slot(ship,mission_number,(short)*current_ship);
      }
      if (*current_ship == ship_count) {
        return true;
      }
      *current_ship = *current_ship + '\x01';
      (*pcRam0100198a)(uVar1,puVar2,event);
      for (iStack_2e = 6; iStack_2e < 0xb; iStack_2e = iStack_2e + 1) {
        (*pcRam0100198a)();
      }
      (*pcRam0100198a)();
      pSStack_24->waypoint_count = 0;
      pSStack_24->ship_class = PT_BOAT;
      pSStack_24->loop_waypoint = 1;
      __m68k_trap(0xa873);
      __m68k_trap(0xa893);
      (*pcRam0100175a)(0x30,0x6a,(short)((uint)dialog >> 0x10),(char)dialog);
      __m68k_trap(0xa893);
      (*pcRam0100167a)(0x68,99);
      (*pcRam0100175a)();
    }
    else if (sStack_2a == 5) {
      ship->loop_waypoint = ship->waypoint_count;
      (*pcRam0100198a)();
    }
    else if ((((sStack_2a == 6) || (sStack_2a == 7)) || (sStack_2a == 8)) ||
            ((sStack_2a == 9 || (sStack_2a == 10)))) {
      (*pcRam0100198a)();
      pSStack_24->ship_class = (char)sStack_2a + ~SUB_TENDER;
      (*pcRam0100198a)();
    }
  }
  return false;
}



/* ---- CODE9.bin:00011784 extra_missions_dialog ---- */

// WARNING: Unknown calling convention

bool extra_missions_dialog(GameState *game)

{
  undefined1 uVar1;
  int *piVar2;
  int aiStack_36 [5];
  undefined2 uStack_22;
  undefined4 uStack_20;
  short sStack_1c;
  short sStack_1a;
  short sStack_18;
  short sStack_16;
  undefined4 uStack_14;
  GameState *pGStack_10;
  
  sStack_1c = 0;
  for (sStack_1a = 0; sStack_1a < 0x59; sStack_1a = sStack_1a + 1) {
                    // A5 global: ship_name_usage
    if (0 < *(short *)((int)a5_globals_model.ship_name_usage + (int)(short)(sStack_1a << 1))) {
      sStack_1c = sStack_1c + 1;
    }
  }
  pGStack_10 = game;
  if (0x4f < sStack_1c) {
    uStack_20 = 0x117e6;
    uVar1 = (*pcRam0100177a)();
    return (bool)uVar1;
  }
  sStack_18 = 4;
  uStack_20 = 0;
  uStack_22 = 0x15ea;
  aiStack_36[4] = 0;
  __m68k_trap(0xa97c);
  uStack_14 = 0xffffffff;
  (*pcRam0100198a)();
  piVar2 = aiStack_36 + 4;
  while( true ) {
    *(undefined4 *)((int)piVar2 + -4) = 0;
    *(short **)((int)piVar2 + -8) = &sStack_16;
    __m68k_trap(0xa991);
    if (sStack_16 == 1) {
      *(undefined4 *)((int)piVar2 + -0xc) = uStack_14;
      __m68k_trap(0xa983);
      *(undefined4 *)((int)piVar2 + -0x10) = 0x11840;
      start_mission(pGStack_10,sStack_18 + 7);
      return true;
    }
    if (sStack_16 == 2) break;
    if (((((((sStack_16 == 4) || (sStack_16 == 5)) || (sStack_16 == 6)) ||
          ((sStack_16 == 7 || (sStack_16 == 8)))) ||
         ((sStack_16 == 9 || ((sStack_16 == 10 || (sStack_16 == 0xb)))))) ||
        ((sStack_16 == 0xc || (sStack_16 == 0xd)))) && (sStack_18 != sStack_16)) {
      *(undefined4 *)((int)piVar2 + -0xc) = 0x11874;
      (*pcRam0100198a)();
      *(undefined4 *)((int)piVar2 + -0xc) = 0x11888;
      (*pcRam0100198a)();
      sStack_18 = sStack_16;
    }
    piVar2 = (int *)((int)piVar2 + -8);
  }
  *(undefined4 *)((int)piVar2 + -0xc) = uStack_14;
  __m68k_trap(0xa983);
  return false;
}



/* ---- CODE9.bin:000118ea radio_for_help ---- */

// WARNING: Unknown calling convention

void radio_for_help(GameState *game)

{
  radio_message_box(s_MAYDAY____MAYDAY____USS_GROWLER_R_00011a44,true);
  (game->sub).ships[0].waypoint_x[0] = (game->sub).x + -0x708;
  (game->sub).ships[0].waypoint_y[0] = (game->sub).y + -0x708;
  (game->sub).ships[0].next_waypoint = 0;
  return;
}



/* ---- CODE9.bin:0001193e mission_complete ---- */

// WARNING: Unknown calling convention

void mission_complete(GameState *game)

{
  MissionCategory MVar1;
  
  (*pcRam0100177a)(0);
                    // A5 global: menus_5
  __m68k_trap(0xa939);
  __m68k_trap(0xa939);
  __m68k_trap(0xa939);
  __m68k_trap(0xa939);
  (game->sub).mission.accomplished = true;
  MVar1 = (game->sub).mission.category;
  if (MVar1 == MISSION_DESTROY) {
    a5_globals_model.mission_progress.destroy_done =
         a5_globals_model.mission_progress.destroy_done + 1;
  }
  else if (MVar1 == MISSION_RESCUE) {
    a5_globals_model.mission_progress.rescue_done =
         a5_globals_model.mission_progress.rescue_done + 1;
  }
  else if (MVar1 == MISSION_MINE) {
    a5_globals_model.mission_progress.mine_done = a5_globals_model.mission_progress.mine_done + 1;
  }
  return;
}


