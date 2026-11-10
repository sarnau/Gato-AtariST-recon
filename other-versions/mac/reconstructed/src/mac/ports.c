/* Window/port constructor recovered from Macintosh CODE1:1A84. */

#include "gato.h"

WindowPtr create_and_set_port(Rect *bounds,short id,short kind)
{
  static char title[] = "Untitled";
  WindowPtr window;

  CtoPStr(title);
  window = NewWindow(0,bounds,title,true,kind,(WindowPtr)-1L,false,id);
  PtoCStr(title);
  SetPort(window);
  TextMode(9);
  PenMode(10);
  TextSize(9);
  return window;
}
