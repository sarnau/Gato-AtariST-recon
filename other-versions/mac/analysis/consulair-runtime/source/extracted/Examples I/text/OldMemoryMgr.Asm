;
; MemoryMgr.Asm		Andrew G. Shebanow	9/1/85
;
;	Routines to emulate the [NO TRAP MACRO] routines documented in
; the Memory Manager section of Inside Mac.
;
; The routine MaxApplZone was taken from the 8/85 issue of MacTutor Magazine
; and is copyrighted by MacTutor Magazine.
;
; Copyright 1985	HyperSoft	All Rights Reserved
;

	INCLUDE MacTraps.D
	INCLUDE SysEquX.D

	; Declared here:
	XDEF MaxApplZone
	XDEF SystemZone
	XDEF ApplicZone
	XDEF GZCritical
	XDEF GZSaveHnd
	XDEF TopMem
	XDEF MemError

; MaxApplZone()
;
; This routine from 8/85 issue of MacTutor magazine
;
; "MaxApplZone expands the application heap zone to the application heap
; limit without purging any blocks currently in the zone. If the zone
; already extends to the limit, it won't be changed"
;	Inside Macintosh spec of MaxApplZone

MinBlkSize	EQU	12	; minimum physical size of block

MaxApplZone
	MOVEM.L	A0-A1,-(SP)	; save regs
	MOVE.L	ApplLimit,A0	; A0 = application heap limit (ptr)
	MOVE.L	HeapEnd,A1	; A1 = addr of cur zone trailer
	MOVE.L	A0,D0
	SUB.L	A1,D0		; D0 = size of unused space (incl trailer)
	MOVEQ	#MinBlkSize,D1	; D1 = min phys size of a block
	CMP.L	D1,D0		; unused space < min block size?
	BLO.S	@0		; if so, can't expand zone, bye-bye
	MOVE.L	A0,HeapEnd	; update HeapEnd to heap limit
	MOVE.L	D0,(A1)		; unused space = free block (header = size)
	MOVE.L	ApplZone,A1	; A1 points to zone header
	MOVE.L	A0,(A1)		; ApplicZone->bkLim = heap limit
	MOVE.L	D1,(A0)		; make new zone trailer (free, size = min)
	ADD.L	D0,zcbFree(A1)	; update count of free bytes in zone
	MOVEM.L	(SP)+,A0-A1	; restore regs
@0	RTS

; THz SystemZone()

SystemZone
	MOVE.L	SysZone,A0	; SysZone is a pointer to system zone
	RTS

; THz ApplicZone()

ApplicZone
	MOVE.L	ApplZone,A0	; ApplZone is a pointer to applic zone
	RTS

; char GZCritical()

GZCritical
	MOVE.L	#1,D0		; default return is TRUE
	MOVE.L	GZMoveHnd,D1
	BEQ.S	@0
	MOVE.L	GZRootHnd,D1
	BEQ.S	@0
	MOVE.B	#0,D0		; return false
@0	RTS

; Handle GZSaveHnd()

GZSaveHnd
	MOVE.L	GZRootHnd,A0
	RTS

; Ptr TopMem()

TopMem
	MOVE.L	MemTop,A0
	RTS

; OSErr MemError()
; this routine always returns 0, since all MacC mem traps return the error
; immediately!

MemError
	MOVE.W	#0,D0		; always NoErr!!!
	RTS

	END
