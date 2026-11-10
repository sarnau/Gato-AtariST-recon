//	MacCFileio.C
//	© Copyright 1984 Consulair Corp
//	All Rights Reserved

#Options -P -I -N

/* Routines in this file:
  
  bytelength
  inblock
  linblock
  outblock
  loutblock
  readbytepos
  setbytepos
  
  */

/* Declarations */
  
  #include "MacCdefs.h"
  #include "MacCIOdefs.h"

/* Declared Here */

  int inblock();
  int outblock();
  int setbytepos();
  
  long bytelength();
  long linblock();
  long loutblock();
  long readbytepos();

/* Declared Elsewhere */
  
  extern char inchr();
  extern char outch();
  extern char readchar();
  extern char writechar();
  
  extern short channeltype[];
  
  extern int channelbuff[];
  
  extern long filelength();
  extern long getfileposition();
  
  extern struct FIB *channelvec[];

/* Code */
  
  static int asmprocs()
    {
    #asm
    
    DISKDEVICE EQU 2
    
    XREF WRITECHAR		; PRESERVES D3-D6/A3-A6
    XREF OUTCH			; PRESERVES D3-D6/A3-A6
    XREF READCHAR		; PRESERVES D3-D6/A3-A6
    XREF INCHR			; PRESERVES D3-D6/A3-A6
    XREF FILELENGTH	
    XREF GETFILEPOSITION	
    XREF SETFILEPOSITION	
    
    ;int outblock(fileno, buffer, count)
      ;int fileno, count;
      ;char *buffer;
      ;{
      ;struct FIB *fib;
      ;if ((fib = channelvec[fileno])) 
	;if (channeltype[fileno] == diskdevice
	  ;) blockout(fib, buffer, count)
	  ;;else
	    ;while (count-- != 0) 
	      ;outch(fileno, *(buffer++));
      ;};
      
      XDEF OUTBLOCK;
      OUTBLOCK:
	SWAP D2
	CLR D2
	SWAP D2

      XDEF LOUTBLOCK;	LONG COUNT
      LOUTBLOCK:
    
	LEA WRITECHAR,A3		; DISK DEVICE
	LEA OUTCH,A4			; NORMAL OUTCH
	BRA.S BLOCKIO

    ;int inblock(fileno, buffer, count)
      ;int fileno, count;
      ;char *buffer;
      ;{
      ;struct FIB *fib;
      ;if ((fib = channelvec[fileno])) 
	;/*
	;if (channeltype[fileno] == diskdevice
	  ;) blockin(fib, buffer, count)
	  ;;else
	  ;*/
	    ;while (count-- != 0) 
	      ;*(buffer++) = inchr(fileno);
      ;};
      
      XDEF INBLOCK;
      INBLOCK:
	SWAP D2
	CLR D2
	SWAP D2
	
      XDEF LINBLOCK;		LONG COUNT
      LINBLOCK:
      
	LEA READCHAR,A3		; DISK DEVICE
	LEA INCHR,A4			; NORMAL INCHR
      
      BLOCKIO:
      
	; D0 = DEVICE
	; D1 = BUFFER
	; D2.L = COUNT
	; A3 = DISK ROUTINE
	; A4 = OTHER ROUTINE
	
	LEA CHANNELVEC(A5),A1
	MOVE.L D0,D3			; FILENO
	LSL #2,D0			; FILENO *4
	MOVE.L 0(A1,D0.W),D4		; FIB
	  BEQ.S BLOCKRET		; NO SUCH FILE
	
	; ASSUME DISK DEVICE
	LEA CHANNELTYPE(A5),A1
	CMP.B #DISKDEVICE,0(A1,D3.W)	; FIB
	
	  BEQ.S BLOCK1
	
	; BY HERE, NOT DISK
	  MOVE D3,D4		; CHANNEL
	  MOVE.L A4,A3	; USE OTHER ROUTINE
	
	BLOCK1:
	  ; D1 = BUFFER ADDRESS
	  ; D2.L = COUNT;
	  ; D4 = FILENO OR FIB
	  ; A3 = ROUTINE
	  
	  MOVE.L D1,A4		; BUFFER ADDRESS
	  MOVE.L D2,D3		; COUNT
	  
	  BLOCKLP:
	    ; D3 = COUNT;
	    ; D4 = FILENO OR FIB
	    ; A3 = ROUTINE
	    ; A4 = BUFFER ADDRESS
	    SUB.L #1,D3			; COUNT -= 1
	      BLT.S BLOCKRET
	    MOVE.B (A4),D1		; CHARACTER (IN CASE WRITE)
	    MOVE.L D4,D0		; FIB OR FILENO
	    JSR (A3)
	    MOVE.B D0,(A4)+		; CHARACTER (FOR READ)
	    BRA BLOCKLP
	
	BLOCKRET:
	  RTS
    
    ;setbytepos(fileno, filepos)
      ;int fileno;
      ;long filepos;
      ;{
      ;struct FIB *fib;
      ;if ((fib = channelvec[fileno]) != 0) 
	;{
	;setfileposition(fib, filepos);
	;channelbuff[fileno] = -1;
	;};
      ;};
      module 'setbytepos'
      XDEF SETBYTEPOS
      SETBYTEPOS:
	
	LEA CHANNELBUFF(A5),A0
	ADD D0,D0
	ADD D0,A0
	MOVE #-1,(A0)
	LEA CHANNELVEC(A5),A0
	ADD D0,A0
	ADD D0,A0
	MOVE.L (A0),D0
	BSR SETFILEPOSITION
	RTS
	
    
    ;long readbytepos(fileno)
      ;int fileno;
      ;{
      ;struct FIB *fib;
      ;if ((fib = channelvec[fileno]) != 0) 
	;{
	;long pos;
	;pos = getfileposition(fib);
	;if (channelbuff[fileno] != -1)  pos += 1;
	;return(pos);
	;};
      ;return(0);
      ;};
      
      module 'readbytepos'
      XDEF READBYTEPOS
      READBYTEPOS:
	
	CLR.L D2		; OFFSET TO POS
	LEA CHANNELBUFF(A5),A0
	ADD D0,D0
	ADD D0,A0
	TST (A0)
	  BMI READB1
	MOVEQ #1,D2		; THERE IS A BYTE IN THE BUFFER
	
	READB1:
	  LEA CHANNELVEC(A5),A0
	  ADD D0,A0
	  ADD D0,A0
	  MOVE.L (A0),D0
	  MOVE.L D2,-(SP)		; SAVE OFFSET
	  BSR GETFILEPOSITION
	  ADD.L (SP)+,D0		; ADD IN OFFSET
	  RTS
    
    ;long bytelength(fileno)
      ;int fileno;
      ;{
      ;struct FIB *fib;
      ;if ((fib = channelvec[fileno]) != 0) 
	;return(filelength(fib));
      ;return(0);
      ;};
      
      module 'BYTELENGTH'
      XDEF BYTELENGTH
      BYTELENGTH:
	
	LEA CHANNELVEC(A5),A0
	LSL #2,D0
	ADD D0,A0
	MOVE.L (A0),D0		; FIB
	BSR FILELENGTH
	RTS
    
    #endasm
    };
























