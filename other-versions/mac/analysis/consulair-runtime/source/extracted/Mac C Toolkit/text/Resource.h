//	Resource.h
//	Resource Manager interface
//	© Copyright 1984 Consulair Corp
//	All Rights Reserved

//	This file contains copyrighted material from:
//		Apple Computer, Inc: 1982, 1983, 1984
//		Stanford University, SUMEX project: 1984

//	Sep 10, 1984 12:50 PM

  
// Resource Manager Definitions

#ifndef ResourceLoaded
   
  #define ResourceLoaded

// Resource typedef   
   
   typedef   long   ResType;
    
// Resource attribute byte
    
  // Resource bits
    
    #define	resSysRef       128
    #define	resSysHeap      64
    #define	resPurgeable    32
    #define	resLocked       16
    #define	resProtected    8
    #define	resPreload      4
    #define	resChanged      2
    #define	resUser         1
  
  // Map Atrtributes
    
    #define	mapReadOnly     128
    #define	mapCompact      64
    #define	mapChanged      32
  
  // Error Messages
    
    #define	resNotFound     -192
    #define	resFNotFound    -193
    #define	addResFailed    -194
    #define	addRefFailed    -195
    #define	rmvResFailed    -196
    #define	rmvRefFailed    -197
    
// Functions returning other than integer or Ptr
  
  #define GetIndResource (Handle)GetIndResource
  #define GetNamedResource (Handle)GetNamedResource
  #define GetResource (Handle)GetResource
   
#endif
