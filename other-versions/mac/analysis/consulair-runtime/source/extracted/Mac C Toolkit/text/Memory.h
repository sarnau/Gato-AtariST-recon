//	Memory.h
//	Mac Memory Manager defs
//	© Copyright 1984 Consulair Corp
//	All Rights Reserved

//	This file contains copyrighted material from:
//		Apple Computer, Inc: 1982, 1983, 1984
//		Stanford University, SUMEX project: 1984

//	Sep 10, 1984 12:50 PM


// Requires Macdefs.h

#ifndef MemoryLoaded

  #ifndef MacdefsLoad
    #include "macdefs.h"
    #endif

#define MemoryLoaded

// Error Codes
  
  // Memory Manager
    //Not enough room in heap zone 
      #define	memFullErr   -108
    
    //Master Pointer was NIL in HandleZone or other   
      #define	nilHandleErr -109
    
    //WhichZone failed (applied to free block)        
      #define	memWZErr     -111
     
    //trying to purge a locked or non-purgeable block 
      #define	memPurErr    -112
    
    //All is well 
      #define	noErr        0   


// Max data block size  
  
  #define	MaxSize  0x800000
  #define	maxSize  0x800000	/* alternate spelling */

// Structure 

  struct Zone
    { 
    Ptr		bkLim;
    Ptr		purgePtr;
    Ptr		hFstFree;
    long	zcbFree;
    ProcPtr	gzProc;
    short	moreMast;
    short	flags;
    short	cntRel;
    short	maxRel;
    short	cntNRel;
    short	maxNRel;
    short	cntEmpty;
    short	cntHandles;
    long	minCBFree;
    ProcPtr	purgeProc;
    Ptr		sparePtr;
    Ptr		allocPtr;
    short	heapData;
    };
  
  #define Zone struct Zone
  typedef Zone * THz;

// Functions returning other than integer 
  
  #define GetZone (THz)GetZone
  #define PtrZone (THz)PtrZone
  #define HandleZone (THz)HandleZone
  
  #define NewPtr (Ptr)NewPtr
  #define NewHandle (Handle)NewHandle
  #define RecoverHandle (Handle)RecoverHandle
  
#endif



