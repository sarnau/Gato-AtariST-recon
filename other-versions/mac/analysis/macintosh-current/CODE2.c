/*
 * Fresh Ghidra MCP export for CODE2.bin.
 * Evidence only: this is not yet reconstructed source code.
 * Language assertion: 68000:BE:32:Macintosh.
 */

/* ---- CODE2.bin:00010000 copy_protection_entry ---- */

// WARNING: Unknown calling convention

short copy_protection_entry(void)

{
  short sVar1;
  
  PTR_00010028 = Key1Trans;
  Key1Trans = (undefined *)0x10026;
  sVar1 = verify_original_disk();
  if (sVar1 == 34) {
    sVar1 = 0;
  }
  Key1Trans = PTR_00010028;
  return sVar1;
}



/* ---- CODE2.bin:0001002c verify_original_disk ---- */

// WARNING: Unknown calling convention

short verify_original_disk(void)

{
  undefined *puVar1;
  short sVar2;
  int extraout_A0;
  
  disable_debugger();
  if (cRam00400009 < '\0') {
LAB_00010140:
    sVar2 = 34;
  }
  else {
    __m68k_trap(0xa11e);
    DAT_000101b4 = extraout_A0;
    if (extraout_A0 != 0) {
      disable_debugger();
      DAT_0001018c = 0xfffb;
      DAT_00010194 = DAT_000101b4;
      DAT_00010198 = 0x200;
      DAT_000101a2 = 0x62c00;
      DAT_000101a0 = 1;
      puVar1 = SonyVars;
      DAT_0001018a = *(undefined2 *)(puVar1 + 0x12);
      __m68k_trap(0xa002);
      __m68k_trap(0xa01f);
      disable_debugger();
      seek_protection_track();
      drive_command(0);
      drive_command(4);
      delay_via_ticks(0x2490);
      delay_via_ticks(0x5b68);
      drive_command(1);
      sVar2 = measure_bytes_to_sync();
      if ((-1 < (short)(sVar2 + -400)) && ((short)(sVar2 + -800) < 0)) {
        DAT_0007fd00 = 0xfe;
        sVar2 = measure_bytes_to_sync();
        if ((-1 < (short)(sVar2 + -0x1324)) && ((short)(sVar2 + -0x14b4) < 0)) {
          DAT_0007fd02 = 0xfd;
          sVar2 = measure_bytes_to_sync();
          if ((-1 < (short)(sVar2 + -0x1324)) && ((short)(sVar2 + -0x14b4) < 0)) {
            DAT_0007fd04 = 0xfc;
            finish_disk_access();
            goto LAB_00010140;
          }
        }
      }
      finish_disk_access();
    }
    sVar2 = 0xf;
  }
  return sVar2;
}



/* ---- CODE2.bin:0001014c finish_disk_access ---- */

// WARNING: Unknown calling convention

void finish_disk_access(void)

{
  drive_command(1);
  drive_command(4);
  delay_via_ticks(0x2490);
  return;
}



/* ---- CODE2.bin:000101b8 push_address_disk_entry ---- */

// WARNING: Unknown calling convention
// Return-stack trampoline: pushes the low-memory .Sony driver entry, then RTS enters it; the driver
// returns to the original caller.

void push_address_disk_entry(void)

{
  undefined *puVar1;
  
  puVar1 = JAdrDisk;
  return;
}



/* ---- CODE2.bin:000101be drive_command ---- */

// WARNING: Unknown calling convention

void drive_command(short command)

{
  push_address_disk_entry();
  return;
}



/* ---- CODE2.bin:000101cc measure_bytes_to_sync ---- */

// WARNING: Unknown calling convention
// Counts IWM bytes in D2.w until the $AA sync byte or 12000 reads.

short measure_bytes_to_sync(void)

{
  short sVar1;
  short sVar2;
  
  sVar2 = 0;
  sVar1 = 11999;
  while( true ) {
    do {
    } while (-1 < DAT_00dff9ff);
    if (DAT_00dff9ff == -0x56) break;
    sVar2 = sVar2 + 1;
    sVar1 = sVar1 + -1;
    if (sVar1 == -1) {
      return sVar2;
    }
  }
  return sVar2;
}



/* ---- CODE2.bin:000101f6 delay_via_ticks ---- */

// WARNING: Unknown calling convention

void delay_via_ticks(ushort ticks)

{
  byte bVar1;
  undefined *puVar2;
  
  puVar2 = VIA;
  bVar1 = puVar2[0x1c00];
  puVar2[0x1c00] = 0x20;
  puVar2[0x1000] = (char)ticks;
  puVar2[0x1200] = (char)(ticks >> 8);
  do {
  } while ((puVar2[0x1a00] & 0x20) == 0);
  puVar2[0x1000] = 4;
  puVar2[0x1200] = 0;
  puVar2[0x1c00] = bVar1 | 0x80;
  return;
}



/* ---- CODE2.bin:0001023a seek_protection_track ---- */

// WARNING: Unknown calling convention

void seek_protection_track(void)

{
  short sVar1;
  short unaff_D2w;
  
  sRam00010262 = 0;
  do {
    drive_command(1);
    func_0x00010264();
    if (unaff_D2w == 0) {
      return;
    }
    unaff_D2w = sRam00010262 + 1;
    sVar1 = sRam00010262 + -0x13;
    sRam00010262 = unaff_D2w;
  } while (sVar1 < 0);
  return;
}



/* ---- CODE2.bin:00010282 disable_debugger ---- */

// WARNING: Unknown calling convention

void disable_debugger(void)

{
  ushort uVar1;
  
  uVar1 = BusErrVct._0_2_;
  if ((uVar1 & 0x40) == 0) {
    Line1111 = (undefined *)0x31000a;
    AutoInt4 = (undefined *)0x31000a;
    AutoInt5 = (undefined *)0x31000a;
    AutoInt6 = (undefined *)0x31000a;
    AutoInt7 = (undefined *)0x31000a;
    AddrErrVct = (undefined *)0x31000a;
    IllInstVct = (undefined *)0x31000a;
    ZeroDivVct = (undefined *)0x31000a;
    ChkVct = (undefined *)0x31000a;
    TrapVVct = (undefined *)0x31000a;
    TraceVct = (undefined *)0x31000a;
  }
  return;
}



/* ---- CODE2.bin:000102ca run_copy_protection_check ---- */

// WARNING: Unknown calling convention

long run_copy_protection_check(void)

{
  short sStack_e;
  
  sStack_e = copy_protection_entry();
  if (sStack_e != 0) {
    sStack_e = sStack_e + 10;
  }
  return (int)sStack_e;
}


