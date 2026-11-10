/* CODE segment address 00010000 */

int mac_CODE10_0000(void)

{
  int iVar1;
  int unaff_A5;
  undefined2 *puVar2;
  undefined1 *puVar3;
  undefined2 *puVar4;
  undefined1 *puVar5;
  int *piVar6;
  undefined2 local_36 [4];
  undefined1 local_2e [2];
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined2 local_24;
  undefined2 local_22;
  undefined2 local_20;
  undefined2 local_1e;
  undefined1 *puStack_1c;
  undefined4 local_18;
  undefined1 auStack_14 [12];
  
  puStack_1c = auStack_14;
  local_1e = 0;
  local_20 = 0;
  local_22 = 0x137;
  local_24 = 0xdd;
  puStack_28 = auStack_14;
  uStack_2c = 0x10022;
  iVar1 = (*(code *)(unaff_A5 + 0xea))();
  puVar3 = local_2e;
  for (local_18 = 0x37; local_18 < 0xdc; local_18 = local_18 + 0x37) {
    *(undefined2 *)(puVar3 + -2) = 0;
    *(undefined2 *)(puVar3 + -4) = local_18._2_2_;
    *(undefined2 *)(puVar3 + -6) = 0x124;
    puVar2 = (undefined2 *)(puVar3 + -8);
    puVar3 = puVar3 + -8;
    *puVar2 = 0;
  }
  for (local_18 = 0x49; local_18 < 0x122; local_18 = local_18 + 0x37) {
    *(undefined2 *)(puVar3 + -2) = local_18._2_2_;
    *(undefined2 *)(puVar3 + -4) = 0;
    *(undefined2 *)(puVar3 + -6) = 0;
    puVar4 = (undefined2 *)(puVar3 + -8);
    puVar3 = puVar3 + -8;
    *puVar4 = 0xdc;
  }
  *(int *)(puVar3 + -4) = unaff_A5 + -0x14e0;
  *(undefined1 **)(puVar3 + -8) = auStack_14;
  *(undefined2 *)(puVar3 + -10) = 0xffff;
  *(undefined2 *)(puVar3 + -0xc) = 0xffff;
  *(undefined2 *)(puVar3 + -0xe) = 0x12;
  *(undefined2 *)(puVar3 + -0x10) = 0xdd;
  *(undefined1 **)(puVar3 + -0x14) = auStack_14;
  *(int *)(puVar3 + -0x18) = unaff_A5 + -0x14c8;
  *(undefined1 **)(puVar3 + -0x1c) = auStack_14;
  *(undefined1 **)(puVar3 + -0x20) = auStack_14;
  *(undefined2 *)(puVar3 + -0x22) = 0x125;
  *(undefined2 *)(puVar3 + -0x24) = 0xffff;
  *(undefined2 *)(puVar3 + -0x26) = 0x137;
  *(undefined2 *)(puVar3 + -0x28) = 0xdd;
  *(undefined1 **)(puVar3 + -0x2c) = auStack_14;
  *(int *)(puVar3 + -0x30) = unaff_A5 + -0x14c8;
  puVar5 = puVar3 + -0x34;
  *(undefined1 **)(puVar3 + -0x34) = auStack_14;
  for (local_18 = 0; local_18 < 0xc; local_18 = local_18 + 1) {
    *(undefined4 *)(puVar5 + -4) = 0;
    *(short *)(puVar5 + -6) = (short)*(undefined4 *)(local_18 * 4 + unaff_A5 + -0x14c0) + 400;
    *(undefined4 *)(puVar5 + -6) = *(undefined4 *)(puVar5 + -6);
    piVar6 = (int *)(puVar5 + -10);
    puVar5 = puVar5 + -10;
    *piVar6 = local_18 * 8 + unaff_A5 + -0x1570;
    iVar1 = local_18;
  }
  *(undefined2 *)(puVar5 + -2) = 10;
  *(undefined1 **)(puVar5 + -6) = auStack_14;
  *(undefined2 *)(puVar5 + -8) = 0x13;
  *(undefined2 *)(puVar5 + -10) = 0;
  *(undefined2 *)(puVar5 + -0xc) = 0x124;
  *(undefined2 *)(puVar5 + -0xe) = 0xdd;
  *(undefined1 **)(puVar5 + -0x12) = auStack_14;
  return iVar1;
}


/* CODE segment address 0001016a */

int mac_CODE10_016a(void)

{
  int in_D0;
  int iVar1;
  int unaff_A5;
  undefined2 *puVar2;
  undefined2 *puVar3;
  int *piVar4;
  undefined1 *puVar5;
  undefined2 local_38 [8];
  undefined1 local_28 [8];
  undefined4 uStack_20;
  undefined4 local_1c;
  undefined1 local_18 [8];
  int local_10;
  
  uStack_20 = 0x10178;
  local_10 = in_D0;
  iVar1 = (*(code *)(unaff_A5 + 0xea))();
  puVar5 = local_28;
  for (local_1c = 0x16; local_1c < 0x6e; local_1c = local_1c + 0x16) {
    *(undefined2 *)(puVar5 + -2) = 0;
    *(undefined2 *)(puVar5 + -4) = local_1c._2_2_;
    *(undefined2 *)(puVar5 + -6) = 3;
    *(undefined2 *)(puVar5 + -8) = 0;
    *(undefined2 *)(puVar5 + -10) = 0x6a;
    *(undefined2 *)(puVar5 + -0xc) = local_1c._2_2_;
    *(undefined2 *)(puVar5 + -0xe) = 3;
    puVar2 = (undefined2 *)(puVar5 + -0x10);
    puVar5 = puVar5 + -0x10;
    *puVar2 = 0;
  }
  for (local_1c = 0x16; local_1c < 0x6e; local_1c = local_1c + 0x16) {
    *(undefined2 *)(puVar5 + -2) = local_1c._2_2_;
    *(undefined2 *)(puVar5 + -4) = 0;
    *(undefined2 *)(puVar5 + -6) = 0;
    *(undefined2 *)(puVar5 + -8) = 3;
    *(undefined2 *)(puVar5 + -10) = local_1c._2_2_;
    *(undefined2 *)(puVar5 + -0xc) = 0x6a;
    *(undefined2 *)(puVar5 + -0xe) = 0;
    puVar3 = (undefined2 *)(puVar5 + -0x10);
    puVar5 = puVar5 + -0x10;
    *puVar3 = 3;
  }
  for (local_1c = 0; local_1c < 0xc; local_1c = local_1c + 1) {
    if (local_10 == *(int *)(local_1c * 4 + unaff_A5 + -0x14c0)) {
      *(undefined4 *)(puVar5 + -4) = 0;
      *(short *)(puVar5 + -6) = (short)local_10 + 400;
      *(undefined4 *)(puVar5 + -6) = *(undefined4 *)(puVar5 + -6);
      *(undefined1 **)(puVar5 + -10) = local_18;
      *(undefined1 **)(puVar5 + -0xe) = local_18;
      *(short *)(puVar5 + -0x10) =
           (short)(*(short *)(local_1c * 8 + unaff_A5 + -0x156e) -
                  *(short *)(local_1c * 8 + unaff_A5 + -0x156a)) / 6;
      *(short *)(puVar5 + -0x12) =
           (short)(*(short *)(local_1c * 8 + unaff_A5 + -0x1570) -
                  *(short *)(local_1c * 8 + unaff_A5 + -0x156c)) / 6;
      *(int *)(puVar5 + -0x16) = unaff_A5 + -0x14d8;
      *(undefined1 **)(puVar5 + -0x1a) = local_18;
      piVar4 = (int *)(puVar5 + -0x1e);
      puVar5 = puVar5 + -0x1e;
      *piVar4 = unaff_A5 + -0x14e0;
    }
    iVar1 = local_1c;
  }
  return iVar1;
}


/* CODE segment address 0001035e */

void mac_CODE10_035e(void)

{
  int unaff_A5;
  bool bVar1;
  undefined1 *puVar2;
  undefined1 local_14 [12];
  
  puVar2 = local_14;
  mac_CODE10_0414(puVar2);
  if (*(char *)(unaff_A5 + -0x148f) == -1) {
    mac_CODE10_0414(puVar2);
    mac_CODE10_0414();
    mac_CODE10_0414();
  }
  if (*(char *)(unaff_A5 + -0x1490) == -1) {
    mac_CODE10_0414(puVar2);
    mac_CODE10_0414();
  }
  bVar1 = *(char *)(unaff_A5 + -0x1490) == '\0';
  if (bVar1) {
    bVar1 = *(char *)(unaff_A5 + -0x148f) == '\0';
  }
  if (bVar1) {
    mac_CODE10_0414(puVar2);
    mac_CODE10_0414();
    mac_CODE10_0414();
  }
  mac_CODE10_0414(puVar2);
  return;
}


/* CODE segment address 00010414 */

void mac_CODE10_0414(void)

{
  int in_D0;
  int in_D1;
  int unaff_A5;
  undefined1 **ppuVar1;
  int *piVar2;
  int *piVar3;
  undefined1 *puVar4;
  undefined1 *puVar5;
  undefined1 *puStack_3a;
  undefined2 local_36;
  undefined2 uStack_34;
  undefined2 uStack_32;
  undefined2 local_30;
  undefined2 local_2e;
  undefined2 local_2c;
  undefined2 local_2a;
  undefined1 *puStack_28;
  undefined1 local_24 [4];
  int local_20;
  undefined1 auStack_1c [8];
  int local_14;
  int local_10;
  
  ppuVar1 = (undefined1 **)local_24;
  local_14 = in_D0;
  local_10 = in_D1;
  if (in_D0 == *(int *)(unaff_A5 + -0x148e)) {
    puStack_28 = auStack_1c;
    local_2a = 0;
    local_2c = 0;
    local_2e = 0xc4;
    local_30 = 0x6d;
    uStack_34 = 0;
    uStack_32 = 0;
    local_36 = 1;
    puStack_3a = auStack_1c;
    ppuVar1 = &puStack_3a;
    (*(code *)(unaff_A5 + 0x92))();
  }
  if (local_14 == *(int *)(unaff_A5 + -0x148a)) {
    local_20 = (int)(short)(*(short *)(local_10 + 0x482) / 5000 + 1) +
               (short)(3 - *(short *)(local_10 + 0x484) / 5000) * 5;
    *(undefined4 *)((int)ppuVar1 + -4) = 0x104a2;
    mac_CODE10_016a();
  }
  puVar5 = (undefined1 *)ppuVar1;
  if (local_14 == *(int *)(unaff_A5 + -0x1486)) {
    *(undefined1 **)((int)ppuVar1 + -4) = auStack_1c;
    *(undefined2 *)((int)ppuVar1 + -6) = 0;
    *(undefined2 *)((int)ppuVar1 + -8) = 0;
    *(undefined2 *)((int)ppuVar1 + -10) = 0xc9;
    *(undefined2 *)((int)ppuVar1 + -0xc) = 0x6d;
    *(undefined4 *)((int)ppuVar1 + -0x10) = 0;
    *(undefined2 *)((int)ppuVar1 + -0x12) = 3;
    *(undefined4 *)((int)ppuVar1 + -0x12) = *(undefined4 *)((int)ppuVar1 + -0x12);
    puVar5 = (undefined1 *)((int)ppuVar1 + -0x16);
    *(undefined1 **)((int)ppuVar1 + -0x16) = auStack_1c;
    for (local_20 = 0; local_20 < 0xe; local_20 = local_20 + 1) {
      *(undefined4 *)((int)ppuVar1 + -0x1a) = 0x10508;
      (*(code *)(unaff_A5 + 0xba))();
    }
  }
  puVar4 = puVar5;
  if (local_14 == *(int *)(unaff_A5 + -0x1482)) {
    *(undefined1 **)(puVar5 + -4) = auStack_1c;
    *(undefined2 *)(puVar5 + -6) = 0;
    *(undefined2 *)(puVar5 + -8) = 0;
    *(undefined2 *)(puVar5 + -10) = 0x1fc;
    *(undefined2 *)(puVar5 + -0xc) = 0x6e;
    *(undefined1 **)(puVar5 + -0x10) = auStack_1c;
    *(undefined1 **)(puVar5 + -0x14) = auStack_1c;
    *(undefined2 *)(puVar5 + -0x16) = 0;
    *(undefined2 *)(puVar5 + -0x18) = 0;
    *(undefined2 *)(puVar5 + -0x1a) = 0x47;
    *(undefined2 *)(puVar5 + -0x1c) = 0x6e;
    *(undefined4 *)(puVar5 + -0x20) = 0;
    *(undefined2 *)(puVar5 + -0x22) = 4;
    *(undefined4 *)(puVar5 + -0x22) = *(undefined4 *)(puVar5 + -0x22);
    *(undefined1 **)(puVar5 + -0x26) = auStack_1c;
    *(undefined1 **)(puVar5 + -0x2a) = auStack_1c;
    *(undefined2 *)(puVar5 + -0x2c) = 0x1b5;
    *(undefined2 *)(puVar5 + -0x2e) = 0;
    *(undefined2 *)(puVar5 + -0x30) = 0x1fc;
    *(undefined2 *)(puVar5 + -0x32) = 0x6e;
    *(undefined4 *)(puVar5 + -0x36) = 0;
    *(undefined2 *)(puVar5 + -0x38) = 5;
    *(undefined4 *)(puVar5 + -0x38) = *(undefined4 *)(puVar5 + -0x38);
    *(undefined1 **)(puVar5 + -0x3c) = auStack_1c;
    puVar4 = puVar5 + -0x40;
    *(undefined4 *)(puVar5 + -0x40) = *(undefined4 *)(unaff_A5 + -0x1504);
    *(undefined4 *)(puVar5 + -0x44) = 0x10588;
    (*(code *)(unaff_A5 + 0x12a))();
  }
  if (local_14 == *(int *)(unaff_A5 + -0x147e)) {
    *(undefined1 **)(puVar4 + -4) = auStack_1c;
    *(undefined2 *)(puVar4 + -6) = 0;
    *(undefined2 *)(puVar4 + -8) = 0;
    *(undefined2 *)(puVar4 + -10) = 0x154;
    *(undefined2 *)(puVar4 + -0xc) = 99;
    *(undefined4 *)(puVar4 + -0x10) = 0;
    *(undefined2 *)(puVar4 + -0x12) = 6;
    *(undefined4 *)(puVar4 + -0x12) = *(undefined4 *)(puVar4 + -0x12);
    *(undefined1 **)(puVar4 + -0x16) = auStack_1c;
    *(undefined1 **)(puVar4 + -0x1a) = auStack_1c;
    *(undefined2 *)(puVar4 + -0x1c) = 0x154;
    *(undefined2 *)(puVar4 + -0x1e) = 0;
    *(undefined2 *)(puVar4 + -0x20) = 0x1fc;
    *(undefined2 *)(puVar4 + -0x22) = 99;
    *(undefined4 *)(puVar4 + -0x26) = 0;
    *(undefined2 *)(puVar4 + -0x28) = 7;
    *(undefined4 *)(puVar4 + -0x28) = *(undefined4 *)(puVar4 + -0x28);
    *(undefined1 **)(puVar4 + -0x2c) = auStack_1c;
    *(undefined4 *)(puVar4 + -0x30) = 0x105ee;
    (*(code *)(unaff_A5 + 0xd2))();
    puVar5 = puVar4 + -0x2c;
    if (*(char *)(unaff_A5 + -0x141d) != '\0') {
      *(undefined1 **)(puVar4 + -0x30) = auStack_1c;
      *(undefined2 *)(puVar4 + -0x32) = 0x54;
      *(undefined2 *)(puVar4 + -0x34) = 0x10;
      *(undefined2 *)(puVar4 + -0x36) = 0x94;
      *(undefined2 *)(puVar4 + -0x38) = 0x50;
      *(undefined4 *)(puVar4 + -0x3c) = 0;
      *(undefined2 *)(puVar4 + -0x3e) = 0x457;
      *(undefined4 *)(puVar4 + -0x3e) = *(undefined4 *)(puVar4 + -0x3e);
      *(undefined1 **)(puVar4 + -0x42) = auStack_1c;
      puVar5 = puVar4 + -0x42;
    }
    puVar4 = puVar5;
    if (*(char *)(unaff_A5 + -0x141b) != '\0') {
      *(undefined1 **)(puVar4 + -4) = auStack_1c;
      *(undefined2 *)(puVar4 + -6) = 0x9d;
      *(undefined2 *)(puVar4 + -8) = 0x10;
      *(undefined2 *)(puVar4 + -10) = 0xdd;
      *(undefined2 *)(puVar4 + -0xc) = 0x50;
      *(undefined4 *)(puVar4 + -0x10) = 0;
      *(undefined2 *)(puVar4 + -0x12) = 0x457;
      *(undefined4 *)(puVar4 + -0x12) = *(undefined4 *)(puVar4 + -0x12);
      piVar2 = (int *)(puVar4 + -0x16);
      puVar4 = puVar4 + -0x16;
      *piVar2 = (int)auStack_1c;
    }
    if (*(char *)(unaff_A5 + -0x141c) != '\0') {
      *(undefined1 **)(puVar4 + -4) = auStack_1c;
      *(undefined2 *)(puVar4 + -6) = 0xb;
      *(undefined2 *)(puVar4 + -8) = 0x10;
      *(undefined2 *)(puVar4 + -10) = 0x4b;
      *(undefined2 *)(puVar4 + -0xc) = 0x50;
      *(undefined4 *)(puVar4 + -0x10) = 0;
      *(undefined2 *)(puVar4 + -0x12) = 0x457;
      *(undefined4 *)(puVar4 + -0x12) = *(undefined4 *)(puVar4 + -0x12);
      piVar3 = (int *)(puVar4 + -0x16);
      puVar4 = puVar4 + -0x16;
      *piVar3 = (int)auStack_1c;
    }
  }
  if (local_14 == *(int *)(unaff_A5 + -0x147a)) {
    *(undefined4 *)(puVar4 + -4) = 0x1068e;
    mac_CODE10_0000();
  }
  puVar5 = puVar4;
  if (local_14 == *(int *)(unaff_A5 + -0x1472)) {
    *(undefined1 **)(puVar4 + -4) = auStack_1c;
    *(undefined2 *)(puVar4 + -6) = 0;
    *(undefined2 *)(puVar4 + -8) = 0;
    *(undefined2 *)(puVar4 + -10) = 0xc4;
    *(undefined2 *)(puVar4 + -0xc) = 0x6e;
    *(undefined4 *)(puVar4 + -0x10) = 0;
    *(undefined2 *)(puVar4 + -0x12) = 0x20;
    *(undefined4 *)(puVar4 + -0x12) = *(undefined4 *)(puVar4 + -0x12);
    puVar5 = puVar4 + -0x16;
    *(undefined1 **)(puVar4 + -0x16) = auStack_1c;
    *(undefined4 *)(puVar4 + -0x1a) = 0x106ce;
    (*(code *)(unaff_A5 + 0x9a))();
  }
  if (local_14 == *(int *)(unaff_A5 + -0x1476)) {
    *(undefined1 **)(puVar5 + -4) = auStack_1c;
    *(undefined2 *)(puVar5 + -6) = 0;
    *(undefined2 *)(puVar5 + -8) = 0;
    *(undefined2 *)(puVar5 + -10) = 0x1fe;
    *(undefined2 *)(puVar5 + -0xc) = 0x45;
    if (*(char *)(unaff_A5 + -0x1428) == '\0') {
      *(undefined1 **)(puVar5 + -0x10) = auStack_1c;
      *(int *)(puVar5 + -0x14) = unaff_A5 + -0x14e0;
    }
    else {
      *(undefined1 **)(puVar5 + -0x10) = auStack_1c;
      *(int *)(puVar5 + -0x14) = unaff_A5 + -0x14d0;
    }
    *(undefined1 **)(puVar5 + -0x18) = auStack_1c;
    *(undefined2 *)(puVar5 + -0x1a) = 0;
    *(undefined2 *)(puVar5 + -0x1c) = 0x45;
    *(undefined2 *)(puVar5 + -0x1e) = 0x1fe;
    *(undefined2 *)(puVar5 + -0x20) = 0x6e;
    *(undefined1 **)(puVar5 + -0x24) = auStack_1c;
    *(int *)(puVar5 + -0x28) = unaff_A5 + -0x14d8;
  }
  return;
}


