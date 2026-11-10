///	MacCstringUtil.C
//	© Copyright 1984 Consulair Corp
//	All Rights Reserved

#Options -P -I -N

/* Routines in this file:
  
  CloneString
  ConcatString
  MACstring
  tempCstr
  tempMACstr
  */

/* Declarations */

  #include "MacCdefs.h"
  
  /* Declared Here */
  
    char *CloneString();	/* CloneString(Str); */
    char *ConcatString();	/* ConcatString(str1, str2) */
    char *tempCstr();		/* cstring _ tempCstr(macstring) */
    char *Temp_Str = 0;
    
    struct P_Str *MACstring();  /* Macstring _ MACstring(cstring) */
    struct P_Str *tempMACstr(); /* Macstring _ tempMACstr(cstring)) */
  
  /* Declared Elsewhere */
  
    extern char *apstr();
    extern char *getmem();
    

/* Code */
  
  static int asmprocs()
    {
    #asm
    
    XREF RETMEM
    XREF COPYSTRING
    XREF LENGTH
    Module 'ConcatString'
    ;char *ConcatString(str1, str2)
      ;char *str1, *str2;
      ;{
      ;int size;
      ;char *str;
      ;if (str1 == 0)  return CloneString(str2);
      ;if (str2 == 0)  return CloneString(str1);
      ;size = length(str1) + length(str2);
      ;str = getmem(size+1);
      ;copystring(str1, str);
      ;return apstr(str, str2);
      ;};
      
      XDEF CONCATSTRING
      CONCATSTRING:
	
	TST.L D0
	  BEQ RETCLONE1
	TST.L D1
	  BEQ RETCLONE
	MOVE.L D1,-(SP)	; STR2
	MOVE.L D0,-(SP)	; STR1
	MOVE.L D1,D0		; STR 2
	BSR LENGTH		; LENGTH OF STR2
	
	MOVE.W D0,D1		; LENGTH OF STR2
	MOVE.L (SP)+,D0	; STR1
	BSR.S STRCOPY		; COPY OF STR1
	
	MOVE.L (SP)+,D1	; STR 2
	BSR APSTR
	RTS
	
	RETCLONE1:
	  MOVE.L D1,D0
	RETCLONE:
	  BSR CLONESTRING
	  RTS
      
      STRCOPY:
	; D0 = ADDRESS OF STRING
	; D1 = EXTRA SPACE TO GET
	; RETURN ADDRESS OF COPY IN A0 AND D0
	MOVE.L D0,-(SP)	; STRING
	MOVE.W	D1,-(SP)	; EXTRA LENGTH OF STRING
	BSR LENGTH		; LENGTH OF STR2
	ADD (SP)+,D0		; ADD IN LENGTH OF STR 1
	ADD #1,D0		; PLUS ONE FOR TERMINATING 0
	BSR GETMEM		; GET MEMORY IN A0
	MOVE.L A0,D1		; NEW STRING
	MOVE.L (SP)+,D0	; OLD STRING
	BSR COPYSTRING		; RETURNS ADDRESS OF COPY IN A0 AND D0
	RTS
    
    ;char *CloneString(str)
      ;char *str;
      ;{
      ;if (str != 0) 
	;if (str[0] != 0) 
	  ;{
	  ;char *result;
	  ;result = getmem(length(str)+1);
	  ;copystring(str, result);
	  ;return(result);
	  ;};
      ;return(0);
      ;};
      
      XDEF CLONESTRING
      CLONESTRING:
	
	TST.L D0
	  BEQ CLONERET
	MOVE.L D0,A0		; STRING
	TST.B (A0)		; LENGTH = 0?
	  BEQ CLONERET
	CLR D1			; NO EXTRA BYTES
	BSR STRCOPY		; COPY IT
	RTS
	
	CLONERET:
	  SUB.L A0,A0
	  RTS
    
    ;struct P_Str *MACstring(oldstring)
      ;char *oldstring;
      ;{
      ;struct P_Str *newstring;
      ;int count;
      ;newstring =
	;(struct P_Str *)getmem((count = length(oldstring))+1);
      ;movebytes(newstring->count = count, newstring->contents, ;oldstring);
      ;return(newstring);
      ;};
      
      XDEF MACstring
      MACstring:
      
	MOVE.L D0,-(SP)		; OLDSTRING
	BNE.S @1
	SUB.L A0,A0
	MOVE.L (SP)+,D0		; FLUSH OLDSTRING
	RTS
      @1:
	BSR LENGTH			; GET LENGTH
	MOVE.W D0,-(SP)		; LENGTH
	ADD #2,D0			; PLUS 2
	BSR GETMEM			; GET SOME SPACE
	MOVE.W (SP)+,D0		; LENGTH
	MOVE.B D0,(A0)+		; STORE IT IN COUNT FIELD
	MOVE.L A0,D1			; DEST
	MOVE.L (SP)+,D0		; STRING
	BSR COPYSTRING			; AND COPY THE STRING
	SUB #1,A0			; POINT TO START OF P_Str
	RTS
    
    ;struct P_Str *tempMACstr(str)
      ;char *str;
      ;{
      ;int count;
      ;retmem(Temp_Str);
      ;Temp_Str = (char *)MACstring(str);
      ;return (struct P_Str *)Temp_Str;
      ;};
      
      XDEF TEMPMACSTR
      TEMPMACSTR:
      
	MOVE.L D0,-(SP)		; SAVE STRING
	MOVE.L TEMP_Str(A5),D0
	BSR RETMEM			; RETURN OLD
	MOVE.L (SP)+,D0		; STRING
	BSR MACstring			; AND COPY THE STRING
	MOVE.L A0,TEMP_Str(A5)		; STORE IT
	RTS
    
    ;char *tempCstr(str)
      ;struct P_Str *str;
      ;{
      ;int count;
      ;retmem(Temp_Str);
      ;count = (int)str->count & 0xFF;
      ;Temp_Str = getmem(count+1);
      ;movebytes(count, Temp_Str, str->contents);
      ;Temp_Str[count] = 0;
      ;return (Temp_Str);
      ;};
      Module 'TempCStr'
      XDEF TEMPCSTR
      TEMPCSTR:
      
	MOVE.L D0,A0
	MOVE.B (A0)+,D0		; LENGTH
	MOVE.L A0,-(SP)		; STRING ADDRESS
	AND #$FF,D0
	MOVE.W D0,-(SP)		; LENGTH
	
	; RETURN OLD STRING
	  MOVE.L TEMP_Str(A5),D0
	  BSR RETMEM
	
	MOVE.W (SP),D0			; LENGTH
	ADD #1,D0
	BSR GETMEM			; GET SPACE
	MOVE.L A0,TEMP_Str(A5)		; SAVE IT
	MOVE.L A0,A2			; DEST
	MOVE.W (SP)+,D0		; NBYTES
	MOVE.L (SP)+,A1		; SOURCE
	TEMPSTRLP:
	  TST D0
	    BEQ.S TEMPSTRDONE
	  MOVE.B (A1)+,(A2)+
	  DBRA D0,TEMPSTRLP
	TEMPSTRDONE:
	  CLR.B (A2)		; TERMINATOR
	RTS
	
    
    #endasm
    };
  








