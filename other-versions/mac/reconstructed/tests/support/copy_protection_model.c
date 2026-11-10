#include "copy_protection_model.h"

static int fail_after_step(const CopyProtectionIO *io)
{
  io->drive_command(1);
  io->drive_command(4);
  io->delay_via_ticks(9360);
  return 25;
}

int copy_protection_model(const CopyProtectionIO *io)
{
  int count;
  int address;

  io->debugger_guard();
  if (io->rom_version() & 0x80)
    return 0;

  if (!io->seek_track_78())
    return 25;

  address = 0;
  while (address < 20 && io->read_address_sector() != 0)
    address++;

  io->drive_command(0);
  io->drive_command(4);
  io->delay_via_ticks(9360);
  io->delay_via_ticks(23400);
  io->drive_command(1);

  count = io->measure_bytes_to_aa();
  if (count < 400 || count >= 800)
    return fail_after_step(io);
  io->write_footprint(0,0xfe);

  count = io->measure_bytes_to_aa();
  if (count < 4900 || count >= 5300)
    return fail_after_step(io);
  io->write_footprint(1,0xfd);

  count = io->measure_bytes_to_aa();
  if (count < 4900 || count >= 5300)
    return fail_after_step(io);
  io->write_footprint(2,0xfc);

  io->drive_command(1);
  io->drive_command(4);
  io->delay_via_ticks(9360);
  return 0;
}
