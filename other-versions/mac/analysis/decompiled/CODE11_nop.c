/* CODE segment address 00010000 */

void mac_CODE11_0000(void)

{
  bool bVar1;
  undefined4 extraout_D1;
  short extraout_D1w;
  short extraout_D1w_00;
  short extraout_D1w_01;
  int unaff_A5;
  undefined1 *puVar2;
  undefined2 *puVar3;
  undefined2 local_74;
  undefined2 local_72;
  undefined4 local_70;
  undefined4 local_6c;
  undefined2 local_68;
  undefined4 local_66;
  int local_4e;
  int local_26;
  int local_22;
  int local_1e;
  int local_1a;
  int local_16;
  undefined1 auStack_12 [2];
  undefined4 local_10;
  
  local_1a = 0;
  local_1e = 0;
  local_22 = 0;
  local_66 = 0x10030;
  (*(code *)(unaff_A5 + 0x192))();
  local_66 = 0;
  local_68 = 0x7d1;
  local_6c = 0;
  local_10 = 0xffffffff;
  local_70 = 0xffffffff;
  local_72 = 2;
  puVar3 = &local_74;
  local_74 = 0xc;
  mac_CODE11_02b4();
  for (local_16 = 0; local_16 < 0x59; local_16 = local_16 + 1) {
    if (0 < *(short *)(local_16 * 2 + unaff_A5 + -0x1b6)) {
      local_26 = local_26 + 1;
    }
  }
  for (local_16 = 0; local_16 < 0x59; local_16 = local_16 + 1) {
    if ((local_1a == 10) && (local_22 < local_26 + 1)) {
      bVar1 = true;
    }
    else {
      bVar1 = false;
    }
    puVar2 = (undefined1 *)puVar3;
    if (bVar1) {
      *(undefined4 *)((int)puVar3 + -4) = 0;
      puVar2 = (undefined1 *)((int)puVar3 + -8);
      *(undefined1 **)((int)puVar3 + -8) = auStack_12;
      local_1a = 0;
      *(undefined4 *)((int)puVar3 + -0xc) = 0x100f4;
      mac_CODE11_02b4();
    }
    puVar3 = (undefined2 *)puVar2;
    if (0 < *(short *)(local_16 * 2 + unaff_A5 + -0x1b6)) {
      local_1a = local_1a + 1;
      local_22 = local_22 + 1;
      *(undefined4 *)(puVar2 + -4) = 0x1012a;
      (*(code *)(unaff_A5 + 0xe2))();
      *(undefined4 *)(puVar2 + -4) = extraout_D1;
      *(undefined4 *)(puVar2 + -4) = 0x10144;
      (*(code *)(unaff_A5 + 0x182))();
      *(undefined4 *)(puVar2 + -4) = 0x1015a;
      (*(code *)(unaff_A5 + 0x5a))();
      *(undefined2 *)(puVar2 + -2) = 10;
      *(undefined4 *)(puVar2 + -6) = 0x1016c;
      (*(code *)(unaff_A5 + 0xe2))();
      *(short *)(puVar2 + -4) = extraout_D1w + 0x14;
      *(undefined4 *)(puVar2 + -8) = 0x10180;
      (*(code *)(unaff_A5 + 0x15a))();
      *(undefined2 *)(puVar2 + -6) = 200;
      *(undefined4 *)(puVar2 + -10) = 0x10192;
      (*(code *)(unaff_A5 + 0xe2))();
      *(short *)(puVar2 + -8) = extraout_D1w_00 + 0x14;
      *(undefined4 *)(puVar2 + -0xc) = 0x101aa;
      (*(code *)(unaff_A5 + 0x7a))();
      local_1e = local_4e + local_1e;
      *(undefined4 *)(puVar2 + -0xc) = 0x101bc;
      (*(code *)(unaff_A5 + 0x15a))();
      *(undefined2 *)(puVar2 + -10) = 0x15e;
      *(undefined4 *)(puVar2 + -0xe) = 0x101ce;
      (*(code *)(unaff_A5 + 0xe2))();
      puVar3 = (undefined2 *)(puVar2 + -0xc);
      *(short *)(puVar2 + -0xc) = extraout_D1w_01 + 0x14;
      *(undefined4 *)(puVar2 + -0x10) = 0x101f4;
      (*(code *)(unaff_A5 + 0x7a))();
      *(undefined4 *)(puVar2 + -0x10) = 0x101fe;
      (*(code *)(unaff_A5 + 0x15a))();
      *(undefined4 *)(puVar2 + -0x10) = 0x10208;
      (*(code *)(unaff_A5 + 0x15a))();
      *(undefined4 *)(puVar2 + -0x10) = 0x10226;
      (*(code *)(unaff_A5 + 0x7a))();
      *(undefined4 *)(puVar2 + -0x10) = 0x10230;
      (*(code *)(unaff_A5 + 0x15a))();
      *(undefined4 *)(puVar2 + -0x10) = 0x1023a;
      (*(code *)(unaff_A5 + 0x15a))();
    }
  }
  *(undefined2 *)((int)puVar3 + -2) = 10;
  *(undefined2 *)((int)puVar3 + -4) = 200;
  *(undefined4 *)((int)puVar3 + -8) = 0x10252;
  (*(code *)(unaff_A5 + 0x15a))();
  *(undefined4 *)((int)puVar3 + -8) = 0x10260;
  (*(code *)(unaff_A5 + 0x7a))();
  *(undefined4 *)((int)puVar3 + -8) = 0x1026a;
  (*(code *)(unaff_A5 + 0x15a))();
  *(undefined2 *)((int)puVar3 + -6) = 300;
  *(undefined2 *)((int)puVar3 + -8) = 200;
  *(undefined4 *)((int)puVar3 + -0xc) = 0x1027e;
  (*(code *)(unaff_A5 + 0x15a))();
  *(undefined4 *)((int)puVar3 + -0xc) = 0x1028c;
  (*(code *)(unaff_A5 + 0x7a))();
  *(undefined4 *)((int)puVar3 + -0xc) = 0x10296;
  (*(code *)(unaff_A5 + 0x15a))();
  *(undefined4 *)((int)puVar3 + -0xc) = 0;
  *(undefined1 **)((int)puVar3 + -0x10) = auStack_12;
  *(undefined4 *)((int)puVar3 + -0x14) = local_10;
  *(undefined4 *)((int)puVar3 + -0x18) = 0x102ae;
  (*(code *)(unaff_A5 + 0x1ba))();
  return;
}


/* CODE segment address 000102b4 */

void mac_CODE11_02b4(void)

{
  int unaff_A5;
  undefined1 auStack_14 [12];
  
  (*(code *)(unaff_A5 + 0x15a))(0xc,10,auStack_14,0xd7,0x200,0,0,auStack_14,unaff_A5 + -0x14d8,8);
  (*(code *)(unaff_A5 + 0x15a))(0xc,200);
  (*(code *)(unaff_A5 + 0x15a))(0xc,0x15e);
  return;
}


/* CODE segment address 00010378 */

void mac_CODE11_0378(void)

{
  undefined1 *puVar1;
  undefined1 *puVar2;
  int unaff_A5;
  undefined1 auStack_52e [256];
  undefined1 auStack_42e [256];
  undefined1 auStack_32e [256];
  undefined1 auStack_22e [538];
  undefined4 local_14;
  
  local_14 = 0xffffffff;
  (*(code *)(unaff_A5 + 0x7a))(0,0x1522,0);
  (*(code *)(unaff_A5 + 0x7a))();
  (*(code *)(unaff_A5 + 0x7a))();
  if (*(int *)(unaff_A5 + -0x1406) + *(int *)(unaff_A5 + -0x140a) + *(int *)(unaff_A5 + -0x140e) < 1
     ) {
    (*(code *)(unaff_A5 + 0x18a))();
  }
  else {
    (*(code *)(unaff_A5 + 0x18a))();
    (*(code *)(unaff_A5 + 0x7a))();
    (*(code *)(unaff_A5 + 0x62))();
    if (*(int *)(unaff_A5 + -0x1406) + *(int *)(unaff_A5 + -0x140a) + *(int *)(unaff_A5 + -0x140e) <
        2) {
      (*(code *)(unaff_A5 + 0x18a))();
    }
    else {
      (*(code *)(unaff_A5 + 0x18a))();
    }
    (*(code *)(unaff_A5 + 0x62))();
  }
  puVar1 = auStack_22e;
  (*(code *)(unaff_A5 + 0xa2))();
  puVar2 = auStack_32e;
  (*(code *)(unaff_A5 + 0xa2))(puVar1);
  puVar1 = auStack_42e;
  (*(code *)(unaff_A5 + 0xa2))(puVar2);
  puVar2 = auStack_52e;
  (*(code *)(unaff_A5 + 0xa2))(puVar1);
  (*(code *)(unaff_A5 + 0x32))(puVar2);
  (*(code *)(unaff_A5 + 0x32))();
  (*(code *)(unaff_A5 + 0x32))();
  (*(code *)(unaff_A5 + 0x32))();
  return;
}


