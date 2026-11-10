#include <assert.h>
#include <stdio.h>

#include "gato.h"

static const byte *sounds[8];
static bool asynchronous_values[8];
static int sound_count;
static long delays[16];
static int delay_count;

char to_upper_ascii(char character)
{
  if (character >= 'a' && character <= 'z')
    character = (char)(character - ('a' - 'A'));
  return character;
}

bool is_ascii_alphanumeric(char character)
{
  return (bool)((character >= '0' && character <= '9') ||
                (character >= 'A' && character <= 'Z'));
}

unsigned int extract_bit_field(byte value,int end_bit,int width)
{
  unsigned long mask;

  mask = ~(-1UL << width);
  return ((unsigned long)value >> (end_bit + 1 - width)) & mask;
}

void play_sound(byte *sound_record,bool asynchronous)
{
  sounds[sound_count] = sound_record;
  asynchronous_values[sound_count] = asynchronous;
  sound_count++;
}

void delay_ticks(long delay) { delays[delay_count++] = delay; }

static void reset_records(void)
{
  sound_count = 0;
  delay_count = 0;
}

int main(void)
{
  reset_records();
  game_status.level = 7;
  morse_char('a');
  assert(sound_count == 2);
  assert(sounds[0] == snd_morse_dot && sounds[1] == snd_morse_dash);
  assert(asynchronous_values[0] == false && asynchronous_values[1] == false);
  assert(delay_count == 3);
  assert(delays[0] == 50 && delays[1] == 50 && delays[2] == 90);

  reset_records();
  game_status.level = 8;
  morse_char('0');
  assert(sound_count == 5);
  assert(sounds[0] == snd_morse_dash && sounds[4] == snd_morse_dash);
  assert(delay_count == 7 && delays[5] == 90 && delays[6] == 70);

  reset_records();
  morse_char(' ');
  assert(sound_count == 0 && delay_count == 0);

  assert(snd_morse_dash[9] == 7 && snd_morse_dot[9] == 4);
  assert(morse_table[0] == 0xbf && morse_table['A' - '0'] == 0x48);

  puts("Mac Morse tests passed");
  return 0;
}
