/* CODE segment address 00010000 */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE5_0000(void)

{
  int unaff_A5;
  int local_22;
  undefined1 auStack_1e [22];
  
  for (local_22 = 0; local_22 < 0xb; local_22 = local_22 + 1) {
    auStack_1e[local_22] = *(undefined1 *)(local_22 + unaff_A5 + -0x223);
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 000101e0 */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE5_01e0(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 00010602 */

void mac_CODE5_0602(void)

{
  short in_D1w;
  int unaff_D2;
  int unaff_A5;
  undefined2 local_1a;
  
  for (local_1a = 3; local_1a < 8; local_1a = local_1a + 1) {
    (*(code *)(unaff_A5 + 0x38a))();
  }
  for (local_1a = 0xe; local_1a < 0x18; local_1a = local_1a + 1) {
    (*(code *)(unaff_A5 + 0x38a))();
  }
  (*(code *)(unaff_A5 + 0x38a))();
  (*(code *)(unaff_A5 + 0x38a))();
  if (*(char *)((short)(in_D1w + -3) + unaff_D2 + 7) == '\0') {
    (*(code *)(unaff_A5 + 0x38a))();
  }
  else {
    (*(code *)(unaff_A5 + 0x38a))();
  }
  (*(code *)(unaff_A5 + 0x38a))();
  return;
}


