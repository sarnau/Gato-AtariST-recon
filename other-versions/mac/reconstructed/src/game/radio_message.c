/* Radio text/Morse loop recovered from Macintosh CODE9:01A2. */

#include "gato.h"

bool radio_message(char *text,bool wrap,bool send_morse)
{
  Point pen;

  while (*text != 0) {
    if (Button()) {
      FlushEvents((short)-1,0);
      return true;
    }
    GetPen(&pen);
    if (pen.h > 390 && wrap)
      MoveTo(3,(short)(pen.v + 14));
    if (wrap)
      DrawChar((unsigned char)*text);
    if (send_morse)
      morse_char(*text);
    ++text;
  }
  return false;
}
