// Device.h
// Device Manager interface
// Requires Macdefs.h

	#ifndef MacdefsLoaded
		#include "Macdefs.h"
		#endif
	#define DeviceLoaded
	
struct __DCEntry
	{
	Handle	dCtlDriver;
	short		dCtlFlags;
	short		dCtlQueue;
	Ptr		dCtlQHead;
	Ptr		dCtlQTail;
	Ptr		dCtlPosition;
	Handle	dCtlStorage;
	short		dCtlRefNum;
	long		dCtlCurTicks;
	Ptr		dCtlWindow;
	short		dCtlDelay;
	short		dCtlEMask;
	short		dCtlMenu;
	};

#define DCEntry struct __DCEntry

// Desk Accessory CSCode of control call

#define accEvent	64
#define accRun		65
#define accCursor	66
#define accMenu	67
#define accUndo	68
#define accCut		70
#define accCopy	71
#define accPaste	72
#define accClear	73
