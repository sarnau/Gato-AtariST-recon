;	STDMEM.ASM
;	© Copyright 1984 Consulair Corp
;	All Rights Reserved

; MEMORY LIBRARY FUNCTIONS

; Routines in this file:
  
  ; calloc
  ; free
  ; malloc

; CODE
  
  
  ;char *malloc(size)
    
    XDEF MALLOC
    MALLOC:
      CMP.L $108,D0		; MEMTOP
	BHI.S @1		; INVALID SIZE
      _NEWPTR
      RTS
    
    @1:
      SUB.L A0,A0
      RTS
  
  ;char *calloc(nelem, elsize)
    
    XDEF CALLOC
    CALLOC:
      SUB.L A0,A0
      MULU.L D1,D0
	BLE.S @1
      ADD.L #1,D0
      BCLR #0,D0
      MOVE.L D0,-(SP)
      BSR MALLOC
      MOVE.L (SP)+,D1
      MOVE.L A0,D7
	BEQ.S @1
    
      MOVE.L A0,D0
      BSR __CLEARL
    @1:
      RTS
    
    XDEF __CLEARL
    __CLEARL:
      ; PRESERVE A0
      ; D1 = COUNT
      MOVE.L D0,A1
      @1:
	CLR.B (A1)+
	SUB.L #1,D1
	BGT @1
      RTS
  
  ;char *free(ptr)
    
    XDEF FREE
    FREE:
      MOVE.L D0,A0
      _DISPOSPTR
      SUB.L A0,A0
      RTS
  
  




