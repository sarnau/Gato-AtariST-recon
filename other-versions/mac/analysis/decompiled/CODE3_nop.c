/* CODE segment address 00010000 */

void mac_CODE3_0000(void)

{
  undefined1 in_D0b;
  int iVar1;
  int unaff_A5;
  
  iVar1 = unaff_A5 + -0x15a0;
  (*(code *)(unaff_A5 + 0xf2))();
  *(int *)(unaff_A5 + -0x1472) = iVar1;
  iVar1 = unaff_A5 + -0x15a8;
  (*(code *)(unaff_A5 + 0xf2))();
  *(int *)(unaff_A5 + -0x1476) = iVar1;
  iVar1 = unaff_A5 + -0x15b0;
  (*(code *)(unaff_A5 + 0xf2))();
  *(int *)(unaff_A5 + -0x147a) = iVar1;
  iVar1 = unaff_A5 + -0x15b8;
  (*(code *)(unaff_A5 + 0xf2))();
  *(int *)(unaff_A5 + -0x147e) = iVar1;
  iVar1 = unaff_A5 + -0x15c0;
  (*(code *)(unaff_A5 + 0xf2))();
  *(int *)(unaff_A5 + -0x1482) = iVar1;
  iVar1 = unaff_A5 + -0x15c8;
  (*(code *)(unaff_A5 + 0xf2))();
  *(int *)(unaff_A5 + -0x1486) = iVar1;
  iVar1 = unaff_A5 + -0x15d0;
  (*(code *)(unaff_A5 + 0xf2))();
  *(int *)(unaff_A5 + -0x148a) = iVar1;
  iVar1 = unaff_A5 + -0x15d8;
  (*(code *)(unaff_A5 + 0xf2))();
  *(int *)(unaff_A5 + -0x148e) = iVar1;
  *(undefined1 *)(unaff_A5 + -600) = in_D0b;
  return;
}


/* CODE segment address 000100e6 */

void mac_CODE3_00e6(void)

{
  undefined1 in_D0b;
  int unaff_A5;
  int iVar1;
  
  (*(code *)(unaff_A5 + 0xa2))(unaff_A5 + -0x15e0,0,0,&DAT_00010c46);
  (*(code *)(unaff_A5 + 0x32))();
  for (iVar1 = 0; iVar1 < 8; iVar1 = iVar1 + 1) {
    *(undefined1 *)(iVar1 + unaff_A5 + -0x14e0) = 0xff;
  }
  for (iVar1 = 0; iVar1 < 7; iVar1 = iVar1 + 2) {
    *(undefined1 *)(iVar1 + unaff_A5 + -0x14d8) = 0x55;
    *(undefined1 *)(iVar1 + unaff_A5 + -0x14d7) = 0xaa;
    *(undefined1 *)(unaff_A5 + -600) = in_D0b;
    *(undefined1 *)(iVar1 + unaff_A5 + -0x14c8) = 0xaa;
    *(undefined1 *)(iVar1 + unaff_A5 + -0x14c7) = 0;
  }
  mac_CODE3_034e();
  mac_CODE3_01fc();
  (*(code *)(unaff_A5 + 0x1da))();
  mac_CODE3_038e();
  (*(code *)(unaff_A5 + 0x1da))();
  (*(code *)(unaff_A5 + 0xea))();
  mac_CODE3_03ce();
  return;
}


/* CODE segment address 000101fc */

void mac_CODE3_01fc(void)

{
  int unaff_A5;
  undefined1 *puVar1;
  undefined2 *puVar2;
  undefined1 *puVar3;
  short *psVar4;
  undefined2 local_36 [2];
  undefined1 local_32 [30];
  int local_14;
  int local_10;
  
  puVar1 = local_32;
  for (local_10 = 1; local_10 < 200; local_10 = local_10 + 1) {
    *(undefined2 *)(puVar1 + -2) = 1;
    puVar2 = (undefined2 *)(puVar1 + -4);
    puVar1 = puVar1 + -4;
    *puVar2 = 0;
    for (local_14 = 1; local_14 < 100; local_14 = local_14 + 1) {
    }
  }
  *(undefined2 *)(puVar1 + -2) = 2;
  puVar3 = puVar1 + -4;
  *(undefined2 *)(puVar1 + -4) = 2;
  for (local_10 = 1; local_10 < 0x1d; local_10 = local_10 + 1) {
    *(int *)(puVar3 + -4) = unaff_A5 + -0x14e0;
    *(undefined2 *)(puVar3 + -6) = 0x100;
    *(undefined2 *)(puVar3 + -8) = 0xd2;
    *(undefined2 *)(puVar3 + -10) = 500;
    *(short *)(puVar3 + -0xc) = 0xb6 - (short)local_10;
    *(int *)(puVar3 + -0x10) = unaff_A5 + -0x14d8;
    *(undefined2 *)(puVar3 + -0x12) = 0x100;
    *(undefined2 *)(puVar3 + -0x14) = 0xd2;
    *(undefined2 *)(puVar3 + -0x16) = 500;
    psVar4 = (short *)(puVar3 + -0x18);
    puVar3 = puVar3 + -0x18;
    *psVar4 = (short)local_10 + 0xb6;
    for (local_14 = 1; local_14 < 400; local_14 = local_14 + 1) {
    }
  }
  return;
}


/* CODE segment address 0001034e */

void mac_CODE3_034e(void)

{
  return;
}


/* CODE segment address 0001038e */

void mac_CODE3_038e(void)

{
  return;
}


/* CODE segment address 000103ce */

int mac_CODE3_03ce(void)

{
  int iVar1;
  int unaff_A5;
  undefined2 *puVar2;
  undefined4 *puVar3;
  undefined2 local_42;
  undefined2 local_40;
  undefined2 local_3e;
  undefined2 local_3c;
  undefined1 *puStack_3a;
  undefined1 *puStack_36;
  undefined2 local_32;
  undefined2 uStack_30;
  undefined2 uStack_2e;
  undefined2 local_2c;
  undefined2 local_2a;
  undefined2 local_28;
  undefined2 local_26;
  undefined1 *local_24;
  int local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined1 auStack_14 [12];
  
  local_1c = 0;
  local_24 = auStack_14;
  local_26 = 0x30;
  local_28 = 0x4f;
  local_2a = 0x1d0;
  local_2c = 0x10f;
  uStack_30 = 0;
  uStack_2e = 0;
  local_18 = 0x160000;
  local_32 = 0x16;
  puStack_36 = auStack_14;
  puStack_3a = auStack_14;
  local_3c = 0x30;
  local_3e = 0x4f;
  local_40 = 0x1d0;
  puVar2 = &local_42;
  local_42 = 0x156;
  iVar1 = (*(code *)(unaff_A5 + 0x1da))();
  for (local_20 = 0; local_20 < 0x108; local_20 = local_20 + 1) {
    *(undefined1 **)((int)puVar2 + -4) = auStack_14;
    *(undefined2 *)((int)puVar2 + -6) = 0;
    *(undefined2 *)((int)puVar2 + -8) = 1;
    puVar3 = (undefined4 *)((int)puVar2 + -0xc);
    puVar2 = (undefined2 *)((int)puVar2 + -0xc);
    *puVar3 = local_1c;
    iVar1 = local_20;
  }
  *(undefined4 *)((int)puVar2 + -4) = local_18;
  *(undefined4 *)((int)puVar2 + -8) = local_1c;
  return iVar1;
}


/* CODE segment address 00010474 */

void mac_CODE3_0474(void)

{
  mac_CODE3_0494(0);
  mac_CODE3_04f8();
  mac_CODE3_066c();
  return;
}


/* CODE segment address 00010494 */

/* WARNING: Type propagation algorithm not settling */

void mac_CODE3_0494(void)

{
  undefined4 uVar1;
  int unaff_A5;
  undefined4 *puVar2;
  undefined4 *puVar3;
  undefined1 local_18 [4];
  int aiStack_14 [3];
  
  puVar2 = aiStack_14 + 1;
  for (aiStack_14[1] = 0; aiStack_14[1] < 8; aiStack_14[1] = aiStack_14[1] + 1) {
    puVar2[0xffffffff] = 0;
    *(short *)((int)puVar2 + -6) = (short)aiStack_14[1] + 200;
    uVar1 = *(undefined4 *)((int)puVar2 + -6);
    *(undefined4 *)(aiStack_14[1] * 4 + unaff_A5 + -0x1600) = uVar1;
    *(undefined4 *)((int)puVar2 + -6) = uVar1;
    puVar3 = puVar2 + 0xfffffffe;
    puVar2 = puVar2 + 0xfffffffe;
    *(undefined2 *)puVar3 = 0;
  }
  puVar2[0xffffffff] = *(undefined4 *)(unaff_A5 + -0x1600);
  puVar2[0xfffffffe] = 0x44525652;
  return;
}


/* CODE segment address 000104f8 */

void mac_CODE3_04f8(void)

{
  int unaff_A5;
  
  *(undefined4 *)(unaff_A5 + -0x14c0) = 2;
  *(undefined4 *)(unaff_A5 + -0x14bc) = 4;
  *(undefined4 *)(unaff_A5 + -0x14b8) = 5;
  *(undefined4 *)(unaff_A5 + -0x14b4) = 6;
  *(undefined4 *)(unaff_A5 + -0x14b0) = 9;
  *(undefined4 *)(unaff_A5 + -0x14ac) = 10;
  *(undefined4 *)(unaff_A5 + -0x14a8) = 0xb;
  *(undefined4 *)(unaff_A5 + -0x14a4) = 0xd;
  *(undefined4 *)(unaff_A5 + -0x14a0) = 0xe;
  *(undefined4 *)(unaff_A5 + -0x149c) = 0x10;
  *(undefined4 *)(unaff_A5 + -0x1498) = 0x12;
  *(undefined4 *)(unaff_A5 + -0x1494) = 0x13;
  return;
}


/* CODE segment address 0001066c */

void mac_CODE3_066c(void)

{
  int unaff_A5;
  undefined2 *puVar1;
  int *piVar2;
  undefined1 *puVar3;
  int *piVar4;
  undefined1 *puVar5;
  int *piVar6;
  undefined2 local_1a0;
  undefined2 local_19e;
  undefined2 local_19c;
  undefined2 local_19a;
  int iStack_198;
  undefined2 local_194;
  undefined2 local_192;
  undefined2 local_190;
  undefined2 local_18e;
  int iStack_18c;
  undefined2 local_188;
  undefined2 local_186;
  undefined2 local_184;
  undefined2 local_182;
  int iStack_180;
  undefined2 local_17c;
  undefined2 local_17a;
  undefined2 local_178;
  undefined2 local_176;
  int iStack_174;
  undefined2 local_170;
  undefined2 local_16e;
  undefined2 local_16c;
  undefined2 local_16a;
  int iStack_168;
  undefined4 local_164;
  undefined2 local_160;
  undefined2 local_15e;
  undefined2 local_15c;
  undefined2 local_15a;
  undefined2 local_158;
  undefined2 local_156;
  undefined2 local_154;
  undefined2 local_152;
  undefined2 local_150;
  undefined2 local_14e;
  undefined2 local_14c;
  undefined2 local_14a;
  undefined2 local_148;
  undefined2 local_146;
  undefined4 local_144;
  undefined4 local_140;
  undefined2 local_13c;
  undefined2 local_13a;
  undefined2 local_138;
  undefined2 local_136;
  undefined2 local_134;
  undefined2 local_132;
  undefined2 local_130;
  undefined2 local_12e;
  undefined2 local_12c;
  undefined2 local_12a;
  undefined2 local_128;
  undefined2 local_126;
  undefined2 local_124;
  undefined2 local_122;
  undefined4 local_120;
  undefined4 local_11c;
  undefined2 local_118;
  undefined2 local_116;
  undefined2 local_114;
  undefined2 local_112;
  undefined2 local_110;
  undefined2 local_10e;
  undefined2 local_10c;
  undefined2 local_10a;
  undefined2 local_108;
  undefined2 local_106;
  undefined2 local_104;
  undefined2 local_102;
  undefined2 local_100;
  undefined2 local_fe;
  undefined4 local_fc;
  undefined4 local_f8;
  undefined2 local_f4;
  undefined2 local_f2;
  undefined2 local_f0;
  undefined2 local_ee;
  undefined2 local_ec;
  undefined2 local_ea;
  undefined2 local_e8;
  undefined2 local_e6;
  undefined2 local_e4;
  undefined2 local_e2;
  undefined2 local_e0;
  undefined2 local_de;
  undefined2 local_dc;
  undefined2 local_da;
  undefined4 local_d8;
  undefined4 local_d4;
  undefined2 local_d0;
  undefined2 local_ce;
  undefined2 local_cc;
  undefined2 local_ca;
  undefined2 local_c8;
  undefined2 local_c6;
  undefined4 local_c4;
  undefined4 local_c0;
  undefined2 local_bc;
  undefined2 local_ba;
  undefined2 local_b8;
  undefined2 local_b6;
  undefined2 local_b4;
  undefined2 local_b2;
  undefined4 local_b0;
  undefined4 local_ac;
  undefined2 local_a8;
  undefined2 local_a6;
  undefined2 local_a4;
  undefined2 local_a2;
  undefined2 local_a0;
  undefined2 local_9e;
  undefined4 local_9c;
  undefined4 local_98;
  undefined2 local_94;
  undefined2 local_92;
  undefined2 local_90;
  undefined2 local_8e;
  undefined2 local_8c;
  undefined2 local_8a;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined1 *puStack_74;
  undefined2 local_70;
  undefined2 local_6e;
  undefined2 local_6c;
  undefined2 local_6a;
  undefined1 *local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined1 *puStack_54;
  undefined2 local_50;
  undefined2 local_4e;
  undefined2 local_4c;
  undefined2 local_4a;
  undefined1 *local_48;
  undefined4 local_44;
  undefined1 *puStack_40;
  undefined2 local_3c;
  undefined2 local_3a;
  undefined2 local_38;
  undefined2 local_36;
  undefined1 *local_34;
  int local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined1 auStack_1c [8];
  undefined1 auStack_14 [12];
  
  local_20 = 0;
  local_34 = auStack_14;
  local_36 = 0x12;
  local_38 = 0;
  local_3a = 0x7e;
  local_3c = 0x6e;
  puStack_40 = auStack_14;
  local_44 = 0;
  local_24 = 0;
  local_48 = auStack_14;
  local_4a = 0x48;
  local_4c = 0;
  local_4e = 0x1b4;
  local_50 = 0x6e;
  puStack_54 = auStack_14;
  local_58 = 0;
  local_2c = 0;
  local_5c = 0;
  local_60 = 0;
  local_64 = 0;
  local_28 = 0;
  local_68 = auStack_14;
  local_6a = 0x17e;
  local_6c = 0;
  local_6e = 0x1ea;
  local_70 = 0x6e;
  puStack_74 = auStack_14;
  local_78 = 0;
  *(undefined4 *)(unaff_A5 + -0x1504) = 0;
  local_7c = 0;
  local_80 = 0;
  local_84 = *(undefined4 *)(unaff_A5 + -0x1504);
  *(undefined4 *)(unaff_A5 + -0x14e8) = 0;
  local_88 = 0x2a01b9;
  local_8a = 0x1c6;
  local_8c = 0x1f;
  local_8e = 0x1d2;
  local_90 = 0x2a;
  local_92 = 0x1b9;
  local_94 = 0x2a;
  local_98 = *(undefined4 *)(unaff_A5 + -0x14e8);
  *(undefined4 *)(unaff_A5 + -0x14f0) = 0;
  local_9c = 0x1101b9;
  local_9e = 0x1c6;
  local_a0 = 0x1e;
  local_a2 = 0x1d2;
  local_a4 = 0x11;
  local_a6 = 0x1b9;
  local_a8 = 0x11;
  local_ac = *(undefined4 *)(unaff_A5 + -0x14f0);
  *(undefined4 *)(unaff_A5 + -0x14e4) = 0;
  local_b0 = 0x2a01b9;
  local_b2 = 0x1c6;
  local_b4 = 0x1e;
  local_b6 = 0x1b9;
  local_b8 = 0x11;
  local_ba = 0x1b9;
  local_bc = 0x2a;
  local_c0 = *(undefined4 *)(unaff_A5 + -0x14e4);
  *(undefined4 *)(unaff_A5 + -0x14ec) = 0;
  local_c4 = 0x2a01d2;
  local_c6 = 0x1c7;
  local_c8 = 0x1e;
  local_ca = 0x1d2;
  local_cc = 0x11;
  local_ce = 0x1d2;
  local_d0 = 0x2a;
  local_d4 = *(undefined4 *)(unaff_A5 + -0x14ec);
  *(undefined4 *)(unaff_A5 + -0x14f8) = 0;
  local_d8 = 0x27019b;
  local_da = 0x19b;
  local_dc = 0x1d;
  local_de = 0x1a0;
  local_e0 = 0x1d;
  local_e2 = 0x194;
  local_e4 = 0x11;
  local_e6 = 0x188;
  local_e8 = 0x1d;
  local_ea = 0x18e;
  local_ec = 0x1d;
  local_ee = 0x18e;
  local_f0 = 0x27;
  local_f2 = 0x19b;
  local_f4 = 0x27;
  local_f8 = *(undefined4 *)(unaff_A5 + -0x14f8);
  *(undefined4 *)(unaff_A5 + -0x14f4) = 0;
  local_fc = 0x3a019b;
  local_fe = 0x19b;
  local_100 = 0x44;
  local_102 = 0x1a0;
  local_104 = 0x44;
  local_106 = 0x194;
  local_108 = 0x50;
  local_10a = 0x188;
  local_10c = 0x44;
  local_10e = 0x18e;
  local_110 = 0x44;
  local_112 = 0x18e;
  local_114 = 0x3a;
  local_116 = 0x19b;
  local_118 = 0x3a;
  local_11c = *(undefined4 *)(unaff_A5 + -0x14f4);
  *(undefined4 *)(unaff_A5 + -0x1500) = 0;
  local_120 = 0x2a018b;
  local_122 = 0x181;
  local_124 = 0x2a;
  local_126 = 0x181;
  local_128 = 0x24;
  local_12a = 0x174;
  local_12c = 0x30;
  local_12e = 0x181;
  local_130 = 0x3c;
  local_132 = 0x181;
  local_134 = 0x37;
  local_136 = 0x18b;
  local_138 = 0x37;
  local_13a = 0x18b;
  local_13c = 0x2a;
  local_140 = *(undefined4 *)(unaff_A5 + -0x1500);
  *(undefined4 *)(unaff_A5 + -0x14fc) = 0;
  local_144 = 0x2a019e;
  local_146 = 0x1a8;
  local_148 = 0x2a;
  local_14a = 0x1a8;
  local_14c = 0x25;
  local_14e = 0x1b4;
  local_150 = 0x30;
  local_152 = 0x1a8;
  local_154 = 0x3c;
  local_156 = 0x1a8;
  local_158 = 0x37;
  local_15a = 0x19e;
  local_15c = 0x37;
  local_15e = 0x19e;
  local_160 = 0x2a;
  local_164 = *(undefined4 *)(unaff_A5 + -0x14fc);
  iStack_168 = unaff_A5 + -0x1598;
  local_16a = 0xec;
  local_16c = 0x2a;
  local_16e = 0x14a;
  local_170 = 0x54;
  iStack_174 = unaff_A5 + -0x1590;
  local_176 = 0x154;
  local_178 = 0x15;
  local_17a = 0x172;
  local_17c = 0x4a;
  iStack_180 = unaff_A5 + -0x1588;
  local_182 = 0x175;
  local_184 = 0x11;
  local_186 = 0x1b3;
  local_188 = 0x4f;
  iStack_18c = unaff_A5 + -0x1580;
  local_18e = 0x1b9;
  local_190 = 0x11;
  local_192 = 0x1e3;
  local_194 = 0x2a;
  iStack_198 = unaff_A5 + -0x1578;
  local_19a = 0x1ba;
  local_19c = 0x2f;
  local_19e = 0x1e3;
  puVar1 = &local_1a0;
  local_1a0 = 0x51;
  *(undefined4 *)(unaff_A5 + -0x1510) = 0;
  for (local_30 = 0; local_30 < 0xc; local_30 = local_30 + 1) {
    *(undefined4 *)((int)puVar1 + -4) = 0x10a4a;
    (*(code *)(unaff_A5 + 0x72))();
    *(undefined1 **)((int)puVar1 + -4) = auStack_1c;
    *(short *)((int)puVar1 + -6) =
         (short)(*(short *)(local_30 * 8 + unaff_A5 + -0x156e) -
                *(short *)(local_30 * 8 + unaff_A5 + -0x156a)) / 6;
    *(short *)((int)puVar1 + -8) =
         (short)(*(short *)(local_30 * 8 + unaff_A5 + -0x1570) -
                *(short *)(local_30 * 8 + unaff_A5 + -0x156c)) / 6;
    piVar2 = (int *)((int)puVar1 + -0xc);
    puVar1 = (undefined2 *)((int)puVar1 + -0xc);
    *piVar2 = (int)auStack_1c;
  }
  puVar3 = (undefined1 *)((int)puVar1 + -4);
  *(undefined4 *)((int)puVar1 + -4) = *(undefined4 *)(unaff_A5 + -0x1510);
  *(undefined4 *)((int)puVar1 + -8) = 0;
  *(undefined4 *)(unaff_A5 + -0x150c) = *(undefined4 *)((int)puVar1 + -8);
  for (local_30 = 0; local_30 < 0xc; local_30 = local_30 + 1) {
    *(undefined4 *)(puVar3 + -4) = 0x10af4;
    (*(code *)(unaff_A5 + 0x72))();
    *(undefined1 **)(puVar3 + -4) = auStack_1c;
    *(short *)(puVar3 + -6) =
         (short)(*(short *)(local_30 * 8 + unaff_A5 + -0x156e) -
                *(short *)(local_30 * 8 + unaff_A5 + -0x156a)) / 3;
    *(short *)(puVar3 + -8) =
         (short)(*(short *)(local_30 * 8 + unaff_A5 + -0x1570) -
                *(short *)(local_30 * 8 + unaff_A5 + -0x156c)) / 3;
    piVar4 = (int *)(puVar3 + -0xc);
    puVar3 = puVar3 + -0xc;
    *piVar4 = (int)auStack_1c;
  }
  puVar5 = puVar3 + -4;
  *(undefined4 *)(puVar3 + -4) = *(undefined4 *)(unaff_A5 + -0x150c);
  *(undefined4 *)(puVar3 + -8) = 0;
  *(undefined4 *)(unaff_A5 + -0x1508) = *(undefined4 *)(puVar3 + -8);
  for (local_30 = 0; local_30 < 0xc; local_30 = local_30 + 1) {
    *(undefined4 *)(puVar5 + -4) = 0x10b9e;
    (*(code *)(unaff_A5 + 0x72))();
    *(undefined1 **)(puVar5 + -4) = auStack_1c;
    *(undefined2 *)(puVar5 + -6) = 2;
    *(undefined2 *)(puVar5 + -8) = 2;
    piVar6 = (int *)(puVar5 + -0xc);
    puVar5 = puVar5 + -0xc;
    *piVar6 = (int)auStack_1c;
  }
  *(undefined4 *)(puVar5 + -4) = *(undefined4 *)(unaff_A5 + -0x1508);
  *(undefined4 *)(puVar5 + -8) = local_20;
  *(undefined4 *)(puVar5 + -0xc) = local_24;
  *(undefined4 *)(puVar5 + -0x10) = local_28;
  *(undefined4 *)(puVar5 + -0x14) = local_2c;
  return;
}


/* CODE segment address 00010bda */

void mac_CODE3_0bda(void)

{
  return;
}


