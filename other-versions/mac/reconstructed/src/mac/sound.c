/* Macintosh sound parameter-block writer recovered from CODE1:026A. */

#include "gato.h"

static IOParam sound_write_parameter_block = {
  0, 5, 0, 0, 0, 0, 0, -4, 2, 0, 0, 0, 0, 0, 0, 0, 0
};

void play_sound(byte *sound_record,bool asynchronous)
{
  if (!game_status.sound_on)
    return;

  while (sound_write_parameter_block.io_result != 0) {
  }

  sound_write_parameter_block.io_buffer = sound_record + 2;
  sound_write_parameter_block.io_req_count =
      (MacLong)sound_record[0] * 256 + sound_record[1];
  PBWrite(&sound_write_parameter_block,asynchronous);
}
