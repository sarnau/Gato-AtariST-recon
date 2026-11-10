/* Macintosh sound parameter-block writer recovered from CODE1:026A. */

#include "gato.h"

static IOParam sound_parameters = {
  0, 5, 0, 0, 0, 0, 0, -4, 2, 0, 0, 0, 0, 0, 0, 0, 0
};

void play_sound(void *sound_record,bool asynchronous)
{
  byte *bytes;

  if (!game_status.sound_on)
    return;

  while (sound_parameters.io_result != 0) {
  }

  bytes = sound_record;
  sound_parameters.io_buffer = bytes + 2;
  sound_parameters.io_req_count = (MacLong)bytes[0] * 256 + bytes[1];
  PBWrite(&sound_parameters,asynchronous);
}
