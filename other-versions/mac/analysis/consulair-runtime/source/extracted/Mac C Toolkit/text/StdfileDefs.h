//	StdFileDefs.h
//	© Copyright 1984 Consulair Corp
//	All Rights Reserved

// Defines

  #define maxfiles 6
  #define readop 1
  #define writeop 0
  #define eofchar 255
  #define pagesize 512
  #define buffersize pagesize
  #define OSBufferSize 512

// Error Numbers
  
  #define FileNotFound 0xFFD5

// Structures
  
  // File Information Block
    
    struct FIB
      {
      long currpos; // current position
      long lastpos; // end of file
      long bufferorg; // file position of first byte in buffer
      char *bufferaddr; // address of buffer start
      char *bufferptr; // address of next byte in buffer
      char *bufferend; // address of end of buffer
      char *fcb; // used by operating system for its info
      short buffervalid; // flag
      short dirty; // flag
      short access; // read, write, readwrite
      short filler; // unused -- fills out to word boundary
      };
  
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







