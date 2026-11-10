/* CODE segment address 00010000 */

int mac_CODE14_0000(void)

{
  int iVar1;
  int unaff_A5;
  int *piVar2;
  int *piVar3;
  int *piVar4;
  int *piVar5;
  undefined1 *puVar6;
  undefined1 *puVar7;
  undefined2 *puVar8;
  undefined1 *puVar9;
  undefined2 *puVar10;
  undefined1 *puVar11;
  int iStack_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined1 auStack_18 [16];
  
  piVar3 = &local_1c;
  if (*(char *)(unaff_A5 + -0x1490) == -1) {
    *(undefined1 *)(unaff_A5 + -0x1490) = 0;
    *(undefined1 *)(unaff_A5 + -0x148f) = 0xff;
    local_20 = *(undefined4 *)(unaff_A5 + -0x1482);
    local_24 = *(undefined4 *)(unaff_A5 + -0x148a);
    local_28 = *(undefined4 *)(unaff_A5 + -0x1486);
    iStack_2c = 0x1003c;
    (*(code *)(unaff_A5 + 0x3f2))();
    iStack_2c = 0x10048;
    (*(code *)(unaff_A5 + 0x3f2))();
    iStack_2c = 0x10054;
    (*(code *)(unaff_A5 + 0x3f2))();
    iStack_2c = unaff_A5 + 0x3f2;
    piVar3 = &iStack_2c;
  }
  if (*(char *)(unaff_A5 + -0x148f) == '\0') {
    *(undefined1 *)(unaff_A5 + -0x1490) = 0;
    *(undefined1 *)(unaff_A5 + -0x148f) = 0xff;
    *(undefined4 *)((int)piVar3 + -4) = *(undefined4 *)(unaff_A5 + -0x1482);
    *(undefined4 *)((int)piVar3 + -8) = 0x1007e;
    (*(code *)(unaff_A5 + 0x3f2))();
    piVar2 = (int *)((int)piVar3 + -8);
    piVar3 = (int *)((int)piVar3 + -8);
    *piVar2 = unaff_A5 + 0x3f2;
  }
  *(undefined4 *)((int)piVar3 + -4) = 0x10094;
  iVar1 = (*(code *)(unaff_A5 + 0xca))();
  *(undefined4 *)((int)piVar3 + -4) = *(undefined4 *)(unaff_A5 + -0x1482);
  *(undefined1 **)((int)piVar3 + -8) = auStack_18;
  *(undefined2 *)((int)piVar3 + -10) = 1;
  *(undefined2 *)((int)piVar3 + -0xc) = 1;
  *(undefined2 *)((int)piVar3 + -0xe) = 0x1fe;
  *(undefined2 *)((int)piVar3 + -0x10) = 0x6d;
  *(undefined4 *)((int)piVar3 + -0x14) = 0;
  *(undefined2 *)((int)piVar3 + -0x16) = 0x458;
  *(undefined4 *)((int)piVar3 + -0x16) = *(undefined4 *)((int)piVar3 + -0x16);
  *(undefined1 **)((int)piVar3 + -0x1a) = auStack_18;
  puVar6 = (undefined1 *)((int)piVar3 + -0x1e);
  *(undefined4 *)((int)piVar3 + -0x1e) = *(undefined4 *)(unaff_A5 + -0x147e);
  if (*(char *)(unaff_A5 + -0x141d) == '\0') {
    *(undefined4 *)((int)piVar3 + -0x22) = 0x100e0;
    iVar1 = (*(code *)(unaff_A5 + 0xca))();
    *(undefined1 **)((int)piVar3 + -0x22) = auStack_18;
    *(undefined2 *)((int)piVar3 + -0x24) = 0x54;
    *(undefined2 *)((int)piVar3 + -0x26) = 0x10;
    *(undefined2 *)((int)piVar3 + -0x28) = 0x94;
    *(undefined2 *)((int)piVar3 + -0x2a) = 0x50;
    *(undefined4 *)((int)piVar3 + -0x2e) = 0;
    *(undefined2 *)((int)piVar3 + -0x30) = 0x457;
    *(undefined4 *)((int)piVar3 + -0x30) = *(undefined4 *)((int)piVar3 + -0x30);
    puVar6 = (undefined1 *)((int)piVar3 + -0x34);
    *(undefined1 **)((int)piVar3 + -0x34) = auStack_18;
  }
  if (*(char *)(unaff_A5 + -0x141b) == '\0') {
    *(undefined4 *)(puVar6 + -4) = 0x10120;
    iVar1 = (*(code *)(unaff_A5 + 0xca))();
    *(undefined1 **)(puVar6 + -4) = auStack_18;
    *(undefined2 *)(puVar6 + -6) = 0x9d;
    *(undefined2 *)(puVar6 + -8) = 0x10;
    *(undefined2 *)(puVar6 + -10) = 0xdd;
    *(undefined2 *)(puVar6 + -0xc) = 0x50;
    *(undefined4 *)(puVar6 + -0x10) = 0;
    *(undefined2 *)(puVar6 + -0x12) = 0x457;
    *(undefined4 *)(puVar6 + -0x12) = *(undefined4 *)(puVar6 + -0x12);
    piVar4 = (int *)(puVar6 + -0x16);
    puVar6 = puVar6 + -0x16;
    *piVar4 = (int)auStack_18;
  }
  if (*(char *)(unaff_A5 + -0x141c) == '\0') {
    *(undefined4 *)(puVar6 + -4) = 0x10160;
    iVar1 = (*(code *)(unaff_A5 + 0xca))();
    *(undefined1 **)(puVar6 + -4) = auStack_18;
    *(undefined2 *)(puVar6 + -6) = 0xb;
    *(undefined2 *)(puVar6 + -8) = 0x10;
    *(undefined2 *)(puVar6 + -10) = 0x4b;
    *(undefined2 *)(puVar6 + -0xc) = 0x50;
    *(undefined4 *)(puVar6 + -0x10) = 0;
    *(undefined2 *)(puVar6 + -0x12) = 0x457;
    *(undefined4 *)(puVar6 + -0x12) = *(undefined4 *)(puVar6 + -0x12);
    piVar5 = (int *)(puVar6 + -0x16);
    puVar6 = puVar6 + -0x16;
    *piVar5 = (int)auStack_18;
  }
  *(undefined2 *)(puVar6 + -2) = 8;
  puVar7 = puVar6 + -6;
  *(int *)(puVar6 + -6) = unaff_A5 + -0x14d8;
  for (local_1c = 0x62; -1 < local_1c; local_1c = local_1c + -1) {
    *(undefined4 *)(puVar7 + -4) = 0x101c4;
    iVar1 = (*(code *)(unaff_A5 + 0x1c2))();
    if (iVar1 == 0) {
      *(undefined4 *)(puVar7 + -4) = 0x101dc;
      (*(code *)(unaff_A5 + 0xca))();
      *(undefined4 *)(puVar7 + -4) = 0x101e6;
      (*(code *)(unaff_A5 + 0x1da))();
      *(undefined4 *)(puVar7 + -4) = 0x101f6;
      (*(code *)(unaff_A5 + 0xca))();
    }
    *(undefined2 *)(puVar7 + -2) = 0;
    *(undefined2 *)(puVar7 + -4) = local_1c._2_2_;
    *(undefined2 *)(puVar7 + -6) = 0x1ff;
    puVar8 = (undefined2 *)(puVar7 + -8);
    puVar7 = puVar7 + -8;
    *puVar8 = local_1c._2_2_;
    iVar1 = local_1c;
  }
  *(undefined2 *)(puVar7 + -2) = 10;
  *(int *)(puVar7 + -6) = unaff_A5 + -0x14e0;
  *(undefined4 *)(puVar7 + -10) = *(undefined4 *)(unaff_A5 + -0x1482);
  *(undefined2 *)(puVar7 + -0xc) = 8;
  *(int *)(puVar7 + -0x10) = unaff_A5 + -0x14d8;
  puVar9 = puVar7 + -0x14;
  *(int *)(puVar7 + -0x14) = unaff_A5 + -0x15e0;
  for (local_1c = 0x6f; -1 < local_1c; local_1c = local_1c + -1) {
    *(undefined4 *)(puVar9 + -4) = 0x10260;
    iVar1 = (*(code *)(unaff_A5 + 0x1c2))();
    if (iVar1 == 0) {
      *(undefined4 *)(puVar9 + -4) = 0x10278;
      (*(code *)(unaff_A5 + 0xca))();
      *(undefined4 *)(puVar9 + -4) = 0x10282;
      (*(code *)(unaff_A5 + 0x1da))();
      *(undefined4 *)(puVar9 + -4) = 0x10292;
      (*(code *)(unaff_A5 + 0xca))();
    }
    *(undefined2 *)(puVar9 + -2) = 0;
    *(undefined2 *)(puVar9 + -4) = local_1c._2_2_;
    *(undefined2 *)(puVar9 + -6) = 0x1ff;
    puVar10 = (undefined2 *)(puVar9 + -8);
    puVar9 = puVar9 + -8;
    *puVar10 = local_1c._2_2_;
    iVar1 = local_1c;
  }
  *(undefined2 *)(puVar9 + -2) = 10;
  *(int *)(puVar9 + -6) = unaff_A5 + -0x14e0;
  *(undefined4 *)(puVar9 + -10) = *(undefined4 *)(unaff_A5 + -0x148e);
  *(undefined2 *)(puVar9 + -0xc) = 8;
  *(int *)(puVar9 + -0x10) = unaff_A5 + -0x14d8;
  *(undefined4 *)(puVar9 + -0x14) = *(undefined4 *)(unaff_A5 + -0x148a);
  *(undefined2 *)(puVar9 + -0x16) = 8;
  *(int *)(puVar9 + -0x1a) = unaff_A5 + -0x14d8;
  *(undefined4 *)(puVar9 + -0x1e) = *(undefined4 *)(unaff_A5 + -0x1486);
  *(undefined2 *)(puVar9 + -0x20) = 8;
  *(int *)(puVar9 + -0x24) = unaff_A5 + -0x14d8;
  puVar11 = puVar9;
  for (local_1c = 0x6c; -1 < local_1c; local_1c = local_1c + -1) {
    *(undefined4 *)(puVar11 + -0x28) = *(undefined4 *)(unaff_A5 + -0x148e);
    *(undefined2 *)(puVar11 + -0x2a) = 0;
    *(undefined2 *)(puVar11 + -0x2c) = local_1c._2_2_;
    *(undefined2 *)(puVar11 + -0x2e) = 0xc3;
    *(undefined2 *)(puVar11 + -0x30) = local_1c._2_2_;
    *(undefined4 *)(puVar11 + -0x34) = *(undefined4 *)(unaff_A5 + -0x148a);
    *(undefined2 *)(puVar11 + -0x36) = 0;
    *(undefined2 *)(puVar11 + -0x38) = local_1c._2_2_;
    *(undefined2 *)(puVar11 + -0x3a) = 0x6c;
    *(undefined2 *)(puVar11 + -0x3c) = local_1c._2_2_;
    *(undefined4 *)(puVar11 + -0x40) = *(undefined4 *)(unaff_A5 + -0x1486);
    *(undefined2 *)(puVar11 + -0x42) = 0;
    *(undefined2 *)(puVar11 + -0x44) = local_1c._2_2_;
    *(undefined2 *)(puVar11 + -0x46) = 200;
    *(undefined2 *)(puVar11 + -0x48) = local_1c._2_2_;
    *(undefined4 *)(puVar11 + -0x4c) = 0x10362;
    iVar1 = (*(code *)(unaff_A5 + 0x1c2))();
    if (iVar1 == 0) {
      *(undefined4 *)(puVar11 + -0x4c) = 0x1037a;
      (*(code *)(unaff_A5 + 0xca))();
      *(undefined4 *)(puVar11 + -0x4c) = 0x10384;
      (*(code *)(unaff_A5 + 0x1da))();
      *(undefined4 *)(puVar11 + -0x4c) = 0x10394;
      (*(code *)(unaff_A5 + 0xca))();
    }
    iVar1 = local_1c;
    puVar11 = puVar11 + -0x24;
  }
  *(undefined4 *)(puVar11 + -0x28) = *(undefined4 *)(unaff_A5 + -0x148e);
  *(undefined2 *)(puVar11 + -0x2a) = 10;
  *(int *)(puVar11 + -0x2e) = unaff_A5 + -0x14e0;
  *(undefined4 *)(puVar11 + -0x32) = *(undefined4 *)(unaff_A5 + -0x148a);
  *(undefined2 *)(puVar11 + -0x34) = 10;
  *(int *)(puVar11 + -0x38) = unaff_A5 + -0x14e0;
  *(undefined4 *)(puVar11 + -0x3c) = *(undefined4 *)(unaff_A5 + -0x1486);
  *(undefined2 *)(puVar11 + -0x3e) = 10;
  *(int *)(puVar11 + -0x42) = unaff_A5 + -0x14e0;
  return iVar1;
}


/* CODE segment address 000103e6 */

void mac_CODE14_03e6(void)

{
  char cVar1;
  int in_D0;
  short sVar3;
  int iVar2;
  int in_D1;
  int extraout_D1;
  int extraout_D1_00;
  undefined4 extraout_D1_01;
  undefined2 extraout_D1w;
  undefined2 extraout_D1w_00;
  short extraout_D1w_01;
  int extraout_D1_02;
  short extraout_D1w_02;
  short extraout_D1w_03;
  short extraout_D1w_04;
  short extraout_D1w_05;
  short extraout_D1w_06;
  short extraout_D1w_07;
  int unaff_D2;
  char unaff_D3b;
  int unaff_A5;
  undefined1 *puVar4;
  undefined4 *puVar5;
  undefined2 *puVar6;
  undefined4 *puVar7;
  undefined1 *puVar8;
  undefined4 *puVar9;
  undefined1 *puVar10;
  undefined4 *puVar11;
  bool bVar12;
  undefined2 local_9a;
  undefined4 local_98;
  undefined2 local_94;
  undefined4 local_92;
  undefined2 local_8e;
  undefined4 local_8c;
  undefined2 local_88;
  undefined4 local_86;
  undefined1 auStack_82 [2];
  short local_80;
  short local_7e;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_68;
  int local_64;
  int local_60;
  int local_5c;
  int local_58;
  int local_54;
  int local_50;
  int local_4c;
  int local_48;
  int local_44;
  undefined4 local_40;
  int local_3c;
  int local_38;
  int local_34;
  int local_30;
  undefined4 local_2c;
  short local_24;
  short local_22;
  short local_20;
  short local_1e;
  int local_1c;
  int local_18;
  
  local_30 = 0;
  puVar6 = (undefined2 *)auStack_82;
  local_1c = in_D0;
  local_18 = in_D1;
  if (unaff_D3b == -1) {
    *(undefined1 *)(in_D0 + 0x1f) = 99;
    local_86 = 0x10416;
    (*(code *)(unaff_A5 + 0x122))();
    *(undefined1 *)(local_1c + 0x1f) = 0;
    puVar6 = (undefined2 *)auStack_82;
    if (*(char *)(local_1c + 0xe8) != '\x05') {
      *(short *)(*(int *)(local_1c + 0xea) * 2 + unaff_A5 + -0x1b6) = local_7e + local_80 * 0x100;
      for (local_2c = 1; local_2c <= (short)*(char *)(unaff_D2 + 0x5c2); local_2c = local_2c + 1) {
        local_86 = 0x10498;
        iVar2 = unaff_D2;
        (*(code *)(unaff_A5 + 0xe2))();
        if (*(char *)(extraout_D1 + iVar2 + 0x5e7) < '\x01') {
          local_30 = local_30 + 1;
        }
      }
      puVar6 = (undefined2 *)auStack_82;
      if ((short)*(char *)(unaff_D2 + 0x5c2) <= local_30) {
        local_86 = *(undefined4 *)(unaff_A5 + -0x15e4);
        local_88 = 1;
        local_8c = *(undefined4 *)(unaff_A5 + -0x15ec);
        local_8e = 1;
        local_92 = *(undefined4 *)(unaff_A5 + -0x15e8);
        local_94 = 1;
        local_98 = *(undefined4 *)(unaff_A5 + -0x15e8);
        puVar6 = &local_9a;
        local_9a = 0xf;
      }
    }
  }
  if (*(char *)(unaff_A5 + -0x1490) == '\0') {
    if ((*(char *)(unaff_D2 + 0x40e) == '\0') || (0x13ec < *(int *)(unaff_D2 + 0x3a4))) {
      bVar12 = false;
    }
    else {
      bVar12 = true;
    }
    if ((bVar12) && (*(char *)(unaff_A5 + -0x1420) == '\0')) {
      bVar12 = true;
    }
    else {
      bVar12 = false;
    }
    if ((bVar12) || (*(char *)(unaff_A5 + -0x148f) == '\0')) {
      bVar12 = true;
    }
    else {
      bVar12 = false;
    }
    if (bVar12) {
      *(undefined4 *)((int)puVar6 + -4) = 0x1056a;
      local_34 = (*(code *)(unaff_A5 + 0x112))();
      if (local_34 < 0xc4e) {
        *(undefined4 *)((int)puVar6 + -4) = 0x105a6;
        sVar3 = (*(code *)(unaff_A5 + 0x16a))();
        local_38 = (int)sVar3;
        *(undefined4 *)((int)puVar6 + -4) = 0x105be;
        (*(code *)(unaff_A5 + 0x1d2))();
        *(undefined4 *)((int)puVar6 + -4) = 0x105ec;
        local_3c = (*(code *)(unaff_A5 + 0x1c2))();
        if ((local_3c < 0x10f) || (0x167 < local_3c)) {
          bVar12 = false;
        }
        else {
          bVar12 = true;
        }
        bVar12 = !bVar12;
        if (bVar12) {
          if ((local_3c < 0) || (0x59 < local_3c)) {
            bVar12 = false;
          }
          else {
            bVar12 = true;
          }
          bVar12 = !bVar12;
        }
        if (!bVar12) {
          cVar1 = *(char *)(local_1c + 0xe8);
          *(undefined4 *)((int)puVar6 + -4) = 0x10674;
          (*(code *)(unaff_A5 + 0x1c2))();
          *(undefined4 *)((int)puVar6 + -4) = 0x10684;
          (*(code *)(unaff_A5 + 0x1d2))();
          local_68 = extraout_D1_00 + (short)cVar1 * 100 + 2000;
          *(undefined4 *)((int)puVar6 + -4) = 0x106a2;
          (*(code *)(unaff_A5 + 0x1c2))();
          *(undefined4 *)((int)puVar6 + -4) = 0x106ac;
          (*(code *)(unaff_A5 + 0xe2))();
          *(undefined4 *)((int)puVar6 + -4) = 0x106ba;
          (*(code *)(unaff_A5 + 0x1d2))();
          *(undefined4 *)((int)puVar6 + -4) = 0;
          *(undefined2 *)((int)puVar6 + -6) = local_68._2_2_;
          local_70 = *(undefined4 *)((int)puVar6 + -6);
          *(undefined4 *)((int)puVar6 + -6) = 0x106e2;
          local_40 = extraout_D1_01;
          (*(code *)(unaff_A5 + 0x72))();
          *(short **)((int)puVar6 + -6) = &local_24;
          *(undefined4 *)((int)puVar6 + -10) = 0x106fe;
          (*(code *)(unaff_A5 + 0xe2))();
          *(undefined4 *)((int)puVar6 + -10) = 0x1070c;
          (*(code *)(unaff_A5 + 0x1d2))();
          *(undefined2 *)((int)puVar6 + -8) = extraout_D1w;
          *(undefined4 *)((int)puVar6 + -0xc) = 0x10728;
          (*(code *)(unaff_A5 + 0xe2))();
          *(undefined4 *)((int)puVar6 + -0xc) = 0x10736;
          (*(code *)(unaff_A5 + 0x1d2))();
          *(undefined2 *)((int)puVar6 + -10) = extraout_D1w_00;
          *(short **)((int)puVar6 + -0xe) = &local_24;
          *(short *)((int)puVar6 + -0x10) =
               (short)local_40 - ((short)(local_22 + local_1e + -0xe) >> 1);
          sVar3 = (short)*(undefined4 *)(unaff_A5 + -0x142e) - local_20;
          *(undefined4 *)((int)puVar6 + -0x14) = 0x1077a;
          (*(code *)(unaff_A5 + 0xe2))();
          *(undefined4 *)((int)puVar6 + -0x14) = 0x1078c;
          (*(code *)(unaff_A5 + 0x1d2))();
          *(short *)((int)puVar6 + -0x12) = extraout_D1w_01 + 2 + sVar3;
          if (*(char *)(unaff_A5 + -0x148f) == '\0') {
            local_74 = *(undefined4 *)(unaff_A5 + -0x1476);
          }
          else {
            local_74 = *(undefined4 *)(unaff_A5 + -0x1482);
          }
          *(undefined4 *)((int)puVar6 + -0x16) = local_74;
          *(undefined2 *)((int)puVar6 + -0x18) = 8;
          puVar4 = (undefined1 *)((int)puVar6 + -0x1c);
          *(int *)((int)puVar6 + -0x1c) = unaff_A5 + -0x14d8;
          if (unaff_D3b == '\0') {
            *(short **)((int)puVar6 + -0x20) = &local_24;
            *(short *)((int)puVar6 + -0x22) = (short)(local_1e - local_22) >> 2;
            puVar4 = (undefined1 *)((int)puVar6 + -0x24);
            *(short *)((int)puVar6 + -0x24) = (short)(local_20 - local_24) >> 2;
          }
          local_4c = *(int *)(unaff_A5 + -0x142e) -
                     ((*(int *)(unaff_A5 + -0x142e) - (int)local_24) * 3 >> 2);
          local_64 = (int)((short)(local_22 + local_1e + -0xe) >> 1);
          local_50 = local_64 - (short)(local_1e - local_22) / 0xc;
          local_54 = (short)(local_1e - local_22) / 0xc + local_64;
          local_58 = local_54 - local_50;
          local_5c = *(int *)(unaff_A5 + -0x142e) - (int)local_24;
          *(undefined4 *)(puVar4 + -4) = 0x10876;
          (*(code *)(unaff_A5 + 0x1d2))();
          local_60 = extraout_D1_02 << 2;
          local_48 = 0;
          local_44 = 0;
          for (local_2c = *(int *)(unaff_A5 + -0x142e); local_4c <= local_2c;
              local_2c = local_2c + -1) {
            if (local_48 == local_60) {
              local_44 = local_44 + 1;
              local_48 = 0;
            }
            *(short *)(puVar4 + -2) = (short)local_44 + (short)local_50;
            *(undefined2 *)(puVar4 + -4) = local_2c._2_2_;
            *(short *)(puVar4 + -6) = (short)local_54 - (short)local_44;
            *(undefined2 *)(puVar4 + -8) = local_2c._2_2_;
            *(undefined4 *)(puVar4 + -0xc) = *(undefined4 *)(unaff_A5 + -0x148e);
            *(undefined4 *)(puVar4 + -0x10) = 0x108fa;
            (*(code *)(unaff_A5 + 0x3a))();
            puVar5 = (undefined4 *)(puVar4 + -0x10);
            puVar4 = puVar4 + -0x10;
            *puVar5 = local_74;
            local_48 = local_48 + 1;
          }
          if (*(char *)(unaff_A5 + -0x1428) == '\0') {
            *(int *)(puVar4 + -4) = unaff_A5 + -0x14e0;
          }
          else {
            *(int *)(puVar4 + -4) = unaff_A5 + -0x14d0;
          }
          puVar6 = (undefined2 *)(puVar4 + -4);
          local_48 = local_60;
          local_44 = local_44 + -1;
          for (local_2c = local_4c; local_2c < *(int *)(unaff_A5 + -0x142e); local_2c = local_2c + 1
              ) {
            if (local_48 == local_60) {
              local_44 = local_44 + -1;
              local_48 = 0;
            }
            *(short *)((int)puVar6 + -2) = (short)local_44 + (short)local_50;
            *(undefined2 *)((int)puVar6 + -4) = local_2c._2_2_;
            *(short *)((int)puVar6 + -6) = (short)local_54 - (short)local_44;
            *(undefined2 *)((int)puVar6 + -8) = local_2c._2_2_;
            *(undefined4 *)((int)puVar6 + -0xc) = *(undefined4 *)(unaff_A5 + -0x148e);
            *(undefined4 *)((int)puVar6 + -0x10) = 0x109a2;
            (*(code *)(unaff_A5 + 0x3a))();
            puVar7 = (undefined4 *)((int)puVar6 + -0x10);
            puVar6 = (undefined2 *)((int)puVar6 + -0x10);
            *puVar7 = local_74;
            local_48 = local_48 + 1;
          }
          if (unaff_D3b == -1) {
            *(undefined4 *)((int)puVar6 + -4) = 0x109c6;
            (*(code *)(unaff_A5 + 0xca))();
            puVar8 = (undefined1 *)((int)puVar6 + -2);
            *(undefined2 *)((int)puVar6 + -2) = 8;
            for (local_2c = 0; local_2c < 0x46; local_2c = local_2c + 1) {
              *(undefined2 *)(puVar8 + -2) = 0;
              *(undefined4 *)(puVar8 + -4) = 0x109fa;
              iVar2 = (*(code *)(unaff_A5 + 0x132))();
              if (iVar2 < 0x4098) {
                *(int *)(puVar8 + -4) = unaff_A5 + -0x14d0;
              }
              else {
                *(int *)(puVar8 + -4) = unaff_A5 + -0x14e0;
              }
              *(undefined2 *)(puVar8 + -6) = 0;
              *(undefined4 *)(puVar8 + -8) = 0x10a20;
              (*(code *)(unaff_A5 + 0x132))();
              *(undefined4 *)(puVar8 + -8) = 0x10a2e;
              (*(code *)(unaff_A5 + 0xe2))();
              *(undefined4 *)(puVar8 + -8) = 0x10a3c;
              (*(code *)(unaff_A5 + 0x1d2))();
              *(short *)(puVar8 + -6) = (short)local_50 + extraout_D1w_02;
              *(undefined2 *)(puVar8 + -8) = *(undefined2 *)(unaff_A5 + -0x142c);
              *(undefined2 *)(puVar8 + -10) = 0;
              *(undefined4 *)(puVar8 + -0xc) = 0x10a56;
              (*(code *)(unaff_A5 + 0x132))();
              *(undefined4 *)(puVar8 + -0xc) = 0x10a64;
              (*(code *)(unaff_A5 + 0xe2))();
              *(undefined4 *)(puVar8 + -0xc) = 0x10a72;
              (*(code *)(unaff_A5 + 0x1d2))();
              *(short *)(puVar8 + -10) = local_22 + extraout_D1w_03;
              *(undefined2 *)(puVar8 + -0xc) = 0;
              *(undefined4 *)(puVar8 + -0xe) = 0x10a8a;
              (*(code *)(unaff_A5 + 0x132))();
              *(undefined4 *)(puVar8 + -0xe) = 0x10a92;
              (*(code *)(unaff_A5 + 0xe2))();
              *(undefined4 *)(puVar8 + -0xe) = 0x10aa2;
              (*(code *)(unaff_A5 + 0x1d2))();
              *(short *)(puVar8 + -0xc) = (local_24 + extraout_D1w_04) - (short)(local_5c >> 2);
              *(undefined4 *)(puVar8 + -0x10) = *(undefined4 *)(unaff_A5 + -0x148e);
              *(undefined4 *)(puVar8 + -0x14) = 0x10ac6;
              (*(code *)(unaff_A5 + 0x3a))();
              puVar9 = (undefined4 *)(puVar8 + -0x14);
              puVar8 = puVar8 + -0x14;
              *puVar9 = local_74;
            }
            puVar10 = puVar8 + -2;
            *(undefined2 *)(puVar8 + -2) = 8;
            for (local_2c = 0; local_2c < 0x46; local_2c = local_2c + 1) {
              *(undefined2 *)(puVar10 + -2) = 0;
              *(undefined4 *)(puVar10 + -4) = 0x10b04;
              iVar2 = (*(code *)(unaff_A5 + 0x132))();
              if (iVar2 < 0x4098) {
                *(int *)(puVar10 + -4) = unaff_A5 + -0x14d0;
              }
              else {
                *(int *)(puVar10 + -4) = unaff_A5 + -0x14e0;
              }
              *(undefined2 *)(puVar10 + -6) = 0;
              *(undefined4 *)(puVar10 + -8) = 0x10b2a;
              (*(code *)(unaff_A5 + 0x132))();
              *(undefined4 *)(puVar10 + -8) = 0x10b38;
              (*(code *)(unaff_A5 + 0xe2))();
              *(undefined4 *)(puVar10 + -8) = 0x10b46;
              (*(code *)(unaff_A5 + 0x1d2))();
              *(short *)(puVar10 + -6) = (short)local_50 + extraout_D1w_05;
              *(undefined2 *)(puVar10 + -8) = *(undefined2 *)(unaff_A5 + -0x142c);
              *(undefined2 *)(puVar10 + -10) = 0;
              *(undefined4 *)(puVar10 + -0xc) = 0x10b60;
              (*(code *)(unaff_A5 + 0x132))();
              *(undefined4 *)(puVar10 + -0xc) = 0x10b6e;
              (*(code *)(unaff_A5 + 0xe2))();
              *(undefined4 *)(puVar10 + -0xc) = 0x10b7c;
              (*(code *)(unaff_A5 + 0x1d2))();
              *(short *)(puVar10 + -10) = local_22 + extraout_D1w_06;
              *(undefined2 *)(puVar10 + -0xc) = 0;
              *(undefined4 *)(puVar10 + -0xe) = 0x10b94;
              (*(code *)(unaff_A5 + 0x132))();
              *(undefined4 *)(puVar10 + -0xe) = 0x10b9c;
              (*(code *)(unaff_A5 + 0xe2))();
              *(undefined4 *)(puVar10 + -0xe) = 0x10bac;
              (*(code *)(unaff_A5 + 0x1d2))();
              *(short *)(puVar10 + -0xc) = (local_24 + extraout_D1w_07) - (short)(local_5c >> 2);
              *(undefined4 *)(puVar10 + -0x10) = *(undefined4 *)(unaff_A5 + -0x148e);
              *(undefined4 *)(puVar10 + -0x14) = 0x10bd0;
              (*(code *)(unaff_A5 + 0x3a))();
              puVar11 = (undefined4 *)(puVar10 + -0x14);
              puVar10 = puVar10 + -0x14;
              *puVar11 = local_74;
            }
            puVar6 = (undefined2 *)(puVar10 + -4);
            *(int *)(puVar10 + -4) = unaff_A5 + -0x14e0;
          }
        }
      }
    }
  }
  else {
    *(undefined4 *)((int)puVar6 + -4) = 0x10bf4;
    (*(code *)(unaff_A5 + 0xca))();
  }
  if (*(char *)(local_1c + 0xe8) == '\x05' && unaff_D3b == -1) {
    *(undefined4 *)((int)puVar6 + -4) = 0x10c14;
    (*(code *)(unaff_A5 + 0x17a))();
  }
  if ((*(char *)(local_1c + 0xe8) == '\x05') || (unaff_D3b != -1)) {
    bVar12 = false;
  }
  else {
    bVar12 = true;
  }
  if (bVar12) {
    bVar12 = *(char *)(local_18 + 0x102) == '\x01';
    if (bVar12) {
      bVar12 = *(char *)(unaff_A5 + -0x13fa) == '\0';
    }
    if (bVar12) {
      *(int *)(unaff_A5 + -0x1402) = *(int *)(unaff_A5 + -0x1402) + 1;
      if (((int)(short)*(char *)(local_18 + 0x100) == *(int *)(unaff_A5 + -0x1402)) ||
         ((int)(short)*(char *)(local_18 + 0x106) <= *(int *)(unaff_A5 + -0x1402))) {
        bVar12 = true;
      }
      else {
        bVar12 = false;
      }
      bVar12 = !bVar12;
      if (!bVar12) {
        if ((*(char *)(local_18 + 0x105) < '\x0f') ||
           (iVar2 = (short)*(char *)(local_18 + 0x105) * 0xe10,
           iVar2 - *(int *)(unaff_A5 + -0x1412) != 0 && *(int *)(unaff_A5 + -0x1412) <= iVar2)) {
          bVar12 = true;
        }
        else {
          bVar12 = false;
        }
        bVar12 = !bVar12;
      }
      if (!bVar12) {
        *(undefined4 *)((int)puVar6 + -4) = 0x10cbc;
        (*(code *)(unaff_A5 + 0x17a))();
        *(undefined1 *)(unaff_A5 + -0x13fa) = 0xff;
      }
    }
  }
  *(undefined4 *)((int)puVar6 + -4) = *(undefined4 *)(unaff_A5 + -0x148e);
  *(undefined2 *)((int)puVar6 + -6) = 8;
  *(int *)((int)puVar6 + -10) = unaff_A5 + -0x14e0;
  *(undefined4 *)((int)puVar6 + -0xe) = 0x10cec;
  (*(code *)(unaff_A5 + 0x52))();
  *(undefined2 *)((int)puVar6 + -0xc) = 10;
  *(undefined4 *)((int)puVar6 + -0x10) = *(undefined4 *)(unaff_A5 + -0x1482);
  *(undefined2 *)((int)puVar6 + -0x12) = 10;
  *(int *)((int)puVar6 + -0x16) = unaff_A5 + -0x14e0;
  if (unaff_D3b == -1) {
    if (*(char *)(unaff_A5 + -0x148f) != '\0') {
      *(undefined4 *)((int)puVar6 + -0x1a) = 0x10d1e;
      (*(code *)(unaff_A5 + 0x12a))();
    }
    bVar12 = *(char *)(unaff_A5 + -0x148f) == '\0';
    if (bVar12) {
      bVar12 = *(char *)(unaff_A5 + -0x1490) == '\0';
    }
    if (bVar12) {
      *(short **)((int)puVar6 + -0x1a) = &local_24;
      *(undefined2 *)((int)puVar6 + -0x1c) = 0;
      *(undefined2 *)((int)puVar6 + -0x1e) = 0;
      *(undefined2 *)((int)puVar6 + -0x20) = 0x1fe;
      *(undefined2 *)((int)puVar6 + -0x22) = 0x45;
      *(short **)((int)puVar6 + -0x26) = &local_24;
      *(int *)((int)puVar6 + -0x2a) = unaff_A5 + -0x14d0;
    }
  }
  else {
    *(undefined4 *)((int)puVar6 + -0x1a) = 0x10d54;
    (*(code *)(unaff_A5 + 0x122))();
  }
  return;
}


/* CODE segment address 00010f4c */

/* WARNING: Control flow encountered bad instruction data */

int mac_CODE14_0f4c(void)

{
  uint uVar1;
  ushort uVar2;
  uint uVar3;
  uint in_D0;
  ushort in_D1w;
  int unaff_D2;
  uint unaff_D4;
  uint unaff_D6;
  int *in_A0;
  int *in_A1;
  uint *unaff_A2;
  int unaff_A3;
  int *unaff_A4;
  ushort *unaff_A6;
  bool bVar4;
  bool bVar5;
  bool bVar6;
  
  uVar3 = unaff_D2 - *unaff_A4;
  if (uVar3 == 0 || unaff_D2 < *unaff_A4) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  uVar1 = *unaff_A2;
  bVar6 = unaff_D6 < uVar1;
  bVar5 = SBORROW4(unaff_D6,uVar1);
  bVar4 = unaff_D6 == uVar1;
  uVar1 = unaff_D6 - uVar1;
  do {
    if (!bVar4 && bVar5 == (int)uVar1 < 0) {
      *in_A1 = *in_A1 + 0x6e;
      return -0x6e - *in_A0;
    }
    if (!bVar6 && !bVar4) {
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
    uVar2 = *unaff_A6 | (ushort)in_D0;
    if (uVar2 != 0) {
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
    in_D0 = uVar3 ^ CONCAT22((short)(in_D0 >> 0x10),uVar2);
    bVar5 = false;
    bVar6 = false;
    unaff_D4 = in_D0 & unaff_D4;
    bVar4 = unaff_D4 == 0;
    unaff_A6 = unaff_A6 + 1;
    uVar1 = unaff_D4;
  } while (bVar4);
  *(ushort *)(unaff_A3 + -4) = in_D1w ^ *(ushort *)(unaff_A3 + -4);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


