;	STDCLib.ASM
;	Mac C Support Library
;	© Copyright 1984 Consulair Corp
;	All Rights Reserved

; 13-Feb-85		Fixed SUB.L for QD
; 1-NOV-84:  FIXED QD
; Sep 20, 1984 1:33 PM: ADDED QD
; Nov 11, 1984:  Added altStart

; Defined in this file:

  XDEF ALTSTART
  XREF CatchSignal
  XREF CtoPStr	; In place conversion of C to Pascal string
  XDEF FINISH
  XREF localSignal
  XREF pbCall	; Parameter Block Call Routine
  XREF PtoCStr	; In place conversion of Pascal to C string
  XREF QD
  XDEF START
  XREF Signal
  XREF __GetGlobals

; STARTUP CODE
  
  XREF INITIO
  XREF MAIN
  
  INCLUDE MACTRAPS.D
  
  grafSize		EQU	$CE
  
  
  START: ; START EXECUTION HERE
    
    LEA 'Mac C TTY Window',A0
    
 STARTCOMMON:
   
    LINK A6,#-$24			; ALLOCATE SOME SPACE ON THE STACK
    MOVE.L A6,STACKERRLOC(A6)		; SET UP ERRLOC
    MOVE.L A0,-(SP)		; SAVE WINDOW TITLE
  
  ; INITIALIZE GLOBALS
  
    BSR __GetGlobals
  
  ; ALLOCATE SPACE FOR QUICKDRAW POINTER
    
    MOVE.L A5,D0
    SUB.L #4,D0
    MOVE.L D0,-(SP)
    SUB.L #(grafSize-4),D0
    MOVE.L D0,QD(A5)
    
    _INITGRAF
    _INITFONTS
    _INITWINDOWS
    
    
    JSR CatchSignal
    TST.L D0
      BNE.S FINISH
    
    MOVE.L (SP)+,D0
    JSR INITIO
    
    JSR MAIN
  
  FINISH:	
	_EXITTOSHELL
	
  ALTSTART:
    SUB.L A0,A0
    BRA.S STARTCOMMON
    
