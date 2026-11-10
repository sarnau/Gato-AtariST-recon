/*
 * SerialDrvr.h		Gijs Mos			1/12/86
 *
 * Serial driver symbols as documented in Inside Macintosh. Written to
 * interface to Consulair's MacC compiler.
 *
 * Copyright 1984	Apple Computer Inc.		All Rights Reserved
 * (external specifications from Inside Macintosh)
 *
 * Copyright 1986	Free University of		All Rights Reserved
 * (C version)		Amsterdam,
 *			Dept. of Biology
 *
 * Some values for which IM gives no mnemonics can be obtained if you
 * define the symbol SERIAL_ADDITIONS before including this file.
 *
 * Modification History
 *
 *	1/12/86	Initial coding				(GJM)
 */


/* Driver reset information - Baud rates */

#define	baud300		380		/* 300 baud etc. */
#define	baud600		189
#define	baud1200	94
#define	baud1800	62
#define	baud2400	46
#define	baud3600	30
#define	baud4800	22
#define	baud7200	14
#define	baud9600	10
#define	baud19200	4
#define	baud57600	0

/*  Driver reset information - Stop bit selection */

#define	stop10		0x4000		/* 1 stop bit */
#define	stop15		0x8000		/* 1.5 stop bit */
#define stop20		0xC000		/* 2 stop bit */

/*  Driver reset information - Parity bit selection */

#define	noParity	0x2000		/* no parity */
#define	oddParity	0x1000
#define evenParity	0x3000

/*  Driver reset information - Character size selection */

#define	data5		0x0000		/* 5 databits per char, etc. */
#define	data6		0x0400
#define	data7		0x0800
#define	data8		0x0C00

/* Masks for errors */

#define	swOverrunErr	1	/* software overrun error */
#define	parityErr	16	/* parity error */
#define	hwOverrunErr	32	/* hardware overrun error */
#define	framingErr	64	/* framing error */

/* Masks for changes that cause events to be posted */

#define ctsEvent	32	/* set if CTS change posts event */
#define	breakEvent	128	/* set if break posts event */

/* Indication that an XOff character was sent */

#define	xOffWasSent	0x80	/* XOff was sent */

/* Result codes */

#ifndef noErr
#	define noErr	0
#endif
#ifndef	openErr
#	define openErr	-23
#endif

/* Port identifiers */

#define sPortA		0	/* modem port */
#define sPortB		1	/* printer port */

/* Control/Status types */

struct SerShk {
	char	fXOn;		/* XOn/XOff output flow control flag */
	char	fCTS;		/* CTS hardware handshake flag */
	char	xOn;		/* XOn character */
	char	xOff;		/* XOff character */
	char	errs;		/* errors that cause abort */
	char	evts;		/* status changes that cause events */
	char	fInX;		/* XOn/XOff input flow control flag */
	char	null		/* filler */
};

typedef struct SerShk SerShk;

struct SerStaRec {
	char	cumErrs;	/* cumulative errors */
	char	xOffSent;	/* XOff sent as input flow control */
	char	rdPend;		/* Read pending flag */
	char	wrPend;		/* Write pending flag */
	char	ctsHold;	/* CTS flow control hold flag */
	char	xOffHold	/* XOff received as output flow control */
};

typedef struct SerStaRec SerStaRec;

/* For the following symbols there aren't mnemonics provided in IM.
   To avoid conflicts they are included conditionally.
*/

#ifdef SERIAL_ADDITIONS
  /* Control function codes */

  #define	ResetCode	8	/* Reset serial driver */
  #define	SetBufCode	9	/* Set input buffer */
  #define	HShakeCode	10	/* Set hand shake mode */
  #define	ClrBrkCode	11	/* Stop transmitting BREAK */
  #define	SetBrkCode	12	/* Start transmitting BREAK */
  #define	BaudRateCode	13	/* Set baud rate */
  #define	ReplaceCode	19	/* Set parity error replacement */
  #define	SetXOffCode	21	/* Set XOff for output control */
  #define	ClearXOffCode	22	/* Clear XOff for input control */
  #define	CSendXOnCode	23	/* Conditionally send XOn */
  #define	SendXOnCode	24	/* Unconditionally send XOn */
  #define	CSendXOffCode	25	/* Conditionally send XOff */
  #define	SendXOffCode	26	/* Unconditionally send XOff */
  #define	ResetSSCCode	27	/* Reset SSC channel */

  /* Status function codes */
  
  #define	GetBufCode	2	/* Get # input chars in buffer */
  #define	ErrFlagCode	8	/* Get (error) status */
  
  /* ROM driver names ( WARNING: C style strings ) */
  
  #define	aInName		".AIn"	/* modem port input driver name */
  #define	aOutName	".AOut"	/* modem port output driver name */
  #define	bInName		".BIn"	/* printer port input driver name */
  #define	bOutName	".BOut"	/* printer port output driver name */

  /* Driver reference numbers */
  
  #define	aInRef		-6	/* modem port input driver ref */
  #define	aOutRef		-7	/* modem port output driver ref */
  #define	bInRef		-8	/* printer port input driver ref */
  #define	bOutRef		-9	/* printer port output driver ref */

#endif
