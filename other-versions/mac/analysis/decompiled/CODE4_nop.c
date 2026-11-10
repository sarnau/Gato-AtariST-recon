/* CODE segment address 00010000 */

void mac_CODE4_0000(void)

{
  return;
}


/* CODE segment address 0001003c */

uint mac_CODE4_003c(void)

{
  int *piVar1;
  uint uVar2;
  int unaff_A5;
  undefined1 *puVar3;
  int local_2e [4];
  undefined2 local_1e;
  undefined4 local_1c;
  char local_18;
  ushort local_14;
  ushort local_12;
  undefined4 local_10;
  
  local_18 = -1;
  local_12 = 0xff;
  local_14 = (ushort)(char)(*(char *)(unaff_A5 + -0x1424) + '\x03');
  local_1c = 0;
  local_1e = 0x12d;
  local_2e[3] = 0;
  local_10 = 0xffffffff;
  uVar2 = (*(code *)(unaff_A5 + 0x38a))();
  piVar1 = local_2e + 3;
  while( true ) {
    puVar3 = (undefined1 *)piVar1;
    if (local_18 == '\0') {
      return uVar2;
    }
    *(undefined4 *)(puVar3 + -4) = 0;
    *(ushort **)(puVar3 + -8) = &local_12;
    uVar2 = (uint)local_12;
    if (local_12 == 1) break;
    if (local_12 == 2) {
      *(undefined4 *)(puVar3 + -0xc) = local_10;
      return uVar2 & 0xffffff00;
    }
    if (((((((local_12 == 3) || (local_12 == 4)) || (local_12 == 5)) ||
          ((local_12 == 6 || (local_12 == 7)))) ||
         ((local_12 == 8 || ((local_12 == 9 || (local_12 == 10)))))) ||
        ((local_12 == 0xb || (piVar1 = (int *)(puVar3 + -8), local_12 == 0xc)))) &&
       (uVar2 = (uint)local_14, piVar1 = (int *)(puVar3 + -8), local_14 != local_12)) {
      *(undefined4 *)(puVar3 + -0xc) = 0x100e0;
      (*(code *)(unaff_A5 + 0x38a))();
      *(undefined4 *)(puVar3 + -0xc) = 0x100f4;
      uVar2 = (*(code *)(unaff_A5 + 0x38a))();
      local_14 = local_12;
      piVar1 = (int *)(puVar3 + -8);
    }
  }
  *(char *)(unaff_A5 + -0x1424) = (char)(local_14 - 3);
  *(undefined4 *)(puVar3 + -0xc) = local_10;
  return CONCAT31((uint3)(byte)((ushort)(local_14 - 3) >> 8),1);
}


/* CODE segment address 00010156 */

/* WARNING: Removing unreachable block (ram,0x0001031e) */

void mac_CODE4_0156(void)

{
  undefined1 *puVar1;
  int unaff_A5;
  undefined1 auStack_18 [8];
  undefined1 *local_10;
  
  puVar1 = auStack_18;
  (*(code *)(unaff_A5 + 0xf2))(0x122,0x1ea,0x50,0x14,auStack_18);
  local_10 = puVar1;
  (*(code *)(unaff_A5 + 0x15a))
            (0x5f,10,auStack_18,0x7d3,0,0,0x4e,0x92,0x2d,10,auStack_18,1,2,0xc,puVar1);
  (*(code *)(unaff_A5 + 0x15a))(0x5f,0xa7,auStack_18,0x837,0,0,0x4e,0x12f,0x14,0xa7,auStack_18);
  (*(code *)(unaff_A5 + 0x15a))(0x5f,0x144,auStack_18,0x89b,0,0,0x4e,0x1c2,0x19,0x14e,auStack_18);
  (*(code *)(unaff_A5 + 0x15a))(0xcc,10,auStack_18,0x8ff,0,0,0xbb,0x92,0x90,10,auStack_18);
  (*(code *)(unaff_A5 + 0x15a))(0xcc,0xa7,auStack_18,0x963,0,0,0xbb,0x12f,0x86,0xa7,auStack_18);
  (*(code *)(unaff_A5 + 0x15a))(0xcc,0x144,auStack_18,0x9c7,0,0,0xbb,0x1cc,0x86,0x144,auStack_18);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* CODE segment address 00010332 */

uint mac_CODE4_0332(void)

{
  undefined4 uVar1;
  int *piVar2;
  uint in_D0;
  undefined1 *puVar3;
  int local_16;
  short local_12 [5];
  
  local_16 = 0;
  piVar2 = &local_16;
  while( true ) {
    while( true ) {
      puVar3 = (undefined1 *)piVar2;
      if (6 < local_16) {
        return in_D0;
      }
      *(undefined4 *)(puVar3 + -4) = 0;
      *(short *)(puVar3 + -6) = (short)(local_16 + 0x7e4);
      *(undefined4 *)(puVar3 + -10) = 0;
      *(undefined4 *)(puVar3 + -0xe) = 0xffffffff;
      uVar1 = *(undefined4 *)(puVar3 + -0xe);
      *(undefined4 *)(puVar3 + -0xe) = uVar1;
      *(undefined2 *)(puVar3 + -0x10) = 2;
      *(undefined4 *)(puVar3 + -0x14) = 0;
      *(short **)(puVar3 + -0x18) = local_12;
      in_D0 = CONCAT22((short)((uint)(local_16 + 0x7e4) >> 0x10),local_12[0]);
      if (local_12[0] != 1) break;
      local_16 = local_16 + 1;
      *(undefined4 *)(puVar3 + -0x1c) = uVar1;
      piVar2 = (int *)(puVar3 + -0x1c);
    }
    if (local_12[0] == 2) break;
    piVar2 = (int *)(puVar3 + -0x18);
    if (local_12[0] == 3) {
      local_16 = local_16 + -1;
      *(undefined4 *)(puVar3 + -0x1c) = uVar1;
      piVar2 = (int *)(puVar3 + -0x1c);
    }
  }
  *(undefined4 *)(puVar3 + -0x1c) = uVar1;
  return in_D0 & 0xffffff00;
}


/* CODE segment address 000103cc */

/* WARNING: Removing unreachable block (ram,0x00010438) */

void mac_CODE4_03cc(void)

{
  int unaff_A5;
  undefined1 auStack_14 [12];
  
  (*(code *)(unaff_A5 + 0xf2))(0x139,0x1af,0x28,0x42,auStack_14);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* CODE segment address 0001044c */

void mac_CODE4_044c(void)

{
  undefined1 *puVar1;
  undefined1 *puVar2;
  int unaff_A5;
  undefined1 auStack_46 [16];
  undefined1 auStack_36 [16];
  undefined1 auStack_26 [18];
  undefined4 local_14;
  
  local_14 = 0xffffffff;
  (*(code *)(unaff_A5 + 0x7a))(0,0x14be,0);
  (*(code *)(unaff_A5 + 0x1d2))();
  (*(code *)(unaff_A5 + 0x7a))();
  (*(code *)(unaff_A5 + 0x1d2))();
  (*(code *)(unaff_A5 + 0x7a))();
  puVar1 = auStack_26;
  (*(code *)(unaff_A5 + 0xa2))();
  puVar2 = auStack_36;
  (*(code *)(unaff_A5 + 0xa2))(puVar1);
  puVar1 = auStack_46;
  (*(code *)(unaff_A5 + 0xa2))(puVar2);
  (*(code *)(unaff_A5 + 0x32))(0,puVar1);
  (*(code *)(unaff_A5 + 0x32))();
  (*(code *)(unaff_A5 + 0x32))();
  return;
}


