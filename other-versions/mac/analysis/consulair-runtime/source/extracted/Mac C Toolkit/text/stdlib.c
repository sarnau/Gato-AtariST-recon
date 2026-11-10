//	STDLIB.C
//	© Copyright 1984, 1985 Consulair Corp
//	All Rights Reserved

#Options -P +I -N -A

#define useFloat

#ifndef useFloat
  #Options Z
  #endif

// This file contains the definitions of the Standard C Library

// Mar 3, 1986	Fixed bug in %*s for scanf
// Sept 27, 1985	Added %p for printf, scanf
// Nov 19, 1984:  Fixed bug in fscanf for %s, sensing EOF

  #define ERROR -1
  #define EOF -1
  #define NULL 0
  #define MAXLINE 255
  #define FILE int
  #define STREAM int

// Declarations from this file
  
  char *fgets();
  char *puts();
  char *fputs();
  
  char isalpha();
  char isupper();
  char islower();
  char isdigit();
  char isspace();
  char toupper();
  char tolower();
  
  int fgetc();
  int getchar();
  int fputc();
  static int printfCount;
  static int printfGuts();
  int putchar();
  static int scanfGuts();
  int ungetc();
  
  int sscanf(...);
  
  static char currc();
  static char currcInc();
  static char nextc();
  static char deblank();
  static char testc();
  static char emitC();
  static short digitValue();
  static int scanValue();
  
  int stdin;
  int stderr;
  int stdout;
  
  long maskbits();
    
// Declarations used elsewhere
  
  extern char eof();
  extern char inchr();
  extern char outch();
  extern char *outstr();
  extern char *readline();

// Code
  
  static int asmprocs()
    {
    #asm
    
    XREF CLOSEALL;
    XREF CHANNELBUFF;
    XREF EOF;
    XREF INCHR;
    XREF LOOKCH;
    XREF OUTCH;
    
    LF		EQU	$0A
    FF		EQU	$0C
    CR		EQU	$0D
    TAB		EQU	$09
    SPACE	EQU	$20
    
    ; INCLUDE MACTRAPS.D -- INCLUDED IN STDCLIB.ASM
    SModule 'Start'
    INCLUDE STDCLIB.ASM
    SModule 'Memory'
    INCLUDE STDMEM.ASM
    SModule 'Strings'
    INCLUDE STDSTR.ASM
    SModule 'StdIO'
    
    XDEF PUTCHAR
    PUTCHAR:
      ; D0 = C
      ; OUTPUT TO STDOUT
      MOVE.L STDOUT(A5),D1
    
    XDEF FPUTC
    FPUTC:
      ; D0 = C
      ; D1 = FILE
      ; OUTPUT TO FILE
      MOVE.B D0,-(SP)
      EXG D0,D1
      JSR OUTCH
      CLR.L D0
      MOVE.B (SP)+,D0
      RTS
    
    XDEF PUTS
    PUTS:
      ; D0 = STR
      ; OUTPUT TO FILE
      MOVE.L STDOUT(A5),D1
    
    ; FALL THROUGH
    XDEF FPUTS
    FPUTS:
      ; D0 = STR
      ; D1 = FILE
      ; OUTPUT TO FILE
      MOVE.L D0,-(SP)
      EXG D0,D1
      JSR OUTSTR
      MOVE.L (SP)+,A0
      RTS
    
    XDEF GETCHAR
    GETCHAR:
      ; INPUT FROM TTY
      MOVE.L STDIN(A5),D0
      
    
    XDEF FGETC
    FGETC:
      ; D0 = FILE
      
      MOVE D0,-(SP)		; SAVE FILE
      ; CHECK EOF
	TST D0
	  BEQ.S @1		; TTY -- NO EOF
	
	JSR EOF
	TST.B D0
	  BNE.S @2		; EOF
      
      @1:
	MOVE (SP)+,D0		; FILE
	BSR INCHR
	EXT.L D0
	RTS
      
      @2:
	MOVE (SP)+,D0
	MOVE.L #-1,D0
	RTS
    
    XDEF UNGETC
    UNGETC:
      ; D0 = C
      ; D1 = FILE
      
      ; PUT CHARACTER BACK INTO BUFFER
	LEA CHANNELBUFF(A5),A1
	ADD D1,A1
	ADD D1,A1
	CMP #-1,(A1)
	  BNE.S @1
	MOVE D0,(A1)
      @1:
	RTS
    
    XDEF GETW
    GETW:
    
      ; PRESERVE D4-D6/A3-A7
      
      MOVE D0,D3		; SAVE FILE
      BSR INCHR
      LSL #8,D0		; MOVE BYTE TO LEFT HALF OF WORD
      EXG D0,D3		; SAVE BYTE, RESTORE FILE
      BSR INCHR
      OR D3,D0		; AND OR IN PREVIOUS BYTE
      RTS
      
    
    XDEF GETL
    GETL:
    
      ; PRESERVE D5-D6/A3-A7
      
      MOVE D0,D4		; SAVE FILE
      BSR GETW
      EXG D0,D4		; SAVE HIGH ORDER WORD, RESTORE FILE
      BSR GETW
      SWAP D0		; REVERSE HALVES
      MOVE D4,D0		; HIGH ORDER WORD
      SWAP D0		; MAKE IT BACK RIGHT
      RTS
      
    XDEF _SWAP
    _SWAP:
      MOVE.L D0,A0
      MOVE.L D1,A1
      MOVE.L (A0),D0
      MOVE.L (A1),(A0)
      MOVE.L D0,(A1)
      RTS
    
    XDEF EXIT
    EXIT:
      JSR CLOSEALL
    
    XDEF _EXIT
    _EXIT:
      _EXITTOSHELL
    
    SModule 'Streams'
    
    ; ROUTINES FOR MANIPULATING BUFFERS.
      ; ALL TAKE ADDRESS OF BUFFER POINTER IN D0
      
      NEXTC:
	; D0 = ADDRESS OF STR PTR
	MOVE.L D0,A0		; ADDRESS OF STRING PTR
	MOVE.L (A0),D0
	CMP.L #50,D0
	  BGT.S @1
	; BY HERE, IT IS A FILE
	MOVE.L A0,-(SP)
	BSR FGETC
	MOVE.L (SP)+,D0
	BRA CURRC
      @1:
	ADD.L #1,(A0)		; ADVANCE STR
	MOVE.L A0,D0
      
      CURRC:
	; D0 = ADDRESS OF STR PTR
	MOVE.L D0,A0		; ADDRESS OF STRING PTR
	MOVE.L (A0),D0
	CMP.L #50,D0
	  BGT.S @1
	; BY HERE, IT IS A FILE
	  BSR LOOKCH
	  TST D0		; 19 NOV
	    BGE.S @2		; 19 NOV
	  CLR D0		; 19 NOV (AT EOF)
	@2:
	  RTS
	@1:
	  MOVE.L D0,A1
	  MOVE.B (A1),D0
	  RTS
      
      CURRCINC:
	; D0 = ADDRESS OF STR PTR
	MOVE.L D0,-(SP)
	BSR CURRC;
	MOVE D0,D1
	MOVE.L (SP)+,D0
	MOVE D1,-(SP)
	BSR NEXTC
	MOVE (SP)+,D0
	RTS
      
      DEBLANK:
	; D0 = ADDRESS OF STR PTR
	MOVE.L D0,-(SP)
	BSR CURRC
      @1:
	MOVE.B D0,D2
	CMP.B #CR,D0
	  BEQ @3
	JSR ISSPACE
	  BEQ.S @2		; IT IS NOT A SPACE CHARACTER
      @3:
	MOVE.L (SP),D0
	BSR NEXTC
	BRA @1
      
      @2:
	MOVE.B D2,D0
	ADD.L #4,SP
	RTS
      
      TESTC:
	; D0 = BUFFER PTR
	; D1 = TEST CHARACTER
	MOVE.L D0,-(SP)
	MOVE D1,-(SP)
	BSR CURRC;
	MOVE (SP)+,D1
	CMP.B D0,D1
	  BNE.S @1
	MOVE.L (SP)+,D0
	BSR NEXTC;
	MOVE #1,D0
	RTS
      @1:
	ADD.L #4,SP
	CLR D0
	RTS
      
      EMITC:
	; D0 = C
	; D1 = STREAM
	MOVE.L D1,A0		; STREAM
	MOVE.L (A0),D1		; FILE OR PTR ADDR
	CMP.L #50,D1
	  BHI.S @1
	; BY HERE, IT IS A FILE
	BRA FPUTC;
      
      @1:
	; A0 IS STREAM
	; D1 IS STRING POINTER
	MOVE.L D1,A1		; PTR
	MOVE.B D0,(A1)+	; STORE C, INC PTR
	CLR.B (A1)		; TERMINATE STRING
	MOVE.L A1,(A0)		; UPDATE PTR
	RTS
      
      
      DIGITVALUE:
	; D0 = CHARACTER
	; D1 = DIGIT
	; PRESERVE ALL REGS EXCEPT D0
	SUB.B #'0',D0
	  BLT.S BADHEX
	CMP.B #9,D0
	  BLE.S CHECKRADIX
	CMP.B #'a'-'0',D0
	  BLT.S @1
	SUB.B #'a'-'A',D0
      @1:
	CMP.B #'A'-'0',D0
	  BLT.S BADHEX
	SUB.B #'A'-('9'+1),D0
      
      CHECKRADIX:
	CMP.B D0,D1
	  BLE.S BADHEX
	EXT D0
	RTS
      
      BADHEX:
	MOVE #-1,D0
	RTS
      
    MASKBITS:
      ; D0 = VALUE
      ; D1 = WIDTH
      ; D2 = BASE
      TST.L D0			; VALUE >= 0
	BGE.S @1
      TST D1			; WIDTH = 0
	BLE.S @1
      CMP #16,D2		; BASE = 16?
	BNE.S @1
      CMP #8,D1			; WIDTH >= 8?
	BGE.S @1
      @3:
	LSL #2,D1		; WIDTH = WIDTH * 4
	MOVE.L D0,D2		; VALUE
	ASR D1,D2		; SHIFT PAST DIGIT POSITION -- SIGN EXTEND
	NOT.L D2		; IS IT -1?
	  BNE.S @1
	NOT.L D2		; YES 
	LSL D1,D2		; SHIFT LEFT 0 FILL TO MAKE MASK
	NOT.L D2		; AND EXTRACT PROPER BITS 
	AND.L D2,D0
      @1:
	RTS
     
    #endasm
    };
    
  
  /*
  static int scanValue(stream, width, base)
    STREAM stream;
    short base;
    short width;
    {
    // scan unsigned number width digits long
    short value;
    int accum;
    accum = 0;
    
    // return 0 if error
    while ((value = digitValue(currc(stream), base)) >= 0)
      {
      accum = accum * base + value;
      nextc(stream);
      if (--width == 0) break;
      };
      
    return (accum);
    };
    */
    
  #asm
    Module 'Scanners'
    #endasm
    
  static int scanValue10(stream)
    STREAM stream;
    {
    scanValue(stream, 0, 10);
    };
  
  int atoi(str)
    char *str;
    {
    return scanValue10(&str);
    };
    
  extended atof(str)
    char *str;
    {
    extended x;
    sscanf(str, "%nf", &x);
    return(x);
    }

  #asm
    Sref _C_STR1
    Module 'numToStr'
    #endasm
    
    
  char *numToStr(str, value, base)
    char *str;
    unsigned long value;
    short base;
    {
    if ((value >= 0) && (value < base))
      {
      *str = (value < 10)? value+'0':value-10+'A';
      return str+1;
      }
    str = numToStr(str, value/base, base);
    return numToStr(str, value%base, base);
    }
  
  #asm
    Module 'gets'
    #endasm
    
  char *gets(buffer)
    char *buffer;
    {
    return readline(stdin, buffer, MAXLINE-1);
    }
    
  
  #asm
    Module 'printf'
    #endasm
    
  printf(format, parms, ...)
    char *format;
    {
    printfGuts(&format, stdout, &parms);
    }
  
  sprintf(buffer, format, parms, ...)
    char *buffer, *format;
    {
    printfGuts(&format, buffer, &parms);
    }
  
  int fprintf(file, format, parms, ...)
    char *format;
    FILE *file;
    {
    printfGuts(&format, file, &parms);
    }
  
  #ifdef useFloat
    #include "floatPrintf.c"
  #endif
    
  static int printfWidth(stream, argPtr)
    STREAM stream;
    int **argPtr;
    {
    int result;
    if (testc(stream, '*')) 
      {result = **argPtr; *argPtr +=1;}
    else result = scanValue10(stream);
    return result;
    };
  
  static int printfPutc(Stream, c)
    STREAM Stream;
    char c;
    {
    #asm
    add.l #1,printfCount(A5)
    bra emitc
    #endasm
    }
  
  static int printfGuts(formatStream, output,  argPtr)
    STREAM formatStream;
    int output;
    char *argPtr;
    {
    char *str, *oldPtr;
    char c;
    char  tempBuffer[MAXLINE+1], *tempPtr;
    char  precisionFlag, leftJustify, longFlag;
    char fillChar, signChar, caseFlag;
    short gFlag, zeroCount;
    short width, precision, base, hexPrefix;
    
    short plusFlag, spaceFlag, argSize, poundFlag;
    int len, len1, value;
    
    STREAM outputStream;
    
    outputStream = (STREAM)&output;
    
    if (CatchSignal()) return (EOF);
    printfCount = 0;
	
    while (c = currcInc(formatStream))
      if (c == '%')
	{
	tempPtr = tempBuffer;
	precision = 6;
	leftJustify = 0;
	fillChar = ' ';
	precisionFlag = 0;
	plusFlag = 0;
	spaceFlag = 0;
	poundFlag = 0;
	
	while (1)
	  {
	  if (testc(formatStream, '-')) {leftJustify = 1; continue;}
	  if (testc(formatStream, '0')) {fillChar = '0'; continue;}
	  if (testc(formatStream, '+')) {plusFlag = 1; continue;}
	  if (testc(formatStream, ' ')) {spaceFlag = 1; continue;}
	  if (testc(formatStream, '#')) {poundFlag = 1; continue;}
	  break;
	  };
	
	width = printfWidth(formatStream, &argPtr);
	
	if (testc(formatStream, '.'))
	  {
	  precision = printfWidth(formatStream, &argPtr);
	  precisionFlag = 1;
	  }
	
	longFlag = testc(formatStream, 'l');
	
	hexPrefix = 0;
	zeroCount = 0;
	gFlag = 0;
	signChar = 0;
	caseFlag = 0;
	base = 0;
	value = *(int *)(argPtr);
	argSize = sizeof(int);
	while (1) // loop for L clause
	  {
	  switch(c = currcInc(formatStream))
	    {
	    #ifdef useFloat
	    case 'f':
	      // fixed point
	      c = 0;
	      goto doFLoat;
	    
	    case 'g':
	    case 'G':
	      gFlag = 1;
	      c -= ('g'-'e');
	      if ((--precision) < 0) precision = 0;
	    case 'e':
	    case 'E':
	      doFloat:
		// floating point
		signChar = floatToStr(&tempPtr, argPtr, c, gFlag, precision, plusFlag, spaceFlag, poundFlag);
		argSize = sizeof(extended);
		goto emit;
	    #endif
	    case 'd':
	      if (value < 0)
		{
		signChar = '-';
		value = -value;
		}
	      else if (plusFlag) signChar = '+';
	      else if (spaceFlag) signChar = ' ';
	    
	    case 'u': base = -6;
	    case 'X': 
	      caseFlag = 1;
	    case 'x': base += 8;
	    case 'o': base += 8;
	      oldPtr = tempPtr;
	      tempPtr =
		numToStr(tempPtr, maskbits(value, width, base), base);
	      if (base == 16)
		{
		if (!precisionFlag) precision = 1;
		if (poundFlag) hexPrefix = c;
		zeroCount = precision - (tempPtr - oldPtr);
		if (!caseFlag)
		  while (oldPtr < tempPtr)
		    {
		    *oldPtr = tolower(*oldPtr);
		    oldPtr +=1;
		    }
		}
	      else if ((base == 8) && (poundFlag)) zeroCount = 1;
	      goto emit;
	      
	    case 'c':
	      *tempPtr++ = value;
	      goto emit;
	    
	    case 'p':
	      len = *((unsigned char *)value);
	      value +=1;
	      goto checklen;
	      
	    case 's':
	      
	      len = strlen(value);
	    checklen:
	      if (len > 
		(len1 = (precisionFlag? precision:MAXLINE))) len = len1;
	      if (len > 0) 
		{
		#BlockMove(value, tempPtr, len);
		tempPtr += len;
		}
	    emit:
		*tempPtr = '\0';
		width -= (tempPtr - tempBuffer);
		tempPtr = tempBuffer;
	      
	      if (signChar) width -=1;
	      if (hexPrefix) width -=2;
	      if (zeroCount > 0) width -= zeroCount;
	      if (!leftJustify)
		if (fillChar != '0')
		  while (width-- > 0)
		    printfPutc(fillChar, outputStream);
	      
	      if (signChar) printfPutc(signChar, outputStream);
	      if (hexPrefix)
		{
		printfPutc('0', outputStream);
		printfPutc(c, outputStream);
		}
	      
	      if (!leftJustify)
		while (width-- > 0)
		  printfPutc(fillChar, outputStream);
	      
	      while (zeroCount-- > 0) printfPutc('0', outputStream);
	      
	      while (c=*tempPtr++) printfPutc(c, outputStream);
	      
	      if (leftJustify)
		while (width-- > 0)
		  printfPutc(' ', outputStream);
	      argPtr += argSize; //nextArg(&argPtr, argJump);
	      break;
	      
	    default:
	      *tempPtr++ = c;
	      argSize = 0;
	      goto emit;
	    }
	  break;
	  };
	
	}
      else
	printfPutc(c, outputStream);
    return(printfCount);
    }
    
  #asm
    sref _C_STR2,_C_STR3
    Module 'Scanf'
    #endasm
    
  int scanf(format, parms, ...)
    char *format;
    {
    char buffer[MAXLINE+1];				// NOV 19
    int i;						// NOV 19
    buffer[i = strlen(gets(buffer))] = '\n';		// NOV 19
    buffer[i+1]=0;					// NOV 19
    return scanfGuts(buffer, &format, &parms);	// NOV 19
    }
  
  int sscanf(buffer,format, parms, ...)
    char *buffer;
    char *format;
    {
    return scanfGuts(buffer, &format, &parms);
    }
  
  
  int fscanf(file,format, parms, ...)
    char *format;
    FILE file;
    {
    return scanfGuts(file, &format, &parms);
    }
  short getTargetSize(c)
    register char c;
    {
    switch (c)
      {
      case 'h': return 1;
      case 'l': return 2;
      #ifdef useFloat
	case 'm': return 4;
	case 'n': return 3;
      #endif
      }
    return 0;
    }
  
  static int scanfGuts(input, formatStream, argPtr)
    char *input, **formatStream;
    int **argPtr;
    {
    char suppress, c;
    char *str;
    char setStr[MAXLINE+1];
    int signFlag, val;
    short width, appendNull, base;
    short targetSize; // 0 = int, 1 = short, 2 = long, 3 = ext, 4 = comp
    short longFlag, setFlag, negateFlag, pascalFlag;
    short count, i;
    STREAM inputStream;
    
    // pointers are int32 * unless otherwise indicated.
    
    inputStream = (STREAM)&input;
    count = 0;
    
    if (!CatchSignal())
      while (1)
	{
	if (isspace(currc(formatStream))) deblank(inputStream);
	if ((c = deblank(formatStream)) == 0) break;
	if (!currc(inputStream)) break;
	if (c == '%')
	  {
	  nextc(formatStream);
	  
	  setFlag = 0;
	  negateFlag = 0;
	  signFlag = 0;
	  base = 0;
	  suppress = 0;
	  targetSize = 0;
	  pascalFlag = 0;
	  
	  // assignment suppression
	    
	    if (testc(formatStream, '*')) suppress = 1; // pass over field
	   
	  // Field Width
	  
	      width = scanValue10(formatStream);
	  
	  // Size Specification
	    
	    if (targetSize = getTargetSize(currc(formatStream))) nextc(formatStream);
	    
	  
	  while (1)
	    {
	    switch (c = currcInc(formatStream))
	      {
	      // First the cases which don't discard whitespace
	      case '[':
		negateFlag = testc(formatStream, '^');
		setFlag = 1;
		i = 0;
		while (1)
		  {
		  if (testc(formatStream, ']')) break;
		  if ((setStr[i] = currcInc(formatStream)) == 0) localSignal(1);
		  if (++i == MAXLINE) localSignal(1);
		  }
		 
		setStr[i] = 0;
		goto readStr;
	      
	      case '%': goto matchChar;
	      case 'c':
		appendNull = 0;
		if (width == 0) width +=1;
		goto readChars;
	      
	      default:
		// Conversions which gobble whitespace
		if (deblank(inputStream)== 0) localSignal(1);
		switch (c)
		  {
		  #ifdef useFloat
		  case 'e':
		  case 'E':
		  case 'g':
		  case 'G':
		  case 'f':
		    {
		    if (targetSize == 1) localSignal(1);
		    inputFloat(inputStream, *argPtr, width, targetSize, suppress);
		    break;
		    }
		  #endif
		  case 'd':
		    if (testc(inputStream, '-')) signFlag = 1;
		    else testc(inputStream, '+');
		  case 'u':
		    base = -6;
		  case 'X':
		  case 'x': base += 8;
		  case 'o': base += 8;		// 8 or 16
		      
		      if (targetSize > 2) localSignal(1);
		      
		      val = scanValue(inputStream, width, base);
		      if (signFlag) val = -val;
		      if (!suppress)
			{
			if (targetSize == 1)
			  *((short *)*argPtr) = val;
			  else **argPtr = val;
			}
		      break;
		  case 'p':
		    pascalFlag = 1;
		    goto readChars;
		  case 's':
		    
		    readStr: // used by  %s, %[
		      appendNull = 1;
		    readChars: // used by %c, %s, %[, %p
		      if (targetSize) localSignal(1);
		      str = (char *)*argPtr;
		      if (!pascalFlag) str -=1;
		      while (1) 
			{
			if ((c = currc(inputStream)) == 0) localSignal(1);
			if (setFlag)
			  {
			  if (negateFlag)
			    { if (Index(setStr, c) >= 0) break; }
			  else if (Index(setStr, c) < 0) break;
			  }
			else if (appendNull) if (isspace(c)) break;
			currcInc(inputStream);
			if (!suppress)  *++str = c;
			if (--width == 0) break;
			}
		      
		      if (!suppress)
			{
			if (appendNull) *++str = '\0';
			if (pascalFlag) *((unsigned char *)*argPtr) =
			  (str - (char *)*argPtr)+1;
			}
		      break;
		  
		  default: localSignal(1);
		  }
	      }
	      
	    if (!suppress)
	      {
	      argPtr +=1;
	      count +=1;
	      }
	    break;
	    }
	  }
	
	else
	  {
	  matchChar:
	    if (c != deblank(inputStream)) break;
	    nextc(formatStream);
	    nextc(inputStream);
	  }
	}
    
    if (count == 0)
      if (currc(inputStream) == 0) return EOF;
    return count;
    }

  

// File I/O routines
  
  #asm
    Module 'open'
    #endasm
    
  extern int seteof();
  extern int TKopen();
  extern long readbytepos();
  extern long setbytepos();
  extern long bytelength();
  extern char eof();
  
  
  int open(name, mode)
    char *name;
    long mode;
    {
    int file;
    if (file = TKopen(2, name, mode+1)) return file;
    return -1;
    };
  
  int creat(name, mode)
    char *name;
    long mode;
    {
    int file;
    if (file = TKopen(2, name, 2)) 
      {
      TKclose(seteof(file));
      switch (mode)
	{
	case 0x400:	return open(name, 0);	// read
	case 0x200:	return open(name, 1);	 // write
	case 0x7:
	case 0x70:	return open(name, 2);	 // readwrite
	};
      };
    return -1;
    };
  
  #asm
    Module 'fopen'
    #endasm
    
  FILE *fopen(name,typeStr)
    char *name;
    char *typeStr;
    {
    int file;
    int mode;
    char type;
    mode = ((type = toupper(*typeStr)) == 'R')? 1: 2;
    file = TKopen(2, name, mode);
    if (mode == 2)
      {
      if (type == 'A') setbytepos(file, bytelength(file));
      seteof(file);
      };
    return(file);
    };
  
  #asm
    Module 'read'
    #endasm
    
  long read(file, buffer, count)
    FILE  file;
    char *buffer;
    long count;
    {
    long startCount;
    startCount = count;
    while (count >0)
      {
      if (eof(file)) break;
      *buffer++ = fgetc(file);
      count -= 1;
      }
    return (startCount - count);
    }
  
  #asm
    Module 'fread'
    #endasm
    
  int fread(ptr, size, nitems, file)
    char *ptr;
    short size;
    short nitems;
    FILE  file;
    {
    return (read(file, ptr, size*nitems)/size);
    }
  
  #asm
    Module 'fgets'
    #endasm
    
  char *fgets(s, count, file)
    char *s;
    short count;
    FILE file;
    {
    int c;
    char *str, *result;
    str = s;
    
    if ((c = fgetc(file)) == EOF) return NULL;
    ungetc(c, file);
    
    while (1)
      {
      if (--count <= 0) break;
      if ((c = fgetc(file)) == EOF) break;
      *str++ = c;
      if (c == '\r') break;
      };
    
    *str = '\0';
    return s;
    }
    
  
  #asm
    Module 'write'
    #endasm
    
  long write(file, buffer, count)
    FILE  file;
    char *buffer;
    long count;
    {
    loutblock(file, buffer, count);
    return (count);
    }
  
  #asm
    Module 'fwrite'
    #endasm
    
  int fwrite(ptr, size, nitems, file)
    char *ptr;
    short size;
    short nitems;
    FILE  file;
    {
    write(file, ptr, size*nitems);
    return (nitems);
    }
  
  #asm
    Module 'lseek'
    #endasm
    
  long lseek(file, offset, whence)
    FILE  file;
    long offset;
    short whence;
    {
    if (whence != 0)
      offset += ((whence == 1)? readbytepos(file):bytelength(file));
    if (offset < 0) return(-1);
    setbytepos(file, offset);
    return offset;
    };
  
  #asm
    Module 'putl'
    #endasm
    
  long putl(l, file)
    long l;
    FILE  file;
    {
    outwd(file, l >> 16);
    outwd(file, l);
    return l;
    };

















