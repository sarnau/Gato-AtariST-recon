/* Modal alert recovered from Macintosh CODE1:5D58. */

#include "gato.h"

void alert(char *text)
{
  DialogPtr dialog;
  short item;

  dialog = GetNewDialog(DIALOG_ALERT,0,(WindowPtr)-1L);
  ParamText(CtoPStr(text),0,0,0);
  PtoCStr(text);
  ModalDialog(0,&item);
  DisposDialog(dialog);
}
