/* Small, platform-independent routines recovered from hand-written 68000. */

#include "core.h"


/* Mac CODE1:41AA. */
int isqrt(int value)
{
  int high;
  int low;
  int middle;

  low = 0;
  high = value;
  if (high > 32767) {
    high = 32767;
  }
  for (;;) {
    middle = (low + high) >> 1;
    if (value < middle * middle) {
      high = middle - 1;
    }
    else if (value >= (middle + 1) * (middle + 1)) {
      low = middle + 1;
    }
    else {
      return middle;
    }
  }
}


/* Mac CODE1:5F48. */
void _SWAP(mac_long *left,mac_long *right)
{
  mac_long temporary;

  temporary = *left;
  *left = *right;
  *right = temporary;
}
