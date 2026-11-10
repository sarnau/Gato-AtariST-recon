/* CODE segment address 00010000 */

void mac_CODE13_0000(void)

{
  bool bVar1;
  int in_D0;
  int in_D1;
  int unaff_A5;
  undefined4 *puVar2;
  int *piVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  int *piVar7;
  int aiStack_40 [11];
  int local_14;
  
  piVar7 = aiStack_40 + 10;
  aiStack_40[10] = in_D0;
  local_14 = in_D1;
  if (in_D0 == *(int *)(unaff_A5 + -0x148e)) {
    aiStack_40[9] = 0x10020;
    (*(code *)(unaff_A5 + 0x392))();
    aiStack_40[9] = unaff_A5 + 0x392;
    piVar7 = aiStack_40 + 9;
  }
  if (aiStack_40[10] == *(int *)(unaff_A5 + -0x148a)) {
    *(undefined1 *)(unaff_A5 + -0x1490) = 0xff;
    *(undefined1 *)(unaff_A5 + -0x148f) = 0;
    *(undefined4 *)((int)piVar7 + -4) = *(undefined4 *)(unaff_A5 + -0x147a);
    puVar2 = (undefined4 *)((int)piVar7 + -8);
    piVar7 = (int *)((int)piVar7 + -8);
    *puVar2 = *(undefined4 *)(unaff_A5 + -0x1472);
  }
  if (aiStack_40[10] == *(int *)(unaff_A5 + -0x1486)) {
    *(undefined4 *)((int)piVar7 + -4) = 0x1005c;
    (*(code *)(unaff_A5 + 0x39a))();
    piVar3 = (int *)((int)piVar7 + -4);
    piVar7 = (int *)((int)piVar7 + -4);
    *piVar3 = unaff_A5 + 0x39a;
  }
  if ((aiStack_40[10] == *(int *)(unaff_A5 + -0x1482)) && (*(int *)(local_14 + 0x3a4) < 0x5dc)) {
    bVar1 = true;
  }
  else {
    bVar1 = false;
  }
  if (bVar1) {
    *(undefined1 *)(unaff_A5 + -0x148f) = 0;
    *(undefined1 *)(unaff_A5 + -0x1490) = 0;
    puVar4 = (undefined4 *)((int)piVar7 + -4);
    piVar7 = (int *)((int)piVar7 + -4);
    *puVar4 = *(undefined4 *)(unaff_A5 + -0x1476);
  }
  if (aiStack_40[10] == *(int *)(unaff_A5 + -0x1476)) {
    puVar5 = (undefined4 *)((int)piVar7 + -4);
    piVar7 = (int *)((int)piVar7 + -4);
    *puVar5 = *(undefined4 *)(unaff_A5 + -0x1482);
    *(undefined1 *)(unaff_A5 + -0x148f) = 0xff;
  }
  if (aiStack_40[10] == *(int *)(unaff_A5 + -0x147a)) {
    *(undefined1 *)(unaff_A5 + -0x1490) = 0;
    *(undefined1 *)(unaff_A5 + -0x148f) = 0xff;
    *(undefined4 *)((int)piVar7 + -4) = *(undefined4 *)(unaff_A5 + -0x148a);
    *(undefined4 *)((int)piVar7 + -8) = *(undefined4 *)(unaff_A5 + -0x1486);
    puVar6 = (undefined4 *)((int)piVar7 + -0xc);
    piVar7 = (int *)((int)piVar7 + -0xc);
    *puVar6 = *(undefined4 *)(unaff_A5 + -0x1482);
  }
  if (aiStack_40[10] == *(int *)(unaff_A5 + -0x1472)) {
    *(undefined4 *)((int)piVar7 + -4) = 0x100fe;
    mac_CODE13_0702();
  }
  if (aiStack_40[10] == *(int *)(unaff_A5 + -0x147e)) {
    *(undefined4 *)((int)piVar7 + -4) = 0x1011e;
    mac_CODE13_0124();
  }
  return;
}


/* CODE segment address 00010124 */

void mac_CODE13_0124(void)

{
  undefined4 *in_D1;
  int unaff_A5;
  char *pcVar1;
  undefined1 *puVar2;
  int local_2a;
  undefined4 uStack_24;
  undefined1 local_20 [4];
  int local_1c;
  int local_18;
  
  puVar2 = local_20;
  local_1c = -1;
  for (local_18 = 0; local_18 < 5; local_18 = local_18 + 1) {
    puVar2[-2] = 0;
    *(undefined4 *)(puVar2 + -6) = *in_D1;
    pcVar1 = puVar2 + -10;
    *(int *)(puVar2 + -10) = local_18 * 8 + unaff_A5 + -0x1598;
    puVar2 = puVar2 + -8;
    if (*pcVar1 != '\0') {
      local_1c = local_18;
    }
  }
  if (local_1c == 0) {
    *(undefined4 *)(puVar2 + -4) = 0x101a6;
    mac_CODE13_0234();
  }
  else if (local_1c == 1) {
    *(undefined4 *)(puVar2 + -4) = 0x101be;
    mac_CODE13_0ace();
  }
  else if (local_1c == 2) {
    *(undefined4 *)(puVar2 + -4) = 0x101d6;
    mac_CODE13_0960();
  }
  else if (local_1c == 3) {
    *(undefined4 *)(puVar2 + -4) = 0x101e6;
    mac_CODE13_049c();
  }
  else if (local_1c == 4) {
    *(undefined4 *)(puVar2 + -4) = 0x101fe;
    mac_CODE13_05b4();
  }
  return;
}


/* CODE segment address 00010234 */

uint mac_CODE13_0234(void)

{
  int in_D0;
  byte bVar2;
  uint uVar1;
  undefined4 *in_D1;
  int extraout_D1;
  int extraout_D1_00;
  int iVar3;
  char *pcVar4;
  int unaff_A5;
  undefined2 *puVar5;
  undefined1 *puVar6;
  char *pcVar7;
  bool bVar8;
  undefined8 uVar9;
  undefined2 uStack_28;
  char local_26;
  undefined1 uStack_25;
  undefined2 uStack_24;
  undefined4 local_22;
  undefined1 local_1e;
  byte local_1c;
  byte local_1a;
  char *local_18;
  int local_14;
  undefined4 *local_10;
  
  local_18 = (char *)(in_D0 + 0xde);
  local_1e = 0;
  local_22 = *in_D1;
  iVar3 = in_D0 + 0x28a;
  local_26 = (char)((uint)iVar3 >> 0x18);
  uStack_25 = (undefined1)((uint)iVar3 >> 0x10);
  uStack_24 = (undefined2)iVar3;
  puVar5 = &uStack_24;
  if ((local_26 == '\0') || (*(char *)(unaff_A5 + -0x1419) != '\0')) {
    bVar8 = false;
  }
  else {
    bVar8 = true;
  }
  local_14 = in_D0;
  local_10 = in_D1;
  if (bVar8) {
    *local_18 = -(*local_18 == '\0');
    iVar3 = in_D0 + 0x28a;
    puVar5 = &uStack_28;
    uStack_28 = (undefined2)((uint)iVar3 >> 0x10);
    local_26 = (char)((uint)iVar3 >> 8);
    uStack_25 = (undefined1)iVar3;
    (*(code *)(unaff_A5 + 0xca))();
  }
  *(undefined1 *)((int)puVar5 + -2) = 0;
  *(undefined4 *)((int)puVar5 + -6) = *local_10;
  *(char **)((int)puVar5 + -10) = local_18 + 0x1b4;
  puVar6 = (undefined1 *)((int)puVar5 + -8);
  if ((*(char *)((int)puVar5 + -10) == '\0') || (*(char *)(unaff_A5 + -0x141a) != '\0')) {
    bVar2 = 0;
  }
  else {
    bVar2 = 1;
  }
  uVar1 = (uint)bVar2;
  if (bVar2 != 0) {
    local_18[1] = -(local_18[1] == '\0');
    puVar6 = (undefined1 *)((int)puVar5 + -0xc);
    *(char **)((int)puVar5 + -0xc) = local_18 + 0x1b4;
    *(undefined4 *)((int)puVar5 + -0x10) = 0x1030a;
    uVar1 = (*(code *)(unaff_A5 + 0xca))();
  }
  if (5999 < *(int *)(local_14 + 0x2b2)) {
    return uVar1;
  }
  local_1a = 0;
  for (local_1c = 1; (char)local_1c < '\v'; local_1c = local_1c + 1) {
    puVar6[-2] = 0;
    *(undefined4 *)(puVar6 + -6) = *local_10;
    *(undefined4 *)(puVar6 + -10) = 0x10364;
    pcVar4 = local_18;
    (*(code *)(unaff_A5 + 0xfa))();
    pcVar7 = puVar6 + -10;
    *(char **)(puVar6 + -10) = pcVar4 + extraout_D1 + 0x20;
    puVar6 = puVar6 + -8;
    if (*pcVar7 != '\0') {
      local_1a = local_1c;
    }
    uVar1 = (uint)local_1c;
  }
  if (local_1a == 0) {
    return uVar1;
  }
  *(undefined4 *)(puVar6 + -4) = 0x103a6;
  pcVar4 = local_18;
  (*(code *)(unaff_A5 + 0xfa))();
  if (*(int *)(pcVar4 + extraout_D1_00 + 0x14) < 1) {
    if ((local_18[1] == -1) && ('\x06' < (char)local_1a)) {
      bVar8 = true;
    }
    else {
      bVar8 = false;
    }
    bVar8 = !bVar8;
    if (bVar8) {
      if ((*local_18 == -1) && ((char)local_1a < '\a')) {
        bVar8 = true;
      }
      else {
        bVar8 = false;
      }
      bVar8 = !bVar8;
    }
    if (!bVar8) {
      uVar1 = 1;
      goto LAB_000103f4;
    }
  }
  uVar1 = 0;
LAB_000103f4:
  if ((char)uVar1 != '\0') {
    *(undefined4 *)(puVar6 + -4) = 0x10416;
    pcVar4 = local_18;
    uVar9 = (*(code *)(unaff_A5 + 0xfa))();
    uVar1 = (uint)((ulonglong)uVar9 >> 0x20);
    if (pcVar4[(int)uVar9 + 7] == '\0') {
      if (0 < *(int *)(local_18 + 2)) {
        *(undefined4 *)(puVar6 + -4) = 0x10486;
        (*(code *)(unaff_A5 + 0x172))();
        *(undefined4 *)(puVar6 + -4) = 0x10496;
        uVar1 = (*(code *)(unaff_A5 + 0xca))();
      }
    }
    else {
      *(undefined4 *)(puVar6 + -4) = 0x10458;
      (*(code *)(unaff_A5 + 0xfa))();
      *(undefined4 *)(puVar6 + -4) = 0x10466;
      uVar1 = (*(code *)(unaff_A5 + 0x142))();
    }
  }
  return uVar1;
}


/* CODE segment address 0001049c */

uint mac_CODE13_049c(void)

{
  int in_D0;
  byte bVar2;
  uint uVar1;
  undefined4 *in_D1;
  int unaff_A5;
  undefined2 *puVar3;
  undefined1 *puVar4;
  bool bVar5;
  char local_2e;
  undefined2 uStack_2c;
  undefined4 local_2a;
  undefined1 local_26;
  undefined1 auStack_24 [8];
  undefined4 local_1c;
  int local_18;
  undefined4 *local_10;
  
  local_18 = in_D0 + 0x406;
  local_26 = 0;
  local_2a = *in_D1;
  local_2e = (char)((uint)local_18 >> 0x18);
  uStack_2c = (undefined2)local_18;
  if ((local_2e == '\0') || (*(char *)(unaff_A5 + -0x1420) != '\0')) {
    bVar2 = 0;
  }
  else {
    bVar2 = 1;
  }
  if (bVar2 == 0) {
    uVar1 = (uint)bVar2;
    puVar3 = &uStack_2c;
    local_10 = in_D1;
    for (local_1c = 0; (int)local_1c < 4; local_1c = local_1c + 1) {
      *(undefined1 *)((int)puVar3 + -2) = 0;
      *(undefined4 *)((int)puVar3 + -6) = *local_10;
      *(undefined4 *)((int)puVar3 + -10) = *(undefined4 *)(local_1c * 4 + unaff_A5 + -0x14f0);
      bVar5 = *(char *)((int)puVar3 + -10) == '\0';
      if (!bVar5) {
        bVar5 = (int)(short)*(char *)(local_18 + 9) == local_1c;
      }
      puVar4 = (undefined1 *)((int)puVar3 + -8);
      if (!bVar5) {
        *(undefined1 *)(local_18 + 9) = (undefined1)local_1c;
        *(undefined4 *)((int)puVar3 + -0xc) = 0x1056a;
        (*(code *)(unaff_A5 + 0x11a))();
        if (*(char *)(unaff_A5 + -0x148f) != '\0') {
          *(undefined4 *)((int)puVar3 + -0xc) = 0x1057a;
          (*(code *)(unaff_A5 + 0x12a))();
        }
        bVar5 = *(char *)(unaff_A5 + -0x148f) == '\0';
        if (bVar5) {
          bVar5 = *(char *)(unaff_A5 + -0x1490) == '\0';
        }
        puVar4 = (undefined1 *)((int)puVar3 + -8);
        if (bVar5) {
          *(undefined4 *)((int)puVar3 + -0xc) = *(undefined4 *)(unaff_A5 + -0x1476);
          *(undefined1 **)((int)puVar3 + -0x10) = auStack_24;
          *(undefined2 *)((int)puVar3 + -0x12) = 0;
          *(undefined2 *)((int)puVar3 + -0x14) = 0;
          *(undefined2 *)((int)puVar3 + -0x16) = 0x1fe;
          *(undefined2 *)((int)puVar3 + -0x18) = 0x45;
          *(undefined1 **)((int)puVar3 + -0x1c) = auStack_24;
          puVar4 = (undefined1 *)((int)puVar3 + -0x20);
          *(int *)((int)puVar3 + -0x20) = unaff_A5 + -0x14d0;
        }
      }
      uVar1 = local_1c;
      puVar3 = (undefined2 *)puVar4;
    }
  }
  else {
    *(char *)(in_D0 + 0x40e) = -(*(char *)(in_D0 + 0x40e) == '\0');
    (*(code *)(unaff_A5 + 0x1e2))();
    uVar1 = (*(code *)(unaff_A5 + 0x12a))();
  }
  return uVar1;
}


/* CODE segment address 000105b4 */

void mac_CODE13_05b4(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int in_D0;
  short sVar4;
  short *in_D1;
  int unaff_A5;
  bool bVar5;
  
  sVar4 = (short)(*in_D1 + -0x2f) / 0xc;
  if (sVar4 == 2) {
    iVar2 = (short)*(char *)(unaff_A5 + -0x21c) * 1000 + 100;
    iVar1 = *(int *)(in_D0 + 0x2b2);
    iVar3 = iVar2 - iVar1;
    bVar5 = iVar2 == iVar1;
    if (iVar2 > iVar1) {
      iVar3 = *(int *)(in_D0 + 0x354);
      bVar5 = *(int *)(in_D0 + 0x354) == 0;
    }
    if ((bVar5 || (iVar2 <= iVar1 && SBORROW4(iVar2,iVar1)) != iVar3 < 0) ||
       (*(char *)(unaff_A5 + -0x1415) != '\0')) {
      bVar5 = false;
    }
    else {
      bVar5 = true;
    }
    if (bVar5) {
      *(undefined1 *)(in_D0 + 0x3b4) = 2;
      if ((*(int *)(in_D0 + 0x334) < 1000000) && (*(char *)(unaff_A5 + -0x1416) == '\0')) {
        bVar5 = true;
      }
      else {
        bVar5 = false;
      }
      if (bVar5) {
        *(undefined1 *)(in_D0 + 0x3b6) = 0xff;
        (*(code *)(unaff_A5 + 0x102))();
      }
    }
  }
  else if (sVar4 == 0) {
    if ((*(int *)(in_D0 + 0x334) < 1) || (*(char *)(unaff_A5 + -0x1416) != '\0')) {
      bVar5 = false;
    }
    else {
      bVar5 = true;
    }
    if (bVar5) {
      *(undefined1 *)(in_D0 + 0x3b4) = 0;
      *(undefined1 *)(in_D0 + 0x3b6) = 1;
      (*(code *)(unaff_A5 + 0x102))();
    }
  }
  else if (sVar4 == 1) {
    *(undefined1 *)(in_D0 + 0x3b4) = 1;
    *(undefined1 *)(in_D0 + 0x3b6) = 1;
    (*(code *)(unaff_A5 + 0x102))();
  }
  (*(code *)(unaff_A5 + 0xda))();
  return;
}


/* CODE segment address 00010702 */

void mac_CODE13_0702(void)

{
  char *in_D0;
  undefined4 *in_D1;
  int extraout_D1;
  int extraout_D1_00;
  int extraout_D1_01;
  int extraout_D1_02;
  int extraout_D1_03;
  int extraout_D1_04;
  int extraout_D1_05;
  int extraout_D1_06;
  char *pcVar1;
  int unaff_A5;
  char *pcVar2;
  undefined1 *puVar3;
  char local_32 [4];
  undefined1 local_2e [4];
  undefined1 local_2a [6];
  undefined4 local_24;
  int local_20;
  char *local_1c;
  int local_18;
  char *local_14;
  
  local_18 = 0;
  local_24 = *(undefined4 *)(unaff_A5 + -0x1472);
  puVar3 = local_2a + 2;
  for (local_20 = 1; local_20 < 6; local_20 = local_20 + 1) {
    puVar3[-2] = 0;
    *(undefined4 *)(puVar3 + -6) = *in_D1;
    pcVar2 = puVar3 + -10;
    *(char **)(puVar3 + -10) = in_D0 + local_20 * 8 + 2;
    puVar3 = puVar3 + -8;
    if (*pcVar2 != '\0') {
      local_18 = local_20;
    }
  }
  if (local_18 == 1) {
    if (*(int *)(in_D0 + 0xda) < 10) {
      *(int *)(in_D0 + 0xda) = *(int *)(in_D0 + 0xda) + 1;
      *(undefined4 *)(puVar3 + -4) = 0x107a2;
      (*(code *)(unaff_A5 + 0x9a))();
    }
  }
  else if (local_18 == 2) {
    if (1 < *(int *)(in_D0 + 0xda)) {
      *(int *)(in_D0 + 0xda) = *(int *)(in_D0 + 0xda) + -1;
      *(undefined4 *)(puVar3 + -4) = 0x107c6;
      (*(code *)(unaff_A5 + 0x9a))();
    }
  }
  else {
    local_14 = in_D0;
    if (local_18 == 3) {
      *(undefined4 *)(puVar3 + -4) = 0x107e0;
      (*(code *)(unaff_A5 + 0xe2))();
      if (*(int *)(in_D0 + extraout_D1 + 0xea) < 10) {
        *(undefined4 *)(puVar3 + -4) = 0x10804;
        (*(code *)(unaff_A5 + 0xe2))();
        *(int *)(local_14 + extraout_D1_00 + 0xea) = *(int *)(local_14 + extraout_D1_00 + 0xea) + 1;
        *(undefined4 *)(puVar3 + -4) = 0x10812;
        (*(code *)(unaff_A5 + 0x9a))();
      }
    }
    else if (local_18 == 4) {
      *(undefined4 *)(puVar3 + -4) = 0x1082c;
      (*(code *)(unaff_A5 + 0xe2))();
      if (1 < *(int *)(in_D0 + extraout_D1_01 + 0xea)) {
        *(undefined4 *)(puVar3 + -4) = 0x10850;
        (*(code *)(unaff_A5 + 0xe2))();
        *(int *)(local_14 + extraout_D1_02 + 0xea) = *(int *)(local_14 + extraout_D1_02 + 0xea) + -1
        ;
        *(undefined4 *)(puVar3 + -4) = 0x1085e;
        (*(code *)(unaff_A5 + 0x9a))();
      }
    }
    else if (local_18 == 5) {
      *(undefined4 *)(puVar3 + -4) = 0x10878;
      local_1c = in_D0;
      (*(code *)(unaff_A5 + 0xe2))();
      if (*(int *)(in_D0 + extraout_D1_03 + 0xf2) < 1) {
        *(undefined4 *)(puVar3 + -4) = 0x10898;
        pcVar1 = local_14;
        (*(code *)(unaff_A5 + 0xe2))();
        if (pcVar1[extraout_D1_04 + 0xe5] == -1) {
          *(undefined4 *)(puVar3 + -4) = 0x108ba;
          (*(code *)(unaff_A5 + 0xe2))();
          local_14[extraout_D1_05 + 0xe5] = '\0';
          *local_1c = *local_1c + '\x01';
        }
        else if ('\0' < *local_1c) {
          *(undefined4 *)(puVar3 + -4) = 0x108ea;
          (*(code *)(unaff_A5 + 0xe2))();
          local_14[extraout_D1_06 + 0xe5] = -1;
          *local_1c = *local_1c + -1;
        }
        *(undefined4 *)(puVar3 + -4) = 0x10910;
        (*(code *)(unaff_A5 + 0x6a))();
        *(undefined4 *)(puVar3 + -4) = 0x10918;
        (*(code *)(unaff_A5 + 0x9a))();
        *(undefined4 *)(puVar3 + -4) = 0x10920;
        (*(code *)(unaff_A5 + 0x8a))();
      }
    }
  }
  return;
}


/* CODE segment address 00010960 */

void mac_CODE13_0960(void)

{
  undefined4 uVar1;
  bool bVar2;
  int in_D0;
  undefined4 *in_D1;
  int unaff_A5;
  int *piVar3;
  undefined1 *puVar4;
  undefined1 auStack_40 [6];
  undefined4 local_3a;
  char local_36 [18];
  undefined2 uStack_24;
  undefined2 local_22;
  undefined2 uStack_20;
  char local_1e;
  undefined1 uStack_1d;
  undefined2 uStack_1c;
  undefined4 local_1a;
  undefined1 local_16;
  int local_14;
  undefined4 *local_10;
  
  piVar3 = &local_14;
  local_14 = in_D0;
  local_10 = in_D1;
  if (*(char *)(unaff_A5 + -0x1413) == '\0') {
    local_16 = 0;
    local_1a = *in_D1;
    uVar1 = *(undefined4 *)(unaff_A5 + -0x14f8);
    local_1e = (char)((uint)uVar1 >> 0x18);
    uStack_1d = (undefined1)((uint)uVar1 >> 0x10);
    uStack_1c = (undefined2)uVar1;
    if ((local_1e == '\0') || (*(int *)(in_D0 + 0x2b2) < 1)) {
      bVar2 = false;
    }
    else {
      bVar2 = true;
    }
    if (bVar2) {
      *(undefined1 *)(in_D0 + 800) = 0xff;
      uStack_20 = 1;
      local_1e = 9;
      uStack_1d = 0xba;
      (*(code *)(unaff_A5 + 0x1b2))();
    }
    local_1e = 0;
    local_22 = (undefined2)((uint)*local_10 >> 0x10);
    uStack_20 = (undefined2)*local_10;
    local_36[0x10] = (char)((uint)*(undefined4 *)(unaff_A5 + -0x14f4) >> 0x18);
    uStack_24 = (undefined2)*(undefined4 *)(unaff_A5 + -0x14f4);
    piVar3 = (int *)&uStack_24;
    if ((local_36[0x10] != '\0') &&
       (piVar3 = (int *)&uStack_24, *(char *)(unaff_A5 + -0x1422) == '\0')) {
      *(undefined1 *)(local_14 + 800) = 1;
      (*(code *)(unaff_A5 + 0x1b2))();
      piVar3 = (int *)&uStack_24;
      if (*(int *)(local_14 + 0x2b2) < 1000) {
        (*(code *)(unaff_A5 + 0xca))();
        piVar3 = (int *)&uStack_24;
      }
    }
  }
  puVar4 = (undefined1 *)piVar3;
  if (*(char *)(unaff_A5 + -0x1414) == '\0') {
    *(undefined1 *)((int)piVar3 + -2) = 0;
    *(undefined4 *)((int)piVar3 + -6) = *local_10;
    *(undefined4 *)((int)piVar3 + -10) = *(undefined4 *)(unaff_A5 + -0x1500);
    if (*(char *)((int)piVar3 + -10) != '\0') {
      *(undefined1 *)(local_14 + 0x321) = 0xff;
      *(undefined4 *)((int)piVar3 + -0xc) = 0x10a4a;
      (*(code *)(unaff_A5 + 0x1b2))();
    }
    *(undefined1 *)((int)piVar3 + -10) = 0;
    *(undefined4 *)((int)piVar3 + -0xe) = *local_10;
    *(undefined4 *)((int)piVar3 + -0x12) = *(undefined4 *)(unaff_A5 + -0x14fc);
    puVar4 = (undefined1 *)((int)piVar3 + -0x10);
    if (*(char *)((int)piVar3 + -0x12) != '\0') {
      *(undefined1 *)(local_14 + 0x321) = 1;
      *(undefined4 *)((int)piVar3 + -0x14) = 0x10a7a;
      (*(code *)(unaff_A5 + 0x1b2))();
      puVar4 = (undefined1 *)((int)piVar3 + -0x10);
    }
  }
  puVar4[-2] = 0;
  *(undefined4 *)(puVar4 + -6) = *local_10;
  *(int *)(puVar4 + -10) = local_14 + 0x322;
  if (puVar4[-10] != '\0') {
    if (*(char *)(unaff_A5 + -0x1414) == '\0') {
      *(undefined1 *)(local_14 + 0x321) = 0;
    }
    if (*(char *)(unaff_A5 + -0x1413) == '\0') {
      *(undefined1 *)(local_14 + 800) = 0;
    }
    *(undefined4 *)(puVar4 + -0xc) = 0x10ac8;
    (*(code *)(unaff_A5 + 0x1b2))();
  }
  return;
}


/* CODE segment address 00010ace */

void mac_CODE13_0ace(void)

{
  char *in_D0;
  short *in_D1;
  int unaff_A5;
  undefined1 auStack_20 [8];
  undefined4 local_18;
  char *local_14;
  
  *in_D0 = '\x04' - (char)((int)(short)(*in_D1 + -0x15) / 9);
  if (*in_D0 != in_D0[1]) {
    local_18 = (short)(char)('\x04' - in_D0[1]) * 9 + 0x16;
    local_14 = in_D0;
    (*(code *)(unaff_A5 + 0x4a))
              (auStack_20,0x5c,0,0,local_18._2_2_ + 7,0x171,local_18._2_2_,0x160,auStack_20);
    local_14[1] = *local_14;
  }
  return;
}


