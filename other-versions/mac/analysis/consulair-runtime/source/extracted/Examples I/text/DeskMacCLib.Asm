;****************************************************************
;*								*
;*			MacCLib.ASM				*
;*		    Mac C Support Library			*
;*								*
;*		Copyright 1984 Consulair Corporation		*
;*		    All Rights Reserved				*
;*								*
;****************************************************************

; 28-Jun-85:		Fixed up for Mac C 2.0
; 27-Nov-84:		Make Signal use A1 instead of A4
; 1 NOV 84:		FIXED QD
; Sep 20, 1984 3:33 PM: ADDED QD

	useFloat	equ	0
	useBitFields	equ	1

; Defined in this file:

  XDEF CtoPStr	; In place conversion of C to Pascal string
  XDEF PtoCStr	; In place conversion of Pascal to C string
  XDEF pbCall	; Parameter Block Call Routine
  XDEF QD
  XDEF START
  ; MULS, MULU, DIVS, DIVU, MODS, MODU

; STARTUP CODE
  
  XREF MAIN
  
  INCLUDE M68KLIB.D
  INCLUDE MACTRAPS.D
  
  grafSize	EQU	$CE
  
  START: ; START EXECUTION HERE
	
    CLR.L -(SP)			; ERRLOC
    LINK A6,#-$20			; ALLOCATE SOME SPACE ON THE STACK
  
  ; INITIALIZE GLOBAL STORAGE
  
    BSR.S __GETGLOBALS
    
  ; ALLOCATE SPACE FOR QUICKDRAW POINTER
    
    MOVE.L A5,D0
    SUB.L #4,D0
    MOVE.L D0,-(SP)
    SUB #(grafSize-4),D0
    MOVE.L D0,QD(A5)
    
    _INITGRAF
    _INITFONTS
    _INITWINDOWS
    
    JSR CatchSignal
    TST.L D0
      BNE.S FINISH
    
    JSR MAIN
  
  FINISH:	
    _EXITTOSHELL
  
  QD: DS.L 1			; GLOBAL QUICKDRAW VARIABLE
  
  INCLUDE INITGLOBALS.ASM

; SIGNALS AND ERRORS
  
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
      MOVE.L STACKERRLOC(A6),A1	; ERROR LOC
      CMPA.L #0,A1
	BEQ FINDSTACK		; NONE SPECIFIED
    
    GOTERRSTACK: 			; A1 = RET LOC, A6 IS RIGHT
      MOVE.L STACKERRSP(A6),SP
      MOVE.L D0,A0			; MOVE ERRORCODE TO A0
      JMP (A1)			; GO TO CODE

; MATH ROUTINES
  
  INCLUDE MATH.ASM
  
; bit fields

	Include Bitlib.asm
	
; String Utilities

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
    MOVE.L D0,A0			; PARAM BLOCK
  @2:
    DC.W 0			; TRAP GOES HERE
    RTS








      
    
    
