/* CODE segment address 00010000 */

void mac_CODE12_0000(void)

{
  int iVar1;
  int in_D0;
  int unaff_A5;
  undefined4 uVar2;
  int iVar3;
  undefined4 local_14;
  
  uVar2 = *(undefined4 *)(unaff_A5 + -0x147e);
  while (*(int *)(in_D0 + 0x446) < 390000) {
    *(int *)(in_D0 + 0x446) = *(int *)(in_D0 + 0x446) + 10000;
    (*(code *)(unaff_A5 + 0xca))();
    (*(code *)(unaff_A5 + 0xc2))();
    (*(code *)(unaff_A5 + 0x1da))();
  }
  *(undefined4 *)(in_D0 + 0x446) = 400000;
  (*(code *)(unaff_A5 + 0xc2))(uVar2);
  while (*(int *)(in_D0 + 0x426) < 990000) {
    *(int *)(in_D0 + 0x426) = *(int *)(in_D0 + 0x426) + 10000;
    (*(code *)(unaff_A5 + 0xca))();
    (*(code *)(unaff_A5 + 0xc2))();
    (*(code *)(unaff_A5 + 0x1da))();
  }
  *(undefined4 *)(in_D0 + 0x426) = 1000000;
  (*(code *)(unaff_A5 + 0xc2))();
  *(undefined1 *)(in_D0 + 0x4a8) = 1;
  (*(code *)(unaff_A5 + 0x102))();
  for (local_14 = 0; local_14 < 0xe; local_14 = local_14 + 1) {
    *(undefined1 *)(local_14 + unaff_A5 + -0x1420) = 0;
    (*(code *)(unaff_A5 + 0xba))();
  }
  *(undefined4 *)(unaff_A5 + -0x146e) = 0;
  uVar2 = *(undefined4 *)(in_D0 + 0x1d2);
  mac_CODE12_0236();
  iVar1 = *(int *)(in_D0 + 0x1d2);
  *(undefined4 *)(in_D0 + 0x1d2) = uVar2;
  *(undefined1 *)(in_D0 + 0x4b2) = 1;
  if (*(char *)(in_D0 + 0x5c8) == '\0') {
    *(undefined1 *)(in_D0 + 0x5c8) = 1;
  }
  (*(code *)(unaff_A5 + 0x3ea))();
  iVar3 = unaff_A5 + 0x3ea;
  uVar2 = *(undefined4 *)(unaff_A5 + -0x147e);
  while (*(int *)(in_D0 + 0x1d2) < iVar1) {
    *(int *)(in_D0 + 0x1d2) = *(int *)(in_D0 + 0x1d2) + 1;
    (*(code *)(unaff_A5 + 0xca))();
    (*(code *)(unaff_A5 + 0x42))();
    (*(code *)(unaff_A5 + 0x1da))();
  }
  *(int *)(in_D0 + 0x1d2) = iVar1;
  (*(code *)(unaff_A5 + 0x42))(uVar2,iVar3);
  return;
}


/* CODE segment address 00010236 */

uint mac_CODE12_0236(void)

{
  int *piVar1;
  undefined2 uVar2;
  int in_D0;
  uint uVar3;
  int unaff_A5;
  undefined1 *puVar4;
  int local_2e [4];
  undefined2 local_1e;
  undefined4 local_1c;
  short local_18;
  short local_16;
  undefined4 local_14;
  int local_10;
  
  local_18 = 4;
  local_1c = 0;
  local_1e = 0x1586;
  local_2e[3] = 0;
  local_14 = 0xffffffff;
  local_10 = in_D0;
  uVar3 = (*(code *)(unaff_A5 + 0x38a))();
  piVar1 = local_2e + 3;
  while( true ) {
    puVar4 = (undefined1 *)piVar1;
    *(undefined4 *)(puVar4 + -4) = 0;
    *(short **)(puVar4 + -8) = &local_16;
    uVar2 = (undefined2)(uVar3 >> 0x10);
    uVar3 = CONCAT22(uVar2,local_16);
    if (local_16 == 1) {
      *(undefined4 *)(puVar4 + -0xc) = local_14;
      *(char *)(local_10 + 0xf2) = ((char)local_18 + -4) * '\x02';
      *(int *)(local_10 + 0x1d2) = (int)(short)(0x1c - local_18);
      return CONCAT31((int3)(char)((ushort)(0x1c - local_18) >> 8),1);
    }
    if (local_16 == 2) break;
    if (((((((local_16 == 4) || (local_16 == 5)) || (local_16 == 6)) ||
          ((local_16 == 7 || (local_16 == 8)))) ||
         ((local_16 == 9 || ((local_16 == 10 || (local_16 == 0xb)))))) ||
        ((local_16 == 0xc || (piVar1 = (int *)(puVar4 + -8), local_16 == 0xd)))) &&
       (uVar3 = CONCAT22(uVar2,local_18), piVar1 = (int *)(puVar4 + -8), local_18 != local_16)) {
      *(undefined4 *)(puVar4 + -0xc) = 0x102e0;
      (*(code *)(unaff_A5 + 0x38a))();
      *(undefined4 *)(puVar4 + -0xc) = 0x102f4;
      uVar3 = (*(code *)(unaff_A5 + 0x38a))();
      local_18 = local_16;
      piVar1 = (int *)(puVar4 + -8);
    }
  }
  *(undefined4 *)(puVar4 + -0xc) = local_14;
  return uVar3 & 0xffffff00;
}


