// FloatConv.c
// Floating Point Conversions
// © Copyright 1985, Consulair Corp, all rights reserved

/* This file defines

	str2dec
	dec2str
	num2dec
	
    It is independent of any other file (save those which are included)
*/
    
// Oct 21, 1985	Fixed argument passed to dec2str

#include "saneTypes.h"

#Options M

 // Formatting and Conversions
  
  void num2dec(f, x, d)
    decform *f;
    extended x;
    decimal *d;
    {
    #asm
    move.l 4(SP),-(SP)		; format
    pea 8+4(sp)			; source
    move.l 18+8(SP),-(SP)	; dest
    move #$000B,-(SP)		; fx2dec
    dc.w $A9EB			; pack4
    #endasm
    }
    
  /* moved to sanelib for compatibility
  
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
     */
     
  void Str2Dec(str, indexptr, resultptr, validptr)
    char *str;
    short *indexptr;
    decimal *resultptr;
    short *validptr;
    {
    #asm
    xref cstr2dec
    move.l d3,-(sp)			; save validptr
    move.l d0,-(sp)			;str
    move.l d1,-(sp)			;indexptr
    move.l d2,-(sp)			;resultptr
    move.l d3,-(sp)			;validptr
    jsr CStr2Dec
    move.l (sp)+,a0			; pointer to valid ptr
    clr d0
    move.b (a0),d0			; its returned as a byte
    move d0,(a0)			; but it wants to be a word
    rts
    
;    INCLUDE STR2DEC.ASM   Can't release sources for this file
			 ; str2dec.rel is on Auxilliary disk if you need
			 ; to recompile this file, just remove this include
			 ; and link with str2dec.rel
    #endasm
    }
    
void dec2str(f, d, s)
  decform *f;
  decimal *d;
  char *s;
  {
  #asm
    xref ptocstr
    xref Pdec2str
    move.l d2,-(sp)		; save str
    move.l d0,a0
    move.l (a0),-(sp)		; needs value of decform, not address
    move.l d1,-(sp)
    move.l d2,-(sp)
    jsr Pdec2str
    move.l (sp)+,D0		; str
    jsr ptocstr
    rts
;    INCLUDE DEC2STR.ASM   Can't release sources for this file
		       ; dec2str.rel is on Auxilliary disk if you need
		       ; to recompile this file, just remove this include
		       ; and link with dec2str.rel

  #endasm
  }
  