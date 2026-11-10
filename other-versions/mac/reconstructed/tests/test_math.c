#include <assert.h>
#include <stdio.h>

#include "../src/gato.h"

long TickCount(void)
{
  return 0;
}

Fixed FixRatio(short numerator,short denominator)
{
  if (denominator == 0) {
    return 0;
  }
  return ((Fixed)numerator << 16) / denominator;
}

short AngleFromSlope(Fixed slope)
{
  (void)slope;
  return 0;
}

int main(void)
{
  char number[20];

  assert(isin(0) == 0);
  assert(isin(30) == 4999);
  assert(isin(90) == 10000);
  assert(isin(180) == 0);
  assert(isin(270) == -10000);
  assert(isin(-90) == -10000);
  assert(long_abs(-123456L) == 123456L);
  assert(distance(0,0,3,4) == 5);
  integer_to_string(0,number);
  assert(number[0] == '0' && number[1] == 0);
  integer_to_string(-12345,number);
  assert(number[0] == '-' && number[1] == '1' &&
         number[5] == '5' && number[6] == 0);
  assert(extract_bit_field(0xb6,7,3) == 5);
  assert(extract_bit_field(0xb6,4,3) == 5);
  assert(to_upper_ascii('g') == 'G');
  assert(to_upper_ascii('?') == '?');
  assert(is_ascii_alphanumeric('9'));
  assert(is_ascii_alphanumeric('Z'));
  assert(!is_ascii_alphanumeric('-'));
  puts("Mac math tests passed");
  return 0;
}
