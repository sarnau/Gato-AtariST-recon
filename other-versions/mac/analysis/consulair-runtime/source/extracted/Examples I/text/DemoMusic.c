// DemoAct.C
// Simple tunes for MacC demo program DEMO.C
// Bob Denny October, 1984
 
#define HARD_DISK
 
#ifdef HARD_DISK
	#include	"Lib:MacDefs.H"
	#include	"Lib:osio.h"
	#include "Lib:pbDefs.h"
#else
	#include	<MacDefs.H>
	#include	<osio.h>
	#include <pbDefs.h>
#endif
 
// IOP_INIT - Hack to statically initialize sound I/O
//  parameter block.

iop_init()
	{
#asm
;
; Parameter block for sound driver calls
;
		DC.L	0		;ioLink
		DC.W	5		;ioType
		DC.W	0		;ioTrap
		DC.L	0		;ioCmdAddr
		DC.L	0		;ioCompletion
		DC.W	0		;ioResult
		DC.L	0		;ioNamePtr
		DC.W	0		;ioVRefNum (unused by sound)
		DC.W	-4		;ioRefNum (sound driver)
		DC.B	0		;ioVersNum (unused)
		DC.B	2		;ioPermssn (writing)
		DC.L	0		;ioMisc (unused)
		DC.L	0		;ioBuffer
		DC.L	0		;ioByteCount
		DC.L	0		;ioActCount (unused)
		DC.W	0		;ioPosMode (unused)
		DC.L	0		;ioPosOffset (unused)
#endasm
	}

// SOUND_1 -- Initialization hack for 1st sound

sound_1()
   {
#asm
		dc.w	@1 - @0	;Length (not part of buffer passed!)
@0:
		dc.w	$FFFF		;Square wave buffer
		DC.W	$05CC		;Middle C
		DC.W	$100		;Med ampl
		DC.W	15			;240 beats/sec
		DC.W	$0459		;F above mC
		DC.W	$100
		DC.W	15
		DC.W	$037A		;A above mC
		DC.W	$100
		DC.W	30
		DC.W	0,0,0		;End	
@1:
#endasm
   }

// PLAY_TUNE() - Make some simple monophonic sounds

play_tune(sound)
unsigned short *sound;	// Sound buffer -- length (bytes) followed by data
	{
	ioParam *pp;
	unsigned short *tp;
	
	pp = (ioParam *)iop_init;
	tp = (unsigned short *)sound_1;
	
	pp->ioBuffer = (Ptr)(tp + 1);
	pp->ioReqCount = (unsigned long)tp[0];
	
	pbCall(pp, 0, 0xA003);					// Above didn't expand nicely
	}
