//	MiscMgr.h
//	Scrap and Desk Mgr defs
//	© Copyright 1984 Consulair Corp
//	All Rights Reserved

//	This file contains copyrighted material from:
//		Apple Computer, Inc: 1982, 1983, 1984
//		Stanford University, SUMEX project: 1984

//	Sep 10, 1984 12:50 PM

// Requires nothing

  #define MiscMgrLoaded

// for Desk Manager
  
  #define	undoCmd      0 
  #define	cutCmd       2 
  #define	copyCmd      3 
  #define	pasteCmd     4 
  #define	clearCmd     5 
  
// for Scrap Manager
  
  #define	noTypeErr   -102 

// for Scrap Manager
  
  struct __SC
    {
    long	scrapSize;
    Handle	scrapHandle;
    short	scrapCount;
    short	scrapState;
    char	*scrapName;
    };
  
  #define ScrapStuff struct __SC
  
//  Functions returning other then integer 
  
  #define InfoScrap (ScrapStuff *)InfoScrap
  


