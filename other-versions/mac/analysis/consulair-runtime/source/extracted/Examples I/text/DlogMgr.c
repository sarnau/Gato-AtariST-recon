// DlogMgr.c		Dave Burnard		??/??/85
// routines to emulate the [Pascal Only] routines from
// the Dialog Manager section of Inside Mac.

// Copyright 1985 Dave Burnard, All Rights Reserved
// 2/6/86	Added GetAlrtStage,ResetAlrtStage	AGS

/* no floating point, seperate routines into modules */
#Options +Z M

#include "Quickdraw.h"
#include "TextEdit.h"
#include "Dialog.h"
#include "Memory.h"

void DlgKey(c, tempDialog)
     char c;
     DialogPeek tempDialog;
     {
	if (tempDialog->textH != 0)
	  TEKey(c, tempDialog->textH);
     }

void DlgCut(tempDialog)
     DialogPeek	tempDialog;
     {
	if(tempDialog->textH != 0)
	  TECut(tempDialog->textH);
     }

void DlgCopy(tempDialog)
     DialogPeek	tempDialog;
     {
	if (tempDialog->textH != 0)
	  TECopy(tempDialog->textH);
     }

void DlgPaste(tempDialog)
     DialogPeek	tempDialog;
     {
	if (tempDialog->textH != 0)
	  TEPaste(tempDialog->textH);
     }

void DlgDelete(tempDialog)
     DialogPeek	tempDialog;
     {
	if (tempDialog->textH != 0)
	  TEDelete(tempDialog->textH);
     }

static
void asmprocs()
      {
#asm
	INCLUDE ToolEqu.D

;
; short GetAlrtStage()
;

	Module 'GetAlrtStage'
	XDEF GetAlrtStage
GetAlrtStage
	MOVE.W	ACount,D0		; get alert stage
	RTS

;
; void ResetAlrtStage()
;

	Module 'ResetAlrtStage'
	XDEF ResetAlrtStage
ResetAlrtStage
	CLR.W	ACount			; set alert stage to 0
	RTS


;
; void SetDAFont(fontNum)
; short fontNum;	(D0.W)
;

	Module 'SetDAFont'
	XDEF SetDAFont
SetDAFont
	MOVE.W	D0,DlgFont		; store into font variable
	RTS

#endasm
      }

/************************* end of DlogMgr.c **************************/
