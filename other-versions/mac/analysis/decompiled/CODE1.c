/* CODE segment address 00010000 */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE1_0000(void)

{
  int unaff_A5;
  
  mac_CODE1_002e();
  *(uint *)(unaff_A5 + -0x104) =
       CONCAT22((short)((uint)(unaff_A5 + -4) >> 0x10),(short)(unaff_A5 + -4) + -0xca);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 0001002e */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE1_002e(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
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

void FUN_000101ee(void)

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

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE1_0300(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 0001053e */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE1_053e(void)

{
  int unaff_A5;
  
  *(undefined4 *)(unaff_A5 + -0x254) = 0x160;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 00010776 */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE1_0776(void)

{
  bool bVar1;
  int in_D0;
  int unaff_A5;
  
  if (*(char *)(unaff_A5 + -0x1427) == '\0') {
    if (-1 < *(char *)(in_D0 + 0x5c2)) {
      mac_CODE1_25f0();
      mac_CODE1_0890();
                    /* WARNING: Subroutine does not return */
      mac_CODE1_0138();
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
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
  }
  return;
}


/* CODE segment address 00010890 */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE1_0890(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 00010ab4 */

void mac_CODE1_0ab4(void)

{
  int in_D0;
  char cVar1;
  bool bVar2;
  undefined1 auStack_24 [4];
  int local_20;
  undefined4 local_1c;
  int local_18;
  int local_14;
  
  if ((*(int *)(in_D0 + 0x2d8) < 0) && (*(char *)(in_D0 + 0xdf) == -1)) {
    bVar2 = true;
  }
  else {
    bVar2 = false;
  }
  bVar2 = !bVar2;
  if (bVar2) {
    if ((*(int *)(in_D0 + 0x2d8) < 1) || (*(char *)(in_D0 + 0xde) != -1)) {
      bVar2 = false;
    }
    else {
      bVar2 = true;
    }
    bVar2 = !bVar2;
  }
  if (bVar2) {
    cVar1 = '\0';
  }
  else {
    cVar1 = '\n';
  }
  local_14 = (int)(short)cVar1;
  if (*(char *)(in_D0 + 0x3b4) == '\0') {
    cVar1 = '2';
  }
  else {
    cVar1 = '\0';
  }
  local_18 = (int)(short)cVar1;
  if ((*(char *)(in_D0 + 0x31c) == '\0') || (*(int *)(in_D0 + 0x2b2) < 0x579)) {
    bVar2 = false;
  }
  else {
    bVar2 = true;
  }
  if (bVar2) {
    cVar1 = '\x05';
  }
  else {
    cVar1 = '\0';
  }
  local_20 = (int)(short)cVar1;
  local_1c = 0;
  if ((*(int *)(in_D0 + 0x354) < 1) || (*(char *)(in_D0 + 0x3b4) != '\x02')) {
    bVar2 = false;
  }
  else {
    bVar2 = true;
  }
  bVar2 = !bVar2;
  if (bVar2) {
    if ((*(int *)(in_D0 + 0x334) < 1) || (*(char *)(in_D0 + 0x3b4) != '\0')) {
      bVar2 = false;
    }
    else {
      bVar2 = true;
    }
    bVar2 = !bVar2;
  }
  if (!bVar2) {
                    /* WARNING: Subroutine does not return */
    mac_CODE1_0138();
  }
                    /* WARNING: Subroutine does not return */
  mac_CODE1_0178(auStack_24);
}


/* CODE segment address 00010cae */

void mac_CODE1_0cae(void)

{
                    /* WARNING: Subroutine does not return */
  mac_CODE1_0138();
}


/* CODE segment address 00010f5c */

void mac_CODE1_0f5c(void)

{
                    /* WARNING: Subroutine does not return */
  mac_CODE1_0138();
}


/* CODE segment address 00010fd0 */

void mac_CODE1_0fd0(void)

{
  int iVar1;
  int iVar2;
  int in_D0;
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
                    /* WARNING: Subroutine does not return */
    mac_CODE1_0138();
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
                    /* WARNING: Subroutine does not return */
    mac_CODE1_0138();
  }
  return;
}


/* CODE segment address 00011064 */

void mac_CODE1_1064(void)

{
                    /* WARNING: Subroutine does not return */
  mac_CODE1_0178();
}


/* CODE segment address 000110d6 */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE1_10d6(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 0001116e */

void mac_CODE1_116e(void)

{
  bool bVar1;
  int in_D0;
  int unaff_A5;
  
  if ((*(char *)(unaff_A5 + -0x1417) == '\0') || (*(int *)(in_D0 + 0x354) < 1)) {
    bVar1 = false;
  }
  else {
    bVar1 = true;
  }
  if (bVar1) {
                    /* WARNING: Subroutine does not return */
    mac_CODE1_0138();
  }
  if (*(char *)(in_D0 + 0x3b4) == '\x02') {
    if (0 < *(int *)(in_D0 + 0x354)) {
      mac_CODE1_2b32();
                    /* WARNING: Subroutine does not return */
      mac_CODE1_0138();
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
                    /* WARNING: Subroutine does not return */
      mac_CODE1_0138();
    }
  }
  return;
}


/* CODE segment address 0001132c */

void mac_CODE1_132c(void)

{
  int in_D0;
  int unaff_A5;
  bool bVar1;
  
  bVar1 = *(char *)(unaff_A5 + -0x1422) == -1;
  if (bVar1) {
    bVar1 = *(char *)(in_D0 + 800) == '\x01';
  }
  if (bVar1) {
    mac_CODE1_3168();
  }
                    /* WARNING: Subroutine does not return */
  mac_CODE1_0138();
}


/* CODE segment address 000115a8 */

/* WARNING: Removing unreachable block (ram,0x00011718) */

void mac_CODE1_15a8(void)

{
                    /* WARNING: Subroutine does not return */
  mac_CODE1_0138();
}


/* CODE segment address 0001171e */

void mac_CODE1_171e(void)

{
  int unaff_A5;
  
  if (0 < *(int *)(unaff_A5 + -0x1466)) {
                    /* WARNING: Subroutine does not return */
    mac_CODE1_0138();
  }
  return;
}


/* CODE segment address 00011a84 */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE1_1a84(void)

{
  FUN_000101ee();
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 00011af0 */

void mac_CODE1_1af0(void)

{
                    /* WARNING: Subroutine does not return */
  mac_CODE1_0138();
}


/* CODE segment address 00011b50 */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE1_1b50(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 00011b74 */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE1_1b74(void)

{
  int in_D0;
  int extraout_D1;
  
  mac_CODE1_015e();
  *(undefined1 *)(extraout_D1 + in_D0 + 0xe4) = 0xff;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 00011c68 */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE1_1c68(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 00011cc6 */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE1_1cc6(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 00011d10 */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE1_1d10(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 00011e86 */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE1_1e86(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 00011f42 */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE1_1f42(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 00011fb4 */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE1_1fb4(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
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

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE1_20de(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 000122b2 */

void mac_CODE1_22b2(void)

{
  int in_D0;
  int unaff_A5;
  bool bVar1;
  
  bVar1 = *(char *)(in_D0 + 0x424) == -1;
  if (bVar1) {
    bVar1 = *(char *)(unaff_A5 + -0x141e) == '\0';
  }
  if (bVar1) {
    mac_CODE1_1fb4();
    if (-1 < *(char *)(in_D0 + 0x5c2)) {
                    /* WARNING: Subroutine does not return */
      mac_CODE1_0138();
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
  int in_D0;
  int iVar1;
  int unaff_A5;
  
  if ((0 < *(short *)(in_D0 + 0xe6)) &&
     (*(short *)(in_D0 + 0xe6) = *(short *)(in_D0 + 0xe6) - *(short *)(unaff_A5 + -0x242),
     *(short *)(in_D0 + 0xe6) < 1)) {
    mac_CODE1_462c();
  }
  iVar1 = mac_CODE1_312c();
  if (iVar1 < 0xdac) {
    mac_CODE1_4158();
                    /* WARNING: Subroutine does not return */
    mac_CODE1_0178();
  }
  return;
}


/* CODE segment address 000125f0 */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE1_25f0(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 000127b4 */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE1_27b4(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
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
                    /* WARNING: Subroutine does not return */
  mac_CODE1_0178();
}


/* CODE segment address 00012c5a */

void mac_CODE1_2c5a(void)

{
                    /* WARNING: Subroutine does not return */
  mac_CODE1_0138();
}


/* CODE segment address 00012d1e */

void mac_CODE1_2d1e(void)

{
                    /* WARNING: Subroutine does not return */
  mac_CODE1_0178();
}


/* CODE segment address 00012d82 */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE1_2d82(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 00012dd2 */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE1_2dd2(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 00012ed8 */

void mac_CODE1_2ed8(void)

{
                    /* WARNING: Subroutine does not return */
  mac_CODE1_0178();
}


/* CODE segment address 00012f72 */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE1_2f72(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 0001300e */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE1_300e(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 0001312c */

void mac_CODE1_312c(void)

{
  FUN_000141aa();
  return;
}


/* CODE segment address 00013168 */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE1_3168(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 000132ac */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE1_32ac(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 00013302 */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE1_3302(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 00013332 */

void mac_CODE1_3332(void)

{
  undefined1 *in_D0;
  int in_D1;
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
                    /* WARNING: Subroutine does not return */
  mac_CODE1_0138();
}


/* CODE segment address 00013464 */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE1_3464(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 0001354c */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE1_354c(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 000135a0 */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE1_35a0(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 00013690 */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE1_3690(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 000136d0 */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE1_36d0(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 00014158 */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE1_4158(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 000141aa */

undefined8 FUN_000141aa(void)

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


/* CODE segment address 0001462c */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE1_462c(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 00014652 */

/* WARNING: Control flow encountered bad instruction data */

char * FUN_00014652(void)

{
  char *in_D0;
  
  if (*in_D0 != '\0') {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  return in_D0;
}


/* CODE segment address 00014668 */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE1_4668(void)

{
  int in_D0;
  int in_D1;
  int unaff_A5;
  
  if (*(char *)(in_D1 + unaff_A5 + -0x1420) == '\0') {
    mac_CODE1_026a();
    *(undefined1 *)(in_D1 + unaff_A5 + -0x1420) = 0xff;
    *(int *)(unaff_A5 + -0x146e) = in_D1 + 1 + *(int *)(unaff_A5 + -0x146e);
    if (0x32 < *(int *)(unaff_A5 + -0x146e)) {
      *(undefined1 *)(unaff_A5 + -0x1421) = 0;
    }
    if (in_D1 == 0) {
      *(undefined1 *)(in_D0 + 0x31c) = 0;
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
    if ((((in_D1 != 1) && (in_D1 != 2)) && (in_D1 != 3)) && ((in_D1 != 4 && (in_D1 != 5)))) {
      if (in_D1 == 6) {
        *(undefined1 *)(in_D0 + 0xdf) = 0;
      }
      else if ((in_D1 != 0xd) && (in_D1 != 0xc)) {
        if (in_D1 == 7) {
          *(undefined1 *)(in_D0 + 0xde) = 0;
        }
        else {
          if (in_D1 == 8) {
                    /* WARNING: Bad instruction - Truncating control flow here */
            halt_baddata();
          }
          if (in_D1 != 9) {
            if (in_D1 == 10) {
              if (*(char *)(in_D0 + 0x3b4) == '\0') {
                *(undefined1 *)(in_D0 + 0x3b4) = 1;
                mac_CODE1_1f42();
              }
            }
            else if ((in_D1 == 0xb) && (*(char *)(in_D0 + 0x3b4) == '\x02')) {
              *(undefined1 *)(in_D0 + 0x3b4) = 1;
              mac_CODE1_1f42();
            }
          }
        }
      }
    }
    mac_CODE1_481a();
  }
  return;
}


/* CODE segment address 0001481a */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE1_481a(void)

{
  int in_D1;
  
  if (in_D1 == 0) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if (in_D1 == 1) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if (in_D1 == 2) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if (in_D1 == 3) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if (in_D1 == 4) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if (in_D1 == 5) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if ((in_D1 == 0xd) || (in_D1 == 0xc)) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if (in_D1 == 6) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if (in_D1 != 7) {
    if (in_D1 == 8) {
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
    if (in_D1 == 9) {
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
    if (in_D1 == 10) {
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
    if (in_D1 != 0xb) {
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 00014b62 */

void mac_CODE1_4b62(void)

{
  int in_D0;
  int in_D1;
  
  mac_CODE1_312c();
  if (*(int *)(in_D1 + 0x3f0) < *(int *)(in_D0 + 0xda)) {
                    /* WARNING: Subroutine does not return */
    mac_CODE1_0178();
  }
                    /* WARNING: Subroutine does not return */
  mac_CODE1_0178();
}


/* CODE segment address 00015164 */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE1_5164(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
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

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE1_51ba(void)

{
  bool bVar1;
  int in_D0;
  int unaff_A5;
  undefined4 uVar2;
  
  if (*(char *)(unaff_A5 + -0x1490) == '\0') {
    if (*(char *)(unaff_A5 + -0x148f) == '\0') {
      uVar2 = *(undefined4 *)(unaff_A5 + -0x1476);
    }
    else {
      uVar2 = *(undefined4 *)(unaff_A5 + -0x1482);
    }
    if ((*(char *)(in_D0 + 0x40e) == '\0') || (0x13ec < *(int *)(in_D0 + 0x3a4))) {
      bVar1 = false;
    }
    else {
      bVar1 = true;
    }
    if ((bVar1) && (*(char *)(unaff_A5 + -0x1420) == '\0')) {
      bVar1 = true;
    }
    else {
      bVar1 = false;
    }
    if ((bVar1) || (*(char *)(unaff_A5 + -0x148f) == '\0')) {
      bVar1 = true;
    }
    else {
      bVar1 = false;
    }
    if (bVar1) {
      if (-1 < *(char *)(in_D0 + 0x5c2)) {
                    /* WARNING: Subroutine does not return */
        mac_CODE1_0138(uVar2);
      }
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
  }
  return;
}


/* CODE segment address 00015bd4 */

void mac_CODE1_5bd4(void)

{
  int in_D0;
  int in_D1;
  int unaff_A5;
  
  if (in_D1 < *(int *)(unaff_A5 + -0x1466)) {
                    /* WARNING: Subroutine does not return */
    mac_CODE1_0138();
  }
  *(undefined1 *)(in_D0 + 1) = *(undefined1 *)(unaff_A5 + -0x1463);
  *(int *)(unaff_A5 + -0x1466) = *(int *)(unaff_A5 + -0x1466) + -1;
  return;
}


/* CODE segment address 00015cac */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE1_5cac(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 00015d58 */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE1_5d58(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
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

/* WARNING: Control flow encountered bad instruction data */

void FUN_00015e70(void)

{
  undefined1 *puVar1;
  undefined2 in_D1w;
  short sVar2;
  undefined4 in_A0;
  undefined1 *puVar3;
  undefined2 local_e;
  
  sVar2 = 0xf;
  puVar1 = &stack0xfffffff4;
  do {
    puVar3 = puVar1;
    *(undefined2 *)(puVar3 + -2) = 0;
    sVar2 = sVar2 + -1;
    puVar1 = puVar3 + -2;
  } while (sVar2 != -1);
  *(undefined4 *)(puVar3 + -6) = 0x15e84;
  FUN_000101ee();
  *(undefined4 *)(puVar3 + 0x10) = in_A0;
  *(undefined2 *)(puVar3 + 0x14) = in_D1w;
  puVar3[0x19] = 3;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 00015eb4 */

/* WARNING: Control flow encountered bad instruction data */

void FUN_00015eb4(void)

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
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 00015ee0 */

/* WARNING: Control flow encountered bad instruction data */

void FUN_00015ee0(void)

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
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 00015f08 */

/* WARNING: Control flow encountered bad instruction data */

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
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 00015f20 */

/* WARNING: Control flow encountered bad instruction data */

void FUN_00015f20(void)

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
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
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


