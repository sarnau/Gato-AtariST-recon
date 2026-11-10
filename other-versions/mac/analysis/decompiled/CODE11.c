/* CODE segment address 00010000 */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE11_0000(void)

{
  int unaff_A5;
  
  (*(code *)(unaff_A5 + 0x192))();
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 000102b4 */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE11_02b4(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* CODE segment address 00010378 */

/* WARNING: Control flow encountered bad instruction data */

void mac_CODE11_0378(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


