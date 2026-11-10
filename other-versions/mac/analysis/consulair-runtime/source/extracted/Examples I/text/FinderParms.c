// FinderParms.c	Andrew G. Shebanow	8/31/85
// Routines to emulate the Pascal calls which return finder information
// (e.g., file arguments, open or print, etc). Written to
// interface to Consulair's MacC compiler.
// Copyright 1985	HyperSoft	All Rights Reserved
// Modification History
//	9/9/85	Moved to C version			(AGS)
//	4/17/86	Removed Finder args manipulation code	(AGS)

#asm

	INCLUDE MACTRAPS.D
	INCLUDE SYSEQU.D
	INCLUDE TOOLEQU.D

; Routines declared here:
	XDEF CountAppFiles
	XDEF GetAppFiles
	XDEF ClrAppFiles
	XDEF GetAppName
	XDEF GetFndrName
	XDEF SetFndrName
	XDEF LOCFindIndex

	SModule 'FindIndex'

; LOCFindIndex
;
;	finds the nth AppFile record.
;
; INPUT:
;	A0.L	pointer to AppParms
;	D0.W	index (1..count)
; OUTPUT:
;	A1.L	pointer to AppFile data or 0 if not found

LOCFindIndex
	MOVEM.L	A2-A4,-(SP)	; save regs
	MOVE.L	0,A1			; set result to 0
	TST	D0			; test for legal index
	BLE	FindXit
	CMP	2(A0),D0
	BGT	FindXit

	LEA	4(A0),A2		; start of first AppFile
	MOVE	D0,D1			; D1 is loop counter
@1	SUBQ	#1,D1			; index from 0
	BEQ	@2			; if 0 we are done

	ADD.L	#8,A2			; start of filename string
	MOVE.B	(A2),D2			; D2 gets filename size
	AND.L	#$0FF,D2		; mask off high bits
	ADDQ.L	#1,D2			; plus one more for size byte
	BTST	#0,D2			; test for pad byte
	BEQ	@3			; if odd count, we must pad
	ADDQ.L	#1,D2			; add one for pad byte

@3	ADD.L	D2,A2			; add string size to address
	BRA	@1

@2	MOVE.L	A2,A1			; store in result

FindXit	MOVEM.L	(SP)+,A2-A4		; restore regs
	RTS

	SModule 'CountAppFiles'

; void CountAppFiles(message,count)
; short *message;	(D0)
; short *count;		(D1)

CountAppFiles:
	MOVEM.L	A0-A2,-(SP)	; save regs
	MOVE.L	AppParmHandle,A0
	MOVE.L	(A0),A0		; A0 points to AppParms
	MOVE.L	D0,A1		; A1 points to message
	MOVE.L	D1,A2		; A2 points to count
	MOVE	(A0),(A1)	; save into message
	MOVE	2(A0),(A2)	; save into count
	MOVEM.L	(SP)+,A0-A2	; restore regs
	RTS

	SModule 'GetAppFiles'

; void GetAppFiles(index,appFile)
; short index;		(D0)
; AppFile *appFile;	(D1)

GetAppFiles:
	MOVEM.L	A0-A2,-(SP)	; save regs
	MOVE.L	AppParmHandle,A0
	MOVE.L	(A0),A0			; A0 points to AppParms
	MOVE.L	D1,A2			; A2 points to appFile
	JSR	LOCFindIndex		; find index
	CMP.L	#0,A1
	BEQ	@1			; if couldn't find, handle error
	; copy AppFile data from A1 to appFile
	MOVE.L	A1,A0			; source ptr
	MOVE.L	A2,A1			; dest ptr
	MOVE.L	8(A0),D0		; put str len in D0
	AND.L	#$0FF,D0		; mask hight bytes
	ADDQ.L	#1,D0
	BTST	#0,D0
	BEQ	@2			; if odd number of bytes...
	ADDQ.L	#1,D0			; pad with additional byte

@2	ADD.L	#8,D0			; add space for other data
	_BlockMove

@1	MOVEM.L	(SP)+,A0-A2		; restore regs
	RTS

	SModule 'ClrAppFiles'

; void ClrAppFiles(index)
; short index;		(D0)

ClrAppFiles:
	MOVEM.L	A0-A1,-(SP)		; save regs
	MOVE.L	AppParmHandle,A0
	MOVE.L	(A0),A0			; A0 points to AppParms
	JSR	LOCFindIndex		; find index
	CMP.L	#0,A1
	BEQ	@1
	MOVE.L	#0,2(A1)		; clear out fType field
@1	MOVEM.L	(SP)+,A0-A1		; restore regs
	RTS

	SModule 'GetAppName'

; void GetAppName(appName)
; StringPtr appName;		(D0)
;
;	return name of current application

GetAppName
	MOVEM.L	A0-A1,-(SP)
	TST.L	D0
	BEQ	@1		; if string pointer is null, return

	LEA	CurApName,A0	; src <- CurApName global
	MOVE.L	D0,A1		; dst <- appName
	MOVE.B	(A0),D0		; get string size
	AND.L	#$0FF,D0
	ADDQ.L	#1,D0		; add 1 for size byte

	_BlockMove		; copy the string

@1	MOVEM.L	(SP)+,A0-A1
	RTS

	SModule 'GetFndrName'

; GetFndrName(fndrName)
; StringPtr fndrName;		(D0)
;
;	return name of current finder.
;

GetFndrName
	MOVEM.L	A0-A1,-(SP)
	TST.L	D0
	BEQ	@1		; if string pointer is null, return

	LEA	FinderName,A0	; src <- FinderName
	MOVE.L	D0,A1		; dst <- fndrName
	MOVE.B	(A0),D0		; get string size
	AND.L	#$0FF,D0
	ADDQ.L	#1,D0		; add 1 for size byte
	
	_BlockMove		; copy the string

@1	MOVEM.L	(SP)+,A0-A1
	RTS

	SModule 'SetFndrName'

; SetFndrName(fndrName)
; StringPtr fndrName;		(D0)
;
;	set current finder.
;

SetFndrName
	MOVEM.L	A0-A1,-(SP)
	TST.L	D0
	BEQ	@1		; if string pointer is null, return

	MOVE.L	D0,A0		; src <- fndrName
	LEA	FinderName,A1	; dst <- FinderName global
	MOVE.B	(A0),D0		; get string size

	CMP.B	#15,D0
	BGT	@1		; if string to big, do nothing

	AND.L	#$0FF,D0
	ADDQ.L	#1,D0		; add 1 for size byte

	_BlockMove		; copy the string

@1	MOVEM.L	(SP)+,A0-A1
	RTS

#endasm

/********************* end of FinderParms.c *********************/
