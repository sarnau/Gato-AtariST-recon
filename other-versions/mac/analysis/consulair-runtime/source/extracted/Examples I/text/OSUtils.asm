*
* OSUtils.asm		Andrew G. Shebanow	11/27/85
*
*	Routines to emulate the [Pascal Only] calls defined
* in the OS Utilities section of Inside Macintosh for Consulair C.
* Also includes one routine for Vertical Retrace Manager.
*
* Copyright 1985 HyperSoft	All Rights Reserved
*

* Standard Includes:
	INCLUDE SysEqu.D
	INCLUDE MacTraps.D

* Defined here:
	XDEF Environs
	XDEF Restart
	XDEF SetUpA5
	XDEF RestoreA5
	XDEF GetTime
	XDEF SetTime
	XDEF GetDateTime
	XDEF GetSysPPtr
	XDEF GetVBLQHdr

*
* Environs(rom,machine)
* short *rom;		(D0.L)
* short *machine;	(D1.L)
*

; these constants are defined by Macintsoh Tech Note #16: MacWorks XL
RomVers	EQU	$400008
Machine EQU	$400009

	Module	'Environs'
Environs
	MOVEM.L	A0-A1,-(SP)	; save regs
	MOVE.L	D0,A0
	MOVE.L	D1,A0
	CLR.W	(A0)
	CLR.W	(A1)
	MOVE.B	RomVers,1(A0)	; save version into lsb of var
	MOVE.B	Machine,1(A1)	; save machine into lsb of var
	MOVEM.L	(SP)+,A0-A1	; restore regs
	RTS

*
* Restart()
*
* warning: doesn't eject disks, etc. Does Apple's do this stuff?
*

	Module	'Restart'
Restart
	MOVE.L	ROMBase,A0		; get ROM base address
	ADD.L	#$0A,A0			; Reboot Location here
	JMP	(A0)			; Restart machine
	RTS

*
* SetUpA5()
*

	Module	'A5SetupRestore'

SavedA5	DS.L	1

SetUpA5
	MOVE.L	A4,-(SP)		; save regs
	MOVE.L	A5,A4			; save old (and possibly wrong) A5
	MOVE.L	CurrentA5,A5		; get real A5 FIRST
	MOVE.L	A4,SavedA5(A5)		; NOW use as index to global
	MOVE.L	(SP)+,A4		; restore regs
	RTS

*
* RestoreA5()
*

RestoreA5
	MOVE.L	CurrentA5,A5		; make sure we are valid FIRST
	MOVE.L	SavedA5(A5),A5		; set to old value
	RTS

*
* GetTime(date)
* DateTimeRec *date;		(D0.L)
*

	Module	'GetTime'
GetTime
	MOVEM.L	D0/A0,-(SP)		; save regs
	MOVE.L	D0,A0
	MOVE.L	Time,D0
	_Secs2Date			; call trap
	MOVEM.L	(SP)+,D0/A0		; restore regs
	RTS

*
* SetTime(date)
* DateTimeRec *date;		(D0.L)
*

	Module	'SetTime'
SetTime
	MOVEM.L	D0/A0,-(SP)		; save regs
	MOVE.L	D0,A0
	_Date2Secs			; call trap
	_SetDateTime			; store that time
	MOVEM.L	(SP)+,D0/A0		; restore regs
	RTS

*
* GetDateTime(secs)
* long *secs;		(D0.L)
*

	Module	'GetDateTime'
GetDateTime
	MOVE.L	A0,-(SP)		; save A0
	MOVE.L	D0,A0
	MOVE.L	Time,(A0)		; get value of variable
	MOVE.L	(SP)+,A0		; restore A0
	RTS

*
* SysPPtr GetSysPPtr()
*

	Module	'GetSysPPtr'
GetSysPPtr
	MOVE.L	#SysParam,A0		; store pointer in A0
	RTS

*
* QHdrPtr GetVBLQHdr()
*

	Module 'GetVBLQhdr'
GetVBLQHdr
	MOVE.L	vblQueue,A0		; get address of queue ptr
	RTS

	END

*********************** end of OSUtils.ASM **************************
