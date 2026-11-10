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
  
  saved_key1_trans = Key1Trans;
  Key1Trans = (void *)0x10026;
  sVar1 = verify_original_disk();
  if (sVar1 == 34) {
    sVar1 = 0;
  }
  Key1Trans = saved_key1_trans;
  return sVar1;
}



/* ---- CODE2.bin:0001002c verify_original_disk ---- */

// WARNING: Unknown calling convention

short verify_original_disk(void)

{
  SonyVarsRec *pSVar1;
  short sVar2;
  byte *extraout_A0;
  
  disable_debugger();
  if ((char)ROMVersionByte < '\0') {
LAB_00010140:
    sVar2 = 34;
  }
  else {
    __m68k_trap(0xa11e);
    sector_buffer = extraout_A0;
    if (extraout_A0 != (byte *)0x0) {
      disable_debugger();
      read_parameter_block.driver_ref_num = -5;
      read_parameter_block.buffer = sector_buffer;
      read_parameter_block.request_count = 0x200;
      read_parameter_block.position_offset = 0x62c00;
      read_parameter_block.position_mode = 1;
      pSVar1 = SonyVars;
      read_parameter_block.drive_number = pSVar1->current_drive;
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
        SoundLow = 0xfe;
        sVar2 = measure_bytes_to_sync();
        if ((-1 < (short)(sVar2 + -0x1324)) && ((short)(sVar2 + -0x14b4) < 0)) {
          protection_marker_2 = 0xfd;
          sVar2 = measure_bytes_to_sync();
          if ((-1 < (short)(sVar2 + -0x1324)) && ((short)(sVar2 + -0x14b4) < 0)) {
            protection_marker_3 = 0xfc;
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
// Return-stack trampoline through JAdrDisk. Input D0.w selects the disk register. The primary
// modeled output is A0=IWM base; additional outputs are A1=SonyVars, A2=VIA base, and D1=the
// per-drive SonyVars offset.

void * push_address_disk_entry(short disk_register)

{
  JAdrDiskProc *pJVar1;
  void *in_A0;
  
  pJVar1 = JAdrDisk;
  return in_A0;
}



/* ---- CODE2.bin:000101be drive_command ---- */

// WARNING: Unknown calling convention
// Issues a Sony disk command through JAdrDisk and pulses LSTRB. Input D0.w is the command. A0/A1/A2
// and D1 retain the JAdrDisk hardware and drive-state outputs used by the following JRdAddr call.

void * drive_command(short command)

{
  void *pvVar1;
  
  pvVar1 = push_address_disk_entry(command);
  return pvVar1;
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
    } while (-1 < (char)IWM_q6L);
    if (IWM_q6L == 0xaa) break;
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
  void *pvVar2;
  
  pvVar2 = VIA;
  bVar1 = *(byte *)((int)pvVar2 + 0x1c00);
  *(undefined1 *)((int)pvVar2 + 0x1c00) = 0x20;
  *(char *)((int)pvVar2 + 0x1000) = (char)ticks;
  *(char *)((int)pvVar2 + 0x1200) = (char)(ticks >> 8);
  do {
  } while ((*(byte *)((int)pvVar2 + 0x1a00) & 0x20) == 0);
  *(undefined1 *)((int)pvVar2 + 0x1000) = 4;
  *(undefined1 *)((int)pvVar2 + 0x1200) = 0;
  *(byte *)((int)pvVar2 + 0x1c00) = bVar1 | 0x80;
  return;
}



/* ---- CODE2.bin:0001023a seek_protection_track ---- */

// WARNING: Unknown calling convention

void seek_protection_track(void)

{
  short sVar1;
  ushort uVar2;
  
  seek_attempts = 0;
  do {
    drive_command(1);
    uVar2 = read_address_header();
    if (uVar2 == 0) {
      return;
    }
    uVar2 = seek_attempts + 1;
    sVar1 = seek_attempts - 19;
    seek_attempts = uVar2;
  } while (sVar1 < 0);
  return;
}



/* ---- CODE2.bin:00010264 read_address_header ---- */

// WARNING: Unknown calling convention
// Tail trampoline through JRdAddr. It sets A2 to the D5 AA 96 DE AA FF match bytes, A5 to a
// negative wait-request sentinel, and A6 to SCCRd+aData. The primary modeled result is D2.w=sector
// because the caller tests it; JRdAddr also returns D0.w=error, D1.w=track/head, and D3.w=format.

ushort read_address_header(void)

{
  void *pvVar1;
  JRdAddrProc *pJVar2;
  ushort unaff_D2w;
  
  pvVar1 = SCCRd;
  pJVar2 = JRdAddr;
  return unaff_D2w;
}



/* ---- CODE2.bin:00010282 disable_debugger ---- */

// WARNING: Unknown calling convention
// If the bus-error vector does not point into ROM, replace debugger-relevant exception/autovectors
// with $0031000A. This is a deliberately unsafe poison address, not a ROM routine: it is unmapped
// on 128K/512K Macs and uncontrolled RAM on expanded machines.

void disable_debugger(void)

{
  ushort uVar1;
  
  uVar1 = BusErrVct._0_2_;
  if ((uVar1 & 0x40) == 0) {
    Line1111 = (void *)0x31000a;
    AutoInt4 = (void *)0x31000a;
    AutoInt5 = (void *)0x31000a;
    AutoInt6 = (void *)0x31000a;
    AutoInt7 = (void *)0x31000a;
    AddrErrVct = (void *)0x31000a;
    IllInstVct = (void *)0x31000a;
    ZeroDivVct = (void *)0x31000a;
    ChkVct = (void *)0x31000a;
    TrapVVct = (void *)0x31000a;
    TraceVct = (void *)0x31000a;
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


