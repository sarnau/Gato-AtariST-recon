/* CODE segment address 00010000 */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE6_0000(void)

{
  int unaff_A5;
  
  (*(code *)(unaff_A5 + 0x7a))();
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 000100ae */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE6_00ae(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 00010104 */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE6_0104(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 00010180 */

void mac_CODE6_0180(void)

{
  char in_D1b;
  int unaff_A5;
  
  s_2NpNuGame_00010571[9] = in_D1b + '0';
  (*(code *)(unaff_A5 + 0x192))();
  (*(code *)(unaff_A5 + 0xaa))();
  (*(code *)(unaff_A5 + 0xaa))();
  (*(code *)(unaff_A5 + 0xaa))();
  (*(code *)(unaff_A5 + 0xaa))();
  (*(code *)(unaff_A5 + 0xaa))();
  (*(code *)(unaff_A5 + 0xaa))();
  (*(code *)(unaff_A5 + 0xaa))();
  (*(code *)(unaff_A5 + 0x1ba))();
  return;
}


/* CODE segment address 0001025c */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE6_025c(void)

{
  bool bVar1;
  int in_D0;
  int in_D1;
  int unaff_A5;
  undefined1 uStack_d;
  
  uStack_d = (char)in_D1;
  s_2NpNuGame_00010571[9] = uStack_d + '0';
  (*(code *)(unaff_A5 + 0x192))();
  (*(code *)(unaff_A5 + 0x5a))();
  (*(code *)(unaff_A5 + 0x5a))();
  (*(code *)(unaff_A5 + 0x5a))();
  (*(code *)(unaff_A5 + 0x5a))();
  (*(code *)(unaff_A5 + 0x5a))();
  (*(code *)(unaff_A5 + 0x5a))();
  (*(code *)(unaff_A5 + 0x5a))();
  (*(code *)(unaff_A5 + 0x1ba))();
  *(undefined1 *)(unaff_A5 + -0x217) = 0;
  if ((*(char *)(in_D0 + 0x5bd) == '\0') && (in_D1 != 0)) {
    bVar1 = false;
  }
  else {
    bVar1 = true;
  }
  if (bVar1) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 0001052e */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE6_052e(void)

{
  undefined1 *puVar1;
  short sVar2;
  undefined1 *puVar3;
  
  sVar2 = 0x18;
  puVar1 = (undefined1 *)register0x0000003c;
  do {
    puVar3 = puVar1;
    *(undefined2 *)(puVar3 + -2) = 0;
    sVar2 = sVar2 + -1;
    puVar1 = puVar3 + -2;
  } while (sVar2 != -1);
  *(undefined2 *)(puVar3 + 0x16) = 0xfffb;
  *(undefined2 *)(puVar3 + 0x14) = 1;
  *(undefined2 *)(puVar3 + 0x18) = 7;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


