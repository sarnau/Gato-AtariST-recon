/* CODE segment address 00010000 */

/* WARNING: Control flow encountered bad instruction data */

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
  
  if (in_D1b == '7') {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if (in_D1b == '8') {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if (in_D1b == '9') {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if (in_D1b == '0') {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if (in_D1b == '1') {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if (in_D1b == '2') {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if (in_D1b == '3') {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if (in_D1b == '4') {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if (in_D1b == '5') {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if (in_D1b == '6') {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if (in_D1b == '-') {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if (in_D1b == '`') {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if (in_D1b == 'I') {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if (in_D1b == 'J') {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if (in_D1b == 'K') {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if (in_D1b == 'L') {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if (in_D1b == '<') {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if (in_D1b == 'i') {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if (in_D1b == 'j') {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if (in_D1b == 'k') {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if (in_D1b == 'l') {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if (in_D1b == ',') {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if ((in_D1b == 'q') || (in_D1b == 'Q')) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if ((in_D1b == 'w') || (in_D1b == 'W')) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if ((in_D1b == 'e') || (in_D1b == 'E')) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if ((in_D1b == 'r') || (in_D1b == 'R')) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if ((in_D1b == 't') || (in_D1b == 'T')) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if ((in_D1b == 'y') || (in_D1b == 'Y')) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if ((in_D1b == 'b') || (in_D1b == 'B')) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if ((in_D1b == 'o') || (in_D1b == 'O')) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if ((in_D1b == 'd') || (in_D1b == 'D')) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if ((in_D1b != 'P') && (in_D1b != 'p')) {
    if ((in_D1b != 'M') && (in_D1b != 'm')) {
      if ((in_D1b == 'C') || (in_D1b == 'c')) {
        if (*(int *)(in_D0 + 0x3a4) < 0x5dc) {
                    /* WARNING: Bad instruction - Truncating control flow here */
          halt_baddata();
        }
      }
      else if ((in_D1b == 'G') || (in_D1b == 'g')) {
        mac_CODE15_0778();
      }
      else if ((in_D1b == 'S') || (in_D1b == 's')) {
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
        if (bVar1) {
          if (*(char *)(in_D0 + 0x5e7) < '\x01') {
                    /* WARNING: Bad instruction - Truncating control flow here */
            halt_baddata();
          }
          mac_CODE15_0778();
        }
      }
      return;
    }
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 00010778 */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE15_0778(void)

{
  int unaff_A5;
  
  if (*(char *)(unaff_A5 + -0x1490) != '\0') {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


