; Packages.ASM		Andrew G. Shebanow		8/31/85
; Portions of this code Copyright 1984,1985 Consulair Corp.
;
; This file contains routines to emulate the high level calls
; for all of the Macintosh packages (with the exception of the SANE
; related ones). These interface routines have the same names
; and calling conventions as the routines in Inside Mac. 
;
; The Standard File package routines are built into the 
; Mac C Standard Library, the source file is stdfile.c.
;
; Copyright 1985 HyperSoft	All Rights Reserved
;
; Modifications:
;	10/18/85	Fixed StringToNum routine selector (AGS)
;

	INCLUDE MacTraps.D
	INCLUDE ToolEqu.D
	INCLUDE SysEqu.D

	; International Utilities
	XDEF IUDateString
	XDEF IUDatePString
	XDEF IUTimeString
	XDEF IUTimePString
	XDEF IUMetric
	XDEF IUGetIntl
	XDEF IUSetIntl
	XDEF IUCompString
	XDEF IUMagString
	XDEF IUEqualString
	XDEF IUMagIDString
	; Binary Decimal Conversion
	XDEF NumToString
	XDEF StringToNum
	; Disk Initialization
	XDEF DILoad
	XDEF DIUnload
	XDEF DIBadMount
	XDEF DIFormat
	XDEF DIVerify
	XDEF DIZero

	Module 'IntlTime'

; IUDateString(dateTime,form,theString)
; long dateTime;	(D0)
; DateForm form;	(D1)
; Str255 *theString;	(D2)

IUDateString
	MOVE.L	D0,-(SP)	; dateTime
	MOVE.W	D1,-(SP)	; form
	MOVE.L	D2,-(SP)	; theString
	MOVE	#0,-(SP)	; routine selector
	_Pack6
	RTS

; IUDatePString(dateTime,form,theString,intlParam)
; long dateTime;	(D0)
; DateForm form;	(D1)
; Str255 *theString;	(D2)
; Handle intlParam;	(D3)

IUDatePString
	MOVE.L	D0,-(SP)	; dateTime
	MOVE.W	D1,-(SP)	; form
	MOVE.L	D2,-(SP)	; theString
	MOVE.L	D3,-(SP)	; intlParam
	MOVE	#14,-(SP)	; routine selector
	_Pack6
	RTS

; IUTimeString(dateTime,wantSeconds,theString)
; long dateTime;	(D0)
; short wantSeconds;	(D1)	(actually boolean)
; Str255 *theString	(D2)

IUTimeString
	MOVE.L	D0,-(SP)	; dateTime
	MOVE.B	D1,-(SP)	; wantSeconds (BOOLEAN)
	MOVE.L	D2,-(SP)	; theString
	MOVE	#2,-(SP)	; routine selector
	_Pack6
	RTS

; IUTimePString(dateTime,wantSeconds,theString,intlParam)
; long dateTime;	(D0)
; short wantSeconds;	(D1)	(actually boolean)
; Str255 *theString	(D2)
; Handle intlParam;	(D3)

IUTimePString
	MOVE.L	D0,-(SP)	; dateTime
	MOVE.B	D1,-(SP)	; wantSeconds
	MOVE.L	D2,-(SP)	; theString
	MOVE.L	D3,-(SP)	; intlParam
	MOVE	#16,-(SP)	; routine selector
	_Pack6
	RTS

	Module 'IntlMisc'

; char IUMetric()	(actually boolean)

IUMetric
	MOVE.B	#0,-(SP)	; save space for result
	MOVE	#4,-(SP)	; routine selector
	_Pack6
	MOVE.B	(SP)+,D0	; get result
	RTS			; result in D0???

; Handle IUGetIntl(theID)
; short theID;		(D0)

IUGetIntl
	MOVE.L	#0,-(SP)	; save space for result
	MOVE.W	D0,-(SP)	; theID
	MOVE	#6,-(SP)	; routine selector
	_Pack6
	MOVE.L	(SP)+,A0	; save result in A0
	RTS

; IUSetIntl(refNum,theID,intlParam)
; short refNum;		(D0)
; short theID;		(D1)
; Handle intlParam;	(D2)

IUSetIntl
	MOVE.W	D0,-(SP)	; refnum
	MOVE.W	D1,-(SP)	; theID
	MOVE.L	D2,-(SP)	; intlParam
	MOVE	#8,-(SP)	; routine selector
	_Pack6
	RTS

	Module 'IntlString'

; short IUCompString(aStr,bStr)
; Str255 *aStr;		(D0)
; Str255 *bStr;		(D1)

IUCompString
	MOVE.L	D0,A0		; get pointer to string
	MOVE.B	(A0)+,D2	; D2 = aLen
	MOVE.L	A0,D0		; D0 = first char of aStr
	MOVE.L	D1,A0
	MOVE.B	(A0)+,D3	; D3 = bLen
	MOVE.L	A0,D1		; D1 = first char of bStr
	BSR	IUMagString
	RTS			; result in D0

; short IUMagString(aStr,bStr,aLen,bLen)
; char *aStr;		(D0)
; char *bStr;		(D1)
; short aLen;		(D2)
; short bLen;		(D3)

IUMagString
	MOVE.W	#0,-(SP)	; save space for result
	MOVE.L	D0,-(SP)	; aStr
	MOVE.L	D1,-(SP)	; bStr
	MOVE.W	D2,-(SP)	; aLen
	MOVE.W	D3,-(SP)	; bLen
	MOVE	#10,-(SP)	; routine selector
	_Pack6
	MOVE.W	(SP)+,D0
	RTS			; result in D0

; short IUEqualString(aStr,bStr)
; Str255 *aStr;		(D0)
; Str255 *bStr;		(D1)

IUEqualString
	MOVE.L	D0,A0		; get pointer to string
	MOVE.B	(A0)+,D2	; D2 = aLen
	AND.L	#$0FF,D2
	MOVE.L	A0,D0		; D0 = first char of aStr
	MOVE.L	D1,A0
	MOVE.B	(A0)+,D3	; D3 = bLen
	AND.L	#$0FF,D3
	MOVE.L	A0,D1		; D1 = first char of bStr
	BSR	IUMagIDString
	RTS			; result in D0

; short IUMagIDString(aStr,bStr,aLen,bLen)
; char *aStr;		(D0)
; char *bStr;		(D1)
; short aLen;		(D2)
; short bLen;		(D3)

IUMagIDString
	MOVE.W	#0,-(SP)	; save space for result
	MOVE.L	D0,-(SP)	; aStr
	MOVE.L	D1,-(SP)	; bStr
	MOVE.W	D2,-(SP)	; aLen
	MOVE.W	D3,-(SP)	; bLen
	MOVE	#12,-(SP)	; routine selector
	_Pack6
	MOVE.W	(SP)+,D0
	RTS			; result in D0

	Module 'Binary2Decimal'

; NumToString(theNum,theString)
; long theNum;		(D0)
; Str255 *theString	(D1)

NumToString
	MOVE.L	A0,-(SP)	; save A0
	MOVE.L	D1,A0		; theString
	MOVE	#0,-(SP)	; routine selector
	_Pack7
	MOVE.L	(SP)+,A0	; restore A0
	RTS

; StringToNum(theString,theNum)
; Str255 *theString;	(D0)
; long *theNum;		(D1)

StringToNum
	MOVE.L	D1,-(SP)	; save D1
	MOVE.L	D0,A0		; A0 -> theString
	MOVE	#1,-(SP)	; routine selector
	_Pack7
	MOVE.L	(SP)+,A0	; move old D1 into A0
	MOVE.L	D0,(A0)		; save result
	RTS

	Module 'DiskInit'

; DILoad()

DILoad
	MOVE	#2,-(SP)		; routine selector
	_Pack2
	RTS

; DIUnload()

DIUnload
	MOVE	#4,-(SP)		; routine selector
	_Pack2
	RTS

; short DIBadMount(where,evtMessage)
; Point *where;		(D0)
; long evtMessage;	(D1)

DIBadMount
	MOVE.W	#0,-(SP)		; save space for result
	MOVE.L	D0,A0			; convert point to long
	MOVE.L	(A0),-(SP)		; where
	MOVE.L	D1,-(SP)		; evtMessage
	MOVE	#0,-(SP)		; routine selector
	_Pack2
	MOVE.W	(SP)+,D0
	RTS				; D0 contains error

; short DIFormat(drvNum)
; short drvNum;		(D0)

DIFormat
	MOVE.W	#0,-(SP)		; save space for result
	MOVE.W	D0,-(SP)		; drvNum
	MOVE	#6,-(SP)		; routine selector
	_Pack2
	MOVE.W	(SP)+,D0
	RTS				; D0 contains error

; short DIVerify(drvNum)
; short drvNum;		(D0)

DIVerify
	MOVE.W	#0,-(SP)		; save space for result
	MOVE.W	D0,-(SP)		; drvNum
	MOVE	#8,-(SP)		; routine selector
	_Pack2
	MOVE.W	(SP)+,D0
	RTS				; D0 contains error

; short DIZero(drvNum,volName)
; short drvNum;		(D0)
; Str255 *volName;	(D1)

DIZero
	MOVE.W	#0,-(SP)		; save space for result
	MOVE.W	D0,-(SP)		; drvNum
	MOVE.L	D1,-(SP)		; volName
	MOVE	#10,-(SP)		; routine selector
	_Pack2
	MOVE.W	(SP)+,D0
	RTS				; D0 contains error

	END

