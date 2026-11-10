//	OSIO.h
//	Mac OS I/O interface
//	© Copyright 1984 Consulair Corp
//	All Rights Reserved

//	This file contains copyrighted material from:
//		Apple Computer, Inc: 1982, 1983, 1984
//		Stanford University, SUMEX project: 1984

//	Sep 10, 1984 12:50 PM

// You will probably want to use HFSdefs.h since it supports both
// the MFS and HFS file managers and file systems.

// Requires Macdefs.h

#ifndef OSioLoaded

  #ifndef MacdefsLoaded
    #include "macdefs.h"
    #endif
  
#define OSioLoaded

// file system error codes 
  
  /* Directory full */
  	#define	dirFulErr  -33
  /* disk full */
  	#define dskFulErr  -34
  /* no such volume */
  	#define	nsvErr     -35
  /* I/O error (bummers) */
  	#define	ioErr      -36
  /* there may be no bad names in the final system! */
  	#define	bdNamErr   -37
  /* File not open */
  	#define	fnOpnErr   -38
  /* End of file */
  	#define	eofErr     -39
  /* tried to position to before start of file (r/w) */
  	#define	posErr     -40
  /* memory fullopen) or file won't fit (load) */
  	#define	mFulErr    -41
  /* too many files open */
  	#define	tmfoErr    -42
  /* File not found */
  	#define	fnfErr     -43
  /* diskette is write protected */
  	#define	wPrErr     -44
  /* file is locked */
  	#define	fLckdErr   -45
  /* volume is locked */
  	#define	vLckdErr   -46
  /* File is busy (delete) */
  	#define	fBsyErr    -47
  /* duplicate filename (rename) */
  	#define	dupFNErr   -48
  /* file already open with with write permission */
  	#define	opWrErr    -49
  /* error in user parameter list */
  	#define	paramErr   -50
  /* refnum error */
  	#define	rFNumErr   -51
  /* get file position error */
  	#define	GFPErr     -52
  /* volume not on line error (was Ejected) */
  	#define	volOffLinErr -53
  /* permissions error (on file open) */
  	#define	permErr    -54
  /* drive volume already on-line at MountVol */
  	#define	volOnLinErr -55
  /* no such drive (tried to mount a bad drive num) */
  	#define	nsDrvErr   -56
  /* not a mac diskette (sig bytes are wrong) */
  	#define	noMacDskErr -57
  /* volume in question belongs to an external fs */
  	#define	extFSErr   -58
  /* file system deep s--t error: */
  	#define	fsRnErr    -59
  /* during rename the old entry was deleted 
    	but could not be restored . . . */
  /* bad master directory block */
  	#define	badMDBErr  -60
  /* write permissions error */
  	#define	wrPermErr  -61
  /* first of the range of low-level disk errors */
  	#define	firstDskErr -84
  /* last of the range of low-level disk errors */
  	#define	lastDskErr -64 

// IO queue elements 
  
  #define OsType long
  struct FInfo
    {		// FInfo, finder info 
    OsType	fdType;		// type of the file 
    OsType	fdCreator;
    short	fdFlags;	// has bundle,invisible,locked, etc. 
    Point	fdLocation;
    short	fdFldr;		// folder 
    };
  
  #define FInfo struct FInfo
  
  struct __IO
    {		// general IO parameter block 
    struct	__IO	*ioLink;
    short	ioType;		// = IOQType 
    short	ioTrap;		// trap code 
    Ptr		ioCmdAddr;	// address to dispatch to 
    ProcPtr	ioCompletion;	// completion routine 
    short	ioResult;
    char	*ioNamePtr;	// vol:filename string 
    short	ioVRefNum;	// volume refnum (or drvnum) 
    
    short	ioRefNum;	// refnum for IO operation 
    char	ioVersNum;	// version 
    char	ioPermssn;	// permissions 
    Ptr		ioMisc;		// misc parameter 
    // Rename: new name 
    // GetEOF,SetEOF: logical end of file
    // Open: optional ptr to buffer
    // SetFileType: new type
    Ptr		ioBuffer;	// data buffer 
    long	ioReqCount;	// requested byte count 
    long	ioActCount;	// actual byte count on completion 
    short	ioPosMode;	// initial file positioning 
    long	ioPosOffset;	// file position offset 
    };
    
  #define ioParam struct __IO
  
  struct __FP
    {		// get/set fileinfo parameter block 
    struct	__FP *ioLink;
    short	ioType;		// = IOQType 
    short	ioTrap;		// trap code 
    Ptr		ioCmdAddr;	// address to dispatch to 
    ProcPtr	ioCompletion;	// completion routine 
    short	ioResult;
    char	*ioNamePtr;	// vol:filename string 
    short	ioVRefNum;	// volume refnum (or drvnum) 
    
    short	ioFRefNum;	// refnum 
    char	ioFVersNum;
    char	filler1;
    short	ioFDirIndex;	// GetFileInfo directory index 
    char	ioFlAttrib;	// in-use bin=7 lock bit=0 
    char	ioFlVersNum;	// file version number 
    FInfo	ioFlFndrInfo;	// finder info 
    long	ioFlNum;	// file number 
    short	ioFlStBlk;	// start block 
    long	ioFlLgLen;	// logical length 
    long	ioFlPyLen;	// physical length 
    short	ioFlRStBlk;	// resource start block 
    long	ioFlRLgLen;	// logical length 
    long	ioFlRPyLen;	// physical length 
    long	ioFlCrDat;	// creation date/time 
    long	ioFlMdDat;	// modified date/time 
    };
    
  #define FileParam struct __FP
  
  struct __VP
    {		// get/set volumeinfo parameter block 
    struct	__VP *ioLink;
    short	ioType;		// = IOQType 
    short	ioTrap;		// trap code 
    Ptr		ioCmdAddr;	// address to dispatch to 
    ProcPtr	ioCompletion;	// completion routine 
    short	ioResult;
    char	*ioNamePtr;	// vol:filename string 
    short	ioVRefNum;	// volume refnum (or drvnum) 
    
    long	filler2;
    short	ioVolIndex;	// volume index number 
    long	ioVCrDate;	// creation date/time 
    long	ioVLsBkUp;	// last backup date/time 
    short	ioVAtrb;	// volume attribute 
    short	ioVNmFls;	// number of files 
    short	ioVDirSt;	// start block of directory 
    short	ioVBlLn;	// length of dir in blocks 
    short	ioVNmAlBlks;	// number of blocks of alloc size 
    long	ioVAlBLkSiz;	// alloc blk byte size 
    long	ioVClpSiz;	// bytes to allocate at a time 
    short	ioAlBlSt;	// start block (512-byte) in block map 
    long	ioVNxtFNum;	// next free file number 
    short	ioVFrBlk;	// # free alloc blocks on this volume 
    };
    
  #define VolumeParam struct __VP
  
  // parameters for control (CC) and status (SC) calls
  // maximum variant size is 22 bytes
    
  union __OP
    { 
    // maximum variant size 
    char filler[22];
    
    //for sound generator
    short	sndVal;
    
    //for asynchronous driver
    short	asncConfig;		// CC=8, stopbits, etc.  
    struct
      {			// CC=9 
      Ptr	asncBPtr;	// new input buffer 
      short	asncBLen;	// buffer length 
      } asyncInBuff;
    struct
      {			// CC=10 
      char	fXOn;		// XON flow ctl enabled 
      char	fCTS;		// CTS flow ctl enabled 
      char	xon;		// xon char 
      char	xoff;		// xoff char 
      char	errs;		// errors mask 
      char	evts;		// event mask 
      char	fInX;		// input xon enabled 
      char	filler4;	
      } asyncShk;
    long	asyncNBytes;		// SC=2, # buffered bytes 
    struct
      {			// SC=8, status info 
      char	cumerrs;	// cum errors 
      char	XOffSend;	// xoff has been sent 
      char	rdpend;		// read pending 
      char	wrpend;		// write pending 
      char	CTSHold;	// CTS flow hold 
      char	XOFFHold;	// Xoff flow hold 
      } ASStaRec;
    
    //for printer driver 
    struct
      {			// CC=4, printing bitmap 
      long	param1;		// pnts to quickdraw bitmap 
      long	param2;		// pnts to rect within bitmap 
      long	param3;		// 0 for screen printing 
      } printer;
    // CC=5 writing raw to printer
    // pointer to a byte string
    // count of bytes
    // pointer to an idle proc (or NIL)
    // CC=6 special BitMap cases
    // screen or top folder code
    
    // for font manager 
    struct
      {			// CC=8, tail hook 
      Ptr	fontRecPtr;	// font mgr input record 
      short	fontCurDev;	// current device 
      } fontMgr;
    
    // for io driver/desk accessory 
      Ptr event;		// pointer to EventRecord 
    }; // end union of control status params 
  
  #define OpParamType union __OP
  
  struct __CP
    {		// control and status parameter block 
    struct __CP *ioLink;
    short	ioType;		// = IOQType 
    short	ioTrap;		// trap code 
    Ptr	ioCmdAddr;	// address to dispatch to 
    ProcPtr	ioCompletion;	// completion routine 
    short	ioResult;
    char	*ioNamePtr;	// vol:filename string 
    short	ioVRefNum;	// volume refnum (or drvnum) 
    
    short	ioRefNum;	// refnum for IO operation 
    short	CSCode;		// control and status code 
    OpParamType csp;	// control and status parameters 
    };
  
  #define CntrlParam struct __CP
  
#endif
