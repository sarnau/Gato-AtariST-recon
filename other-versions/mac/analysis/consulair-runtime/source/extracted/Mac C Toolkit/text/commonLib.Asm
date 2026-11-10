;	MacCLib.ASM
;	Mac C Support Library
;	© Copyright 1984 Consulair Corp
;	All Rights Reserved

; Feb 18, 1986	Fix for 68020
; Dec 18, 1985	Added arg to PBCALLS for HFS
; Feb 13, 1985	Fixed Sub.L for QD
; Feb  7, 1984  Fixed errors for new prologue/epilogue
; Nov  1, 1984 	FIXED QD
; Sep 20, 1984  ADDED QD

  usefloat	equ	0
  usebitfields	equ	1

Include MacTraps.d
Include M68KLib.d

; Defined in this file:

  XDEF CtoPStr	; In place conversion of C to Pascal string
  XDEF PtoCStr	; In place conversion of Pascal to C string
  XDEF pbCall	; Parameter Block Call Routine
  
  SModule 'Global'
  
  XDEF QD
  
  QD: DS.L 1	; GLOBAL QUICKDRAW VARIABLE
  
  INCLUDE INITGLOBALS.ASM

; SIGNALS AND ERRORS

  SModule 'Signals'
  XDEF CatchSignal
  CatchSignal:
    ; save return loc and stack pointer in previous stack header
    MOVE.L (A7)+,A1
    MOVE.L A7,STACKERRSP(A6)		; STACK POINTER BEFORE CALL
    MOVE.L A1,STACKERRLOC(A6)	; RETURN LOCATION
    CLR.L D0
    MOVE.L D0,A0
    JMP (A1)
  
  XDEF localSignal
  
  XDEF Signal
  Signal:
    
    FINDSTACK:
      
      UNLK A6			; UNWIND STACK ONE FRAME
  localSignal:
      MOVE.L STACKERRLOC(A6),A4	; ERROR LOC
      CMPA.L A6,A4
	BEQ FINDSTACK		; NONE SPECIFIED
    
    GOTERRSTACK: 			; A4 = RET LOC, A6 IS RIGHT
      MOVE.L STACKERRSP(A6),SP
      MOVE.L D0,A0			; MOVE ERRORCODE TO A0
      JMP (A4)			; GO TO CODE

; MATH ROUTINES
  
  SModule 'Math'
  INCLUDE MATH.ASM

; BIT FIELD ROUTINES

  SModule 'BitFields'
  INCLUDE BITLIB.ASM

; String Utilities
  SModule 'PascalStrings'
  CtoPStr:
    ; D0 = address of C string
    ; return A0 = address of Pascal string
      MOVE.L D0,A0
    
    ; Find end of string
      @1:
	TST.B (A0)+
	BNE.S @1
    
    ; and get length
      
      MOVE.L A0,A1
      SUB #1,A0
      SUB.L A0,D0
	BGE.S @3			; 0 LENGTH
      NEG D0
      MOVE D0,D1			; LENGTH
    
    ; move string
      @2:
	MOVE.B -(A0),-(A1)
	SUB #1,D1
	BGT @2
    @3:
      MOVE.B D0,(A0)			; COUNT
      ; A0 = address of string
    RTS
  
  PtoCStr:
    ; D0 = address of string
      MOVE.L D0,A0			; SOURCE
      MOVE.L D0,A1			; DEST
      CLR.L D1
      MOVE.B (A0)+,D1			; COUNT
	BEQ.S @2
    
      SUB #1,D1
      @1:
	MOVE.B (A0)+,(A1)+
	DBRA D1,@1
      CLR.B (A1)			; TERMINATING NULL BYTE
    @2:
      MOVE.L D0,A0			; A0 _ address of string
    RTS

; pb Call
  SModule 'PBCalls'
  pbCall:
    ; D0 = PARM BLOCK
    ; D1 = ASYNCH FLAG
    ; D2 = TRAP
    TST.B D1			; ASYNCH CALL?
      BEQ.S @1
    OR #$400,D2
  @1:
    LEA @2,A0
    MOVE D2,(A0)
    MOVE.L D0,A0		; PARAM BLOCK
    MOVE.W D3,D0		; ARG FOR HFS
    NOP				; FLUSH CACHE FOR 68020
    NOP				; FLUSH CACHE FOR 68020
    NOP				; FLUSH CACHE FOR 68020
    NOP				; FLUSH CACHE FOR 68020
  @2:
    DC.W 0			; TRAP GOES HERE
    RTS








      
    
    
