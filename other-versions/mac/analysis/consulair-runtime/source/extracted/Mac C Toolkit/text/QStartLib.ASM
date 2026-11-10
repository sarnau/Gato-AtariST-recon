;	MacCLib.ASM
;	Mac C Support Library
;	© Copyright 1984 Consulair Corp
;	All Rights Reserved

; Feb 13, 1985		Fixed Sub.L for QD
; Feb 7, 1984 17:00	Fixed errors for new prologue/epilogue
; 1 NOV 84:	FIXED QD
; Sep 20, 1984 3:33 PM: ADDED QD

; Defined in this file:

  XREF QD,CatchSignal,__GetGlobals,Main
  XDEF QuickStart

; STARTUP CODE
  
  usefloat	equ	0
  usebitfields	equ	1
  
  INCLUDE M68KLIB.D
  INCLUDE MACTRAPS.D
  
  grafSize	EQU	$CE
  
  QuickStart: ; QuickStart EXECUTION HERE
	
    LINK A6,#-$24			; ALLOCATE SOME SPACE ON THE STACK
    MOVE.L A6,STACKERRLOC(A6)		; SET UP ERRLOC
    
  ; INITIALIZE GLOBAL STORAGE
  
    BSR __GETGLOBALS
    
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
    
    JSR MAIN
  
  FINISH:	
    _EXITTOSHELL
  
