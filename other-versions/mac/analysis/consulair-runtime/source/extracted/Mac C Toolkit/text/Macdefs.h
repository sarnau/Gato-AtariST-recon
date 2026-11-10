//	MacDefs.h
//	Mac C General Mac Defs
//	© Copyright 1984 Consulair Corp
//	All Rights Reserved

//	This file contains copyrighted material from:
//		Apple Computer, Inc: 1982, 1983, 1984
//		Stanford University, SUMEX project: 1984

//	Sep 10, 1984 12:50 PM

// Dec 5, 1984:  Check for ToolkitLoaded
// July 1, 1985:  Change point definition

#ifdef ToolkitLoaded
  #Options E
   ####You cannot include Inside Mac header files with MacCmemdefs.h and MacCIOdefs.h####
   /* #######WARNING:  This files uses an integer size of 32 bits.  IT IS NOT COMPATIBLE
   with the header files MacCmemdefs.h and MacCIOdefs.h, which use a 16 bit integer. */
   #endif

#ifndef MacdefsLoaded

#define MacdefsLoaded

// General Data Types
  
  typedef	char *Ptr;
  typedef	char **Handle;	
  
  typedef	long (*ProcPtr)();	/* pointer to a procedure */
  
  typedef struct
    {
    char count;
    char s[255];
    } Str255;
  

// Points and Rectangles
  
  #define VHSelect int;
  
    typedef struct Point
      {
      short	v, h;
      } Point;
    
  typedef struct Rect
    {
    Point	topLeft;
    Point	botRight;
    } Rect;
  
  #define	top	topLeft.v
  #define	left	topLeft.h
  #define	bottom	botRight.v
  #define	right	botRight.h
  
#endif



