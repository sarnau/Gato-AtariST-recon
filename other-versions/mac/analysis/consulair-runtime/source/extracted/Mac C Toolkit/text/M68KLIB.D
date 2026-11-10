; M68KLIB.D

; COPYRIGHT 1984 CONSULAIR CORPORATION

; 8-Apr-85		Modified for floating point
; 6-Feb-85		New Prologue/Epilogue (RETX, SPERRLOC, etc)
; Sep 24, 1984 9:56 AM: ADDED MUL/DIV 

.CONSULAIR 2

; MUL/DIV MACROS
	
	MACRO SWAP_NON_MUL OP =
		IF '{OP|1:3}' <> 'MUL'
			EXG D0,D1
		ENDIF
		|
	
	; MUL/DIV ROUTINES ARE:
		
		; D1 = D0*D1
		; D1 = D0/D1
		; D0 = D0%D1
	
	MACRO D0Dx__ OP,R1 =
		EXG {R1},D1
		JSR {OP}
		IF '{OP|1:3}' = 'MOD'
			MOVE.L D0,D1
		ENDIF
		EXG {R1},D1
		|
	
	MACRO D1Dx__ OP,R1 =
		EXG {R1},D0
		SWAP_NON_MUL {OP}
		JSR {OP}
		IF '{OP|1:3}' <> 'MOD'
			MOVE.L D1,D0
		ENDIF
		EXG {R1},D0
		|
	
	MACRO DxD0__ OP,R0 =
		EXG {R0},D1
		SWAP_NON_MUL {OP}
		JSR {OP}
		IF '{OP|1:3}' <> 'MOD'
			MOVE.L D1,D0
		ENDIF
		MOVE.L {R0},D1
		|
	
	MACRO DxD1__ OP,R0 =
		EXG {R0},D0
		JSR {OP}
		IF '{OP|1:3}' = 'MOD'
			MOVE.L D0,D1
		ENDIF
		MOVE.L {R0},D0
		|
	
	MACRO DxDy__ OP,R0,R1 =
		EXG {R0},D0
		EXG {R1},D1
		JSR {OP}
		EXG {R1},D1
		EXG {R0},D0
		IF '{OP|1:3}' = 'MOD'
			MOVE.L {R0},{R1}
		ENDIF
		|
	
	MACRO MULDIV OP,R0,R1 =
		XREF {op}
		IF ({R0|1:1}+{R1|1:1}) = 1
			IF {R0|1:1}
				SWAP_NON_MUL {OP}
				JSR {OP}
				IF '{OP|1:3}' <> 'MOD'
					MOVE.L D1,D0
				ENDIF
			ELSE
				JSR {OP}
				IF '{OP|1:3}' = 'MOD'
					MOVE.L D0,D1
				ENDIF
			ENDIF
		ELSE
			IF {R0|1:1}				
				IF {R0|1:1} = 1
					D1Dx__ {OP},{R1}
				ELSE
					IF {R1|1:1}				
						IF {R1|1:1} = 1
							DxD1__ {OP},{R0}
						ELSE
							DxDy__ {OP},{R0},{R1}
						ENDIF
					ELSE
						DxD0__ {OP},{R0}
					ENDIF
				ENDIF
			ELSE
				D0Dx__ {OP},{R1}
			ENDIF
		ENDIF
		|
	
	MACRO MULS.L R0,R1 = MULDIV LMULS,{R0},{R1}|
	MACRO MULU.L R0,R1 = MULDIV LMULU,{R0},{R1}|
	MACRO DIVS.L R0,R1 = MULDIV LDIVS,{R0},{R1}|
	MACRO DIVU.L R0,R1 = MULDIV LDIVU,{R0},{R1}|
	MACRO MODS.L R0,R1 = MULDIV LMODS,{R0},{R1}|
	MACRO MODU.L R0,R1 = MULDIV LMODU,{R0},{R1}|
	MACRO MODS R1,R2=DIVS {R1},{R2}
		SWAP {R2}|
	MACRO MODU R1,R2=DIVU {R1},{R2}
		SWAP {R2}|
	
	MACRO RETX = UNLK A6
		RTS|
	MACRO STACKRETLOC	=	4|
	MACRO STACKERRLOC	=	-4|
	MACRO STACKERRSP	=	-8|
	
if usefloat

	xref _cp2b,_f2b,_d2b,_x2b
	xref _negcp,_negf,_negd,_negx
	
	xref _cp2c,_f2c,_d2c,_x2c
	xref _cp2i,_f2i,_d2i,_x2i
	xref _cp2l,_f2l,_d2l,_x2l
	xref _cp2u,_f2u,_d2u,_x2u
	
	xref _c2cp,_i2cp,_l2cp
	xref _c2f,_i2f,_l2f
	xref _c2d,_i2d,_l2d
	xref _c2x,_i2x,_l2x
	xref _uc2cp,_ui2cp,_ul2cp
	xref _uc2f,_ui2f,_ul2f
	xref _uc2d,_ui2d,_ul2d
	xref _uc2x,_ui2x,_ul2x
	
	xref _cp2f,_cp2d,_cp2x
	xref _d2cp,_d2f,_d2x
	xref _f2cp,_f2d,_f2x
	xref _x2cp,_x2f,_x2d
	
	endif
	
if usebitfields
	xref _getbits,_setbits
	endif
	
	
	