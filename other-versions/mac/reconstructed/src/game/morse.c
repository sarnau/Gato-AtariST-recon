/* Morse encoding and sound timing recovered from Macintosh CODE9:048E. */

#include "gato.h"

void morse_char(char character)
{
  byte code;
  long symbol_count;
  char symbol;

  character = to_upper_ascii(character);
  if (!is_ascii_alphanumeric(character))
    return;

  code = morse_table[(byte)(character - '0')];
  symbol_count = extract_bit_field(code,7,3);
  for (symbol = 0; symbol < symbol_count; symbol++) {
    if (extract_bit_field(code,4 - symbol,1) != 0)
      play_sound(snd_morse_dash,false);
    else
      play_sound(snd_morse_dot,false);
    delay_ticks(50);
  }
  delay_ticks(90);
  if (game_status.level > 7)
    delay_ticks(70);
}
