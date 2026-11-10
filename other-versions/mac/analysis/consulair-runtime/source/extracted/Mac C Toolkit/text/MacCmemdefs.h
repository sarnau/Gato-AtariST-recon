//	Macmemdefs.h
//	© Copyright 1984 Consulair Corp
//	All Rights Reserved

// declarations used by memory tools
// Dec 5, 1984:  Check for MacdefsLoaded

/* #######WARNING:  This files sets the integer size to 16 bits.  It is not
a file which you normally need in using Mac C toolKit.  Include it only
if you really need the defs contained in it, and note that IT IS NOT COMPATIBLE
with the normal Macintosh header files. */

#ifdef MacdefsLoaded
  #Options E
  #####YOU CANNOT INCLUDE MacMemdefs.h WITH THE INSIDE MAC HEADER FILES#####
  #endif

#ifdef StdioLoaded
  #Options E
  #####YOU CANNOT INCLUDE MacMemdefs.h WITH StdIO.h#####
  #endif

#define ToolkitLoaded

#Options -I

// Declarations

  #define availmax 16
  #define sizeincrement 8
  
  struct MEMAREA
    { 
    int size;
    int inuse;
    union CONTENTS
      {
      char memory[1]; // if in use -- really open ended
      struct MEMAREA *link; // if free
      } contents;
    };
    
  #define memareaoffset (sizeof(struct MEMAREA)-sizeof(struct CONTENTS))
  
  struct MEMREGION
    { 
    char *top, *bottom;
    struct MEMAREA *base;
    struct MEMAREA *available[availmax+1];
    };
    
  
  struct AREA
    { 
    struct AREA *link;
    char *start;
    char *end;
    char *ptr;
    };
    
  
  struct STACK
    { 
    int maxsize;
    int ptr;
    int contents[1]; // really open ended
    };
    



