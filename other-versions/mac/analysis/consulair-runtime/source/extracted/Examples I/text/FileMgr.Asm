;	FileManager.ASM
;	Emulation of Pascal interface for high-level file manager routines.
;
;	Russ Wetmore for Star Systems Software, Inc.
;	Version 2.3	29 September 1985
;	Copyright 1985 Russ Wetmore All Rights Reserved
;	Device Manage Code and Queue Calls Copyright 1985,1986 HyperSoft
;
;	Many small modifications.	Andrew Shebanow
;	NOTE: eventually, this module should be fixed to allocate its
;	paramblock off the stack instead of as global data.
;	Currently they cannot be used inside a desk accessory.
;
;	UPDATE HISTORY:
;	04 Dec 1985 -	Added Device Manager calls
;	26 Sep 1985 -	Removed Self-modifying code
;	16 Sep 1985 -	Added queue related calls
;	11 Sep 1985 -	Added module statements for Consulair Linker.
;	 8 Jan 1986 -   Added device manager calls

; the MacC include file M68KLIB.D requires these EQU statements
; for floating point compilers (version 2.x or later)

usefloat	equ	0
usebitfields	equ	0

	Include	SysEqu.D		; I need system equates
	Include	MacTraps.D		; I need (want) trap macros
	Include FSEqu.D			; Need File Manager Equates
	Include M68KLIB.D		; (Consulair C macros)

; Global variables

	XDEF	paramBlock
	.ALIGN	2
paramBlock
	ds.L	20,0		;Globally accessable parameter block

; Support subroutines

; Clear parameter block to zeroes
	XDEF	clearPB
clearPB
	move	#20-1,D6		;max size of ioParam/FileParam/VolumeParam (in longs)
	lea	paramBlock(A5),A0	;Fetch => to start of block
@1	clr.L	(A0)+
	dbra	D6,@1
	rts

; Common subroutine to plug ioNamePtr and ioVRefNum fields
;	(and sets up parameter block for trap call to boot)
	XDEF	NameAndVref
NameAndVref
	move.L	D0,paramBlock+ioFileName(A5)
	move	D1,paramBlock+ioVRefNum(A5)
	lea	paramBlock(A5),A0
	rts

; Common subroutine to return volume name to user from parameter block
;	Assumes A1 points to user supplied Str255 struct
	XDEF	retvolName
retvolName	
	move.L	paramBlock+ioFileName(A5),A0
	; A1 already equals target address (volName)
	clr.L	D0
	move.B	(A0),D0			;fetch Pascal string length
	addq.L	#1,D0			;Plus 1 to offset for length byte
	_BlockMove
	rts

;
;	OSErr GetVInfo(drvNum, volName, vRefNum, freeBytes)
;	short drvNum;		(D0.W)
;	char *volName;		(D1.L)
;	short *vRefNum;		(D2.L)
;	long *freeBytes;	(D3.L)
;

	Module 'GetVInfo'
	XDEF	GetVInfo
GetVInfo	
	jsr	clearPB			;clear out parameter block
	movem.L	D1-D3,-(SP)		;save volName, vRefNum, freeBytes
	tst	D0			;drvNum given?
	bne.S	@1			;Yes
	; drvNum = 0, so we use vRefNum to determine volume
	move.L	D2,A2			;Gotta go indirect
	move	(A2),paramBlock+ioVRefNum(A5)
	bra.S	@2
@1	; if drvNum is negative, only use volName to determine volume
	bmi.S	@2			;Go if drvNum is negative
	; drvNum is positive, so use it to determine volume
	move	D0,paramBlock+ioVolIndex(A5)
@2	; In any case, stuff volName into parameter block
	move.L	D1,paramBlock+ioFileName(A5)
	lea	paramBlock(A5),A0	;Set up trap call
	_GetVolInfo
	movem.L	(SP)+,A1-A3		;fetch saved params
	move	D0,D4			;Save returned error
	move.L	A1,D0			;Was volName supplied?
	beq.S	@4			;Nope, go on
	jsr	retvolName
@4	move	paramBlock+ioVRefNum(A5),(A2)	;return volume reference number
	move.L	paramBlock+ioVAlBlkSiz(A5),D0	;freeBytes = size of alloc block
	move	paramBlock+ioVFrBlk(A5),D1	;...times number of free blocks
	ext.L	D1
	MULS.L	D0,D1			;(CONSULAIR MACRO)
	move.L	D1,(A3)
@3	move	D4,D0			;Fetch saved error code
	rts

;
;	OSErr GetVol(volName, vRefNum)
;	char *volName;		(D0.L)
;	short *vRefNum;		(D1.L)
;

	Module 'GetVol'
	XDEF	GetVol
GetVol
	jsr	clearPB
	movem.L	D0-D1,-(SP)		;Save params
	lea	paramBlock(A5),A0	;Set up trap call
	_GetVol
	movem.L	(SP)+,A1-A2		;Fetch saved params
	move	D0,D4			;Save returned error
	move.L	A1,D0			;volName supplied?
	beq.S	@1			;Nope, go on
	jsr	retvolName
@1	move	paramBlock+ioVRefNum(A5),(A2)	;return VRefNum
	move.l	D4,D0
	rts

;
;	OSErr SetVol(volName, vRefNum)
;	char *volName;		(D0.L)
;	short vRefNum;		(D1.W)
;

	Module 'SetVol'
	XDEF	SetVol
SetVol
	jsr	clearPB
	tst	D1			;vRefNum supplied?
	beq.S	@1			;Nope, go on
	; if vRefNum is non-zero, use it to determine volume
	move	D1,paramBlock+ioVRefNum(A5)
	bra.S	@2
@1:	; else, use volName to determine volume
	move.L	D0,paramBlock+ioFileName(A5)	
@2:	lea	paramBlock(A5),A0
	_SetVol
	rts

;
;	OSErr FlushVol(volName, vRefNum)
;	char *volName;		(D0.L)
;	short vRefNum;		(D1.W)
;

	Module 'FlushVol'
	XDEF	FlushVol
FlushVol
	move	#$A013,D2		; (_FlushVol)
	jsr	clearPB
	tst	D1			;vRefNum supplied?
	beq.S	@1			;Nope, go on
	; if vRefNum != 0, use to determine volume
	move	D1,paramBlock+ioVRefNum(A5)
	bra.S	@2
@1:	; else use volName to determine volume
	move.L	D0,paramBlock+ioFileName(A5)	
@2:	lea	paramBlock(A5),A0
	_FlushVol
	rts

;
;	OSErr UnmountVol(volName, vRefNum)
;	char *volName;		(D0.L)
;	short vRefNum;		(D1.W)
;

	Module 'UnmountVol'
	XDEF	UnmountVol
UnmountVol
	jsr	clearPB
	tst	D1			;vRefNum supplied?
	beq.S	@1			;Nope, go on
	; if vRefNum != 0, use it to determine volume
	move	D1,paramBlock+ioVRefNum(A5)
	bra.S	@2
@1:	; else use volName to determine volume
	move.L	D0,paramBlock+ioFileName(A5)	
@2:	lea	paramBlock(A5),A0
	_UnmountVol
	rts

;
;	OSErr Eject(volName, vRefNum)
;	char *volName;		(D0.L)
;	short vRefNum;		(D1.W)
;

	Module 'Eject'
	XDEF	Eject
Eject
	jsr	clearPB
	tst	D1			;vRefNum supplied?
	beq.S	@1			;Nope, go on
	; if vRefNum vRefNum != 0, use it to determine volume
	move	D1,paramBlock+ioVRefNum(A5)
	bra.S	@2
@1:	; else use volName to determine volume
	move.L	D0,paramBlock+ioFileName(A5)	
@2:	lea	paramBlock(A5),A0
	_Eject
	rts

;
;	OSErr Create(fileName, vRefNum, creator, fileType)
;	Str255 *fileName;	(D0.L)
;	short vRefNum;		(D1.W)
;	OSType creator;		(D2.L)
;	OSType fileType;	(D3.L)
;

	Module 'Create'
	XDEF	Create
Create:		
	jsr	clearPB
	movem.L	D2-D3,-(SP)		;Save OSTypes
	jsr	NameAndVref
	_Create
	movem.L	(SP)+,D2-D3		;Fetch saved OSTypes
	tst	D0			;Error occurred?
	bne.S	@1			;Yes, make like a tree and leaf
	move.L	D2,D0			;Test to see if either creator
	or.L	D3,D0			;...or fileType supplied
	beq.S	@1			;Nope, just exit quietly
	move.L	D3,paramBlock+ioFlUsrWds(A5)	;Set creator
	move.L	D2,paramBlock+ioFlUsrWds+4(A5)	;Set type
	lea	paramBlock(A5),A0
	_SetFileInfo
	@1:	rts

;
;	OSErr OpenRF(fileName, vRefNum, refNum)
;	Str255 *fileName;	(D0.L)
;	short vRefNum;		(D1.W)
;	short *refNum;		(D2.L)
;

	Module 'OpenRF'
	XDEF	OpenRF
OpenRF
	jsr	clearPB
	move.L	D2,A3			;Save => to refNum
	jsr	NameAndVref
	_OpenRF
	move	paramBlock+ioRefNum(A5),(A3)	;Pass back refNum
	rts

;
;	OSErr FSOpen(fileName, vRefNum, refNum)
;	Str255 *fileName;	(D0.L)
;	short vRefNum;		(D1.W)
;	short *refNum;		(D2.L)
;

	Module 'FSOpen'
	XDEF	FSOpen
FSOpen
	jsr	clearPB
	move.L	D2,A3				;Save address of refNum
	jsr	NameAndVref
	_Open
	move	paramBlock+ioRefNum(A5),(A3)	;Pass back refNum
	rts

;
;	OSErr FSRead(refNum, count, buffPtr)
;	short refNum;		(D0.W)
;	long *count;		(D1.L)
;	char *buffPtr;		(D2.L)
;

	Module 'FSRead'
	XDEF	FSRead
FSRead:
	jsr	clearPB
	move.L	D1,A3			;Gotta go indirect to get to count
	move	D0,paramBlock+ioRefNum(A5)	;Set up refNum
	move.L	(A3),paramBlock+ioReqCount(A5)	;Set up count
	move.L	D2,paramBlock+ioBuffer(A5)	;Set up buffPtr
	lea	paramBlock(A5),A0	;Set up trap call
	_Read
	move.L	paramBlock+ioActCount(A5),(A3)	;Return count
	rts

;
;	OSErr FSWrite(refNum, count, buffPtr)
;	short refNum;		(D0.W)
;	long *count;		(D1.L)
;	char *buffPtr;		(D2.L)
;

	Module 'FSWrite'
	XDEF	FSWrite
FSWrite:
	jsr	clearPB
	move.L	D1,A3			;Gotta go indirect to get to count
	move	D0,paramBlock+ioRefNum(A5)	;Set up refNum
	move.L	(A3),paramBlock+ioReqCount(A5)	;Set up count
	move.L	D2,paramBlock+ioBuffer(A5)	;Set up buffPtr
	lea	paramBlock(A5),A0	;Set up trap call
	_Write
	move.L	paramBlock+ioActCount(A5),(A3)	;Return count
	rts

;
;	OSErr GetFPos(refNum, filePos)
;	short refNum;		(D0.W)
;	long *filePos;		(D1.L)
;

	Module 'GetFPos'
	XDEF	GetFPos
GetFPos
	jsr	clearPB
	move.L	D1,A3
	move	D0,paramBlock+ioRefNum(A5)	;Set up refNum
	lea	paramBlock(A5),A0
	_GetFPos
	move.L	paramBlock+ioPosOffset(A5),(A3)	;Return filePos
	rts

;
;	OSErr SetFPos(refNum, posMode, posOff)
;	short refNum;		(D0.W)
;	short posMode;		(D1.W)
;	long posOff;		(D2.L)
;

	Module 'SetFPos'
	XDEF	SetFPos
SetFPos
	jsr	clearPB
	move	D0,paramBlock+ioRefNum(A5)
	move	D1,paramBlock+ioPosMode(A5)
	move.L	D2,paramBlock+ioPosOffset(A5)
	lea	paramBlock(A5),A0
	_SetFPos
	rts

;
;	OSErr GetEOF(refNum, logEOF)
;	short refNum;		(D0.W)
;	long *logEOF;		(D1.L)
;

	Module 'GetEOF'
	XDEF	GetEOF
GetEOF
	jsr	clearPB
	move.L	D1,A3
	move	D0,paramBlock+ioRefNum(A5)
	lea	paramBlock(A5),A0
	_GetEOF
	move.L	paramBlock+ioLEOF(A5),(A3)	;Return logEOF
	rts

;
;	OSErr SetEOF(refNum, filePos)
;	short refNum;		(D0.W)
;	long logEOF;		(D1.L)
;

	Module 'SetEOF'
	XDEF	SetEOF
SetEOF
	jsr	clearPB
	move	D0,paramBlock+ioRefNum(A5)
	move.L	D1,paramBlock+ioLEOF(A5)
	lea	paramBlock(A5),A0
	_SetEOF
	rts

;
;	OSErr FSAllocate(refNum, count)
;	short refNum;		(D0.W)
;	long count;		(D1.L)
;

	Module 'Allocate'
	XDEF	Allocate
Allocate
	jsr	clearPB
	move	D0,paramBlock+ioRefNum(A5)
	move.L	D1,paramBlock+ioReqCount(A5)
	lea	paramBlock(A5),A0
	_Allocate
	rts

;
;	OSErr FSClose(refNum)
;	short refNum;		(D0.W)
;

	Module 'FSClose'
	XDEF	FSClose
FSClose
	jsr	clearPB
	move	D0,paramBlock+ioRefNum(A5)
	lea	paramBlock(A5),A0
	_Close
	rts

;
;	OSErr GetFInfo(fileName, vRefNum, fndrInfo)
;	Str255 *fileName;	(D0.L)
;	short vRefNum;		(D1.W)
;	FInfo *fndrInfo;	(D2.L)
;

	Module 'GetFInfo'
	XDEF	GetFInfo
GetFInfo
	jsr	clearPB
	move.L	D2,A3
	jsr	NameAndVref
	_GetFileInfo
	lea	paramBlock+ioFlUsrWds(A5),A2
	move.L	(A2)+,(A3)+		; (faster than _BlockMove)
	move.L	(A2)+,(A3)+
	move.L	(A2)+,(A3)+
	move.L	(A2),(A3)
	rts

;
;	OSErr SetFInfo(fileName, vRefNum, fndrInfo)
;	Str255 *fileName;	(D0.L)
;	short vRefNum;		(D1.W)
;	FInfo *fndrInfo;	(D2.L)
;

	Module 'SetFInfo'
	XDEF	SetFInfo
SetFInfo
	jsr	clearPB
	jsr	NameAndVref
	move.L	D2,A1
	lea	paramBlock+ioFlUsrWds(A5),A2
	move.L	(A1)+,(A2)+		; (faster than _BlockMove)
	move.L	(A1)+,(A2)+
	move.L	(A1)+,(A2)+
	move.L	(A1),(A2)
	_SetFileInfo
	rts

;
;	OSErr SetFLock(fileName, vRefNum)
;	Str255 *fileName;	(D0.L)
;	short vRefNum;		(D1.W)
;

	Module 'SetFLock'
	XDEF	SetFLock
SetFLock
	jsr	clearPB
	jsr	NameAndVref
	_SetFilLock
	rts
		
;
;	OSErr RstFLock(fileName, vRefNum)
;	Str255 *fileName;	(D0.L)
;	short vRefNum;		(D1.W)
;

	Module 'RstFLock'
	XDEF	RstFLock
RstFLock
	jsr	clearPB
	jsr	NameAndVref
	_RstFilLock
	rts
		
;
;	OSErr FSDelete(fileName, vRefNum)
;	Str255 *fileName;	(D0.L)
;	short vRefNum;		(D1.W)
;

	Module 'FSDelete'
	XDEF	FSDelete
FSDelete
	jsr	clearPB
	jsr	NameAndVref
	_Delete
	rts

;
;	OSErr Rename(oldName, vRefNum, newName)
;	Str255 *oldName;	(D0.L)
;	short vRefNum;		(D1.W)
;	Str255 *newName;	(D2.L)
;

	Module 'Rename'
	XDEF	Rename
Rename
	jsr	clearPB
	jsr	NameAndVref
	move.L	D2,paramBlock+ioNewName(A5)
	_Rename
	rts

;
;	QHdrPtr GetFSQHdr()
;

	Module 'FSQueueCalls'
	XDEF	GetFSQHdr
GetFSQHdr
	move.l	fsQHdr,A0
	rts

;
;	QHdrPtr GetVCBQHdr()
;

	XDEF	GetVCBQHdr
GetVCBQHdr
	move.l	vcbQHdr,A0
	rts

;
;	QHdrPtr GetDrvQHdr()
;

	XDEF	GetDrvQHdr
GetDrvQHdr
	move.l	drvQHdr,A0
	rts

;
;	OSErr OpenDriver(name,refNum)
;	Str255 *name;		(D0.L)
;	short *refNum;		(D1.L)
;

	Module 'OpenDriver'
	XDEF	OpenDriver
OpenDriver
	jsr	clearPB
	move.L	D1,A3				;Save address of refNum
	jsr	NameAndVref
	clr.w	paramBlock+ioRefNum(A5)		; set the refnum back to 0
	lea	paramBlock(A5),A0
	_Open
	move	paramBlock+ioRefNum(A5),(A3)	;Pass back refNum
	rts

;
;	OSErr CloseDriver(refNum)
;	short refNum;		(D0.L)
;

	Module 'CloseDriver'
	XDEF	CloseDriver
CloseDriver
	jsr	clearPB
	move.w	D0,paramBlock+ioRefNum(A5)	; get refnum of driver
	lea	paramBlock(A5),A0
	_Close
	rts

;
;	OSErr Control(refNum,csCode,csParam)
;	short refNum;		(D0.L)
;	short csCode;		(D1.W)
;	Ptr   csParam;		(D2.W)
;

	Module 'Control'
	XDEF	Control
Control
	move.l	A3,-(SP)
	jsr	clearPB
	move.w	D0,paramBlock+ioRefNum(A5)	; get refnum of driver
	move.w	D1,paramBlock+csCode(A5)	; get cscode
	; now we have to copy csParam which is defined to have a
	; maximum length of 22 ($16) bytes in FSEqu.Txt (in a comment).
	; Note that this could cause a bus address error (theoretically)
	lea	paramBlock+csParam(A5),A1
	move.l	D2,A0
	move.l	#$16,D0
	_BlockMove				; copy the data
	lea	paramBlock(A5),A0
	_Control
	move.l	(SP)+,A3
	rts

;
;	OSErr Status(refNum,csCode,csParam)
;	short refNum;		(D0.L)
;	short csCode;		(D1.W)
;	Ptr   csParam;		(D2.W)
;

	Module 'Status'
	XDEF	Status
Status
	jsr	clearPB
	move.w	D0,paramBlock+ioRefNum(A5)	; get refnum of driver
	move.w	D1,paramBlock+csCode(A5)	; get cscode
	; now we have to copy csParam which is defined to have a
	; maximum length of 22 ($16) bytes in FSEqu.Txt (in a comment).
	; Note that this could cause a bus address error (theoretically)
	lea	paramBlock+csParam(A5),A1
	move.l	D2,A0
	move.l	#$16,D0
	_BlockMove				; copy the data
	lea	paramBlock(A5),A0
	_Status
	rts

;
;	OSErr KillIO(refNum)
;	short refNum;		(D0.L)
;

	Module 'KillIO'
	XDEF	KillIO
KillIO
	jsr	clearPB
	move.w	D0,paramBlock+ioRefNum(A5)	; get refnum of driver
	_KillIO
	rts

;
;	QHdrPtr GetDCtlQHdr(refNum)
;	short refNum;		(D0.L)
;

	Module 'GetDCtlQHdr'
	XDEF	GetDCtlQHdr
GetDCtlQHdr
	; get index into table: idx = -1 * (refNum + 1)
	addq.w	#1,D0			; increment D0
	neg.w	D0			; make refnum positive
	mulu	#4,D0			; multiply to get idx in bytes
	ext.l	D0			; convert to long
	move.l	uTableBase,A0		; address of unit table
	add.l	D0,A0			; get address of DCtl entry handle
	move.l	(A0),A0			; dereference
	lea	dCtlQueue(A0),A0	; get address of queue	
	rts

	END
