//	MacCutil.c
//	© Copyright 1984 Consulair Corp
//	All Rights Reserved

// Feb 18, 1986	Removed syscall

#Options -P -I -N M

/* Routines in this file:
  
  Bounds
  clearbytes
  fillbytes
  inrange
  LBounds
  letterdigit
  Linrange
  LMAX
  LMIN
  MAX
  MIN
  movebytes
  SwapLong
  UBounds
  UMAX
  UMIN
  wait
  
  */


/* Declarations */
  
  #include "MacCdefs.h"
  
  /* Declared Here */
  
    #define MAC_delay 0xA03B
    
    char Linrange();
    char inrange();
    
    int Bounds();
    int MAX();
    int MAX();
    
    long LBounds();
    long LMAX();
    long LMIN();
    long unsignedint();
    
    unsigned long UBounds();
    unsigned long UMAX();
    unsigned long UMIN();
    

/* Code */

  wait(ms)
    int ms;
    {
    long delaycount; 
    delaycount = (ms * 60)/1000;
    #Delay(delaycount);
    };
  
  static int asmprocs()
    {
    #asm
        
    ;movebytes(nbytes, dest, source)
      ;int nbytes;
      ;char *dest, *source;
      ;{
      ; D0 = nbytes, D1 = dest, D2 = source
      
      MACRO BLOCKMOVE = DC.W $A02E|
      
	Module 'MoveBytes'
      XDEF MOVEBYTES
      MOVEBYTES:
	SWAP D0
	CLR D0
	SWAP D0
	TST.L	D1			; DEST 0?
	  BEQ.S MOVERR
	TST.L	D2			; SOURCE 0?
	  BEQ.S MOVERR
      
      MOVE.L D1,A1; A1 = Dest
      MOVE.L D2,A0; A0 = Source
      BLOCKMOVE
      RTS
	
      MOVERR: 
	RTS
	
      ;};
    
    ;clearbytes(address, nbytes)
      ;int nbytes;
      ;char *address;
      ;{
      ;fillbytes(0, address, nbytes);
      ;};
      
      Module 'ClearBytes'
      XDEF CLEARBYTES
      CLEARBYTES:
	
	MOVE D1,D2			; NBYTES
	MOVE.L D0,D1			; ADDRESS
	CLR D0				; VALUE
    
    ; FALL THROUGH
    ;fillbytes(value, address, nbytes)
      ;int nbytes;
      ;char *address;
      ;char value;
      ;{
      
      XDEF FILLBYTES
      FILLBYTES:
	; D0 = value, D1 = address, D2 = nbytes
	  TST.L	D1
	    BEQ FILLDONE
	
	; D0 = value, D1 = dest, D2 = nbytes
	; check 0 counts
	  
	  SUB #1,D2			; count = count - 1
	    BMI FILLDONE
	  MOVE.L D1,A0			; DEST
	
	FILLLOOP:
	  MOVE.B D0,(A0)+
	  DBRA D2,FILLLOOP
	
	FILLDONE:
	  RTS
      ;};
    
    #endasm
    };

    
  static int ArithLib()
    {
    /* Collection of Assembly language Arithmetic routines */
    
    #asm
      ; Integer Routines
	; int MAX(p1, p2)
	; int IMAX(p1, p2)
	; long LMAX(p1, p2)
	  XDEF MAX
	  XDEF LMAX
	  MAX:
	    EXT.L D0
	    EXT.L D1
	  LMAX:
	    CMP.L D1,D0
	      BLT.S RETD1
	    RTS
	  
	  RETD1:
	    MOVE.L D1,D0
	  RETD0:
	    RTS
	
	; int MIN(p1, p2)
	; int IMIN(p1, p2)
	; int LMIN(p1, p2)
	  XDEF MIN
	  XDEF LMIN
	  MIN:
	    EXT.L D0
	    EXT.L D1
	  LMIN:
	    CMP.L D1,D0
	      BGE.S RETD1
	    RTS
	
	; int BOUNDS (value, lower, upper)
	; long LBOUNDS (value, lower, upper)
	  XDEF BOUNDS
	  XDEF LBOUNDS
	  BOUNDS:
	    EXT.L D0
	    EXT.L D1
	    EXT.L D2
	  LBOUNDS:
	    CMP.L D0,D1
	      BGT.S RETD1
	    CMP.L D0,D2
	      BGT.S RETD0
	  RETD2:
	    MOVE.L D2,D0
	    RTS
	  
	; char INRANGE(value, lower, upper)
	; char Linrange(value, lower, upper)
	  
	  XDEF INRANGE
	  XDEF Linrange
	  
	  SREF RETFALSE
	  SREF RETTRUE
	  
	  INRANGE:
	    EXT.L D0
	    EXT.L D1
	    EXT.L D2
	  Linrange:
	    CMP.L D1,D0
	      BLT RETFALSE
	    CMP.L D2,D0
	      BGT RETFALSE
	    RETTRUE:
	      MOVEQ #1,D0
	      RTS
	    
	    RETFALSE:
	      CLR D0
	    RTS
      
      ; unsigned routines
	; int UMAX(p1, p2)
	  XDEF UMAX
	  UMAX:
	    CMP.L D1,D0
	      BLS RETD1
	    RTS
	
	; int UMIN(p1, p2)
	  XDEF UMIN
	  UMIN:
	    CMP.L D1,D0
	      BHI RETD1
	    RTS
	
	; int UBOUNDS (value, lower, upper)
	  XDEF UBOUNDS
	  UBOUNDS:
	    CMP.L D0,D1
	      BHI.S RETD1
	    CMP.L D0,D2
	      BLS.S RETD2
	    RTS
	
	; long unsignedint(value)
	  XDEF UNSIGNEDINT
	  UNSIGNEDINT:
	    SWAP D0
	    CLR.W D0
	    SWAP D0
	    RTS
    
    #endasm
    };
  
  char letterdigit(c)
    char c;
    {
    /*
    if (inrange(c, 'a', 'z'))  return 1;
    if (inrange(c, 'A', 'Z'))  return 1;
    if (inrange(c, '0', '9'))  return 1;
    return 0;
    */
    #asm
      CMP.B #"0,D0
	BLT RETFALSE
      CMP.B #"9,D0
	BLE RETTRUE
      
      CMP.B #"A,D0
	BLT RETFALSE
      CMP.B #"Z,D0
	BLE RETTRUE
      
      CMP.B #"a,D0
	BLT RETFALSE
      CMP.B #"z,D0
	BLE RETTRUE
      BRA RETFALSE
    #endasm
    };
  
  SwapLong(ptrA, ptrB)
    long *ptrA, *ptrB;
    {
    #asm
    MOVE.L D0,A0
    MOVE.L D1,A1
    MOVE.L (A0),D2
    MOVE.L (A1),(A0)
    MOVE.L D2,(A1)
    #endasm
    };
























