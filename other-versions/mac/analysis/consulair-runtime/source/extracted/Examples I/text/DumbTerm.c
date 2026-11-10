/*********************************************************************************
 *
 *	Dumb Terminal emulator sample Mac C program
 *
 *	Written by: Michael G. Lehman
 *			Tardis Software
 *			Pebble Beach, CA
 *
 *********************************************************************************/
 
 /* Copyright 1984 by Tardis Software
 
 	Distributed with permission by Consulair Corporation
	May not be resold.
	*/
/*

This is a simple terminal emulation program which opens the input and output
serial ports (it's set up for port B, but it can be changed to port A
by changing the parms to TKopen), sets the input port buffer size to 2048 
bytes, and then goes into a loop waiting for input from the keyboard or
serial port.  It is normally full duplex, but enabling the #define halfDuplex
statement will make it half duplex (it will echo locally and remotely).
Quit back to the finder with the Enter Key.

*/

#Options Z

#include "stdio.h"
#include "MacCdefs.h"	/* so we get sioA/Bin/out stuff */
#include "osio.h"	/* to get parm block stuff */
#include "pbdefs.h"

#define EnterKey 0x03
#define KBD 0
#define TTY 0
// #define halfDuplex

extern long TKopen();

main()
{
  long ochan,ichan;
  char ch;
  char serial_in_buf[2048];
  CntrlParam cp;
  
  ochan = TKopen(serialdevice,sioBout,0);	/* 9600 baud */
  ichan = TKopen(serialdevice,sioBin,0);	/* 9600 baud also */

  /* now give the serial driver some room to breath */
  
    clearbytes(&cp,sizeof(cp));
    cp.ioRefNum = sioBin;
    cp.CSCode = 9;	/* set new buffer */
    cp.csp.asyncInBuff.asncBPtr = serial_in_buf;
    cp.csp.asyncInBuff.asncBLen = sizeof(serial_in_buf);
    PBControl(&cp,0);	/* go do it */
    
  InitCursor();
  while(1) /* we do this forever until a break */
    {
      while(eof(stdin) && eof(ichan));
      
      if (!eof(stdin)) /* then character from the keyboard */
        {
	if ((ch = inchr(stdin)) == EnterKey)		/* we are done, exit */
	  break;
	echo(ochan,ch);
	#ifdef halfDuplex
	  echo(stdout,ch);
	  #endif
	}
      else
        {
	ch = inchr(ichan);
	echo(stdout,ch);			/* and on the screen */
	#ifdef halfDuplex
	  echo(ochan,ch);		/* half duplex, if you please */
	  #endif
	}
    }
}
