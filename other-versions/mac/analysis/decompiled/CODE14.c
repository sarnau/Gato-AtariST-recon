/* CODE segment address 00010000 */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE14_0000(void)

{
  int unaff_A5;
  
  if (*(char *)(unaff_A5 + -0x1490) == -1) {
    *(undefined1 *)(unaff_A5 + -0x1490) = 0;
    *(undefined1 *)(unaff_A5 + -0x148f) = 0xff;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if (*(char *)(unaff_A5 + -0x148f) == '\0') {
    *(undefined1 *)(unaff_A5 + -0x1490) = 0;
    *(undefined1 *)(unaff_A5 + -0x148f) = 0xff;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  (*(code *)(unaff_A5 + 0xca))();
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 000103e6 */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE14_03e6(void)

{
  int in_D0;
  int iVar1;
  int in_D1;
  int unaff_D2;
  char unaff_D3b;
  int unaff_A5;
  bool bVar2;
  
  if (unaff_D3b == -1) {
    *(undefined1 *)(in_D0 + 0x1f) = 99;
    (*(code *)(unaff_A5 + 0x122))();
    *(undefined1 *)(in_D0 + 0x1f) = 0;
    if (*(char *)(in_D0 + 0xe8) != '\x05') {
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
  }
  if (*(char *)(unaff_A5 + -0x1490) == '\0') {
    if ((*(char *)(unaff_D2 + 0x40e) == '\0') || (0x13ec < *(int *)(unaff_D2 + 0x3a4))) {
      bVar2 = false;
    }
    else {
      bVar2 = true;
    }
    if ((bVar2) && (*(char *)(unaff_A5 + -0x1420) == '\0')) {
      bVar2 = true;
    }
    else {
      bVar2 = false;
    }
    if ((bVar2) || (*(char *)(unaff_A5 + -0x148f) == '\0')) {
      bVar2 = true;
    }
    else {
      bVar2 = false;
    }
    if ((bVar2) && (iVar1 = (*(code *)(unaff_A5 + 0x112))(), iVar1 < 0xc4e)) {
      (*(code *)(unaff_A5 + 0x16a))();
      (*(code *)(unaff_A5 + 0x1d2))();
      iVar1 = (*(code *)(unaff_A5 + 0x1c2))();
      if ((iVar1 < 0x10f) || (0x167 < iVar1)) {
        bVar2 = false;
      }
      else {
        bVar2 = true;
      }
      bVar2 = !bVar2;
      if (bVar2) {
        if ((iVar1 < 0) || (0x59 < iVar1)) {
          bVar2 = false;
        }
        else {
          bVar2 = true;
        }
        bVar2 = !bVar2;
      }
      if (!bVar2) {
        (*(code *)(unaff_A5 + 0x1c2))();
        (*(code *)(unaff_A5 + 0x1d2))();
        (*(code *)(unaff_A5 + 0x1c2))();
        (*(code *)(unaff_A5 + 0xe2))();
        (*(code *)(unaff_A5 + 0x1d2))();
                    /* WARNING: Bad instruction - Truncating control flow here */
        halt_baddata();
      }
    }
  }
  else {
    (*(code *)(unaff_A5 + 0xca))();
  }
  if (*(char *)(in_D0 + 0xe8) == '\x05' && unaff_D3b == -1) {
    (*(code *)(unaff_A5 + 0x17a))();
  }
  if ((*(char *)(in_D0 + 0xe8) == '\x05') || (unaff_D3b != -1)) {
    bVar2 = false;
  }
  else {
    bVar2 = true;
  }
  if (bVar2) {
    bVar2 = *(char *)(in_D1 + 0x102) == '\x01';
    if (bVar2) {
      bVar2 = *(char *)(unaff_A5 + -0x13fa) == '\0';
    }
    if (bVar2) {
      *(int *)(unaff_A5 + -0x1402) = *(int *)(unaff_A5 + -0x1402) + 1;
      if (((int)(short)*(char *)(in_D1 + 0x100) == *(int *)(unaff_A5 + -0x1402)) ||
         ((int)(short)*(char *)(in_D1 + 0x106) <= *(int *)(unaff_A5 + -0x1402))) {
        bVar2 = true;
      }
      else {
        bVar2 = false;
      }
      bVar2 = !bVar2;
      if (!bVar2) {
        if ((*(char *)(in_D1 + 0x105) < '\x0f') ||
           (iVar1 = (short)*(char *)(in_D1 + 0x105) * 0xe10,
           iVar1 - *(int *)(unaff_A5 + -0x1412) != 0 && *(int *)(unaff_A5 + -0x1412) <= iVar1)) {
          bVar2 = true;
        }
        else {
          bVar2 = false;
        }
        bVar2 = !bVar2;
      }
      if (!bVar2) {
        (*(code *)(unaff_A5 + 0x17a))();
        *(undefined1 *)(unaff_A5 + -0x13fa) = 0xff;
      }
    }
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 00010f4c */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE14_0f4c(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


