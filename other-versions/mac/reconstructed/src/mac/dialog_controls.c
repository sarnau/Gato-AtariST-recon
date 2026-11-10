/* Small Dialog Manager control helper recovered from Macintosh CODE7. */

#include "gato.h"

void set_dialog_control_value(void *dialog,short item,short value)
{
  short kind;
  Handle control;
  Rect box;

  GetDItem((DialogPtr)dialog,item,&kind,&control,&box);
  SetCtlValue(control,value);
}
