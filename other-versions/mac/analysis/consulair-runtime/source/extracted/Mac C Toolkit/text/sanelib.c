//	sanelib.c
//	© Copyright 1985 Consulair Corp
//	All rights reserved

#Options -M

#include <sane.h>

#asm
  include mactraps.d
  include macdefs.txt
  include sanemacs.txt
#endasm


// Single operand floating point operations
  
  extended sqrt(v)
    extended v;
    {
    #asm
    move #fosqrt,d7
    fpcall1:	; d7 = code
      pea 4(sp)
      move d7,-(sp)
	jsrfp
    fpret1:
      lea 4(sp),a0
    fpret1a: ; a0 = address of v
      move.l 14(sp),a1
    fpret1b: ; a0 = address of v, a1 = address for result
      move.l a1,d7
	beq.s @1
      move.l (a0)+,(a1)+
      move.l (a0)+,(a1)+
      move.w (a0),(a1)
    @1:
    #endasm
    }
  
  extended rint(v)
    extended v;
    {
    #asm
    move #forti,d7
    bra fpcall1
    #endasm
    }
  
  extended tint(v)
    extended v;
    {
    #asm
    move #fotti,d7
    bra fpcall1
    #endasm
    }
  extended logb(v)
    extended v;
    {
    #asm
    move #fologb,d7
    bra fpcall1
    #endasm
    }
    
  extended fabs(v)
    extended v;
    {
    #asm
    move #foabs,d7
    bra fpcall1
    #endasm
    }
    
  numclass classfloat(x)
    extended x;
    {
    #asm
    move #ffsgl,d7
    classcommon:
      lea 4(sp),a0		; address of source
      ; allocate a temp
        add #-10,sp
	
      ;  convert extended to type in d7
	move.l a0,-(sp)		; source
	pea 4(sp)		; temp
	move #fox2z,-(sp)	; convert ext to type
	or d7,(sp)
	jsrfp
	
      ;  And call class function
	clr -(sp)		; space for result
	pea 2(sp)		; source = temp
	pea 4(sp)		; address of result
	move #foclass,-(sp)	; class
	or d7,(sp)
	jsrfp
	move (sp)+,d0		; result
	add #10,sp		; dump temp
	bpl.s @1
	neg d0
     @1:
        sub #1,d0
        
    #endasm
    }

  numclass classdouble(x)
    extended x;
    {
    #asm
    move #ffdbl,d7
    bra classcommon
    #endasm
    }
    
  numclass classextended(x)
    extended x;
    {
    #asm
    move #ffext,d7
    bra classcommon
    #endasm
    }
    
  numclass classcomp(x)
    extended x;
    {
    #asm
    move #ffcomp,d7
    bra classcommon
    #endasm
    }

  long signnum(x)
    extended x;
    {
    #asm
    clr -(sp)
    pea 4+2(sp)		; x
    pea 4(sp)		; result
    fclassx		; get class
    clr.l d0
    move (sp)+,d7
    bpl.s @1
    moveq #1,d0
    @1:
    #endasm
    }    
    
// Two operand floating point operations
  
  extended copysign(x, y)
    extended x, y;
    {
    #asm
      move #focpysgn,d7
      lea 4(sp),a2		; dest = x
      lea 14(sp),a0		; source = y
    
    fpcall2Xa:
      move.l a0,-(sp)		; source operand
      move.l a2,-(sp)		; dest operand
      move d7,-(sp)
	jsrfp
      move.l 24(sp),a1
      bra fpret1b
    #endasm
    }
  
  extended nextfloat(x, y)
    extended x, y;
    {
    #asm
    move #ffsgl,d7
    fpcall2X:		; *** MODIFIES SOURCE ***
      ; common routine for nextfloat, nextdouble, nextcomp
      ; d7 = argument type
      lea 4(sp),a0		; source = x	(extended)
      lea 14(sp),a2		; dest = y	(extended)
      add.l #-8,sp		; allocate temp for float, dbl, or comp
      
      ;  convert extended to type in d7
	move.l a0,-(sp)		; source
	pea 4(sp)		; temp
	move #fox2z,-(sp)	; convert ext to type
	or d7,(sp)
	jsrfp
	
      ;  And call next function
	pea (sp)		; address of temp
	move.l a2,-(sp)		; address of dest
	move #fonext,-(sp)
	or d7,(sp)
	jsrfp
	
      ;  Now convert back to extended
	pea (sp)		; address of temp
	move.l a0,-(sp)		; address of source (for result)
	move #foz2x,-(sp)
	or d7,(sp)
	jsrfp
      add.l #8,sp		; free stack space
      move.l 24(sp),a1
      bra fpret1b
      
    #endasm
    }
  
  extended nextdouble(x, y)
    extended x, y;
    {
    #asm
    move #ffdbl,d7
    bra fpcall2X
    #endasm
    }
  
  extended nextextended(x, y)
    extended x, y;
    {
    #asm
    lea 4(sp),a0		; source = x
    lea 14(sp),a2		; dest = y
    move #ffext+fonext,d7
    bra fpcall2Xa
    #endasm
    }
  
  extended scalb(n, x)
    short n;
    extended x;
    {
    #asm
      lea 8(sp),a0		; dest
      move.l 18(sp),a1		; result
      pea 6(sp)			; source
      move.l a0,-(sp)		; dest operand
      fscalbx
      bra fpret1b
    #endasm
    }
  
  relop relation(x, y)
    extended x, y;
    {
    #asm
    clr.l d0
    pea 14(sp)		; y
    pea 4+4(sp)		; x
      fcmpx
	bgt.s @1		; > --> 0
	bcs.s @2		; < --> 1
	beq.s @3		; == --> 2
      add #1,d0			; != --> 3
    @3:
      add #1,d0
    @2:
      add #1,d0
    @1:
    #endasm
    }
    
// three operand floating point operations

  extended remainder(x, y, quo)
    extended x, y;
    short *quo;
    {
    #asm
    ; x = 4
    ; y = 14;
    ; quo = 24;
    ; result = 28
    move.l 28(sp),a1		; address of result
    move.l 24(sp),a2
    lea 4(sp),a0		; x
    pea 14(sp)			; y
    move.l a0,-(sp)		; x
    fremx
    move d0,(a2)		; store quotient
    bra fpret1b
    #endasm
    }

// Elementary Functions -- single argument
  
  extended log(v)
    extended v;
    {
    #asm
    move #folnx,d7
    elcall1:	; d7 = code
      pea 4(sp)
      move d7,-(sp)
	jsrelems
      bra fpret1
    #endasm
    }
  
  extended log1(v)
    extended v;
    {
    #asm
    move #foln1x,d7
    bra elcall1
    #endasm
    }
  
  extended log2(v)
    extended v;
    {
    #asm
    move #folog2x,d7
    bra elcall1
    #endasm
    }
  
  extended log21(v)
    extended v;
    {
    #asm
    move #folog21x,d7
    bra elcall1
    #endasm
    }
  
  extended exp(v)
    extended v;
    {
    #asm
    move #foexpx,d7
    bra elcall1
    #endasm
    }
  
  extended exp1(v)
    extended v;
    {
    #asm
    move #foexp1x,d7
    bra elcall1
    #endasm
    }
  
  extended exp2(v)
    extended v;
    {
    #asm
    move #foexp2x,d7
    bra elcall1
    #endasm
    }
  
  extended exp21(v)
    extended v;
    {
    #asm
    move #foexp21x,d7
    bra elcall1
    #endasm
    }
  
  extended sin(v)
    extended v;
    {
    #asm
    move #fosinx,d7
    bra elcall1
    #endasm
    }
  
  extended cos(v)
    extended v;
    {
    #asm
    move #focosx,d7
    bra elcall1
    #endasm
    }
  
  extended tan(v)
    extended v;
    {
    #asm
    move #fotanx,d7
    bra elcall1
    #endasm
    }
  
  extended atan(v)
    extended v;
    {
    #asm
    move #foatanx,d7
    bra elcall1
    #endasm
    }
  
  extended randomx(vPtr)
    extended *vPtr;
    {
    #asm
    move.l d0,a0			; address of arg
    move.l 4(sp),a1			; address for result
    move.l a0,-(sp)
    frandx
    bra fpret1b
    #endasm
    }

// Elementary Functions -- two arguments
  
  extended power(x, y)
    extended x, y;
    {
    #asm
      move #foxpwry,d7
      move.l 24(sp),a1
      lea 14(sp),a0		; address of source
    elcall2:
      ; a0 = address of source
      ; a1 = address for result
      move.l a0,-(sp)		; source operand
      lea 8(sp),a0		; address of v
      move.l a0,-(sp)
      move d7,-(sp)
	jsrelems
      bra fpret1b
    #endasm
    }
  
  extended ipower(x, i)
    extended x;
    short i;
    {
    #asm
      move #foxpwri,d7
      move.l 18(sp),a1
      lea 16(sp),a0		; address of source
      bra elcall2
    #endasm
    }

    
// Elementary Functions -- two arguments, returns direct result
  
  extended compound(r, n)
    extended r, n;
    {
    #asm
      move #focompound,d7
    elcall3:
      move.l 24(sp),a1		; a1 = address for result
      move.l a1,d6
	beq.s @1		; oops
      pea 4(sp)			; source 2 = rate
      pea 14+4(sp)		; source 1 = number of periods
      move.l a1,-(sp)		; store directly into result
      move d7,-(sp)
	jsrelems
    @1:
    #endasm
    }
  
  extended annuity(r, n)
    extended r, n;
    {
    #asm
      move #foannuity,d7
      bra elcall3
    #endasm
    }

// value returning functions

  extended nan(c)
    unsigned char c;
    {
    #asm
      lea nanaddr,a0		; a0 = address of v
      move.b d0,3(a0)		; store code
	bne.s nanret
      move.b #$15,3(a0)		; 0 _ 15
    nanret:
      ; a0 = address of v
      move.l 4(sp),a1		; address for result
      bra fpret1b
    nanaddr: dc.w $7FFF, $4000, $0000, $0000, $0000
    #endasm
    }
  
  extended inf(c)
    char c;
    {
    #asm
      lea infaddr,a0		; a0 = address of v
      bra nanret
    infaddr: dc.w $7FFF, $0000, $0000, $0000, $0000
    #endasm
    }
  
  extended pi(c)
    char c;
    {
    #asm
      lea piaddr,a0		; a0 = address of v
      bra nanret
    piaddr: dc.w $4000, $C90F, $DAA2, $2168, $C235
    #endasm
    }
    
  
// environment routines

#asm
  SModule 'Environment'
#endasm

  void procentry(e)
    exception *e;
    {
    #asm
    move.l d0,-(sp)
    fprocentry
    #endasm
    }

  void procexit(e)
    exception e;
    {
    #asm
    move d0,-(sp)
    pea (sp)
    fprocexit
    addq.l #2,sp
    #endasm
    }
    
  environment getenv()
    {
    #asm
    clr -(sp)
    pea (sp)
    fgetenv
    move (sp)+,d0
    #endasm
    }
    
  void getenvironment(e)
    environment *e;
    {
    #asm
    move.l d0,-(sp)
    fgetenv
    #endasm
    }
    
  void setenvironment(e)
    environment e;
    {
    #asm
    move d0,-(sp)
    pea (sp)
    fsetenv
    addq.l #2,sp
    #endasm
    }
    
  rounddir getround()
    {
    #asm
    jsr getenv
    lsr #8,d0
    lsr #5,d0
    and #3,d0
    #endasm
    }
    
  void setround(r)
    rounddir r;
    {
    #asm
    and #3,d0
    lsl #8,d0
    lsl #5,d0
    move d0,-(sp)
    jsr getenv
    and #$1FFF,d0
    or d0,(sp)
    pea (sp)
    fsetenv
    add.l #2,sp
    #endasm
    }
    
  roundpre getprecision()
    {
    #asm
    jsr getenv
    lsr #5,d0
    and #$3,d0
    #endasm
    }
    
  void setprecision(p)
    roundpre p;
    {
    #asm
    and #$3,d0
    lsl #5,d0
    move d0,-(sp)
    jsr getenv
    and #$FF1F,d0
    or d0,(sp)
    pea (sp)
    fsetenv
    add.l #2,sp
    #endasm
    }
    
  haltvector gethaltvector()
    {
    #asm
    clr.l -(sp)
    pea (sp)
    fgethv
    clr.l d0
    move.l (sp)+,d0
    move.l d0,a0
    #endasm
    }
    
  void sethaltvector(v)
    haltvector v;
    {
    #asm
    move.l d0,-(sp)
    pea (sp)
    fsethv
    addq.l #4,sp
    #endasm
    }
    
  long testexception(e)
    exception e;
    {
    #asm
    clr -(sp)
    pea (sp)
    fgetenv
    move (sp)+,d1
    lsr #8,d1
    and d1,d0
    sne d0
    neg d0
    #endasm
    }
  
  void setexception(e, s)
    exception e;
    long s;
    {
    #asm
    clr -(sp)
    pea (sp)
    fgetenv
    move (sp)+,d2
    lsl #8,d0
    tst.l d1
    beq @1
    ; by here, set the flags
    move d2,-(sp)		; save old environment
    or d0,d2
    move d2,-(sp)
    pea (sp)
    fsetenv			; set new environment
    move (sp)+,d0		; and return it
    pea (sp)			; force exceptions from old environment
    fprocexit
    addq.l #2,sp
    rts
 @1:
    not d0
    and d0,d2
    move d2,-(sp)
    pea (sp)
    fsetenv
    move (sp)+,d0
    #endasm
    }
    
  long testhalt(e)
    exception e;
    {
    #asm
    clr -(sp)
    pea (sp)
    fgetenv
    move (sp)+,d1
    and d1,d0
    sne d0
    neg d0
    #endasm
    }
  
  void sethalt(e, s)
    exception e;
    long s;
    {
    #asm
    clr -(sp)
    pea (sp)
    fgetenv
    move (sp)+,d2
    tst.l d1
    beq @1
    ; by here, set the flags
    or d0,d2
 @2:
    move d2,-(sp)
    pea (sp)
    fsetenv
    move (sp)+,d0
    rts
 @1:
    not d0
    and d0,d2
    bra @2
    #endasm
    }
    
// Conversion (included here instead of float conv for library compatibility)
#asm
  SModule 'Conversions'
#endasm

  extended dec2num(d)
     decimal *d;
     {
     #asm
     MOVE.L 4(SP),D7		; ADDRESS FOR RESULT
       BEQ.S @1			; NO RESULT
     MOVE.L D0,-(SP)
     MOVE.L D7,-(SP)		; ADDRESS FOR RESULT
     MOVE #9,-(SP)		; FFEXT+FOD2B
     DC.W $A9EB			; PACK4
     @1:
     #endasm
     }
     
