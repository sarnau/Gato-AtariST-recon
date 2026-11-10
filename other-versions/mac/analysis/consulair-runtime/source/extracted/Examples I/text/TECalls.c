/*
 * TECalls.c	Dave Burnard		7/6/85
 *
 * TEScrap ToolBox Extension Routines. Desribed in the TextEdit section
 * of Inside Mac.
 *
 * Copyright 1985 Dave Burnard All Rights Reserved
 *
 * Modifications:
 *
 *	10/18/85 Cosmetic modifications to match rest of library (AGS)
 */

#Options +Z

#include "MacDefs.h"
#include "Memory.h"

#define OSErr short

/* ToolBox Global access */
#define TEScrpLength *((short *)0x0AB0)
#define TEScrpHandle *((Handle *)0x0AB4)

/*
 * TEScrapHandle:
 *
 *	returns a handle to the text edit scrap.
 */

Handle TEScrapHandle()
       {
	return(TEScrpHandle);
       }

/*
 * TEGetScrapLen:
 *
 *	returns the length of the TextEdit scrap.
 */

long TEGetScrapLen()
     {
	return(TEScrpLength);
     }

/*
 * TESetScrapLen:
 *
 *	sets the length of the text edit scrap. Presumably called after
 * you put something in the scrap.
 */

void TESetScrapLen(length)
     long length;
     {
	TEScrpLength = (short) length;
     }

/*
 * TEFromScrap:
 *
 *	Sets the TE scrap to have a copy of the real scrap data.
 * Note that the function actually returns the scrap length, not the
 * OSErr as it should. Maybe a call to MemError() would result in
 * the desired result?
 */

OSErr TEFromScrap()
      {
	long offset,length;

	length = GetScrap(TEScrapHandle(), 'TEXT', &offset);
	if (length > 0)
	  {
	    TESetScrapLen(length);
	  }
	return((OSErr) length);
      }

/*
 * TEToScrap:
 *
 * copy TE scrap to real scrap. MUST be preceded by a call to ZeroScrap!
 * Note that the function actually returns the scrap length, not the
 * OSErr as it should. Maybe a call to MemError() would result in
 * the desired result?
 */

OSErr TEToScrap()
      {
	Ptr *TEScrapH;
	long length;  
   
	HLock(TEScrapH = TEScrapHandle());
	length = PutScrap(TEGetScrapLen(), 'TEXT', *TEScrapH);
	HUnlock(TEScrapH);
	/* if length is <0, it is an error code */
	if (length >= 0)
	  {
	    length = 0;
	  }
	return((OSErr) length);
      }

/****************************** end of TECalls.c *************************/
