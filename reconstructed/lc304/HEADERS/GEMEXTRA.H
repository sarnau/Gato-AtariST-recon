/**
*
* This header defines a useful function for use with GEMLIB
*
**/
#ifndef max
#define max(a,b) ((a)>(b)?(a):(b))
#define min(a,b) ((a)<=(b)?(a):(b))
#endif

rc_intersect(p1,p2)
short p1[],p2[];
{
  short tw = min(p1[0] + p1[2], p2[0] + p2[2]);
  short th = min(p1[1] + p1[3], p2[1] + p2[3]);
  short tx = max(p1[0], p2[0]);
  short ty = max(p1[1], p2[1]);

  p2[0] = tx;
  p2[1] = ty;
  p2[2] = tw - tx;
  p2[3] = th - ty;

  return ((tw > tx) && (th > ty));
}
