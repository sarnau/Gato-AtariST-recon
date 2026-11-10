/* Low-level two-drive eject sequence recovered from Macintosh CODE6. */

#include "gato.h"

static void eject_drive(short drive)
{
  CntrlParam parameters = { 0 };

  parameters.io_vref_num = drive;
  parameters.io_cref_num = -5;
  parameters.cs_code = 7;
  PBEject(&parameters);
}

void eject_game_disks(void)
{
  eject_drive(1);
  eject_drive(2);
  reset();
}
