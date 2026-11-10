// sane.h -- SANE Numerics (31 Jan 85)

//   C Interface to the Macintosh Libraries
//   © Copyright 1984 Apple Computer Inc.
   
// Modified for Mac C by Consulair Corporation, 1985

// Jan 3, 1985 Added atof

#include <saneTypes.h>

extended atof();
extended fabs();
extended remainder();
extended sqrt();
extended rint();
extended tint();		/* Added by consulair */
extended scalb();
extended logb();
extended copysign();
extended nextfloat();
extended nextdouble();
extended nextextended();
extended log2();
extended log21();		/* Added by consulair */
extended log();
extended log1();
extended exp2();
extended exp21();		/* Added by consulair */
extended exp();
extended exp1();
extended power();
extended ipower();
extended compound();
extended annuity();
extended tan();
extended sin();
extended cos();
extended atan();
extended randomx();
extended nan();
extended inf();
extended pi();
extended dec2num();		/* Added by consulair */
relop relation();
haltvector gethaltvector();	/* Added by consulair */
rounddir getround();		/* Added by consulair */
numclass classfloat();		/* Added by consulair */
numclass classdouble();		/* Added by consulair */
numclass classextended();	/* Added by consulair */
numclass classcomp();		/* Added by consulair */

