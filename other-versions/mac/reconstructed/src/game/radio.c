/* Character and Morse-table helpers recovered from Macintosh CODE9. */

#include "../gato.h"

/* CODE9:05A6. */
unsigned int extract_bit_field(byte value,int end_bit,int width)
{
  unsigned int mask;

  mask = ~(-1UL << width);
  return ((unsigned long)value >> (end_bit + 1 - width)) & mask;
}

/* CODE9:0EA8. */
char to_upper_ascii(char character)
{
  if (character >= 'a' && character <= 'z') {
    character = (char)(character - ('a' - 'A'));
  }
  return character;
}

/* CODE9:0EE2. */
bool is_ascii_alphanumeric(char character)
{
  return (bool)((character >= '0' && character <= '9') ||
                (character >= 'a' && character <= 'z') ||
                (character >= 'A' && character <= 'Z'));
}
