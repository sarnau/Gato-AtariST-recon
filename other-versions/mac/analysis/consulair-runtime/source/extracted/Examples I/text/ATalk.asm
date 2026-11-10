; ATalk.asm		Gijs Mos
; Copyright 1985 Gijs Mos, All rights reserved.
;
; AppleTalk glue routines for MacC.
; Requires Consulair C 4.00 or greater.
;
; These routines merely push a pascal-type parameter list and a 
; function code. THE ACTUAL WORK IS DONE BY THE 'atpl' RESOURCE
; AS PROVIDED IN THE APPLE SOFTWARE SUPPLEMEMT. THESE ROUTINES WILL
; NOT WORK IF THE 'atpl' RESOURCE IS NOT PRESENT.
;
; 1/4/85	Integrated with IMLib Library	Andrew G. Shebanow
; 1/4/85	Added Comments			AGS
;
; Author's Notes (Edited by AGS):
;
; This is the first part of the Appletalk glue. The LAP routines
; have been tested. Some of the NBP routines too. The rest is not
; yet tested. I'm currently completing some test programs.
;
; LAPRdCancel leaves a word of junk on the stack. The word is removed
; by the glue routine. If apple comes with a new atpl release the 
; glue routine must be modified (probably). Other suspect areas are the
; declarations of odd sized types in the header file (Str32). I couldn't
; find out what Lisa pascal does with padding of these beasts. 
;

	INCLUDE	SysErr.Txt
	INCLUDE	ToolEqu.D
	INCLUDE MacTraps.D
	INCLUDE SysEqu.D

; ATALKLD: Workhorse routine: makes sure that the atpl resource
; has been loaded and then makes a call into the resource itself.
; Resource has a single entry point.


ATALKLD:	MOVE.B	D7,-(SP)	; Push functioncode

; Find out if the 'atpl' resource is loaded

	MOVE.W	$E0,A0
	CMPA.W	ROMBase,A0
	BCC	LOADIT		; Jif atpl not loaded
	MOVE.L	$E0,A0
	MOVE.L	(A0),A0
	MOVE.L	(A0),A0
	TST.L	(A0)
	BNE.S	LOADED		; Jif atpl loaded
	
; Load the 'atpl' resource

LOADIT:	SUBQ.W	#2,SP		; Make room for INTEGER function result
	MOVE.L	#'atpl',-(SP)	; Set resource type
	_CountResources		; Count them
	MOVE.W	(SP)+,D0	; D0 = #atpl resources
	BEQ.S	TILT2		; If no such resources
	SUBQ	#4,SP		; Make room for Handle function result
	MOVE.L	#'atpl',-(SP)	; Set resource type
	MOVE.W	D0,-(SP)	; Get higest indexed one
	_GetIndResource		; Read into core
	MOVE.L	(SP)+,D0	; Save handle to atpl resource
	BEQ.S	TILT1		; If some error occured
	; should the atpl resHandle be locked here for safety?
	MOVE.L	D0,A0
	MOVE.B	#$23,-(SP)	; append 'atpl' init order  code

; Enter the 'atpl' resource

LOADED:	MOVE.L	(A0),-(SP)	; Form address
	CLR.B	(SP)
	RTS			; Enter resource

TILT1:	MOVE.W	ResErr,D0	; Load OS error
	BNE.S	TILT3		; Jif none found
TILT2:	MOVE.W	#resNotFound,D0	; Default to resNotFound  
TILT3:	MOVEQ	#0,D2
	MOVEQ	#0,D1
	MOVE.B	(SP)+,D2	; Order code
	MOVE.L	(SP)+,A1	; Return address
	LEA	NPARS,A0
	MOVE.B	(A0,D2),D1	; #parameter bytes on stack
	ADDA.W	D1,SP		; void parameters
	CMPI.W	#$22,D2		; RemoveHD is procedure
	BEQ.S	TILT5
	CMPI.W	#1,D2		; Must return OSErr
	BGT.S	TILT4
	CLR.W	D0		; Or boolean
TILT4:	MOVE.W	D0,(SP)
TILT5:	JMP	(A1)		; Return
	
; Table, indexed with function code, containing the # of parameter bytes

;				  Function		Code

NPARS	DC.B	$00		; IsMPPOpen		 0
	DC.B	$00		; IsATPOpen		 1
	DC.B	$00		; MPPOpen		 2 
	DC.B	$00		; MPPClose		 3
	DC.B	$06		; LAPOpenProtocol	 4
	DC.B	$02		; LAPCloseProtocol	 5
	DC.B	$06		; LAPWrite		 6
	DC.B	$06		; LAPRead		 7
	DC.B	$04		; LAPRdCancel		 8
	DC.B	$08		; DDPOpenSocket		 9
	DC.B	$02		; DDPCloseSocket	 A
	DC.B	$08		; DDPWrite		 B
	DC.B	$08		; DDPRead		 C
	DC.B	$04		; DDPRdCancel		 C
	DC.B	$00		; ATPLoad		 E
	DC.B	$00		; ATPUnload		 F
	DC.B	$08		; ATPOpenSocket		10
	DC.B	$02		; ATPCloseSocket	11
	DC.B	$06		; ATPSndRequest		12
	DC.B	$06		; ATPRequest		13
	DC.B	$06		; ATPReqCancel		14
	DC.B	$06		; ATPGetRequest		15
	DC.B	$06		; ATPSndRsp		16
	DC.B	$04		; ATPAddRsp		17
	DC.B	$06		; ATPResponse		18
	DC.B	$06		; ATPRspCancel		19
	DC.B	$06		; NBPRegister		1A
	DC.B	$06		; NBPLookup		1B
	DC.B	$10		; NBPExtract		1C
	DC.B	$06		; NBPConfirm		1D
	DC.B	$04		; NBPRemove		1E
	DC.B	$00		; NBPLoad		1F
	DC.B	$00		; NBPUnload		20
	DC.B	$08		; GetNodeAddress	21
	DC.B	$00		; RemoveHD		22

ATALKDO_A
	SUBQ	#2,SP		; Room for OSErr result
	MOVE.L	D0,-(SP)	; ABRecHandle abRecord
	MOVE.W	D1,-(SP)	; char async
	BRA	ATALKDO
ATALKDO_0
	SUBQ	#2,SP		; Make room for function result
ATALKDO
	JSR	ATALKLD		; Perform function
	MOVE.W	(SP)+,D0	; Return OSErr or Boolean to caller
	EXT.L	D0
	RTS

; MPP Routines

;
; char IsMppOpen()
;

	XDEF	IsMPPOpen
IsMPPOpen:
	MOVEQ	#$00,D7		; Function code	
	BRA	ATALKDO_0

;
; OSErr MPPOpen()
;

	XDEF	MPPOpen
MPPOpen:
	MOVEQ	#$02,D7		; Function code
	BRA	ATALKDO_0

;
; OSErr MPPClose()
;

	XDEF	MPPClose
MPPClose:
	MOVEQ	#$03,D7		; Function code
	BRA	ATALKDO_0

;  LAP Routines 

;
; OSErr LAPOpenProtocol(theLAPType,protoPtr)
; char theLAPType;		(D0.B)
; Ptr protoPtr;			(D1.L)
;

	XDEF	LAPOpenProtocol
LAPOpenProtocol:
	SUBQ	#2,SP		; Room for OSErr result
	MOVE.B	D0,-(SP)	; char theLAPType
	MOVE.L	D1,-(SP)	; Ptr protoPtr
	MOVEQ	#$04,D7		; Function code
	BRA	ATALKDO

;
; OSErr LAPCloseProtocol(theLAPType)
; char theLAPType;		(D0.B)
;

	XDEF	LAPCloseProtocol
LAPCloseProtocol:
	SUBQ	#2,SP		; Room for OSErr result
	MOVE.B	D0,-(SP)	; char theLAPType
	MOVEQ	#$05,D7		; Function code
	BRA	ATALKDO

;
; OSErr LAPWrite(abRecord,async)
; ABRecHandle abRecord;		(D0.L)
; char async;			(D1.B)
;

	XDEF	LAPWrite
LAPWrite:
	MOVEQ	#$06,D7		; Function code
	BRA	ATALKDO_A

;
; OSErr LAPRead(abRecord,async)
; ABRecHandle abRecord;		(D0.L)
; char async;			(D1.B)
;

	XDEF	LAPRead
LAPRead:
	MOVEQ	#$07,D7		; Function code
	BRA	ATALKDO_A

;
; OSErr LAPRdCancel(abRecord)
; ABRecHandle abRecord;		(D0.L)
;

	XDEF	LAPRdCancel
LAPRdCancel:
	SUBQ	#2,SP		; Room for OSErr result
	MOVE.L	D0,-(SP)	; ABRecHandle abRecord
	MOVEQ	#$08,D7		; Function code
;	BRA	ATALKDO	** Can''t do this due to bug in 'atpl'
	JSR	ATALKLD		; Do the hard work
	MOVE.W	(SP)+,D0	; Return OSErr or Boolean to caller
	EXT.L	D0
	ADDQ	#4,SP		; Bug leaves junk on stack --> remove
	RTS

;  DDP Routines 

;
; OSErr DDPOpenSocket(theSocket,sktListener)
; char *theSocket;		(D0.L)
; Ptr sktListener;		(D1.L)
;

	XDEF	DDPOpenSocket
DDPOpenSocket:
	SUBQ	#2,SP		; Room for OSErr result
	MOVE.L	D0,-(SP)	; char * theSocket
	MOVE.L	D1,-(SP)	; Ptr sktListener
	MOVEQ	#$09,D7		; Function code
	BRA	ATALKDO

;
; OSErr DDPCloseSocket(theSocket)
; char theSocket;		(D0.B)
;

	XDEF	DDPCloseSocket
DDPCloseSocket:
	SUBQ	#2,SP		; Room for OSErr result
	MOVE.W	D0,-(SP)	; char theSocket
	MOVEQ	#$0A,D7		; Function code
	BRA	ATALKDO

;
; OSErr DDPWrite(abRecord,doChecksum,async)
; ABRecHandle abRecord;		(D0.L)
; char doChecksum;		(D1.B)
; char async;			(D2.B)
;

	XDEF	DDPWrite
DDPWrite:	
	MOVEQ	#$0B,D7		; Function code
DDPRW:	SUBQ	#2,SP		; Room for OSErr result
	MOVE.L	D0,-(SP)	; ABRecHandle abRecord
	MOVE.W	D1,-(SP)	; char doChecksum  (W) / retCksumErrs (R)
	MOVE.W	D2,-(SP)	; char async
	BRA	ATALKDO

;
; OSErr DDPRead(abRecord,retCksumErrs,async)
; ABRecHandle abRecord;		(D0.L)
; char retCksumErrs;		(D1.B)
; char async;			(D2.B)
;

	XDEF	DDPRead
DDPRead:
	MOVEQ	#$0C,D7		; Function code
	BRA	DDPRW

;
; OSErr DDPRdCancel(abRecord)
; ABRecHandle abRecord;		(D0.L)
;

	XDEF	DDPRdCancel
DDPRdCancel:
	SUBQ	#2,SP		; Room for OSErr result
	MOVE.L	D0,-(SP)	; ABRecHandle abRecord
	MOVEQ	#$0D,D7		; Function code

;  ATP Routines 

;
; char IsATPOpen()
;

	XDEF	IsATPOpen
IsATPOpen:	
	MOVEQ	#$01,D7		; Function code
	BRA	ATALKDO_0

;
; OSErr ATPLoad()
;

	XDEF	ATPLoad
ATPLoad:
	MOVEQ	#$0E,D7		; Function code
	BRA	ATALKDO_0

;
; OSErr ATPUnload()
;

	XDEF	ATPUnload
ATPUnload:
	MOVEQ	#$0F,D7		; Function code
	BRA	ATALKDO_0

;
; OSErr ATPOpenSocket(addrRcvd,atpSocket)
; AddrBlock *addrRcvd;		(D0.L)
; char *atpSocket;		(D1.L)
;

	XDEF	ATPOpenSocket
ATPOpenSocket:
	SUBQ	#2,SP		; Room for OSErr result
	MOVE.L	D0,A0		; AddrBlock * addrRcvd
	MOVE.L	(A0),-(SP)	; (Pascal stuffs this into long)
	MOVE.L	D1,-(SP)	; char * atpSocket
	MOVEQ	#$10,D7		; Function code
	BRA	ATALKDO

;
; OSErr ATPCloseSocket(atpSocket)
; char atpSocket;		(D1.B)
;

	XDEF	ATPCloseSocket
ATPCloseSocket:
	SUBQ	#2,SP		; Room for OSErr result
	MOVE.W	D0,-(SP)	; char atpSocket
	MOVEQ	#$11,D7		; Function code
	BRA	ATALKDO

;
; OSErr ATPSndRequest(abRecord,async)
; ABRecHandle abRecord;		(D0.L)
; char async;			(D1.B)
;

	XDEF	ATPSndRequest
ATPSndRequest:
	MOVEQ	#$12,D7		; Function code
	BRA	ATALKDO_A

;
; OSErr ATPRequest(abRecord,async)
; ABRecHandle abRecord;		(D0.L)
; char async;			(D1.B)
;

	XDEF	ATPRequest
ATPRequest:
	MOVEQ	#$13,D7		; Function code
	BRA	ATALKDO_A

;
; OSErr ATPReqCancel(abRecord,async)
; ABRecHandle abRecord;		(D0.L)
; char async;			(D1.B)
;

	XDEF	ATPReqCancel
ATPReqCancel:
	MOVEQ	#$14,D7		; Function code
	BRA	ATALKDO_A

;
; OSErr ATPGetRequest(abRecord,async)
; ABRecHandle abRecord;		(D0.L)
; char async;			(D1.B)
;

	XDEF	ATPGetRequest
ATPGetRequest:
	MOVEQ	#$15,D7		; Function code
	BRA	ATALKDO_A

;
; OSErr ATPSndResp(abRecord,async)
; ABRecHandle abRecord;		(D0.L)
; char async;			(D1.B)
;

	XDEF	ATPSndResp
ATPSndResp:
	MOVEQ	#$16,D7		; Function code
	BRA	ATALKDO_A

;
; OSErr ATPAddRsp(abRecord)
; ABRecHandle abRecord;		(D0.L)
;

	XDEF	ATPAddRsp
ATPAddRsp:
	SUBQ	#2,SP
	MOVEQ	#$17,D7
	MOVE.L	D0,-(SP)	; ABRecHandle abRecord
	BRA	ATALKDO

;
; OSErr ATPResponse(abRecord,async)
; ABRecHandle abRecord;		(D0.L)
; char async;			(D1.B)
;

	XDEF	ATPResponse
ATPResponse:
	MOVEQ	#$18,D7		; Function code
	BRA	ATALKDO_A

;
; OSErr ATPRspCancel(abRecord,async)
; ABRecHandle abRecord;		(D0.L)
; char async;			(D1.B)
;

	XDEF	ATPRspCancel
ATPRspCancel:
	MOVEQ	#$19,D7		; Function code
	BRA	ATALKDO_A

;  NBP Routines 

;
; OSErr NBPRegister(abRecord,async)
; ABRecHandle abRecord;		(D0.L)
; char async;			(D1.B)
;

	XDEF	NBPRegister
NBPRegister:
	MOVEQ	#$1A,D7		; Function code
	BRA	ATALKDO_A

;
; OSErr NBPLookup(abRecord,async)
; ABRecHandle abRecord;		(D0.L)
; char async;			(D1.B)
;

	XDEF	NBPLookup
NBPLookup:
	MOVEQ	#$1B,D7		; Function code
	BRA	ATALKDO_A

;
; OSErr NBPExtract(theBuffer,numInBuf,whichOne,abEntity,address)
; Ptr theBuffer;		(D0.L)
; short numInBuf;		(D1.W)
; short whichOne;		(D2.W)
; EntityName *abEntity;		(D3.L)
; AddrBlock *address;		(D4.L)
;

	XDEF	NBPExtract
NBPExtract:
	SUBQ	#2,SP		; Room for OSErr result
	MOVE.L	D0,-(SP)	; Ptr theBuffer	
	MOVE.W	D1,-(SP)	; short numInBuf
	MOVE.W	D2,-(SP)	; short whichOne
	MOVE.L	D3,-(SP)	; EntityName * abEntity
	MOVE.L	D4,-(SP)	; AddrBlock * address
	MOVEQ	#$1C,D7		; Function code
	BRA	ATALKDO

;
; OSErr NBPConfirm(abRecord,async)
; ABRecHandle abRecord;		(D0.L)
; char async;			(D1.B)
;

	XDEF	NBPConfirm
NBPConfirm:
	MOVEQ	#$1D,D7		; Function code
	BRA	ATALKDO_A

;
; OSErr NBPRemove(abEntity)
; EntityPtr abEntity;		(D0.L)
;

	XDEF	NBPRemove
NBPRemove:
	SUBQ	#2,SP		; Room for OSErr result
	MOVE.L	D0,-(SP)	; EntityPtr abEntity
	MOVEQ	#$1E,D7		; Function code
	BRA	ATALKDO

;
; OSErr NBPLoad()
;

	XDEF	NBPLoad
NBPLoad:
	MOVEQ	#$1F,D7		; Function code
	BRA	ATALKDO_0

;
; OSErr NBPUnload()
;

	XDEF	NBPUnload
NBPUnLoad:
	MOVEQ	#$20,D7		; Function code
	BRA	ATALKDO_0

;
; OSErr GetNodeAddress(myNode,myNet)
; short *myNode;		(D0.W)
; short *myNet;			(D1.W)
;

	XDEF	GetNodeAddress
GetNodeAddress:
	SUBQ	#2,SP		; Room for OSErr result
	MOVE.L	D0,-(SP)	; short *myNode
	MOVE.L	D1,-(SP)	; short *myNet
	MOVEQ	#$21,D7		; Function code
	BRA	ATALKDO

;
; OSErr RemoveHD()
;
;	What does this do????
;

	XDEF	RemoveHD
RemoveHD:
	MOVEQ	#$22,D7		; Function code
	BRA	ATALKDO_0

	END

