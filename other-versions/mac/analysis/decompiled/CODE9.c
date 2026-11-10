/* CODE segment address 00010000 */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE9_0000(void)

{
  int in_D0;
  int unaff_A5;
  undefined4 local_20;
  undefined4 local_18;
  
  local_20 = 0;
  for (local_18 = 0; local_18 < 0x59; local_18 = local_18 + 1) {
    if (0 < *(short *)(local_18 * 2 + unaff_A5 + -0x1b6)) {
      local_20 = local_20 + 1;
    }
  }
  if (0x4f < local_20) {
    (*(code *)(unaff_A5 + 0x17a))();
    return;
  }
  mac_CODE9_103e();
  mac_CODE9_0dc8();
  for (local_18 = 1; local_18 <= (short)*(char *)(in_D0 + 0x5c2); local_18 = local_18 + 1) {
    (*(code *)(unaff_A5 + 0xe2))();
    mac_CODE9_0f6a();
    (*(code *)(unaff_A5 + 0xe2))();
    (*(code *)(unaff_A5 + 0x1ca))();
  }
  mac_CODE9_0246();
  *(undefined4 *)(unaff_A5 + -0x1412) = 0;
  *(undefined4 *)(unaff_A5 + -0x1402) = 0;
  *(undefined1 *)(unaff_A5 + -0x13fa) = 0;
  if (*(char *)(in_D0 + 0x5be) == '\x03') {
    (*(code *)(unaff_A5 + 0x412))();
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if ('\x0e' < *(char *)(in_D0 + 0x5c1)) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 000101a2 */

/* WARNING: Control flow encountered bad instruction data */

uint mac_CODE9_01a2(void)

{
  char *in_D0;
  
  if (*in_D0 != '\0') {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  return (uint)in_D0 & 0xffffff00;
}


/* CODE segment address 00010246 */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE9_0246(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 00010346 */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE9_0346(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 000103f0 */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE9_03f0(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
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

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE9_05de(void)

{
  mac_CODE9_0ce8();
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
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

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE9_0c22(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 00010c62 */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE9_0c62(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 00010cb6 */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE9_0cb6(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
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

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE9_1250(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 00011418 */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE9_1418(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 000115bc */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE9_15bc(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 00011784 */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE9_1784(void)

{
  int unaff_A5;
  undefined2 local_1c;
  undefined2 local_1a;
  
  local_1c = 0;
  for (local_1a = 0; local_1a < 0x59; local_1a = local_1a + 1) {
    if (0 < *(short *)((int)(short)(local_1a << 1) + unaff_A5 + -0x1b6)) {
      local_1c = local_1c + 1;
    }
  }
  if (0x4f < local_1c) {
    (*(code *)(unaff_A5 + 0x17a))();
    return;
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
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

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE9_193e(void)

{
  int unaff_A5;
  
  (*(code *)(unaff_A5 + 0x17a))(0);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


