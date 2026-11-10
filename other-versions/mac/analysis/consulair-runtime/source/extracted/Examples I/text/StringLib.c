/* 
 * StringLib.C		Andrew G. Shebanow		8/2/85
 *
 * Routines for doing operations on Pascal strings in Mac C.
 *
 * Copyright 1985	HyperSoft	All Rights Reserved
 */

#include <Memory.h>
#include <Resource.h>
#include <Corrections.h>

/* this is a library of routines */
#Options M

 #define NULL 0
 #define TRUE 0xFF
 #define FALSE 0
 
/*
 * locally defined string types to get around
 * use of SIGNED char types for count field.
 */
typedef struct {
	unsigned char count;
	unsigned char s[255];
} MyStr255;
typedef MyStr255 *MyStringPtr;
typedef MyStringPtr *MyStringHandle;

/*
 * StrUpper:
 *
 *	Converts a strings contents to uppercase. No checking for
 * international characters is done.
 */

void StrUpper(str)
     MyStringPtr str;
     {
	unsigned char cntr, lim;
	unsigned char ch;

	lim = str->count;
	for (cntr = 0; cntr < lim; cntr++)
	  {
	    ch = str->s[cntr];
	    if ((ch >= 'a') && (ch <= 'z'))
	      str->s[cntr] = (ch - 'a' + 'A');
	  }
     }

/*
 * AppendStr:
 *
 *	Append str2 to str1. It is assumed that str1 has all 255 bytes
 * of data allocated to it.
 */

void AppendStr(str1,str2)
     MyStringPtr str1;
     MyStringPtr str2;
     {
	unsigned char cntr;
	unsigned char lim;
	unsigned char offst;

	if ((str2 == NULL) || (str2->count == 0))
	  return;
	if ((str1->count + str2->count) > 255)
	  lim = 255 - str1->count;
	else lim = str2->count;
	offst = str1->count;
	for (cntr = 0; cntr < lim; cntr++)
	  str1->s[offst + cntr] = str2->s[cntr];
	str1->count += lim;
     }

/*
 * PrependStr:
 *
 *	prepend str1 to str2.
 */

void PrependStr(str1,str2)
     MyStringPtr str1;
     MyStringPtr str2;
     {
	unsigned short total;
	short idx;

	total = (unsigned short) str1->count + (unsigned short) str2->count;
	if (total > 255)
	  return;	/* don't allow overflow */
	/* shift dest string to right */
	for (idx = str2->count - 1; idx >= 0; idx--)
	  str2->s[str1->count + idx] = str2->s[idx];
	/* copy prepended string */
	for (idx = 0; idx < str1->count;idx++)
	  str2->s[idx] = str1->s[idx];
	str2->count += str1->count;
     }

/*
 * CopyStr:
 *
 *	copies source string to destination string.
 */

void CopyStr(srcStr,dstStr)
     MyStringPtr srcStr;
     MyStringPtr dstStr;
     {
	unsigned char cntr;
	unsigned char lim;
	
	lim = srcStr->count;
	dstStr->count = lim;
	for (cntr = 0; cntr < lim; cntr++)
	  dstStr->s[cntr] = srcStr->s[cntr];
     }

/*
 * GetSuffix:
 *
 *	searches a filename for a suffix (eg, ".c"), and copies the suffix
 * into another string. Note that it searches BACKWARDS into the string, so
 * the file 'Crazy Name.file.c' has a suffix string of '.c'!
 */

int GetSuffix(fileName,suffix)
     MyStringPtr fileName;
     MyStringPtr suffix;
     {
	short cntr;
	short lim;
	short found = FALSE;
	unsigned short dcntr = 0;

	lim = (short) (fileName->count & 0x0ff);
	suffix->count = 0;
	if (lim == 0)
	  return(FALSE);
	for (cntr = lim - 1; cntr >= 0; cntr--)
	  if (fileName->s[cntr] == '.')
	    {
	      found = TRUE;
	      break;
	    }
	if (found == FALSE)
	  return(FALSE);
	while (cntr < lim)
	  {
	    suffix->s[dcntr++] = fileName->s[cntr++];
	    suffix->count += 1;
	  }
	return(TRUE);
     }

/*
 * ChangeSuffix:
 *
 *	searches a string for a suffix (eg, ".c"), and copies the string
 * to a destintaion string, using the new suffix passed to it.
 */

void ChangeSuffix(srcStr,dstStr,suffix)
     MyStringPtr srcStr;
     MyStringPtr dstStr;
     MyStringPtr suffix;
     {
	unsigned char cntr, lim;
	short found = FALSE;
	unsigned char dcntr = 0;

	lim = srcStr->count;
	dstStr->count = 0;
	if (lim == 0)
	  {
	    /* copy suffix string to dest string */
	    CopyStr(suffix,dstStr);
	    return;
	  }
	/* copy entire string */
	CopyStr(srcStr,dstStr);
	/* search for start of suffix, moving backwards */
	for (cntr = lim - 1; cntr >= 0; cntr--)
	  if (dstStr->s[cntr] == '.')
	    {
	      found = TRUE;
	      break;
	    }
	if (found == TRUE)
	  dstStr->count = cntr;		/* truncate the string */
	/* append new suffix */
	if (suffix != NULL)
	  AppendStr(dstStr,suffix);
	return;
     }

/**************************** end of StringLib.C *********************/
