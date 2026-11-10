/* CODE segment address 00010000 */

uint mac_CODE5_0000(void)

{
  uint uVar1;
  int *piVar2;
  uint uVar3;
  int unaff_A5;
  undefined1 *puVar4;
  int local_38 [4];
  undefined2 local_28;
  undefined4 local_26;
  uint local_22;
  char acStack_1e [12];
  short local_12;
  undefined4 local_10;
  
  for (local_22 = 0; (int)local_22 < 0xb; local_22 = local_22 + 1) {
    acStack_1e[local_22] = *(char *)(local_22 + unaff_A5 + -0x223);
  }
  local_26 = 0;
  local_28 = 0x13f6;
  local_38[3] = 0;
  local_10 = 0xffffffff;
  for (local_22 = 0; piVar2 = local_38 + 3, (int)local_22 < 0xb; local_22 = local_22 + 1) {
    (*(code *)(unaff_A5 + 0x38a))();
  }
  while( true ) {
    while( true ) {
      puVar4 = (undefined1 *)piVar2;
      *(undefined4 *)(puVar4 + -4) = 0;
      *(short **)(puVar4 + -8) = &local_12;
      if (local_12 / 3 == 0) break;
      *(undefined4 *)(puVar4 + -0xc) = 0x10154;
      (*(code *)(unaff_A5 + 0x38a))();
      *(undefined4 *)(puVar4 + -0xc) = 0x10172;
      (*(code *)(unaff_A5 + 0x38a))();
      *(undefined4 *)(puVar4 + -0xc) = 0x10190;
      (*(code *)(unaff_A5 + 0x38a))();
      *(undefined4 *)(puVar4 + -0xc) = 0x101a4;
      (*(code *)(unaff_A5 + 0x38a))();
      acStack_1e[(short)(local_12 / 3 + -1)] = (char)(local_12 % 3) + '\x01';
      piVar2 = (int *)(puVar4 + -8);
    }
    uVar3 = (int)local_12 % 3;
    uVar1 = (int)local_12 / 3 << 0x10;
    if ((short)uVar3 == 1) break;
    piVar2 = (int *)(puVar4 + -8);
    if ((short)uVar3 == 2) {
      *(undefined4 *)(puVar4 + -0xc) = local_10;
      return uVar1 | uVar3 & 0xff00;
    }
  }
  uVar3 = uVar1 | uVar3 & 0xffff;
  for (local_22 = 0; (int)local_22 < 0xb; local_22 = local_22 + 1) {
    *(char *)(local_22 + unaff_A5 + -0x223) = acStack_1e[local_22];
    uVar3 = local_22;
  }
  *(undefined4 *)(puVar4 + -0xc) = local_10;
  return CONCAT31((int3)(uVar3 >> 8),1);
}


/* CODE segment address 000101e0 */

uint mac_CODE5_01e0(void)

{
  char cVar1;
  int *piVar2;
  undefined2 extraout_D0u;
  undefined2 extraout_D0u_00;
  undefined2 extraout_D0u_01;
  int in_D0;
  uint uVar3;
  short sVar4;
  int extraout_D1;
  int extraout_D1_00;
  int iVar5;
  char *pcVar6;
  int unaff_A5;
  undefined1 *puVar7;
  int local_5a [4];
  undefined2 local_4a;
  undefined2 local_48;
  undefined2 local_46;
  undefined2 local_44;
  int iStack_42;
  undefined4 local_3e;
  undefined4 local_3a;
  undefined2 local_36;
  undefined4 local_34;
  int local_30;
  int local_2c;
  undefined1 local_28;
  undefined1 local_27;
  undefined1 auStack_26 [5];
  char acStack_21 [5];
  undefined1 auStack_1c [6];
  short local_16;
  undefined4 local_14;
  int local_10;
  
  local_30 = 0;
  local_34 = 0;
  local_36 = 0x145a;
  local_3a = 0;
  local_14 = 0xffffffff;
  local_3e = 0xffffffff;
  iStack_42 = unaff_A5 + -0x14d8;
  local_44 = 10;
  local_46 = 0x56;
  local_48 = 0x1a4;
  local_4a = 0x56;
  local_5a[3] = unaff_A5 + -0x14e0;
  local_10 = in_D0;
  (*(code *)(unaff_A5 + 0x38a))();
  (*(code *)(unaff_A5 + 0x38a))();
  uVar3 = mac_CODE5_0602();
  piVar2 = local_5a + 3;
  while( true ) {
    puVar7 = (undefined1 *)piVar2;
    *(undefined4 *)(puVar7 + -4) = 0;
    *(short **)(puVar7 + -8) = &local_16;
    uVar3 = CONCAT22((short)(uVar3 >> 0x10),local_16);
    if (local_16 == 1) {
      for (local_2c = 1; cVar1 = *(char *)(local_10 + 0x5c2), local_2c <= (short)cVar1;
          local_2c = local_2c + 1) {
        *(undefined4 *)(puVar7 + -0xc) = 0x102e2;
        iVar5 = local_10;
        (*(code *)(unaff_A5 + 0xe2))();
        pcVar6 = (char *)((uint)*(byte *)(extraout_D1 + iVar5 + 0x6b0) + unaff_A5 + -0x13e8);
        *(undefined4 *)(puVar7 + -0xc) = 0x1030a;
        iVar5 = local_10;
        (*(code *)(unaff_A5 + 0xe2))();
        *(int *)(extraout_D1_00 + iVar5 + 0x6b6) = (int)(short)*pcVar6;
      }
      *(undefined4 *)(puVar7 + -0xc) = local_14;
      return CONCAT31((int3)(cVar1 >> 7),1);
    }
    if (local_16 == 2) break;
    if ((((local_16 == 3) || (local_16 == 4)) || (local_16 == 5)) ||
       ((local_16 == 6 || (local_16 == 7)))) {
      local_30 = (int)(short)(local_16 + -3);
      *(undefined4 *)(puVar7 + -0xc) = 0x10358;
      uVar3 = mac_CODE5_0602();
      piVar2 = (int *)(puVar7 + -8);
    }
    else if (((local_16 == 8) || (local_16 == 9)) || (local_16 == 10)) {
      *(undefined4 *)(puVar7 + -0xc) = 0x1036c;
      (*(code *)(unaff_A5 + 0x38a))();
      *(undefined4 *)(puVar7 + -0xc) = 0x1037c;
      (*(code *)(unaff_A5 + 0x38a))();
      *(undefined4 *)(puVar7 + -0xc) = 0x1038c;
      (*(code *)(unaff_A5 + 0x38a))();
      *(undefined4 *)(puVar7 + -0xc) = 0x103a0;
      (*(code *)(unaff_A5 + 0x38a))();
      sVar4 = (local_16 + -7) * 8;
      uVar3 = CONCAT22(extraout_D0u,sVar4);
      local_27 = (undefined1)sVar4;
      piVar2 = (int *)(puVar7 + -8);
    }
    else if (((local_16 == 0xb) || (local_16 == 0xc)) || (local_16 == 0xd)) {
      *(undefined4 *)(puVar7 + -0xc) = 0x103c0;
      (*(code *)(unaff_A5 + 0x38a))();
      *(undefined4 *)(puVar7 + -0xc) = 0x103d0;
      (*(code *)(unaff_A5 + 0x38a))();
      *(undefined4 *)(puVar7 + -0xc) = 0x103e0;
      (*(code *)(unaff_A5 + 0x38a))();
      *(undefined4 *)(puVar7 + -0xc) = 0x103f4;
      (*(code *)(unaff_A5 + 0x38a))();
      uVar3 = CONCAT22(extraout_D0u_00,local_16 + -10);
      local_28 = (undefined1)(local_16 + -10);
      piVar2 = (int *)(puVar7 + -8);
    }
    else if (((local_16 == 0xe) || (local_16 == 0xf)) ||
            (((local_16 == 0x10 || ((local_16 == 0x11 || (local_16 == 0x12)))) || (local_16 == 0x13)
             ))) {
      *(undefined4 *)(puVar7 + -0xc) = 0x10414;
      (*(code *)(unaff_A5 + 0x38a))();
      *(undefined4 *)(puVar7 + -0xc) = 0x10424;
      (*(code *)(unaff_A5 + 0x38a))();
      *(undefined4 *)(puVar7 + -0xc) = 0x10434;
      (*(code *)(unaff_A5 + 0x38a))();
      *(undefined4 *)(puVar7 + -0xc) = 0x10444;
      (*(code *)(unaff_A5 + 0x38a))();
      *(undefined4 *)(puVar7 + -0xc) = 0x10454;
      (*(code *)(unaff_A5 + 0x38a))();
      *(undefined4 *)(puVar7 + -0xc) = 0x10464;
      (*(code *)(unaff_A5 + 0x38a))();
      *(undefined4 *)(puVar7 + -0xc) = 0x10478;
      (*(code *)(unaff_A5 + 0x38a))();
      uVar3 = (short)(local_16 + -0xb) * 5;
      auStack_26[local_30] = (char)uVar3;
      piVar2 = (int *)(puVar7 + -8);
    }
    else if (local_16 == 0x14) {
      if (acStack_21[local_30] == '\0') {
        acStack_21[local_30] = -1;
        *(undefined4 *)(puVar7 + -0xc) = 0x104de;
        uVar3 = (*(code *)(unaff_A5 + 0x38a))();
        piVar2 = (int *)(puVar7 + -8);
      }
      else {
        acStack_21[local_30] = '\0';
        *(undefined4 *)(puVar7 + -0xc) = 0x104ba;
        uVar3 = (*(code *)(unaff_A5 + 0x38a))();
        piVar2 = (int *)(puVar7 + -8);
      }
    }
    else if (((local_16 == 0x15) || (local_16 == 0x16)) ||
            (piVar2 = (int *)(puVar7 + -8), local_16 == 0x17)) {
      *(undefined4 *)(puVar7 + -0xc) = 0x104f2;
      (*(code *)(unaff_A5 + 0x38a))();
      *(undefined4 *)(puVar7 + -0xc) = 0x10502;
      (*(code *)(unaff_A5 + 0x38a))();
      *(undefined4 *)(puVar7 + -0xc) = 0x10512;
      (*(code *)(unaff_A5 + 0x38a))();
      *(undefined4 *)(puVar7 + -0xc) = 0x10526;
      (*(code *)(unaff_A5 + 0x38a))();
      uVar3 = CONCAT22(extraout_D0u_01,local_16 + -0x14);
      auStack_1c[local_30] = (char)(local_16 + -0x14);
      piVar2 = (int *)(puVar7 + -8);
    }
  }
  *(undefined4 *)(puVar7 + -0xc) = local_14;
  return uVar3 & 0xffffff00;
}


/* CODE segment address 00010602 */

void mac_CODE5_0602(void)

{
  short in_D1w;
  int unaff_D2;
  int unaff_A5;
  undefined2 local_1a;
  
  for (local_1a = 3; local_1a < 8; local_1a = local_1a + 1) {
    (*(code *)(unaff_A5 + 0x38a))();
  }
  for (local_1a = 0xe; local_1a < 0x18; local_1a = local_1a + 1) {
    (*(code *)(unaff_A5 + 0x38a))();
  }
  (*(code *)(unaff_A5 + 0x38a))();
  (*(code *)(unaff_A5 + 0x38a))();
  if (*(char *)((short)(in_D1w + -3) + unaff_D2 + 7) == '\0') {
    (*(code *)(unaff_A5 + 0x38a))();
  }
  else {
    (*(code *)(unaff_A5 + 0x38a))();
  }
  (*(code *)(unaff_A5 + 0x38a))();
  return;
}


