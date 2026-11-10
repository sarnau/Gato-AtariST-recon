// Corrections to Consulair Mac C Header files 
// corrections & omissions
// Created October 15, 1985 David J. Burnard 

// Please add any items you find, and mail
// the additional corrections to 
// burnard@lll-crg.ARPA or
// DJB
// c/o 3 Guys with Computers 
// PO Box 7457
// Berkeley, CA 94707

/* always include this file after Consulair's header files,
      but before any custom header files, like IMLib.h */
    
/* MacDefs.h */
  #ifdef MacdefsLoaded
     /* add OSType definition (4 char literal) */
     typedef   long    OSType;
     
     /* add OSErr type definition and the null error */
     typedef   short   OSErr;
     #define   noErr   0
  #endif

/* OsIO.h */
   #ifdef OSioLoaded
     /* spelling error...was rFNumErr */
     #define   rfNumErr   -51
     
     /* add Finder attributes flags - wait till Apple corrects theirs */
     #define   cfInited       0x0100
     #define   cfHasChanged   0x0200
     #define   cfIsBusy       0x0400
     #define   cfNoCopy       0x0800
     #define   cfSystemFile   0x1000
     #define   cfHasBundle    0x2000
     #define   cfInvisible    0x4000
     #define   cfLocked       0x8000
     
     /* add Finder fdFlag values */
     #define   fTrash        -3
     #define   fDeskTop      -2
     #define   fDisk          0
     
     /* add File System attribute flags */
     #define   fsLocked       0x01
     #define   fsNoCopy       0x40
     #define   fsBusy         0x80
     
     
     /* add read/write permissions */
     #define   fsCurPerm    0
     #define   fsRdPerm     1
     #define   fsWrPerm     2
     #define   fsRdWrPerm   3
     
     /* add ioPosMode settings */
     #define   fsAtMark      0       /* at current position of mark - ignore ioPosOffset */
     #define   fsFromStart   1       /* offset relative to beginning of file */
     #define   fsFromLEOF    2       /* offset relative to logical end-of-file */
     #define   fsFromMark    3       /* offset relative to current mark */
     
     /* add an equivalent to ioParam... */
     typedef   struct __IO   IOParam;
     
  #endif

/* Osmisc.h */
   #ifdef OSmiscLoaded
     /* don't use these constants - use those above (OSio.h)... */
     #undef   fHasBundle
     #undef   fInvisible
   #endif

/* Packages.h */
  #ifdef PackagesLoaded
  
     /* redefine SFReply to use fName as in IM */
     #undef SFReply
     typedef struct {
       char    good;  
       char    copy;
       OSType  ftype;
       short   vRefNum; 
       short   version;
       char    fName; 
       char    Name[63]; 
     } SFReply;
     
   #endif