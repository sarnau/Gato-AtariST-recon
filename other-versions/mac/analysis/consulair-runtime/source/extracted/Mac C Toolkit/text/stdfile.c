//	Stdfile.c	
//	© Copyright 1986 Consulair Corp.

//	Glue for MFS & HFS standard file interface
//	This file contains the glue routines for SFGetFile and SFPutFile.
//	Consult Mac Tech Support Tech Note #47 for info on HFS StdFile

#Options M
#include "packages.h"
      
SFGetFile(where, prompt, fileFilter, numTypes, typeList, dlgHook, reply)
	long *where;		// really address of a point
	struct PStr *prompt;
	ProcPtr fileFilter;
	short numTypes;
	SFTypeList *typeList;
	ProcPtr dlgHook;
	SFReply *reply;
	{
	#asm
	MOVE.L D0,A0
	MOVE.L (A0),-(SP)	; WHERE
	MOVE.L D1,-(SP)		; PROMPT
	MOVE.L D2,-(SP)		; FILTER PROC
	MOVE.W D3,-(SP)		; numTypes
	MOVE.L D4,-(SP)		; typeList
	MOVE.L D5,-(SP)		; dlgHook
	MOVE.L D6,-(SP)		; reply
	MOVE #2,-(SP)		; PARM
	DC.W $A9EA		; PACK3
	#endasm
	}

SFPutFile(where, prompt, origName, dlgHook, reply)
	long *where;		// really address of a point
	struct PStr *prompt;
	struct PStr *origName;
	ProcPtr dlgHook;
	SFReply *reply;
	{
	#asm
	MOVE.L D0,A0
	MOVE.L (A0),-(SP)	; WHERE
	MOVE.L D1,-(SP)		; PROMPT
	MOVE.L D2,-(SP)		; origName
	MOVE.L D3,-(SP)		; dlgHook
	MOVE.L D4,-(SP)		; reply
	MOVE #1,-(SP)		; PARM
	DC.W $A9EA			; PACK3
	#endasm
	}

SFPPutFile(where,prompt,origName,dlgHook,reply,dlgID,filterProc)
	long *where;
	struct PStr *prompt;
	struct PStr *origName;
	ProcPtr dlgHook;	
	SFReply *reply;
	short dlgID;
	ProcPtr filterProc;
	{
	#asm
	MOVE.L	D0,A0
	MOVE.L	(A0),-(SP)		; WHERE
	MOVE.L	D1,-(SP)		; PROMPT
	MOVE.L	D2,-(SP)		; origName
	MOVE.L	D3,-(SP)		; dlgHook
	MOVE.L	D4,-(SP)		; reply
	MOVE.W	D5,-(SP)		; dlgID
	MOVE.L	D6,-(SP)		; dlgHook
	MOVE	#3,-(SP)		; routine selector
	DC.W $A9EA			; PACK3
	#endasm
	}
	
SFPGetFile(where, prompt, fileFilter, numTypes, typeList,
			dlgHook, reply, dlgID, filterProc)
	long *where;
	struct PStr *prompt;
	ProcPtr fileFilter;
	short numTypes;
	SFTypeList *typeList;
	ProcPtr dlgHook;
	SFReply *reply;
	short dlgID;
	ProcPtr filterProc;		
	{
	#asm
	MOVE.L	D0,A0
	MOVE.L	(A0),-(SP)		; WHERE
	MOVE.L	D1,-(SP)		; PROMPT
	MOVE.L	D2,-(SP)		; FILTER PROC
	MOVE.W	D3,-(SP)		; numTypes
	MOVE.L	D4,-(SP)		; typeList
	MOVE.L	D5,-(SP)		; dlgHook
	MOVE.L	D6,-(SP)		; reply
	MOVE.W	10(A6),-(SP)		; dlgID
	MOVE.L	12(A6),-(SP)		; filterProc
	MOVE	#4,-(SP)		; routine selector
	DC.W $A9EA			; PACK3
	#endasm
	}
