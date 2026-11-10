#include <assert.h>

#include "gato.h"

static short converted_to_pascal;
static short converted_to_c;
static short disposed;
static char dialog_storage;

char *CtoPStr(char *text) { ++converted_to_pascal; return text; }
char *PtoCStr(char *text) { ++converted_to_c; return text; }
DialogPtr GetNewDialog(short id,void *storage,WindowPtr behind)
{
  assert(id == 7000 && storage == 0 && behind == (WindowPtr)-1L);
  return (DialogPtr)&dialog_storage;
}
void ParamText(char *a,char *b,char *c,char *d)
{
  assert(a != 0 && b == 0 && c == 0 && d == 0);
}
void ModalDialog(void *filter,short *item)
{
  assert(filter == 0);
  *item = 1;
}
void DisposDialog(DialogPtr dialog)
{
  assert(dialog == (DialogPtr)&dialog_storage);
  ++disposed;
}

int main(void)
{
  char text[] = "Alert";
  alert(text);
  assert(converted_to_pascal == 1 && converted_to_c == 1);
  assert(disposed == 1);
  return 0;
}
