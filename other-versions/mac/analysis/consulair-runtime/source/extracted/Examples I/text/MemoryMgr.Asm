;
; MemoryMgr.Asm		Andrew G. Shebanow	9/1/85
;
;	Routines to emulate the [NO TRAP MACRO] routines documented in
; the Memory Manager section of Inside Mac.
;
; Copyright 1985,1986	HyperSoft	All Rights Reserved
;
; Modifications:
;
; 10/18/85	Made MemError return value of variable in
;		Low Memory-- this only works with new ROM!
; 1/19/86	Removed MaxApplZone-- builtin to new roms
; 2/6/86	Added GetApplLimit
;

	INCLUDE MacTraps.D
	INCLUDE SysEqu.D

	; Declared here:
	XDEF SystemZone
	XDEF ApplicZone
	XDEF GZCritical
	XDEF GZSaveHnd
	XDEF TopMem
	XDEF MemError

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
;
; Note: this variable is NOT set in old ROMs, but it is set by the
; new ROM memory manager. This means that this function returns
; invalid results with the old ROM

MemError
	MOVE.W	$220,D0
	RTS

;
; Ptr GetApplLimit()	(Returns in A0!!!)
;

GetApplLimit
	MOVE.L	ApplLimit,A0
	RTS

	END
