// MathLib.c

// Miscellaneous Math Routines

// copyright 1985 Consulair Corporation, all rights reserved

#include <sane.h>

  extended ceil(x) // Smallest integer not less than x
    extended x;
    {
    rounddir saveround;
    saveround = getround();
    setround(UPWARD);
    x = rint(x);
    setround(saveround);
    return(x);
    }
    
  extended floor(x) // largest integer not greater than x
    extended x;
    {
    rounddir saveround;
    saveround = getround();
    setround(DOWNWARD);
    x = rint(x);
    setround(saveround);
    return(x);
    }

  extended log10(x)
    extended x;
    {
    return log(x)/log(10.0)
    }
    
  extended fmod(x, y) // returns x rem y with same sign as x
    extended x, y;
    {
    extended z;
    short q;
    y = fabs(y);
    z = remainder(fabs(x), y, &q);
    if (z < 0) z+= y;
    return copysign(x, z);
    }
    
  extended modf(v, iPtr)
    extended v;
    extended *iPtr;
    {
    /* returns signed fractional part of v as result.
    Sets *iPtr = integer part */
    
    environment e;
    procentry(&e);
    setround(TOWARDZERO);
    *iPtr = rint(v);
    setexception(INEXACT, 0);
    procexit(e);
    return copysign(v, (classextended(v) == INFINITE)?  0.0: v - *iPtr);
    }
    
  extended frexp(v, ePtr)
    extended v;
    int *ePtr;
    {
    
    /* Returns an extended x such that either x = 0, or 0.5 <= |x| <= 1.0
    Given v = x*2^n, stores *ePtr = n */
    
    *ePtr = (v == 0.0)? 0.0:logb(v)+1.0;
    return scalb(-*ePtr, v);
    }
    
    

