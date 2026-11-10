#include <assert.h>
#include <stdio.h>

#include "gato.h"

static int write_count;
static IOParam *written_parameters;
static Boolean written_async;

OSErr PBWrite(IOParam *parameters,Boolean asynchronous)
{
  write_count++;
  written_parameters = parameters;
  written_async = asynchronous;
  parameters->io_result = 0;
  return 0;
}

int main(void)
{
  byte record[6];

  record[0] = 0;
  record[1] = 4;
  record[2] = 1;
  record[3] = 2;
  record[4] = 3;
  record[5] = 4;

  game_status.sound_on = false;
  play_sound(record,true);
  assert(write_count == 0);

  game_status.sound_on = true;
  play_sound(record,true);
  assert(write_count == 1 && written_async == true);
  assert(written_parameters->q_type == 5);
  assert(written_parameters->io_vref_num == -4);
  assert(written_parameters->io_ref_num == 2);
  assert(written_parameters->io_buffer == record + 2);
  assert(written_parameters->io_req_count == 4);

  play_sound(snd_torpedo_launch,false);
  assert(write_count == 2 && written_async == false);
  assert(written_parameters->io_buffer == snd_torpedo_launch + 2);
  assert(written_parameters->io_req_count == 0x106);

  assert(sizeof(snd_damage) == 16);
  assert(sizeof(snd_radar_echo) == 16);
  assert(sizeof(snd_morse_dash) == 16);
  assert(sizeof(snd_morse_dot) == 16);
  assert(sizeof(snd_dive_warning) == 226);
  assert(sizeof(snd_torpedo_door) == 16);
  assert(sizeof(snd_torpedo_launch) == 264);
  assert(snd_torpedo_launch[262] == 0x74);
  assert(snd_torpedo_launch[263] == 0x80);

  puts("Mac sound-driver tests passed");
  return 0;
}
