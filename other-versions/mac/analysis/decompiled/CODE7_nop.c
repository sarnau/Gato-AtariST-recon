/* CODE segment address 00010000 */

void mac_CODE7_0000(void)

{
  return;
}


/* CODE segment address 00010032 */

uint mac_CODE7_0032(void)

{
  undefined4 uVar1;
  int iVar2;
  uint in_D0;
  char cVar4;
  uint uVar3;
  int unaff_A5;
  undefined4 *puVar5;
  bool bVar6;
  undefined2 uStack_136;
  undefined1 auStack_122 [204];
  undefined4 uStack_56;
  int iStack_52;
  int iStack_4e;
  undefined4 local_4a;
  undefined4 local_46;
  undefined4 local_42;
  undefined4 local_3e;
  undefined4 local_3a;
  undefined4 local_36;
  undefined4 local_32;
  undefined1 local_2e;
  undefined1 uStack_2d;
  undefined2 uStack_2c;
  undefined4 local_2a;
  undefined1 auStack_26 [8];
  ushort local_1e;
  undefined2 local_1a;
  short local_18;
  ushort local_16;
  short sStack_12;
  
  local_1a = 0;
  local_1e = (ushort)(in_D0 >> 0x10);
  local_16 = local_1e;
  sStack_12 = (short)in_D0;
  local_18 = sStack_12;
  uVar3 = (uint)local_1e;
  if (local_1e == 200) {
    if (sStack_12 == 1) {
      local_2a = 0x1006c;
      uVar3 = (*(code *)(unaff_A5 + 0x31a))();
      puVar5 = &local_2a;
    }
    else {
      uStack_136 = (undefined2)((uint)auStack_122 >> 0x10);
      uVar3 = CONCAT22(0x80,uStack_136);
      puVar5 = (undefined4 *)((int)&local_36 + 2);
    }
  }
  else if (local_1e == 0xc9) {
    uVar3 = in_D0 & 0xffff;
    if (sStack_12 == 1) {
      local_2a = 0x100bc;
      uVar3 = (*(code *)(unaff_A5 + 0x362))();
      local_1a = CONCAT11((char)uVar3,(undefined1)local_1a);
      local_2a = unaff_A5 + 0x362;
      puVar5 = &local_2a;
      if ((char)uVar3 != '\0') {
        local_2e = 0;
        uStack_2d = 1;
        uStack_2c = 0xe6;
        (*(code *)(unaff_A5 + 0x3ea))();
        iVar2 = unaff_A5 + 0x3ea;
        local_2e = (undefined1)((uint)iVar2 >> 0x18);
        uStack_2d = (undefined1)((uint)iVar2 >> 0x10);
        uStack_2c = (undefined2)iVar2;
        local_32._0_2_ = 1;
        local_32._2_2_ = 0xf4;
        (*(code *)(unaff_A5 + 0x412))();
        local_32 = unaff_A5 + 0x412;
        local_36 = 0x1010a;
        (*(code *)(unaff_A5 + 0x42))();
        local_36 = 0x1011a;
        uVar3 = (*(code *)(unaff_A5 + 0x8a))();
        puVar5 = &local_32;
      }
    }
    else if ((((sStack_12 == 3) || (sStack_12 == 4)) || (sStack_12 == 5)) ||
            ((sStack_12 == 6 || (sStack_12 == 7)))) {
      local_2a = 0x1012e;
      uVar3 = (*(code *)(unaff_A5 + 0x37a))();
      local_1a = CONCAT11((char)uVar3,(undefined1)local_1a);
      local_2a = unaff_A5 + 0x37a;
      puVar5 = &local_2a;
      if ((char)uVar3 != '\0') {
        local_2e = 0;
        uStack_2d = 1;
        uStack_2c = 0x148;
        uVar3 = (*(code *)(unaff_A5 + 0x3ea))();
        puVar5 = (undefined4 *)&local_2e;
      }
    }
    else {
      puVar5 = (undefined4 *)auStack_26;
      if (sStack_12 == 9) {
        local_2a = 0x10156;
        uVar3 = (*(code *)(unaff_A5 + 0x36a))();
        puVar5 = &local_2a;
      }
    }
  }
  else if (local_1e == 0xca) {
    local_2a._0_1_ = (undefined1)((ushort)(sStack_12 + -1) >> 8);
    uVar3 = (uint)CONCAT11(local_2a._0_1_,local_2a._0_1_);
    puVar5 = (undefined4 *)((int)&local_2a + 2);
  }
  else if (local_1e == 0xcb) {
    uVar3 = in_D0 & 0xffff;
    if (sStack_12 == 1) {
      *(undefined1 *)(unaff_A5 + -0x1427) = 0xff;
      puVar5 = &local_32;
    }
    else {
      puVar5 = (undefined4 *)auStack_26;
      if (sStack_12 == 2) {
        *(undefined1 *)(unaff_A5 + -0x1427) = 0;
        puVar5 = &local_32;
      }
    }
  }
  else if (local_1e == 0xcc) {
    uVar3 = in_D0 & 0xffff;
    if (sStack_12 == 1) {
      local_2a = 0x10210;
      uVar3 = (*(code *)(unaff_A5 + 0x392))();
      puVar5 = &local_2a;
    }
    else if (sStack_12 == 2) {
      local_2a = 0x10222;
      uVar3 = (*(code *)(unaff_A5 + 0x39a))();
      puVar5 = &local_2a;
    }
    else if (sStack_12 == 3) {
      local_2a = 0x10230;
      (*(code *)(unaff_A5 + 0x33a))();
      uVar3 = 0;
      puVar5 = &local_2a;
    }
    else if (sStack_12 == 4) {
      local_2a = 0x10252;
      uVar3 = (*(code *)(unaff_A5 + 0x332))();
      puVar5 = &local_2a;
    }
    else if (sStack_12 == 6) {
      local_2a = 0x1026c;
      uVar3 = (*(code *)(unaff_A5 + 0x3fa))();
      puVar5 = &local_2a;
    }
    else {
      puVar5 = (undefined4 *)auStack_26;
      if (sStack_12 == 7) {
        local_2a = 0x1027a;
        uVar3 = (*(code *)(unaff_A5 + 0x402))();
        puVar5 = &local_2a;
      }
    }
  }
  else if (local_1e == 0xcd) {
    uVar3 = in_D0 & 0xffff;
    if (sStack_12 == 1) {
      local_2a = 0x102c2;
      uVar3 = (*(code *)(unaff_A5 + 0x322))();
      puVar5 = &local_2a;
    }
    else if (sStack_12 == 2) {
      cVar4 = -(*(char *)(unaff_A5 + -0x1429) == '\0');
      uVar3 = CONCAT31((int3)(uVar3 >> 8),cVar4);
      *(char *)(unaff_A5 + -0x1429) = cVar4;
      puVar5 = (undefined4 *)&local_2e;
    }
    else if (sStack_12 == 4) {
      *(undefined1 *)(unaff_A5 + -0x1428) = 0xff;
      local_2a = *(undefined4 *)(unaff_A5 + -0x15ec);
      uStack_2c = 4;
      uVar1 = *(undefined4 *)(unaff_A5 + -0x15ec);
      local_32._2_2_ = (undefined2)((uint)uVar1 >> 0x10);
      local_2e = (undefined1)((uint)uVar1 >> 8);
      uStack_2d = (undefined1)uVar1;
      local_32._0_2_ = 5;
      if (*(char *)(unaff_A5 + -0x148f) != '\0') {
        local_36 = 0x10312;
        uVar3 = (*(code *)(unaff_A5 + 0x12a))();
      }
      bVar6 = *(char *)(unaff_A5 + -0x148f) == '\0';
      if (bVar6) {
        bVar6 = *(char *)(unaff_A5 + -0x1490) == '\0';
      }
      puVar5 = &local_32;
      if (bVar6) {
        puVar5 = &local_4a;
      }
    }
    else if (sStack_12 == 5) {
      *(undefined1 *)(unaff_A5 + -0x1428) = 0;
      local_2a = *(undefined4 *)(unaff_A5 + -0x15ec);
      uStack_2c = 5;
      uVar1 = *(undefined4 *)(unaff_A5 + -0x15ec);
      local_32._2_2_ = (undefined2)((uint)uVar1 >> 0x10);
      local_2e = (undefined1)((uint)uVar1 >> 8);
      uStack_2d = (undefined1)uVar1;
      local_32._0_2_ = 4;
      local_36 = 0x10366;
      uVar3 = (*(code *)(unaff_A5 + 0x12a))();
      if (*(char *)(unaff_A5 + -0x148f) != '\0') {
        local_36 = 0x10376;
        uVar3 = (*(code *)(unaff_A5 + 0x12a))();
      }
      bVar6 = *(char *)(unaff_A5 + -0x148f) == '\0';
      if (bVar6) {
        bVar6 = *(char *)(unaff_A5 + -0x1490) == '\0';
      }
      puVar5 = &local_32;
      if (bVar6) {
        puVar5 = &local_4a;
      }
    }
    else if (sStack_12 == 7) {
      local_2a = 0x103ae;
      uVar3 = (*(code *)(unaff_A5 + 0x34a))();
      puVar5 = &local_2a;
    }
    else {
      puVar5 = (undefined4 *)auStack_26;
      if (sStack_12 == 8) {
        local_2a = 0x103c0;
        uVar3 = (*(code *)(unaff_A5 + 0x352))();
        puVar5 = &local_2a;
      }
    }
  }
  else if (local_1e == 0xce) {
    uVar3 = in_D0 & 0xffff;
    if (sStack_12 == 1) {
      if (*(char *)(unaff_A5 + -0x1424) < '\x06') {
        local_2a = 0x10444;
        (*(code *)(unaff_A5 + 0x1c2))();
        local_2a = 0x10450;
        (*(code *)(unaff_A5 + 0x3d2))();
      }
      else {
        local_2a = 0x10422;
        (*(code *)(unaff_A5 + 0x1c2))();
        local_2a = 0x1042e;
        (*(code *)(unaff_A5 + 0x3d2))();
      }
      uVar3 = 0;
      puVar5 = &local_2a;
    }
    else if (sStack_12 == 2) {
      local_2a = 0x10482;
      uVar3 = (*(code *)(unaff_A5 + 0x3a2))();
      puVar5 = &local_2a;
    }
    else if (((((sStack_12 == 4) || (sStack_12 == 5)) ||
              ((sStack_12 == 6 ||
               ((((sStack_12 == 7 || (sStack_12 == 8)) || (sStack_12 == 9)) ||
                ((sStack_12 == 10 || (sStack_12 == 0xb)))))))) || (sStack_12 == 0xc)) ||
            (sStack_12 == 0xd)) {
      local_2a = 0x1049c;
      uVar3 = (*(code *)(unaff_A5 + 0x3aa))();
      local_1a = CONCAT11((char)uVar3,(undefined1)local_1a);
      local_2a = unaff_A5 + 0x3aa;
      puVar5 = &local_2a;
      if ('\0' < (char)uVar3) {
        uVar1 = *(undefined4 *)(unaff_A5 + -0x147a);
        local_2e = (undefined1)((uint)uVar1 >> 0x18);
        uStack_2d = (undefined1)((uint)uVar1 >> 0x10);
        uStack_2c = (undefined2)uVar1;
        local_32._0_2_ = (undefined2)((uint)*(undefined4 *)(unaff_A5 + -0x1472) >> 0x10);
        local_32._2_2_ = (undefined2)*(undefined4 *)(unaff_A5 + -0x1472);
        local_36 = *(undefined4 *)(unaff_A5 + -0x147a);
        local_3a = 0x104dc;
        (*(code *)(unaff_A5 + 0x3f2))();
        local_3a = *(undefined4 *)(unaff_A5 + -0x147a);
        local_3e = 0x104ee;
        (*(code *)(unaff_A5 + 0x3f2))();
        local_3e = *(undefined4 *)(unaff_A5 + -0x148e);
        local_42 = 0x10500;
        (*(code *)(unaff_A5 + 0x3f2))();
        local_42 = *(undefined4 *)(unaff_A5 + -0x148e);
        local_46 = *(undefined4 *)(unaff_A5 + -0x147e);
        local_4a = 0x10518;
        (*(code *)(unaff_A5 + 0x3f2))();
        local_4a = *(undefined4 *)(unaff_A5 + -0x147e);
        iStack_4e = unaff_A5 + 0x3f2;
        *(undefined1 *)(unaff_A5 + -0x1490) = 0xff;
        *(undefined1 *)(unaff_A5 + -0x148f) = 0;
        iStack_52 = 0x10556;
        (*(code *)(unaff_A5 + 0x3ca))();
        iStack_52 = unaff_A5 + 0x3ca;
        uStack_56 = 0x10564;
        uVar3 = (*(code *)(unaff_A5 + 0x3f2))();
        puVar5 = &uStack_56;
      }
    }
    else {
      puVar5 = (undefined4 *)auStack_26;
      if (sStack_12 == 0xf) {
        local_2a = 0x10576;
        uVar3 = (*(code *)(unaff_A5 + 0x3ba))();
        puVar5 = &local_2a;
      }
    }
  }
  else {
    puVar5 = (undefined4 *)auStack_26;
    if (local_1e == 0xcf) {
      uVar3 = in_D0 & 0xffff;
      if (sStack_12 == 1) {
        *(char *)(unaff_A5 + -0x1425) = '\v' - *(char *)(unaff_A5 + -0x1425);
        cVar4 = -(*(char *)(unaff_A5 + -0x142a) == '\0');
        uVar3 = CONCAT31((int3)(uVar3 >> 8),cVar4);
        *(char *)(unaff_A5 + -0x142a) = cVar4;
        puVar5 = (undefined4 *)&local_2e;
      }
      else if (sStack_12 == 2) {
        local_2a = 0x10622;
        uVar3 = (*(code *)(unaff_A5 + 0x32a))();
        puVar5 = &local_2a;
      }
      else if (sStack_12 == 3) {
        local_2a = 0x10630;
        uVar3 = (*(code *)(unaff_A5 + 0x342))();
        puVar5 = &local_2a;
      }
      else if (sStack_12 == 4) {
        local_2a = 0x1063e;
        uVar3 = (*(code *)(unaff_A5 + 0x3da))();
        puVar5 = &local_2a;
      }
      else {
        puVar5 = (undefined4 *)auStack_26;
        if (sStack_12 == 5) {
          local_2a = 0x10650;
          uVar3 = (*(code *)(unaff_A5 + 0x3c2))();
          puVar5 = &local_2a;
        }
      }
    }
  }
  *(undefined2 *)((int)puVar5 + -2) = 0;
  return uVar3;
}


