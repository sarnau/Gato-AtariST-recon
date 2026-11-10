//	MacCiosupp.C
//	© Copyright 1984 Consulair Corp
//	All Rights Reserved

// Feb 18, 1986	Fix for 68020
// Aug 15, 1985	Added MacCVRefNum

#Options -P -I -N M

/* Routines in this file:
  
  GetFileType
  IOCall
  MACbyteIO
  MACgeteof
  MACseteof
  OSclose
  OScreate
  OSdelete
  OSfind
  OSflush
  OSopen
  OSreset
  SetFileType
  SetFileSignature
  UserWords
  
  */

/* M68K Interface routines */

/* Declared Here */
  
  #include "MacCdefs.h"
  #include "MacCIOdefs.h"
  
  /* Define file system codes */
    
    #define M68K_open 0xA000
    #define M68K_close 0xA001
    #define M68K_1 0xA002
    #define M68K_2 0xA003
    #define M68K_create 0xA008
    #define M68K_delete 0xA009
    #define M68K_openRF 0xA00A
    #define M68K_GetFileinfo 0xA00C
    #define M68K_SetFIleinfo 0xA00D
    #define M68K_geteof 0xA011
    #define M68K_seteof 0xA012
    #define M68K_flushfile 0xA045
    #define M68K_flushvol 0xA013
    #define M68K_mountvol 0xA00F
    
    #define EofError -39
    #define FileNotFoundError 0xFFD5

  char GetFileType();
  
  static int GetFileinfo();
  static int SetFIleinfo();
  
  int MacCVRefNum = 0;
  
  long lastioerror;
  long MACgeteof();

  struct FILEINFOPARMS
    {
    char header[12];			/* 0 */
    char *IOCompletion;			/* 12 */
    int IOResult;			/* 16 */
    struct P_Str *IOFileName;		/* 18 */
    int IODrvNum;			/* 22 */
    int IORefNum;			/* 24 */
    short IOFileType;			/* 26 */
    short IOPermssn;			/* 27 */
    
    int IOFDirIndex;			/* 28 */
    short IOFlAttrib;			/* 30 */
    short IOFFlType;			/* 31 */
    char IOFlUsrWds[16];		/* 32 */
    long IOFFlNum;			/* 48 */
    int IOFlStBlk;			/* 52 */
    long IOFlLgLen;			/* 54 */
    long IOFlPyLen;			/* 58 */
    int IOFlRStBlk;			/* 62 */
    long IOFlRLgLen;			/* 64 */
    long IOFlRPyLen;			/* 68 */
    long IOFlCrDat;			/* 72 */
    long IOFlMdDat;			/* 76 */
    };
  
  struct VOLINFOPARMS
    {
    char header[12];
    char *IOCompletion;
    int IOResult;
    struct P_Str *IOFileName;
    int IODrvNum;
    
    int IOVolIndex;
    long IOVCrDate;
    long IOVLsBkUp;
    int IOVAtrb;
    int IOVNmFls;
    int IOVFDirSt;
    int IOVBlLn;
    int IOVNmAlBlks;
    long IOVAlBlkSiz;
    long IOVClpSiz;
    int IOAlBlSt;
    long IOVNxtFNum;
    int IOVFrBlk;
    };
  
  struct CONTROLPARMS
    {
    char header[12];
    char *IOCompletion;
    int IOResult;
    struct P_Str *IOFileName;
    int IODrvNum;
    
    int CSCode;
    char CSParam[20];
    };

/* Declared Elsewhere */
  
  extern char *getmem();
  
  extern struct P_Str *MACstring();

/* Code */
  
  iocall(inst, parmblock)
    int inst;
    char *parmblock;
    {
    
    #asm
      VOLNOTMOUNTED EQU -53
      ; D0 = INST, D1 = &parmblock
	LEA IOCALLINST,A0
	MOVE D0,(A0)
	MOVE.L D1,A0
	NOP				; FLUSH CACHE FOR 68020
	NOP				; FLUSH CACHE FOR 68020
	NOP				; FLUSH CACHE FOR 68020
	NOP				; FLUSH CACHE FOR 68020
	NOP				; FLUSH CACHE FOR 68020
      IOCALLINST: DC.W 0
	TST D0
	  BNE IOERR
	RTS
      IOERR:
	MOVE.L D0,LASTIOERROR(A5)
	CMP #VOLNOTMOUNTED,D0
	  BEQ.S @1
	RTS
      @1:
	LEA IOCALLINST,A1
	AND #$FBFF,(A1)	; MASK OFF ASYNCH BIT
	BRA IOCALLINST
    #endasm
    };
  
  int FlushVolume(volinfo)
    struct VOLINFOPARMS *volinfo;
    {
    #asm
    MOVE.L D0,A0		; parmblock
    DC.W $A013		; FLUSHVOL
    #endasm
    };
  
  short OSreset()
    {
    struct VOLINFOPARMS volinfo;
    clearbytes(&volinfo, sizeof(struct VOLINFOPARMS));
    volinfo.IODrvNum = 1;
    FlushVolume(&volinfo);
    volinfo.IODrvNum = 2;
    return(FlushVolume(&volinfo));
    }
  
  short OSflush(fcb)
    struct FCB *fcb;
    {
    return(iocall(M68K_flushfile, fcb));
    }
  
  short OSclose(fcb)
    struct FCB *fcb;
    {
    return(iocall(M68K_close, fcb));
    }
  
  short OSopen(fcb, filename, access, resourceflag)
    struct FCB *fcb;
    char *filename;
    int access;
    char resourceflag;
    {
    int result;
    fcb->IOFileName = MACstring(filename);
    fcb->IOPermission = access & 0x3;
    fcb->IODrvNum = MacCVRefNum;
    result = iocall(resourceflag? M68K_openRF:M68K_open, fcb) == 0? 1: 0;
    retmem(fcb->IOFileName);
    return(result);
    };
  
  char *UserWords(filename, fileinfoblock)
    char *filename;
    struct FILEINFOPARMS *fileinfoblock;
    {
    char *result;
    struct P_Str *macfilename;
    
    result = 0;
    
    clearbytes(fileinfoblock, sizeof(struct FILEINFOPARMS));
    fileinfoblock->IOFileName = macfilename = MACstring(filename);
    fileinfoblock->IODrvNum = MacCVRefNum;
    if (GetFileinfo(fileinfoblock) == 0) 
      result = fileinfoblock->IOFlUsrWds;
    retmem(macfilename);
    return(result);
    };
  
  char OSfind(filename)
    char *filename;
    {
    struct FILEINFOPARMS fileinfoblock;
    if (UserWords(filename, &fileinfoblock) != 0)  return(1);
    return(0);
    };
  
  static int GetFileinfo(fileinfoblock)
    struct FILEINFOPARMS *fileinfoblock;
    {
    return(iocall(M68K_GetFileinfo, fileinfoblock));
    };
  
  static int SetFIleinfo(fileinfoblock)
    struct FILEINFOPARMS *fileinfoblock;
    {
    return(iocall(M68K_SetFIleinfo, fileinfoblock));
    };
  
  char GetFileType(filename, typeptr)
    char *filename;
    long *typeptr;
    {
    long *typeaddr;
    struct FILEINFOPARMS fileinfoblock;
    
    if ((typeaddr = (long *)UserWords(filename, &fileinfoblock)) != 0) 
      {
      *typeptr = *typeaddr;
      return(1);
      };
    return(0);
    };
  
  static short setUW(filename, Value, index)
    char *filename;
    long Value;
    int index;
    {
    long *typeptr;
    struct FILEINFOPARMS fileinfoblock;
    
    if ((typeptr = (long *)UserWords(filename, &fileinfoblock)) != 0) 
      {
      typeptr[index] = Value;
      return(SetFIleinfo(&fileinfoblock));
      };
    return(0);
    };
  
  short SetFileType(filename, Type)
    char *filename;
    long Type;
    {
    return (setUW(filename, Type, 0));
    };
  
  short SetFileSignature(filename, Signature)
    char *filename;
    long Signature;
    {
    return (setUW(filename, Signature, 1));
    };
 
  short SetFileCreator(filename,Signature)
     char *filename;
     long Signature;
     {
     return (SetFileSignature(filename,Signature))	/* 5/15/86 JSF */
     };
    
  
  /*
  short SetUserWords(filename, userBytes)
    char *filename, *userBytes;
    {
    char *infoptr;
    int result;
    
    struct FILEINFOPARMS fileinfoblock;
    
    if ((infoptr = UserWords(filename, &fileinfoblock)) != 0) 
      {
      MoveBytes(16, infoptr, userBytes);
      return(SetFIleinfo(&fileinfoblock));
      };
    return(0);
    };
    */
  
  short OSdelete(filename)
    char *filename;
    {
    struct FCB parmblock;
    clearbytes(&parmblock, sizeof(struct FCB));
    parmblock.IOFileName = MACstring(filename);
    parmblock.IODrvNum = MacCVRefNum;
    iocall(M68K_delete, &parmblock);
    retmem(parmblock.IOFileName);
    };
  
  short OScreate(filename)
    char *filename;
    {
    short result;
    struct FCB parmblock;
    clearbytes(&parmblock, sizeof(struct FCB));
    parmblock.IOFileName = MACstring(filename);
    parmblock.IODrvNum = MacCVRefNum;
    result = iocall(M68K_create, &parmblock) == 0? 1: 0;
    retmem(parmblock.IOFileName);
    return(result);
    };
  
  long MACbyteio(inst, fcb, addr, position, nbytes)
    int inst;
    struct FCB *fcb;
    char *addr;
    long position;
    int nbytes;
    {
    fcb->IOBuffer = addr;
    fcb->IOByteCount = nbytes;
    fcb->IOPosMode = 1;
    fcb->IOPosOffset = position;
    iocall(inst, fcb);
    return fcb->ActualByteCount;
    };
  
  long MACgeteof(fcb)
    struct FCB *fcb;
    {
    return iocall(M68K_geteof, fcb) == 0? fcb->misc.IOLEOF: 0;
    };
  
  int MACseteof(fcb, filepos)
    struct FCB *fcb;
    long filepos;
    {
    fcb->misc.IOLEOF = filepos;
    return iocall(M68K_seteof, fcb);
    };
















