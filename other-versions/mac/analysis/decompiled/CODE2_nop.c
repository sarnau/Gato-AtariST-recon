/* CODE segment address 00010000 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

short mac_CODE2_0000(void)

{
  short sVar1;
  
  DAT_00010028 = _DAT_0000029e;
  _DAT_0000029e = 0x10026;
  sVar1 = mac_CODE2_002c();
  if (sVar1 == 0x22) {
    sVar1 = 0;
  }
  _DAT_0000029e = DAT_00010028;
  return sVar1;
}


/* CODE segment address 0001002c */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 mac_CODE2_002c(void)

{
  undefined2 extraout_D0u;
  undefined2 extraout_D0u_00;
  undefined2 uVar1;
  undefined2 extraout_D0u_01;
  undefined4 in_D1;
  undefined4 unaff_D2;
  short sVar3;
  int in_A0;
  char in_XF;
  char in_NF;
  char in_ZF;
  char in_VF;
  byte in_CF;
  ushort uVar4;
  undefined4 uVar2;
  
  uVar4 = (ushort)(byte)(in_XF << 4 | in_NF << 3 | in_ZF << 2 | in_VF << 1 | in_CF);
  mac_CODE2_0282(uVar4);
  uVar2 = CONCAT31((int3)((uint)unaff_D2 >> 8),DAT_00400009);
  uVar1 = extraout_D0u;
  if (DAT_00400009 < '\0') {
LAB_00010140:
    uVar2 = CONCAT22(uVar1,0x22);
  }
  else {
    uVar1 = 0;
    DAT_000101b4 = in_A0;
    if (in_A0 != 0) {
      mac_CODE2_0282(uVar4);
      DAT_0001018c = 0xfffb;
      DAT_00010194 = DAT_000101b4;
      DAT_00010198 = 0x200;
      DAT_000101a2 = 0x62c00;
      DAT_000101a0 = 1;
      DAT_0001018a = *(undefined2 *)(_DAT_00000134 + 0x12);
      mac_CODE2_0282();
      mac_CODE2_023a();
      mac_CODE2_01be();
      mac_CODE2_01be();
      mac_CODE2_01f6();
      mac_CODE2_01f6();
      mac_CODE2_01be(0);
      mac_CODE2_01cc();
      sVar3 = (short)uVar2;
      if ((-1 < (short)(sVar3 + -400)) && ((short)(sVar3 + -800) < 0)) {
        DAT_0007fd00 = 0xfe;
        mac_CODE2_01cc();
        if ((-1 < (short)(sVar3 + -0x1324)) && ((short)(sVar3 + -0x14b4) < 0)) {
          DAT_0007fd02 = 0xfd;
          mac_CODE2_01cc();
          if ((-1 < (short)(sVar3 + -0x1324)) && ((short)(sVar3 + -0x14b4) < 0)) {
            DAT_0007fd04 = 0xfc;
            mac_CODE2_014c();
            uVar1 = extraout_D0u_00;
            goto LAB_00010140;
          }
        }
      }
      mac_CODE2_014c();
      uVar1 = extraout_D0u_01;
    }
    uVar2 = CONCAT22(uVar1,0xf);
  }
  return CONCAT44(uVar2,in_D1);
}


/* CODE segment address 0001014c */

void mac_CODE2_014c(void)

{
  mac_CODE2_01be();
  mac_CODE2_01be();
  mac_CODE2_01f6();
  return;
}


/* CODE segment address 000101b8 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void mac_CODE2_01b8(void)

{
  return;
}


/* CODE segment address 000101be */

void mac_CODE2_01be(void)

{
  mac_CODE2_01b8();
  return;
}


/* CODE segment address 000101cc */

void mac_CODE2_01cc(void)

{
  short sVar1;
  
  sVar1 = 11999;
  do {
    do {
    } while (-1 < DAT_00dff9ff);
  } while ((DAT_00dff9ff != -0x56) && (sVar1 = sVar1 + -1, sVar1 != -1));
  return;
}


/* CODE segment address 000101f6 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void mac_CODE2_01f6(void)

{
  byte bVar1;
  int iVar2;
  undefined2 in_D0w;
  
  iVar2 = _DAT_000001d4;
  bVar1 = *(byte *)(_DAT_000001d4 + 0x1c00);
  *(undefined1 *)(_DAT_000001d4 + 0x1c00) = 0x20;
  *(char *)(iVar2 + 0x1000) = (char)in_D0w;
  *(char *)(iVar2 + 0x1200) = (char)((ushort)in_D0w >> 8);
  do {
  } while ((*(byte *)(iVar2 + 0x1a00) & 0x20) == 0);
  *(undefined1 *)(iVar2 + 0x1000) = 4;
  *(undefined1 *)(iVar2 + 0x1200) = 0;
  *(byte *)(iVar2 + 0x1c00) = bVar1 | 0x80;
  return;
}


/* CODE segment address 0001023a */

void mac_CODE2_023a(void)

{
  short sVar1;
  short unaff_D2w;
  
  DAT_00010262 = 0;
  do {
    mac_CODE2_01be();
    FUN_00010264();
    if (unaff_D2w == 0) {
      return;
    }
    unaff_D2w = DAT_00010262 + 1;
    sVar1 = DAT_00010262 + -0x13;
    DAT_00010262 = unaff_D2w;
  } while (sVar1 < 0);
  return;
}


/* CODE segment address 00010264 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00010264(void)

{
  return;
}


/* CODE segment address 00010282 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void mac_CODE2_0282(void)

{
  if ((_DAT_00000008 & 0x40) == 0) {
    _DAT_0000002c = 0x31000a;
    _DAT_00000070 = 0x31000a;
    _DAT_00000074 = 0x31000a;
    _DAT_00000078 = 0x31000a;
    _DAT_0000007c = 0x31000a;
    _DAT_0000000c = 0x31000a;
    _DAT_00000010 = 0x31000a;
    _DAT_00000014 = 0x31000a;
    _DAT_00000018 = 0x31000a;
    _DAT_0000001c = 0x31000a;
    _DAT_00000024 = 0x31000a;
  }
  return;
}


/* CODE segment address 000102ca */

int mac_CODE2_02ca(void)

{
  short sVar1;
  
  sVar1 = mac_CODE2_0000(0xc);
  if (sVar1 != 0) {
    sVar1 = sVar1 + 10;
  }
  return (int)sVar1;
}


