/* Consulair/Toolbox helpers recovered from CODE1. */

#include "gato.h"


/* CODE1:5DA6. */
int strlen(const char *text)
{
  const char *end;

  end = text;
  while (*end != 0) {
    end++;
  }
  return end - text;
}


/* CODE1:5DDA.  These Consulair library routines return no value. */
void strcpy(char *destination,const char *source)
{
  do {
    *destination++ = *source;
  } while (*source++ != 0);
}


/* CODE1:5E0E. */
void strcat(char *destination,const char *source)
{
  while (*destination != 0) {
    destination++;
  }
  strcpy(destination,source);
}


/* CODE1:01EE, used around Toolbox routines that require Str255 values. */
char *CtoPStr(char *text)
{
  char *end;
  int index;
  int length;

  end = text;
  while (*end != 0) {
    end++;
  }
  length = end - text;
  for (index = length; index >= 0; index--) {
    text[index + 1] = text[index];
  }
  text[0] = length;
  return text;
}


/* CODE1:020A. */
char *PtoCStr(char *text)
{
  int length;
  int index;

  length = (unsigned char)text[0];
  for (index = 0; index < length; index++) {
    text[index] = text[index + 1];
  }
  text[length] = 0;
  return text;
}


/* CODE1:51B0 copies the four 16-bit QuickDraw rectangle coordinates. */
void copy_rect(const Rect *source,Rect *destination)
{
  destination->top = source->top;
  destination->left = source->left;
  destination->bottom = source->bottom;
  destination->right = source->right;
}


/* CODE1:5164: the caller's animation delay divided by 16, in 60 Hz ticks. */
void delay_ticks(long delay)
{
  long start;
  long ticks;

  start = TickCount();
  ticks = delay >> 4;
  while (TickCount() - start < ticks) {
  }
}
