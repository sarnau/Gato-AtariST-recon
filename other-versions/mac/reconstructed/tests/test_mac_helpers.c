#include "../src/gato.h"

static long fake_ticks;

long TickCount(void)
{
  return fake_ticks++;
}

int main(void)
{
  char text[16] = "GATO";
  Rect first = {1,2,3,4};
  Rect second = {0,0,0,0};

  CtoPStr(text);
  if ((unsigned char)text[0] != 4 || text[1] != 'G' || text[4] != 'O') {
    return 1;
  }
  PtoCStr(text);
  if (text[0] != 'G' || text[3] != 'O' || text[4] != 0) {
    return 2;
  }
  copy_rect(&first,&second);
  if (second.top != 1 || second.left != 2 ||
      second.bottom != 3 || second.right != 4) {
    return 3;
  }
  fake_ticks = 0;
  delay_ticks(32);
  if (fake_ticks < 3) {
    return 4;
  }
  return 0;
}
