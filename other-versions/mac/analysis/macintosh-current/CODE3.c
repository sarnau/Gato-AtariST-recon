/*
 * Fresh Ghidra MCP export for CODE3.bin.
 * Evidence only: this is not yet reconstructed source code.
 * Language assertion: 68000:BE:32:Macintosh.
 */

/* ---- CODE3.bin:00010000 create_game_windows ---- */

// WARNING: Globals starting with '_' overlap smaller symbols at the same address
// WARNING: Unknown calling convention

void create_game_windows(bool protection_failed)

{
                    // A5 global: gauge_text_bounds
  a5_globals_model.panel_port = create_and_set_port(&a5_globals_model.gauge_text_bounds,8,2);
                    // A5 global: panel_port
                    // A5 global: mini_chart_bounds
  a5_globals_model.view_port = create_and_set_port(&a5_globals_model.mini_chart_bounds,7,2);
                    // A5 global: view_port
                    // A5 global: damage_bounds
  a5_globals_model.chart_port = create_and_set_port(&a5_globals_model.damage_bounds,6,2);
                    // A5 global: chart_port
                    // A5 global: periscope_bounds
  a5_globals_model.gauge_port = create_and_set_port(&a5_globals_model.periscope_bounds,5,2);
                    // A5 global: gauge_port
                    // A5 global: gauge_bounds
  a5_globals_model.periscope_port = create_and_set_port(&a5_globals_model.gauge_bounds,4,2);
                    // A5 global: periscope_port
                    // A5 global: chart_bounds
  a5_globals_model.damage_port = create_and_set_port(&a5_globals_model.chart_bounds,3,2);
                    // A5 global: damage_port
                    // A5 global: view_bounds
  a5_globals_model.mini_chart_port = create_and_set_port(&a5_globals_model.view_bounds,2,2);
                    // A5 global: mini_chart_port
                    // A5 global: panel_bounds
  a5_globals_model.gauge_text_port = create_and_set_port(&a5_globals_model.panel_bounds,1,2);
                    // A5 global: gauge_text_port
                    // A5 global: copy_protection_failed
  a5_globals_model.copy_protection_failed._0_1_ = protection_failed;
  return;
}



/* ---- CODE3.bin:000100e6 show_startup_intro ---- */

// WARNING: Globals starting with '_' overlap smaller symbols at the same address
// WARNING: Unknown calling convention

void show_startup_intro(bool protection_failed)

{
  int local_24;
  
                    // A5 global: view_rect
  CtoPStr(&DAT_00010c46);
  __m68k_trap(0xa913);
  PtoCStr(&DAT_00010c46);
  __m68k_trap(0xa873);
  for (local_24 = 0; local_24 < 8; local_24 = local_24 + 1) {
    a5_globals_model.black_pattern[local_24] = 0xff;
  }
  for (local_24 = 0; local_24 < 7; local_24 = local_24 + 2) {
    a5_globals_model.gray_pattern[local_24] = 0x55;
    a5_globals_model.gray_pattern[local_24 + 1] = 0xaa;
    a5_globals_model.copy_protection_failed._0_1_ = protection_failed;
    a5_globals_model.chart_border_pattern[local_24] = 0xaa;
    a5_globals_model.chart_border_pattern[local_24 + 1] = 0;
  }
  draw_spectrum_holobyte_logo();
  animate_intro_wipe();
  delay_ticks(1000);
  draw_presents_card();
  delay_ticks(0x5dc);
  clear_screen();
  scroll_gato_title();
  __m68k_trap(0xa914);
  return;
}



/* ---- CODE3.bin:000101fc animate_intro_wipe ---- */

// WARNING: Unknown calling convention

void animate_intro_wipe(void)

{
  undefined1 *puVar1;
  undefined2 *puVar2;
  undefined1 *puVar3;
  short *psVar4;
  undefined2 auStack_36 [2];
  undefined1 auStack_32 [30];
  int iStack_14;
  int iStack_10;
  
  __m68k_trap(0xa89c);
  __m68k_trap(0xa89d);
  __m68k_trap(0xa893);
  __m68k_trap(0xa891);
  __m68k_trap(0xa891);
  __m68k_trap(0xa891);
  __m68k_trap(0xa89b);
  puVar1 = auStack_32;
  __m68k_trap(0xa893);
  for (iStack_10 = 1; iStack_10 < 200; iStack_10 = iStack_10 + 1) {
    *(undefined2 *)(puVar1 + -2) = 1;
    puVar2 = (undefined2 *)(puVar1 + -4);
    puVar1 = puVar1 + -4;
    *puVar2 = 0;
    __m68k_trap(0xa892);
    for (iStack_14 = 1; iStack_14 < 100; iStack_14 = iStack_14 + 1) {
    }
  }
  *(undefined2 *)(puVar1 + -2) = 2;
  puVar3 = puVar1 + -4;
  *(undefined2 *)(puVar1 + -4) = 2;
  __m68k_trap(0xa89b);
  for (iStack_10 = 1; iStack_10 < 0x1d; iStack_10 = iStack_10 + 1) {
    *(undefined4 *)(puVar3 + -4) = 0x1000120;
    __m68k_trap(0xa89d);
    *(undefined2 *)(puVar3 + -6) = 0x100;
    *(undefined2 *)(puVar3 + -8) = 0xd2;
    __m68k_trap(0xa893);
    *(undefined2 *)(puVar3 + -10) = 500;
    *(short *)(puVar3 + -0xc) = 0xb6 - (short)iStack_10;
    __m68k_trap(0xa891);
    *(undefined4 *)(puVar3 + -0x10) = 0x1000128;
    __m68k_trap(0xa89d);
    *(undefined2 *)(puVar3 + -0x12) = 0x100;
    *(undefined2 *)(puVar3 + -0x14) = 0xd2;
    __m68k_trap(0xa893);
    *(undefined2 *)(puVar3 + -0x16) = 500;
    psVar4 = (short *)(puVar3 + -0x18);
    puVar3 = puVar3 + -0x18;
    *psVar4 = (short)iStack_10 + 0xb6;
    __m68k_trap(0xa891);
    for (iStack_14 = 1; iStack_14 < 400; iStack_14 = iStack_14 + 1) {
    }
  }
  return;
}



/* ---- CODE3.bin:0001034e draw_spectrum_holobyte_logo ---- */

// WARNING: Unknown calling convention

void draw_spectrum_holobyte_logo(void)

{
  __m68k_trap(0xa8a7);
  __m68k_trap(0xa9bc);
  __m68k_trap(0xa8f6);
  __m68k_trap(0xa8f5);
  return;
}



/* ---- CODE3.bin:0001038e draw_presents_card ---- */

// WARNING: Unknown calling convention

void draw_presents_card(void)

{
  __m68k_trap(0xa8a7);
  __m68k_trap(0xa9bc);
  __m68k_trap(0xa8f6);
  __m68k_trap(0xa8f5);
  return;
}



/* ---- CODE3.bin:000103ce scroll_gato_title ---- */

// WARNING: Globals starting with '_' overlap smaller symbols at the same address
// WARNING: Unknown calling convention

void scroll_gato_title(void)

{
  undefined2 *puVar1;
  undefined4 *puVar2;
  undefined2 uStack_42;
  undefined2 uStack_40;
  undefined2 uStack_3e;
  undefined2 uStack_3c;
  undefined1 *puStack_3a;
  undefined1 *puStack_36;
  undefined2 uStack_32;
  undefined2 uStack_30;
  undefined2 uStack_2e;
  undefined2 uStack_2c;
  undefined2 uStack_2a;
  undefined2 uStack_28;
  undefined2 uStack_26;
  undefined1 *local_24;
  int iStack_20;
  undefined4 uStack_1c;
  undefined4 uStack_18;
  undefined1 auStack_14 [12];
  
  __m68k_trap(0xa8d8);
  uStack_1c = 0;
  local_24 = auStack_14;
  uStack_26 = 0x30;
  uStack_28 = 0x4f;
  uStack_2a = 0x1d0;
  uStack_2c = 0x10f;
  __m68k_trap(0xa8a7);
  uStack_2e = 0;
  __m68k_trap(0xa9bc);
  uStack_18 = 0x160000;
  uStack_32 = 0x16;
  uStack_30 = 0;
  puStack_36 = auStack_14;
  __m68k_trap(0xa8f6);
  puStack_3a = auStack_14;
  uStack_3c = 0x30;
  uStack_3e = 0x4f;
  uStack_40 = 0x1d0;
  uStack_42 = 0x156;
  __m68k_trap(0xa8a7);
  delay_ticks(0x76c);
  puVar1 = &uStack_42;
  for (iStack_20 = 0; iStack_20 < 0x108; iStack_20 = iStack_20 + 1) {
    *(undefined1 **)((int)puVar1 + -4) = auStack_14;
    *(undefined2 *)((int)puVar1 + -6) = 0;
    *(undefined2 *)((int)puVar1 + -8) = 1;
    puVar2 = (undefined4 *)((int)puVar1 + -0xc);
    puVar1 = (undefined2 *)((int)puVar1 + -0xc);
    *puVar2 = uStack_1c;
    __m68k_trap(0xa8ef);
  }
  *(undefined4 *)((int)puVar1 + -4) = uStack_18;
  __m68k_trap(0xa8f5);
  *(undefined4 *)((int)puVar1 + -8) = uStack_1c;
  __m68k_trap(0xa8d9);
  return;
}



/* ---- CODE3.bin:00010474 init_menus ---- */

// WARNING: Unknown calling convention

void init_menus(void)

{
  __m68k_trap(0xa97b);
  __m68k_trap(0xa930);
  __m68k_trap(0xa9cc);
  init_menu_resources();
  init_island_geometry();
  init_hit_regions();
  return;
}



/* ---- CODE3.bin:00010494 init_menu_resources ---- */

// WARNING: Unknown calling convention

void init_menu_resources(void)

{
  undefined4 uVar1;
  int *piVar2;
  undefined2 *puVar3;
  undefined1 local_18 [4];
  long local_14;
  int local_10 [2];
  
  piVar2 = local_10;
  for (local_10[0] = 0; local_10[0] < 8; local_10[0] = local_10[0] + 1) {
    *(undefined4 *)((int)piVar2 + -4) = 0;
    *(short *)((int)piVar2 + -6) = (short)local_10[0] + 200;
    __m68k_trap(0xa9bf);
    uVar1 = *(undefined4 *)((int)piVar2 + -6);
    *(undefined4 *)(local_10[0] * 4 + 0x1000000) = uVar1;
    *(undefined4 *)((int)piVar2 + -6) = uVar1;
    puVar3 = (undefined2 *)((int)piVar2 + -8);
    piVar2 = (int *)((int)piVar2 + -8);
    *puVar3 = 0;
    __m68k_trap(0xa935);
  }
                    // A5 global: menus
  *(long *)((int)piVar2 + -4) = a5_globals_model.menus[0];
  *(undefined4 *)((int)piVar2 + -8) = 0x44525652;
  __m68k_trap(0xa94d);
  return;
}



/* ---- CODE3.bin:000104f8 init_island_geometry ---- */

// WARNING: Unknown calling convention

void init_island_geometry(void)

{
                    // A5 global: chart_picture_rects
  __m68k_trap(0xa8a7);
  __m68k_trap(0xa8a7);
  __m68k_trap(0xa8a7);
  __m68k_trap(0xa8a7);
  __m68k_trap(0xa8a7);
  __m68k_trap(0xa8a7);
  __m68k_trap(0xa8a7);
  __m68k_trap(0xa8a7);
  __m68k_trap(0xa8a7);
  __m68k_trap(0xa8a7);
  __m68k_trap(0xa8a7);
  __m68k_trap(0xa8a7);
  a5_globals_model.chart_picture_ids[0] = 2;
  a5_globals_model.chart_picture_ids[1] = 4;
  a5_globals_model.chart_picture_ids[2] = 5;
  a5_globals_model.chart_picture_ids[3] = 6;
  a5_globals_model.chart_picture_ids[4] = 9;
  a5_globals_model.chart_picture_ids[5] = 10;
  a5_globals_model.chart_picture_ids[6] = 0xb;
  a5_globals_model.chart_picture_ids[7] = 0xd;
  a5_globals_model.chart_picture_ids[8] = 0xe;
  a5_globals_model.chart_picture_ids[9] = 0x10;
  a5_globals_model.chart_picture_ids[10] = 0x12;
  a5_globals_model.chart_picture_ids[0xb] = 0x13;
  return;
}



/* ---- CODE3.bin:0001066c init_hit_regions ---- */

// WARNING: Globals starting with '_' overlap smaller symbols at the same address
// WARNING: Unknown calling convention

void init_hit_regions(void)

{
  undefined2 *puVar1;
  int *piVar2;
  undefined1 *puVar3;
  int *piVar4;
  undefined1 *puVar5;
  int *piVar6;
  undefined2 uStack_1a0;
  undefined2 uStack_19e;
  undefined2 uStack_19c;
  undefined2 uStack_19a;
  undefined4 uStack_198;
  undefined2 uStack_194;
  undefined2 uStack_192;
  undefined2 uStack_190;
  undefined2 uStack_18e;
  undefined4 uStack_18c;
  undefined2 uStack_188;
  undefined2 uStack_186;
  undefined2 uStack_184;
  undefined2 uStack_182;
  undefined4 uStack_180;
  undefined2 uStack_17c;
  undefined2 uStack_17a;
  undefined2 uStack_178;
  undefined2 uStack_176;
  undefined4 uStack_174;
  undefined2 uStack_170;
  undefined2 uStack_16e;
  undefined2 uStack_16c;
  undefined2 uStack_16a;
  undefined4 uStack_168;
  undefined4 uStack_164;
  undefined2 uStack_160;
  undefined2 uStack_15e;
  undefined2 uStack_15c;
  undefined2 uStack_15a;
  undefined2 uStack_158;
  undefined2 uStack_156;
  undefined2 uStack_154;
  undefined2 uStack_152;
  undefined2 uStack_150;
  undefined2 uStack_14e;
  undefined2 uStack_14c;
  undefined2 uStack_14a;
  undefined2 uStack_148;
  undefined2 uStack_146;
  undefined4 uStack_144;
  undefined4 uStack_140;
  undefined2 uStack_13c;
  undefined2 uStack_13a;
  undefined2 uStack_138;
  undefined2 uStack_136;
  undefined2 uStack_134;
  undefined2 uStack_132;
  undefined2 uStack_130;
  undefined2 uStack_12e;
  undefined2 uStack_12c;
  undefined2 uStack_12a;
  undefined2 uStack_128;
  undefined2 uStack_126;
  undefined2 uStack_124;
  undefined2 uStack_122;
  undefined4 uStack_120;
  undefined4 uStack_11c;
  undefined2 uStack_118;
  undefined2 uStack_116;
  undefined2 uStack_114;
  undefined2 uStack_112;
  undefined2 uStack_110;
  undefined2 uStack_10e;
  undefined2 uStack_10c;
  undefined2 uStack_10a;
  undefined2 uStack_108;
  undefined2 uStack_106;
  undefined2 uStack_104;
  undefined2 uStack_102;
  undefined2 uStack_100;
  undefined2 uStack_fe;
  undefined4 uStack_fc;
  undefined4 uStack_f8;
  undefined2 uStack_f4;
  undefined2 uStack_f2;
  undefined2 uStack_f0;
  undefined2 uStack_ee;
  undefined2 uStack_ec;
  undefined2 uStack_ea;
  undefined2 uStack_e8;
  undefined2 uStack_e6;
  undefined2 uStack_e4;
  undefined2 uStack_e2;
  undefined2 uStack_e0;
  undefined2 uStack_de;
  undefined2 uStack_dc;
  undefined2 uStack_da;
  undefined4 uStack_d8;
  undefined4 uStack_d4;
  undefined2 uStack_d0;
  undefined2 uStack_ce;
  undefined2 uStack_cc;
  undefined2 uStack_ca;
  undefined2 uStack_c8;
  undefined2 uStack_c6;
  undefined4 uStack_c4;
  undefined4 uStack_c0;
  undefined2 uStack_bc;
  undefined2 uStack_ba;
  undefined2 uStack_b8;
  undefined2 uStack_b6;
  undefined2 uStack_b4;
  undefined2 uStack_b2;
  undefined4 uStack_b0;
  undefined4 uStack_ac;
  undefined2 uStack_a8;
  undefined2 uStack_a6;
  undefined2 uStack_a4;
  undefined2 uStack_a2;
  undefined2 uStack_a0;
  undefined2 uStack_9e;
  undefined4 uStack_9c;
  undefined4 uStack_98;
  undefined2 uStack_94;
  undefined2 uStack_92;
  undefined2 uStack_90;
  undefined2 uStack_8e;
  undefined2 uStack_8c;
  undefined2 uStack_8a;
  undefined4 uStack_88;
  undefined4 uStack_84;
  undefined4 uStack_80;
  undefined4 uStack_7c;
  undefined4 uStack_78;
  undefined1 *puStack_74;
  undefined2 uStack_70;
  undefined2 uStack_6e;
  undefined2 uStack_6c;
  undefined2 uStack_6a;
  undefined1 *puStack_68;
  undefined4 uStack_64;
  undefined4 uStack_60;
  undefined4 uStack_5c;
  undefined4 uStack_58;
  undefined1 *puStack_54;
  undefined2 uStack_50;
  undefined2 uStack_4e;
  undefined2 uStack_4c;
  undefined2 uStack_4a;
  undefined1 *puStack_48;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined2 uStack_3c;
  undefined2 uStack_3a;
  undefined2 uStack_38;
  undefined2 uStack_36;
  undefined1 *local_34;
  int iStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  undefined4 uStack_24;
  undefined4 uStack_20;
  Rect RStack_1c;
  undefined1 auStack_14 [12];
  
  __m68k_trap(0xa8d8);
  uStack_20 = 0;
  __m68k_trap(0xa8da);
  local_34 = auStack_14;
  uStack_36 = 0x12;
  uStack_38 = 0;
  uStack_3a = 0x7e;
  uStack_3c = 0x6e;
  __m68k_trap(0xa8a7);
  puStack_40 = auStack_14;
  __m68k_trap(0xa8b7);
  uStack_44 = 0;
  __m68k_trap(0xa8db);
  __m68k_trap(0xa8d8);
  uStack_24 = 0;
  __m68k_trap(0xa8da);
  puStack_48 = auStack_14;
  uStack_4a = 0x48;
  uStack_4c = 0;
  uStack_4e = 0x1b4;
  uStack_50 = 0x6e;
  __m68k_trap(0xa8a7);
  puStack_54 = auStack_14;
  __m68k_trap(0xa8a1);
  uStack_58 = 0;
  __m68k_trap(0xa8db);
  __m68k_trap(0xa8d8);
  uStack_2c = 0;
  uStack_5c = 0;
  uStack_60 = 0;
  uStack_64 = 0;
  __m68k_trap(0xa8e5);
  __m68k_trap(0xa8d8);
  uStack_28 = 0;
  __m68k_trap(0xa8da);
  puStack_68 = auStack_14;
  uStack_6a = 0x17e;
  uStack_6c = 0;
  uStack_6e = 0x1ea;
  uStack_70 = 0x6e;
  __m68k_trap(0xa8a7);
  puStack_74 = auStack_14;
  __m68k_trap(0xa8b7);
  uStack_78 = 0;
  __m68k_trap(0xa8db);
  __m68k_trap(0xa8d8);
  a5_globals_model.hit_region_handles[3] = 0;
  uStack_7c = 0;
  uStack_80 = 0;
  uStack_84 = 0;
  __m68k_trap(0xa8e5);
  __m68k_trap(0xa8d8);
  a5_globals_model.hit_region_handles[10] = 0;
  __m68k_trap(0xa8da);
  uStack_88 = 0x2a01b9;
  __m68k_trap(0xa893);
  uStack_8a = 0x1c6;
  uStack_8c = 0x1f;
  __m68k_trap(0xa891);
  uStack_8e = 0x1d2;
  uStack_90 = 0x2a;
  __m68k_trap(0xa891);
  uStack_92 = 0x1b9;
  uStack_94 = 0x2a;
  __m68k_trap(0xa891);
  uStack_98 = 0;
  __m68k_trap(0xa8db);
  __m68k_trap(0xa8d8);
  a5_globals_model.hit_region_handles[8] = 0;
  __m68k_trap(0xa8da);
  uStack_9c = 0x1101b9;
  __m68k_trap(0xa893);
  uStack_9e = 0x1c6;
  uStack_a0 = 0x1e;
  __m68k_trap(0xa891);
  uStack_a2 = 0x1d2;
  uStack_a4 = 0x11;
  __m68k_trap(0xa891);
  uStack_a6 = 0x1b9;
  uStack_a8 = 0x11;
  __m68k_trap(0xa891);
  uStack_ac = 0;
  __m68k_trap(0xa8db);
  __m68k_trap(0xa8d8);
  a5_globals_model.hit_region_handles[0xb] = 0;
  __m68k_trap(0xa8da);
  uStack_b0 = 0x2a01b9;
  __m68k_trap(0xa893);
  uStack_b2 = 0x1c6;
  uStack_b4 = 0x1e;
  __m68k_trap(0xa891);
  uStack_b6 = 0x1b9;
  uStack_b8 = 0x11;
  __m68k_trap(0xa891);
  uStack_ba = 0x1b9;
  uStack_bc = 0x2a;
  __m68k_trap(0xa891);
  uStack_c0 = 0;
  __m68k_trap(0xa8db);
  __m68k_trap(0xa8d8);
  a5_globals_model.hit_region_handles[9] = 0;
  __m68k_trap(0xa8da);
  uStack_c4 = 0x2a01d2;
  __m68k_trap(0xa893);
  uStack_c6 = 0x1c7;
  uStack_c8 = 0x1e;
  __m68k_trap(0xa891);
  uStack_ca = 0x1d2;
  uStack_cc = 0x11;
  __m68k_trap(0xa891);
  uStack_ce = 0x1d2;
  uStack_d0 = 0x2a;
  __m68k_trap(0xa891);
  uStack_d4 = 0;
  __m68k_trap(0xa8db);
  __m68k_trap(0xa8d8);
  a5_globals_model.hit_region_handles[6] = 0;
  __m68k_trap(0xa8da);
  uStack_d8 = 0x27019b;
  __m68k_trap(0xa893);
  uStack_da = 0x19b;
  uStack_dc = 0x1d;
  __m68k_trap(0xa891);
  uStack_de = 0x1a0;
  uStack_e0 = 0x1d;
  __m68k_trap(0xa891);
  uStack_e2 = 0x194;
  uStack_e4 = 0x11;
  __m68k_trap(0xa891);
  uStack_e6 = 0x188;
  uStack_e8 = 0x1d;
  __m68k_trap(0xa891);
  uStack_ea = 0x18e;
  uStack_ec = 0x1d;
  __m68k_trap(0xa891);
  uStack_ee = 0x18e;
  uStack_f0 = 0x27;
  __m68k_trap(0xa891);
  uStack_f2 = 0x19b;
  uStack_f4 = 0x27;
  __m68k_trap(0xa891);
  uStack_f8 = 0;
  __m68k_trap(0xa8db);
  __m68k_trap(0xa8d8);
  a5_globals_model.hit_region_handles[7] = 0;
  __m68k_trap(0xa8da);
  uStack_fc = 0x3a019b;
  __m68k_trap(0xa893);
  uStack_fe = 0x19b;
  uStack_100 = 0x44;
  __m68k_trap(0xa891);
  uStack_102 = 0x1a0;
  uStack_104 = 0x44;
  __m68k_trap(0xa891);
  uStack_106 = 0x194;
  uStack_108 = 0x50;
  __m68k_trap(0xa891);
  uStack_10a = 0x188;
  uStack_10c = 0x44;
  __m68k_trap(0xa891);
  uStack_10e = 0x18e;
  uStack_110 = 0x44;
  __m68k_trap(0xa891);
  uStack_112 = 0x18e;
  uStack_114 = 0x3a;
  __m68k_trap(0xa891);
  uStack_116 = 0x19b;
  uStack_118 = 0x3a;
  __m68k_trap(0xa891);
  uStack_11c = 0;
  __m68k_trap(0xa8db);
  __m68k_trap(0xa8d8);
  a5_globals_model.hit_region_handles[4] = 0;
  __m68k_trap(0xa8da);
  uStack_120 = 0x2a018b;
  __m68k_trap(0xa893);
  uStack_122 = 0x181;
  uStack_124 = 0x2a;
  __m68k_trap(0xa891);
  uStack_126 = 0x181;
  uStack_128 = 0x24;
  __m68k_trap(0xa891);
  uStack_12a = 0x174;
  uStack_12c = 0x30;
  __m68k_trap(0xa891);
  uStack_12e = 0x181;
  uStack_130 = 0x3c;
  __m68k_trap(0xa891);
  uStack_132 = 0x181;
  uStack_134 = 0x37;
  __m68k_trap(0xa891);
  uStack_136 = 0x18b;
  uStack_138 = 0x37;
  __m68k_trap(0xa891);
  uStack_13a = 0x18b;
  uStack_13c = 0x2a;
  __m68k_trap(0xa891);
  uStack_140 = 0;
  __m68k_trap(0xa8db);
  __m68k_trap(0xa8d8);
  a5_globals_model.hit_region_handles[5] = 0;
  __m68k_trap(0xa8da);
  uStack_144 = 0x2a019e;
  __m68k_trap(0xa893);
  uStack_146 = 0x1a8;
  uStack_148 = 0x2a;
  __m68k_trap(0xa891);
  uStack_14a = 0x1a8;
  uStack_14c = 0x25;
  __m68k_trap(0xa891);
  uStack_14e = 0x1b4;
  uStack_150 = 0x30;
  __m68k_trap(0xa891);
  uStack_152 = 0x1a8;
  uStack_154 = 0x3c;
  __m68k_trap(0xa891);
  uStack_156 = 0x1a8;
  uStack_158 = 0x37;
  __m68k_trap(0xa891);
  uStack_15a = 0x19e;
  uStack_15c = 0x37;
  __m68k_trap(0xa891);
  uStack_15e = 0x19e;
  uStack_160 = 0x2a;
  __m68k_trap(0xa891);
  uStack_164 = 0;
  __m68k_trap(0xa8db);
  uStack_168 = 0x1000068;
  uStack_16a = 0xec;
  uStack_16c = 0x2a;
  uStack_16e = 0x14a;
  uStack_170 = 0x54;
  __m68k_trap(0xa8a7);
  uStack_174 = 0x1000070;
  uStack_176 = 0x154;
  uStack_178 = 0x15;
  uStack_17a = 0x172;
  uStack_17c = 0x4a;
  __m68k_trap(0xa8a7);
  uStack_180 = 0x1000078;
  uStack_182 = 0x175;
  uStack_184 = 0x11;
  uStack_186 = 0x1b3;
  uStack_188 = 0x4f;
  __m68k_trap(0xa8a7);
  uStack_18c = 0x1000080;
  uStack_18e = 0x1b9;
  uStack_190 = 0x11;
  uStack_192 = 0x1e3;
  uStack_194 = 0x2a;
  __m68k_trap(0xa8a7);
  uStack_198 = 0x1000088;
  uStack_19a = 0x1ba;
  uStack_19c = 0x2f;
  uStack_19e = 0x1e3;
  puVar1 = &uStack_1a0;
  uStack_1a0 = 0x51;
  __m68k_trap(0xa8a7);
  __m68k_trap(0xa8d8);
  a5_globals_model.hit_region_handles[0] = 0;
  __m68k_trap(0xa8da);
  for (iStack_30 = 0; iStack_30 < 0xc; iStack_30 = iStack_30 + 1) {
    *(undefined4 *)((int)puVar1 + -4) = 0x10a4a;
    copy_rect(a5_globals_model.chart_picture_rects + iStack_30,&RStack_1c);
    *(Rect **)((int)puVar1 + -4) = &RStack_1c;
    *(short *)((int)puVar1 + -6) =
         (short)(a5_globals_model.chart_picture_rects[iStack_30].left -
                a5_globals_model.chart_picture_rects[iStack_30].right) / 6;
    *(short *)((int)puVar1 + -8) =
         (short)(a5_globals_model.chart_picture_rects[iStack_30].top -
                a5_globals_model.chart_picture_rects[iStack_30].bottom) / 6;
    __m68k_trap(0xa8a9);
    piVar2 = (int *)((int)puVar1 + -0xc);
    puVar1 = (undefined2 *)((int)puVar1 + -0xc);
    *piVar2 = (int)&RStack_1c;
    __m68k_trap(0xa8b7);
  }
  puVar3 = (undefined1 *)((int)puVar1 + -4);
  *(long *)((int)puVar1 + -4) = a5_globals_model.hit_region_handles[0];
  __m68k_trap(0xa8db);
  *(undefined4 *)((int)puVar1 + -8) = 0;
  __m68k_trap(0xa8d8);
  a5_globals_model.hit_region_handles[1] = *(long *)((int)puVar1 + -8);
  __m68k_trap(0xa8da);
  for (iStack_30 = 0; iStack_30 < 0xc; iStack_30 = iStack_30 + 1) {
    *(undefined4 *)(puVar3 + -4) = 0x10af4;
    copy_rect(a5_globals_model.chart_picture_rects + iStack_30,&RStack_1c);
    *(Rect **)(puVar3 + -4) = &RStack_1c;
    *(short *)(puVar3 + -6) =
         (short)(a5_globals_model.chart_picture_rects[iStack_30].left -
                a5_globals_model.chart_picture_rects[iStack_30].right) / 3;
    *(short *)(puVar3 + -8) =
         (short)(a5_globals_model.chart_picture_rects[iStack_30].top -
                a5_globals_model.chart_picture_rects[iStack_30].bottom) / 3;
    __m68k_trap(0xa8a9);
    piVar4 = (int *)(puVar3 + -0xc);
    puVar3 = puVar3 + -0xc;
    *piVar4 = (int)&RStack_1c;
    __m68k_trap(0xa8b7);
  }
  puVar5 = puVar3 + -4;
  *(long *)(puVar3 + -4) = a5_globals_model.hit_region_handles[1];
  __m68k_trap(0xa8db);
  *(undefined4 *)(puVar3 + -8) = 0;
  __m68k_trap(0xa8d8);
  a5_globals_model.hit_region_handles[2] = *(long *)(puVar3 + -8);
  __m68k_trap(0xa8da);
  for (iStack_30 = 0; iStack_30 < 0xc; iStack_30 = iStack_30 + 1) {
    *(undefined4 *)(puVar5 + -4) = 0x10b9e;
    copy_rect(a5_globals_model.chart_picture_rects + iStack_30,&RStack_1c);
    *(Rect **)(puVar5 + -4) = &RStack_1c;
    *(undefined2 *)(puVar5 + -6) = 2;
    *(undefined2 *)(puVar5 + -8) = 2;
    __m68k_trap(0xa8a9);
    piVar6 = (int *)(puVar5 + -0xc);
    puVar5 = puVar5 + -0xc;
    *piVar6 = (int)&RStack_1c;
    __m68k_trap(0xa8b7);
  }
  *(long *)(puVar5 + -4) = a5_globals_model.hit_region_handles[2];
  __m68k_trap(0xa8db);
  *(undefined4 *)(puVar5 + -8) = uStack_20;
  __m68k_trap(0xa8d9);
  *(undefined4 *)(puVar5 + -0xc) = uStack_24;
  __m68k_trap(0xa8d9);
  *(undefined4 *)(puVar5 + -0x10) = uStack_28;
  __m68k_trap(0xa8d9);
  *(undefined4 *)(puVar5 + -0x14) = uStack_2c;
  __m68k_trap(0xa8d9);
  return;
}



/* ---- CODE3.bin:00010bda validate_game_windows ---- */

// WARNING: Unknown calling convention

void validate_game_windows(void)

{
                    // A5 global: panel_port
  __m68k_trap(0xa922);
  __m68k_trap(0xa923);
  __m68k_trap(0xa922);
  __m68k_trap(0xa923);
  __m68k_trap(0xa922);
  __m68k_trap(0xa923);
  __m68k_trap(0xa922);
  __m68k_trap(0xa923);
  __m68k_trap(0xa922);
  __m68k_trap(0xa923);
  __m68k_trap(0xa922);
  __m68k_trap(0xa923);
  __m68k_trap(0xa922);
  __m68k_trap(0xa923);
  __m68k_trap(0xa922);
  __m68k_trap(0xa923);
  return;
}


