/*
 * ToolUtils.c		Andrew G. Shebanow		9/3/85
 *
 *	Implementation of ToolBox utility routines for MacC. These
 * routines emulate the [ No Trap Macro ] routines documented in the
 * ToolBox Utilities section of Inside Mac.
 *
 * Copyright 1985 HyperSoft All Rights Reserved
 */

#include <QuickDraw.h>
#include <Memory.h>
#include <Resource.h>

/* pascal boolean definitions */
#define TRUE		1
#define FALSE		0
#define NULL		0

/* these should be in macdefs.h!!! */
typedef Str255 *StringPtr;
typedef StringPtr *StringHandle;

/* this is a library of routines */
#Options M

/*
 * GetIndString:
 *
 *	This function attempts to read a 'STR#' resource into memory
 * and extract an individual string from that resource.
 */

GetIndString(theString,strListID,index)
StringPtr theString;		/* set to the string */
unsigned short strListID;	/* the id of the STR# resource */
unsigned short index;		/* index (range 1-n) of desired Str255 */
{
	StringHandle strHandle;
	register unsigned char *strPtr;
	register unsigned char idx;
	unsigned char lcntr, total;
	unsigned short *cntPtr, cnt;

	strHandle = (StringHandle) GetResource('STR#',strListID);
	if (strHandle == NULL)
	  {
	    theString->count = 0;
	    return;
	  }
	HLock(strHandle);
	cntPtr = (unsigned short *) *strHandle;
	cnt = *cntPtr;
	if (index > cnt)
	  {
	    theString->count = 0;
	    return;
	  }
	strPtr = (unsigned char *) ++cntPtr;
	index -= 1;
	for (idx = 0; idx < index; idx++)
	  {
	    /* get the strings before the desired string */
	    total = *strPtr;
	    strPtr += (total + 1);
	  }
	theString->count = *strPtr;
	strPtr++;
	total = theString->count;
	for (lcntr = 0; lcntr < total; lcntr++)
	  {
	    theString->s[lcntr] = *strPtr;
	    strPtr++;
	  }
	HUnlock(strHandle);
	ReleaseResource(strHandle);
}

typedef struct {
	short count;
	Pattern thePats[100];
} PatList;

GetIndPattern(thePattern,patListID,index)
Pattern *thePattern;
short patListID;
short index;
{
	PatList **patHandle;
	PatList *patPtr;

	patHandle = (PatList **) GetResource('PAT#',patListID);
	if (patHandle == NULL)
	  return;
	HLock(patHandle);
	patPtr = *patHandle;
	if (index > patPtr->count)
	  {
	    HUnlock(patHandle);
	    return;
	  }
	BlockMove(&(patPtr->thePats[index]),thePattern,8);
	HUnlock(patHandle);
}

void ScreenRes(scrVRes,scrHRes)
     short *scrVRes;		/* D0.L */
     short *scrHRes;		/* D1.L */
     {
#asm
; These constants are defined in
;	Macintosh Technical Note 16: MacWorks XL Owners Manual
ScrVRes	EQU	$102
ScrHres	EQU	$104

	MOVEM.L	A0-A1,-(SP)	; save registers
	MOVE.L	D0,A0		; put variables in address registers
	MOVE.L	D1,A1
	MOVE.W	ScrVRes,(A0)	; store into variable
	MOVE.W	ScrHRes,(A1)	; ditto
	MOVEM.L	(SP)+,A0-A1	; restore registers
#endasm
     }

/**************************** end of ToolUtils.c *********************/
