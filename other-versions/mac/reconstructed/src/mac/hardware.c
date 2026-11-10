/* Small Macintosh hardware-status helper at CODE1:600A. */

#include "gato.h"


bool sound_hardware_unavailable(void)
{
  return *sound_hardware_status < 0;
}
