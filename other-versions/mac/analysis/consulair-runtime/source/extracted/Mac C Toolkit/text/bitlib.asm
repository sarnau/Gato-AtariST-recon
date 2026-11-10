; bitlib.asm
; copyright 1985 consulair corp
; contains bit extraction routines for Mac c runtime

xdef _getbits
  _getbits: ; A0 = address, D0 = [bit address, field width]
    ; 0 <= bit address < 32
    ; 0 < field width <= 32
    
    ; bits are numbered left to right, 0 to 31
    movem.l a0/d1,-(sp)
    move d0,d7		; save info
    lsr #8,d0		; get address
    move d0,d1		; save address in d0
    lsr #3,d0		; turn it into a byte address
    add d0,a0		; add to memory address
    and #7,d1
    add.b d1,d7		; normalize to left side of byte
    clr.l d0		; clear accumulator
    move.b (a0)+,d0	; get first byte
    and.b masktb(d1),d0	; mask off unwanted bits to left
    bra.s @3
  @1:
    move.b (a0)+,d0	; get next byte
  @3:
    sub.b #8,d7		; width exhausted?
      ble.s @2
    lsl.l #8,d0		; shift byte left, and get next
    bra.s @1
  
  @2: ; result is in d1 -- we need to shift and mask
    neg d7		; number of bits to shift
    lsr.l d7,d0
    movem.l (sp)+,a0/d1
    rts
  
  masktb: 
    dc.b $ff
    dc.b $7f
    dc.b $3f
    dc.b $1f
    dc.b $f
    dc.b $7
    dc.b $3
    dc.b $1

xdef _setbits

  _setbits: ; a0 = address, d0 = value, d7 = [bit address, field width]
  
    ; 0 <= bit address < 32
    ; 0 < field width <= 32
    
    movem.l a0/d0-d5,-(sp)
    ; d2 _ bit address
      clr.l d2
      move d7,d2
      lsr #8,d2
      ext d7
    
    ; d3 _ bit address + width
      move.l d2,d3
      add d7,d3
    
    ; d5 = width % 8
      move d7,d5
      and #7,d5
    
    ; d1 _ mask
      clr.l d1
      move.b masktb1(d5),d1
      move d7,d4
    @1:
      sub #8,d4
	ble.s @2
      lsl.l #8,d1
      not.b d1
      bra @1
    @2:
    
    ; shift mask and data into proper position
      
      move d3,d4
      sub #8,d4
      neg d4
      and #7,d4
	beq.s @5
      lsl.l d4,d0
      lsl.l d4,d1
    @5:
    
    ; d0 _ d0 & mask
    ; mask _ ~mask
      
      and.l d1,d0
      not.l d1
    
    ; a0 _ address of last byte
      move d3,d4
      sub #1,d4
	blt.s @4
      lsr #3,d4
      add d4,a0
    
    ; now do mask and move
      @3:
	move.b (a0),d2
	and.b d1,d2
	or.b d0,d2
	move.b d2,(a0)
	sub #8,d3
	  ble.s @4
	sub #1,a0
	lsr.l #8,d0
	lsr.l #8,d1
	bra @3
      @4:
    
    movem.l (sp)+,a0/d0-d5
    rts
  
  masktb1: 
    DC.B $FF
    DC.B $1
    DC.B $3
    DC.B $7
    DC.B $F
    DC.B $1F
    DC.B $3F
    DC.B $7F




