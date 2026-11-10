//	MacCioprim.c
//	© Copyright 1984 Consulair Corp
//	All Rights Reserved

#Options -P -I -N M

// 18-Jun-85:  return FFFF on eof from lookch
// 13-Feb-85:  Fixed OUTCH to return c for TTY
// 21-Nov-84:  Fixed TKClose, TKFlush for Serial Devices

/* Routines in this file:
  
  closeall
  crlf
  echo
  eof
  inchr
  initio
  inlong
  inwd
  ioerror
  linblock
  lookch
  loutblock
  loutdec
  loutnum
  TKclose
  TKopen
  outblock
  outch
  outdec
  outhexbyte
  outhexlong
  outhexword
  outlong
  outnum
  outstr
  outwd
  readline
  seteof
  uinchr
  
  */

/* Declarations */
  
  
  #include "MacCdefs.h"
  #include "MacCIOdefs.h"
  
  /* Declared Here */
    
    #define windowareasize 512
    
    /* in assembler */
      int crlf();
      int outstr();
      int TKclose();
    
    char echo();
    char inchr();
    char outch();
    
    short echoflag; /* 1 if (echo on */
    short channeltype[numchannels+1];
    
    int channelbuff[numchannels+1];
    int *console;
    
    struct FIB *channelvec[numchannels+1];
  
  /* Declared Elsewhere */
    
    extern char letterdigit();
    extern char sioready();
    
    extern char insio();
    extern char *getmemz();
    extern char outchx();
    extern char readchar();
    extern char *tempMacstr();
    extern char ttychar();
    extern char writechar();
    
    
    extern short eoffile();
    
    extern int *createtty();
    extern int siostatus();
    
    extern struct FIB *openfile();

/* Code */
  
  /* Initialize I/O System */
    
    initio(window_name)
      char *window_name;
      {
      if (window_name != 0) 
	{
	/* Open Console in/out */
	console = createtty(25, 50, 450, 250,
	  tempMacstr(window_name), 0);
	};
      
      /* And initialize the channels regardless */
	channelvec[0] = consoleout;/* tty */
	channeltype[0] = serialdevice;
	channelbuff[0] = -1;
      
      initfileio();
      flushevent(-1); /* Mar 17, 1983 8:02 AM */
      };
      
  
  /* Assembly Procs */
    
    static int asmprocs()
      {
      #asm
      
      SERIALDEVICE		EQU	1
      DISKDEVICE		EQU	2
      
      MACRO SETZ		=	ORI #4,CCR|
      MACRO CLRZ		=	ANDI #$FB,CCR|
      
      XREF APLONG
      XREF APNUM
      XREF CLOSEFILE
      XREF EOFFILE
      XREF _FLUSHFILE
      XREF INSIO
      XREF OUTCHX
      XREF READCHAR		; PRESERVES D3-D6/A3-A6
      XREF SIOREADY
      XREF SIOSTATUS
      XREF TRUNCATEFILE
      XREF TTYCHAR
      XREF WRITECHAR		; PRESERVES D3-D6/A3-A6
      
      SREF doifdevice
      
      ;char lookch(channel)
	;int channel;
	;{
	;char c;
	;if (channelbuff[channel] == -1) 
	  ;{
	  ;if (channeltype[channel] != diskdevice
	    ;) c = insio(channelvec[channel])
	    ;;else return 
	      ;(channelbuff[channel] = readchar(channelvec[channel]));
	  ;channelbuff[channel] = c;
	  ;};
	  
	;return channelbuff[channel];
	;};
	
	XDEF LOOKCH
	LOOKCH:
	  ; PRESERVE D3-D6/A3-A6
	  ; RETURN A1 = ADDRESS OF CHANNELBUFF ENTRY
	  LEA CHANNELBUFF(A5),A1
	  ADD D0,A1
	  ADD D0,A1
	  TST (A1)
	    BPL.S LOOKCHRET
	  
	  ; BY HERE, CHANNELBUFF IS INVALID
	  
	    MOVE.L A1,-(SP)		; SAVE CHANNELBUFF
	    LEA READCHAR,A2
	    MOVEQ #DISKDEVICE,D2
	    BSR DOIFDEVICE
	      BEQ.S LOOKCH2
	  
	    ; (SP) = CHANNELBUFF
	    ; D0 = CHANNELVEC[CHANNEL]
	    MOVEM.L D3-D6/A3-A6,-(SP)
	    BSR INSIO
	    MOVEM.L (SP)+,D3-D6/A3-A6
	    AND #$FF,D0		; MASK OFF UPPER PART OF CHARACTER
	  		; moved from after lookch2 18-Jun-85
	  LOOKCH2:
	    ; (SP) = CHANNELBUFF
	    ; D0 = CHAR
	    MOVE.L (SP)+,A1		; CHANNELBUFF
	    MOVE D0,(A1)		; AND STORE IT IN CHANNELBUFF
	    RTS
	  
	  LOOKCHRET:
	    ; A1 = ADDRESS OF CHANNELBUFF
	    MOVE (A1),D0
	    RTS
      
      ;char inchr(channel)
	;int channel;
	;{
	;char c;
	
	;if (channelbuff[channel] == -1
	  ;)
	    ;{
	    ;if (channeltype[channel] == diskdevice
	      ;) return  (readchar(channelvec[channel]));
	    ;c = lookch(channel);
	    ;channelbuff[channel] = -1;
	    ;return c;
	    ;}
	  ;;else 
	    ;{
	    ;char c;
	    ;c = channelbuff[channel];  
	    ;channelbuff[channel] = -1; 
	    ;return c;
	    ;};
	;};
	
	XDEF INCHR
	XDEF INCHR_INT
	INCHR:
	INCHR_INT:
	
	  ; PRESERVE D3-D6/A3-A6
	  LEA CHANNELBUFF(A5),A1
	  ADD D0,A1
	  ADD D0,A1
	  TST (A1)
	    BPL.S INCHR1
	  
	  ; BY HERE, CHANNELBUFF IS INVALID
	  
	    BSR LOOKCH
	  
	  INCHR1:
	    ; A1 = ADDRESS OF CHANNELBUFF
	    MOVE (A1),D0
	    MOVE #-1,(A1)
	    RTS
      
      ;int inwd(channel)
	;int channel;
	;{
	;int i, value;
	;value = (int)inchr(channel) << 8;
	;return value | (int)inchr(channel);
	;};
	MODULE 'Inwd'
	XDEF INWD
	INWD:
	
	  ; PRESERVE D4-D6/A3-A7
	  
	  MOVE D0,D3		; SAVE CHANNEL
	  BSR INCHR
	  LSL #8,D0		; MOVE BYTE TO LEFT HALF OF WORD
	  EXG D0,D3		; SAVE BYTE, RESTORE CHANNEL
	  BSR INCHR
	  OR D3,D0		; AND OR IN PREVIOUS BYTE
	  RTS
      
      ;long inlong(channel)
	;int channel;
	;{
	;};
	Module 'InLong'
	XDEF INLONG
	INLONG:
	  
	  ; PRESERVE D5-D6/A3-A7
	  
	  MOVE D0,D4		; SAVE CHANNEL
	  BSR INWD
	  EXG D0,D4		; SAVE HIGH ORDER WORD, RESTORE CHANNEL
	  BSR INWD
	  SWAP D0		; REVERSE HALVES
	  MOVE D4,D0		; HIGH ORDER WORD
	  SWAP D0		; MAKE IT BACK RIGHT
	  RTS
      
      ;char uinchr(channel)
	;int channel;
	;{
	;char c;
	;c = inchr(channel) & 127;
	;if (inrange(c, 'a', 'z')) 
	  ;return c-('a'-'A');
	;return c;
	;};
	Module 'UInchr'
	XDEF UINCHR
	UINCHR:
	
	  BSR INCHR
	  AND #$7F,D0
	  CMP #"a,D0
	    BLT UINCHRET
	  CMP #"z,D0
	    BGT UINCHRET
	  SUB #"a-"A,D0
	  
	  UINCHRET:
	    RTS
	
      
      ;char outch(channel, c)
	;int channel;
	;char c;
	;{
	;struct FIB *fib;
	;if (channel == tty
	  ;) ttychar(c)
	  ;;else
	    ;if ((fib = channelvec[channel]) != 0) 
	      ;{
	      ;if (channeltype[channel] == diskdevice) 
		;return writechar(fib, c);
	      ;outchx(fib, c);
	      ;};
	;return(c);
	;};
	
	Module 'outch'
	XDEF OUTCH
	OUTCH:
	
	  ; PRESERVE D3-D6/A3-A6
	  
	  TST D0
	    BEQ.S OUTTTY
	  LEA WRITECHAR,A2
	  MOVEQ #DISKDEVICE,D2
	  BSR DOIFDEVICE
	    BEQ.S OUTCHRET1
	  
	  ; DEVICE WASN'T DISK OR FIB = 0
	    ; D0 = FIB
	    ; D1 = CHARACTER
	    TST.L D0
	      BNE OUTCH2
	    ; D1 = CHARACTER
	    MOVE.B D1,D0
	    RTS
	  
	  OUTCH2:
	    ; D0 = FIB, D1 = CHARACTER
	    MOVEM.L D3-D6/A3-A6,-(SP)
	    BSR OUTCHX
	  
	  OUTCHRET:
	    MOVEM.L (SP)+,D3-D6/A3-A6
	  OUTCHRET1:
	    RTS
	  
	  OUTTTY:
	    ; D1 = CHARACTER
	    MOVEM.L D3-D6/A3-A6,-(SP)
	    MOVE.B D1,D0
	    MOVE D0,-(SP)		; SAVE CHAR
	    BSR TTYCHAR
	    MOVE (SP)+,D0		; RESTORE CHAR
	    BRA.S OUTCHRET
      
      ;int outwd(channel, value)
	;int channel, value;
	;{
	;outch(channel, value >> 8);
	;outch(channel, value);
	;};
	Module 'outwd'
	XDEF OUTWD
	OUTWD:
	
	  ; PRESERVE D5-D6/A3-A7
	  MOVE D0,D4		; SAVE CHANNEL
	  MOVE D1,D3		; SAVE VALUE
	  LSR #8,D1
	  BSR OUTCH
	  
	  MOVE D4,D0		; CHANNEL
	  MOVE D3,D1		; VALUE
	  BSR OUTCH
	  RTS
	  
      ;long outlong(channel, value)
	;int channel;
	;long value;
	;{
	;outwd(channel, value >> 16);
	;outwd(channel, value);
	;};
	
      Module 'outlong'
	XDEF OUTLONG
	OUTLONG:
	
	  ; PRESERVE D5-D6/A3-A7
	  MOVE.L D1,-(SP)		; SAVE VALUE
	  MOVE D0,-(SP)		; SAVE CHANNEL
	  MOVE D1,-(SP)		; AND LOW ORDER VALUE
	  SWAP D1
	  BSR OUTWD
	  MOVE (SP)+,D1		; AND LOW ORDER VALUE
	  MOVE (SP)+,D0		; CHANNEL
	  BSR OUTWD
	  MOVE.L (SP)+,D0		; VALUE
	  RTS

      ;outstr(channel, ptr)
	;int channel;
	;char ptr[];
	;{
	;char c;
	;int k;
	;k=0;
	;while ((c = ptr[k++]) != 0)  outch(channel, c);
	;};
	
	Module 'outstr'
	XDEF OUTSTR
	OUTSTR:
	
	  MOVE D0,D3		; CHANNEL
	  MOVE.L D1,A3		; PTR
	  OUTSTRLP:
	    MOVE.B (A3)+,D1
	      BEQ.S OUTSTRDONE
	    MOVE D3,D0		;CHANNEL
	    BSR OUTCH
	    BRA OUTSTRLP
	  
	  OUTSTRDONE:
	    RTS
      
      ;crlf(channel)
	;int channel;
	;{
	;outstr(channel, "\r");
	;};
	
	Module 'crlf'
	XDEF CRLF
	CRLF:
	  
	  MOVE #$0D,D1		; CRLF
	  BSR OUTCH
	  RTS
      
      ;outdec(channel, number)
	;int channel, number;
	;{
	;outnum(channel, number, -10);
	;};
	
        Module 'outdec'
	XDEF OUTDEC
	OUTDEC:
	  
	  MOVE #-10,D2		; RADIX
	  ;BRA.S OUTNUM
      
      ; *** FALL THROUGH ***
      ;outnum(channel, value, radix)
	;int channel, radix;
	;int value;
	;{
	;char charbuff[10];
	;charbuff[0] = 0;
	;apneu(charbuff,value,radix);
	;outstr(channel, charbuff);
	;};
	
	XDEF OUTNUM
	OUTNUM:
	  
	  LEA APNUM,A2
	
	OUTCOMMON:
	  ; D0 = CHANNEL
	  ; D1 = VALUE
	  ; D2 = RADIX
	  ; A2 = APPEND NUMBER ROUTINE
	  
	  LINK A6,#-36		; SPACE FOR STRING
	  MOVE.W D0,34(SP)	; SAVE CHANNEL
	  CLR.B (SP)		; SET LENGTH TO 0
	  MOVE.L SP,D0		; ADDRESS OF STRING
	  JSR (A2)		; CALL THE ROUTINE
	  MOVE.L SP,D1		; ADDRESS OF STRING
	  MOVE.W 34(SP),D0	; CHANNEL
	  BSR OUTSTR		; PRINT IT
	  UNLK A6		; RESTORE THE STACK
	  RTS
	
      
      ;loutdec(channel, number)
	;int channel;
	;long number;
	;{
	;outnum(channel, number, -10);
	;};
	
	XDEF LOUTDEC
	LOUTDEC:
	  
	  MOVE #-10,D2		; RADIX
	  ;BRA.S OUTLONG
      
      ; #### FALL THROUGH ####
      ;loutnum(channel, value, radix)
	;int channel, radix;
	;long value;
	;{
	;char charbuff[33];
	;charbuff[0] = 0;
	;aplong(charbuff, value, radix);
	;outstr(channel, charbuff);
	;};
	
	XDEF LOUTNUM
	LOUTNUM:
	  
	  LEA APLONG,A2
	  BRA OUTCOMMON
      
      ;outhexlong(channel, value)
	;int channel;
	;long value;
	;{
	;outhexword(channel, value >> 16)
	;outhexword(channel, value)
	;};
	
	module 'outHexLong'
	XDEF OUTHEXLONG
	OUTHEXLONG:
	
	  ; PRESERVE D6/A3-A7
	  
	  MOVE D1,D5
	  SWAP D1
	  BSR OUTHEXWORD
	  MOVE D5,D1
	  ;BSR OUTHEXWORD
	  ;RTS
      
      ; #### FALL THROUGH ####
      ;outhexword(channel, value)
	;int channel;
	;int value;
	;{
	;outhexbyte(channel, value>>8)
	;outhexbyte(channel, value)
	;};
	
	XDEF OUTHEXWORD
	OUTHEXWORD:
	
	  ; PRESERVE D0,D5-D6/A3-A7
	  
	  MOVE D1,D4
	  LSR #8,D1
	  BSR.S OUTHEXBYTE
	  MOVE D4,D1
	  ;BSR.S OUTHEXBYTE
	  ;RTS
      
      ; #### FALL THROUGH ####
      ;outhexbyte(channel, byte)
	;int channel;
	;short byte;
	;{
	;outnum(channel, (byte >> 4) & 0xF, 16);
	;outnum(channel, byte & 0xF, 16);
	;};
	
	XDEF OUTHEXBYTE
	OUTHEXBYTE:
	
	  ; PRESERVE D0,D4-D6/A3-A7
	  
	  MOVE D1,D3
	  LSR #4,D1
	  BSR.S OUTHEXNIBBLE
	  MOVE D3,D1
	  ;BSR.S OUTHEXNIBBLE
	  ;RTS
	
	; #### FALL THROUGH ####
	OUTHEXNIBBLE:
	  
	  ; PRESERVE D0,D3-D6/A3-A7
	  LEA HEXBYTES,A0
	  AND #$F,D1
	  ADD D1,A0
	  MOVE.B (A0),D1
	  MOVE.W D0,-(SP)
	  JSR OUTCH
	RESTORED0:
	  MOVE (SP)+,D0
	  RTS
	  
	  HEXBYTES: DC.B '0123456789ABCDEF'
      
      ;int seteof(channel)
	;int channel;
	;{
	;if (channelvec[channel] != 0) 
	  ;{
	  ;if (channeltype[channel] == diskdevice)  
	    ;truncatefile(channelvec[channel]);
	  ;};
	;return(channel);
	;};
	Module 'Seteof'
	XDEF SETEOF
	SETEOF:
	  MOVE.W D0,-(SP) 		; SAVE CHANNEL
	  LEA TRUNCATEFILE,A2
	  MOVEQ.L #DISKDEVICE,D2
	  BSR.S DOIFDEVICE
	  
	  MOVE.W (SP)+,D0		; RESTORE CHANNEL
	  RTS
	
	module 'doIfDevice'
	DOIFDEVICE:
	  ; D0 = CHANNEL
	  ; D1 = OPTIONAL PARM
	  ; D2 = DEVICE
	  ; A2 = ROUTINE
	  
	  ; IF DEVICE, THEN RETURN ZFLAG = TRUE, AND
	    ; D0 = RESULT (IF ANY)
	    ; A1 = ADDRESS OF CHANNELVEC[CHANNEL]
	  ; IF NOT, RETURN ZFLAG = FALSE, AND
	    ; D0 = CHANNELVEC[CHANNEL]
	    ; D1 = OPTIONAL PARM
	    ; A0 = ADDRESS OF CHANNELTYPE[CHANNEL]
	    ; A1 = ADDRESS OF CHANNELVEC[CHANNEL]
	    ; A2 = ROUTINE
	  
	  LEA CHANNELTYPE(A5),A0
	  ADD D0,A0
	  LEA CHANNELVEC(A5),A1
	  LSL #2,D0
	  ADD D0,A1
	  MOVE.L (A1),D0		; CHANNELVEC[CHANNEL]
	    BEQ.S DOIFRET
	  CMP.B (A0),D2
	    BNE.S DOIFRET
	  
	  ; D0 = CHANNELVEC[CHANNEL]
	    
	    MOVE.L A1,-(SP)
	    JSR (A2)
	    MOVE.L (SP)+,A1
	    SETZ
	    RTS
	  
	  DOIFRET:
	    CLRZ
	    RTS
      
      ;TKclose(channel)
	;int channel;
	;{
	;if (channelvec[channel] != 0) 
	  ;{
	  ;if (channeltype[channel] == diskdevice)  
	    ;closefile(channelvec[channel]);
	  ;channelvec[channel] = 0;
	  ;};
	;return (0);
	;};
	
	module 'TKClose'
	XDEF TKCLOSE
	TKCLOSE:
	  LEA CLOSEFILE,A2
	  MOVEQ.L #DISKDEVICE,D2
	  BSR DOIFDEVICE
	   ;  BNE CLOSERET
	  CLR.L (A1)
	
	CLOSERET:
	  CLR.L D0
	  RTS
      
      ;TKflush(channel)
	;int channel;
	;{
	;if (channelvec[channel] != 0) 
	  ;{
	  ;if (channeltype[channel] == diskdevice)  
	    ;_flushfile(channelvec[channel]);
	  ;};
	;return (0);
	;};
	
	module 'TKFlush'
	XDEF TKflush
	TKflush:
	  LEA _FLUSHFILE,A2
	  MOVEQ.L #DISKDEVICE,D2
	  BSR DOIFDEVICE
	    ; BNE CLOSERET
	  ; CLR.L (A1)
	  CLR.L D0
	  RTS
      
      ;char eof(channel)
	;int channel;
	;{
	;if (channelbuff[channel] != -1)  return (0);
	;if (channeltype[channel] == diskdevice
	  ;)  return eoffile(channelvec[channel])
	  ;;else return !sioready(channelvec[channel]);
	;};
	;return (0);
	;};
	
	module 'eof'
	XDEF EOF
	EOF:
	  LEA CHANNELBUFF(A5),A0
	  ADD D0,A0
	  ADD D0,A0
	  TST (A0)
	    BPL.S EOFFALSE
	  LEA EOFFILE,A2
	  MOVEQ.L #DISKDEVICE,D2
	  BSR DOIFDEVICE
	    BEQ.S EOFRET
	  BSR SIOREADY
	  TST.B D0
	  SEQ D0
	  RTS
	  
	  EOFFALSE:
	    CLR.L D0
	  EOFRET:
	    RTS
      
      ;int ioerror(channel)
	;int channel;
	;{
	;/* ALSO CALLED AS char *ioerror() -- RETURNS ADDR OF IOPARM */
	
	;if (channeltype[channel] == serialdevice) 
	  ;return(siostatus(channelvec[channel]));
	;return(0);
	;};
	
	module 'Ioerror'
	XDEF IOERROR
	IOERROR:
	
	  LEA SIOSTATUS,A2
	  MOVEQ.L #SERIALDEVICE,D2
	  BSR DOIFDEVICE
	    BEQ.S IOERRORRET
	  CLR.L D0
	IOERRORRET:
	  MOVE.L D0,A0
	  RTS
      
      #endasm
      };
  
  /* File open, close, and status */
    
    long TKopen(devicetype, filename, dir)
      int devicetype;
      char *filename;
      long dir;
      {
      int i;
      i = 0;
      while (++i <= numchannels) 
	if (channelvec[i] == 0)  break;
      if (i > numchannels)  return 0;
      switch ( devicetype )
	{
	case serialdevice: /* filename is device  */
	  {
	  struct FCB fcb;
	  switch ( (int)filename )
	    {
	    case sioAin:
	      {
	      OSopen(&fcb, ".Ain", 1, 0);
	      initsio(sioActl, dir);
	      break;
	      };
	    case sioAout:
	      {
	      OSopen(&fcb, ".Aout", 2, 0);
	      initsio(sioActl, dir);
	      break;
	      };
	    case sioBin:
	      {
	      OSopen(&fcb, ".Bin", 1, 0);
	      initsio(sioBctl, dir);
	      break;
	      };
	    case sioBout:
	      {
	      OSopen(&fcb, ".Bout", 2, 0);
	      initsio(sioBctl, dir);
	      break;
	      };
	    default: return(0);
	    };
	    
	  channelvec[i] = (struct FIB *)filename;
	  break;
	  };
	case diskdevice:
	  {
	  if ((channelvec[i] = openfile(filename, dir)) == 0)  
	    return 0;
	  break;
	  };
	default: return(0); /* unknown device */
	};
      channeltype[i] = devicetype;
      channelbuff[i] = -1;
      return i;
      };
	  
    closeall()
      {
      int i;
      i = 0;
      while (++i <= numchannels) 
	if (channelvec[i] != 0) 
	  if (channeltype[i] == diskdevice) 
	    TKclose(i);
      };  
  
  /* Input */
    
    char *readline(channel, buff, size) 
      int channel;
      char *buff;
      short size;
      
      {
      int saveecho;
      saveecho = echoflag;
      char c;
      echoflag = 0;
      int k;
      k=0;
      
      while (1) 
	{
	if (channel != tty) if (eof(channel)) break;
	if ((c=inchr(channel)) == eol) break;
	if (channel == tty) 
	  switch ( c )
	    {
	    case 24: /* CTL-X -- delete line */
	      {
	      outch(tty, '_');
	      crlf(tty);
	      k = c = 0;
	      break;
	      };
	    
	    case 18: /* CTL-R -- Re-Type line */
	      {
	      crlf(tty);
	      buff[k]=0;
	      outstr(tty, buff);
	      c = 0;
	      break;
	      };
	    case DEL: /* DEL */
	    case BS: /* BC */
	      {
	      if (k > 0) 
		{
		backuptty(buff[--k]);
		/*
		outch(tty, BS);
		outch(tty, SPACE);
		outch(tty, BS);
		k-=1;
		*/
		};
	      c = 0;
	      break;
	      };
	    default:
	      {
	      echo(tty, c);
	      break;
	      };
	    };
	  
	  if (c) 
	    if (k != size)  
	      buff[k++]=c;
	  };
	  
      buff[k]=0;
      echoflag = saveecho;
      return buff;
      };
      
  
  /* Output */
    
    char echo(channel, c)
      int channel;
      char c;
      {
      if ((c == eol))
	 crlf(channel);
	else 
	  if (c >= SPACE)
	     outch(channel, c);
	    else 
	      {
	      outch(channel, '^');
	      outch(channel, c + 64);
	      };
      return c;
      };





