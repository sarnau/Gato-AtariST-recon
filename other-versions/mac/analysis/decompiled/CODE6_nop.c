/* CODE segment address 00010000 */

undefined1 mac_CODE6_0000(void)

{
  undefined1 *puVar1;
  int unaff_A5;
  undefined1 local_1e;
  short local_1c [3];
  undefined1 auStack_16 [14];
  
  local_1e = 0;
  (*(code *)(unaff_A5 + 0x7a))();
  local_1c[1] = -1;
  local_1c[2] = -1;
  puVar1 = auStack_16;
  (*(code *)(unaff_A5 + 0xa2))(0,5000,0);
  (*(code *)(unaff_A5 + 0x32))(0,0,0,puVar1);
  if (local_1c[0] == 1) {
    mac_CODE6_025c(local_1c,0);
    local_1e = 0xff;
  }
  else if ((local_1c[0] != 2) && (local_1c[0] == 3)) {
    mac_CODE6_0180();
  }
  return local_1e;
}


/* CODE segment address 000100ae */

void mac_CODE6_00ae(void)

{
  short local_12 [5];
  
  local_12[1] = -1;
  local_12[2] = -1;
  if (local_12[0] == 1) {
    mac_CODE6_052e(0xffffffff,local_12,0,0,0x138b,0);
  }
  return;
}


/* CODE segment address 00010104 */

undefined1 mac_CODE6_0104(void)

{
  short **ppsVar1;
  undefined1 local_30 [2];
  undefined4 local_2e;
  short *psStack_2a;
  undefined4 local_26;
  undefined4 local_22;
  undefined2 local_1e;
  undefined4 local_1c;
  undefined1 local_18;
  short local_16;
  undefined4 local_14;
  
  local_18 = 0;
  local_1c = 0;
  local_1e = 0x1389;
  local_22 = 0;
  local_14 = 0xffffffff;
  local_26 = 0;
  psStack_2a = &local_16;
  ppsVar1 = &psStack_2a;
  if (local_16 == 1) {
    local_2e = 0x10152;
    mac_CODE6_025c();
    local_18 = 0xff;
    ppsVar1 = (short **)local_30;
  }
  *(undefined4 *)((int)ppsVar1 + -4) = local_14;
  return local_18;
}


/* CODE segment address 00010180 */

void mac_CODE6_0180(void)

{
  char in_D1b;
  int unaff_A5;
  
  DAT_0001057a = in_D1b + '0';
  (*(code *)(unaff_A5 + 0x192))();
  (*(code *)(unaff_A5 + 0xaa))();
  (*(code *)(unaff_A5 + 0xaa))();
  (*(code *)(unaff_A5 + 0xaa))();
  (*(code *)(unaff_A5 + 0xaa))();
  (*(code *)(unaff_A5 + 0xaa))();
  (*(code *)(unaff_A5 + 0xaa))();
  (*(code *)(unaff_A5 + 0xaa))();
  (*(code *)(unaff_A5 + 0x1ba))();
  return;
}


/* CODE segment address 0001025c */

int mac_CODE6_025c(void)

{
  int in_D0;
  int iVar1;
  int in_D1;
  int unaff_A5;
  undefined1 *puVar2;
  undefined1 local_78 [12];
  undefined1 local_6c [66];
  undefined4 local_2a;
  int local_22;
  int local_1e;
  undefined *local_1a;
  int local_14;
  undefined4 local_10;
  
  local_22 = 0;
  local_1a = &DAT_00010576;
  local_10._3_1_ = (char)in_D1;
  DAT_0001057a = (char)local_10 + '0';
  local_2a = 0x10298;
  local_14 = in_D0;
  local_10 = in_D1;
  (*(code *)(unaff_A5 + 0x192))();
  local_2a = 0x102ac;
  (*(code *)(unaff_A5 + 0x5a))();
  local_2a = 0x102c2;
  (*(code *)(unaff_A5 + 0x5a))();
  local_2a = 0x102d8;
  (*(code *)(unaff_A5 + 0x5a))();
  local_2a = 0x102ee;
  (*(code *)(unaff_A5 + 0x5a))();
  local_2a = 0x10304;
  (*(code *)(unaff_A5 + 0x5a))();
  local_2a = 0x1031a;
  (*(code *)(unaff_A5 + 0x5a))();
  local_2a = 0x10330;
  (*(code *)(unaff_A5 + 0x5a))();
  local_2a = 0x1033a;
  (*(code *)(unaff_A5 + 0x1ba))();
  *(undefined1 *)(unaff_A5 + -0x217) = 0;
  if ((*(char *)(local_14 + 0x5bd) == '\0') && (local_10 != 0)) {
    iVar1 = 0;
  }
  else {
    iVar1 = 1;
  }
  puVar2 = local_6c;
  for (local_1e = 0; local_1e < 0x59; local_1e = local_1e + 1) {
    if (0 < *(short *)(local_1e * 2 + unaff_A5 + -0x1b6)) {
      local_22 = local_22 + 1;
    }
    iVar1 = local_1e;
  }
  if (0x4f < local_22) {
    puVar2 = local_78;
  }
  if (*(char *)(local_14 + 0x5c1) < '\x0f') {
    *(undefined4 *)(puVar2 + -4) = *(undefined4 *)(unaff_A5 + -0x15f0);
    *(undefined2 *)(puVar2 + -6) = 4;
  }
  else {
    *(undefined4 *)(puVar2 + -4) = *(undefined4 *)(unaff_A5 + -0x15f0);
    *(undefined2 *)(puVar2 + -6) = 4;
  }
  if (*(char *)(unaff_A5 + -0x1418) == -1) {
    *(undefined4 *)(puVar2 + -10) = *(undefined4 *)(unaff_A5 + -0x15e4);
    *(undefined2 *)(puVar2 + -0xc) = 5;
  }
  else {
    *(undefined4 *)(puVar2 + -10) = *(undefined4 *)(unaff_A5 + -0x15e4);
    *(undefined2 *)(puVar2 + -0xc) = 5;
  }
  return iVar1;
}


/* CODE segment address 0001052e */

void mac_CODE6_052e(void)

{
  undefined1 *puVar1;
  short sVar2;
  undefined1 *puVar3;
  undefined1 *puVar4;
  
  sVar2 = 0x18;
  puVar1 = (undefined1 *)register0x0000003c;
  do {
    puVar3 = puVar1;
    *(undefined2 *)(puVar3 + -2) = 0;
    sVar2 = sVar2 + -1;
    puVar1 = puVar3 + -2;
  } while (sVar2 != -1);
  *(undefined2 *)(puVar3 + 0x16) = 0xfffb;
  *(undefined2 *)(puVar3 + 0x14) = 1;
  *(undefined2 *)(puVar3 + 0x18) = 7;
  sVar2 = 0x18;
  puVar1 = puVar3 + 0x30;
  do {
    puVar4 = puVar1;
    *(undefined2 *)(puVar4 + -2) = 0;
    sVar2 = sVar2 + -1;
    puVar1 = puVar4 + -2;
  } while (sVar2 != -1);
  *(undefined2 *)(puVar4 + 0x16) = 0xfffb;
  *(undefined2 *)(puVar4 + 0x14) = 2;
  *(undefined2 *)(puVar4 + 0x18) = 7;
  reset();
  return;
}


