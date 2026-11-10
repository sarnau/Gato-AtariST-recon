//	MacCstrings.C
//	© Copyright 1984 Consulair Corp
//	All Rights Reserved

#Options -P -I -N M

/* Routines in this file:

  apchr
  aplong
  apnum
  apstr
  comparestr
  copystring
  equalstr
  findchar
  LC
  length
  setlowercase
  setuppercase
  strtolong
  strtonum
  UC
  
  */


/* Feb 25, 1983 10:56 AM: Converted following routines to ASM:
  int length(strptr)
  char apchr(str, chr)
  char *apstr(str1, str2)
  char comparestr(str1, str2) 
  copystring(str1, str2) 
  char equalstr(str1, str2) 
  int findchar(str, chr) 
  char *setlowercase(str)
  char *setuppercase(str)
  */

/* Declarations */
  
  #include "MacCdefs.h"
  
  /* in ASM */
    char apchr();
  
  extern char inrange();
  
  extern char *getmem();
  
  extern long unsignedint();
  
  #asm
  
    MACRO CLEARHI REG = SWAP {REG}
      CLR.W {REG}
      SWAP {REG}|
  
  #endasm

/* Code */
  static int stringroutines()
    {
    #asm
      ; char UC(char)
	; char c;
	;{
	;return 'a' > c? c: 'z' < c? c:c+('A'-'a');
	;};
	Module 'UC'
	XDEF UC
	UC:
	  CMP.B #'a',D0
	    BLT.S @1
	  CMP.B #'z',D0
	    BGT.S @1
	    ADD.B #'A'-'a',D0
	  @1:
	    RTS
      
      ; char LC(char)
	; char c;
	;{
	;return 'A' > c? c: 'Z' < c? c:c+('a'-'A');
	;};
	Module 'LC'
	XDEF LC
	LC:
	  CMP.B #'A',D0
	    BLT.S @1
	  CMP.B #'Z',D0
	    BGT.S @1
	    ADD.B #'a'-'A',D0
	  @1:
	    RTS
      
      ; int length(strptr)
	Module 'LENGTH'
	XDEF LENGTH
	LENGTH:
	  TST.L D0
	    BEQ.S LENGTH_RET
	  MOVE.L D0,A0
	  LENGTHLP:
	    TST.B (A0)+
	    BNE LENGTHLP
	  EXG D0,A0
	  SUB.L A0,D0
	  SUBQ.L #1,D0
	LENGTH_RET:
	  RTS
      
      ; char apchr(str, chr)
	Module 'apchr'
	XDEF APCHR
	APCHR:
	  MOVE.L D0,A0
	  APCHRLP:
	    TST.B (A0)+
	    BNE APCHRLP
	  MOVE.B D1,-1(A0)
	  CLR.B (A0)
	  MOVE.B D1,D0
	  RTS
      ; char *apstr(str1, str2)
	Module 'apstr'
	XDEF apstr
	apstr:
	  TST.L D1
	    BEQ.S APSTRRET
	  
	  MOVE.L D0,A0; STR1
	  APSTRLP:
	    TST.B (A0)+
	    BNE APSTRLP
	  
	  SUBQ.L #1,A0; POINT TO 0
	  MOVE.L D1,A1; STR2
	  APSTRLP1:
	    MOVE.B (A1)+,(A0)+
	    BNE APSTRLP1
	  
	  APSTRRET:
	    MOVE.L D0,A0; STR1
	    RTS
      
      ; char *copystring(str1, str2)
	Module 'copystring'
	XDEF copystring
	copystring:
	  ; RETURN D0, A0 = STR2
	  MOVE.L D0,A0; STR1
	  MOVE.L D1,A1; STR2
	  COPYSTRLP:
	    MOVE.B (A0)+,(A1)+
	    BNE COPYSTRLP
	  MOVE.L D1,D0; STR2
	  MOVE.L D1,A0; STR2
	  RTS
      
      ; char comparestr(str1, str2)
	Module 'comparestr'
	XDEF comparestr
	comparestr:
	  MOVE.L D0,A0; STR1
	  MOVE.L D1,A1; STR2
	  COMPARESTRLP:
	    MOVE.B (A0)+,D0
	      BEQ.S COMPAREEND			; END OF FIRST STRING
	    CMP.B (A1)+,D0
	      BEQ.S COMPARESTRLP
	  
	  SLT D0
	    BRA.S COMPAREEXIT
	  
	  COMPAREEND:
	    TST.B (A1)				; SECOND STRING AT END?
	      BNE.S COMPARETRUE		; NO, THERE IS MORE
	    SF D0				; EQUAL STRINGS ARE FALSE
	    BRA.S COMPAREEXIT
	  
	  COMPARETRUE:
	    ST D0
	  
	  COMPAREEXIT:
	  RTS
      
      ; char equalstr(str1, str2)
	Module 'equalstr'
	XDEF EQUALSTR
	EQUALSTR:
	  
	  ; PRESERVES A2-A4/D2-D7
	  MOVE.L D0,A0; STR1
	  MOVE.L D1,A1; STR2
	  EQSTRLP:
	    MOVE.B (A0)+,D0
	    CMP.B (A1)+,D0
	      BNE.S EQSTRFALSE
	    TST.B D0
	    BNE EQSTRLP
	  
	  ST D0
	    BRA.S EQSTREXIT
	  
	  EQSTRFALSE:
	    SF D0
	  
	  EQSTREXIT:
	  RTS
      
      ; int findchar(str1, chr)
	Module 'findchar'
	XDEF findchar
	findchar:
	  MOVE.L D0,A0; STR
	  CLR D0
	  FINDCHARLP:
	    ADDQ #1,D0
	    CMP.B (A0),D1
	      BEQ.S FOUNDCHAR
	    TST.B (A0)+
	    BNE FINDCHARLP
	  
	  CLR D0; CHARACTER NOT IN STRING
	  
	  FOUNDCHAR:
	  RTS
      
      ;int strtonum(str, radix) 
	;char str[];
	;int radix;
	;{ 
	;return ((int)strtolong(str, radix));
	;};
	Module 'strtonum'
	
	XDEF STRTONUM
	STRTONUM:
	; #### FALL THROUGH TO STRTOLONG ####
      
      ;long strtolong(str, radix) 
	;char str[];
	;int radix;
	;{ /*convert a number in base radix */
	;/* return value */
	;long total;
	;char chr;
	
	;total = 0;
	;while (1) 
	  ;{ 
	  ;chr = *str;
	  ;str +=1;
	  ;if (!inrange(chr, '0', radix+'0')) 
	    ;{
	    ;if (radix != 16)  return total;
	    ;if (inrange(chr, 'A', 'F')
	      ;) chr -= ('A'-('9'+ 1))
	      ;;else 
		;if (inrange(chr, 'a', 'f')
		  ;) chr -= ('a'-('9'+ 1))
		  ;;else return total; /* done or illegal character */
	    ;};
	  ;total = mullong(total, radix) + (chr - '0');
	  ;};
	;};
	
	XDEF STRTOLONG
	STRTOLONG:
	
	  ; D0 = STR
	  ; D1 = RADIX
	  MOVE.L D0,A0		; STR
	  CLR.L D0			; ACCUMULATOR
	  STRTOLONGLP:
	    ; A0 = STR
	    ; D1 = RADIX
	    ; D2 = CHARACTER
	    CLR.L D2
	    MOVE.B (A0)+,D2	; CHARACTER
	    SUB.B #"0,D2
	      BLT.S STRDONE
	    CMP.B D2,D1		; RADIX > CHAR?
	      BGT STROK
	    CMP.B #16,D1
	      BNE.S STRDONE	; NOT HEX RADIX
	    SUB #7,D2		; "A - ("9 + 1)
	    CMP #10,D2
	      BLT.S STRDONE	; NOT A HEX CHARACTER
	    CMP.B D2,D1
	      BGT STROK		; BETWEEN "A AND "F
	    SUB #$20,D2		; "a - "A
	    CMP #10,D2
	      BLT.S STRDONE	; NOT A HEX CHARACTER
	    CMP.B D2,D1
	      BLE.S STRDONE	; NOT BETWEEN "a AND "f
	    
	    
	    STROK: 
	      ; D0 = ACCUM
	      ; D1 = RADIX
	      ; D2 = CHAR VALUE
	      
	      ; DO HIGH ORDER PART OF ACCUM
		
		MOVE.L D0,D3;
		SWAP D3;
		MULU D1,D3
		SWAP D3
		CLR.W D3
	      
	      ; AND NOW THE LOW ORDER PART
		
		MULU D1,D0
		ADD.L D3,D0
		
	      ; AND ADD IN THE CHAR VALUE
		ADD.L D2,D0
	      BRA STRTOLONGLP	
	    
	  STRDONE:
	    ; D0 = ACCUMULATOR
	    RTS
    #endasm
    };
    /*
    int length(strptr)
      char *strptr;
      {
      int i;
      i = 0;
      while (*strptr != 0)  { i +=1; strptr +=1};
      return(i);
      };
    
    char apchr(str, chr)
      char str[],chr;
      {
      str += length(str);
      *str = chr;
      str +=1;
      *str = 0;
      return chr;
      };
    
    char *apstr(str1, str2)
      char str1[], str2[];
      { 
      char *originalstr;
      originalstr = str1;
      str1 += length(str1);
      while (*str2)  { *str1 = *str2; str1 +=1; str2 +=1;};
      str1[0] = 0;
      return(originalstr);
      };
    
    copystring(str1, str2) 
      char str1[], str2[];
      {
      str2[0]=0;
      apstr(str2,str1);
      };
    
    char comparestr(str1, str2) 
      char str1[], str2[];
      { 
      int i1,i2;
      i1 = i2 = 0;
      while (str2[i2])   
	{
	if (str1[i1] < str2[i2])  return 1;
	if (str1[i1++] != str2[i2++])  return 0;
	};
      if (str1[i1] < str2[i2])  return 1;
      return 0;
      };
    
    char equalstr(str1, str2) 
      char str1[], str2[];
      { 
      int i1,i2;
      i1 = i2 = 0;
      while (str2[i2])   
	if (str1[i1++] != str2[i2++])  return 0;
      if (str1[i1] != str2[i2])  return 0;
      return 1;
      };
    
    int findchar(str, chr) 
      char str[], chr;
      { 
      int i;
      i = 0;
      while (str[i])   
	if (str[i++] == chr)  return i;
      return 0;
      };
    */
  
  long divlong(dividend, divisor, remainder)
    long dividend;
    int divisor;
    int *remainder;
    {
    #asm
      ; D0 = dividend, D1 = divisor, D2 = *remainder
      ; DO HIGH PART FIRST
	
	MOVE.L D0,D3
	CLR.W D3		; SET LOWER WORD TO 0
	SWAP D3		; D3.W _ HIGH ORDER WORD
	DIVU D1,D3		; D3.LO _ QUOTIENT
	MOVE.L D3,D4		; D4.HI _ REMAINDER
      
      ; SAVE HIGH PART FOR RETURN VALUE
	
	SWAP D3		; D3.HI _ HIGH QUOTIENT
	CLR.W D3		; D3.LO _ 0
      
      ; AND ADD IN REMAINDER TO LOW WORD
	
	CLR.W D4		; D4.LO _ 0
	CLEARHI D0		; D0.HI _ 0
	ADD.L D4,D0
      
      ; NOW DO LOW PART
	
	DIVU D1,D0		; D0.LO _ LOW QUOTIENT
	MOVE.L D2,A0		; ADDRESS FOR REMAINDER
	SWAP D0
	MOVE.W D0,(A0)		; [REMAINDER] _ REMAINDER
	CLR.W D0		; D0.HI _ 0
	SWAP D0		; D0.LO _ LOW QUOTIENT
	ADD.L D3,D0		; ADD IN HIGH QUOTIENT
    
    #endasm
    };
  
  aplong(str, number, radix)
    char str[];
    int radix;
    long number;
    { /* append long number to string in ascii */
    int sign, i, digit, leftover;
    char strx[32];
    
    /* Always Signed */
    
    if (radix < 0)  radix = -radix;
    
    strx[0] = 0;
    if (number < 0) 
      { 
      apchr(str, '-');
      number = -number;
      };
    
    i = 0;
    
    while (i < 31) 
      { 
      number = divlong(number, radix, &digit);
      if ((radix == 16) && (digit >= 10))
	 strx[i] = digit+'A'-10;
	else strx[i] = '0'+digit;
      
      if (number == 0)  break;
      i+=1;
      };
    
    while (i >= 0) 
      apchr(str, strx[i--]);
    };
  
  apnum(str, number, radix)
    char str[];
    int number, radix;
    {
    if (radix < 0)
       aplong(str,(long)number, radix);
      else aplong(str, unsignedint(number), radix);
    };
  
  char *setlowercase(str)
    char str[];
    { 
    /* force string lower case return string address */
    #asm
      MOVE.L D0,A0
      LOWERLP:
	MOVE.B (A0)+,D1
	  BEQ.S LOWERDONE
	CMP.B #"A,D1
	  BLT LOWERLP
	CMP.B #"Z,D1
	  BGT LOWERLP
	ADD.B #"a-"A,-1(A0)
	BRA LOWERLP
      
      LOWERDONE:
	MOVE.L D0,A0
    #endasm
    /*
    char c;
    int i;
    i = -1;
    while ((c = str[++i]))   
      { 
      if ((c >= 'A') && (c <= 'Z'))  
	str[i] += ('a'-'A');
      };
    return str;
    */
    };
  
  char *setuppercase(str)
    char str[];
    { 
    /* force string upper case return string address */
    #asm
      MOVE.L D0,A0
      UPPERLP:
	MOVE.B (A0)+,D1
	BEQ.S UPPERDONE
	CMP.B #"a,D1
	  BLT UPPERLP
	CMP.B #"z,D1
	  BGT UPPERLP
	ADD.B #"A-"a,-1(A0)
	BRA UPPERLP
      UPPERDONE:
      MOVE.L D0,A0
    #endasm
    /*
    char c;
    int i;
    i = -1;
    while ((c = str[++i]))   
      { 
      if ((c >= 'a') && (c <= 'z'))  
	str[i] += ('A'-'a');
      };
    return str;
    */
    };
  
  /*
  long mullong(longop, intop)
    long longop;
    int intop;
    {
    #asm
      ; D0 = longop, D1 = intop
      ; DO HIGH ORDER PART OF longop
	MOVE.L D0,D2;
	SWAP D2;
	MULU D1,D2
	SWAP D2
	CLR.W D2
      
      ; AND NOW THE LOW ORDER PART
	
	MULU D1,D0
	ADD.L D2,D0
    #endasm
    };
    */
  
  
  
  
  
  
  
  
  
  
