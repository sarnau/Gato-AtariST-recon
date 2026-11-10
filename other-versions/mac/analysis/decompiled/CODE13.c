/* CODE segment address 00010000 */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE13_0000(void)

{
  bool bVar1;
  int in_D0;
  int in_D1;
  int unaff_A5;
  
  if (in_D0 == *(int *)(unaff_A5 + -0x148e)) {
    (*(code *)(unaff_A5 + 0x392))();
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if (in_D0 == *(int *)(unaff_A5 + -0x148a)) {
    *(undefined1 *)(unaff_A5 + -0x1490) = 0xff;
    *(undefined1 *)(unaff_A5 + -0x148f) = 0;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if (in_D0 == *(int *)(unaff_A5 + -0x1486)) {
    (*(code *)(unaff_A5 + 0x39a))();
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if ((in_D0 == *(int *)(unaff_A5 + -0x1482)) && (*(int *)(in_D1 + 0x3a4) < 0x5dc)) {
    bVar1 = true;
  }
  else {
    bVar1 = false;
  }
  if (bVar1) {
    *(undefined1 *)(unaff_A5 + -0x148f) = 0;
    *(undefined1 *)(unaff_A5 + -0x1490) = 0;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if (in_D0 == *(int *)(unaff_A5 + -0x1476)) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if (in_D0 == *(int *)(unaff_A5 + -0x147a)) {
    *(undefined1 *)(unaff_A5 + -0x1490) = 0;
    *(undefined1 *)(unaff_A5 + -0x148f) = 0xff;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if (in_D0 == *(int *)(unaff_A5 + -0x1472)) {
    mac_CODE13_0702();
  }
  if (in_D0 == *(int *)(unaff_A5 + -0x147e)) {
    mac_CODE13_0124();
  }
  return;
}


/* CODE segment address 00010124 */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE13_0124(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 00010234 */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE13_0234(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 0001049c */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE13_049c(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 000105b4 */

void mac_CODE13_05b4(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int in_D0;
  short sVar4;
  short *in_D1;
  int unaff_A5;
  bool bVar5;
  
  sVar4 = (short)(*in_D1 + -0x2f) / 0xc;
  if (sVar4 == 2) {
    iVar2 = (short)*(char *)(unaff_A5 + -0x21c) * 1000 + 100;
    iVar1 = *(int *)(in_D0 + 0x2b2);
    iVar3 = iVar2 - iVar1;
    bVar5 = iVar2 == iVar1;
    if (iVar2 > iVar1) {
      iVar3 = *(int *)(in_D0 + 0x354);
      bVar5 = *(int *)(in_D0 + 0x354) == 0;
    }
    if ((bVar5 || (iVar2 <= iVar1 && SBORROW4(iVar2,iVar1)) != iVar3 < 0) ||
       (*(char *)(unaff_A5 + -0x1415) != '\0')) {
      bVar5 = false;
    }
    else {
      bVar5 = true;
    }
    if (bVar5) {
      *(undefined1 *)(in_D0 + 0x3b4) = 2;
      if ((*(int *)(in_D0 + 0x334) < 1000000) && (*(char *)(unaff_A5 + -0x1416) == '\0')) {
        bVar5 = true;
      }
      else {
        bVar5 = false;
      }
      if (bVar5) {
        *(undefined1 *)(in_D0 + 0x3b6) = 0xff;
        (*(code *)(unaff_A5 + 0x102))();
      }
    }
  }
  else if (sVar4 == 0) {
    if ((*(int *)(in_D0 + 0x334) < 1) || (*(char *)(unaff_A5 + -0x1416) != '\0')) {
      bVar5 = false;
    }
    else {
      bVar5 = true;
    }
    if (bVar5) {
      *(undefined1 *)(in_D0 + 0x3b4) = 0;
      *(undefined1 *)(in_D0 + 0x3b6) = 1;
      (*(code *)(unaff_A5 + 0x102))();
    }
  }
  else if (sVar4 == 1) {
    *(undefined1 *)(in_D0 + 0x3b4) = 1;
    *(undefined1 *)(in_D0 + 0x3b6) = 1;
    (*(code *)(unaff_A5 + 0x102))();
  }
  (*(code *)(unaff_A5 + 0xda))();
  return;
}


/* CODE segment address 00010702 */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE13_0702(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 00010960 */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE13_0960(void)

{
  int unaff_A5;
  
  if (*(char *)(unaff_A5 + -0x1413) == '\0') {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if (*(char *)(unaff_A5 + -0x1414) == '\0') {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 00010ace */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE13_0ace(void)

{
  char *in_D0;
  short *in_D1;
  
  *in_D0 = '\x04' - (char)((int)(short)(*in_D1 + -0x15) / 9);
  if (*in_D0 != in_D0[1]) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  return;
}


