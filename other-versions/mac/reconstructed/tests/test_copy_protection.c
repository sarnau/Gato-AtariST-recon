#include "support/copy_protection_model.h"

static int measurements[3];
static int measurement_index;
static unsigned char footprints[3];

static unsigned char rom_version(void) { return 0x75; }
static int seek_track_78(void) { return 1; }
static int read_address_sector(void) { return 0; }
static void drive_command(int command) { (void)command; }
static void delay_via_ticks(int ticks) { (void)ticks; }
static int measure_bytes_to_aa(void) { return measurements[measurement_index++]; }
static void write_footprint(int index,unsigned char value) { footprints[index] = value; }
static void debugger_guard(void) { }

int main(void)
{
  CopyProtectionIO io;

  io.rom_version = rom_version;
  io.seek_track_78 = seek_track_78;
  io.read_address_sector = read_address_sector;
  io.drive_command = drive_command;
  io.delay_via_ticks = delay_via_ticks;
  io.measure_bytes_to_aa = measure_bytes_to_aa;
  io.write_footprint = write_footprint;
  io.debugger_guard = debugger_guard;

  measurements[0] = 575;
  measurements[1] = 5214;
  measurements[2] = 5214;
  measurement_index = 0;
  if (copy_protection_model(&io) != 0 || footprints[0] != 0xfe ||
      footprints[1] != 0xfd || footprints[2] != 0xfc) {
    return 1;
  }

  measurements[0] = 399;
  measurement_index = 0;
  if (copy_protection_model(&io) != 25) {
    return 2;
  }
  return 0;
}
