;*********************************************************/
;*							 */
;*			STDSTR.ASM			 */
;*							 */
;*		Copyright Consulair Corp, 1984		 */
;*		    All Rights Reserved			 */
;*							 */
;*********************************************************/

; LIBRARY STRING FUNCTIONS

; COPYRIGHT 1984 CONSULAIR CORPORATION, ALL RIGHTS RESERVED
  
  ; isalpha
  ; isdigit
  ; islower
  ; isupper
  ; tolower
  ; toupper
  ; isspace
  ; strlen
  ; strcat
  ; strncat
  ; strcpy
  ; strncpy
  ; strcmp
  ; strncmp
  ; index
  ; Index
  ; rindex
  ; Rindex
  ; scanValue
  ; strsave

; CODE
  
  MACRO CLEARHI REG = SWAP {REG}
    CLR.W {REG}
    SWAP {REG}|
  
  ; CHARACTER TESTING AND CONVERSION
    
    XDEF ISDIGIT
    ISDIGIT:
      ; D0 = C
      
      CMP.B #"0,D0
	BLT.S RETFALSE
      CMP.B #"9,D0
	BLE.S RETTRUE
      
      RETFALSE:
	CLR D0
      
      RETTRUE: ; D0 IS NON-0
	TST D0			; SET Z FLAG
	RTS
    
    XDEF ISALPHA
    ISALPHA:
      
      CMP.B #"A,D0
	BLT RETFALSE
      CMP.B #"Z,D0
	BLE RETTRUE
      
    
    XDEF ISLOWER
    ISLOWER:
      CMP.B #"a,D0
	BLT RETFALSE
      CMP.B #"z,D0
	BLE RETTRUE
      BRA RETFALSE
    
    XDEF ISUPPER
    ISUPPER:
      
      CMP.B #"A,D0
	BLT RETFALSE
      CMP.B #"Z,D0
	BLE RETTRUE
      BRA RETFALSE
      
    XDEF TOUPPER
    TOUPPER:
      CMP.B #"a,D0
	BLT.S @1
      CMP.B #"z,D0
	BGT.S @1
      SUB #'a'-'A',D0
    @1:
      RTS
    
    XDEF TOLOWER
    TOLOWER:
      CMP.B #"A,D0
	BLT.S @1
      CMP.B #"Z,D0
	BGT.S @1
      ADD #'a'-'A',D0
    @1:
      RTS
    
    XDEF ISSPACE
    ISSPACE:
      ; D0 = C
      ; SAVES ALL REGS EXCEPT D0
      
      CMP.B #SPACE,D0
	BEQ.S @1
      CMP.B #TAB,D0
	BEQ.S @1
      CMP.B #LF,D0
	BEQ.S @1
      CMP.B #CR,D0
	BEQ.S @1
      CMP.B #FF,D0
	BEQ.S @1
      CLR D0
      RTS
      
      @1:
	MOVE #1,D0
	RTS
  
  ; int strlen(strptr)
    XDEF strlen
    strlen:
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
  ; char *strcat(str1, str2)
    XDEF strcat
    strcat:
      MOVE #$7FFF,D2
      ; ####FALL THROUGH#####
  
  ; char *strncat(str1, str2, n)
    ; ####FALL THROUGH#####
    XDEF strncat
    strncat:
      ; D0 = DEST
      ; D1 = SOURCE
      ; D2 = MAX COUNT
      
      TST.L D0
	BEQ.S APSTRRET
      TST.L D1
	BEQ.S APSTRRET
      
      MOVE.L D0,A0; STR1
      
      ; FIND END OF STR 1
      APSTRLP:
	TST.B (A0)+
	BNE APSTRLP
      
      SUBQ.L #1,A0; POINT TO 0
      MOVE.L D1,A1; STR2
      
      AND.W #$7FFF,D2
      APSTRLP1:
	SUB #1,D2
	  BMI.S @1
	MOVE.B (A1)+,(A0)+
	  BNE APSTRLP1
	  BRA.S APSTRRET
      
      @1:
	CLR.B (A0)
      
      APSTRRET:
	MOVE.L D0,A0; STR1
	RTS
  
  ; char *strcpy(str1, str2)
    XDEF strcpy
    strcpy:
      ; RETURN D0, A0 = STR1
      MOVE.L D0,A1; STR1
      MOVE.L D1,A0; STR2
      COPYSTRLP:
	MOVE.B (A0)+,(A1)+
	BNE COPYSTRLP
      BRA APSTRRET
  
  ; char *strncpy(str1, str2, n)
    XDEF strncpy
    strncpy:
      ; RETURN D0, A0 = STR1
      MOVE.L D0,A1; STR1
      MOVE.L D1,A0; STR2
      AND #$7FFF,D2
      
      COPYNSTRLP:
	SUB #1,D2
	  BLT APSTRRET		; DONE
	MOVE.B (A0),(A1)+		; STORE CHAR
	  BEQ COPYNSTRLP	; END OF STRING 2
	ADD #1,A0			; PAST CHARACTER
	BRA COPYNSTRLP
  
  ; boolean strcmp(str1, str2)
    XDEF strcmp
    strcmp:
      
      MOVE #$7FFF,D2
      
      ; ###FALL THROUGH###
  
  ; boolean strncmp(str1, str2, n)
    ; ###FALL THROUGH###
    
    XDEF strncmp
    strncmp:
      
      ; PRESERVES A2-A4/D2-D7
      MOVE.L D0,A0; STR1
      MOVE.L D1,A1; STR2
      AND #$7FFF,D2
      
      EQSTRLP:
	SUB #1,D2
	  BMI.S @3
	MOVE.B (A0)+,D0
	CMP.B (A1)+,D0
	  BNE.S @1
	TST.B D0
	BNE EQSTRLP
      
      @3: ; BY HERE, THEY ARE EQUAL
	CLR.L D0
	RTS
      
      @1:
	; BY HERE, THEY ARE UNEQUAL
	  BMI.S @2			; BRANCH IF STR1 < STR2
	MOVE.L #1,D0
	RTS
      
      @2:
	MOVE.L #-1,D0
	RTS
  
  ; char *index(str, chr)
  ; int index(str, chr)
    ; char *str;
    ; char chr;
     
    XDEF index
    index:
      ; RETURN CHAR * OR INT
      ; PRESERVE D2
      
      TST.L D0
	BEQ.S NO_FOUND
      MOVE.L D0,A0; STR
      CLR D0
      FINDCHARLP:
	ADDQ #1,D0
	CMP.B (A0),D1
	  BEQ.S FOUNDCHAR
	TST.B (A0)+
	BNE FINDCHARLP
      
    NO_FOUND:
      CLR.L D0; CHARACTER NOT IN STRING
      MOVE.L D0,A0
      
    FOUNDCHAR:
      SUB #1,D0
      EXT.L D0
      RTS
  
  ; char *rindex(str, chr)
  ; int rindex(str, chr)
    
    ; char *str;
    ; char chr;
    
    XDEF RINDEX
    RINDEX:
      ; RETURN CHAR * OR INT
      MOVE.L D0,-(SP)			; ORIGINAL PTR
      CLR.L -(SP)			; NEW PTR
      MOVE D1,D2			; CHAR
      
      RINDEX_LP:
	
	BSR INDEX
	TST.L D0
	  BMI.S RINDEX_DONE
	MOVE.L A0,(SP)			; NEW PTR
	ADD #1,A0			; ADVANCE POINTER
	MOVE.L A0,D0			; D0 = PTR
	MOVE D2,D1			; CHAR
	BRA RINDEX_LP
      
      RINDEX_DONE:
	
	MOVE.L (SP)+,A0		; NEW PTR
	MOVE.L A0,D0			; NEW PTR
	  BEQ.S @1			; CHAR NOT FOUND
	SUB.L (SP)+,D0			; ORIGINAL - NEW
	RTS
      
      @1:
	ADD #4,SP
	MOVE.L #-1,D0
	RTS
  
  ;int scanValue(str, width, base) 
    ;char *str;
    ; short width;
    ; short base;
    ;{ //convert a number in base
    ; if width > 0, then do that many chars max
    ;// return value
    
    XDEF SCANVALUE
    SCANVALUE:
    
      ; D0 = STREAM
      ; D1 = WIDTH
      ; D2 = BASE
      
      EXG D1,D2
      
      CLR.L D4		; D4 = ACCUMULATOR
      
      ; D0 = STREAM
      ; D1 = RADIX
      ; D2 = WIDTH
      ; D4 = ACCUMULATOR
      
      MOVEM.L D0/D1/D2/D4,-(SP)		; SAVE
      MOVE D1,-(SP)		; SAVE RADIX
      BSR DEBLANK
      MOVE (SP)+,D1		; RESTORE RADIX
      
      STRTOLONGLP:
	
	; D0 = CHARACTER
	; D1 = RADIX
	; STACK CONTAINS PARMS
	
	BSR DIGITVALUE
	EXT.L D0
	  BMI.S STRDONE
	
	MOVE.L D0,D3		; CHAR VALUE
	MOVEM.L (SP)+,D0/D1/D2/D4		; RECOVER
	
	
	STROK: 
	  ; D0 = STREAM
	  ; D1 = RADIX
	  ; D2 = WIDTH
	  ; D3 = CHAR VALUE
	  ; D4 = ACCUMULATOR
	  
	  ; DO HIGH ORDER PART OF ACCUM
	    
	    MOVE.L D4,D5;
	    SWAP D5;
	    MULU D1,D5
	    SWAP D5
	    CLR.W D5
	  
	  ; AND NOW THE LOW ORDER PART
	    
	    MULU D1,D4
	    ADD.L D5,D4
	    
	  ; AND ADD IN THE CHAR VALUE
	    ADD.L D3,D4
	  SUB #1,D2
	  MOVEM.L D0/D1/D2/D4,-(SP)	; SAVE
	  MOVE D2,-(SP)		; WIDTH
	  MOVE D1,-(SP)		; SAVE RADIX
	  BSR NEXTC
	  MOVE (SP)+,D1		; RESTORE RADIX
	  TST (SP)+			; WIDTH EXHAUSTED?
	    BNE STRTOLONGLP		; NOPE	
	
      STRDONE:
	MOVEM.L (SP)+,D0/D1/D2/D4		; RECOVER
	MOVE.L D4,D0 ; D0 _ ACCUMULATOR
	RTS
  
  ;char *strsave(str)
    ;char *str;
    ;{
    ;if str ne 0 then
      ;if str[0] ne 0 then
	;{
	;char *result;
	;result = getmem(length(str)+1);
	;copystring(str, result);
	;return(result);
	;};
    ;return(0);
    ;};
    
    XDEF STRSAVE
    STRSAVE:
      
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
    
    STRCOPY:
      ; D0 = ADDRESS OF STRING
      ; D1 = EXTRA SPACE TO GET
      ; RETURN ADDRESS OF COPY IN A0 AND D0
      MOVE.L D0,-(SP)	; STRING
      MOVE.W	D1,-(SP)	; EXTRA LENGTH OF STRING
      BSR STRLEN		; LENGTH OF STR2
      ADD (SP)+,D0		; ADD IN LENGTH OF STR 1
      ADD #1,D0		; PLUS ONE FOR TERMINATING 0
      BSR MALLOC		; GET MEMORY IN A0
      MOVE.L A0,D0		; NEW STRING
      MOVE.L (SP)+,D1	; OLD STRING
      BSR STRCPY		; RETURNS ADDRESS OF COPY IN A0 AND D0
      RTS








