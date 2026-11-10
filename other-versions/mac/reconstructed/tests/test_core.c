#include <assert.h>
#include <math.h>
#include <stdio.h>

#include "../src/core.h"


static void test_square_root(void)
{
  int expected;
  int value;

  for (value = 0; value <= 1000000; value++) {
    expected = (int)sqrt((double)value);
    assert(isqrt(value) == expected);
  }
  assert(isqrt(32767 * 32767) == 32767);
}


static void test_four_byte_swap(void)
{
  unsigned char first[4] = {0x01, 0x23, 0x45, 0x67};
  unsigned char second[4] = {0x89, 0xab, 0xcd, 0xef};

  _SWAP((mac_long *)first,(mac_long *)second);
  assert(first[0] == 0x89 && first[3] == 0xef);
  assert(second[0] == 0x01 && second[3] == 0x67);
}


int main(void)
{
  test_square_root();
  test_four_byte_swap();
  puts("core tests passed");
  return 0;
}
