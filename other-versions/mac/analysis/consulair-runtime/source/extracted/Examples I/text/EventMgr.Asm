; EventMgr.asm		Andrew G. Shebanow		11/27/85
;	Glue code for the Event Manager (both Toolbox and OS level).
; Implements the [Pascal Only] calls defined in Inside Mac.
;	For the IMLib library, using Mac C calling conventions.
; Copyright 1985 HyperSoft All Rights Reserved

; Standard includes
	INCLUDE SysEqu.D

; Defined here:
	XDEF GetCaretTime
	XDEF GetDblTime
	XDEF GetEvQHdr
	XDEF SetEventMask

;
; long GetCaretTime()
;

	Module 'GetCaretTime'
GetCaretTime
	MOVE.L	CaretTime,D0		; just get it
	RTS

;
; long GetDblTime()
;

	Module 'GetDblTime'
GetDblTime
	MOVE.L	DoubleTime,D0		; just get it
	RTS

;
; QHdrPtr GetEvQHdr()
;

	Module 'GetEvQHdr'
GetEvQHdr
	MOVE.L	EventQueue,A0		; This is defined as a 10 byte
					; area. Assuming that the first
					; longword is the QHdrPtr value.
					; Hopefully this is actually
					; the correct pointer to return.
	RTS

;
; SetEventMask(theMask)
; short theMask;	(D0.W)
;

	Module 'SetEventMask'
SetEventMask
	MOVE.L	A0,-(SP)		; save A0
	MOVE.L	#SysEvtMask,A0		; A0 -> the os global variable
	MOVE.W	D0,(A0)			; store mask
	MOVE.L	(SP)+,A0		; restore A0
	RTS

	END
