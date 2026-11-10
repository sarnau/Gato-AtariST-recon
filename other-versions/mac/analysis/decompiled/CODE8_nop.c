/* CODE segment address 00010000 */

void mac_CODE8_0000(void)

{
  bool bVar1;
  int in_D0;
  int extraout_D1;
  int extraout_D1_00;
  int iVar2;
  undefined1 *puVar3;
  undefined1 *puVar4;
  int unaff_A5;
  undefined1 local_15a [60];
  undefined1 local_11e [60];
  undefined1 local_e2 [60];
  undefined1 auStack_a6 [120];
  int local_2e;
  int local_2a;
  int local_26;
  int local_22;
  int local_1e;
  int local_1a;
  undefined4 local_14;
  int local_10;
  
  local_22 = 0;
  local_1a = 0;
  local_2e = 0;
  local_1e = 4000;
  local_14 = 0xffffffff;
  if (*(char *)(unaff_A5 + -0x141e) == '\0') {
    if (*(int *)(in_D0 + 0x3a4) < 5000) {
      local_10 = in_D0;
      for (local_26 = 0; local_26 <= (short)*(char *)(local_10 + 0x5c2); local_26 = local_26 + 1) {
        (*(code *)(unaff_A5 + 0xe2))();
        (*(code *)(unaff_A5 + 0xe2))();
        local_2a = (*(code *)(unaff_A5 + 0x112))();
        if ((local_2a < 0xdac) &&
           (iVar2 = local_10, (*(code *)(unaff_A5 + 0xe2))(),
           '\0' < *(char *)(extraout_D1 + iVar2 + 0x5e7))) {
          bVar1 = true;
        }
        else {
          bVar1 = false;
        }
        if ((bVar1) && (local_1a = local_1a + 1, local_2a < local_1e)) {
          local_1e = local_2a;
          local_22 = local_26;
        }
      }
      if (local_1a < 1) {
        (*(code *)(unaff_A5 + 0x18a))();
        local_15a[0] = 0;
        local_11e[0] = 0;
        local_e2[0] = 0;
      }
      else {
        if (local_1a < 2) {
          (*(code *)(unaff_A5 + 0x18a))();
        }
        else {
          (*(code *)(unaff_A5 + 0x18a))();
        }
        (*(code *)(unaff_A5 + 0x7a))();
        (*(code *)(unaff_A5 + 0x62))();
        (*(code *)(unaff_A5 + 0x18a))();
        (*(code *)(unaff_A5 + 0xe2))();
        (*(code *)(unaff_A5 + 0x1d2))();
        (*(code *)(unaff_A5 + 0x7a))();
        (*(code *)(unaff_A5 + 0x18a))();
        (*(code *)(unaff_A5 + 0x62))();
        (*(code *)(unaff_A5 + 0x62))();
        (*(code *)(unaff_A5 + 0x18a))();
        if (*(int *)(unaff_A5 + -0x1442) < 1) {
          local_2e = (int)(short)(char)(*(char *)(unaff_A5 + -0x1424) +
                                       *(char *)(unaff_A5 + -0x13e9));
        }
        else if (local_22 != 0) {
          iVar2 = local_10;
          (*(code *)(unaff_A5 + 0xe2))();
          local_2e = (int)(short)(char)(*(char *)(unaff_A5 + -0x1424) +
                                       *(char *)((uint)*(byte *)(extraout_D1_00 + iVar2 + 0x6b0) +
                                                unaff_A5 + -0x13e8));
        }
        if ((local_22 == 0) &&
           (local_2e = (int)(short)(char)(*(char *)(unaff_A5 + -0x13e9) +
                                         *(char *)(unaff_A5 + -0x1424)),
           *(char *)(local_10 + 0x5c8) == '\0')) {
          local_2e = local_2e << 1;
        }
        (*(code *)(unaff_A5 + 0x7a))();
        (*(code *)(unaff_A5 + 0x18a))();
        (*(code *)(unaff_A5 + 0x62))();
        (*(code *)(unaff_A5 + 0x62))();
        (*(code *)(unaff_A5 + 0x18a))();
        (*(code *)(unaff_A5 + 0x7a))();
        (*(code *)(unaff_A5 + 0x62))();
        (*(code *)(unaff_A5 + 0x18a))();
        (*(code *)(unaff_A5 + 0x62))();
      }
    }
    else {
      (*(code *)(unaff_A5 + 0x18a))();
      local_15a[0] = 0;
      local_11e[0] = 0;
      local_e2[0] = 0;
    }
  }
  else {
    (*(code *)(unaff_A5 + 0x18a))(0xffffffff,0,0x7d4,0);
    local_15a[0] = 0;
    local_11e[0] = 0;
    local_e2[0] = 0;
  }
  puVar3 = auStack_a6;
  (*(code *)(unaff_A5 + 0xa2))();
  puVar4 = local_e2;
  (*(code *)(unaff_A5 + 0xa2))(puVar3);
  puVar3 = local_11e;
  (*(code *)(unaff_A5 + 0xa2))(puVar4);
  puVar4 = local_15a;
  (*(code *)(unaff_A5 + 0xa2))(puVar3);
  (*(code *)(unaff_A5 + 0x32))(puVar4);
  (*(code *)(unaff_A5 + 0x32))();
  (*(code *)(unaff_A5 + 0x32))();
  (*(code *)(unaff_A5 + 0x32))();
  return;
}


/* CODE segment address 000103f0 */

/* WARNING: Removing unreachable block (ram,0x00010802) */
/* WARNING: Removing unreachable block (ram,0x0001080a) */

void mac_CODE8_03f0(void)

{
  bool bVar1;
  int in_D0;
  char *pcVar2;
  char *pcVar3;
  int unaff_A5;
  char local_17e;
  char local_142 [60];
  char local_106 [60];
  char local_ca [60];
  char local_8e [122];
  undefined4 local_14;
  int local_10;
  
  local_14 = 0xffffffff;
  local_142[0] = '\0';
  local_106[0] = '\0';
  local_ca[0] = '\0';
  local_8e[0] = '\0';
  local_10 = in_D0;
  if (*(char *)(in_D0 + 0x4a9) == '\0') {
    if (*(int *)(in_D0 + 0x426) < 1) {
      (*(code *)(unaff_A5 + 0x18a))();
    }
    else if (*(int *)(in_D0 + 0x42e) < *(int *)(in_D0 + 0x426)) {
      if (*(char *)(unaff_A5 + -0x1416) != '\0') {
        (*(code *)(unaff_A5 + 0x18a))(0xffffffff,0,0x7d2,0,0);
      }
    }
    else {
      (*(code *)(unaff_A5 + 0x18a))();
    }
  }
  else {
    (*(code *)(unaff_A5 + 0x18a))();
  }
  if (*(int *)(local_10 + 0x446) < 1) {
    (*(code *)(unaff_A5 + 0x18a))();
  }
  else if (*(char *)(unaff_A5 + -0x1417) == '\0') {
    if (*(int *)(local_10 + 0x446) <= *(int *)(local_10 + 0x44e)) {
      (*(code *)(unaff_A5 + 0x18a))();
    }
  }
  else {
    (*(code *)(unaff_A5 + 0x18a))();
  }
  if (*(int *)(local_10 + 0x466) < 0x2711) {
    (*(code *)(unaff_A5 + 0x18a))();
  }
  (*(code *)(unaff_A5 + 0x62))();
  (*(code *)(unaff_A5 + 0x62))();
  local_106[0] = '\0';
  local_ca[0] = '\0';
  if (*(char *)(unaff_A5 + -0x1413) != '\0') {
    (*(code *)(unaff_A5 + 0x18a))();
  }
  if (*(char *)(unaff_A5 + -0x1414) != '\0') {
    (*(code *)(unaff_A5 + 0x18a))();
  }
  (*(code *)(unaff_A5 + 0x62))();
  local_106[0] = '\0';
  if ((*(int *)(unaff_A5 + -0x1442) < 0x2329) || (29999 < *(int *)(local_10 + 0x3a4))) {
    bVar1 = false;
  }
  else {
    bVar1 = true;
  }
  if ((bVar1) && (*(int *)(unaff_A5 + -0x13fe) == 0)) {
    bVar1 = true;
  }
  else {
    bVar1 = false;
  }
  if (bVar1) {
    (*(code *)(unaff_A5 + 0x18a))();
  }
  else {
    if ((*(int *)(unaff_A5 + -0x1442) < 1) || (29999 < *(int *)(local_10 + 0x3a4))) {
      bVar1 = false;
    }
    else {
      bVar1 = true;
    }
    if ((bVar1) && (*(int *)(unaff_A5 + -0x13fe) == 0)) {
      bVar1 = true;
    }
    else {
      bVar1 = false;
    }
    if (bVar1) {
      (*(code *)(unaff_A5 + 0x18a))();
    }
    else if (29999 < *(int *)(local_10 + 0x3a4)) {
      (*(code *)(unaff_A5 + 0x18a))();
    }
  }
  if ((*(int *)(unaff_A5 + -0x146e) < 1) || (0x13 < *(int *)(unaff_A5 + -0x146e))) {
    bVar1 = false;
  }
  else {
    bVar1 = true;
  }
  if (bVar1) {
    (*(code *)(unaff_A5 + 0x18a))();
  }
  else {
    if ((*(int *)(unaff_A5 + -0x146e) < 0x14) || (0x1d < *(int *)(unaff_A5 + -0x146e))) {
      bVar1 = false;
    }
    else {
      bVar1 = true;
    }
    if (bVar1) {
      (*(code *)(unaff_A5 + 0x18a))();
    }
    else {
      if ((*(int *)(unaff_A5 + -0x146e) < 0x1e) || (0x27 < *(int *)(unaff_A5 + -0x146e))) {
        bVar1 = false;
      }
      else {
        bVar1 = true;
      }
      if (bVar1) {
        (*(code *)(unaff_A5 + 0x18a))();
      }
      else if (0x27 < *(int *)(unaff_A5 + -0x146e)) {
        (*(code *)(unaff_A5 + 0x18a))();
      }
    }
  }
  if (((local_8e[0] == '\0' && local_ca[0] == '\0') && local_106[0] == '\0') && local_142[0] == '\0'
     ) {
    (*(code *)(unaff_A5 + 0x18a))();
  }
  while (local_8e[0] == '\0') {
    (*(code *)(unaff_A5 + 0x18a))();
    (*(code *)(unaff_A5 + 0x18a))();
    (*(code *)(unaff_A5 + 0x18a))();
    local_142[0] = '\0';
  }
  (*(code *)(unaff_A5 + 0x18a))();
  (*(code *)(unaff_A5 + 0x62))();
  (*(code *)(unaff_A5 + 0x62))();
  if (local_17e != '\0') {
    while (local_ca[0] == '\0') {
      (*(code *)(unaff_A5 + 0x18a))();
      (*(code *)(unaff_A5 + 0x18a))();
      local_142[0] = '\0';
    }
  }
  (*(code *)(unaff_A5 + 0x62))();
  (*(code *)(unaff_A5 + 0x62))();
  pcVar2 = local_8e;
  (*(code *)(unaff_A5 + 0xa2))();
  pcVar3 = local_ca;
  (*(code *)(unaff_A5 + 0xa2))(pcVar2);
  pcVar2 = local_106;
  (*(code *)(unaff_A5 + 0xa2))(pcVar3);
  pcVar3 = local_142;
  (*(code *)(unaff_A5 + 0xa2))(pcVar2);
  (*(code *)(unaff_A5 + 0x32))(pcVar3);
  (*(code *)(unaff_A5 + 0x32))();
  (*(code *)(unaff_A5 + 0x32))();
  (*(code *)(unaff_A5 + 0x32))();
  return;
}


/* CODE segment address 000109fc */

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Removing unreachable block (ram,0x00010a28) */
/* WARNING: Removing unreachable block (ram,0x00010aad) */
/* WARNING: Removing unreachable block (ram,0x00010a34) */
/* WARNING: Removing unreachable block (ram,0x00010a3c) */
/* WARNING: Removing unreachable block (ram,0x00010aa0) */
/* WARNING: Removing unreachable block (ram,0x00010aa8) */
/* WARNING: Removing unreachable block (ram,0x00010b0d) */

void mac_CODE8_09fc(void)

{
  bool in_CF;
  
  if (!in_CF) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


