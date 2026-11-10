/* CODE segment address 00010000 */

int mac_CODE1_0000(void)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  short sVar4;
  ushort uVar5;
  byte bVar6;
  int iVar7;
  ushort *puVar8;
  ushort *puVar9;
  int unaff_A5;
  
  mac_CODE1_002e();
  iVar2 = unaff_A5 + -4;
  *(uint *)(unaff_A5 + -0x104) = CONCAT22((short)((uint)iVar2 >> 0x10),(short)iVar2 + -0xca);
  iVar2 = mac_CODE1_0112(iVar2);
  if (iVar2 == 0) {
    mac_CODE1_053e();
  }
  iRam0001002a = (uRam0001434f & 0xffffff) + 4;
  iVar2 = (uRam0001434f & 0xffffff) - 2;
  iVar7 = (int)(short)puRam44450000[2];
  iVar3 = iRam0001002a;
  puVar8 = (ushort *)((unaff_A5 - (short)puRam44450000[1]) - iVar7);
  if ((*puRam44450000 & 0xe) != 0) {
    if (iVar7 != 0) {
      return iVar7;
    }
    unaff_A5 = (int)(short)puRam44450000[1] + (int)(puRam44450000 + 3);
    iVar3 = 0;
    puVar8 = puRam44450000 + 3;
  }
  iVar3 = CONCAT22((short)((uint)iVar3 >> 0x10),puRam44450000[2] >> 1);
  while (uVar5 = (short)iVar3 - 1, iVar3 = CONCAT22((short)((uint)iVar3 >> 0x10),uVar5),
        -1 < (int)((uint)uVar5 << 0x10)) {
    *puVar8 = 0;
    puVar8 = puVar8 + 1;
  }
  puVar8 = puRam44450000 + 3;
  while (iVar2 = iVar2 + -8, -1 < iVar2) {
    puVar9 = puVar8 + 2;
    uVar1 = *(undefined4 *)puVar8;
    puVar8 = puVar8 + 4;
    iVar7 = *(int *)puVar9;
    sVar4 = (short)uVar1;
    uVar5 = (ushort)((uint)uVar1 >> 0x18);
    bVar6 = (byte)((uint)uVar1 >> 0x1a);
    if (bVar6 != 0) {
      bVar6 = bVar6 - 1;
      if (bVar6 == 0) {
        iVar7 = unaff_A5 + (short)iVar7;
      }
      else {
        iVar7 = iVar7 + iRam0001002a;
      }
    }
    iVar3 = CONCAT31((int3)(CONCAT22(sVar4,uVar5) >> 8),bVar6);
    uVar5 = uVar5 & 3;
    if (uVar5 == 0) {
      *(char *)(unaff_A5 + sVar4) = (char)iVar7;
    }
    else if (uVar5 == 1) {
      *(short *)(unaff_A5 + sVar4) = (short)iVar7;
    }
    else {
      *(int *)(unaff_A5 + sVar4) = iVar7;
    }
  }
  return iVar3;
}


/* CODE segment address 0001002e */

int mac_CODE1_002e(void)

{
  undefined4 uVar1;
  int iVar2;
  short sVar3;
  ushort uVar4;
  byte bVar5;
  int iVar6;
  int iVar7;
  ushort *puVar8;
  ushort *puVar9;
  int unaff_A5;
  
  iRam0001002a = (uRam0001434f & 0xffffff) + 4;
  iVar7 = (uRam0001434f & 0xffffff) - 2;
  iVar6 = (int)(short)puRam44450000[2];
  iVar2 = iRam0001002a;
  puVar8 = (ushort *)((unaff_A5 - (short)puRam44450000[1]) - iVar6);
  if ((*puRam44450000 & 0xe) != 0) {
    if (iVar6 != 0) {
      return iVar6;
    }
    unaff_A5 = (int)(short)puRam44450000[1] + (int)(puRam44450000 + 3);
    iVar2 = 0;
    puVar8 = puRam44450000 + 3;
  }
  iVar2 = CONCAT22((short)((uint)iVar2 >> 0x10),puRam44450000[2] >> 1);
  while (uVar4 = (short)iVar2 - 1, iVar2 = CONCAT22((short)((uint)iVar2 >> 0x10),uVar4),
        -1 < (int)((uint)uVar4 << 0x10)) {
    *puVar8 = 0;
    puVar8 = puVar8 + 1;
  }
  puVar8 = puRam44450000 + 3;
  while (iVar7 = iVar7 + -8, -1 < iVar7) {
    puVar9 = puVar8 + 2;
    uVar1 = *(undefined4 *)puVar8;
    puVar8 = puVar8 + 4;
    iVar6 = *(int *)puVar9;
    sVar3 = (short)uVar1;
    uVar4 = (ushort)((uint)uVar1 >> 0x18);
    bVar5 = (byte)((uint)uVar1 >> 0x1a);
    if (bVar5 != 0) {
      bVar5 = bVar5 - 1;
      if (bVar5 == 0) {
        iVar6 = unaff_A5 + (short)iVar6;
      }
      else {
        iVar6 = iVar6 + iRam0001002a;
      }
    }
    iVar2 = CONCAT31((int3)(CONCAT22(sVar3,uVar4) >> 8),bVar5);
    uVar4 = uVar4 & 3;
    if (uVar4 == 0) {
      *(char *)(unaff_A5 + sVar3) = (char)iVar6;
    }
    else if (uVar4 == 1) {
      *(short *)(unaff_A5 + sVar3) = (short)iVar6;
    }
    else {
      *(int *)(unaff_A5 + sVar3) = iVar6;
    }
  }
  return iVar2;
}


/* CODE segment address 00010112 */

void mac_CODE1_0112(void)

{
  int unaff_A6;
  code *UNRECOVERED_JUMPTABLE;
  
  *(undefined1 **)(unaff_A6 + -4) = &stack0x00000004;
  *(code **)(unaff_A6 + 4) = UNRECOVERED_JUMPTABLE;
                    /* WARNING: Could not recover jumptable at 0x00010120. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}


/* CODE segment address 00010138 */

void mac_CODE1_0138(void)

{
  int in_D0;
  int in_D1;
  
  if (in_D0 < 0) {
    if (-1 < in_D1) goto LAB_00010152;
  }
  else if (in_D1 < 0) {
LAB_00010152:
    mac_CODE1_015e();
    return;
  }
  mac_CODE1_015e();
  return;
}


/* CODE segment address 0001015e */

void mac_CODE1_015e(void)

{
  return;
}


/* CODE segment address 00010178 */

int mac_CODE1_0178(void)

{
  int in_D0;
  int iVar1;
  int in_D1;
  
  if (in_D0 < 0) {
    if (-1 < in_D1) goto LAB_00010192;
  }
  else if (in_D1 < 0) {
LAB_00010192:
    iVar1 = mac_CODE1_01a0();
    return -iVar1;
  }
  iVar1 = mac_CODE1_01a0();
  return iVar1;
}


/* CODE segment address 000101a0 */

longlong mac_CODE1_01a0(void)

{
  uint in_D0;
  uint in_D1;
  int iVar1;
  ushort uVar2;
  bool bVar3;
  
  if (in_D0 == 0) {
    return 0x7fffffff;
  }
  uVar2 = 0;
  for (; in_D0 <= in_D1; in_D0 = in_D0 << 1) {
    uVar2 = uVar2 + 1;
    if ((int)in_D0 < 0) goto LAB_000101be;
  }
  if (uVar2 == 0) {
    return (ulonglong)in_D1 << 0x20;
  }
  in_D0 = in_D0 >> 1;
LAB_000101be:
  iVar1 = 0;
  while( true ) {
    iVar1 = iVar1 << 1;
    if (in_D0 <= in_D1) {
      in_D1 = in_D1 - in_D0;
      iVar1 = CONCAT22((short)((uint)iVar1 >> 0x10),(short)iVar1 + 1);
    }
    bVar3 = SBORROW2(uVar2,1);
    uVar2 = uVar2 - 1;
    if (uVar2 == 0 || bVar3 != (int)((uint)uVar2 << 0x10) < 0) break;
    in_D0 = in_D0 >> 1;
  }
  return CONCAT44(in_D1,iVar1);
}


/* CODE segment address 000101ee */

void mac_CODE1_01ee(void)

{
  char *in_D0;
  uint uVar1;
  ushort uVar2;
  char *pcVar3;
  char *pcVar4;
  bool bVar5;
  
  pcVar3 = in_D0;
  do {
    pcVar4 = pcVar3;
    pcVar3 = pcVar4 + 1;
  } while (*pcVar4 != '\0');
  uVar1 = (int)in_D0 - (int)pcVar4;
  if ((int)in_D0 < (int)pcVar4) {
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
  return;
}


/* CODE segment address 0001020a */

void mac_CODE1_020a(void)

{
  byte *in_D0;
  short sVar1;
  byte *pbVar2;
  byte *pbVar3;
  
  if (*in_D0 != 0) {
    sVar1 = *in_D0 - 1;
    pbVar2 = in_D0 + 1;
    do {
      pbVar3 = in_D0 + 1;
      *in_D0 = *pbVar2;
      sVar1 = sVar1 + -1;
      pbVar2 = pbVar2 + 1;
      in_D0 = pbVar3;
    } while (sVar1 != -1);
    *pbVar3 = 0;
  }
  return;
}


/* CODE segment address 00010222 */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE1_0222(void)

{
  char in_D1b;
  ushort unaff_D2w;
  
  if (in_D1b != '\0') {
    unaff_D2w = unaff_D2w | 0x400;
  }
  uRam00010232 = unaff_D2w;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 0001026a */

void mac_CODE1_026a(void)

{
  ushort *in_D0;
  int unaff_A5;
  
  if (*(char *)(unaff_A5 + -0x1429) != '\0') {
    do {
    } while (sRam00010246 != 0);
    DAT_00010256 = in_D0 + 1;
    DAT_0001025a = (uint)*in_D0;
    mac_CODE1_0222();
  }
  return;
}


/* CODE segment address 00010300 */

void mac_CODE1_0300(void)

{
  return;
}


/* CODE segment address 0001053e */

void mac_CODE1_053e(void)

{
  undefined1 *puVar1;
  int iVar2;
  int unaff_A5;
  int *piVar3;
  undefined2 *puVar4;
  undefined1 local_e80 [2];
  undefined2 local_e7e;
  undefined4 local_e7c;
  undefined2 local_e78;
  undefined4 local_e76;
  int iStack_e72;
  int iStack_e6e;
  int iStack_e6a;
  undefined4 local_e66;
  undefined1 *local_e62;
  undefined4 local_e5e;
  int local_e5a;
  
  *(undefined4 *)(unaff_A5 + -0x254) = 0x160;
  local_e5e = 0xff;
  *(int *)(unaff_A5 + -0x254) = *(int *)(unaff_A5 + -0x254) + 0x28;
  local_e66 = 0x10564;
  local_e5a = (*(code *)(unaff_A5 + 0x1ea))();
  if (local_e5a == 0) {
    local_e5e = 0;
  }
  local_e66 = 0x10576;
  local_e66 = (*(code *)(unaff_A5 + 0x1ea))();
  iStack_e6a = 0x1057e;
  (*(code *)(unaff_A5 + 0x2ba))();
  iStack_e6a = 0x10586;
  (*(code *)(unaff_A5 + 0x2e2))();
  iStack_e6a = 0x10590;
  (*(code *)(unaff_A5 + 0x262))();
  iStack_e6a = 0x1059c;
  (*(code *)(unaff_A5 + 0x242))();
  iStack_e6a = unaff_A5 + 0x2ba;
  iStack_e6e = 0x105ae;
  (*(code *)(unaff_A5 + 0x372))();
  iStack_e6e = unaff_A5 + 0x372;
  iStack_e72 = 0x105be;
  (*(code *)(unaff_A5 + 0x3ea))();
  iStack_e72 = unaff_A5 + 0x3ea;
  piVar3 = &iStack_e72;
  local_e76 = 0x105ca;
  local_e5a = (*(code *)(unaff_A5 + 0x1ea))();
  if (local_e5a != 0) {
    *(undefined4 *)(unaff_A5 + -600) = 0xff;
  }
  local_e76 = 0x105e2;
  iVar2 = mac_CODE1_600a();
  if (iVar2 != 0) {
    local_e76 = *(undefined4 *)(unaff_A5 + -0x15ec);
    local_e78 = 2;
    *(undefined1 *)(unaff_A5 + -0x1429) = 0;
    local_e7c = *(undefined4 *)(unaff_A5 + -0x15ec);
    local_e7e = 2;
    piVar3 = (int *)local_e80;
    local_e80[0] = 0;
  }
  for (local_e5a = 1; local_e5a < 0x15; local_e5a = local_e5a + 1) {
    *(undefined1 *)(local_e5a + unaff_A5 + -0x238) = 0;
  }
  for (local_e5a = 0; local_e5a < 0xc; local_e5a = local_e5a + 1) {
    *(undefined1 *)(*(int *)(local_e5a * 4 + unaff_A5 + -0x14c0) + unaff_A5 + -0x238) = 0xff;
  }
  for (local_e5a = 0; local_e5a < 0xc; local_e5a = local_e5a + 1) {
    *(undefined4 *)((int)piVar3 + -4) = 0x106b4;
    mac_CODE1_51b0();
    *(int *)((int)piVar3 + -4) = local_e5a * 8 + unaff_A5 + -0x216;
    *(undefined2 *)((int)piVar3 + -6) = 0xffda;
    puVar4 = (undefined2 *)((int)piVar3 + -8);
    piVar3 = (int *)((int)piVar3 + -8);
    *puVar4 = 0xffda;
  }
  *(int *)(unaff_A5 + -0x13f8) = unaff_A5 + -0x13d8;
  *(undefined2 *)(unaff_A5 + -0x13f4) = 0x40;
  *(int *)((int)piVar3 + -4) = unaff_A5 + -0x13f2;
  *(undefined2 *)((int)piVar3 + -6) = 0;
  *(undefined2 *)((int)piVar3 + -8) = 0;
  *(undefined2 *)((int)piVar3 + -10) = 0x1ff;
  *(undefined2 *)((int)piVar3 + -0xc) = 0x45;
  local_e5a = 0xff;
  puVar1 = (undefined1 *)0x7fd01;
  if (((DAT_0007fd00 != -2) && (puVar1 = &DAT_0007fd02, DAT_0007fd02 != -3)) &&
     (local_e62 = &DAT_0007fd04, puVar1 = &DAT_0007fd04, DAT_0007fd04 != -4)) {
    *(undefined4 *)(unaff_A5 + -600) = 0xff;
    puVar1 = local_e62;
  }
  local_e62 = puVar1;
  *(undefined4 *)((int)piVar3 + -0x10) = 0x1074c;
  (*(code *)(unaff_A5 + 0x412))();
  *(int *)((int)piVar3 + -0x10) = unaff_A5 + 0x412;
  *(undefined4 *)((int)piVar3 + -0x14) = 0x1075c;
  mac_CODE1_1c68();
  *(undefined4 *)((int)piVar3 + -0x14) = 0x10766;
  mac_CODE1_354c();
  *(undefined4 *)((int)piVar3 + -0x14) = 0x10770;
  mac_CODE1_27b4();
  return;
}


/* CODE segment address 00010776 */

void mac_CODE1_0776(void)

{
  bool bVar1;
  int in_D0;
  int extraout_D1;
  int iVar2;
  int unaff_A5;
  undefined4 local_14;
  
  if (*(char *)(unaff_A5 + -0x1427) == '\0') {
    for (local_14 = 0; local_14 <= (short)*(char *)(in_D0 + 0x5c2); local_14 = local_14 + 1) {
      mac_CODE1_25f0();
      mac_CODE1_0890();
      iVar2 = in_D0;
      mac_CODE1_0138();
      if ('\0' < *(char *)(extraout_D1 + iVar2 + 0x5e7)) {
        mac_CODE1_0138();
        mac_CODE1_3882();
        mac_CODE1_0138();
        mac_CODE1_41f2();
      }
    }
    mac_CODE1_51ba();
    if ((*(char *)(unaff_A5 + -0x1426) == '\0') && (*(int *)(unaff_A5 + -0x1442) < 0x3840)) {
      bVar1 = true;
    }
    else {
      bVar1 = false;
    }
    if (bVar1) {
      *(undefined1 *)(unaff_A5 + -0x1426) = 0xff;
    }
  }
  return;
}


/* CODE segment address 00010890 */

void mac_CODE1_0890(void)

{
  int in_D0;
  undefined4 uVar1;
  int iVar2;
  int extraout_D1;
  int extraout_D1_00;
  int extraout_D1_01;
  int extraout_D1_02;
  int extraout_D1_03;
  int extraout_D1_04;
  int unaff_A5;
  undefined4 *puVar3;
  undefined1 *puVar4;
  undefined4 local_2c;
  undefined1 auStack_28 [8];
  int local_20;
  int local_1c;
  undefined4 local_14;
  int local_10;
  
  local_20 = in_D0 + 0xf2;
  local_14 = 0;
  *(int *)(unaff_A5 + -0x244) = -*(int *)(unaff_A5 + -0x248);
  *(int *)(unaff_A5 + -0x24c) = -*(int *)(unaff_A5 + -0x248);
  if (*(int *)(unaff_A5 + -0x244) < 0x15) {
    uVar1 = *(undefined4 *)(unaff_A5 + -0x244);
  }
  else {
    uVar1 = 0x14;
  }
  *(undefined4 *)(unaff_A5 + -0x244) = uVar1;
  local_10 = in_D0;
  if (*(int *)(unaff_A5 + -0x24c) < 0x15) {
    mac_CODE1_0138();
    iVar2 = extraout_D1;
  }
  else {
    iVar2 = (short)*(char *)(unaff_A5 + -0x1425) * 0x14;
  }
  *(int *)(unaff_A5 + -0x24c) = iVar2;
  *(undefined4 *)(unaff_A5 + -0x248) = local_14;
  mac_CODE1_0ab4();
  mac_CODE1_0cae();
  mac_CODE1_0f5c();
  mac_CODE1_132c();
  mac_CODE1_0fd0();
  mac_CODE1_116e();
  mac_CODE1_20de();
  mac_CODE1_15a8();
  mac_CODE1_171e();
  mac_CODE1_2b3a();
  if (*(int *)(local_10 + 0x3a4) < 3000) {
    puVar3 = &local_2c;
    for (local_1c = 1; local_1c <= *(int *)(unaff_A5 + -0x1466); local_1c = local_1c + 1) {
      *(undefined4 *)((int)puVar3 + -4) = 0x109ce;
      iVar2 = local_10;
      mac_CODE1_0138();
      puVar4 = (undefined1 *)puVar3;
      if (*(int *)(extraout_D1_00 + iVar2 + 0x13c) < 1) {
        *(undefined1 **)((int)puVar3 + -4) = auStack_28;
        *(undefined4 *)((int)puVar3 + -8) = 0x109ee;
        iVar2 = local_10;
        mac_CODE1_0138();
        *(short *)((int)puVar3 + -6) =
             (short)*(undefined4 *)(extraout_D1_01 + iVar2 + 0x140) + -0x5b;
        *(undefined4 *)((int)puVar3 + -10) = 0x10a0e;
        iVar2 = local_10;
        mac_CODE1_0138();
        *(short *)((int)puVar3 + -8) =
             (short)*(undefined4 *)(extraout_D1_02 + iVar2 + 0x144) + -0x5b;
        *(undefined4 *)((int)puVar3 + -0xc) = 0x10a2e;
        iVar2 = local_10;
        mac_CODE1_0138();
        *(short *)((int)puVar3 + -10) =
             (short)*(undefined4 *)(extraout_D1_03 + iVar2 + 0x140) + 0x5b;
        *(undefined4 *)((int)puVar3 + -0xe) = 0x10a4e;
        iVar2 = local_10;
        mac_CODE1_0138();
        *(short *)((int)puVar3 + -0xc) =
             (short)*(undefined4 *)(extraout_D1_04 + iVar2 + 0x144) + 0x5b;
        *(undefined4 **)((int)puVar3 + -0x10) = &local_2c;
        *(undefined2 *)((int)puVar3 + -0x12) = *(undefined2 *)(local_10 + 0x482);
        *(undefined2 *)((int)puVar3 + -0x14) = *(undefined2 *)(local_10 + 0x484);
        *(undefined1 *)((int)puVar3 + -0x16) = 0;
        *(undefined4 *)((int)puVar3 + -0x1a) = local_2c;
        *(undefined1 **)((int)puVar3 + -0x1e) = auStack_28;
        puVar4 = (undefined1 *)((int)puVar3 + -0x1c);
        if (*(char *)((int)puVar3 + -0x1e) != '\0') {
          *(undefined4 *)((int)puVar3 + -0x20) = 0x10a9c;
          mac_CODE1_5bd4();
          *(undefined4 *)((int)puVar3 + -0x20) = 0x10aa6;
          mac_CODE1_5d58();
          *(undefined1 *)(unaff_A5 + -0x1421) = 0;
          puVar4 = (undefined1 *)((int)puVar3 + -0x1c);
        }
      }
      puVar3 = (undefined4 *)puVar4;
    }
  }
  return;
}


/* CODE segment address 00010ab4 */

void mac_CODE1_0ab4(void)

{
  uint uVar1;
  undefined4 uVar2;
  int in_D0;
  char cVar3;
  int extraout_D1;
  short extraout_D1w;
  undefined2 extraout_D1w_00;
  int extraout_D1_00;
  int extraout_D1_01;
  int unaff_A5;
  undefined1 *puVar4;
  bool bVar5;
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
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  
  if ((*(int *)(in_D0 + 0x2d8) < 0) && (*(char *)(in_D0 + 0xdf) == -1)) {
    bVar5 = true;
  }
  else {
    bVar5 = false;
  }
  bVar5 = !bVar5;
  if (bVar5) {
    if ((*(int *)(in_D0 + 0x2d8) < 1) || (*(char *)(in_D0 + 0xde) != -1)) {
      bVar5 = false;
    }
    else {
      bVar5 = true;
    }
    bVar5 = !bVar5;
  }
  if (bVar5) {
    cVar3 = '\0';
  }
  else {
    cVar3 = '\n';
  }
  local_14 = (int)(short)cVar3;
  if (*(char *)(in_D0 + 0x3b4) == '\0') {
    cVar3 = '2';
  }
  else {
    cVar3 = '\0';
  }
  local_18 = (int)(short)cVar3;
  if ((*(char *)(in_D0 + 0x31c) == '\0') || (*(int *)(in_D0 + 0x2b2) < 0x579)) {
    bVar5 = false;
  }
  else {
    bVar5 = true;
  }
  if (bVar5) {
    cVar3 = '\x05';
  }
  else {
    cVar3 = '\0';
  }
  local_20 = (int)(short)cVar3;
  local_1c = 0;
  if ((*(int *)(in_D0 + 0x354) < 1) || (*(char *)(in_D0 + 0x3b4) != '\x02')) {
    bVar5 = false;
  }
  else {
    bVar5 = true;
  }
  bVar5 = !bVar5;
  if (bVar5) {
    if ((*(int *)(in_D0 + 0x334) < 1) || (*(char *)(in_D0 + 0x3b4) != '\0')) {
      bVar5 = false;
    }
    else {
      bVar5 = true;
    }
    bVar5 = !bVar5;
  }
  local_10 = in_D0;
  if (!bVar5) {
    puStack_28 = (undefined4 *)0x10bcc;
    mac_CODE1_0138();
    puStack_28 = (undefined4 *)0x10bda;
    mac_CODE1_0178();
    local_1c = extraout_D1;
  }
  puStack_28 = &local_24;
  local_2c = 1;
  local_2a = 0xbf6;
  mac_CODE1_0178();
  local_2a = extraout_D1w + 0x12;
  local_2e = 0;
  uStack_2d = 1;
  local_2c = 0xc10;
  mac_CODE1_0178();
  *(undefined1 *)(unaff_A5 + -0x1422) = 0;
  local_2e = 0;
  local_32 = local_24;
  uVar1 = *(uint *)(unaff_A5 + -0x1510);
  local_36._0_1_ = (char)(uVar1 >> 0x18);
  bVar5 = local_36._0_1_ != '\0';
  puVar4 = (undefined1 *)((int)&local_36 + 2);
  local_36 = uVar1;
  if (bVar5) {
    local_1c = local_1c >> 2;
    *(undefined1 *)(unaff_A5 + -0x1422) = 0xff;
    local_36 = uVar1 & 0xffffff;
    local_3a = local_24;
    uVar2 = *(undefined4 *)(unaff_A5 + -0x1508);
    local_3e._0_1_ = (char)((uint)uVar2 >> 0x18);
    bVar5 = local_3e._0_1_ != '\0';
    puVar4 = (undefined1 *)((int)&local_3e + 2);
    local_3e = uVar2;
    if (bVar5) {
      *(undefined1 *)(unaff_A5 + -0x1421) = 0;
      puVar4 = (undefined1 *)((int)&local_3e + 2);
    }
  }
  local_2c = extraout_D1w_00;
  if (*(int *)(local_10 + 0x2d8) < local_1c) {
    *(undefined4 *)(puVar4 + -4) = 0x10c74;
    mac_CODE1_0138();
    *(int *)(local_10 + 0x2d8) = extraout_D1_00 + *(int *)(local_10 + 0x2d8);
  }
  if (local_1c < *(int *)(local_10 + 0x2d8)) {
    *(undefined4 *)(puVar4 + -4) = 0x10c9e;
    mac_CODE1_0138();
    *(int *)(local_10 + 0x2d8) = *(int *)(local_10 + 0x2d8) - extraout_D1_01;
  }
  return;
}


/* CODE segment address 00010cae */

void mac_CODE1_0cae(void)

{
  int in_D0;
  undefined4 extraout_D1;
  int extraout_D1_00;
  int extraout_D1_01;
  undefined2 extraout_D1w;
  undefined2 extraout_D1w_00;
  int extraout_D1_02;
  int extraout_D1_03;
  int extraout_D1_04;
  int extraout_D1_05;
  int unaff_A5;
  undefined4 *puVar1;
  bool bVar2;
  undefined4 local_34;
  undefined4 local_30 [2];
  int local_28;
  int local_24;
  int local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  
  local_28 = in_D0 + 0xf2;
  local_30[0] = 0x10cd8;
  mac_CODE1_0138();
  local_30[0] = 0x10ce0;
  mac_CODE1_0138();
  local_30[0] = 0x10cea;
  mac_CODE1_0178();
  local_18 = *(undefined4 *)(local_28 + 900);
  local_1c = *(undefined4 *)(local_28 + 0x388);
  local_30[0] = 0x10d14;
  local_14 = extraout_D1;
  mac_CODE1_0178();
  local_30[0] = 0x10d1a;
  mac_CODE1_2020();
  local_30[0] = 0x10d24;
  mac_CODE1_0138();
  local_30[0] = 0x10d32;
  mac_CODE1_0178();
  local_30[0] = 0x10d4a;
  local_20 = extraout_D1_00;
  mac_CODE1_0178();
  local_30[0] = 0x10d56;
  mac_CODE1_2020();
  local_30[0] = 0x10d60;
  mac_CODE1_0138();
  local_30[0] = 0x10d70;
  mac_CODE1_0178();
  if ((*(int *)(local_28 + 900) + local_20 < 1) || (249999 < *(int *)(local_28 + 900) + local_20)) {
    bVar2 = false;
  }
  else {
    bVar2 = true;
  }
  if ((bVar2) && (0 < *(int *)(local_28 + 0x388) + extraout_D1_01)) {
    bVar2 = true;
  }
  else {
    bVar2 = false;
  }
  if ((bVar2) && (*(int *)(local_28 + 0x388) + extraout_D1_01 < 200000)) {
    bVar2 = true;
  }
  else {
    bVar2 = false;
  }
  if (bVar2) {
    *(int *)(local_28 + 900) = local_20 + *(int *)(local_28 + 900);
    *(int *)(local_28 + 0x388) = extraout_D1_01 + *(int *)(local_28 + 0x388);
    local_30[0] = 0x10e0e;
    local_24 = extraout_D1_01;
    mac_CODE1_0178();
    *(undefined2 *)(local_28 + 0x390) = extraout_D1w;
    local_30[0] = 0x10e28;
    mac_CODE1_0178();
    *(undefined2 *)(local_28 + 0x392) = extraout_D1w_00;
    if (*(char *)(unaff_A5 + -0x1490) == '\0') {
      local_30[0] = *(undefined4 *)(unaff_A5 + -0x148a);
      puVar1 = local_30;
      local_34._0_2_ = 1;
      local_34._2_2_ = 0xea0;
      mac_CODE1_0178();
      local_34._0_2_ = 1;
      local_34._2_2_ = 0xeb4;
      mac_CODE1_0178();
      bVar2 = extraout_D1_03 == extraout_D1_02;
      if (bVar2) {
        local_34._0_2_ = 1;
        local_34._2_2_ = 0xec8;
        mac_CODE1_0178();
        local_34._0_2_ = 1;
        local_34._2_2_ = 0xedc;
        mac_CODE1_0178();
        bVar2 = extraout_D1_05 == extraout_D1_04;
      }
      if (!bVar2) {
        local_34._0_2_ = 1;
        local_34._2_2_ = 0xef0;
        (*(code *)(unaff_A5 + 0x3f2))();
        local_34 = unaff_A5 + 0x3f2;
        puVar1 = &local_34;
      }
      *(undefined2 *)((int)puVar1 + -2) = 9;
      *(undefined4 *)((int)puVar1 + -6) = 0x10f10;
      mac_CODE1_0178();
      *(undefined4 *)((int)puVar1 + -6) = 0x10f1c;
      mac_CODE1_0178();
      *(undefined4 *)((int)puVar1 + -6) = 0x10f34;
      mac_CODE1_0178();
      *(undefined4 *)((int)puVar1 + -6) = 0x10f44;
      mac_CODE1_0178();
      *(undefined4 *)((int)puVar1 + -6) = 0x10f50;
      mac_CODE1_462c();
      *(undefined2 *)((int)puVar1 + -4) = 10;
    }
    else {
      local_30[0] = *(undefined4 *)(unaff_A5 + -0x147a);
      local_34._2_2_ = 9;
      local_34._0_2_ = 0xe58;
      mac_CODE1_0178();
      local_34._0_2_ = 0xe70;
      mac_CODE1_0178();
      local_34._0_2_ = 0xe82;
      mac_CODE1_462c();
    }
  }
  return;
}


/* CODE segment address 00010f5c */

void mac_CODE1_0f5c(void)

{
  int in_D0;
  undefined4 uVar1;
  int extraout_D1;
  
  mac_CODE1_0138();
  mac_CODE1_0138();
  mac_CODE1_0138();
  mac_CODE1_0178();
  *(int *)(in_D0 + 0x2fe) = extraout_D1 + *(int *)(in_D0 + 0x2fe);
  uVar1 = mac_CODE1_0178();
  *(undefined4 *)(in_D0 + 0x2fe) = uVar1;
  return;
}


/* CODE segment address 00010fd0 */

void mac_CODE1_0fd0(void)

{
  int iVar1;
  int iVar2;
  int in_D0;
  int extraout_D1;
  int extraout_D1_00;
  int unaff_A5;
  bool bVar3;
  bool bVar4;
  
  iVar1 = *(int *)(in_D0 + 0x2b2);
  iVar2 = iVar1 + -0x834;
  bVar3 = iVar1 == 0x834;
  if (iVar1 >= 0x835) {
    iVar2 = *(int *)(in_D0 + 0x374);
    bVar3 = *(int *)(in_D0 + 0x374) == 0;
  }
  if (!bVar3 && (iVar1 < 0x835 && SBORROW4(iVar1,0x834)) == iVar2 < 0) {
    mac_CODE1_0138();
    *(int *)(in_D0 + 0x374) = *(int *)(in_D0 + 0x374) - extraout_D1;
    if (*(int *)(in_D0 + 0x374) < 0) {
      *(undefined1 *)(unaff_A5 + -0x1421) = 0;
      mac_CODE1_5d58();
    }
  }
  iVar2 = *(int *)(in_D0 + 0x2b2);
  bVar4 = SBORROW4(iVar2,0x834);
  iVar1 = iVar2 + -0x834;
  bVar3 = iVar2 == 0x834;
  if (iVar2 < 0x835) {
    iVar2 = *(int *)(in_D0 + 0x374);
    bVar4 = SBORROW4(iVar2,100000);
    iVar1 = iVar2 + -100000;
    bVar3 = iVar2 == 100000;
  }
  if (bVar3 || bVar4 != iVar1 < 0) {
    mac_CODE1_0138();
    *(int *)(in_D0 + 0x374) = extraout_D1_00 + *(int *)(in_D0 + 0x374);
  }
  return;
}


/* CODE segment address 00011064 */

void mac_CODE1_1064(void)

{
  undefined4 *in_D0;
  int extraout_D1;
  int extraout_D1_00;
  int unaff_A5;
  undefined1 auStack_18 [8];
  undefined4 *local_10;
  
  local_10 = in_D0;
  mac_CODE1_0178();
  mac_CODE1_0178();
  if (extraout_D1_00 != extraout_D1) {
    mac_CODE1_10d6(auStack_18,*(undefined4 *)(unaff_A5 + -0x147e),0x3d,0x1ee,0xf,0x1e6,auStack_18);
    local_10[1] = *local_10;
  }
  return;
}


/* CODE segment address 000110d6 */

void mac_CODE1_10d6(void)

{
  int unaff_A5;
  
  mac_CODE1_0178(*(undefined4 *)(unaff_A5 + -0x147e));
  return;
}


/* CODE segment address 0001116e */

void mac_CODE1_116e(void)

{
  bool bVar1;
  int in_D0;
  int extraout_D1;
  int extraout_D1_00;
  int extraout_D1_01;
  int extraout_D1_02;
  int unaff_A5;
  
  if ((*(char *)(unaff_A5 + -0x1417) == '\0') || (*(int *)(in_D0 + 0x354) < 1)) {
    bVar1 = false;
  }
  else {
    bVar1 = true;
  }
  if (bVar1) {
    mac_CODE1_0138();
    *(int *)(in_D0 + 0x354) = *(int *)(in_D0 + 0x354) - extraout_D1;
  }
  if (*(char *)(in_D0 + 0x3b4) == '\x02') {
    if (0 < *(int *)(in_D0 + 0x354)) {
      mac_CODE1_2b32();
      mac_CODE1_0138();
      *(int *)(in_D0 + 0x354) = *(int *)(in_D0 + 0x354) - (extraout_D1_00 >> 1);
      if (*(int *)(in_D0 + 0x354) < 1) {
        *(undefined1 *)(in_D0 + 0x3b4) = 1;
        mac_CODE1_1f42();
      }
      else {
        if ((*(char *)(unaff_A5 + -0x1416) == '\0') && (*(int *)(in_D0 + 0x334) < 1000000)) {
          bVar1 = true;
        }
        else {
          bVar1 = false;
        }
        if (bVar1) {
          mac_CODE1_0138();
          *(int *)(in_D0 + 0x334) = extraout_D1_01 + *(int *)(in_D0 + 0x334);
          if (999999 < *(int *)(in_D0 + 0x334)) {
            *(undefined1 *)(in_D0 + 0x3b6) = 1;
            mac_CODE1_1ecc();
          }
        }
      }
    }
  }
  else if (*(char *)(in_D0 + 0x3b4) == '\0') {
    if ((*(char *)(unaff_A5 + -0x1416) == '\0') && (0 < *(int *)(in_D0 + 0x334))) {
      bVar1 = true;
    }
    else {
      bVar1 = false;
    }
    if (bVar1) {
      mac_CODE1_2b32();
      mac_CODE1_0138();
      mac_CODE1_0138();
      *(int *)(in_D0 + 0x334) = *(int *)(in_D0 + 0x334) - extraout_D1_02;
      if (*(int *)(in_D0 + 0x334) < 1) {
        *(undefined1 *)(in_D0 + 0x3b4) = 1;
        mac_CODE1_1f42();
      }
    }
  }
  return;
}


/* CODE segment address 0001132c */

void mac_CODE1_132c(void)

{
  char cVar1;
  int in_D0;
  int iVar2;
  int extraout_D1;
  int extraout_D1_00;
  int extraout_D1_01;
  int unaff_A5;
  int *piVar3;
  int *piVar4;
  bool bVar5;
  undefined4 local_14;
  int local_10 [2];
  
  piVar3 = local_10;
  bVar5 = *(char *)(unaff_A5 + -0x1422) == -1;
  if (bVar5) {
    bVar5 = *(char *)(in_D0 + 800) == '\x01';
  }
  local_10[0] = in_D0;
  if (bVar5) {
    local_14 = 0x11364;
    mac_CODE1_3168();
  }
  local_14 = 0x11378;
  mac_CODE1_0138();
  local_14 = 0x11386;
  mac_CODE1_0138();
  *(int *)(local_10[0] + 0x2b2) = extraout_D1 + *(int *)(local_10[0] + 0x2b2);
  cVar1 = *(char *)(local_10[0] + 800);
  if (cVar1 == '\x01') {
    if ((*(int *)(local_10[0] + 0x2b2) < 0x5dd) || (*(char *)(unaff_A5 + -0x1490) != '\0')) {
      bVar5 = false;
    }
    else {
      bVar5 = true;
    }
    if ((bVar5) && (*(char *)(unaff_A5 + -0x148f) == '\0')) {
      bVar5 = true;
    }
    else {
      bVar5 = false;
    }
    if (bVar5) {
      local_14 = *(undefined4 *)(unaff_A5 + -0x1482);
      piVar3 = &local_14;
      *(undefined1 *)(unaff_A5 + -0x148f) = 0xff;
    }
    if (((short)*(char *)(unaff_A5 + -0x21c) * 1000 < *(int *)(local_10[0] + 0x2b2)) &&
       (*(char *)(local_10[0] + 0x3b4) == '\x02')) {
      bVar5 = true;
    }
    else {
      bVar5 = false;
    }
    if (bVar5) {
      *(undefined1 *)(local_10[0] + 0x3b4) = 1;
      *(undefined4 *)((int)piVar3 + -4) = 0x11422;
      mac_CODE1_1f42();
      *(undefined1 *)(local_10[0] + 0x3b6) = 1;
      *(undefined4 *)((int)piVar3 + -4) = 0x1143c;
      mac_CODE1_1ecc();
    }
    *(undefined4 *)((int)piVar3 + -4) = 0x11454;
    mac_CODE1_0138();
    *(undefined4 *)((int)piVar3 + -4) = 0x11462;
    mac_CODE1_0178();
    *(int *)(unaff_A5 + -0x142e) = 0x45 - extraout_D1_00;
    if (0x45 < *(int *)(unaff_A5 + -0x142e)) {
      *(undefined4 *)(unaff_A5 + -0x142e) = 0x45;
    }
    piVar4 = piVar3;
    if (5000 < *(int *)(local_10[0] + 0x2b2)) {
      *(undefined4 *)(unaff_A5 + -0x142e) = 0;
    }
  }
  else if (cVar1 == -1) {
    if (*(int *)(local_10[0] + 0x2b2) < 0) {
      *(undefined1 *)(local_10[0] + 800) = 0;
      local_14 = 0x114c0;
      mac_CODE1_3168();
    }
    local_14 = 0x114d8;
    mac_CODE1_0138();
    local_14 = 0x114e6;
    mac_CODE1_0178();
    *(int *)(unaff_A5 + -0x142e) = 0x45 - extraout_D1_01;
    if (0x45 < *(int *)(unaff_A5 + -0x142e)) {
      *(undefined4 *)(unaff_A5 + -0x142e) = 0x45;
    }
    piVar4 = local_10;
    if (*(int *)(local_10[0] + 0x2b2) < 0x1194) {
      *(undefined4 *)(unaff_A5 + -0x142e) = 0x45;
      piVar4 = local_10;
    }
  }
  else {
    piVar4 = local_10;
    if (cVar1 == '\0') {
      piVar4 = local_10;
    }
  }
  if (*(int *)(local_10[0] + 0x2b2) < 0x7531) {
    *(undefined4 *)(unaff_A5 + -0x146a) = 0;
  }
  else {
    iVar2 = (short)*(char *)(unaff_A5 + -0x21a) * 0xb4;
    if (iVar2 - *(int *)(unaff_A5 + -0x146a) == 0 || iVar2 < *(int *)(unaff_A5 + -0x146a)) {
      *(undefined2 *)((int)piVar4 + -2) = 0;
      *(undefined4 *)((int)piVar4 + -4) = 0x1157e;
      mac_CODE1_2b32();
      *(undefined4 *)((int)piVar4 + -4) = 0x1158a;
      mac_CODE1_0178();
      *(undefined4 *)((int)piVar4 + -4) = 0x11596;
      mac_CODE1_4668();
      *(undefined4 *)(unaff_A5 + -0x146a) = 0;
    }
    else {
      *(int *)(unaff_A5 + -0x146a) = *(int *)(unaff_A5 + -0x24c) + *(int *)(unaff_A5 + -0x146a);
    }
  }
  return;
}


/* CODE segment address 000115a8 */

void mac_CODE1_15a8(void)

{
  int in_D0;
  int extraout_D1;
  int extraout_D1_00;
  undefined4 extraout_D1_01;
  int extraout_D1_02;
  int extraout_D1_03;
  undefined2 extraout_D1w;
  undefined2 extraout_D1w_00;
  int iVar1;
  int unaff_A5;
  undefined1 **ppuVar2;
  undefined1 *puVar3;
  undefined1 *apuStack_24 [4];
  int local_14;
  int local_10;
  
  ppuVar2 = apuStack_24 + 2;
  local_10 = in_D0;
  for (local_14 = 1; local_14 < 0xb; local_14 = local_14 + 1) {
    *(undefined4 *)((int)ppuVar2 + -4) = 0x115ea;
    iVar1 = local_10;
    mac_CODE1_0138();
    puVar3 = (undefined1 *)ppuVar2;
    if (0 < *(int *)(extraout_D1 + iVar1 + 0x14)) {
      *(undefined4 *)((int)ppuVar2 + -4) = 0x11606;
      iVar1 = local_10;
      mac_CODE1_0138();
      iVar1 = extraout_D1_00 + iVar1;
      apuStack_24[2] = (undefined1 *)(iVar1 + 6);
      *(int *)(iVar1 + 0x14) = *(int *)(iVar1 + 0x14) - *(int *)(unaff_A5 + -0x24c);
      if (*(char *)(iVar1 + 7) == '\0') {
        *(undefined4 *)((int)ppuVar2 + -4) = 0x11634;
        mac_CODE1_0138();
        *(undefined4 *)((int)ppuVar2 + -4) = 0x1164a;
        apuStack_24[3] = (undefined1 *)extraout_D1_01;
        mac_CODE1_0178();
        *(undefined4 *)((int)ppuVar2 + -4) = 0x11650;
        mac_CODE1_2020();
        *(undefined4 *)((int)ppuVar2 + -4) = 0x1165a;
        mac_CODE1_0138();
        *(undefined4 *)((int)ppuVar2 + -4) = 0x11668;
        mac_CODE1_0178();
        *(int *)(apuStack_24[2] + 0x12) = extraout_D1_02 + *(int *)(apuStack_24[2] + 0x12);
        *(undefined4 *)((int)ppuVar2 + -4) = 0x11684;
        mac_CODE1_0178();
        *(undefined4 *)((int)ppuVar2 + -4) = 0x11690;
        mac_CODE1_2020();
        *(undefined4 *)((int)ppuVar2 + -4) = 0x1169a;
        mac_CODE1_0138();
        *(undefined4 *)((int)ppuVar2 + -4) = 0x116aa;
        mac_CODE1_0178();
        *(int *)(apuStack_24[2] + 0x16) = extraout_D1_03 + *(int *)(apuStack_24[2] + 0x16);
        *(undefined4 *)((int)ppuVar2 + -4) = 0x116c6;
        mac_CODE1_0178();
        *(undefined2 *)(apuStack_24[2] + 2) = extraout_D1w;
        *(undefined4 *)((int)ppuVar2 + -4) = 0x116e0;
        mac_CODE1_0178();
        *(undefined2 *)(apuStack_24[2] + 4) = extraout_D1w_00;
      }
      if (*(int *)(apuStack_24[2] + 0xe) < 1) {
        *apuStack_24[2] = 0;
        apuStack_24[2][1] = 0;
        puVar3 = (undefined1 *)((int)ppuVar2 + -4);
        *(undefined4 *)((int)ppuVar2 + -4) = *(undefined4 *)(unaff_A5 + -0x147e);
        *(undefined4 *)((int)ppuVar2 + -8) = 0x11714;
        mac_CODE1_3464();
      }
    }
    ppuVar2 = (undefined1 **)puVar3;
  }
  return;
}


/* CODE segment address 0001171e */

void mac_CODE1_171e(void)

{
  int *piVar1;
  int in_D0;
  int iVar2;
  int in_D1;
  int extraout_D1;
  int extraout_D1_00;
  int extraout_D1_01;
  int extraout_D1_02;
  int extraout_D1_03;
  int extraout_D1_04;
  int extraout_D1_05;
  int extraout_D1_06;
  int extraout_D1_07;
  int unaff_D2;
  int unaff_A5;
  undefined2 *puVar3;
  undefined2 *puVar4;
  int *piVar5;
  bool bVar6;
  int local_1c;
  int local_18;
  int local_14;
  
  piVar5 = &local_1c;
  local_1c = 1;
  local_18 = in_D0;
  local_14 = in_D1;
  do {
    if (*(int *)(unaff_A5 + -0x1466) < local_1c) {
      return;
    }
    *(undefined4 *)((int)piVar5 + -4) = 0x11762;
    iVar2 = local_18;
    mac_CODE1_0138();
    if (*(int *)(extraout_D1 + iVar2 + 0x4a) < 1) {
      if (*(char *)(local_14 + 0x102) == '\x03') {
        *(undefined4 *)((int)piVar5 + -4) = 0x1178a;
        iVar2 = local_18;
        mac_CODE1_0138();
        if (*(int *)(extraout_D1_00 + iVar2 + 0x4a) == -32000) goto LAB_0001179c;
        bVar6 = true;
      }
      else {
LAB_0001179c:
        bVar6 = false;
      }
      if ((bVar6) && (*(char *)(unaff_A5 + -0x13fa) == '\0')) {
        bVar6 = true;
      }
      else {
        bVar6 = false;
      }
      if (bVar6) {
        *(undefined4 *)((int)piVar5 + -4) = 0x117c8;
        iVar2 = local_18;
        mac_CODE1_0138();
        *(undefined4 *)(extraout_D1_01 + iVar2 + 0x4a) = 0xffff8300;
        *(undefined4 *)((int)piVar5 + -4) = 0x117e4;
        mac_CODE1_0138();
        *(undefined4 *)((int)piVar5 + -4) = 0x117f4;
        mac_CODE1_0178();
        *(undefined4 *)((int)piVar5 + -4) = 0x11806;
        mac_CODE1_0138();
        *(undefined4 *)((int)piVar5 + -4) = 0x1181c;
        mac_CODE1_0138();
        *(undefined4 *)((int)piVar5 + -4) = 0x11832;
        mac_CODE1_0178();
        if ((int)(short)*(char *)(local_14 + 0x104) == extraout_D1_03 + 1 + extraout_D1_02) {
          *(int *)(unaff_A5 + -0x1402) = *(int *)(unaff_A5 + -0x1402) + 1;
          if ((int)(short)*(char *)(local_14 + 0x100) == *(int *)(unaff_A5 + -0x1402)) {
            if ((*(char *)(local_14 + 0x105) < '\x0f') ||
               (iVar2 = (short)*(char *)(local_14 + 0x105) * 0xe10,
               iVar2 - *(int *)(unaff_A5 + -0x1412) != 0 && *(int *)(unaff_A5 + -0x1412) <= iVar2))
            {
              bVar6 = true;
            }
            else {
              bVar6 = false;
            }
            if (!bVar6) goto LAB_0001189a;
            bVar6 = true;
          }
          else {
LAB_0001189a:
            bVar6 = false;
          }
          if (bVar6) {
            *(undefined1 *)(unaff_A5 + -0x13fa) = 0xff;
            *(undefined4 *)((int)piVar5 + -4) = 0x118b2;
            mac_CODE1_5d58();
          }
        }
      }
      if ((*(char *)(unaff_A5 + -0x1424) < '\x03') && (*(char *)(unaff_A5 + -0x1490) != '\0')) {
        bVar6 = true;
      }
      else {
        bVar6 = false;
      }
      if (bVar6) {
        *(undefined4 *)((int)piVar5 + -4) = *(undefined4 *)(unaff_A5 + -0x147a);
        *(undefined2 *)((int)piVar5 + -6) = 2;
        *(undefined2 *)((int)piVar5 + -8) = 2;
        *(undefined4 *)((int)piVar5 + -0xc) = 0x118f0;
        mac_CODE1_0138();
        *(undefined4 *)((int)piVar5 + -0xc) = 0x11900;
        mac_CODE1_0178();
        *(undefined4 *)((int)piVar5 + -0xc) = 0x11914;
        mac_CODE1_0138();
        *(undefined4 *)((int)piVar5 + -0xc) = 0x1192a;
        mac_CODE1_0178();
        *(undefined4 *)((int)piVar5 + -0xc) = 0x11938;
        mac_CODE1_462c();
        *(undefined2 *)((int)piVar5 + -10) = 1;
        puVar3 = (undefined2 *)((int)piVar5 + -0xc);
        piVar5 = (int *)((int)piVar5 + -0xc);
        *puVar3 = 1;
      }
      if ((*(char *)(unaff_A5 + -0x1424) < '\x06') && (*(char *)(unaff_A5 + -0x1490) == '\0')) {
        bVar6 = true;
      }
      else {
        bVar6 = false;
      }
      if (bVar6) {
        *(undefined4 *)((int)piVar5 + -4) = 0x11970;
        mac_CODE1_0138();
        *(undefined4 *)((int)piVar5 + -4) = 0x11980;
        mac_CODE1_0178();
        bVar6 = *(short *)(unaff_D2 + 0x390) / 5000 == extraout_D1_04;
        if (bVar6) {
          *(undefined4 *)((int)piVar5 + -4) = 0x119a6;
          mac_CODE1_0138();
          *(undefined4 *)((int)piVar5 + -4) = 0x119b6;
          mac_CODE1_0178();
          bVar6 = *(short *)(unaff_D2 + 0x392) / 5000 == extraout_D1_05;
        }
        if (bVar6) {
          *(undefined4 *)((int)piVar5 + -4) = *(undefined4 *)(unaff_A5 + -0x148a);
          *(undefined2 *)((int)piVar5 + -6) = 2;
          *(undefined2 *)((int)piVar5 + -8) = 2;
          *(undefined4 *)((int)piVar5 + -0xc) = 0x119ee;
          mac_CODE1_0138();
          *(undefined4 *)((int)piVar5 + -0xc) = 0x119fe;
          mac_CODE1_0178();
          *(undefined4 *)((int)piVar5 + -0xc) = 0x11a12;
          mac_CODE1_0138();
          *(undefined4 *)((int)piVar5 + -0xc) = 0x11a28;
          mac_CODE1_0178();
          *(undefined4 *)((int)piVar5 + -0xc) = 0x11a30;
          mac_CODE1_462c();
          *(undefined2 *)((int)piVar5 + -10) = 1;
          puVar4 = (undefined2 *)((int)piVar5 + -0xc);
          piVar5 = (int *)((int)piVar5 + -0xc);
          *puVar4 = 1;
        }
      }
    }
    else {
      *(undefined4 *)((int)piVar5 + -4) = 0x11a50;
      iVar2 = local_18;
      mac_CODE1_0138();
      if (*(int *)(extraout_D1_06 + iVar2 + 0x4a) != -32000) {
        *(undefined4 *)((int)piVar5 + -4) = 0x11a70;
        iVar2 = local_18;
        mac_CODE1_0138();
        piVar1 = (int *)(extraout_D1_07 + iVar2 + 0x4a);
        *piVar1 = *piVar1 - *(int *)(unaff_A5 + -0x250);
      }
    }
    local_1c = local_1c + 1;
  } while( true );
}


/* CODE segment address 00011a84 */

void mac_CODE1_1a84(void)

{
  mac_CODE1_01ee();
  mac_CODE1_020a();
  return;
}


/* CODE segment address 00011af0 */

void mac_CODE1_1af0(void)

{
  int extraout_D1;
  int unaff_A5;
  
  mac_CODE1_0138();
  mac_CODE1_0178();
  mac_CODE1_1fb4(*(undefined4 *)(unaff_A5 + -0x147e),extraout_D1 + 0x10e);
  return;
}


/* CODE segment address 00011b50 */

void mac_CODE1_1b50(void)

{
  return;
}


/* CODE segment address 00011b74 */

void mac_CODE1_1b74(void)

{
  int in_D0;
  undefined4 uVar1;
  char in_D1b;
  int extraout_D1;
  int iVar2;
  int unaff_A5;
  
  iVar2 = in_D0;
  mac_CODE1_015e();
  iVar2 = extraout_D1 + iVar2;
  *(undefined1 *)(iVar2 + 0xe4) = 0xff;
  *(undefined4 *)(iVar2 + 0xf6) = *(undefined4 *)(in_D0 + 900);
  *(undefined4 *)(iVar2 + 0xfa) = *(undefined4 *)(in_D0 + 0x388);
  *(undefined2 *)(iVar2 + 0xe6) = *(undefined2 *)(in_D0 + 0x390);
  *(undefined2 *)(iVar2 + 0xe8) = *(undefined2 *)(in_D0 + 0x392);
  if (in_D1b < '\a') {
    *(undefined4 *)(iVar2 + 0xee) = *(undefined4 *)(in_D0 + 0x2fe);
  }
  else {
    uVar1 = mac_CODE1_0178(unaff_A5 + -0x14e0,iVar2 + 0xfe);
    *(undefined4 *)(iVar2 + 0xee) = uVar1;
  }
  *(int *)(iVar2 + 0xf2) = (short)*(char *)(unaff_A5 + -0x21d) * 0x546;
  *(int *)(in_D0 + 0xe0) = *(int *)(in_D0 + 0xe0) + -1;
  mac_CODE1_1c68();
  return;
}


/* CODE segment address 00011c68 */

void mac_CODE1_1c68(void)

{
  int in_D0;
  int unaff_A5;
  
  mac_CODE1_2ed8(*(undefined2 *)(in_D0 + 0x1a8),*(undefined2 *)(in_D0 + 0x1aa),in_D0 + 0x1bc,
                 *(undefined4 *)(unaff_A5 + -0x147e));
  mac_CODE1_4652(0xc);
  return;
}


/* CODE segment address 00011cc6 */

void mac_CODE1_1cc6(void)

{
  return;
}


/* CODE segment address 00011d10 */

void mac_CODE1_1d10(void)

{
  char *in_D0;
  int extraout_D1;
  int extraout_D1_00;
  int extraout_D1_01;
  int extraout_D1_02;
  int extraout_D1_03;
  int extraout_D1_04;
  int extraout_D1_05;
  char *pcVar1;
  int unaff_A5;
  undefined4 *puVar2;
  undefined1 *puVar3;
  undefined1 *puVar4;
  int *piVar5;
  int *piVar6;
  undefined4 local_1e [2];
  int local_14;
  char *local_10;
  
  local_1e[0] = *(undefined4 *)(unaff_A5 + -0x147e);
  puVar2 = local_1e;
  local_10 = in_D0;
  for (local_14 = 1; local_14 < 0xb; local_14 = local_14 + 1) {
    *(undefined4 *)((int)puVar2 + -4) = 0x11d58;
    pcVar1 = local_10;
    mac_CODE1_0138();
    if (*(int *)(pcVar1 + extraout_D1 + 0x14) < 1) {
      *(undefined4 *)((int)puVar2 + -4) = 0x11d9a;
      pcVar1 = local_10;
      mac_CODE1_0138();
      *(undefined2 *)((int)puVar2 + -2) = *(undefined2 *)(pcVar1 + extraout_D1_01 + 0x2a);
      *(undefined4 *)((int)puVar2 + -6) = 0x11db2;
      pcVar1 = local_10;
      mac_CODE1_0138();
      puVar3 = (undefined1 *)((int)puVar2 + -4);
      puVar4 = (undefined1 *)((int)puVar2 + -4);
      *(undefined2 *)((int)puVar2 + -4) = *(undefined2 *)(pcVar1 + extraout_D1_02 + 0x28);
      *(undefined4 *)((int)puVar2 + -8) = 0x11dcc;
      pcVar1 = local_10;
      mac_CODE1_0138();
      if (pcVar1[extraout_D1_03 + 7] == '\0') {
        *(undefined4 *)((int)puVar2 + -8) = 0x11e30;
        mac_CODE1_2ed8();
        *(undefined4 *)((int)puVar2 + -8) = 0x11e3a;
        mac_CODE1_4652();
      }
      else {
        if (local_14 == 10) {
          *(undefined4 *)((int)puVar2 + -8) = 0x11df4;
          pcVar1 = local_10;
          mac_CODE1_0138();
          *(short *)((int)puVar2 + -6) = *(short *)(pcVar1 + extraout_D1_04 + 0x2a) + 4;
          *(undefined4 *)((int)puVar2 + -10) = 0x11e10;
          pcVar1 = local_10;
          mac_CODE1_0138();
          puVar3 = (undefined1 *)((int)puVar2 + -8);
          *(undefined2 *)((int)puVar2 + -8) = *(undefined2 *)(pcVar1 + extraout_D1_05 + 0x28);
        }
        puVar4 = puVar3 + -2;
        *(undefined2 *)(puVar3 + -2) = 0x4d;
      }
    }
    else {
      *(undefined4 *)((int)puVar2 + -4) = 0x11d74;
      pcVar1 = local_10;
      mac_CODE1_0138();
      *(char **)((int)puVar2 + -4) = pcVar1 + extraout_D1_00 + 0x20;
      puVar4 = (undefined1 *)((int)puVar2 + -8);
      *(int *)((int)puVar2 + -8) = unaff_A5 + -0x14e0;
    }
    puVar2 = (undefined4 *)puVar4;
  }
  if (*local_10 != '\0') {
    *(char **)((int)puVar2 + -4) = local_10 + 0x1ac;
    piVar5 = (int *)((int)puVar2 + -8);
    puVar2 = (undefined4 *)((int)puVar2 + -8);
    *piVar5 = unaff_A5 + -0x14e0;
  }
  if (local_10[1] != '\0') {
    *(char **)((int)puVar2 + -4) = local_10 + 0x1b4;
    piVar6 = (int *)((int)puVar2 + -8);
    puVar2 = (undefined4 *)((int)puVar2 + -8);
    *piVar6 = unaff_A5 + -0x14e0;
  }
  *(undefined4 *)((int)puVar2 + -4) = 0x11e80;
  mac_CODE1_1c68();
  return;
}


/* CODE segment address 00011e86 */

void mac_CODE1_1e86(void)

{
  return;
}


/* CODE segment address 00011ecc */

void mac_CODE1_1ecc(void)

{
  char *in_D0;
  
  if (*in_D0 == -1) {
    if (in_D0[1] == '\0') {
      in_D0[1] = -1;
    }
  }
  else if ((*in_D0 == '\x01') && (in_D0[1] != '\0')) {
    in_D0[1] = '\0';
  }
  return;
}


/* CODE segment address 00011f42 */

void mac_CODE1_1f42(void)

{
  int in_D0;
  int unaff_A5;
  undefined1 *puVar1;
  int *piVar2;
  int aiStack_20 [2];
  undefined1 local_18 [4];
  int local_14;
  
  puVar1 = local_18;
  for (local_14 = 0; local_14 < 3; local_14 = local_14 + 1) {
    *(int *)(puVar1 + -4) = local_14 * 8 + in_D0;
    piVar2 = (int *)(puVar1 + -8);
    puVar1 = puVar1 + -8;
    *piVar2 = unaff_A5 + -0x14d0;
  }
  *(uint *)(puVar1 + -4) = (uint)*(byte *)(in_D0 + 0x20) * 8 + in_D0;
  *(int *)(puVar1 + -8) = unaff_A5 + -0x14e0;
  return;
}


/* CODE segment address 00011fb4 */

void mac_CODE1_1fb4(void)

{
  short in_D0w;
  short extraout_D1w;
  
  mac_CODE1_2020();
  mac_CODE1_0138();
  mac_CODE1_0178();
  mac_CODE1_2020(extraout_D1w + in_D0w);
  mac_CODE1_0138();
  mac_CODE1_0178();
  return;
}


/* CODE segment address 00012020 */

undefined4 mac_CODE1_2020(void)

{
  short in_D0w;
  short sVar1;
  short sVar2;
  short local_14;
  
  sVar1 = (short)(in_D0w + 0x168) % 0x168;
  sVar2 = sVar1 / 0x5a;
  if (sVar2 == 0) {
    local_14 = *(short *)(&DAT_00015f54 + (short)(sVar1 << 1));
  }
  else if (sVar2 == 1) {
    local_14 = *(short *)(&DAT_00015f54 + (short)((0xb4 - sVar1) * 2));
  }
  else if (sVar2 == 2) {
    local_14 = -*(short *)(&DAT_00015f54 + (short)((sVar1 + -0xb4) * 2));
  }
  else if (sVar2 == 3) {
    local_14 = -*(short *)(&DAT_00015f54 + (short)((0x168 - sVar1) * 2));
  }
  return CONCAT22(sVar1 % 0x5a,local_14);
}


/* CODE segment address 000120de */

void mac_CODE1_20de(void)

{
  bool bVar1;
  int in_D0;
  undefined4 uVar2;
  int iVar3;
  int extraout_D1;
  int *piVar4;
  int unaff_A5;
  undefined4 local_18;
  
  *(undefined4 *)(unaff_A5 + -0x240) = 0;
  iVar3 = *(int *)(unaff_A5 + -0x240) - *(int *)(unaff_A5 + -0x23c);
  *(int *)(unaff_A5 + -0x244) = iVar3;
  *(int *)(unaff_A5 + -0x244) = iVar3;
  if (*(int *)(unaff_A5 + -0x244) < 0x15) {
    uVar2 = *(undefined4 *)(unaff_A5 + -0x244);
  }
  else {
    uVar2 = 0x14;
  }
  *(undefined4 *)(unaff_A5 + -0x244) = uVar2;
  *(undefined4 *)(unaff_A5 + -0x23c) = *(undefined4 *)(unaff_A5 + -0x240);
  if (*(char *)(unaff_A5 + -0x141e) == '\0') {
    uVar2 = *(undefined4 *)(unaff_A5 + -0x148e);
    piVar4 = (int *)(in_D0 + 0x41c);
    if ((*(int *)(in_D0 + 0x3a4) < 0x11f9) || (*(char *)(in_D0 + 0x424) != -1)) {
      bVar1 = false;
    }
    else {
      bVar1 = true;
    }
    if (bVar1) {
      mac_CODE1_22b2(uVar2);
      *(undefined1 *)(in_D0 + 0x424) = 0;
    }
    if ((*(int *)(in_D0 + 0x3a4) < 0x11f8) && (*(char *)(in_D0 + 0x424) == '\0')) {
      bVar1 = true;
    }
    else {
      bVar1 = false;
    }
    if (bVar1) {
      *(undefined1 *)(in_D0 + 0x424) = 0xff;
      mac_CODE1_22b2(uVar2);
    }
    if (*(char *)(in_D0 + 0x424) == -1) {
      *piVar4 = *(int *)(unaff_A5 + -0x244) + *piVar4;
      iVar3 = mac_CODE1_0178();
      *piVar4 = iVar3;
      if (*piVar4 != *(int *)(in_D0 + 0x420)) {
        mac_CODE1_1fb4();
        mac_CODE1_1fb4();
        for (local_18 = 0; local_18 <= (short)*(char *)(in_D0 + 0x5c2); local_18 = local_18 + 1) {
          iVar3 = in_D0;
          mac_CODE1_0138();
          if ('\0' < *(char *)(extraout_D1 + iVar3 + 0x5e7)) {
            mac_CODE1_0138();
            mac_CODE1_23ec();
          }
        }
        *(int *)(in_D0 + 0x420) = *piVar4;
      }
    }
  }
  return;
}


/* CODE segment address 000122b2 */

void mac_CODE1_22b2(void)

{
  short *psVar1;
  short sVar2;
  char *pcVar3;
  int in_D0;
  int extraout_D1;
  int extraout_D1_00;
  int iVar4;
  int unaff_A5;
  bool bVar5;
  bool bVar6;
  undefined4 local_18;
  
  bVar5 = *(char *)(in_D0 + 0x424) == -1;
  if (bVar5) {
    bVar5 = *(char *)(unaff_A5 + -0x141e) == '\0';
  }
  if (bVar5) {
    mac_CODE1_1fb4();
    for (local_18 = 0; local_18 <= (short)*(char *)(in_D0 + 0x5c2); local_18 = local_18 + 1) {
      iVar4 = in_D0;
      mac_CODE1_0138();
      psVar1 = (short *)(extraout_D1 + iVar4 + 0x6ae);
      bVar5 = *psVar1 < 0;
      sVar2 = *psVar1;
      bVar6 = sVar2 == 0;
      if (0 < sVar2) {
        iVar4 = in_D0;
        mac_CODE1_0138();
        pcVar3 = (char *)(extraout_D1_00 + iVar4 + 0x5e7);
        bVar5 = *pcVar3 < '\0';
        bVar6 = *pcVar3 == '\0';
      }
      if (!bVar6 && !bVar5) {
        mac_CODE1_0138();
        mac_CODE1_0138();
        mac_CODE1_462c();
      }
    }
  }
  if (*(char *)(unaff_A5 + -0x141c) == '\0') {
    mac_CODE1_2d82();
  }
  if (*(char *)(unaff_A5 + -0x141d) == '\0') {
    mac_CODE1_2d82();
  }
  if (*(char *)(unaff_A5 + -0x141b) == '\0') {
    mac_CODE1_2d82();
  }
  return;
}


/* CODE segment address 000123ec */

void mac_CODE1_23ec(void)

{
  bool bVar1;
  int in_D0;
  int iVar2;
  undefined2 uVar3;
  short sVar4;
  short sVar5;
  int in_D1;
  short extraout_D1w;
  short extraout_D1w_00;
  int unaff_A5;
  
  if ((0 < *(short *)(in_D0 + 0xe6)) &&
     (*(short *)(in_D0 + 0xe6) = *(short *)(in_D0 + 0xe6) - *(short *)(unaff_A5 + -0x242),
     *(short *)(in_D0 + 0xe6) < 1)) {
    mac_CODE1_462c();
  }
  iVar2 = mac_CODE1_312c();
  if (iVar2 < 0xdac) {
    uVar3 = mac_CODE1_4158();
    mac_CODE1_0178();
    sVar4 = mac_CODE1_0178();
    if (*(int *)(in_D1 + 0x32a) < *(int *)(in_D1 + 0x32e)) {
      sVar5 = (short)*(undefined4 *)(in_D1 + 0x32e) + -0x168;
    }
    else {
      sVar5 = *(short *)(in_D1 + 0x330);
    }
    sVar4 = (short)(sVar4 + 0x10e) % 0x168;
    if ((*(int *)(in_D1 + 0x32a) < (int)sVar4) || (sVar4 <= sVar5)) {
      bVar1 = false;
    }
    else {
      bVar1 = true;
    }
    if ((bVar1) && (*(short *)(in_D0 + 0xe6) < 1)) {
      bVar1 = true;
    }
    else {
      bVar1 = false;
    }
    if (bVar1) {
      mac_CODE1_2020(sVar5,sVar4,uVar3);
      mac_CODE1_0138();
      mac_CODE1_0178();
      *(short *)(in_D0 + 0xe2) = extraout_D1w + 0x35;
      mac_CODE1_2020();
      mac_CODE1_0138();
      mac_CODE1_0178();
      *(short *)(in_D0 + 0xe4) = extraout_D1w_00 + 0x37;
      *(undefined2 *)(in_D0 + 0xe6) = 0x6e;
      mac_CODE1_462c();
      mac_CODE1_026a();
    }
  }
  return;
}


/* CODE segment address 000125f0 */

uint mac_CODE1_25f0(void)

{
  uint uVar1;
  int unaff_A5;
  bool bVar2;
  byte bStack_38;
  ushort local_2c;
  undefined4 local_2a;
  ushort local_1e;
  undefined1 local_1c [8];
  ushort local_14;
  undefined1 local_12;
  
  bStack_38 = (byte)((uint)&local_2c >> 0x18);
  bVar2 = bStack_38 == 0;
  if (!bVar2) {
    if ((*(int *)(unaff_A5 + -600) == 0) || (**(int **)(unaff_A5 + -0x254) < 0x14a3)) {
      bStack_38 = 1;
    }
    else {
      bStack_38 = 0;
    }
    bVar2 = bStack_38 == 0;
  }
  uVar1 = (uint)bStack_38;
  if (!bVar2) {
    uVar1 = (uint)local_2c;
    if ((local_2c == 5) || (local_2c == 3)) {
      local_12 = (undefined1)local_2a;
      uVar1 = 0;
      if ((local_1e & 0x100) == 0) {
        if (*(char *)(unaff_A5 + -0x1427) == '\0') {
          uVar1 = (*(code *)(unaff_A5 + 0x45a))
                            ((short)((uint)*(undefined4 *)(unaff_A5 + -0x147e) >> 0x10),
                             (char)*(undefined4 *)(unaff_A5 + -0x147e),(short)&local_2c,0xffff);
        }
      }
      else {
        uVar1 = (*(code *)(unaff_A5 + 0x382))(0);
      }
    }
    else if (local_2c == 1) {
      local_14 = (ushort)((uint)local_1c >> 0x10);
      uVar1 = (uint)local_14;
      if (local_14 == 1) {
        uVar1 = (*(code *)(unaff_A5 + 0x382))(0,0,(short)local_1c);
      }
      else if (((local_14 != 2) && (local_14 == 3)) && (*(char *)(unaff_A5 + -0x1427) == '\0')) {
        uVar1 = (*(code *)(unaff_A5 + 0x43a))();
      }
    }
    else if (local_2c == 6) {
      if (local_2a == *(int *)(unaff_A5 + -0x148e)) {
        uVar1 = (*(code *)(unaff_A5 + 0x3f2))();
      }
      else {
        uVar1 = (*(code *)(unaff_A5 + 0x3f2))();
      }
      if ((int)uVar1 < 10000) {
        uVar1 = 0;
      }
    }
  }
  return uVar1;
}


/* CODE segment address 000127b4 */

void mac_CODE1_27b4(void)

{
  int in_D0;
  int iVar1;
  int extraout_D1;
  short extraout_D1w;
  undefined2 extraout_D1w_00;
  int unaff_A5;
  undefined2 *puVar2;
  undefined2 *puVar3;
  int *piVar4;
  undefined1 *puVar5;
  bool bVar6;
  undefined2 uStack_22;
  undefined2 local_20;
  char cStack_1e;
  undefined1 uStack_1d;
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  
  local_20 = 0;
  cStack_1e = '\0';
  uStack_1d = 0;
  local_18 = 0;
  *(undefined4 *)(unaff_A5 + -0x248) = 0;
  puVar2 = &uStack_22;
  local_10 = in_D0;
  do {
    while (*(char *)(unaff_A5 + -0x1421) != '\x03') {
      if ((*(char *)(unaff_A5 + -0x1421) != '\x01') && (*(char *)(unaff_A5 + -0x1421) == '\0')) {
        *(undefined4 *)((int)puVar2 + -4) = 0x12aa2;
        (*(code *)(unaff_A5 + 0x44a))();
        *(int *)((int)puVar2 + -4) = unaff_A5 + 0x44a;
        *(undefined4 *)((int)puVar2 + -8) = 0x12ab0;
        cStack_1e = (*(code *)(unaff_A5 + 0x362))();
        *(int *)((int)puVar2 + -8) = unaff_A5 + 0x362;
        if (cStack_1e == '\0') {
          *(undefined4 *)((int)puVar2 + -0xc) = 0x12b10;
          (*(code *)(unaff_A5 + 0x35a))();
          puVar2 = (undefined2 *)((int)puVar2 + -8);
        }
        else {
          *(undefined1 *)(unaff_A5 + -0x1421) = 3;
          *(undefined4 *)((int)puVar2 + -0xc) = 0x12ad0;
          (*(code *)(unaff_A5 + 0x3ea))();
          *(int *)((int)puVar2 + -0xc) = unaff_A5 + 0x3ea;
          *(undefined4 *)(unaff_A5 + -0x146e) = 0;
          *(undefined4 *)((int)puVar2 + -0x10) = 0x12ae2;
          (*(code *)(unaff_A5 + 0x412))();
          *(int *)((int)puVar2 + -0x10) = unaff_A5 + 0x412;
          *(undefined4 *)((int)puVar2 + -0x14) = 0x12af8;
          mac_CODE1_1c68();
          *(undefined4 *)((int)puVar2 + -0x14) = 0x12b08;
          mac_CODE1_354c();
          puVar2 = (undefined2 *)((int)puVar2 + -0x10);
        }
      }
    }
    *(undefined4 *)((int)puVar2 + -4) = 0;
    local_14 = *(int *)((int)puVar2 + -4);
    *(int *)(unaff_A5 + -0x250) = local_14 - local_18;
    if (*(int *)(unaff_A5 + -0x250) < 0x15) {
      *(undefined4 *)((int)puVar2 + -4) = 0x12816;
      mac_CODE1_0138();
      iVar1 = extraout_D1;
    }
    else {
      iVar1 = (short)*(char *)(unaff_A5 + -0x1425) * 0x14;
    }
    *(int *)(unaff_A5 + -0x250) = iVar1;
    local_18 = local_14;
    *(int *)(unaff_A5 + -0x1446) = *(int *)(unaff_A5 + -0x1446) - *(int *)(unaff_A5 + -0x250);
    *(int *)(unaff_A5 + -0x143e) = *(int *)(unaff_A5 + -0x143e) - *(int *)(unaff_A5 + -0x250);
    *(int *)(unaff_A5 + -0x1442) = *(int *)(unaff_A5 + -0x1442) - *(int *)(unaff_A5 + -0x250);
    if ((*(char *)(local_10 + 0x5c1) < '\x0f') || (*(char *)(local_10 + 0x5bd) != '\0')) {
      bVar6 = false;
    }
    else {
      bVar6 = true;
    }
    if ((bVar6) && (*(char *)(unaff_A5 + -0x1427) == '\0')) {
      bVar6 = true;
    }
    else {
      bVar6 = false;
    }
    if (bVar6) {
      local_1c = *(int *)(unaff_A5 + -0x1412);
      *(int *)(unaff_A5 + -0x1412) = *(int *)(unaff_A5 + -0x250) + *(int *)(unaff_A5 + -0x1412);
      if (((short)*(char *)(local_10 + 0x5c1) * 0xe10 < local_1c) ||
         (*(int *)(unaff_A5 + -0x1412) <= (short)*(char *)(local_10 + 0x5c1) * 0xe10)) {
        bVar6 = false;
      }
      else {
        bVar6 = true;
      }
      if (bVar6) {
        *(undefined4 *)((int)puVar2 + -4) = 0x128be;
        mac_CODE1_5d58();
        *(undefined4 *)((int)puVar2 + -4) = *(undefined4 *)(unaff_A5 + -0x15f0);
        puVar3 = (undefined2 *)((int)puVar2 + -6);
        puVar2 = (undefined2 *)((int)puVar2 + -6);
        *puVar3 = 4;
      }
    }
    bVar6 = (int)(short)*(char *)(local_10 + 0x5c0) ==
            (int)(short)(*(short *)(local_10 + 0x482) / 5000 + 1) +
            (short)(3 - *(short *)(local_10 + 0x484) / 5000) * 5;
    if (bVar6) {
      bVar6 = *(char *)(local_10 + 0x5be) == '\x02';
    }
    puVar5 = (undefined1 *)puVar2;
    if (bVar6) {
      if ((*(int *)(local_10 + 0x3a4) < 0x5dc) && (*(char *)(unaff_A5 + -0x13fa) == '\0')) {
        bVar6 = true;
      }
      else {
        bVar6 = false;
      }
      if (bVar6) {
        if ((*(char *)(local_10 + 0x5c1) < '\x0f') ||
           (iVar1 = (short)*(char *)(local_10 + 0x5c1) * 0xe10,
           iVar1 - *(int *)(unaff_A5 + -0x1412) != 0 && *(int *)(unaff_A5 + -0x1412) <= iVar1)) {
          bVar6 = true;
        }
        else {
          bVar6 = false;
        }
        if (bVar6) {
          *(undefined2 **)((int)puVar2 + -4) = &uStack_22;
          *(undefined4 *)((int)puVar2 + -8) = 0x12978;
          mac_CODE1_0178();
          *(short *)((int)puVar2 + -6) = extraout_D1w + 0x12;
          *(undefined4 *)((int)puVar2 + -10) = 0x12992;
          mac_CODE1_0178();
          *(undefined2 *)((int)puVar2 + -8) = extraout_D1w_00;
          *(undefined1 *)((int)puVar2 + -10) = 0;
          *(uint *)((int)puVar2 + -0xe) = CONCAT22(uStack_22,local_20);
          *(undefined4 *)((int)puVar2 + -0x12) = *(undefined4 *)(unaff_A5 + -0x1510);
          puVar5 = (undefined1 *)((int)puVar2 + -0x10);
          if (*(char *)((int)puVar2 + -0x12) != '\0') {
            *(undefined1 *)(unaff_A5 + -0x13fa) = 0xff;
            *(undefined4 *)((int)puVar2 + -0x14) = 0x129ba;
            mac_CODE1_5d58();
            puVar5 = (undefined1 *)((int)puVar2 + -0x10);
          }
        }
      }
    }
    if ((*(char *)(unaff_A5 + -0x13fa) == '\0') || (*(char *)(local_10 + 0x5bd) != '\0')) {
      bVar6 = false;
    }
    else {
      bVar6 = true;
    }
    if (bVar6) {
      local_1c = (int)(short)(*(short *)(local_10 + 0x482) / 5000 + 1) +
                 (short)(3 - *(short *)(local_10 + 0x484) / 5000) * 5;
      bVar6 = local_1c == 1 || local_1c == 2;
      if (local_1c != 1 && local_1c != 2) {
        bVar6 = local_1c == 6;
      }
      if (!bVar6) {
        bVar6 = local_1c == 7;
      }
      if (bVar6) {
        iVar1 = (short)*(char *)(local_10 + 0x5c1) * 0xe10;
        if ((iVar1 - *(int *)(unaff_A5 + -0x1412) == 0 || iVar1 < *(int *)(unaff_A5 + -0x1412)) &&
           ('\x0e' < *(char *)(local_10 + 0x5c1))) {
          bVar6 = false;
        }
        else {
          bVar6 = true;
        }
        if (!bVar6) goto LAB_00012a64;
        bVar6 = true;
      }
      else {
LAB_00012a64:
        bVar6 = false;
      }
      if (bVar6) {
        *(undefined4 *)(puVar5 + -4) = 0x12a74;
        (*(code *)(unaff_A5 + 0x3e2))();
        piVar4 = (int *)(puVar5 + -4);
        puVar5 = puVar5 + -4;
        *piVar4 = unaff_A5 + 0x3e2;
      }
    }
    *(undefined4 *)(puVar5 + -4) = 0x12a82;
    mac_CODE1_25f0();
    *(undefined4 *)(puVar5 + -4) = 0x12a8a;
    mac_CODE1_0776();
    puVar2 = (undefined2 *)puVar5;
  } while( true );
}


/* CODE segment address 00012b32 */

void mac_CODE1_2b32(void)

{
  return;
}


/* CODE segment address 00012b3a */

void mac_CODE1_2b3a(void)

{
  int unaff_A5;
  
  if (*(char *)(unaff_A5 + -0x141c) == '\0') {
    mac_CODE1_2c5a();
    mac_CODE1_2bf2();
  }
  if (*(char *)(unaff_A5 + -0x141d) == '\0') {
    mac_CODE1_2c5a();
    mac_CODE1_2bf2();
  }
  if (*(char *)(unaff_A5 + -0x141b) == '\0') {
    mac_CODE1_2c5a();
    mac_CODE1_2bf2();
  }
  mac_CODE1_2d1e();
  mac_CODE1_2d1e();
  mac_CODE1_1064();
  return;
}


/* CODE segment address 00012bf2 */

void mac_CODE1_2bf2(void)

{
  int in_D0;
  int extraout_D1;
  int extraout_D1_00;
  int unaff_A5;
  
  mac_CODE1_0178();
  mac_CODE1_0178();
  if (extraout_D1_00 != extraout_D1) {
    mac_CODE1_2d82(in_D0 + 0x1c,*(undefined4 *)(unaff_A5 + -0x148e));
    *(undefined4 *)(in_D0 + 4) = *(undefined4 *)(in_D0 + 0x10);
  }
  return;
}


/* CODE segment address 00012c5a */

void mac_CODE1_2c5a(void)

{
  undefined4 *in_D0;
  int extraout_D1;
  int extraout_D1_00;
  int unaff_A5;
  
  mac_CODE1_0138();
  mac_CODE1_0178();
  mac_CODE1_0138();
  mac_CODE1_0178();
  if (extraout_D1 + 0x10e != extraout_D1_00 + 0x10e) {
    mac_CODE1_1fb4(*(undefined4 *)(unaff_A5 + -0x147e));
    mac_CODE1_1fb4();
    *in_D0 = in_D0[4];
  }
  return;
}


/* CODE segment address 00012d1e */

void mac_CODE1_2d1e(void)

{
  undefined4 *in_D0;
  int extraout_D1;
  int extraout_D1_00;
  int unaff_A5;
  
  mac_CODE1_0178();
  mac_CODE1_0178();
  if (extraout_D1_00 != extraout_D1) {
    mac_CODE1_2dd2(in_D0 + 3,*(undefined4 *)(unaff_A5 + -0x147e));
    in_D0[1] = *in_D0;
  }
  return;
}


/* CODE segment address 00012d82 */

void mac_CODE1_2d82(void)

{
  int in_D0;
  int unaff_A5;
  
  mac_CODE1_0178(*(undefined2 *)(in_D0 + 0x18),*(undefined2 *)(in_D0 + 0x1a),
                 *(undefined4 *)(unaff_A5 + -0x148e));
  mac_CODE1_2ed8();
  mac_CODE1_4652();
  return;
}


/* CODE segment address 00012dd2 */

void mac_CODE1_2dd2(void)

{
  int in_D0;
  int unaff_A5;
  
  mac_CODE1_0178(*(undefined2 *)(in_D0 + 0x1c),*(undefined2 *)(in_D0 + 0x1e),
                 *(undefined4 *)(unaff_A5 + -0x147e));
  mac_CODE1_2ed8();
  mac_CODE1_4652();
  return;
}


/* CODE segment address 00012e5a */

void mac_CODE1_2e5a(void)

{
  undefined1 uVar1;
  int in_D0;
  undefined4 local_1c;
  undefined4 local_18;
  
  local_18 = 0;
  local_1c = mac_CODE1_5da6();
  for (; local_1c = local_1c + -1, local_18 < local_1c; local_18 = local_18 + 1) {
    uVar1 = *(undefined1 *)(local_18 + in_D0);
    *(undefined1 *)(local_18 + in_D0) = *(undefined1 *)(local_1c + in_D0);
    *(undefined1 *)(local_1c + in_D0) = uVar1;
  }
  return;
}


/* CODE segment address 00012ed8 */

void mac_CODE1_2ed8(void)

{
  int iVar1;
  int in_D0;
  char cVar2;
  int in_D1;
  int extraout_D1;
  int local_18;
  
  local_18 = 0;
  iVar1 = local_18;
  do {
    local_18 = iVar1;
    cVar2 = mac_CODE1_0178();
    *(char *)(local_18 + in_D1) = cVar2 + '0';
    mac_CODE1_0178();
    iVar1 = local_18 + 1;
  } while (0 < extraout_D1);
  if (in_D0 < 0) {
    *(undefined1 *)(local_18 + 1 + in_D1) = 0x2d;
    iVar1 = local_18 + 2;
  }
  local_18 = iVar1;
  *(undefined1 *)(local_18 + in_D1) = 0;
  mac_CODE1_2e5a();
  return;
}


/* CODE segment address 00012f72 */

void mac_CODE1_2f72(void)

{
  bool bVar1;
  int in_D0;
  int unaff_A5;
  int iVar2;
  undefined1 auStack_1c [8];
  int local_14;
  
  local_14 = in_D0 + 0xf2;
  if ((*(char *)(in_D0 + 0x40e) == '\0') || (*(char *)(unaff_A5 + -0x1420) != '\0')) {
    bVar1 = false;
  }
  else {
    bVar1 = true;
  }
  if (bVar1) {
    if (*(char *)(unaff_A5 + -0x1428) == '\0') {
      iVar2 = unaff_A5 + -0x14e0;
    }
    else {
      iVar2 = unaff_A5 + -0x14d0;
    }
    mac_CODE1_3302(iVar2,auStack_1c,*(undefined2 *)(unaff_A5 + -0x142c),0x1fc,0,0,auStack_1c,
                   *(undefined4 *)(unaff_A5 + -0x1482));
    mac_CODE1_5cac();
  }
  return;
}


/* CODE segment address 0001300e */

void mac_CODE1_300e(void)

{
  int in_D0;
  int unaff_A5;
  
  mac_CODE1_3168(*(undefined4 *)(unaff_A5 + -0x147e));
  if (*(char *)(unaff_A5 + -0x141c) == '\0') {
    mac_CODE1_1af0();
  }
  if (*(char *)(unaff_A5 + -0x141d) == '\0') {
    mac_CODE1_1af0();
  }
  if (*(char *)(unaff_A5 + -0x141b) == '\0') {
    mac_CODE1_1af0();
  }
  mac_CODE1_2dd2();
  mac_CODE1_2dd2();
  mac_CODE1_1f42();
  mac_CODE1_32ac();
  *(undefined1 *)(in_D0 + 0x3b7) = 0;
  mac_CODE1_1ecc();
  *(undefined1 *)(in_D0 + 0x3c1) = 0;
  mac_CODE1_1ecc();
  mac_CODE1_1e86();
  mac_CODE1_1cc6();
  mac_CODE1_1d10();
  mac_CODE1_10d6();
  return;
}


/* CODE segment address 0001312c */

void mac_CODE1_312c(void)

{
  mac_CODE1_41aa();
  return;
}


/* CODE segment address 00013168 */

void mac_CODE1_3168(void)

{
  char cVar1;
  char *in_D0;
  int unaff_A5;
  int *piVar2;
  int *piVar3;
  int *piVar4;
  undefined1 *puVar5;
  bool bVar6;
  int aiStack_5c [14];
  undefined1 auStack_24 [16];
  undefined1 local_14 [4];
  char *local_10;
  
  puVar5 = local_14;
  cVar1 = *in_D0;
  if (cVar1 == -1) {
    puVar5 = auStack_24;
  }
  else if (cVar1 == '\x01') {
    puVar5 = auStack_24;
  }
  else if (cVar1 == '\0') {
    puVar5 = auStack_24;
  }
  cVar1 = in_D0[1];
  local_10 = in_D0;
  if (cVar1 == -1) {
    *(undefined4 *)(puVar5 + -4) = *(undefined4 *)(unaff_A5 + -0x1500);
    *(int *)(puVar5 + -8) = unaff_A5 + -0x14e0;
    *(undefined4 *)(puVar5 + -0xc) = *(undefined4 *)(unaff_A5 + -0x14fc);
    piVar2 = (int *)(puVar5 + -0x10);
    puVar5 = puVar5 + -0x10;
    *piVar2 = unaff_A5 + -0x14d0;
  }
  else if (cVar1 == '\x01') {
    *(undefined4 *)(puVar5 + -4) = *(undefined4 *)(unaff_A5 + -0x14fc);
    *(int *)(puVar5 + -8) = unaff_A5 + -0x14e0;
    *(undefined4 *)(puVar5 + -0xc) = *(undefined4 *)(unaff_A5 + -0x1500);
    piVar3 = (int *)(puVar5 + -0x10);
    puVar5 = puVar5 + -0x10;
    *piVar3 = unaff_A5 + -0x14d0;
  }
  else if (cVar1 == '\0') {
    *(undefined4 *)(puVar5 + -4) = *(undefined4 *)(unaff_A5 + -0x14fc);
    *(int *)(puVar5 + -8) = unaff_A5 + -0x14d0;
    *(undefined4 *)(puVar5 + -0xc) = *(undefined4 *)(unaff_A5 + -0x1500);
    piVar4 = (int *)(puVar5 + -0x10);
    puVar5 = puVar5 + -0x10;
    *piVar4 = unaff_A5 + -0x14d0;
  }
  bVar6 = *local_10 == '\0';
  if (bVar6) {
    bVar6 = local_10[1] == '\0';
  }
  if (bVar6) {
    *(undefined4 *)(puVar5 + -4) = *(undefined4 *)(unaff_A5 + -0x1500);
    *(int *)(puVar5 + -8) = unaff_A5 + -0x14d0;
    *(undefined4 *)(puVar5 + -0xc) = *(undefined4 *)(unaff_A5 + -0x14fc);
    *(int *)(puVar5 + -0x10) = unaff_A5 + -0x14d0;
    *(undefined4 *)(puVar5 + -0x14) = *(undefined4 *)(unaff_A5 + -0x14f8);
    *(int *)(puVar5 + -0x18) = unaff_A5 + -0x14d0;
    *(undefined4 *)(puVar5 + -0x1c) = *(undefined4 *)(unaff_A5 + -0x14f4);
    *(int *)(puVar5 + -0x20) = unaff_A5 + -0x14d0;
    *(char **)(puVar5 + -0x24) = local_10 + 2;
    *(int *)(puVar5 + -0x28) = unaff_A5 + -0x14e0;
  }
  else {
    *(char **)(puVar5 + -4) = local_10 + 2;
    *(int *)(puVar5 + -8) = unaff_A5 + -0x14d0;
  }
  return;
}


/* CODE segment address 000132ac */

void mac_CODE1_32ac(void)

{
  return;
}


/* CODE segment address 00013302 */

void mac_CODE1_3302(void)

{
  return;
}


/* CODE segment address 00013332 */

void mac_CODE1_3332(void)

{
  undefined1 *in_D0;
  int in_D1;
  undefined4 extraout_D1;
  int extraout_D1_00;
  int extraout_D1_01;
  int extraout_D1_02;
  undefined4 unaff_D2;
  undefined4 unaff_D3;
  int iVar1;
  int unaff_A5;
  
  *(undefined4 *)(in_D0 + 0xe) = 3000;
  *in_D0 = 0xff;
  *(char *)(in_D1 + 1) = *(char *)(in_D1 + 1) + '\x01';
  if (*(char *)(in_D1 + 1) == '\v') {
    *(undefined1 *)(in_D1 + 1) = 1;
  }
  if (*(int *)(unaff_A5 + -0x1466) < (int)(short)*(char *)(in_D1 + 1)) {
    *(int *)(unaff_A5 + -0x1466) = (int)(short)*(char *)(in_D1 + 1);
  }
  mac_CODE1_0138();
  iVar1 = in_D1;
  mac_CODE1_015e();
  *(undefined4 *)(extraout_D1_00 + iVar1 + 0x4a) = extraout_D1;
  iVar1 = in_D1;
  mac_CODE1_015e();
  *(undefined4 *)(extraout_D1_01 + iVar1 + 0x4e) = unaff_D2;
  mac_CODE1_015e();
  *(undefined4 *)(extraout_D1_02 + in_D1 + 0x52) = unaff_D3;
  return;
}


/* CODE segment address 00013464 */

void mac_CODE1_3464(void)

{
  int in_D0;
  int in_D1;
  int extraout_D1;
  int extraout_D1_00;
  int extraout_D1_01;
  int extraout_D1_02;
  int extraout_D1_03;
  int iVar1;
  int unaff_A5;
  undefined2 *puVar2;
  undefined2 local_32;
  short local_30;
  undefined2 local_2e;
  undefined2 local_2c;
  int local_2a;
  undefined4 local_26;
  int local_14;
  int local_10;
  
  local_26 = *(undefined4 *)(unaff_A5 + -0x147e);
  local_2a = 0x13488;
  local_14 = in_D0;
  local_10 = in_D1;
  mac_CODE1_0138();
  local_2a = extraout_D1 + in_D0 + 0x20;
  local_2e = 1;
  local_2c = 0x34a6;
  iVar1 = local_14;
  mac_CODE1_0138();
  local_2c = *(undefined2 *)(extraout_D1_00 + iVar1 + 0x2a);
  local_30 = 1;
  local_2e = 0x34be;
  iVar1 = local_14;
  mac_CODE1_0138();
  local_2e = *(undefined2 *)(extraout_D1_01 + iVar1 + 0x28);
  puVar2 = &local_2e;
  local_32 = 1;
  local_30 = 0x34d8;
  iVar1 = local_14;
  mac_CODE1_0138();
  if (*(char *)(extraout_D1_02 + iVar1 + 7) == '\0') {
    local_32 = 1;
    local_30 = 0x353c;
    mac_CODE1_2ed8();
    local_32 = 1;
    local_30 = 0x3546;
    mac_CODE1_4652();
  }
  else {
    if (local_10 == 10) {
      local_32 = 1;
      local_30 = 0x3500;
      mac_CODE1_0138();
      local_30 = *(short *)(extraout_D1_03 + local_14 + 0x2a) + 4;
      local_32 = 0x351c;
      mac_CODE1_0138();
      puVar2 = &local_32;
    }
    *(undefined2 *)((int)puVar2 + -2) = 0x4d;
  }
  return;
}


/* CODE segment address 0001354c */

void mac_CODE1_354c(void)

{
  int in_D0;
  int unaff_A5;
  
  mac_CODE1_2ed8(*(undefined2 *)(in_D0 + 0xce),*(undefined2 *)(in_D0 + 0xd0),in_D0 + 0x42,
                 *(undefined4 *)(unaff_A5 + -0x1472));
  mac_CODE1_4652();
  return;
}


/* CODE segment address 000135a0 */

void mac_CODE1_35a0(void)

{
  bool bVar1;
  int in_D0;
  int extraout_D1;
  int extraout_D1_00;
  int iVar2;
  int unaff_A5;
  undefined4 uVar3;
  
  uVar3 = *(undefined4 *)(unaff_A5 + -0x1472);
  iVar2 = in_D0;
  mac_CODE1_0138(uVar3);
  if (*(char *)(extraout_D1 + iVar2 + 0xe5) != '\0') {
    iVar2 = in_D0;
    mac_CODE1_0138(uVar3);
    if (*(char *)(extraout_D1_00 + iVar2 + 0xe4) == '\0') {
      bVar1 = true;
      goto LAB_000135f4;
    }
  }
  bVar1 = false;
LAB_000135f4:
  if (bVar1) {
    iVar2 = unaff_A5 + -0x14e0;
  }
  else {
    iVar2 = unaff_A5 + -0x14d0;
  }
  mac_CODE1_354c(iVar2,in_D0 + 0x2a);
  mac_CODE1_0138();
  mac_CODE1_3690();
  mac_CODE1_3690();
  return;
}


/* CODE segment address 00013690 */

void mac_CODE1_3690(void)

{
  undefined2 *in_D1;
  
  mac_CODE1_2ed8();
  mac_CODE1_4652(*in_D1,in_D1[1]);
  return;
}


/* CODE segment address 000136d0 */

void mac_CODE1_36d0(void)

{
  undefined4 uVar1;
  char cVar2;
  undefined1 *in_D0;
  short sVar3;
  int unaff_A5;
  
  uVar1 = *(undefined4 *)(unaff_A5 + -0x147a);
  *(undefined4 *)(in_D0 + 0xca) = *(undefined4 *)(in_D0 + 0x26);
  *(undefined4 *)(in_D0 + 0xce) = *(undefined4 *)(in_D0 + 0x7a);
  *in_D0 = 2;
  in_D0[0xe9] = 0xff;
  *(undefined2 *)(in_D0 + 0xe6) = 0;
  in_D0[0x1f] = 0x2d;
  mac_CODE1_0178(uVar1);
  mac_CODE1_0178();
  mac_CODE1_0178();
  mac_CODE1_0178();
  sVar3 = mac_CODE1_4158();
  *(int *)(in_D0 + 0xda) = sVar3 * 100;
  cVar2 = in_D0[0xe8];
  if (cVar2 == '\x01') {
    *(undefined4 *)(in_D0 + 0xee) = 0x23;
    in_D0[0xe9] = 0xff;
    in_D0[0x1f] = 0x2d;
  }
  else if (cVar2 == '\0') {
    *(undefined4 *)(in_D0 + 0xee) = 0x1e;
    in_D0[0xe9] = 0xff;
    in_D0[0x1f] = 0x25;
  }
  else if (cVar2 == '\x03') {
    *(undefined4 *)(in_D0 + 0xee) = 0x14;
    in_D0[0xe9] = 0;
    in_D0[0x1f] = 0x29;
  }
  else if (cVar2 == '\x04') {
    *(undefined4 *)(in_D0 + 0xee) = 0x14;
    in_D0[0xe9] = 0;
    in_D0[0x1f] = 0x27;
  }
  else if (cVar2 == '\x02') {
    *(undefined4 *)(in_D0 + 0xee) = 0x14;
    in_D0[0xe9] = 0;
    in_D0[0x1f] = 0x2b;
  }
  return;
}


/* CODE segment address 00013882 */

void mac_CODE1_3882(void)

{
  char *in_D0;
  short sVar3;
  int iVar1;
  undefined4 uVar2;
  int in_D1;
  short extraout_D1w;
  short extraout_D1w_00;
  short extraout_D1w_01;
  short extraout_D1w_02;
  undefined2 extraout_D1w_03;
  short extraout_D1w_04;
  int extraout_D1;
  int extraout_D1_00;
  short extraout_D1w_05;
  int extraout_D1_01;
  int extraout_D1_02;
  int extraout_D1_03;
  int extraout_D1_04;
  undefined2 extraout_D1w_06;
  undefined2 extraout_D1w_07;
  undefined4 extraout_D1_05;
  undefined4 extraout_D1_06;
  int unaff_A5;
  undefined2 *puVar4;
  bool bVar5;
  undefined2 local_78;
  undefined2 local_76;
  undefined2 uStack_74;
  char local_72;
  undefined1 uStack_71;
  undefined2 uStack_70;
  undefined4 local_6e;
  undefined1 local_6a;
  undefined1 uStack_69;
  undefined2 local_68;
  short local_66;
  undefined4 *puStack_64;
  int local_60;
  undefined1 auStack_5c [8];
  undefined4 local_54;
  short local_50;
  short local_4e;
  short local_4a;
  short local_44;
  short local_42;
  int local_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  undefined4 local_24;
  undefined4 local_20;
  int local_18;
  char *local_14;
  int local_10;
  
  *(char *)(unaff_A5 + -0x13e9) = *(char *)(unaff_A5 + -0x13e9) + '\x03';
  *(int *)(in_D0 + 0xee) = *(int *)(in_D0 + 0xee) + 8;
  local_60 = in_D1 + 0xf2;
  puStack_64 = (undefined4 *)0x138ce;
  local_14 = in_D0;
  local_10 = in_D1;
  mac_CODE1_0178();
  puStack_64 = (undefined4 *)0x138f8;
  local_42 = extraout_D1w;
  mac_CODE1_0178();
  if ((**(int **)(unaff_A5 + -0x254) < 0x13a2) || (*(int *)(unaff_A5 + -600) != 0xff)) {
    bVar5 = false;
  }
  else {
    bVar5 = true;
  }
  if (bVar5) {
    *(undefined1 *)(local_10 + 0x5c2) = 0x84;
  }
  puStack_64 = (undefined4 *)0x13946;
  local_44 = extraout_D1w_00;
  mac_CODE1_0138();
  puStack_64 = (undefined4 *)0x13954;
  mac_CODE1_0178();
  bVar5 = local_14[0xe8] == '\x05';
  if (bVar5) {
    bVar5 = *local_14 == '\0';
  }
  local_4a = extraout_D1w_01;
  if (bVar5) {
    local_4a = extraout_D1w_01 << 1;
  }
  puStack_64 = &local_54;
  local_68 = 1;
  local_66 = 0x398a;
  mac_CODE1_0178();
  local_66 = extraout_D1w_02 + 0x12;
  local_6a = 0;
  uStack_69 = 1;
  local_68 = 0x39a4;
  mac_CODE1_0178();
  local_6a = 0;
  local_6e = local_54;
  local_72 = (char)((uint)*(undefined4 *)(unaff_A5 + -0x150c) >> 0x18);
  uStack_70 = (undefined2)*(undefined4 *)(unaff_A5 + -0x150c);
  puVar4 = &uStack_70;
  local_68 = extraout_D1w_03;
  if (local_72 == '\0') {
    if ((*(int *)(unaff_A5 + -0x1442) < 1) || (local_14[0xe8] == '\x05')) {
      bVar5 = false;
    }
    else {
      bVar5 = true;
    }
    if (bVar5) {
      if (*(char *)((uint)(byte)local_14[0xe8] + unaff_A5 + -0x13e3) == '\0') {
        uStack_74 = 1;
        local_72 = 0x3d;
        uStack_71 = 0x70;
        iVar1 = mac_CODE1_312c();
        if (iVar1 < 5000) {
          uStack_74 = 1;
          local_72 = 0x3d;
          uStack_71 = 0xa6;
          sVar3 = mac_CODE1_4158();
          local_18 = (int)((short)(sVar3 + 0xb4) % 0x168);
          uStack_74 = 1;
          local_72 = 0x3d;
          uStack_71 = 0xd4;
          mac_CODE1_0138();
          uStack_74 = 1;
          local_72 = 0x3d;
          uStack_71 = 0xe2;
          mac_CODE1_0138();
          uStack_74 = 1;
          local_72 = 0x3d;
          uStack_71 = 0xec;
          mac_CODE1_0178();
          local_4a = extraout_D1w_05;
        }
        else {
          uStack_74 = 1;
          local_72 = 0x3e;
          uStack_71 = 0x18;
          sVar3 = mac_CODE1_4158();
          local_18 = (int)sVar3;
        }
      }
      else {
        uStack_74 = 1;
        local_72 = 0x3b;
        uStack_71 = 0x12;
        sVar3 = mac_CODE1_4158();
        local_18 = (int)sVar3;
        uStack_74 = 1;
        local_72 = 0x3b;
        uStack_71 = 0x34;
        mac_CODE1_0138();
        uStack_74 = 1;
        local_72 = 0x3b;
        uStack_71 = 0x42;
        mac_CODE1_0138();
        uStack_74 = 1;
        local_72 = 0x3b;
        uStack_71 = 0x4c;
        mac_CODE1_0178();
        uStack_74 = 1;
        local_72 = 0x3b;
        uStack_71 = 0x70;
        local_4a = extraout_D1w_04;
        local_34 = mac_CODE1_312c();
        if ((local_34 < (short)*(char *)(unaff_A5 + -0x1424) * 0xfa + 500) &&
           (*(int *)(unaff_A5 + -0x143e) < 1)) {
          bVar5 = true;
        }
        else {
          bVar5 = false;
        }
        if (bVar5) {
          *(undefined4 *)(unaff_A5 + -0x143e) = 0x3c;
          uStack_74 = 1;
          local_72 = 0x3b;
          uStack_71 = 0xd0;
          local_38 = mac_CODE1_312c();
          if ((local_34 < 0x65) || (2999 < *(int *)(local_60 + 0x2b2))) {
            bVar5 = false;
          }
          else {
            bVar5 = true;
          }
          if (bVar5) {
            uStack_74 = 1;
            local_72 = 0x3c;
            uStack_71 = 0xc;
            iVar1 = mac_CODE1_0178();
            if ((iVar1 == 0) && (local_38 < (short)*(char *)(unaff_A5 + -0x1424) * 0xfa + 500)) {
              bVar5 = true;
            }
            else {
              bVar5 = false;
            }
            if ((bVar5) && ('\0' < *(char *)(unaff_A5 + -0x1424))) {
              bVar5 = true;
            }
            else {
              bVar5 = false;
            }
            if (bVar5) {
              uStack_74 = 1;
              local_72 = 0x3c;
              uStack_71 = 0x56;
              mac_CODE1_026a();
              uStack_74 = 1;
              local_72 = 0x3c;
              uStack_71 = 0x68;
              mac_CODE1_0178();
              uStack_74 = 1;
              local_72 = 0x3c;
              uStack_71 = 0x72;
              mac_CODE1_4668();
            }
          }
          if ((local_34 < 100) && (0x9c4 < *(int *)(local_60 + 0x2b2))) {
            bVar5 = true;
          }
          else {
            bVar5 = false;
          }
          if (bVar5) {
            uStack_74 = 1;
            local_72 = 0x3c;
            uStack_71 = 0xb0;
            mac_CODE1_0178();
            uStack_74 = 1;
            local_72 = 0x3c;
            uStack_71 = 0xb6;
            mac_CODE1_2b32();
            uStack_74 = 1;
            local_72 = 0x3c;
            uStack_71 = 0xc4;
            mac_CODE1_312c();
            uStack_74 = 1;
            local_72 = 0x3c;
            uStack_71 = 0xd0;
            mac_CODE1_0178();
            local_3c = extraout_D1;
            if (extraout_D1 < 300) {
              uStack_74 = 1;
              local_72 = 0x3c;
              uStack_71 = 0xf2;
              mac_CODE1_026a();
              if (local_3c < 0xe) {
                uStack_74 = 1;
                local_72 = 0x3d;
                uStack_71 = 2;
                mac_CODE1_0300();
                uStack_74 = 1;
                local_72 = 0x3d;
                uStack_71 = 0x18;
                mac_CODE1_0138();
                uStack_74 = 1;
                local_72 = 0x3d;
                uStack_71 = 0x1e;
                mac_CODE1_2b32();
                uStack_74 = 1;
                local_72 = 0x3d;
                uStack_71 = 0x2a;
                mac_CODE1_0178();
                uStack_74 = 1;
                local_72 = 0x3d;
                uStack_71 = 0x34;
                local_30 = extraout_D1_00;
                mac_CODE1_0300();
                uStack_74 = 1;
                local_72 = 0x3d;
                uStack_71 = 0x40;
                mac_CODE1_4668();
              }
            }
          }
        }
      }
    }
    else {
      uStack_74 = 1;
      local_72 = 0x3e;
      uStack_71 = 0x46;
      sVar3 = mac_CODE1_4158();
      local_18 = (int)sVar3;
    }
  }
  else {
    local_2c = (int)(short)(*(short *)(local_14 + 0xde) / 5000 + 1) +
               (short)(3 - *(short *)(local_14 + 0xe0) / 5000) * 5;
    for (local_30 = 0; local_30 < 0xc; local_30 = local_30 + 1) {
      if (*(int *)(local_30 * 4 + unaff_A5 + -0x14c0) == local_2c) {
        local_4e = (*(short *)(local_30 * 8 + unaff_A5 + -0x156e) +
                    *(short *)(local_30 * 8 + unaff_A5 + -0x156a) + -0x26) * 0x2e;
        local_50 = (*(short *)(local_30 * 8 + unaff_A5 + -0x1570) +
                   *(short *)(local_30 * 8 + unaff_A5 + -0x156c)) * 0x2e;
        uStack_74 = 1;
        local_72 = 0x3a;
        uStack_71 = 0x9a;
        sVar3 = mac_CODE1_4158();
        local_18 = (int)((short)(sVar3 + 0xb4) % 0x168);
      }
    }
  }
  uStack_74 = 1;
  local_72 = 0x3e;
  uStack_71 = 0x5a;
  mac_CODE1_0138();
  uStack_74 = 1;
  local_72 = 0x3e;
  uStack_71 = 0x72;
  local_28 = mac_CODE1_0178();
  if (local_28 != 0) {
    if (local_28 < 18000) {
      uStack_74 = 1;
      local_72 = 0x3e;
      uStack_71 = 0x9e;
      mac_CODE1_0138();
      *(int *)(local_14 + 0xda) = extraout_D1_01 + *(int *)(local_14 + 0xda);
    }
    else {
      uStack_74 = 1;
      local_72 = 0x3e;
      uStack_71 = 0xbe;
      mac_CODE1_0138();
      *(int *)(local_14 + 0xda) = *(int *)(local_14 + 0xda) - extraout_D1_02;
    }
  }
  uStack_74 = 1;
  local_72 = 0x3e;
  uStack_71 = 0xe2;
  uVar2 = mac_CODE1_0178();
  *(undefined4 *)(local_14 + 0xda) = uVar2;
  uStack_74 = 1;
  local_72 = 0x3e;
  uStack_71 = 0xfc;
  mac_CODE1_0178();
  uStack_74 = 1;
  local_72 = 0x3f;
  uStack_71 = 2;
  mac_CODE1_2020();
  uStack_74 = 1;
  local_72 = 0x3f;
  uStack_71 = 0x12;
  mac_CODE1_0178();
  *(int *)(local_14 + 0xca) = extraout_D1_03 + *(int *)(local_14 + 0xca);
  uStack_74 = 1;
  local_72 = 0x3f;
  uStack_71 = 0x2e;
  mac_CODE1_0178();
  uStack_74 = 1;
  local_72 = 0x3f;
  uStack_71 = 0x3a;
  mac_CODE1_2020();
  uStack_74 = 1;
  local_72 = 0x3f;
  uStack_71 = 0x4c;
  mac_CODE1_0178();
  *(int *)(local_14 + 0xce) = extraout_D1_04 + *(int *)(local_14 + 0xce);
  uStack_74 = 1;
  local_72 = 0x3f;
  uStack_71 = 0x68;
  mac_CODE1_0178();
  *(undefined2 *)(local_14 + 0xde) = extraout_D1w_06;
  uStack_74 = 1;
  local_72 = 0x3f;
  uStack_71 = 0x82;
  mac_CODE1_0178();
  *(undefined2 *)(local_14 + 0xe0) = extraout_D1w_07;
  if (*(char *)(unaff_A5 + -0x1490) == '\0') {
    if ((*(char *)(unaff_A5 + -0x1424) < '\x06') || (local_14[0xe8] == '\x05')) {
      bVar5 = true;
    }
    else {
      bVar5 = false;
    }
    puVar4 = &uStack_70;
    if (bVar5) {
      uVar2 = *(undefined4 *)(unaff_A5 + -0x148a);
      uStack_74 = (undefined2)((uint)uVar2 >> 0x10);
      local_72 = (char)((uint)uVar2 >> 8);
      uStack_71 = (undefined1)uVar2;
      local_78 = 1;
      local_76 = 0x4042;
      mac_CODE1_0178();
      local_78 = 1;
      local_76 = 0x4058;
      local_20 = extraout_D1_05;
      mac_CODE1_0178();
      local_76 = 9;
      local_78 = 0x4074;
      local_24 = extraout_D1_06;
      mac_CODE1_0138();
      local_78 = 0x4086;
      mac_CODE1_0178();
      local_78 = 0x409a;
      mac_CODE1_0138();
      local_78 = 0x40b0;
      mac_CODE1_0178();
      local_78 = 0x40b8;
      mac_CODE1_462c();
      puVar4 = &local_78;
      local_78 = 10;
    }
  }
  else {
    if ((*(char *)(unaff_A5 + -0x1424) < '\x03') || (local_14[0xe8] == '\x05')) {
      bVar5 = true;
    }
    else {
      bVar5 = false;
    }
    if (bVar5) {
      uVar2 = *(undefined4 *)(unaff_A5 + -0x147a);
      uStack_74 = (undefined2)((uint)uVar2 >> 0x10);
      local_72 = (char)((uint)uVar2 >> 8);
      uStack_71 = (undefined1)uVar2;
      local_76 = 9;
      local_78 = 0x3fd4;
      mac_CODE1_0178();
      local_78 = 0x3fec;
      mac_CODE1_0178();
      local_78 = 0x3ffe;
      mac_CODE1_462c();
      puVar4 = &local_78;
      local_78 = 10;
    }
  }
  *(undefined1 **)((int)puVar4 + -4) = auStack_5c;
  *(short *)((int)puVar4 + -6) = local_42 + -200;
  *(short *)((int)puVar4 + -8) = local_44 + -200;
  *(short *)((int)puVar4 + -10) = local_42 + 200;
  *(short *)((int)puVar4 + -0xc) = local_44 + 200;
  *(undefined4 **)((int)puVar4 + -0x10) = &local_54;
  *(undefined2 *)((int)puVar4 + -0x12) = *(undefined2 *)(local_14 + 0xde);
  *(undefined2 *)((int)puVar4 + -0x14) = *(undefined2 *)(local_14 + 0xe0);
  *(undefined1 *)((int)puVar4 + -0x16) = 0;
  *(undefined4 *)((int)puVar4 + -0x1a) = local_54;
  *(undefined1 **)((int)puVar4 + -0x1e) = auStack_5c;
  if ((*(char *)((int)puVar4 + -0x1e) != '\0') &&
     (*local_14 = *local_14 + '\x01', local_14[0x20] < *local_14)) {
    *local_14 = local_14[0x21];
  }
  *(undefined4 *)((int)puVar4 + -0x20) = 0x14146;
  mac_CODE1_4b62();
  *(char *)(unaff_A5 + -0x13e9) = *(char *)(unaff_A5 + -0x13e9) + -3;
  *(int *)(local_14 + 0xee) = *(int *)(local_14 + 0xee) + -8;
  return;
}


/* CODE segment address 00014158 */

undefined4 mac_CODE1_4158(void)

{
  short sVar1;
  short in_D0w;
  short sVar2;
  short in_D1w;
  short unaff_D2w;
  short unaff_D3w;
  
  sVar1 = unaff_D3w - in_D1w;
  sVar2 = sVar1;
  if ((short)(unaff_D2w - in_D0w) < 1) {
    sVar2 = sVar1 + 0xb4;
  }
  return CONCAT22(sVar1,sVar2);
}


/* CODE segment address 000141aa */

undefined8 mac_CODE1_41aa(void)

{
  int in_D0;
  undefined4 in_D1;
  int iVar1;
  int iVar2;
  uint uVar3;
  short sVar4;
  
  iVar1 = 0;
  iVar2 = in_D0;
  if (0x7fff < in_D0) {
    iVar2 = 0x7fff;
  }
  while( true ) {
    while (uVar3 = (uint)(iVar2 + iVar1) >> 1, sVar4 = (short)uVar3, in_D0 < (int)sVar4 * (int)sVar4
          ) {
      iVar2 = uVar3 - 1;
    }
    if (in_D0 < (int)(short)(sVar4 + 1) * (int)(short)(sVar4 + 1)) break;
    iVar1 = uVar3 + 1;
  }
  return CONCAT44(uVar3,in_D1);
}


/* CODE segment address 000141f2 */

void mac_CODE1_41f2(void)

{
  char cVar1;
  int in_D0;
  int in_D1;
  undefined4 extraout_D1;
  int extraout_D1_00;
  int extraout_D1_01;
  undefined4 extraout_D1_02;
  int extraout_D1_03;
  int unaff_D2;
  int unaff_A5;
  int *piVar2;
  bool bVar3;
  undefined2 local_5c;
  undefined4 local_5a;
  undefined2 local_56;
  undefined4 local_54;
  undefined2 local_50;
  undefined4 local_4e;
  undefined1 local_4a;
  undefined2 local_48;
  undefined4 local_46;
  undefined2 local_42;
  undefined4 local_40;
  int local_3c;
  int local_38;
  int local_34;
  int local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  int local_14;
  
  piVar2 = &local_3c;
  if (*(char *)(in_D0 + 0xe8) != '\x05') {
    local_40 = 0x14238;
    local_14 = in_D1;
    local_3c = mac_CODE1_312c();
    if ((local_3c < 2000) && ('\0' < *(char *)(unaff_D2 + 0x5e7))) {
      bVar3 = true;
    }
    else {
      bVar3 = false;
    }
    if (bVar3) {
      *(int *)(unaff_A5 + -0x143a) = (int)*(short *)(unaff_D2 + 0x6a6);
      *(int *)(unaff_A5 + -0x1436) = (int)*(short *)(unaff_D2 + 0x6a8);
      *(undefined4 *)(unaff_A5 + -0x1442) = 18000;
      *(undefined4 *)(unaff_A5 + -0x13fe) = 1;
      *(undefined4 *)(unaff_A5 + -0x1432) = 0;
      if (local_3c < 200) {
        *(undefined1 *)(unaff_D2 + 0x5e7) = 0;
        local_40 = *(undefined4 *)(unaff_A5 + -0x15e4);
        local_42 = 5;
        *(undefined4 *)(unaff_A5 + -0x13fe) = 0;
        *(undefined4 *)(unaff_A5 + -0x1442) = 0;
        local_46 = 0x142c4;
        (*(code *)(unaff_A5 + 0x3b2))();
      }
    }
    else {
      local_40 = 0x142fa;
      local_3c = mac_CODE1_312c();
      local_40 = 0x14314;
      mac_CODE1_0178();
      local_40 = 0x14328;
      local_38 = mac_CODE1_312c();
      if (local_38 < 0x1195) {
        cVar1 = *(char *)(local_14 + 0x3b4);
        if (cVar1 == '\x02') {
          local_24 = 2;
        }
        else if (cVar1 == '\0') {
          local_24 = 1;
        }
        else if (cVar1 == '\x01') {
          local_24 = 0;
        }
        local_40 = 0x1438a;
        mac_CODE1_2b32();
        local_40 = 0x14392;
        mac_CODE1_0138();
        local_40 = 0x1439e;
        mac_CODE1_0138();
        local_2c = 0xffffffd4;
        local_40 = 0x143d8;
        local_28 = extraout_D1;
        mac_CODE1_0138();
        local_40 = 0x143e4;
        mac_CODE1_0178();
        local_34 = extraout_D1_00;
        if (extraout_D1_00 < 0x30c) {
          if ((local_3c < 0x9c5) && (*(int *)(local_14 + 0x2b2) < 0x1194)) {
            bVar3 = true;
          }
          else {
            bVar3 = false;
          }
          if (bVar3) {
            local_30 = 0;
            if ((*(int *)(local_14 + 0x2b2) < 0x7d1) || (5000 < *(int *)(local_14 + 0x2b2))) {
              bVar3 = false;
            }
            else {
              bVar3 = true;
            }
            bVar3 = !bVar3;
            if (!bVar3) {
              bVar3 = *(char *)(local_14 + 0x31c) == '\0';
            }
            if (!bVar3) {
              local_30 = 200;
            }
            if (*(int *)(local_14 + 0x2b2) < 0x7d1) {
              local_40 = 0x14528;
              mac_CODE1_0178();
              local_30 = extraout_D1_01 + 200;
            }
            local_40 = 0x14546;
            mac_CODE1_0178();
            local_2c = 0xffffffff;
            local_40 = 0x14582;
            local_20 = extraout_D1_02;
            mac_CODE1_0138();
            local_40 = 0x1458e;
            mac_CODE1_0178();
            local_34 = extraout_D1_03;
            if (*(char *)(unaff_A5 + -0x1428) == '\0') {
              local_34 = extraout_D1_03 >> 1;
            }
            if (899 < local_34) {
              *(undefined4 *)(unaff_A5 + -0x1442) = 18000;
              *(int *)(unaff_A5 + -0x143a) = (int)*(short *)(local_14 + 0x390);
              *(int *)(unaff_A5 + -0x1436) = (int)*(short *)(local_14 + 0x392);
              *(undefined4 *)(unaff_A5 + -0x13fe) = 0;
              *(undefined4 *)(unaff_A5 + -0x1432) = *(undefined4 *)(local_14 + 0x2b2);
              *(undefined1 *)(unaff_A5 + -0x1425) = 1;
              *(undefined1 *)(unaff_A5 + -0x142a) = 0;
              *(undefined1 *)(unaff_A5 + -0x1426) = 0;
            }
          }
        }
        else {
          if (*(char *)(unaff_A5 + -0x1426) == -1) {
            local_40 = *(undefined4 *)(unaff_A5 + -0x15ec);
            local_42 = 1;
            *(undefined1 *)(unaff_A5 + -0x1425) = 1;
            *(undefined1 *)(unaff_A5 + -0x142a) = 0;
            local_46 = *(undefined4 *)(unaff_A5 + -0x15e4);
            local_48 = 1;
            local_4a = 0;
            local_4e = *(undefined4 *)(unaff_A5 + -0x15e4);
            local_50 = 1;
            local_54 = *(undefined4 *)(unaff_A5 + -0x15e8);
            local_56 = 1;
            local_5a = *(undefined4 *)(unaff_A5 + -0x15e8);
            piVar2 = (int *)&local_5c;
            local_5c = 0xf;
            *(undefined1 *)(unaff_A5 + -0x1426) = 0;
          }
          *(undefined4 *)(unaff_A5 + -0x1442) = 18000;
          *(int *)(unaff_A5 + -0x143a) = (int)*(short *)(local_14 + 0x390);
          *(int *)(unaff_A5 + -0x1436) = (int)*(short *)(local_14 + 0x392);
          *(undefined4 *)(unaff_A5 + -0x13fe) = 0;
          *(undefined4 *)(unaff_A5 + -0x1432) = *(undefined4 *)(local_14 + 0x2b2);
          if (*(int *)(unaff_A5 + -0x1446) < 1) {
            *(undefined4 *)((int)piVar2 + -4) = 0x1448c;
            mac_CODE1_026a();
            *(undefined4 *)(unaff_A5 + -0x1446) = 0xf0;
          }
        }
      }
    }
  }
  return;
}


/* CODE segment address 0001462c */

void mac_CODE1_462c(void)

{
  return;
}


/* CODE segment address 00014652 */

undefined4 mac_CODE1_4652(void)

{
  char *in_D0;
  char *pcVar1;
  undefined4 *puVar2;
  undefined2 *puVar3;
  undefined2 local_a;
  undefined1 local_8 [4];
  
  puVar2 = (undefined4 *)local_8;
  pcVar1 = in_D0;
  while( true ) {
    in_D0 = (char *)CONCAT31((int3)((uint)in_D0 >> 8),*pcVar1);
    if (*pcVar1 == '\0') break;
    puVar3 = (undefined2 *)((int)puVar2 + -2);
    puVar2 = (undefined4 *)((int)puVar2 + -2);
    *puVar3 = (short)in_D0;
    pcVar1 = pcVar1 + 1;
  }
  return *puVar2;
}


/* CODE segment address 00014668 */

void mac_CODE1_4668(void)

{
  int in_D0;
  int in_D1;
  int unaff_A5;
  int *piVar1;
  int iStack_24;
  undefined4 uStack_20;
  undefined4 local_1c;
  undefined1 auStack_18 [4];
  int local_14;
  int local_10;
  
  if (*(char *)(in_D1 + unaff_A5 + -0x1420) == '\0') {
    local_1c = 0x14692;
    local_14 = in_D0;
    local_10 = in_D1;
    mac_CODE1_026a();
    *(undefined1 *)(local_10 + unaff_A5 + -0x1420) = 0xff;
    *(int *)(unaff_A5 + -0x146e) = local_10 + 1 + *(int *)(unaff_A5 + -0x146e);
    if (0x32 < *(int *)(unaff_A5 + -0x146e)) {
      *(undefined1 *)(unaff_A5 + -0x1421) = 0;
    }
    if (local_10 == 0) {
      *(undefined1 *)(local_14 + 0x31c) = 0;
      local_1c = *(undefined4 *)(unaff_A5 + -0x1482);
      uStack_20 = unaff_A5 + -0x15e0;
      iStack_24 = unaff_A5 + -0x14d8;
      piVar1 = &iStack_24;
    }
    else {
      piVar1 = (int *)auStack_18;
      if ((((local_10 != 1) && (piVar1 = (int *)auStack_18, local_10 != 2)) &&
          (piVar1 = (int *)auStack_18, local_10 != 3)) &&
         ((piVar1 = (int *)auStack_18, local_10 != 4 && (piVar1 = (int *)auStack_18, local_10 != 5))
         )) {
        if (local_10 == 6) {
          *(undefined1 *)(local_14 + 0xdf) = 0;
          piVar1 = (int *)auStack_18;
        }
        else {
          piVar1 = (int *)auStack_18;
          if ((local_10 != 0xd) && (piVar1 = (int *)auStack_18, local_10 != 0xc)) {
            if (local_10 == 7) {
              *(undefined1 *)(local_14 + 0xde) = 0;
              piVar1 = (int *)auStack_18;
            }
            else if (local_10 == 8) {
              local_1c = *(undefined4 *)(unaff_A5 + -0x15e4);
              uStack_20 = CONCAT22(uStack_20._0_2_,5);
              piVar1 = (int *)((int)&uStack_20 + 2);
            }
            else {
              piVar1 = (int *)auStack_18;
              if (local_10 != 9) {
                if (local_10 == 10) {
                  piVar1 = (int *)auStack_18;
                  if (*(char *)(local_14 + 0x3b4) == '\0') {
                    *(undefined1 *)(local_14 + 0x3b4) = 1;
                    local_1c = 0x14748;
                    mac_CODE1_1f42();
                    piVar1 = (int *)auStack_18;
                  }
                }
                else {
                  piVar1 = (int *)auStack_18;
                  if ((local_10 == 0xb) &&
                     (piVar1 = (int *)auStack_18, *(char *)(local_14 + 0x3b4) == '\x02')) {
                    *(undefined1 *)(local_14 + 0x3b4) = 1;
                    local_1c = 0x14774;
                    mac_CODE1_1f42();
                    piVar1 = (int *)auStack_18;
                  }
                }
              }
            }
          }
        }
      }
    }
    *(undefined4 *)((int)piVar1 + -4) = 0x14814;
    mac_CODE1_481a();
  }
  return;
}


/* CODE segment address 0001481a */

void mac_CODE1_481a(void)

{
  int in_D0;
  int in_D1;
  int unaff_A5;
  undefined1 **ppuVar1;
  bool bVar2;
  undefined1 *puStack_4c;
  undefined2 local_48;
  undefined2 uStack_46;
  undefined2 uStack_44;
  undefined4 local_42;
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
  undefined1 auStack_1c [20];
  
  ppuVar1 = (undefined1 **)local_26;
  if (in_D1 == 0) {
    local_2a = auStack_1c;
    local_2c = 0x11;
    local_2e = 0x3f;
    local_30 = 0x17;
    ppuVar1 = (undefined1 **)&local_32;
    local_32 = 0x45;
  }
  else if (in_D1 == 1) {
    local_2a = auStack_1c;
    local_2c = 0x11;
    local_2e = 0x57;
    local_30 = 0x17;
    ppuVar1 = (undefined1 **)&local_32;
    local_32 = 0x5d;
  }
  else if (in_D1 == 2) {
    local_2a = auStack_1c;
    local_2c = 0x73;
    local_2e = 0x3f;
    local_30 = 0x79;
    ppuVar1 = (undefined1 **)&local_32;
    local_32 = 0x45;
  }
  else if (in_D1 == 3) {
    local_2a = auStack_1c;
    local_2c = 0x11;
    local_2e = 0x33;
    local_30 = 0x17;
    ppuVar1 = (undefined1 **)&local_32;
    local_32 = 0x39;
    if (*(char *)(unaff_A5 + -0x141d) != '\0') {
      puStack_36 = auStack_24;
      local_38 = 0x54;
      local_3a = 0x10;
      local_3c = 0x94;
      local_3e = 0x50;
      local_42 = *(undefined4 *)(unaff_A5 + -0x147e);
      uStack_46 = 0;
      uStack_44 = 0;
      local_48 = 0x457;
      puStack_4c = auStack_24;
      ppuVar1 = &puStack_4c;
    }
  }
  else if (in_D1 == 4) {
    local_2a = auStack_1c;
    local_2c = 0x11;
    local_2e = 0x33;
    local_30 = 0x17;
    ppuVar1 = (undefined1 **)&local_32;
    local_32 = 0x39;
    if (*(char *)(unaff_A5 + -0x141c) != '\0') {
      puStack_36 = auStack_24;
      local_38 = 0xb;
      local_3a = 0x10;
      local_3c = 0x4b;
      local_3e = 0x50;
      local_42 = *(undefined4 *)(unaff_A5 + -0x147e);
      uStack_46 = 0;
      uStack_44 = 0;
      local_48 = 0x457;
      puStack_4c = auStack_24;
      ppuVar1 = &puStack_4c;
    }
  }
  else if (in_D1 == 5) {
    local_2a = auStack_1c;
    local_2c = 0x11;
    local_2e = 0x33;
    local_30 = 0x17;
    ppuVar1 = (undefined1 **)&local_32;
    local_32 = 0x39;
    if (*(char *)(unaff_A5 + -0x141b) != '\0') {
      puStack_36 = auStack_24;
      local_38 = 0x9d;
      local_3a = 0x10;
      local_3c = 0xdd;
      local_3e = 0x50;
      local_42 = *(undefined4 *)(unaff_A5 + -0x147e);
      uStack_46 = 0;
      uStack_44 = 0;
      local_48 = 0x457;
      puStack_4c = auStack_24;
      ppuVar1 = &puStack_4c;
    }
  }
  else if ((in_D1 == 0xd) || (in_D1 == 0xc)) {
    local_2a = auStack_1c;
    local_2c = 0x11;
    local_2e = 0x33;
    local_30 = 0x17;
    ppuVar1 = (undefined1 **)&local_32;
    local_32 = 0x39;
  }
  else if (in_D1 == 6) {
    local_2a = auStack_1c;
    local_2c = 0x73;
    local_2e = 99;
    local_30 = 0x79;
    ppuVar1 = (undefined1 **)&local_32;
    local_32 = 0x69;
  }
  else if (in_D1 == 7) {
    local_2a = auStack_1c;
    local_2c = 0x11;
    local_2e = 99;
    local_30 = 0x17;
    ppuVar1 = (undefined1 **)&local_32;
    local_32 = 0x69;
  }
  else if (in_D1 == 8) {
    local_2a = auStack_1c;
    local_2c = 0x73;
    local_2e = 0x57;
    local_30 = 0x79;
    ppuVar1 = (undefined1 **)&local_32;
    local_32 = 0x5d;
  }
  else if (in_D1 == 9) {
    local_2a = auStack_1c;
    local_2c = 0x11;
    local_2e = 0x4b;
    local_30 = 0x17;
    ppuVar1 = (undefined1 **)&local_32;
    local_32 = 0x51;
  }
  else if (in_D1 == 10) {
    local_2a = auStack_1c;
    local_2c = 0x73;
    local_2e = 0x4b;
    local_30 = 0x79;
    ppuVar1 = (undefined1 **)&local_32;
    local_32 = 0x51;
  }
  else if (in_D1 == 0xb) {
    local_2a = auStack_1c;
    local_2c = 0x73;
    local_2e = 0x33;
    local_30 = 0x79;
    ppuVar1 = (undefined1 **)&local_32;
    local_32 = 0x39;
  }
  bVar2 = in_D1 == 3 || in_D1 == 5;
  if (in_D1 != 3 && in_D1 != 5) {
    bVar2 = in_D1 == 4;
  }
  if (!bVar2) {
    bVar2 = in_D1 == 0xd;
  }
  if (!bVar2) {
    bVar2 = in_D1 == 0xc;
  }
  local_26[0] = -bVar2;
  *(undefined4 *)((int)ppuVar1 + -4) = *(undefined4 *)(unaff_A5 + -0x1486);
  bVar2 = *(char *)(in_D1 + unaff_A5 + -0x1420) == '\0';
  if ((bVar2) && (bVar2 = local_26[0] == '\0', !bVar2)) {
    bVar2 = *(char *)(unaff_A5 + -0x141d) == '\0';
    if (bVar2) {
      bVar2 = *(char *)(unaff_A5 + -0x141b) == '\0';
    }
    if (bVar2) {
      bVar2 = *(char *)(unaff_A5 + -0x141c) == '\0';
    }
    if (bVar2) {
      bVar2 = *(char *)(unaff_A5 + -0x1413) == '\0';
    }
    if (bVar2) {
      bVar2 = *(char *)(unaff_A5 + -0x1414) == '\0';
    }
  }
  if (bVar2) {
    *(undefined1 **)((int)ppuVar1 + -8) = auStack_1c;
    *(int *)((int)ppuVar1 + -0xc) = unaff_A5 + -0x14d0;
  }
  else {
    *(undefined1 **)((int)ppuVar1 + -8) = auStack_1c;
    *(int *)((int)ppuVar1 + -0xc) = unaff_A5 + -0x14e0;
    *(undefined1 *)(in_D0 + 0x3c0) = 0xff;
    *(undefined4 *)((int)ppuVar1 + -0x10) = 0x14b4e;
    mac_CODE1_1ecc();
  }
  return;
}


/* CODE segment address 00014b62 */

void mac_CODE1_4b62(void)

{
  bool bVar1;
  int in_D0;
  int in_D1;
  int extraout_D1;
  int extraout_D1_00;
  int extraout_D1_01;
  int extraout_D1_02;
  char extraout_D1b;
  int extraout_D1_03;
  int extraout_D1_04;
  int extraout_D1_05;
  int extraout_D1_06;
  int extraout_D1_07;
  int extraout_D1_08;
  int iVar2;
  int unaff_A5;
  int *piVar3;
  int *piVar4;
  undefined1 *puVar5;
  undefined1 *puVar6;
  int iStack_3e;
  char local_3a [2];
  undefined4 local_38;
  undefined1 auStack_34 [8];
  int local_2c;
  short local_26;
  int local_24;
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  
  piVar3 = (int *)local_3a;
  local_2c = in_D1 + 0xf2;
  iStack_3e = 0x14ba8;
  local_14 = in_D0;
  local_10 = in_D1;
  local_18 = mac_CODE1_312c();
  if (*(int *)(local_2c + 0x2fe) < *(int *)(local_14 + 0xda)) {
    iStack_3e = 0x14be2;
    local_26 = mac_CODE1_0178();
  }
  else {
    iStack_3e = 0x14c0c;
    local_26 = mac_CODE1_0178();
  }
  if ((local_18 < 1000) && (*(char *)(local_14 + 0xe8) == '\x05')) {
    bVar1 = true;
  }
  else {
    bVar1 = false;
  }
  if ((bVar1) && (local_26 < 0x33)) {
    bVar1 = true;
  }
  else {
    bVar1 = false;
  }
  if ((bVar1) && (*(int *)(local_2c + 0x2b2) < 0x7d1)) {
    bVar1 = true;
  }
  else {
    bVar1 = false;
  }
  if ((bVar1) && (*(char *)(unaff_A5 + -0x1423) == '\0')) {
    bVar1 = true;
  }
  else {
    bVar1 = false;
  }
  if (bVar1) {
    iStack_3e = 0x14c8c;
    (*(code *)(unaff_A5 + 0x40a))();
    iStack_3e = unaff_A5 + 0x40a;
    piVar3 = &iStack_3e;
    *(undefined1 *)(unaff_A5 + -0x1423) = 0xff;
  }
  if ((local_18 < 1000) || (*(char *)(local_14 + 0xe8) != '\x05')) {
    bVar1 = false;
  }
  else {
    bVar1 = true;
  }
  if (bVar1) {
    *(undefined1 *)(unaff_A5 + -0x1423) = 0;
  }
  if (local_18 < 0x19) {
    if (*(int *)(local_2c + 0x2b2) < 0x11f8) {
      *(undefined1 *)(unaff_A5 + -0x1421) = 0;
      *(undefined4 *)((int)piVar3 + -4) = 0x14cea;
      mac_CODE1_5d58();
    }
    else if (*(int *)(local_2c + 0x2b2) < 0x17d4) {
      if (*(int *)(local_2c + 0x2b2) < 0x11f8) {
        *(undefined4 *)((int)piVar3 + -4) = 0x14d1c;
        mac_CODE1_4668();
      }
      if (*(char *)(local_2c + 0x31c) != '\0') {
        *(undefined4 *)((int)piVar3 + -4) = 0x14d32;
        mac_CODE1_4668();
      }
    }
  }
  *(undefined1 *)(unaff_A5 + -0x218) = 0;
  puVar6 = (undefined1 *)piVar3;
  for (local_1c = 1; local_1c < 0xb; local_1c = local_1c + 1) {
    *(undefined4 **)(puVar6 + -4) = &local_38;
    *(undefined4 *)(puVar6 + -8) = 0x14d72;
    iVar2 = local_2c;
    mac_CODE1_0138();
    *(short *)(puVar6 + -6) = *(short *)(extraout_D1 + iVar2 + 0xe6) / 0x5b + -0x12;
    *(undefined4 *)(puVar6 + -10) = 0x14d96;
    iVar2 = local_2c;
    mac_CODE1_0138();
    *(short *)(puVar6 + -8) = *(short *)(extraout_D1_00 + iVar2 + 0xe8) / 0x5b;
    puVar6[-10] = 0;
    *(undefined4 *)(puVar6 + -0xe) = local_38;
    *(undefined4 *)(puVar6 + -0x12) = *(undefined4 *)(unaff_A5 + -0x1508);
    if (puVar6[-0x12] != '\0') {
      *(undefined4 *)(puVar6 + -0x14) = 0x14dcc;
      iVar2 = local_2c;
      mac_CODE1_0138();
      *(undefined1 *)(extraout_D1_01 + iVar2 + 0xe4) = 0;
    }
    *(undefined4 *)(puVar6 + -0x14) = 0x14de4;
    iVar2 = local_2c;
    mac_CODE1_0138();
    puVar5 = puVar6 + -0x10;
    if (*(char *)(extraout_D1_02 + iVar2 + 0xe4) != '\0') {
      *(undefined4 *)(puVar6 + -0x14) = 0x14e00;
      mac_CODE1_0138();
      *(undefined4 *)(puVar6 + -0x14) = 0x14e30;
      mac_CODE1_0178();
      *(undefined4 *)(puVar6 + -0x14) = 0x14e3c;
      mac_CODE1_0178();
      if ((extraout_D1b == '\0') || (extraout_D1b == '\x06')) {
        local_24 = 0x32;
      }
      else if ((((extraout_D1b == '\x01') || (extraout_D1b == '\a')) || (extraout_D1b == '\x05')) ||
              (extraout_D1b == '\v')) {
        local_24 = 100;
      }
      else if (((extraout_D1b == '\x02') || (extraout_D1b == '\x04')) ||
              ((extraout_D1b == '\b' || (extraout_D1b == '\n')))) {
        local_24 = 0x96;
      }
      else if ((extraout_D1b == '\x03') || (extraout_D1b == '\t')) {
        local_24 = 200;
      }
      else {
        local_24 = 0x32;
      }
      *(undefined4 *)(puVar6 + -0x14) = 0x14ee6;
      local_3a[0] = extraout_D1b;
      mac_CODE1_0138();
      *(undefined4 *)(puVar6 + -0x14) = 0x14f04;
      mac_CODE1_0138();
      *(undefined4 *)(puVar6 + -0x14) = 0x14f2a;
      local_18 = mac_CODE1_312c();
      puVar5 = puVar6 + -0x10;
      if (local_18 < local_24) {
        *(undefined4 *)(puVar6 + -0x14) = 0x14f48;
        iVar2 = local_2c;
        mac_CODE1_0138();
        *(undefined1 *)(extraout_D1_03 + iVar2 + 0xe4) = 0;
        if (0x32 < local_18) {
          local_18 = 0x32;
        }
        *(char *)(local_14 + 0x1f) =
             *(char *)(local_14 + 0x1f) -
             (('\t' - *(char *)(unaff_A5 + -0x1424)) *
              ('\a' - *(char *)((uint)*(byte *)(local_14 + 0xe8) + unaff_A5 + -0x13de)) +
             ('3' - (char)local_18));
        if ((*(char *)(local_14 + 0x1f) < '\x01') && (*(char *)(unaff_A5 + -0x218) == '\0')) {
          bVar1 = true;
        }
        else {
          bVar1 = false;
        }
        puVar5 = puVar6 + -0x10;
        if (bVar1) {
          *(undefined1 *)(unaff_A5 + -0x218) = 0xff;
          *(undefined4 *)(puVar6 + -0x14) = 0x14fe4;
          (*(code *)(unaff_A5 + 0x452))();
          puVar5 = puVar6 + -0x14;
          *(int *)(puVar6 + -0x14) = unaff_A5 + 0x452;
        }
        if (*(char *)(unaff_A5 + -0x218) == '\0') {
          *(undefined4 *)(puVar5 + -4) = 0x1500c;
          (*(code *)(unaff_A5 + 0x452))();
          piVar4 = (int *)(puVar5 + -4);
          puVar5 = puVar5 + -4;
          *piVar4 = unaff_A5 + 0x452;
        }
      }
    }
    puVar6 = puVar5;
  }
  *(undefined1 *)(unaff_A5 + -0x218) = 0;
  for (local_1c = 1; local_1c <= *(int *)(unaff_A5 + -0x1466); local_1c = local_1c + 1) {
    *(undefined4 *)(puVar6 + -4) = 0x15052;
    iVar2 = local_10;
    mac_CODE1_0138();
    puVar5 = puVar6;
    if (*(int *)(extraout_D1_04 + iVar2 + 0x13c) < 1) {
      *(undefined1 **)(puVar6 + -4) = auStack_34;
      *(undefined4 *)(puVar6 + -8) = 0x15072;
      iVar2 = local_10;
      mac_CODE1_0138();
      *(short *)(puVar6 + -6) = (short)*(undefined4 *)(extraout_D1_05 + iVar2 + 0x140) + -0x5b;
      *(undefined4 *)(puVar6 + -10) = 0x15092;
      iVar2 = local_10;
      mac_CODE1_0138();
      *(short *)(puVar6 + -8) = (short)*(undefined4 *)(extraout_D1_06 + iVar2 + 0x144) + -0x5b;
      *(undefined4 *)(puVar6 + -0xc) = 0x150b2;
      iVar2 = local_10;
      mac_CODE1_0138();
      *(short *)(puVar6 + -10) = (short)*(undefined4 *)(extraout_D1_07 + iVar2 + 0x140) + 0x5b;
      *(undefined4 *)(puVar6 + -0xe) = 0x150d2;
      iVar2 = local_10;
      mac_CODE1_0138();
      *(short *)(puVar6 + -0xc) = (short)*(undefined4 *)(extraout_D1_08 + iVar2 + 0x144) + 0x5b;
      *(undefined4 **)(puVar6 + -0x10) = &local_38;
      *(undefined2 *)(puVar6 + -0x12) = *(undefined2 *)(local_14 + 0xde);
      *(undefined2 *)(puVar6 + -0x14) = *(undefined2 *)(local_14 + 0xe0);
      puVar6[-0x16] = 0;
      *(undefined4 *)(puVar6 + -0x1a) = local_38;
      *(undefined1 **)(puVar6 + -0x1e) = auStack_34;
      puVar5 = puVar6 + -0x1c;
      if (puVar6[-0x1e] != '\0') {
        *(undefined1 *)(local_14 + 0x1f) = 0;
        *(undefined4 *)(puVar6 + -0x20) = 0x15128;
        mac_CODE1_5bd4();
        puVar5 = puVar6 + -0x1c;
        if (*(char *)(unaff_A5 + -0x218) == '\0') {
          *(undefined1 *)(unaff_A5 + -0x218) = 0xff;
          *(undefined4 *)(puVar6 + -0x20) = 0x15154;
          (*(code *)(unaff_A5 + 0x452))();
          puVar5 = puVar6 + -0x20;
          *(int *)(puVar6 + -0x20) = unaff_A5 + 0x452;
        }
      }
    }
    puVar6 = puVar5;
  }
  return;
}


/* CODE segment address 00015164 */

void mac_CODE1_5164(void)

{
  int in_D0;
  
  do {
  } while (0 < in_D0 >> 4);
  return;
}


/* CODE segment address 000151b0 */

void mac_CODE1_51b0(void)

{
  undefined4 *in_D0;
  undefined4 *in_D1;
  
  *in_D1 = *in_D0;
  in_D1[1] = in_D0[1];
  return;
}


/* CODE segment address 000151ba */

void mac_CODE1_51ba(void)

{
  char cVar1;
  int in_D0;
  short sVar2;
  int extraout_D1;
  int extraout_D1_00;
  int extraout_D1_01;
  undefined4 extraout_D1_02;
  undefined4 extraout_D1_03;
  undefined2 extraout_D1w;
  undefined2 extraout_D1w_00;
  short extraout_D1w_01;
  short extraout_D1w_02;
  int iVar3;
  int unaff_A5;
  short *psVar4;
  undefined1 *puVar5;
  undefined1 *puVar6;
  undefined1 *puVar7;
  bool bVar8;
  int local_106 [3];
  undefined2 local_fa [2];
  undefined4 local_f6;
  int aiStack_f2 [2];
  undefined4 local_ea;
  undefined2 local_e6 [2];
  undefined1 local_e2 [4];
  undefined1 auStack_de [4];
  undefined4 uStack_da;
  short local_d6;
  short local_d4;
  undefined4 *puStack_d2;
  int local_ce;
  undefined4 local_ca;
  undefined1 auStack_c6 [14];
  short local_b8;
  short local_b6;
  short local_b4;
  short local_b2;
  undefined4 local_b0;
  short local_ac;
  short local_aa;
  int local_a8;
  int local_a4;
  int local_9c;
  undefined4 uStack_98;
  undefined4 auStack_70 [10];
  int aiStack_48 [10];
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  
  local_9c = 0;
  if (*(char *)(unaff_A5 + -0x1490) == '\0') {
    if (*(char *)(unaff_A5 + -0x148f) == '\0') {
      local_ce = *(int *)(unaff_A5 + -0x1476);
    }
    else {
      local_ce = *(int *)(unaff_A5 + -0x1482);
    }
    if ((*(char *)(in_D0 + 0x40e) == '\0') || (0x13ec < *(int *)(in_D0 + 0x3a4))) {
      bVar8 = false;
    }
    else {
      bVar8 = true;
    }
    if ((bVar8) && (*(char *)(unaff_A5 + -0x1420) == '\0')) {
      bVar8 = true;
    }
    else {
      bVar8 = false;
    }
    if ((bVar8) || (*(char *)(unaff_A5 + -0x148f) == '\0')) {
      bVar8 = true;
    }
    else {
      bVar8 = false;
    }
    if (bVar8) {
      local_10 = in_D0;
      for (local_18 = 0; local_18 <= (short)*(char *)(local_10 + 0x5c2); local_18 = local_18 + 1) {
        puStack_d2 = (undefined4 *)0x15272;
        iVar3 = local_10;
        mac_CODE1_0138();
        if ('\0' < *(char *)(extraout_D1 + iVar3 + 0x5e7)) {
          puStack_d2 = (undefined4 *)0x15290;
          mac_CODE1_0138();
          puStack_d2 = (undefined4 *)0x152ae;
          mac_CODE1_0138();
          puStack_d2 = (undefined4 *)0x152d4;
          local_14 = mac_CODE1_312c();
          if (local_14 < 0xc4e) {
            puStack_d2 = (undefined4 *)0x152f8;
            mac_CODE1_0138();
            puStack_d2 = (undefined4 *)0x15316;
            mac_CODE1_0138();
            puStack_d2 = (undefined4 *)0x1533c;
            sVar2 = mac_CODE1_4158();
            local_a4 = (int)sVar2;
            puStack_d2 = (undefined4 *)0x15354;
            mac_CODE1_0178();
            puStack_d2 = (undefined4 *)0x15382;
            local_a8 = mac_CODE1_0178();
            if ((local_a8 < 0x10f) || (0x167 < local_a8)) {
              bVar8 = false;
            }
            else {
              bVar8 = true;
            }
            bVar8 = !bVar8;
            if (bVar8) {
              if ((local_a8 < 0) || (0x59 < local_a8)) {
                bVar8 = false;
              }
              else {
                bVar8 = true;
              }
              bVar8 = !bVar8;
            }
            if (!bVar8) {
              aiStack_48[local_9c] = local_14;
              puStack_d2 = (undefined4 *)0x153e6;
              iVar3 = local_10;
              mac_CODE1_0138();
              cVar1 = *(char *)(extraout_D1_00 + iVar3 + 0x6b0);
              puStack_d2 = (undefined4 *)0x1540c;
              mac_CODE1_0138();
              puStack_d2 = (undefined4 *)0x1543e;
              mac_CODE1_0178();
              puStack_d2 = (undefined4 *)0x1544e;
              mac_CODE1_0178();
              (&uStack_98)[local_9c] = extraout_D1_01 + (short)cVar1 * 100 + 2000;
              puStack_d2 = (undefined4 *)0x15476;
              mac_CODE1_0178();
              puStack_d2 = (undefined4 *)0x15480;
              mac_CODE1_0138();
              puStack_d2 = (undefined4 *)0x1548e;
              mac_CODE1_0178();
              auStack_70[local_9c] = extraout_D1_02;
              local_9c = local_9c + 1;
            }
          }
        }
      }
      puStack_d2 = &local_ca;
      local_d4 = *(short *)(local_10 + 0x482) / 0x5b + 0x12;
      local_d6 = *(short *)(local_10 + 0x484) / 0x5b;
      psVar4 = &local_d6;
      for (local_18 = 0; local_18 < 0xc; local_18 = local_18 + 1) {
        *(undefined1 *)((int)psVar4 + -2) = 0;
        *(undefined4 *)((int)psVar4 + -6) = local_ca;
        *(int *)((int)psVar4 + -10) = local_18 * 8 + unaff_A5 + -0x216;
        if (*(char *)((int)psVar4 + -10) != '\0') {
          local_aa = (*(short *)(local_18 * 8 + unaff_A5 + -0x156a) +
                      *(short *)(local_18 * 8 + unaff_A5 + -0x156e) + -0x26) * 0x2e;
          local_ac = (*(short *)(local_18 * 8 + unaff_A5 + -0x156c) +
                     *(short *)(local_18 * 8 + unaff_A5 + -0x1570)) * 0x2e;
          *(undefined4 *)((int)psVar4 + -0xc) = 0x15586;
          local_14 = mac_CODE1_312c();
          if (local_14 < 0xdac) {
            *(undefined4 *)((int)psVar4 + -0xc) = 0x155ba;
            sVar2 = mac_CODE1_4158();
            local_a4 = (int)sVar2;
            *(undefined4 *)((int)psVar4 + -0xc) = 0x155d2;
            mac_CODE1_0178();
            *(undefined4 *)((int)psVar4 + -0xc) = 0x15600;
            local_a8 = mac_CODE1_0178();
            if ((local_a8 < 0x10f) || (0x167 < local_a8)) {
              bVar8 = false;
            }
            else {
              bVar8 = true;
            }
            bVar8 = !bVar8;
            if (bVar8) {
              if ((local_a8 < 0) || (0x59 < local_a8)) {
                bVar8 = false;
              }
              else {
                bVar8 = true;
              }
              bVar8 = !bVar8;
            }
            if (!bVar8) {
              aiStack_48[local_9c] = local_14;
              (&uStack_98)[local_9c] = *(int *)(local_18 * 4 + unaff_A5 + -0x14c0) + 500;
              *(undefined4 *)((int)psVar4 + -0xc) = 0x1568a;
              mac_CODE1_0178();
              *(undefined4 *)((int)psVar4 + -0xc) = 0x15694;
              mac_CODE1_0138();
              *(undefined4 *)((int)psVar4 + -0xc) = 0x156a2;
              mac_CODE1_0178();
              auStack_70[local_9c] = extraout_D1_03;
              local_9c = local_9c + 1;
            }
          }
        }
        psVar4 = (short *)((int)psVar4 + -8);
      }
      if (local_9c == 0) {
        if ((*(int *)(local_10 + 0x3a4) < 0x1194) || (0x13eb < *(int *)(local_10 + 0x3a4))) {
          bVar8 = false;
        }
        else {
          bVar8 = true;
        }
        bVar8 = !bVar8;
        if (!bVar8) {
          bVar8 = *(char *)(local_10 + 0x412) == '\0';
        }
        if (bVar8) {
          if (*(char *)(unaff_A5 + -0x217) != '\0') {
            *(int *)((int)psVar4 + -4) = local_ce;
            *(undefined1 *)(unaff_A5 + -0x217) = 0;
            if (*(char *)(unaff_A5 + -0x148f) == '\0') {
              *(short **)((int)psVar4 + -8) = &local_b8;
              *(undefined2 *)((int)psVar4 + -10) = 0;
              *(undefined2 *)((int)psVar4 + -0xc) = 0;
              *(undefined2 *)((int)psVar4 + -0xe) = 0x1fc;
              *(undefined2 *)((int)psVar4 + -0x10) = 0x45;
            }
            else {
              *(short **)((int)psVar4 + -8) = &local_b8;
              *(undefined2 *)((int)psVar4 + -10) = 0;
              *(undefined2 *)((int)psVar4 + -0xc) = 0;
              *(undefined2 *)((int)psVar4 + -0xe) = 0x1fc;
              *(undefined2 *)((int)psVar4 + -0x10) = *(undefined2 *)(unaff_A5 + -0x142c);
            }
            if (*(char *)(unaff_A5 + -0x1428) == '\0') {
              *(short **)((int)psVar4 + -0x14) = &local_b8;
              *(int *)((int)psVar4 + -0x18) = unaff_A5 + -0x14e0;
            }
            else {
              *(short **)((int)psVar4 + -0x14) = &local_b8;
              *(int *)((int)psVar4 + -0x18) = unaff_A5 + -0x14d0;
            }
            *(undefined4 *)((int)psVar4 + -0x1c) = 0x15bce;
            mac_CODE1_5cac();
          }
        }
        else {
          *(undefined4 *)((int)psVar4 + -4) = *(undefined4 *)(unaff_A5 + -0x1482);
          *(short **)((int)psVar4 + -8) = &local_b8;
          *(undefined2 *)((int)psVar4 + -10) = 0;
          *(undefined2 *)((int)psVar4 + -0xc) = *(undefined2 *)(unaff_A5 + -0x142c);
          *(undefined2 *)((int)psVar4 + -0xe) = 0x1fe;
          *(undefined2 *)((int)psVar4 + -0x10) = 0x45;
          *(short **)((int)psVar4 + -0x14) = &local_b8;
          *(int *)((int)psVar4 + -0x18) = unaff_A5 + -0x14d8;
          *(short **)((int)psVar4 + -0x1c) = &local_b8;
          *(undefined2 *)((int)psVar4 + -0x1e) = 0;
          *(undefined2 *)((int)psVar4 + -0x20) = 0;
          *(undefined2 *)((int)psVar4 + -0x22) = 0x1fe;
          *(undefined2 *)((int)psVar4 + -0x24) = *(undefined2 *)(unaff_A5 + -0x142c);
          if (*(char *)(unaff_A5 + -0x1428) == '\0') {
            *(short **)((int)psVar4 + -0x28) = &local_b8;
            *(int *)((int)psVar4 + -0x2c) = unaff_A5 + -0x14e0;
          }
          else {
            *(short **)((int)psVar4 + -0x28) = &local_b8;
            *(int *)((int)psVar4 + -0x2c) = unaff_A5 + -0x14d0;
          }
          *(undefined4 *)((int)psVar4 + -0x30) = 0x15b64;
          mac_CODE1_5cac();
        }
      }
      else {
        *(int *)((int)psVar4 + -4) = local_ce;
        *(int *)((int)psVar4 + -8) = unaff_A5 + -0x13f8;
        if (*(char *)(unaff_A5 + -0x148f) == '\0') {
          *(short **)((int)psVar4 + -0xc) = &local_b8;
          *(undefined2 *)((int)psVar4 + -0xe) = 0;
          *(undefined2 *)((int)psVar4 + -0x10) = 0;
          *(undefined2 *)((int)psVar4 + -0x12) = 0x1fc;
          *(undefined2 *)((int)psVar4 + -0x14) = 0x45;
        }
        else {
          *(short **)((int)psVar4 + -0xc) = &local_b8;
          *(undefined2 *)((int)psVar4 + -0xe) = 0;
          *(undefined2 *)((int)psVar4 + -0x10) = 0;
          *(undefined2 *)((int)psVar4 + -0x12) = 0x1fc;
          *(undefined2 *)((int)psVar4 + -0x14) = *(undefined2 *)(unaff_A5 + -0x142c);
        }
        if (*(char *)(unaff_A5 + -0x1428) == '\0') {
          *(short **)((int)psVar4 + -0x18) = &local_b8;
          *(int *)((int)psVar4 + -0x1c) = unaff_A5 + -0x14e0;
        }
        else {
          *(short **)((int)psVar4 + -0x18) = &local_b8;
          *(int *)((int)psVar4 + -0x1c) = unaff_A5 + -0x14d0;
        }
        puVar5 = (undefined1 *)((int)psVar4 + -0x1c);
        for (local_20 = local_9c >> 1; 0 < local_20; local_20 = local_20 >> 1) {
          for (local_18 = local_20; local_18 < local_9c; local_18 = local_18 + 1) {
            local_1c = local_18 - local_20;
            while( true ) {
              if ((local_1c < 0) || (aiStack_48[local_1c] <= aiStack_48[local_20 + local_1c])) {
                bVar8 = false;
              }
              else {
                bVar8 = true;
              }
              if (!bVar8) break;
              *(undefined4 *)((int)psVar4 + -0x20) = 0x1580a;
              mac_CODE1_5f48();
              *(undefined4 *)((int)psVar4 + -0x20) = 0x1582e;
              mac_CODE1_5f48();
              *(undefined4 *)((int)psVar4 + -0x20) = 0x15852;
              mac_CODE1_5f48();
              local_1c = local_1c - local_20;
            }
          }
        }
        for (local_18 = local_9c + -1; -1 < local_18; local_18 = local_18 + -1) {
          *(undefined4 *)(puVar5 + -4) = 0;
          *(undefined2 *)(puVar5 + -6) = *(undefined2 *)((int)&uStack_98 + local_18 * 4 + 2);
          local_b0 = *(undefined4 *)(puVar5 + -6);
          *(undefined4 *)(puVar5 + -6) = 0x158b0;
          mac_CODE1_51b0();
          if ((int)(&uStack_98)[local_18] < 600) {
            local_b2 = local_b2 << 1;
            local_b4 = local_b4 << 1;
          }
          *(short **)(puVar5 + -6) = &local_b8;
          *(undefined4 *)(puVar5 + -10) = 0x158f4;
          mac_CODE1_0138();
          *(undefined4 *)(puVar5 + -10) = 0x15902;
          mac_CODE1_0178();
          *(undefined2 *)(puVar5 + -8) = extraout_D1w;
          *(undefined4 *)(puVar5 + -0xc) = 0x15928;
          mac_CODE1_0138();
          *(undefined4 *)(puVar5 + -0xc) = 0x15936;
          mac_CODE1_0178();
          *(undefined2 *)(puVar5 + -10) = extraout_D1w_00;
          if ((int)(&uStack_98)[local_18] < 600) {
            *(short **)(puVar5 + -0xe) = &local_b8;
            *(short *)(puVar5 + -0x10) =
                 (short)auStack_70[local_18] - ((short)(local_b6 + local_b2 + -0x1e) >> 1);
            sVar2 = (short)*(undefined4 *)(unaff_A5 + -0x142e) - local_b4;
            *(undefined4 *)(puVar5 + -0x14) = 0x159a8;
            mac_CODE1_0138();
            *(undefined4 *)(puVar5 + -0x14) = 0x159ba;
            mac_CODE1_0178();
            *(short *)(puVar5 + -0x12) = extraout_D1w_01 + 2 + sVar2;
          }
          else {
            *(short **)(puVar5 + -0xe) = &local_b8;
            *(short *)(puVar5 + -0x10) =
                 (short)auStack_70[local_18] - ((short)(local_b6 + local_b2 + -0xe) >> 1);
            sVar2 = (short)*(undefined4 *)(unaff_A5 + -0x142e) - local_b4;
            *(undefined4 *)(puVar5 + -0x14) = 0x15a1c;
            mac_CODE1_0138();
            *(undefined4 *)(puVar5 + -0x14) = 0x15a2e;
            mac_CODE1_0178();
            *(short *)(puVar5 + -0x12) = extraout_D1w_02 + 2 + sVar2;
          }
          puVar5[-0x14] = 0;
          *(short **)(puVar5 + -0x18) = &local_b8;
          *(undefined4 *)(puVar5 + -0x1c) = *(undefined4 *)(unaff_A5 + -0x1504);
          puVar6 = puVar5 + -0x1a;
          if ((puVar5[-0x1c] == '\0') || (*(int *)(unaff_A5 + -0x142e) <= (int)local_b8)) {
            bVar8 = false;
          }
          else {
            bVar8 = true;
          }
          if (bVar8) {
            *(undefined4 *)(puVar5 + -0x1e) = local_b0;
            puVar6 = puVar5 + -0x22;
            *(short **)(puVar5 + -0x22) = &local_b8;
          }
          *(undefined4 *)(puVar6 + -4) = 0x15a78;
          mac_CODE1_20de();
          puVar5 = puVar6 + -4;
          *(int *)(puVar6 + -4) = local_ce;
        }
        puVar7 = puVar5;
        if (*(char *)(unaff_A5 + -0x148f) != '\0') {
          *(short **)(puVar5 + -4) = &local_b8;
          *(undefined2 *)(puVar5 + -6) = 0;
          *(undefined2 *)(puVar5 + -8) = *(undefined2 *)(unaff_A5 + -0x142c);
          *(undefined2 *)(puVar5 + -10) = 0x1fe;
          *(undefined2 *)(puVar5 + -0xc) = 0x45;
          *(short **)(puVar5 + -0x10) = &local_b8;
          puVar7 = puVar5 + -0x14;
          *(int *)(puVar5 + -0x14) = unaff_A5 + -0x14d8;
          *(undefined4 *)(puVar5 + -0x18) = 0x15aac;
          mac_CODE1_5cac();
        }
        *(undefined1 **)(puVar7 + -4) = auStack_c6;
        *(int *)(puVar7 + -8) = unaff_A5 + -0x13f8;
        *(int *)(puVar7 + -0xc) = local_ce + 2;
        *(int *)(puVar7 + -0x10) = unaff_A5 + -0x13f2;
        *(int *)(puVar7 + -0x14) = unaff_A5 + -0x13f2;
        *(undefined2 *)(puVar7 + -0x16) = 0;
        *(undefined4 *)(puVar7 + -0x1a) = 0;
        *(undefined1 *)(unaff_A5 + -0x217) = 0xff;
      }
    }
  }
  return;
}


/* CODE segment address 00015bd4 */

void mac_CODE1_5bd4(void)

{
  int in_D0;
  int in_D1;
  int extraout_D1;
  int extraout_D1_00;
  int extraout_D1_01;
  int extraout_D1_02;
  int extraout_D1_03;
  int extraout_D1_04;
  int iVar1;
  int iVar2;
  int unaff_A5;
  undefined4 local_18;
  
  for (local_18 = in_D1; local_18 < *(int *)(unaff_A5 + -0x1466); local_18 = local_18 + 1) {
    iVar1 = in_D0;
    mac_CODE1_0138();
    iVar1 = extraout_D1 + iVar1;
    iVar2 = in_D0;
    mac_CODE1_0138();
    *(undefined4 *)(extraout_D1_00 + iVar2 + 0x4e) = *(undefined4 *)(iVar1 + 0x4e);
    iVar1 = in_D0;
    mac_CODE1_0138();
    iVar1 = extraout_D1_01 + iVar1;
    iVar2 = in_D0;
    mac_CODE1_0138();
    *(undefined4 *)(extraout_D1_02 + iVar2 + 0x52) = *(undefined4 *)(iVar1 + 0x52);
    iVar1 = in_D0;
    mac_CODE1_0138();
    iVar1 = extraout_D1_03 + iVar1;
    iVar2 = in_D0;
    mac_CODE1_0138();
    *(undefined4 *)(extraout_D1_04 + iVar2 + 0x4a) = *(undefined4 *)(iVar1 + 0x4a);
  }
  *(undefined1 *)(in_D0 + 1) = *(undefined1 *)(unaff_A5 + -0x1463);
  *(int *)(unaff_A5 + -0x1466) = *(int *)(unaff_A5 + -0x1466) + -1;
  return;
}


/* CODE segment address 00015cac */

void mac_CODE1_5cac(void)

{
  return;
}


/* CODE segment address 00015d58 */

void mac_CODE1_5d58(void)

{
  undefined4 uVar1;
  
  uVar1 = 0xffffffff;
  mac_CODE1_01ee(0,7000,0);
  mac_CODE1_020a(0,0,0,uVar1);
  return;
}


/* CODE segment address 00015da6 */

int mac_CODE1_5da6(void)

{
  int iVar1;
  int in_D0;
  undefined4 local_14;
  
  local_14 = 0;
  iVar1 = local_14;
  do {
    local_14 = iVar1;
    iVar1 = local_14 + 1;
  } while (*(char *)(local_14 + in_D0) != '\0');
  return local_14;
}


/* CODE segment address 00015dda */

void mac_CODE1_5dda(void)

{
  char cVar1;
  char *in_D0;
  char *in_D1;
  char *local_14;
  char *local_10;
  
  local_14 = in_D0;
  local_10 = in_D1;
  do {
    *local_14 = *local_10;
    cVar1 = *local_10;
    local_14 = local_14 + 1;
    local_10 = local_10 + 1;
  } while (cVar1 != '\0');
  return;
}


/* CODE segment address 00015e0e */

void mac_CODE1_5e0e(void)

{
  int in_D0;
  int in_D1;
  char *pcVar1;
  int local_1c;
  int local_18;
  
  local_1c = 0;
  for (local_18 = 0; *(char *)(local_18 + in_D0) != '\0'; local_18 = local_18 + 1) {
  }
  do {
    pcVar1 = (char *)(local_1c + in_D1);
    *(char *)(local_18 + in_D0) = *pcVar1;
    local_1c = local_1c + 1;
    local_18 = local_18 + 1;
  } while (*pcVar1 != '\0');
  return;
}


/* CODE segment address 00015e70 */

undefined2 mac_CODE1_5e70(void)

{
  undefined2 uVar1;
  undefined1 *puVar2;
  undefined2 in_D1w;
  short sVar3;
  undefined2 *unaff_D2;
  undefined4 in_A0;
  undefined1 *puVar4;
  undefined2 local_e;
  
  sVar3 = 0xf;
  puVar2 = &stack0xfffffff4;
  do {
    puVar4 = puVar2;
    *(undefined2 *)(puVar4 + -2) = 0;
    sVar3 = sVar3 + -1;
    puVar2 = puVar4 + -2;
  } while (sVar3 != -1);
  *(undefined4 *)(puVar4 + -6) = 0x15e84;
  mac_CODE1_01ee();
  *(undefined4 *)(puVar4 + 0x10) = in_A0;
  *(undefined2 *)(puVar4 + 0x14) = in_D1w;
  puVar4[0x19] = 3;
  uVar1 = *(undefined2 *)(puVar4 + 0xe);
  *unaff_D2 = *(undefined2 *)(puVar4 + 0x16);
  *(undefined4 *)(puVar4 + -6) = 0x15ea6;
  mac_CODE1_020a();
  return uVar1;
}


/* CODE segment address 00015eb4 */

undefined2 mac_CODE1_5eb4(void)

{
  undefined1 *puVar1;
  undefined2 in_D0w;
  undefined4 in_D1;
  undefined4 unaff_D2;
  short sVar2;
  undefined1 *puVar3;
  undefined2 local_6;
  
  sVar2 = 0x18;
  puVar1 = &stack0xfffffffc;
  do {
    puVar3 = puVar1;
    *(undefined2 *)(puVar3 + -2) = 0;
    sVar2 = sVar2 + -1;
    puVar1 = puVar3 + -2;
  } while (sVar2 != -1);
  *(undefined2 *)(puVar3 + 0x16) = in_D0w;
  *(undefined4 *)(puVar3 + 0x22) = in_D1;
  *(undefined4 *)(puVar3 + 0x1e) = unaff_D2;
  return *(undefined2 *)(puVar3 + 0xe);
}


/* CODE segment address 00015ee0 */

void mac_CODE1_5ee0(void)

{
  undefined1 *puVar1;
  undefined2 in_D0w;
  undefined4 in_D1;
  undefined4 unaff_D2;
  short sVar2;
  undefined1 *puVar3;
  undefined2 local_6;
  
  sVar2 = 0x18;
  puVar1 = &stack0xfffffffc;
  do {
    puVar3 = puVar1;
    *(undefined2 *)(puVar3 + -2) = 0;
    sVar2 = sVar2 + -1;
    puVar1 = puVar3 + -2;
  } while (sVar2 != -1);
  *(undefined2 *)(puVar3 + 0x16) = in_D0w;
  *(undefined4 *)(puVar3 + 0x22) = in_D1;
  *(undefined4 *)(puVar3 + 0x1e) = unaff_D2;
  return;
}


/* CODE segment address 00015f08 */

void mac_CODE1_5f08(void)

{
  undefined1 *puVar1;
  undefined2 in_D0w;
  short sVar2;
  undefined1 *puVar3;
  
  sVar2 = 0xc;
  puVar1 = (undefined1 *)register0x0000003c;
  do {
    puVar3 = puVar1;
    *(undefined2 *)(puVar3 + -2) = 0;
    sVar2 = sVar2 + -1;
    puVar1 = puVar3 + -2;
  } while (sVar2 != -1);
  *(undefined2 *)(puVar3 + 0x16) = in_D0w;
  return;
}


/* CODE segment address 00015f20 */

undefined2 mac_CODE1_5f20(void)

{
  undefined1 *puVar1;
  undefined2 in_D0w;
  undefined2 in_D1w;
  undefined4 unaff_D2;
  short sVar2;
  undefined1 *puVar3;
  undefined2 local_6;
  
  sVar2 = 0x18;
  puVar1 = &stack0xfffffffc;
  do {
    puVar3 = puVar1;
    *(undefined2 *)(puVar3 + -2) = 0;
    sVar2 = sVar2 + -1;
    puVar1 = puVar3 + -2;
  } while (sVar2 != -1);
  *(undefined2 *)(puVar3 + 0x16) = in_D0w;
  *(undefined2 *)(puVar3 + 0x2a) = in_D1w;
  *(undefined4 *)(puVar3 + 0x2c) = unaff_D2;
  return *(undefined2 *)(puVar3 + 0xe);
}


/* CODE segment address 00015f48 */

void mac_CODE1_5f48(void)

{
  undefined4 uVar1;
  undefined4 *in_D0;
  undefined4 *in_D1;
  
  uVar1 = *in_D0;
  *in_D0 = *in_D1;
  *in_D1 = uVar1;
  return;
}


/* CODE segment address 0001600a */

undefined4 mac_CODE1_600a(void)

{
  undefined4 uVar1;
  
  if (DAT_00400009 < '\0') {
    uVar1 = 0xffffffff;
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}


