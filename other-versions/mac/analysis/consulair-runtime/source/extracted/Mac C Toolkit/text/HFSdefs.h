//	HFSdefs.h
//	Mac File System I/O interface.
//	© Copyright 1984, 1985, 1986 Consulair Corp
//	All Rights Reserved

//	This file contains copyrighted material from:
//			Apple Computer, Inc: 1982, 1983, 1984
//			Stanford University, SUMEX project: 1984

//	Sep 10, 1984 12:50 PM
//	Updated Jan 5, 1986  JSF/WSD


// Requires Macdefs.h

#ifndef HFSdefsLoaded

  #ifndef MacdefsLoaded
    #include "macdefs.h"
    #endif
  
#define HFSdefsLoaded

// Added by Consulair

  #define VCBQHdr (*(VCBPtr *)0x358) /* Bill */
  #define FSFCBLen (*(short *)0x3F6) /* Bill */
  #define HFS_System (FSFCBLen >= 0) /* Bill */
  #define HFS_Volume(pb) (pb.ioVSigWord == hfsSigWord)
  typedef short RefNum; 			/* Bill */

// file system error codes 
  
#define noErr			0		/* No Error */
#define dirFulErr		(-33)	/* Directory full */
#define dskFulErr		(-34)	/* All allocation blocks are full (disk full) */
#define nsvErr			(-35)	/* no such volume */
#define ioErr			(-36)	/* I/O error */
#define bdNamErr		(-37)	/* Bad file name or volume name (perhaps zero-length) */
#define fnOpnErr		(-38)	/* File not open */
#define eofErr			(-39)	/* End of file */
#define posErr			(-40)	/* tried to position to before start of file (r/w) */
#define memFulErr		(-41)	/* memory fullopen) or file won't fit (load) */
#define tmfoErr			(-42)	/* too many files open */
#define fnfErr			(-43)	/* File not found */
#define wPrErr			(-44)	/* diskette is write protected */	
#define fLckdErr		(-45)	/* file is locked */
#define vLckdErr		(-46)	/* volume is locked */
#define fBsyErr			(-47)	/* one or more files are open */
#define dupFNErr		(-48)	/* duplicate filename (rename) */
#define opWrErr			(-49)	/* file already open with with write permission */
#define paramErr		(-50)	/* Parameters don't specify an existing volume  */
#define rfNumErr		(-51)	/* refnum specifies nonexistent access path */
#define gfpErr			(-52)	/* Error during GetFPos */
#define volOffLinErr	(-53)	/* volume not on line error (was Ejected) */
#define permErr			(-54)	/* permissions error trying to open locked file for write */
#define volOnLinErr		(-55)	/* drive volume already on-line at MountVol */
#define nsDrvErr		(-56)	/* no such drive (tried to mount a bad drive num) */
#define noMacDskErr		(-57)	/* not a mac diskette (sig bytes are wrong) */
#define extFSErr		(-58)	/* external fs - fs identifier is non-zero or path ref is > 1024 */
#define fsRnErr			(-59)	/* Problem during rename */
#define badMDBErr		(-60)	/* bad master directory block - must reinitialize */
#define wrPermErr		(-61)	/* read/write permission doesn't allow writing */

#define memFullErr		(-108)	/* not enough room in heap zone */

#define dirNFErr		(-120)	/* Directory not found */
#define twwdoErr		(-121)	/* Too many working directories open */
#define badMovErr		(-122)	/* Attempted to move into offspring */
#define wrgVolTypErr	(-123)	/* Attempt to do HFS operation on nonHFS volume */
#define fsDSIntErr		(-127)	/* Internal file system error */

 
#define	firstDskErr 	-84		/* first of the range of low-level disk errors */
#define	lastDskErr 		-64 	/* last of the range of low-level disk errors */

#define asnycTrpBit 	0x0400	

/* IOFlAttrib masks */

#define ioFileLocked	0x0001
#define ioDataForkOpen	0x0004
#define ioResForkOpen	0x0008
#define ioIsDirectory	0x0010
#define	ioEitherForkOpen 0x0080

/* Flags in file information used by the finder */

#define fHasBundle		0x2000	/* set if file has bundle */
#define fInvisible		0x4000	/* set if file's icon is invisible */

#define fTrash 			-3		/* file is in trash window */
#define fDesktop		-2		/* file is on desktop */
#define fDisk 			0		/* file is in disk window */

/* Positioning modes */

#define fsAtMark		0		/* at current mark */
#define fsFromStart		1		/* set mark relative to the begginging of file */
#define fsFromLEOF		2		/* set mark relative to logical end-of-file */
#define fsFromMark		3		/* set mark relative to current mark */
#define rdVerify		64		/* add to above for read-verify */

/* Values for requesting read/write permission */

#define fsCurPerm		0		/* whatever is currently allowed */
#define fsRdPerm		1		/* request for read permission only */
#define fsWrPerm		2		/* request for write permission only */
#define fsRdWrPerm		3		/* request for exclusive read/write permission only */
#define fsRdWrShPerm	4		/* request for shared read/write permission only */

#define mfsSigWord 0xd2d7
#define hfsSigWord 0x4244

#define FCBSPtr *((Ptr *) 0x34e)
#define FCBLen *((short *) 0x3f6)

#define rootDirID 2

#define String(size) struct { unsigned char length; char text[size]; }

typedef short OSErr;
typedef long OSType;
typedef	Str255 *StringPtr;

typedef union
	{
	char filler[22];
	struct
		{
		long param1;
		long param2;
		long param3;
		} printer;
	struct
		{
		Ptr buffPtr;
		} disks;
	} csParamType, *csParamTypePtr;


typedef struct QElem
	{
	struct QElem *qLink;
	short qType;
	short qData[0];
	} QElem, *QElemPtr;

typedef struct
	{
	short qFlags;
	QElemPtr qHead;
	QElemPtr qTail;
	} QHdr, *QHdrPtr;

typedef struct 
	{
	OSType fdType;				/* file type */
	OSType fdCreator;			/* file's creator */
	short fdFlags;				/* flags */
	Point fdLocation;			/* file's location */
	short fdFldr;				/* file's window */
	} FInfo, *FInfoPtr;


typedef struct					/* ParamBlockRec */
	{
	QElemPtr qLink;				/* next queue entry */		
	short qType;				/* queue type */
	short ioTrap;				/* routine trap */
	Ptr ioCmdAddr;				/* routine address */
	ProcPtr ioCompletion;		/* completion routine */
	OSErr ioResult;				/* result code */
	StringPtr ioNamePtr;		/* pathname */
	short ioVRefNum;			/* volume reference number, drive number,
									or working directory reference number */
	union 
		{
		struct					/* ioParam */
			{
			short ioRefNum;		/* path reference number */
			char ioVersNum;		/* version number */
			char ioPermssn;		/* read/write permission */
			Ptr ioMisc;			/* miscellaneous */
			Ptr ioBuffer;		/* data buffer */
			long ioReqCount;	/* requested number of bytes */
			long ioActCount;	/* actual number of bytes */
			short ioPosMode;	/* positioning mode and newline character */
			long ioPosOffset;	/* positioning offset */
			} ioParam;
		struct					/* fileParam */
			{
			short ioFRefNum;	/* path reference number */
			char ioFVersNum;	/* version number */
			char filler1;		/* not used */
			short ioFDirIndex;	/* directory index */
			char ioFlAttrib;	/* file attributes */
			char ioFlVersNum;	/* version number */
			FInfo ioFlFndrInfo;	/* information used by the finder */
			long ioFlNum;		/* file number */
			short ioFlStBlk;	/* first allocation block of data fork */
			long ioFlLgLen;		/* logical eof of data fork */
			long ioFlPyLen;		/* physical eof of data fork */
			short ioFlRStBlk;	/* first allocation block of resource fork */
			long ioFlRLgLen;	/* logical eof of resource fork */
			long ioFlRPyLen;	/* physical eof of resource fork */
			long ioFlCrDat;		/* date and time of creation */
			long ioFlMdDat;		/* date and time of last mod */
			} fileParam;
		struct					/* volumeParam */
			{
			long filler2;		/* not used */
			short ioVolIndex;	/* volume index */
			long ioVCrDate;		/* date and time of initialization */
			long ioVLsBkUp;		/* date and time of last mod */
			short ioVAtrb;		/* bit 15 = 1 if volume locked */
			short ioVNmFls;		/* number of files in directory */
			short ioVDirSt;		/* first block of directory */
			short ioVBlLn;		/* length of directory in blocks */
			short ioVNmAlBlks;	/* number of allocation blocks */
			long ioVAlBlkSiz;	/* size of allocation blocks */
			long ioVClpSiz;		/* number of bytes to allocate */
			short ioAlBlSt;		/* first block in block map */
			long ioVNxtFNum;	/* next unused file number */
			short ioVFrBlk;		/* number of unused allocation blocks */
			} volumeParam;
		struct					/* cntrlParam - used by device manager */
			{
			short ioCRefNum;
			short csCode;
			csParamType csParam;
			} cntrlParam;
		} ParamUnion;
	} ParamBlockRec, *ParamBlkPtr;

/* separate structures for above if union construction is not desired */

typedef struct					/* ioParam */
	{
	QElemPtr qLink;
	short qType;
	short ioTrap;
	Ptr ioCmdAddr;
	ProcPtr ioCompletion;
	OSErr ioResult;
	StringPtr ioNamePtr;
	short ioVRefNum;
	short ioRefNum;
	char ioVersNum;
	char ioPermssn;
	Ptr ioMisc;
	Ptr ioBuffer;
	long ioReqCount;
	long ioActCount;
	short ioPosMode;
	long ioPosOffset;
	} ioParam, *ioParamPtr;

typedef struct					/* fileParam */
	{
	QElemPtr qLink;
	short qType;
	short ioTrap;
	Ptr ioCmdAddr;
	ProcPtr ioCompletion;
	OSErr ioResult;
	StringPtr ioNamePtr;
	short ioVRefNum;
	short ioFRefNum;
	char ioFVersNum;
	char filler1;
	short ioFDirIndex;
	char ioFlAttrib;
	char ioFlVersNum;
	FInfo ioFlFndrInfo;
	long ioFlNum;
	short ioFlStBlk;
	long ioFlLgLen;
	long ioFlPyLen;
	short ioFlRStBlk;
	long ioFlRLgLen;
	long ioFlRPyLen;
	long ioFlCrDat;
	long ioFlMdDat;
	} fileParam, *fileParamPtr;

typedef struct					/* volumeParam */
	{
	QElemPtr qLink;
	short qType;
	short ioTrap;
	Ptr ioCmdAddr;
	ProcPtr ioCompletion;
	OSErr ioResult;
	StringPtr ioNamePtr;
	short ioVRefNum;
	long filler2;
	short ioVolIndex;
	long ioVCrDate;
	long ioVLsBkUp;
	short ioVAtrb;
	short ioVNmFls;
	short ioVDirSt;
	short ioVBlLn;
	short ioVNmAlBlks;
	long ioVAlBlkSiz;
	long ioVClpSiz;
	short ioAlBlSt;
	long ioVNxtFNum;
	short ioVFrBlk;
	} volumeParam, *volumeParamPtr;
								

typedef struct					/* cntrlParam */					
	{
	QElemPtr qLink;
	short qType;
	short ioTrap;
	Ptr ioCmdAddr;
	ProcPtr ioCompletion;
	OSErr ioResult;
	StringPtr ioNamePtr;
	short ioVRefNum;
	short ioCRefNum;
	short csCode;
	csParamType csParam;
	} cntrlParam, *cntrlParamPtr;


typedef struct					/* HParamBlockRec */
	{
	QElemPtr qLink;				/* queue link */
	short qType;				/* queue type */
	short ioTrap;				/* routine trap */
	Ptr ioCmdAddr;				/* routine address */
	ProcPtr ioCompletion;		/* completion routine */
	OSErr ioResult;				/* result code */
	StringPtr ioNamePtr;		/* pathname */
	short ioVRefNum;			/* volume reference number, drive number
									or working directory reference number */
	union
		{
		struct					/* ioParam */
			{
			short ioRefNum;		/* path reference number */
			char ioVersNum;		/* version number */
			char ioPermssn;		/* read/write permission */
			Ptr ioMisc;			/* misc */
			Ptr ioBuffer;		/* data buffer */
			long ioReqCount;	/* requested number of bytes */
			long ioActCount;	/* actual number of bytes */
			short ioPosMode;	/* positioning mode and newline char */
			long ioPosOffset;	/* positioning offset */
			} ioParam;
		struct					/* fileParam */
			{
			short ioFRefNum;	/* path reference number */
			char ioFVersNum;	/* version number */
			char filler1;		/* not used */
			short ioFDirIndex;	/* directory index */
			char ioFlAttrib;	/* file attributes */
			char ioFLVersNum;	/* version number */
			FInfo ioFlFndrInfo;	/* information used by the FInder */
			long ioDirID;		/* directory ID */
			short ioFlStBlk;	/* first allocation block of data fork */
			long ioFlLgLen;		/* logical eof of data fork */
			long ioFlPyLen;		/* physical eof of data fork */
			short ioFlRStBlk;	/* first allocation block of resource fork */
			long ioFlRLgLen;	/* logical eof of resource fork */
			long ioFlRPyLen;	/* physical eof of resource fork */
			long ioFlCrDat;		/* date and time of creation */
			long ioFlMdDat;		/* date and time of last mod */
			} fileParam;
		struct					/* volumeParam */
			{
			long filler4;		/* not used */
			short ioVolIndex;	/* volume index */
			long ioVCrDate;		/* date and time of initialization */
			long ioVLsMod;		/* date and time of last mod */
			short ioVAtrb;		/* volume attributes */
			short ioVNmFls;		/* number of files in directory */
			short ioVBitMap;	/* first block of volume bitmap */
			short ioVAllocPtr;	/* used internally */
			short ioVNmAlBlks;	/* number of allocation blocks */
			long ioVAlBlkSiz;	/* size of allocation blocks */
			long ioVClpSiz;		/* default clump size */
			short ioAlBlSt;		/* first block in volume block map */
			long ioVNxtCNID;	/* next unused node ID */
			short ioVFrBlk;		/* number of unused allocation blocks */
			short ioVSigWord;	/* volume signature */
			short ioVDrvInfo;	/* drive number */
			short ioVDRefNum;	/* driver reference number */
			short ioVFSID;		/* file system identifier */
			long ioVBkUp;		/* date and time of last backup */
			short ioVSeqNum;	/* used internally */
			long ioVWrCnt;		/* volume write count */
			long ioVFilCnt;		/* number of files on volume */
			long ioVDirCnt;		/* number of directories on volume */
			long ioVFndrInfo[8]; /* info used by FInder */
			} volumeParam;
		} HParamUnion;
	} HParamBlockRec, *HParmBlkPtr;

/* separate structures for above if union construction is not desired */

typedef struct					/* ioParam */
	{
	QElemPtr qLink;
	short qType;
	short ioTrap;
	Ptr ioCmdAddr;
	ProcPtr ioCompletion;
	OSErr ioResult;
	StringPtr ioNamePtr;
	short ioVRefNum;
	short ioRefNum;
	char ioVersNum;
	char ioPermssn;
	Ptr ioMisc;
	Ptr ioBuffer;
	long ioReqCount;
	long ioActCount;
	short ioPosMode;
	long ioPosOffset;
	} HioParam, *HioParamPtr;


typedef struct					/* fileParam */
	{
	QElemPtr qLink;
	short qType;
	short ioTrap;
	Ptr ioCmdAddr;
	ProcPtr ioCompletion;
	OSErr ioResult;
	StringPtr ioNamePtr;
	short ioVRefNum;
	short ioFRefNum;
	short filler2;
	short ioFDirIndex;
	char ioFlAttrib;
	char filler3;
	FInfo ioFlFndrInfo;
	long ioDirID;
	short ioFlStBlk;
	long ioFlLgLen;
	long ioFlPyLen;
	short ioFlRStBlk;
	long ioFlRLgLen;
	long ioFlRPyLen;
	long ioFlCrDat;
	long ioFlMdDat;
	} HfileParam, *HfileParamPtr;


typedef struct					/* volumeParam */
	{
	QElemPtr qLink;
	short qType;
	short ioTrap;
	Ptr ioCmdAddr;
	ProcPtr ioCompletion;
	OSErr ioResult;
	StringPtr ioNamePtr;
	short ioVRefNum;
	long filler4;
	short ioVolIndex;
	long ioVCrDate;
	long ioVLsMod;
	short ioVAtrb;
	short ioVNmFls;
	short ioVBitMap;
	short ioVAllocPtr;
	short ioVNmAlBlks;
	long ioVAlBlkSiz;
	long ioVClpSiz;
	short ioAlBlSt;
	long ioVNxtFNum;
	short ioVFrBlk;
	short ioVSigWord;
	short ioVDrvInfo;
	short ioVDRefNum;
	short ioVFSID;
	long ioVBkUp;
	short ioVSeqNum;
	long ioVWrCnt;
	long ioVFilCnt;
	long ioVDirCnt;
	long ioVFndrInfo[8];
	} HvolumeParam, *HvolumeParamPtr;
	

typedef struct					/* CInfoPBRec */
	{
	QElemPtr qLink;				/* next queue entry */		
	short qType;				/* queue type */
	short ioTrap;				/* routine trap */
	Ptr ioCmdAddr;				/* routine address */
	ProcPtr ioCompletion;		/* completion routine */
	OSErr ioResult;				/* result code */
	StringPtr ioNamePtr;		/* pathname */
	short ioVRefNum;			/* volume reference number, drive number,
									or working directory reference number */
	short ioFRefNum;			/* file reference number */
	short filler1;				/* not used */
	short ioFDirIndex;			/* directory index */
	char ioFlAttrib;			/* file attributes */
	char filler2;				/* not used */
	union
		{
		struct					/* hFileInfo */
			{
			FInfo ioFlFndrInfo;	/* info used by the Finder */
			long ioFlNum;		/* file number */
			short ioFlStBlk;	/* first allocation block of data fork */
			long ioFlLgLen;		/* logical eof of data fork */
			long ioFlPyLen;		/* physical eof of data fork */
			short ioFlRStBlk;	/* first allocation block of resource fork */
			long ioFlRLgLen;	/* logical eof of resource fork */
			long ioFlRPyLen;	/* physical eof of resource fork */
			long ioFlCrDat;		/* date and time of creation */
			long ioFlMdDat;		/* date and time of last mod */
			long ioFlBkDat;		/* date and time of last backup */
			FInfo ioFlXFndrInfo; /* addtional Finder info */
			long ioFlParID;		/* file's parent directory id */
			long ioFlClpSiz;	/* file's clump size */
			} hFileInfo;
		struct					/* dirInfo */
			{
			short ioDrUsrWds[8]; /* info used by the FInder */
			long ioDrDirID;		/* directory ID */
			short ioDrNmFls;	/* number of files in directory */
			short filler3[9];	/* not used */
			long ioDrCrDat;		/* date and time of creation */
			long ioDrMdDat;		/* date and time of last mod */
			long ioDrBkDat;		/* date and time of last backup */
			short ioDrFndrInfo[8]; /* additional info for Finder */
			long ioDrParID;		/* directory's parent directory ID */
			} dirInfo;
		} CInfoUnion;
	} CInfoPBRec, *CInfoPBPtr;

/* separate structures for above if union construction is not desired */

typedef struct
	{
	QElemPtr qLink;
	short qType;
	short ioTrap;
	Ptr ioCmdAddr;
	ProcPtr ioCompletion;
	OSErr ioResult;
	StringPtr ioNamePtr;
	short ioVRefNum;
	short ioFRefNum;
	short filler1;
	short ioFDirIndex;
	char ioFlAttrib;
	char filler2;
	FInfo ioFlFndrInfo;
	long ioFlNum;
	short ioFlStBlk;
	long ioFlLgLen;
	long ioFlPyLen;
	short ioFlRStBlk;
	long ioFlRLgLen;
	long ioFlRPyLen;
	long ioFlCrDat;
	long ioFlMdDat;
	long ioFlBkDat;
	FInfo ioFlXFndrInfo;
	long ioFlParID;
	long ioFlClpSiz;
	} hFileInfoPBRec, *hFileInfoPBPtr;


typedef struct
	{
	QElemPtr qLink;
	short qType;
	short ioTrap;
	Ptr ioCmdAddr;
	ProcPtr ioCompletion;
	OSErr ioResult;
	StringPtr ioNamePtr;
	short ioVRefNum;
	short ioFRefNum;
	short filler1;
	short ioFDirIndex;
	char ioFlAttrib;
	char filler2;
	short ioDrUsrWds[8];
	long ioDrDirID;
	short ioDrNmFls;
	short filler3[9];
	long ioDrCrDat;
	long ioDrMdDat;
	long ioDrBkDat;
	short ioDrFndrInfo[8];
	long ioDrParID;
	long filler4;				/* modified for 4.54  4/29/86 JSF */
	} DirInfoPBRec, *DirInfoPBPtr;



typedef struct					/* CMovePBRec */
	{
	QElemPtr qLink;				/* next queue entry */		
	short qType;				/* queue type */
	short ioTrap;				/* routine trap */
	Ptr ioCmdAddr;				/* routine address */
	ProcPtr ioCompletion;		/* completion routine */
	OSErr ioResult;				/* result code */
	StringPtr ioNamePtr;		/* pathname */
	short ioVRefNum;			/* volume reference number, drive number,
									or working directory reference number */
	long filler1;				/* not used */
	StringPtr ioNewName;		/* name of new directory */
	long filler2;				/* not used */
	long ioNewDirID;			/* directory ID of new directory */
	long filler3[2];			/* not used */
	long ioDirID;				/* directory ID of current directory */
	} CMovePBRec, *CMovePBPtr;


typedef struct					/* WDPBRec */
	{
	QElemPtr qLink;				/* next queue entry */		
	short qType;				/* queue type */
	short ioTrap;				/* routine trap */
	Ptr ioCmdAddr;				/* routine address */
	ProcPtr ioCompletion;		/* completion routine */
	OSErr ioResult;				/* result code */
	StringPtr ioNamePtr;		/* pathname */
	short ioVRefNum;			/* volume reference number, drive number,
									or working directory reference number */
	short filler1;				/* not used */
	short ioWDIndex;			/* working directory index */
	long ioWDProcID;			/* working directory user identifier */
	short ioWDVRefNum;			/* working directory's volume refnum */
	short filler2[7];			/* not used */
	long ioWDDirID;				/* working directory's directory ID */
	} WDPBRec, *WDPBPtr;
	

typedef struct
	{
	QElemPtr qLink;				/* next queue entry */		
	short qType;				/* queue type */
	short ioTrap;				/* routine trap */
	Ptr ioCmdAddr;				/* routine address */
	ProcPtr ioCompletion;		/* completion routine */
	OSErr ioResult;				/* result code */
	StringPtr ioNamePtr;		/* pathname */
	short ioVRefNum;			/* volume reference number, drive number,
									or working directory reference number */
	short ioRefNum;				/* path reference number */
	short filler;				/* not used */
	long ioFCBIndx;				/* FCB index */
	long ioFCBFlNm;				/* file number */
	short ioFCBFlags;			/* flags */
	short ioFCBStBlk;			/* first allocation block of file */
	long ioFCBEOF;				/* logical EOF */
	long ioFCBPLen;				/* Physical EOF */
	long ioFCBCrPs;				/* mark */
	short ioFCBVRefNum;			/* volume reference number */
	long ioFCBClpSiz;			/* file's clump size */
	long ioFCBParID;			/* parent directory ID */
	} FCBPBRec, *FCBPBPtr;

typedef struct					/* VCB */
	{
	QElemPtr qLink;				/* next queue entry */
	short qType;				/* queue type */
	short vcbFlags;				/* bit 15=1 if dirty */
	short vcbSigWord;			/* $4244 for HFS, $D2D7 for MFS*/
	long vcbCrDate;				/* date and time of initialization */
	long vcbLsBkUp;				/* date and time of last mod */
	short vcbAtrb;				/* volume attributes */
	short vcbNmFls;				/* number of files in directory */
	short vcbVBMSt;				/* first block of volume bit map */
	short vcbAllocPtr;			/* used internally */
	short vcbNmAlBlks;			/* number of allocation blocks */
	long vcbAlBlkSiz;			/* allocation block size */
	long vcbClpSiz;				/* default clump size */
	short vcbAlBlSt;			/* first block in bitmap */
	long vcbNxtCNID;			/* next unused node ID */
 	short vcbFreeBlks;			/* number of unused allocation blocks */
	String(27) vcbVN;			/* volume name */
	short vcbDrvNum;			/* drive number */
	short vcbDRefNum;			/* driver reference number */
	short vcbFSID;				/* file system identifier */
	short vcbVRefNum;			/* volume reference number */
	Ptr vcbMAdr;				/* pointer to block map */
	Ptr vcbBufAdr;				/* pointer to volume buffer */
	short vcbMLen;				/* number of bytes in block map */
	short vcbDirIndex;			/* used internally */
	short vcbDirBlk;			/* used internally */
	long vcbVolBkUp;			/* date and time of last backup */
	short vcbVSeqNum;			/* used internally */
	long vcbWrCnt;				/* volume write count */
	long vcbXTClpSiz;			/* clump size of extents tree file */
	long vcbCtClpSiz;			/* clump size of catalog tree file */
	short vcbNmRtDirs;			/* number of directories in root */
	long vcbFilCnt;				/* number of files on volume */
	long vcbDirCnt;				/* number of directories on volume */
	long vcbFndrInfo[8];		/* info used by the Finder */
	short vcbVCSize;			/* used internally */
	short vcbVBMCSiz;			/* used internally */
	short vcbCtlCSiz;			/* used internally */
	short vcbXTAlBks;			/* size of blocks in extents tree file */
	short vcbCTAlBks;			/* size of blocks in catalog tree file */
	short vcbXTRef;				/* path reference # for extents tree file */
	short vcbCTRef;				/* path reference # for catalog tree file */
	long vcbCtlBuf;				/* pointer to extents and catalog caches */
	long vcbDirIDM;				/* directory last searched */
	short vcbOffsM;				/* offspring index at last search */
	} VCB, *VCBPtr;

typedef struct					/* DrvQEl */
	{
	QElemPtr qLink;				/* next queue entry */
	short qType;				/* queue type */
	short dQDrive;				/* drive number */
	short dQRefNum;				/* driver reference number */
	short dQFSID;				/* file system identifier */
	short dQDrvSize;			/* number of logical blocks */
	} DrvQEl, *DrvQElPtr;	

#endif
