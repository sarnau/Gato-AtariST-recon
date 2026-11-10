/* Floating Point Speed Test Program */
/* Copyright Consulair Corporation, 1985.  All rights reserved */

#Options F=4000

#include "stdio.h"
#include "sane.h"

#define count 8000

main() /* compute some floating point times */
{
long ticks;
extended seconds;

  printf("\rAdding an extended to extended from 1 to 4000");
    {
    int i;
    extended x, y;
    x = 0; y = 1;
    ticks = -TickCount();
    for (i = 0; i < 4000; i++) x = x + y;
    ticks += TickCount();
    seconds = (extended)ticks/60;
    printf("\rTime = %d.%d Seconds, %#6.3f microseconds per addition",
    	ticks/60, (((ticks % 60) * 100)+30)/60, seconds*250);
    printf("\rTotal = %#g", x);
    getchar();
    }
  printf("\rComputing 1.1^4000 the long way");
    {
    int i;
    extended x;
    x = 1.1;
    ticks = -TickCount();
    for (i = 0; i < 4000; i++) x = x*1.1;
    ticks += TickCount();
    seconds = (extended)ticks/60;
    printf("\rTime = %d.%d Seconds, %#6.3f microseconds per Multiplication",
    	ticks/60, (((ticks % 60) * 100)+30)/60, seconds*250);
    printf("\rTotal = %#12g", x);
    getchar();
    
  printf("\rDividing back down");
    ticks = -TickCount();
    for (i = 3999; i >= 0; i--) x = x/1.1;
    ticks += TickCount();
    seconds = (extended)ticks/60;
    printf("\rTime = %d.%d Seconds, %6.3f microseconds per Division",
    	ticks/60, (((ticks % 60) * 100)+30)/60, seconds*250);
    printf("\rTotal = %#12g", x);
    }
  getchar();
  exit(0);
  }