//	MacCIOdefs.h
//	© Copyright 1984, Consulair Corp
//	All Rights Reserved

// 	Dec 5, 1984:  Check for MacdefsLoaded

#Options -I

/* #######WARNING:  This files sets the integer size to 16 bits.  It is not
a file which you normally need in using Mac C toolKit.  Include it only
if you really need the defs contained in it, and note that IT IS NOT COMPATIBLE
with the normal Macintosh header files. */

#ifdef MacdefsLoaded
 #Options E
 #####YOU CANNOT INCLUDE MacCIOdefs.h WITH THE INSIDE MAC HEADER FILES#####
 #endif

#ifdef StdioLoaded
 #Options E
 #####YOU CANNOT INCLUDE MacCIOdefs.h WITH StdIO.h#####
 #endif

#define ToolkitLoaded

// Defines
  
  #define maxfiles 6
  
  #define readop 1
  #define writeop 0
  #define eofchar 255
  
  #define bufferEmpty 0
  #define bufferBusy 1
  #define bufferValid 2

// Structures
    
  
  struct BUFFER
    {
    char *address;
    long size;
    long pos;
    short status;
    short dirty;
    };
  
  // File Information Block
    
    struct FIB
      {
      char *fcb; // used by operating system for its info
      long currpos; // current position
      long lastpos; // end of file
      long bufferorg; // file position of first byte in buffer
      char *byteptr; // address of next byte in buffer
      char *bufferend; // address of end of buffer
      struct BUFFER *buffer;
      void (*IOErrorLoc)();
      struct BUFFER bufferA;
      struct BUFFER bufferB;
      short access; // read, write, readwrite
      short filler;
      };
    
//  BUFFERSIZE
  
  #define defBufferSize 512
  
// Error Numbers
  
  #define FileNotFound 0xFFD5
  #define EOF_Error 0xFFD9

// File Control Block (CPM) 
  
  #define FCB STDIOPARMS
  
  struct STDIOPARMS
    {
    char header[12];
    char *IOCompletion;
    int IOResult;
    struct P_Str *IOFileName;
    int IODrvNum;
    
    int IORefNum;
    short IOFileType;
    short IOPermission;
    union
      {
      int IONewType;
      char *IOOwnBuf;
      struct P_Str *IONewName;
      long IOLEOF;
      } misc;
    char *IOBuffer;
    long IOByteCount;
    long ActualByteCount;
    int IOPosMode;
    long IOPosOffset;
    };



