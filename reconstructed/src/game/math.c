/*
 * math.c - Sine table, square root, distances, courses and small helpers
 *
 * Reconstructed from GATO.PRG with Ghidra. Function bodies retain the
 * decompiler's control flow and the project's hand-applied names, types,
 * local names, comments, call fixups, and switch overrides. Functions are
 * in the original's address order. See ../../README.md.
 */

#include "gato.h"

/* Ghidra address 0x00014e00: isin */
/* Sine of whole degrees x 10000, from a quarter-wave table at 0x1CFA8 */

short isin(int degrees)

{
  degrees %= 360;
  if (degrees < 0) {
    degrees += 360;
  }
  if (degrees <= 90) {
    return sin_table[degrees];
  }
  if (degrees <= 180) {
    return sin_table[180 - degrees];
  }
  if (degrees <= 270) {
    return (short)-sin_table[degrees - 180];
  }
  return (short)-sin_table[360 - degrees];
}

/* Ghidra address 0x00016a4c: course_to */
/* Course from one point to another, map units / 10 */

short course_to(int x1,int y1,int x2,int y2)

{
  int angle;
  
  angle = atan2_deg((short)(y2) - (short)(y1),(short)(x2) - (short)(x1));
  return (short)((short)angle / 4);
}

/* Ghidra address 0x00016a90: isqrt */
/* Integer square root by bisection; stops one short for many perfect squares (399*399 gives 398) */

int isqrt(int n)

{
  int hi;
  int lo;
  int result;
  
  lo = 0;
  if (n < 88001) {
    hi = n;
  }
  else {
    hi = 88000;
  }
  do {
    while (result = (hi + lo) / 2, n < result * result) {
      hi = result + -1;
    }
    lo = result + 1;
  } while (lo * lo < n);
  return result;
}

/* Ghidra address 0x00016b06: distance */
/* Distance between two points of 16-bit (map units / 10) coordinates, via isqrt */

int distance(int x1,int y1,int x2,int y2)

{
  int root;
  
  root = isqrt(((short)(y2) - (short)(y1)) * ((short)(y2) - (short)(y1)) +
               ((short)(x2) - (short)(x1)) * ((short)(x2) - (short)(x1)));
  return root;
}

/* Ghidra address 0x00016b52: atan_sector */
int atan_sector(int ratio)

{
  static short atan_table[91] = { /* 0002a098 */
    32767,32767,29324,19539,14644,11704,9743,8340,7286,6465,
    5807,5268,4818,4435,4107,3822,3571,3349,3152,2974,2813,
    2668,2534,2412,2300,2200,2100,2010,1926,1847,1774,1704,
    1639,1577,1518,1462,1409,1359,1311,1265,1220,1178,1137,
    1098,1060,1024,989,955,922,890,859,829,800,772,744,717,
    691,665,640,615,591,568,544,522,499,477,456,435,414,393,
    373,353,333,313,294,274,255,236,218,199,181,162,144,126,
    108,90,72,54,36,18,0
  };
  short val;
  
  if (ratio < 0) {
    ratio = -ratio;
  }
  val = 0;
  while (ratio < atan_table[val + 1]) {
    val = (val + 1);
  }
  return val << 2;
}

/* Ghidra address 0x00016b9a: atan2_deg */
/* Angle of (dx, dy) in degrees, from a tangent table */

int atan2_deg(int dx,int dy)

{
  int iVar1;
  int _dy;
  int _dx;
  short angle;
  
  if (dx < 1) {
    _dx = -dx;
  }
  else {
    _dx = dx;
  }
  if (dy < 1) {
    _dy = -dy;
  }
  else {
    _dy = dy;
  }
  if (_dx < _dy) {
    if (_dx < 400001) {
      iVar1 = atan_sector((_dx << 10) / _dy);
      angle = iVar1;
    }
    else {
      iVar1 = atan_sector(_dx / _dy << 10);
      angle = iVar1;
    }
    angle = 360 - angle;
    iVar1 = angle;
  }
  else if (_dy < 400001) {
    iVar1 = atan_sector((_dy << 10) / _dx);
    angle = iVar1;
  }
  else {
    iVar1 = atan_sector(_dy / _dx << 10);
    angle = iVar1;
  }
  if ((dy < 0) && (-1 < dx)) {
    angle = 1080 - angle;
  }
  if ((-1 < dy) && (dx < 0)) {
    angle = 360 - angle;
  }
  if ((-1 < dy) && (-1 < dx)) {
    angle = angle + 360;
  }
  if ((dy < 0) && (dx < 0)) {
    angle = angle + 1080;
  }
  return (int)angle;
}

/* Ghidra address 0x00016ccc: copy_rect */
void copy_rect(Rect *dst,Rect *src)

{
  dst->left = src->left;
  dst->top = src->top;
  dst->right = src->right;
  dst->bottom = src->bottom;
}

/* Ghidra address 0x00017532: reverse_string */
void reverse_string(char *s)

{
  int len;
  int i;
  char c;
  
  len = strlen(s);
  for (i = 0; len = len + -1, i < len; i = i + 1) {
    c = s[i];
    s[i] = s[len];
    s[len] = c;
  }
}

/* Ghidra address 0x000182e6: init_sin_table */
/* Quarter-wave sine table x 10000 at 0x1CFA8 */

void init_sin_table(void)

{
  sin_table[0] = 0;
  sin_table[1] = 174;
  sin_table[2] = 348;
  sin_table[3] = 523;
  sin_table[4] = 697;
  sin_table[5] = 871;
  sin_table[6] = 1045;
  sin_table[7] = 1218;
  sin_table[8] = 1391;
  sin_table[9] = 1564;
  sin_table[10] = 1736;
  sin_table[0xb] = 1908;
  sin_table[0xc] = 2079;
  sin_table[0xd] = 2249;
  sin_table[0xe] = 2419;
  sin_table[0xf] = 2588;
  sin_table[0x10] = 2756;
  sin_table[0x11] = 2923;
  sin_table[0x12] = 3090;
  sin_table[0x13] = 3255;
  sin_table[0x14] = 3420;
  sin_table[0x15] = 3583;
  sin_table[0x16] = 3746;
  sin_table[0x17] = 3907;
  sin_table[0x18] = 4067;
  sin_table[0x19] = 4226;
  sin_table[0x1a] = 4383;
  sin_table[0x1b] = 4539;
  sin_table[0x1c] = 4694;
  sin_table[0x1d] = 4848;
  sin_table[0x1e] = 4999;
  sin_table[0x1f] = 5150;
  sin_table[0x20] = 5299;
  sin_table[0x21] = 5446;
  sin_table[0x22] = 5591;
  sin_table[0x23] = 5735;
  sin_table[0x24] = 5877;
  sin_table[0x25] = 6018;
  sin_table[0x26] = 6156;
  sin_table[0x27] = 6293;
  sin_table[0x28] = 6427;
  sin_table[0x29] = 6560;
  sin_table[0x2a] = 6691;
  sin_table[0x2b] = 6819;
  sin_table[0x2c] = 6946;
  sin_table[0x2d] = 7071;
  sin_table[0x2e] = 7193;
  sin_table[0x2f] = 7313;
  sin_table[0x30] = 7431;
  sin_table[0x31] = 7547;
  sin_table[0x32] = 7660;
  sin_table[0x33] = 7771;
  sin_table[0x34] = 7880;
  sin_table[0x35] = 7986;
  sin_table[0x36] = 8090;
  sin_table[0x37] = 8191;
  sin_table[0x38] = 8290;
  sin_table[0x39] = 8386;
  sin_table[0x3a] = 8480;
  sin_table[0x3b] = 8571;
  sin_table[0x3c] = 8660;
  sin_table[0x3d] = 8746;
  sin_table[0x3e] = 8829;
  sin_table[0x3f] = 8910;
  sin_table[0x40] = 8987;
  sin_table[0x41] = 9063;
  sin_table[0x42] = 9135;
  sin_table[0x43] = 9205;
  sin_table[0x44] = 9271;
  sin_table[0x45] = 9335;
  sin_table[0x46] = 9396;
  sin_table[0x47] = 9455;
  sin_table[0x48] = 9510;
  sin_table[0x49] = 9563;
  sin_table[0x4a] = 9612;
  sin_table[0x4b] = 9659;
  sin_table[0x4c] = 9702;
  sin_table[0x4d] = 9743;
  sin_table[0x4e] = 9781;
  sin_table[0x4f] = 9816;
  sin_table[0x50] = 9848;
  sin_table[0x51] = 9876;
  sin_table[0x52] = 9902;
  sin_table[0x53] = 9925;
  sin_table[0x54] = 9945;
  sin_table[0x55] = 9961;
  sin_table[0x56] = 9975;
  sin_table[0x57] = 9986;
  sin_table[0x58] = 9993;
  sin_table[0x59] = 9998;
  sin_table[0x5a] = 10000;
}

/* Ghidra address 0x00019af4: parse_number */
/* Decimal digits to int */

int parse_number(char *s)

{
  int value;
  int i;
  
  value = 0;
  for (i = 0; ('/' < s[i] && (s[i] < ':')); i = i + 1) {
    value = s[i] + value * 10 + -0x30;
  }
  return value;
}

/* Ghidra address 0x000225be: extract_bit_field */
/* Extract count bits ending at high_bit */
uint extract_bit_field(int value,int high_bit,uint count)

{
  return (uint)(~(-1 << (count & 0x3f)) & (char)value >> ((high_bit + 1) - count & 0x3f));
}
