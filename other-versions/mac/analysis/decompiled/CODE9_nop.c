/* CODE segment address 00010000 */

void mac_CODE9_0000(void)

{
  int in_D0;
  int unaff_A5;
  int *piVar1;
  int iStack_24;
  int local_20 [2];
  int local_18;
  int local_14;
  
  piVar1 = local_20;
  local_20[0] = 0;
  for (local_18 = 0; local_18 < 0x59; local_18 = local_18 + 1) {
    if (0 < *(short *)(local_18 * 2 + unaff_A5 + -0x1b6)) {
      local_20[0] = local_20[0] + 1;
    }
  }
  if (local_20[0] < 0x50) {
    iStack_24 = 0x10070;
    local_14 = in_D0;
    mac_CODE9_103e();
    iStack_24 = 0x10090;
    mac_CODE9_0dc8();
    for (local_18 = 1; local_18 <= (short)*(char *)(local_14 + 0x5c2); local_18 = local_18 + 1) {
      iStack_24 = 0x100d0;
      (*(code *)(unaff_A5 + 0xe2))();
      iStack_24 = 0x100de;
      mac_CODE9_0f6a();
      iStack_24 = 0x100f0;
      (*(code *)(unaff_A5 + 0xe2))();
      iStack_24 = 0x100fe;
      (*(code *)(unaff_A5 + 0x1ca))();
    }
    iStack_24 = 0x10124;
    mac_CODE9_0246();
    *(undefined4 *)(unaff_A5 + -0x1412) = 0;
    *(undefined4 *)(unaff_A5 + -0x1402) = 0;
    *(undefined1 *)(unaff_A5 + -0x13fa) = 0;
    if (*(char *)(local_14 + 0x5be) == '\x03') {
      iStack_24 = 0x10146;
      (*(code *)(unaff_A5 + 0x412))();
      iStack_24 = unaff_A5 + 0x412;
      piVar1 = &iStack_24;
      (*(code *)(unaff_A5 + 0x42))();
      (*(code *)(unaff_A5 + 0x8a))();
    }
    if (*(char *)(local_14 + 0x5c1) < '\x0f') {
      *(undefined4 *)((int)piVar1 + -4) = *(undefined4 *)(unaff_A5 + -0x15f0);
      *(undefined2 *)((int)piVar1 + -6) = 4;
    }
    else {
      *(undefined4 *)((int)piVar1 + -4) = *(undefined4 *)(unaff_A5 + -0x15f0);
      *(undefined2 *)((int)piVar1 + -6) = 4;
    }
    *(undefined4 *)((int)piVar1 + -10) = *(undefined4 *)(unaff_A5 + -0x15e8);
    *(undefined2 *)((int)piVar1 + -0xc) = 2;
  }
  else {
    iStack_24 = 0x10068;
    (*(code *)(unaff_A5 + 0x17a))();
  }
  return;
}


/* CODE segment address 000101a2 */

int mac_CODE9_01a2(void)

{
  char *pcVar1;
  undefined1 *puVar2;
  uint3 uVar3;
  char *in_D0;
  char cVar4;
  undefined4 in_D1;
  char unaff_D2b;
  short *psVar5;
  short *psVar6;
  short local_20;
  short local_1e;
  char *local_18;
  undefined4 uStack_14;
  
  psVar5 = &local_20;
  local_18 = in_D0;
  uStack_14 = in_D1;
  while( true ) {
    uVar3 = (uint3)((uint)in_D0 >> 8);
    if (*local_18 == '\0') {
      return (uint)uVar3 << 8;
    }
    *(undefined1 *)((int)psVar5 + -2) = 0;
    if (*(char *)((int)psVar5 + -2) != '\0') break;
    *(short **)((int)psVar5 + -4) = &local_20;
    if ((local_1e < 0x187) || ((char)uStack_14 == '\0')) {
      cVar4 = '\0';
    }
    else {
      cVar4 = '\x01';
    }
    pcVar1 = (char *)CONCAT31(uVar3,cVar4);
    puVar2 = (undefined1 *)((int)psVar5 + -4);
    if (cVar4 != '\0') {
      *(undefined2 *)((int)psVar5 + -6) = 3;
      *(short *)((int)psVar5 + -8) = local_20 + 0xe;
      pcVar1 = (char *)CONCAT22((short)((uint)in_D0 >> 0x10),local_20 + 0xe);
      puVar2 = (undefined1 *)((int)psVar5 + -8);
    }
    psVar5 = (short *)puVar2;
    in_D0 = pcVar1;
    if ((char)uStack_14 != '\0') {
      in_D0 = (char *)CONCAT22((short)((uint)in_D0 >> 0x10),(short)*local_18);
      psVar6 = (short *)((int)psVar5 + -2);
      psVar5 = (short *)((int)psVar5 + -2);
      *psVar6 = (short)*local_18;
    }
    if (unaff_D2b != '\0') {
      *(undefined4 *)((int)psVar5 + -4) = 0x10232;
      in_D0 = (char *)mac_CODE9_048e();
    }
    local_18 = local_18 + 1;
  }
  return 0xffff;
}


/* CODE segment address 00010246 */

undefined4 mac_CODE9_0246(void)

{
  char cVar1;
  undefined1 *puVar2;
  int unaff_A5;
  undefined4 *puVar3;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined2 local_3c;
  undefined2 local_3a;
  undefined2 local_38;
  undefined2 local_36;
  undefined1 *local_34;
  undefined2 local_30;
  undefined2 local_2e;
  undefined2 local_2c;
  undefined2 local_2a;
  undefined1 *puStack_28;
  undefined1 *local_24;
  undefined1 auStack_20 [16];
  
  puStack_28 = auStack_20;
  local_2a = 0x32;
  local_2c = 0x3c;
  local_2e = 0x1c2;
  local_30 = 0xd2;
  puVar2 = auStack_20;
  local_34 = (undefined1 *)0x1027e;
  (*(code *)(unaff_A5 + 0xf2))();
  local_36 = 3;
  local_38 = 0x14;
  local_3a = 4;
  puVar3 = (undefined4 *)&local_3c;
  local_3c = 0xc;
  local_40 = 0x102c0;
  local_34 = puVar2;
  local_24 = puVar2;
  cVar1 = mac_CODE9_01a2();
  if (cVar1 == '\0') {
    puVar3 = &local_40;
    local_40 = 0x220003;
    local_44 = 0x102f2;
    cVar1 = mac_CODE9_01a2();
    if (cVar1 == '\0') {
      puVar3 = &local_44;
      local_44 = 0x3e0003;
      mac_CODE9_01a2();
    }
  }
  do {
    *(undefined1 *)((int)puVar3 + -2) = 0;
  } while (*(char *)((int)puVar3 + -2) == '\0');
  *(undefined1 **)((int)puVar3 + -4) = local_24;
  return 0xffff;
}


/* CODE segment address 00010346 */

/* WARNING: Removing unreachable block (ram,0x000103dc) */

void mac_CODE9_0346(void)

{
  undefined1 *puVar1;
  int unaff_A5;
  undefined1 auStack_1c [20];
  
  puVar1 = auStack_1c;
  (*(code *)(unaff_A5 + 0xf2))(100,0x1c2,0x3c,0x32,auStack_1c);
  mac_CODE9_01a2(0x14,3,0xc,4,0x14,3,puVar1);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* CODE segment address 000103f0 */

uint mac_CODE9_03f0(void)

{
  undefined1 **ppuVar1;
  uint in_D0;
  int unaff_A5;
  undefined1 *puVar2;
  undefined1 *puStack_13c;
  undefined4 *puStack_138;
  undefined1 *puStack_134;
  undefined2 local_130;
  undefined4 local_12e;
  undefined4 local_12a;
  undefined2 local_126;
  undefined4 local_124;
  undefined1 auStack_120 [256];
  undefined1 auStack_20 [2];
  undefined4 local_1e;
  undefined1 auStack_1a [8];
  short local_12;
  undefined4 local_10;
  
  local_124 = 0;
  local_126 = 0x8fc;
  local_12a = 0;
  local_10 = 0xffffffff;
  local_12e = 0xffffffff;
  local_130 = 3;
  puStack_134 = auStack_20;
  puStack_138 = &local_1e;
  puStack_13c = auStack_1a;
  ppuVar1 = &puStack_13c;
  do {
    while( true ) {
      puVar2 = (undefined1 *)ppuVar1;
      *(undefined4 *)(puVar2 + -4) = 0;
      *(short **)(puVar2 + -8) = &local_12;
      in_D0 = CONCAT22((short)(in_D0 >> 0x10),local_12);
      if ((local_12 != 3) && (local_12 != 1)) break;
      *(undefined4 *)(puVar2 + -0xc) = local_1e;
      *(undefined1 **)(puVar2 + -0x10) = auStack_120;
      *(undefined4 *)(puVar2 + -0x14) = 0x10446;
      (*(code *)(unaff_A5 + 0x32))();
      *(undefined4 *)(puVar2 + -0x14) = 0x10452;
      mac_CODE9_01a2();
      *(undefined4 *)(puVar2 + -0x14) = 0x1045c;
      in_D0 = (*(code *)(unaff_A5 + 0xa2))();
      ppuVar1 = (undefined1 **)(puVar2 + -0x10);
    }
    ppuVar1 = (undefined1 **)(puVar2 + -8);
  } while (local_12 != 2);
  *(undefined4 *)(puVar2 + -0xc) = local_10;
  return in_D0 & 0xffffff00;
}


/* CODE segment address 0001048e */

void mac_CODE9_048e(void)

{
  char cVar3;
  int iVar1;
  int iVar2;
  int unaff_A5;
  char local_18;
  
  mac_CODE9_0ea8(&DAT_000119da);
  cVar3 = mac_CODE9_0ee2();
  if (cVar3 != '\0') {
    iVar1 = mac_CODE9_05a6();
    for (local_18 = '\0'; (short)local_18 < iVar1; local_18 = local_18 + '\x01') {
      iVar2 = mac_CODE9_05a6();
      if (iVar2 == 0) {
        (*(code *)(unaff_A5 + 0xca))();
      }
      else {
        (*(code *)(unaff_A5 + 0xca))();
      }
      (*(code *)(unaff_A5 + 0x1da))();
    }
    (*(code *)(unaff_A5 + 0x1da))();
    if ('\a' < *(char *)(unaff_A5 + -0x1424)) {
      (*(code *)(unaff_A5 + 0x1da))();
    }
  }
  return;
}


/* CODE segment address 000105a6 */

uint mac_CODE9_05a6(void)

{
  char in_D0b;
  int in_D1;
  uint unaff_D2;
  
  return ~(-1 << (unaff_D2 & 0x3f)) & (uint)(int)(short)in_D0b >> ((in_D1 + 1) - unaff_D2 & 0x3f);
}


/* CODE segment address 000105de */

char mac_CODE9_05de(void)

{
  int *piVar1;
  bool bVar2;
  int unaff_A5;
  undefined1 *puVar3;
  int local_14c [4];
  undefined2 local_13c;
  undefined2 local_13a;
  undefined2 local_138;
  undefined2 local_136;
  int iStack_134;
  undefined4 local_130;
  undefined4 local_12c;
  undefined2 local_128;
  undefined4 local_126;
  char local_22;
  char local_20;
  char local_1e;
  char local_1d;
  char local_1c;
  short local_1a;
  undefined4 local_18;
  
  local_126 = 0x105f8;
  mac_CODE9_0ce8();
  local_126 = 0;
  local_128 = 0x1392;
  local_12c = 0;
  local_18 = 0xffffffff;
  local_130 = 0xffffffff;
  iStack_134 = unaff_A5 + -0x14d8;
  local_136 = 0x128;
  local_138 = 0x23;
  local_13a = 0x128;
  local_13c = 0xf7;
  local_14c[3] = unaff_A5 + -0x14e0;
  mac_CODE9_0882();
  mac_CODE9_0c22();
  piVar1 = local_14c + 3;
  do {
    puVar3 = (undefined1 *)piVar1;
    *(undefined4 *)(puVar3 + -4) = 0;
    *(short **)(puVar3 + -8) = &local_1a;
    if ((local_1a < 5) || (7 < local_1a)) {
      bVar2 = false;
    }
    else {
      bVar2 = true;
    }
    if (bVar2) {
      local_20 = (char)local_1a + -4;
      *(undefined4 *)(puVar3 + -0xc) = 0x10694;
      mac_CODE9_0882();
    }
    if ((local_1a < 8) || (0x1b < local_1a)) {
      bVar2 = false;
    }
    else {
      bVar2 = true;
    }
    if (bVar2) {
      *(undefined4 *)(puVar3 + -0xc) = 0x106c6;
      (*(code *)(unaff_A5 + 0x38a))();
      *(undefined4 *)(puVar3 + -0xc) = 0x106da;
      (*(code *)(unaff_A5 + 0x38a))();
      local_1e = (char)local_1a + -7;
    }
    if ((local_1a < 0x1c) || (0x23 < local_1a)) {
      bVar2 = false;
    }
    else {
      bVar2 = true;
    }
    if (bVar2) {
      *(undefined4 *)(puVar3 + -0xc) = 0x10718;
      (*(code *)(unaff_A5 + 0x38a))();
      *(undefined4 *)(puVar3 + -0xc) = 0x1072c;
      (*(code *)(unaff_A5 + 0x38a))();
      local_1c = (char)local_1a + -0x1b;
    }
    if ((local_1a < 0x24) || (0x2b < local_1a)) {
      bVar2 = false;
    }
    else {
      bVar2 = true;
    }
    if (bVar2) {
      *(undefined4 *)(puVar3 + -0xc) = 0x1076c;
      (*(code *)(unaff_A5 + 0x38a))();
      *(undefined4 *)(puVar3 + -0xc) = 0x10780;
      (*(code *)(unaff_A5 + 0x38a))();
      local_22 = (char)local_1a + -0x23;
    }
    if ((local_1a < 0x2c) || (0x31 < local_1a)) {
      bVar2 = false;
    }
    else {
      bVar2 = true;
    }
    if (bVar2) {
      *(undefined4 *)(puVar3 + -0xc) = 0x107c6;
      (*(code *)(unaff_A5 + 0x38a))();
      *(undefined4 *)(puVar3 + -0xc) = 0x107da;
      (*(code *)(unaff_A5 + 0x38a))();
      local_1d = ((char)local_1a + -0x2c) * '\x0f';
    }
    if (local_1a == 1) {
      *(undefined4 *)(puVar3 + -0xc) = 0x10808;
      mac_CODE9_0c62();
      *(undefined4 *)(puVar3 + -0xc) = 0x10816;
      mac_CODE9_0e42();
      *(undefined4 *)(puVar3 + -0xc) = local_18;
      return '\0';
    }
    if (local_1a == 2) {
      *(undefined4 *)(puVar3 + -0xc) = local_18;
      return '\0';
    }
    piVar1 = (int *)(puVar3 + -8);
  } while (local_1a != 3);
  *(undefined4 *)(puVar3 + -0xc) = 0x1085a;
  mac_CODE9_0c62();
  *(undefined4 *)(puVar3 + -0xc) = 0x10868;
  mac_CODE9_0e42();
  *(undefined4 *)(puVar3 + -0xc) = local_18;
  return local_1c;
}


/* CODE segment address 00010882 */

void mac_CODE9_0882(void)

{
  char cVar1;
  int in_D0;
  int unaff_A5;
  undefined4 local_18;
  
  cVar1 = *(char *)(in_D0 + 0x102);
  if (cVar1 == '\x01') {
    (*(code *)(unaff_A5 + 0x38a))();
    (*(code *)(unaff_A5 + 0x38a))();
    (*(code *)(unaff_A5 + 0x38a))();
    (*(code *)(unaff_A5 + 0x38a))();
    for (local_18 = 0x24; local_18 < 0x2c; local_18 = local_18 + 1) {
      mac_CODE9_0cb6();
    }
    for (local_18 = 8; local_18 < 0x1c; local_18 = local_18 + 1) {
      mac_CODE9_0cb6();
    }
    (*(code *)(unaff_A5 + 0x38a))();
  }
  else if (cVar1 == '\x02') {
    if (*(char *)((uint)*(byte *)(in_D0 + 0x104) + unaff_A5 + -0x238) == '\0') {
      (*(code *)(unaff_A5 + 0x38a))();
      *(undefined1 *)(in_D0 + 0x104) = 0x13;
    }
    (*(code *)(unaff_A5 + 0x38a))();
    (*(code *)(unaff_A5 + 0x38a))();
    (*(code *)(unaff_A5 + 0x38a))();
    (*(code *)(unaff_A5 + 0x38a))();
    for (local_18 = 0x24; local_18 < 0x2c; local_18 = local_18 + 1) {
      mac_CODE9_0cb6();
    }
    (*(code *)(unaff_A5 + 0x38a))();
    for (local_18 = 1; local_18 < 0x15; local_18 = local_18 + 1) {
      if (*(char *)(local_18 + unaff_A5 + -0x238) == '\0') {
        mac_CODE9_0cb6();
      }
      else {
        mac_CODE9_0cb6();
      }
    }
  }
  else if (cVar1 == '\x03') {
    (*(code *)(unaff_A5 + 0x38a))();
    (*(code *)(unaff_A5 + 0x38a))();
    (*(code *)(unaff_A5 + 0x38a))();
    (*(code *)(unaff_A5 + 0x38a))();
    (*(code *)(unaff_A5 + 0x38a))();
    for (local_18 = 0x24; local_18 < 0x2c; local_18 = local_18 + 1) {
      mac_CODE9_0cb6();
    }
    for (local_18 = 8; local_18 < 0x1c; local_18 = local_18 + 1) {
      mac_CODE9_0cb6();
    }
    (*(code *)(unaff_A5 + 0x38a))();
  }
  (*(code *)(unaff_A5 + 0x38a))();
  (*(code *)(unaff_A5 + 0x38a))();
  return;
}


/* CODE segment address 00010c22 */

void mac_CODE9_0c22(void)

{
  undefined4 in_A0;
  int unaff_A5;
  
  (*(code *)(unaff_A5 + 0xa2))();
  (*(code *)(unaff_A5 + 0x32))(in_A0);
  return;
}


/* CODE segment address 00010c62 */

void mac_CODE9_0c62(void)

{
  int unaff_A5;
  undefined1 auStack_126 [278];
  
  (*(code *)(unaff_A5 + 0x32))(auStack_126);
  (*(code *)(unaff_A5 + 0x18a))();
  (*(code *)(unaff_A5 + 0xa2))();
  return;
}


/* CODE segment address 00010cb6 */

void mac_CODE9_0cb6(void)

{
  return;
}


/* CODE segment address 00010ce8 */

void mac_CODE9_0ce8(void)

{
  int unaff_A5;
  
  (*(code *)(unaff_A5 + 0x192))();
  (*(code *)(unaff_A5 + 0xe2))();
  (*(code *)(unaff_A5 + 0x182))();
  (*(code *)(unaff_A5 + 0x5a))();
  (*(code *)(unaff_A5 + 0x1ba))();
  return;
}


/* CODE segment address 00010d4e */

void mac_CODE9_0d4e(void)

{
  int unaff_A5;
  
  (*(code *)(unaff_A5 + 0x192))();
  (*(code *)(unaff_A5 + 0xe2))();
  (*(code *)(unaff_A5 + 0x182))();
  (*(code *)(unaff_A5 + 0xaa))();
  (*(code *)(unaff_A5 + 0xaa))();
  (*(code *)(unaff_A5 + 0x1ba))();
  return;
}


/* CODE segment address 00010dc8 */

void mac_CODE9_0dc8(void)

{
  int unaff_A5;
  
  (*(code *)(unaff_A5 + 0x192))();
  (*(code *)(unaff_A5 + 0xe2))();
  (*(code *)(unaff_A5 + 0x182))();
  (*(code *)(unaff_A5 + 0x5a))();
  (*(code *)(unaff_A5 + 0x5a))();
  (*(code *)(unaff_A5 + 0x1ba))();
  return;
}


/* CODE segment address 00010e42 */

void mac_CODE9_0e42(void)

{
  int unaff_A5;
  
  (*(code *)(unaff_A5 + 0x192))();
  (*(code *)(unaff_A5 + 0xe2))();
  (*(code *)(unaff_A5 + 0x182))();
  (*(code *)(unaff_A5 + 0xaa))();
  (*(code *)(unaff_A5 + 0x1ba))();
  return;
}


/* CODE segment address 00010ea8 */

char mac_CODE9_0ea8(void)

{
  bool bVar1;
  char in_D0b;
  
  if ((in_D0b < '{') && ('`' < in_D0b)) {
    bVar1 = true;
  }
  else {
    bVar1 = false;
  }
  if (bVar1) {
    in_D0b = in_D0b + -0x20;
  }
  return in_D0b;
}


/* CODE segment address 00010ee2 */

char mac_CODE9_0ee2(void)

{
  char in_D0b;
  bool bVar1;
  
  if ((in_D0b < '0') || ('9' < in_D0b)) {
    bVar1 = false;
  }
  else {
    bVar1 = true;
  }
  bVar1 = !bVar1;
  if (bVar1) {
    if ((in_D0b < 'a') || ('z' < in_D0b)) {
      bVar1 = false;
    }
    else {
      bVar1 = true;
    }
    bVar1 = !bVar1;
  }
  if (bVar1) {
    if ((in_D0b < 'A') || ('Z' < in_D0b)) {
      bVar1 = false;
    }
    else {
      bVar1 = true;
    }
    bVar1 = !bVar1;
  }
  return -!bVar1;
}


/* CODE segment address 00010f6a */

int mac_CODE9_0f6a(void)

{
  char cVar1;
  int in_D0;
  undefined1 uVar2;
  int unaff_A5;
  undefined4 local_14;
  
  cVar1 = *(char *)(in_D0 + 0xe8);
  if (cVar1 == '\0') {
    local_14 = 0x2d;
  }
  else if (cVar1 == '\x01') {
    local_14 = 0x41;
  }
  else if (cVar1 == '\x02') {
    local_14 = 0;
  }
  else if (cVar1 == '\x03') {
    local_14 = 0x23;
  }
  else if (cVar1 == '\x04') {
    local_14 = 0x19;
  }
  while (*(short *)(local_14 * 2 + unaff_A5 + -0x1b6) != 0) {
    local_14 = local_14 + 1;
    if (local_14 == 0x59) {
      local_14 = 0;
    }
  }
  *(undefined2 *)(local_14 * 2 + unaff_A5 + -0x1b6) = 0xffff;
  uVar2 = mac_CODE9_1092();
  *(undefined1 *)(in_D0 + 0xe8) = uVar2;
  *(int *)(in_D0 + 0xea) = local_14;
  return local_14;
}


/* CODE segment address 0001103e */

void mac_CODE9_103e(void)

{
  int unaff_A5;
  undefined4 local_10;
  
  for (local_10 = 0; local_10 < 0x59; local_10 = local_10 + 1) {
    if (*(short *)(local_10 * 2 + unaff_A5 + -0x1b6) == -1) {
      *(undefined2 *)(local_10 * 2 + unaff_A5 + -0x1b6) = 0;
    }
  }
  return;
}


/* CODE segment address 00011092 */

char mac_CODE9_1092(void)

{
  bool bVar1;
  int in_D0;
  char cVar2;
  
  if (in_D0 < 0x19) {
    return '\x02';
  }
  if ((in_D0 < 0x19) || (0x22 < in_D0)) {
    bVar1 = false;
  }
  else {
    bVar1 = true;
  }
  if (bVar1) {
    return '\x04';
  }
  if ((in_D0 < 0x23) || (0x2c < in_D0)) {
    bVar1 = false;
  }
  else {
    bVar1 = true;
  }
  if (bVar1) {
    return '\x03';
  }
  if ((in_D0 < 0x2d) || (0x40 < in_D0)) {
    cVar2 = '\0';
  }
  else {
    cVar2 = '\x01';
  }
  if (cVar2 != '\0') {
    return '\0';
  }
  if (0x40 < in_D0) {
    return '\x01';
  }
  return cVar2;
}


/* CODE segment address 00011150 */

void mac_CODE9_1150(void)

{
  int unaff_A5;
  
  (*(code *)(unaff_A5 + 0x192))();
  (*(code *)(unaff_A5 + 0xe2))();
  (*(code *)(unaff_A5 + 0xe2))();
  (*(code *)(unaff_A5 + 0x182))();
  (*(code *)(unaff_A5 + 0x5a))();
  (*(code *)(unaff_A5 + 0x1ba))();
  return;
}


/* CODE segment address 000111d0 */

void mac_CODE9_11d0(void)

{
  int unaff_A5;
  
  (*(code *)(unaff_A5 + 0x192))();
  (*(code *)(unaff_A5 + 0xe2))();
  (*(code *)(unaff_A5 + 0xe2))();
  (*(code *)(unaff_A5 + 0x182))();
  (*(code *)(unaff_A5 + 0xaa))();
  (*(code *)(unaff_A5 + 0x1ba))();
  return;
}


/* CODE segment address 00011250 */

uint mac_CODE9_1250(void)

{
  undefined4 *puVar1;
  uint uVar2;
  int unaff_A5;
  undefined1 *puVar3;
  undefined4 local_148;
  undefined2 local_144;
  undefined2 local_142;
  undefined2 local_140;
  undefined4 local_13e;
  undefined4 local_13a;
  undefined2 local_136;
  undefined4 local_134;
  undefined1 local_126;
  undefined1 local_104;
  undefined1 local_103;
  undefined1 local_3c;
  short local_32 [5];
  undefined4 local_28;
  int local_22;
  short local_1e;
  undefined4 local_1c;
  
  local_126 = 1;
  local_134 = 0;
  local_136 = 0x164e;
  local_13a = 0;
  local_1c = 0xffffffff;
  local_13e = 0x112a0;
  (*(code *)(unaff_A5 + 0x38a))();
  local_104 = 0;
  local_3c = 0;
  local_103 = 1;
  local_13e = local_1c;
  local_140 = 8;
  local_142 = 0x6a;
  local_144 = 0x30;
  local_148 = 0x112ce;
  (*(code *)(unaff_A5 + 0x15a))();
  local_148 = 0x680063;
  (*(code *)(unaff_A5 + 0x7a))();
  (*(code *)(unaff_A5 + 0x15a))();
  puVar1 = &local_148;
  do {
    while( true ) {
      do {
        puVar3 = (undefined1 *)puVar1;
        puVar3[-2] = 0;
        *(undefined2 *)(puVar3 + -4) = 0xffff;
        *(short **)(puVar3 + -8) = local_32;
        puVar1 = (undefined4 *)(puVar3 + -6);
      } while (puVar3[-8] == '\0');
      puVar3[-8] = 0;
      *(short **)(puVar3 + -0xc) = local_32;
      if (puVar3[-0xc] != '\0') break;
      if ((local_32[0] == 5) || (local_32[0] == 3)) {
        *(undefined2 *)(puVar3 + -0xc) = 10;
        puVar1 = (undefined4 *)(puVar3 + -0xc);
      }
      else {
        puVar1 = (undefined4 *)(puVar3 + -10);
        if (local_32[0] == 1) {
          *(undefined2 *)(puVar3 + -0xc) = 0;
          *(undefined4 *)(puVar3 + -0x10) = local_28;
          *(int **)(puVar3 + -0x14) = &local_22;
          local_1e = *(short *)(puVar3 + -0x14);
          if (local_1e == 1) {
            *(undefined2 *)(puVar3 + -0x14) = 10;
            puVar1 = (undefined4 *)(puVar3 + -0x14);
          }
          else if (local_1e == 2) {
            *(short **)(puVar3 + -0x16) = local_32;
            *(int *)(puVar3 + -0x1a) = local_22;
            puVar1 = (undefined4 *)(puVar3 + -0x1a);
          }
          else {
            puVar1 = (undefined4 *)(puVar3 + -0x12);
            if (local_1e == 3) {
              if (local_22 == *(int *)(unaff_A5 + -0x147a)) {
                *(undefined4 *)(puVar3 + -0x16) = 0x113d2;
                mac_CODE9_1418();
                puVar1 = (undefined4 *)(puVar3 + -0x12);
              }
              else {
                *(undefined2 *)(puVar3 + -0x14) = 10;
                puVar1 = (undefined4 *)(puVar3 + -0x14);
              }
            }
          }
        }
      }
    }
    *(undefined4 *)(puVar3 + -0xe) = 0x11350;
    uVar2 = mac_CODE9_15bc();
    puVar1 = (undefined4 *)(puVar3 + -10);
  } while ((char)uVar2 == '\0');
  *(undefined4 *)(puVar3 + -0xe) = local_1c;
  return uVar2 & 0xffffff00;
}


/* CODE segment address 00011418 */

void mac_CODE9_1418(void)

{
  bool bVar1;
  int in_D0;
  int in_D1;
  undefined4 unaff_D3;
  int unaff_A5;
  char *pcVar2;
  undefined2 uStack_3c;
  char local_3a;
  undefined1 uStack_39;
  undefined2 uStack_38;
  undefined4 local_36;
  undefined1 local_32;
  int local_30;
  undefined2 local_2c;
  undefined4 local_2a;
  int local_1c;
  int local_18;
  
  local_2a = *(undefined4 *)(unaff_A5 + -0x147a);
  local_2c = 8;
  local_30 = in_D1 + 10;
  local_32 = 0;
  local_36 = *(undefined4 *)(in_D1 + 10);
  local_3a = (char)((uint)*(undefined4 *)(unaff_A5 + -0x150c) >> 0x18);
  uStack_38 = (undefined2)*(undefined4 *)(unaff_A5 + -0x150c);
  if (local_3a == '\0') {
    local_1c = in_D0;
    local_18 = in_D1;
    if (*(char *)(in_D0 + 0x20) == '\0') {
      uStack_3c = 1;
      local_3a = '\x14';
      uStack_39 = 0x7a;
      (*(code *)(unaff_A5 + 0x52))();
      uStack_3c = 1;
      local_3a = '\x14';
      uStack_39 = 0x8e;
      (*(code *)(unaff_A5 + 0x38a))();
    }
    if ((*(char *)(local_1c + 0x20) == '\x14') || (*(short *)(local_18 + 0xc) < 0x12)) {
      bVar1 = true;
    }
    else {
      bVar1 = false;
    }
    if ((bVar1) || (0x123 < *(short *)(local_18 + 0xc))) {
      bVar1 = true;
    }
    else {
      bVar1 = false;
    }
    if (bVar1) {
      pcVar2 = &local_3a;
      local_3a = '\0';
      uStack_39 = 10;
    }
    else {
      local_3a = (char)((ushort)*(undefined2 *)(local_18 + 0xc) >> 8);
      uStack_39 = (undefined1)*(undefined2 *)(local_18 + 0xc);
      uStack_3c = *(undefined2 *)(local_18 + 10);
      pcVar2 = (char *)&uStack_3c;
      *(char *)(local_1c + 0x20) = *(char *)(local_1c + 0x20) + '\x01';
      *(int *)((uint)*(byte *)(local_1c + 0x20) * 4 + local_1c + 0x22) =
           (short)(*(short *)(local_18 + 0xc) + -0x12) * 0x38d;
      *(int *)((uint)*(byte *)(local_1c + 0x20) * 4 + local_1c + 0x76) =
           *(short *)(local_18 + 10) * 0x38d;
      (*(code *)(unaff_A5 + 0x38a))();
    }
    *(undefined4 *)(pcVar2 + -4) = unaff_D3;
    *(undefined2 *)(pcVar2 + -6) = 0x6a;
    *(undefined2 *)(pcVar2 + -8) = 0x30;
    *(undefined4 *)(pcVar2 + -0xc) = 0x11584;
    (*(code *)(unaff_A5 + 0x7a))();
    *(undefined4 *)(pcVar2 + -0xc) = 0x1158e;
    (*(code *)(unaff_A5 + 0x15a))();
    *(undefined2 *)(pcVar2 + -10) = 99;
    *(undefined2 *)(pcVar2 + -0xc) = 0x68;
    *(undefined4 *)(pcVar2 + -0x10) = 0x115ac;
    (*(code *)(unaff_A5 + 0x7a))();
    *(undefined4 *)(pcVar2 + -0x10) = 0x115b6;
    (*(code *)(unaff_A5 + 0x15a))();
  }
  return;
}


/* CODE segment address 000115bc */

undefined4 mac_CODE9_15bc(void)

{
  int in_D0;
  char *unaff_D2;
  undefined4 unaff_D3;
  char unaff_D4b;
  int unaff_A5;
  char cStack_64;
  int local_2e;
  short local_2a;
  undefined1 auStack_28 [4];
  int local_24;
  
  cStack_64 = (char)((uint)&local_2a >> 0x18);
  if (cStack_64 != '\0') {
    local_24 = in_D0;
    if (local_2a == 1) {
      if ('\0' < *(char *)(in_D0 + 0x20)) {
        mac_CODE9_11d0((short)&local_2a,auStack_28);
      }
      if (*unaff_D2 == unaff_D4b) {
        return 0xff;
      }
      *unaff_D2 = *unaff_D2 + '\x01';
      (*(code *)(unaff_A5 + 0x38a))();
      for (local_2e = 6; local_2e < 0xb; local_2e = local_2e + 1) {
        (*(code *)(unaff_A5 + 0x38a))();
      }
      (*(code *)(unaff_A5 + 0x38a))();
      *(undefined1 *)(local_24 + 0x20) = 0;
      *(undefined1 *)(local_24 + 0xe8) = 0;
      *(undefined1 *)(local_24 + 0x21) = 1;
      (*(code *)(unaff_A5 + 0x15a))(0x30,0x6a,(short)((uint)unaff_D3 >> 0x10),(char)unaff_D3);
      (*(code *)(unaff_A5 + 0x7a))(0x68,99);
      (*(code *)(unaff_A5 + 0x15a))();
    }
    else if (local_2a == 5) {
      *(undefined1 *)(in_D0 + 0x21) = *(undefined1 *)(in_D0 + 0x20);
      (*(code *)(unaff_A5 + 0x38a))();
    }
    else if ((((local_2a == 6) || (local_2a == 7)) || (local_2a == 8)) ||
            ((local_2a == 9 || (local_2a == 10)))) {
      (*(code *)(unaff_A5 + 0x38a))();
      *(char *)(local_24 + 0xe8) = (char)local_2a + -6;
      (*(code *)(unaff_A5 + 0x38a))();
    }
  }
  return 0;
}


/* CODE segment address 00011784 */

undefined4 mac_CODE9_1784(void)

{
  int *piVar1;
  undefined4 uVar2;
  int unaff_A5;
  undefined1 *puVar3;
  int aiStack_36 [5];
  undefined2 local_22;
  undefined4 local_20;
  short local_1c;
  short local_1a;
  short local_18;
  short local_16;
  undefined4 local_14;
  
  local_1c = 0;
  for (local_1a = 0; local_1a < 0x59; local_1a = local_1a + 1) {
    if (0 < *(short *)((int)(short)(local_1a << 1) + unaff_A5 + -0x1b6)) {
      local_1c = local_1c + 1;
    }
  }
  if (local_1c < 0x50) {
    local_18 = 4;
    local_20 = 0;
    local_22 = 0x15ea;
    aiStack_36[4] = 0;
    local_14 = 0xffffffff;
    (*(code *)(unaff_A5 + 0x38a))();
    piVar1 = aiStack_36 + 4;
    while( true ) {
      puVar3 = (undefined1 *)piVar1;
      *(undefined4 *)(puVar3 + -4) = 0;
      *(short **)(puVar3 + -8) = &local_16;
      if (local_16 == 1) {
        *(undefined4 *)(puVar3 + -0xc) = local_14;
        *(undefined4 *)(puVar3 + -0x10) = 0x11840;
        mac_CODE9_0000();
        return 1;
      }
      if (local_16 == 2) break;
      if (((((((local_16 == 4) || (local_16 == 5)) || (local_16 == 6)) ||
            ((local_16 == 7 || (local_16 == 8)))) ||
           ((local_16 == 9 || ((local_16 == 10 || (local_16 == 0xb)))))) ||
          ((local_16 == 0xc || (piVar1 = (int *)(puVar3 + -8), local_16 == 0xd)))) &&
         (piVar1 = (int *)(puVar3 + -8), local_18 != local_16)) {
        *(undefined4 *)(puVar3 + -0xc) = 0x11874;
        (*(code *)(unaff_A5 + 0x38a))();
        *(undefined4 *)(puVar3 + -0xc) = 0x11888;
        (*(code *)(unaff_A5 + 0x38a))();
        local_18 = local_16;
        piVar1 = (int *)(puVar3 + -8);
      }
    }
    *(undefined4 *)(puVar3 + -0xc) = local_14;
    return 0;
  }
  local_20 = 0x117e6;
  uVar2 = (*(code *)(unaff_A5 + 0x17a))();
  return uVar2;
}


/* CODE segment address 000118ea */

void mac_CODE9_18ea(void)

{
  int in_D0;
  
  mac_CODE9_0346();
  *(int *)(in_D0 + 0x5ea) = *(int *)(in_D0 + 0x476) + -0x708;
  *(int *)(in_D0 + 0x63e) = *(int *)(in_D0 + 0x47a) + -0x708;
  *(undefined1 *)(in_D0 + 0x5c8) = 0;
  return;
}


/* CODE segment address 0001193e */

uint mac_CODE9_193e(void)

{
  byte bVar1;
  int in_D0;
  uint uVar2;
  int unaff_A5;
  
  (*(code *)(unaff_A5 + 0x17a))(0);
  *(undefined1 *)(in_D0 + 0x5bd) = 0xff;
  bVar1 = *(byte *)(in_D0 + 0x5be);
  uVar2 = (uint)bVar1;
  if (bVar1 == 1) {
    *(int *)(unaff_A5 + -0x140e) = *(int *)(unaff_A5 + -0x140e) + 1;
    uVar2 = *(int *)(unaff_A5 + -0x140e) - 1;
  }
  else if (bVar1 == 2) {
    *(int *)(unaff_A5 + -0x140a) = *(int *)(unaff_A5 + -0x140a) + 1;
    uVar2 = *(int *)(unaff_A5 + -0x140a) - 1;
  }
  else if (bVar1 == 3) {
    *(int *)(unaff_A5 + -0x1406) = *(int *)(unaff_A5 + -0x1406) + 1;
    uVar2 = *(int *)(unaff_A5 + -0x1406) - 1;
  }
  return uVar2;
}


/* CODE segment address 00011a80 */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE9_1a80(void)

{
  short *unaff_A4;
  
  *unaff_A4 = *unaff_A4 + -1;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 00011a84 */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE9_1a84(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 00011b24 */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE9_1b24(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


