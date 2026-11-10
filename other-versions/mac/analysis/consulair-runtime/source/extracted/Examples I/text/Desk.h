/****************************************************************/
/*								*/
/*								*/
/*		  	Desk.h					*/
/*								*/
/*		    Mac OS Interface defs.			*/
/*								*/
/*	Copyright (C) 1984 Consulair Corporation.		*/
/*		  All Rights Reserved				*/
/*								*/
/*								*/
/*		***Nov 28, 1984 8:10 AM***			*/
/*								*/
/*								*/
/****************************************************************/

// Requires window.h

#ifndef DeskLoaded

  #ifndef WindowLoaded
    #include "window.h"
    #endif
    
#define DeskLoaded

// Desk Accessory CSCode for control call

  #define accEvent	64
  #define accRun	65
  #define accCursor	66
  #define accMenu	67
  #define accUndo	68
  #define accCut	70
  #define accCopy	71
  #define accPaste	72
  #define accClear	73

#ifndef QElem
  // general queue data structure 
  
    struct QE
      {	
      struct QE *QLink;
      short	QType;
      char	QData[1];
      };
  
    #define QElem struct QE
  #endif
  
// Driver

  typedef struct
    {
    short	drvrFlags;
    short	drvrDelay;
    short	drvrEMask;
    short	drvrMenu;
    short	drvrOpen;
    short	drvrPrime;
    short	drvrCtl;
    short	drvrStatus;
    short	drvrClose;
    char	drvrName; 		// really count
    char	name[1];		// open ended
    } Driver;

// Device Control Entry

  typedef struct
     {
     long	dCtlDriver;
     short	dCtlFlags;
     short	dCtlQueue;
     QElem	*dCtlQHead;
     QElem	*dCtlQTail;
     long	dCtlPosition;
     Handle	dCtlStorage;
     short	dCtlRefNum;
     long	dCtlCurTicks;
     WindowPtr	dCtlWindow;
     short	dCtlDelay;
     short	dCtlEMask;
     short	dCtlMenu;
     } DeviceControl;
     
#endif
