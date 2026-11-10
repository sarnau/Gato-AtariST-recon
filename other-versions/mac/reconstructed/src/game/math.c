/* Numeric helpers recovered from Macintosh CODE1. */

#include "../gato.h"

/* CODE1:5F54, a 0..90 degree quarter-wave scaled by 10000. */
static const short sine_table[91] = {
  0,174,348,523,697,871,1045,1218,1391,1564,
  1736,1908,2079,2249,2419,2588,2756,2923,3090,3255,
  3420,3583,3746,3907,4067,4226,4383,4539,4694,4848,
  4999,5150,5299,5446,5591,5735,5877,6018,6156,6293,
  6427,6560,6691,6819,6946,7071,7193,7313,7431,7547,
  7660,7771,7880,7986,8090,8191,8290,8386,8480,8571,
  8660,8746,8829,8910,8987,9063,9135,9205,9271,9335,
  9396,9455,9510,9563,9612,9659,9702,9743,9781,9816,
  9848,9876,9902,9925,9945,9961,9975,9986,9993,9998,
  10000
};

/* CODE1:2020. */
short isin(short degrees)
{
  short angle;
  short quadrant;

  angle = (short)((degrees + 360) % 360);
  quadrant = (short)(angle / 90);
  if (quadrant == 0) {
    return sine_table[angle];
  }
  if (quadrant == 1) {
    return sine_table[180 - angle];
  }
  if (quadrant == 2) {
    return (short)-sine_table[angle - 180];
  }
  return (short)-sine_table[360 - angle];
}

/* CODE1:2B32.  The original helper receives and returns the value in D0. */
long long_abs(long value)
{
  if (value < 0) {
    value = -value;
  }
  return value;
}

/* CODE1:312C. */
int distance(short x1,short y1,short x2,short y2)
{
  int dx;
  int dy;

  dx = x2 - x1;
  dy = y2 - y1;
  return isqrt(dx * dx + dy * dy);
}

/* CODE1:4158.  FixRatio and AngleFromSlope are Macintosh Toolbox traps. */
short course_to(short x1,short y1,short x2,short y2)
{
  short dx;
  short angle;

  dx = (short)(x2 - x1);
  angle = AngleFromSlope(FixRatio((short)(y2 - y1),dx));
  if (dx <= 0) {
    angle = (short)(angle + 180);
  }
  return angle;
}

/* CODE1:2E5A. */
void reverse_string(char *text)
{
  int left;
  int right;
  char temporary;

  left = 0;
  right = strlen(text);
  while (--right > left) {
    temporary = text[left];
    text[left] = text[right];
    text[right] = temporary;
    left++;
  }
}

/* CODE1:2ED8. */
void integer_to_string(int value,char *buffer)
{
  int magnitude;
  int index;

  magnitude = value < 0 ? -value : value;
  index = 0;
  do {
    buffer[index++] = (char)(magnitude % 10 + '0');
    magnitude /= 10;
  } while (magnitude > 0);
  if (value < 0) {
    buffer[index++] = '-';
  }
  buffer[index] = 0;
  reverse_string(buffer);
}
