/* CODE segment address 00010000 */

void mac_CODE15_0000(void)

{
  int in_D0;
  char in_D1b;
  int extraout_D1;
  int extraout_D1_00;
  int extraout_D1_01;
  int extraout_D1_02;
  int unaff_A5;
  bool bVar1;
  undefined1 auStack_18 [4];
  int local_14;
  
  if (in_D1b == '7') {
    (*(code *)(unaff_A5 + 0x422))(0x2f,0x10b,auStack_18);
  }
  else if (in_D1b == '8') {
    (*(code *)(unaff_A5 + 0x422))(0x2f,0x124,auStack_18);
  }
  else if (in_D1b == '9') {
    (*(code *)(unaff_A5 + 0x422))(0x39,0x10b,auStack_18);
  }
  else if (in_D1b == '0') {
    (*(code *)(unaff_A5 + 0x422))(0x39,0x124,auStack_18);
  }
  else if (in_D1b == '1') {
    (*(code *)(unaff_A5 + 0x422))(0x45,0x10b,auStack_18);
  }
  else if (in_D1b == '2') {
    (*(code *)(unaff_A5 + 0x422))(0x45,0x124,auStack_18);
  }
  else if (in_D1b == '3') {
    (*(code *)(unaff_A5 + 0x422))(0x45,0x13d,auStack_18);
  }
  else if (in_D1b == '4') {
    (*(code *)(unaff_A5 + 0x422))(0x4f,0x10b,auStack_18);
  }
  else if (in_D1b == '5') {
    (*(code *)(unaff_A5 + 0x422))(0x4f,0x124,auStack_18);
  }
  else if (in_D1b == '6') {
    (*(code *)(unaff_A5 + 0x422))(0x4f,0x13e,auStack_18);
  }
  else if (in_D1b == '-') {
    (*(code *)(unaff_A5 + 0x422))(0x34,0xf4,auStack_18);
  }
  else if (in_D1b == '`') {
    (*(code *)(unaff_A5 + 0x422))(0x4a,0xf4,auStack_18);
  }
  else if (in_D1b == 'I') {
    (*(code *)(unaff_A5 + 0x41a))(0x16,0x1c5,auStack_18);
  }
  else if (in_D1b == 'J') {
    (*(code *)(unaff_A5 + 0x41a))(0x1d,0x1be,auStack_18);
  }
  else if (in_D1b == 'K') {
    (*(code *)(unaff_A5 + 0x41a))(0x1e,0x1db,auStack_18);
  }
  else if (in_D1b == 'L') {
    (*(code *)(unaff_A5 + 0x41a))(0x1d,0x1cc,auStack_18);
  }
  else if (in_D1b == '<') {
    (*(code *)(unaff_A5 + 0x41a))(0x25,0x1c5,auStack_18);
  }
  else if (in_D1b == 'i') {
    (*(code *)(unaff_A5 + 0x442))(0x1c,0x194,auStack_18);
  }
  else if (in_D1b == 'j') {
    (*(code *)(unaff_A5 + 0x442))(0x31,0x17f,auStack_18);
  }
  else if (in_D1b == 'k') {
    (*(code *)(unaff_A5 + 0x442))(0x30,0x194,auStack_18);
  }
  else if (in_D1b == 'l') {
    (*(code *)(unaff_A5 + 0x442))(0x31,0x1aa,auStack_18);
  }
  else if (in_D1b == ',') {
    (*(code *)(unaff_A5 + 0x442))(0x45,0x194,auStack_18);
  }
  else if ((in_D1b == 'q') || (in_D1b == 'Q')) {
    (*(code *)(unaff_A5 + 0x432))(0x46,0x168,auStack_18);
  }
  else if ((in_D1b == 'w') || (in_D1b == 'W')) {
    (*(code *)(unaff_A5 + 0x432))(0x3d,0x168,auStack_18);
  }
  else if ((in_D1b == 'e') || (in_D1b == 'E')) {
    (*(code *)(unaff_A5 + 0x432))(0x34,0x168,auStack_18);
  }
  else if ((in_D1b == 'r') || (in_D1b == 'R')) {
    (*(code *)(unaff_A5 + 0x432))(0x2b,0x168,auStack_18);
  }
  else if ((in_D1b == 't') || (in_D1b == 'T')) {
    (*(code *)(unaff_A5 + 0x432))(0x22,0x168,auStack_18);
  }
  else if ((in_D1b == 'y') || (in_D1b == 'Y')) {
    (*(code *)(unaff_A5 + 0x432))(0x19,0x168,auStack_18);
  }
  else if ((in_D1b == 'b') || (in_D1b == 'B')) {
    (*(code *)(unaff_A5 + 0x42a))(0x35,0x1cc,auStack_18);
  }
  else if ((in_D1b == 'o') || (in_D1b == 'O')) {
    (*(code *)(unaff_A5 + 0x42a))(0x41,0x1cc,auStack_18);
  }
  else if ((in_D1b == 'd') || (in_D1b == 'D')) {
    (*(code *)(unaff_A5 + 0x42a))(0x4d,0x1cc,auStack_18);
  }
  else if ((in_D1b == 'P') || (in_D1b == 'p')) {
    *(undefined1 *)(unaff_A5 + -0x148f) = 0xff;
    *(undefined1 *)(unaff_A5 + -0x1490) = 0;
  }
  else if ((in_D1b == 'M') || (in_D1b == 'm')) {
    *(undefined1 *)(unaff_A5 + -0x148f) = 0;
    *(undefined1 *)(unaff_A5 + -0x1490) = 0xff;
  }
  else if ((in_D1b == 'C') || (in_D1b == 'c')) {
    if (*(int *)(in_D0 + 0x3a4) < 0x5dc) {
      *(undefined1 *)(unaff_A5 + -0x148f) = 0;
      *(undefined1 *)(unaff_A5 + -0x1490) = 0;
    }
  }
  else if ((in_D1b == 'G') || (in_D1b == 'g')) {
    mac_CODE15_0778();
  }
  else if ((in_D1b == 'S') || (in_D1b == 's')) {
    local_14 = in_D0;
    (*(code *)(unaff_A5 + 0x1d2))();
    (*(code *)(unaff_A5 + 0x1d2))();
    bVar1 = extraout_D1_00 == extraout_D1;
    if (bVar1) {
      (*(code *)(unaff_A5 + 0x1d2))();
      (*(code *)(unaff_A5 + 0x1d2))();
      bVar1 = extraout_D1_02 == extraout_D1_01;
    }
    if ((bVar1) || (*(char *)(unaff_A5 + -0x1490) != '\0')) {
      bVar1 = true;
    }
    else {
      bVar1 = false;
    }
    if ((bVar1) && ('\0' < *(char *)(local_14 + 0x5e7))) {
      mac_CODE15_0778();
    }
  }
  return;
}


/* CODE segment address 00010778 */

void mac_CODE15_0778(void)

{
  short sVar1;
  short extraout_D1w;
  short extraout_D1w_00;
  short extraout_D1w_01;
  short extraout_D1w_02;
  int unaff_A5;
  int *piVar2;
  undefined1 *puVar3;
  int *piVar4;
  int iStack_3a;
  short local_36 [4];
  int iStack_2e;
  undefined1 local_2a [2];
  undefined4 local_28;
  short local_24;
  short local_22;
  int local_20;
  undefined1 auStack_1c [20];
  
  if (*(char *)(unaff_A5 + -0x1490) == '\0') {
    local_28 = *(undefined4 *)(unaff_A5 + -0x148a);
    (*(code *)(unaff_A5 + 0x1c2))();
    (*(code *)(unaff_A5 + 0x1d2))();
    local_22 = extraout_D1w_01;
    (*(code *)(unaff_A5 + 0x1c2))();
    (*(code *)(unaff_A5 + 0x1d2))();
    local_24 = extraout_D1w_02;
  }
  else {
    local_28 = *(undefined4 *)(unaff_A5 + -0x147a);
    (*(code *)(unaff_A5 + 0x1d2))();
    local_22 = extraout_D1w + 0x12;
    (*(code *)(unaff_A5 + 0x1d2))();
    local_24 = extraout_D1w_00;
  }
  puVar3 = local_2a;
  for (local_20 = 2; local_20 < 0xc; local_20 = local_20 + 2) {
    *(undefined1 **)(puVar3 + -4) = auStack_1c;
    sVar1 = (short)local_20;
    *(short *)(puVar3 + -6) = local_22 - sVar1;
    *(short *)(puVar3 + -8) = local_24 - sVar1;
    *(short *)(puVar3 + -10) = sVar1 + local_22;
    *(short *)(puVar3 + -0xc) = sVar1 + local_24;
    piVar2 = (int *)(puVar3 + -0x10);
    puVar3 = puVar3 + -0x10;
    *piVar2 = (int)auStack_1c;
  }
  for (local_20 = 10; 0 < local_20; local_20 = local_20 + -2) {
    *(undefined1 **)(puVar3 + -4) = auStack_1c;
    sVar1 = (short)local_20;
    *(short *)(puVar3 + -6) = local_22 - sVar1;
    *(short *)(puVar3 + -8) = local_24 - sVar1;
    *(short *)(puVar3 + -10) = sVar1 + local_22;
    *(short *)(puVar3 + -0xc) = sVar1 + local_24;
    piVar4 = (int *)(puVar3 + -0x10);
    puVar3 = puVar3 + -0x10;
    *piVar4 = (int)auStack_1c;
  }
  *(undefined2 *)(puVar3 + -2) = 8;
  return;
}


