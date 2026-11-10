//	MacCIO.C
//	© Copyright 1984 Consulair Corp
//	All Rights Reserved

#Options -P -I -N M

// Dec 18, 1985	Fixed findfile for 0 file names
// 18-JUN-85:	return FFFF on eof from readchar (or write to read-only)

/* Routines in this file:
  
  callIOError
  deletefile
  eoffile
  filelength
  findfile
  readchar
  initfileio
  setfileposition
  setIOError
  truncatefile
  writechar
  
  */

/* Declarations */
  
  #include "MacCdefs.h"
  #include "MacCIOdefs.h"
  
  /* Declared Here */
  
    static void allocBuff();
    static void fillWrite();
    static void fillRead();
    static void flushBuffer();
    static void startRead();
    static void startWrite();
    static void waitIODone();
    
    /* Declared in assembly */
      
      char findfile();
      static char startFlush();
      
      void callIOError();
      int findfileno();
    
    long filelength();
    long getfileposition();
    
    struct FCB *fcbarea[maxfiles];
    struct FIB *fibarea[maxfiles];
    struct FIB *fibvec[maxfiles+1];
    
    #define ReadAsynch 0xA402
    #define WriteAsynch 0xA403

  /* Declared Elsehwere */
  
    extern char Linrange();
    
    extern short OSclose();
    extern short OSopen();
    extern short OScreate();
    extern short OSfind();
    
    extern char *getmemz();
    
    extern long MACgeteof();
    extern long LMAX();
    extern long LMIN();

/* Our File I/O Stuff */

  initfileio()
    {
    clearbytes(fibvec, sizeof fibvec);
    };
  
  asmroutines()
    {
    #asm
    
      XREF OSDELETE
      
      MAXFILES		EQU	6
      
      EOFCHAR		EQU	$FFFF
      
      READ		EQU	1
      WRITE		EQU	2
      READWRITE		EQU	3
      
    ; BUFFER STRUCTURE
      
      BUFFADDR		EQU	0
      BUFFSIZE		EQU	4
      BUFFPOS		EQU	8
      BUFFSTATUS	EQU	12
      BUFFDIRTY		EQU	13
    
    ; FIB STRUCTURE
      
      FCB		EQU	0
      CURRPOS		EQU	4
      LASTPOS		EQU	8
      BUFFERORG		EQU	12
      BYTEPTR		EQU	16
      BUFFEREND		EQU	20
      BUFFER		EQU	24
      IOERRORLOC	EQU	28
      BUFFERA		EQU	32
      BUFFERB		EQU	46
      ACCESS		EQU	60
    
    ;int findfileno()
      ;{
      ;int i;
      ;i = 0;
      ;while (i < maxfiles) 
	;if (fibvec[++i] == 0)  return i;
      ;return 0;
      ;};
      
      XDEF FINDFILENO
      FINDFILENO:
	
	LEA FIBVEC+4(A5),A0
	CLR D0
	FINDFILENOLP:
	  ADDQ #1,D0
	  TST.L (A0)+
	    BEQ.S GOTFILENO
	  CMP #MAXFILES,D0
	    BLT FINDFILENOLP
	
      RETFALSE:
	  CLR.L D0
	
	GOTFILENO:
	  RTS
    
    ;short eoffile(fib)
      ;struct FIB *fib;
      ;{
      ;return fib->currpos >= fib->lastpos? 1:0;
      ;};
      
      XDEF EOFFILE
      EOFFILE:
	
	MOVE.L D0,A0		; FIB
	MOVE.L LASTPOS(A0),D0	; LASTPOS
	CMP.L CURRPOS(A0),D0	; COMPARE TO CURRPOS
	  BHI RETFALSE		; LASTPOS > CURRPOS
      RETTRUE:
	ST D0
	RTS
    
    ;short findfile(filename)
      ;char *filename;
      ;{
      ;return (OSfind(filename));
      ;};
      
      XDEF FINDFILE
      FINDFILE:
	TST.L D0
	BEQ.S @1
	  BSR OSFIND
	  EXT D0
	  EXT.L D0
	@1:
	RTS
    
    ;short deletefile(filename)
      ;char *filename;
      ;{
      ;if (findfile(filename)) 
	;return (OSdelete(filename));
      ;};
      
      XDEF DELETEFILE
      DELETEFILE:
	
	BSR OSDELETE
	RTS
    
    ;long getfileposition(fib)
      ;struct FIB *fib;
      ;{
      ;return(fib->currpos);
      ;};
      
      XDEF GETFILEPOSITION
      GETFILEPOSITION:
	
	MOVE.L D0,A0			; FIB
	MOVE.L CURRPOS(A0),D0		; CURRPOS
	RTS
      
    
    ;long filelength(fib)
      ;struct FIB *fib;
      ;{
      ;return(fib->lastpos);
      ;};
      
      XDEF FILELENGTH
      FILELENGTH:
	
	MOVE.L D0,A0			; FIB
	MOVE.L LASTPOS(A0),D0		; LASTPOS
	RTS
	
    
    ;struct FIB *truncatefile(fib)
      ;struct FIB *fib;
      ;{
      ;if (fib->access != 1)  fib->lastpos = fib->currpos;
      ;return(fib);
      ;};
      
      XDEF TRUNCATEFILE
      TRUNCATEFILE:
	
	MOVE.L D0,A0			; FIB
	CMP.B #READ,ACCESS(A0)
	  BEQ.S TRUNCRET
	MOVE.L CURRPOS(A0),LASTPOS(A0)
      TRUNCRET:		; A0 = FIB
	RTS
      
    
    ;char readchar(fib)
      ;struct FIB *fib;
      ;{
      ;char chr;
      ;if (fib != 0) 
	;{
	;if ((fib->access == 2))  return (eofchar); 
	;if (fib->currpos >= fib->lastpos)  return (eofchar); 
	;if (fib->bufferptr == 0)  fillread(fib, fib->currpos);
	
	;chr =*(fib->bufferptr);
	;fib->currpos +=1;
	;if ((fib->bufferptr +=1) >= fib->bufferend) 
	  ;{
	  ;fillRead(fib, fib->currpos);
	  ;};
	
	;return chr;
	;};
      ;};
      
      XDEF READCHAR
      READCHAR:
	; PRESERVES A2-A6,D2-D6
	MOVE.L D0,A0			; FIB
	CMP.B #WRITE,ACCESS(A0)
	  BEQ.S RET_EOF
	MOVE.L LASTPOS(A0),D1
	CMP.L CURRPOS(A0),D1
	  BLS.S RET_EOF		; LASTPOS <= CURRPOS
	MOVE.L BYTEPTR(A0),A1
	MOVE.L A1,D7
	  BNE.S READ1
	
	; BY HERE, NEED TO FILL BUFFER
	  
	  ; D0 = FIB
	  MOVEM.L A0-A6/D2-D6,-(SP)	; SAVE REGS
	  MOVE.L CURRPOS(A0),D1	; CURRPOS
	  BSR FILLREAD
	  MOVEM.L (SP)+,A0-A6/D2-D6	; RESTORE
	  MOVE.L BYTEPTR(A0),A1
	
      READ1:
	; A0 = FIB
	; A1 = BUFFER PTR
	
	MOVE.B (A1)+,D0		; CHARACTER
      
	; D0 = CHARACTER
	; A0 = FIB
	; A1 = BYTEPTR FOR NEXT BYTE
	
	ADD.L #1,CURRPOS(A0)
	MOVE.L A1,BYTEPTR(A0)
	CMP.L BUFFEREND(A0),A1
	  BLT.S READRET		; BYTEPTR < BUFFEREND
	
	MOVEM.L A2-A6/D0-D6,-(SP)	; SAVE REGS
	MOVE.L A0,D0			; FIB
	MOVE.L CURRPOS(A0),D1		; CURRPOS
	BSR FILLREAD
	MOVEM.L (SP)+,A2-A6/D0-D6	; RESTORE
      
      READRET:	;D0 = CHARACTER
	AND #$FF,D0
	RTS
      
      RET_EOF:
	MOVE #EOFCHAR,D0
	RTS
    
    ;char writechar(fib, chr)
      ;char chr;
      ;struct FIB *fib;
      ;{
      ;if (fib != 0) 
	;{
	;if (fib->access == 1)  return eofchar; /* oops */
	;if (!fib->buffervalid)  fillbuffer(fib, fib->currpos);
	;fib->buffer->dirty = 1;
	;*(fib->bufferptr) = chr;
	;fib->currpos +=1;
	;if ((fib->bufferptr +=1) >= fib->bufferend)  
	  ;{
	  ;fillbuffer(fib, fib->currpos);
	  ;};
	
	;return chr;
	;};
      ;};
      
      XDEF WRITECHAR
      WRITECHAR:
	; PRESERVES D2-D6/A2-A6
	
	MOVE.L D0,A0			; FIB
	CMP.B #READ,ACCESS(A0)
	  BEQ RET_EOF
	
	TST.L BYTEPTR(A0)
	  BNE.S WRITE1
	
	; A0 = FIB
	; D0 = FIB
	
	MOVEM.L A0-A6/D0-D6,-(SP)	; SAVE REGS
	MOVE.L CURRPOS(A0),D1		; CURRPOS
	BSR FILLWRITE
	MOVEM.L (SP)+,A0-A6/D0-D6	; RESTORE
	
      WRITE1:
	; D1 = CHARACTER
	; A0 = FIB
	
	MOVE.L BUFFER(A0),A1
	ST BUFFDIRTY(A1)		; BUFFER->DIRTY = TRUE
	MOVE.L BYTEPTR(A0),A1
	MOVE.B D1,D0			; CHARACTER
	MOVE.B D0,(A1)+		; STORE CHARACTER
	
	; D0 = CHARACTER
	; A0 = FIB
	; A1 = BYTEPTR FOR NEXT BYTE
	
	ADD.L #1,CURRPOS(A0)
	MOVE.L A1,BYTEPTR(A0)
	CMP.L BUFFEREND(A0),A1
	  BLT.S READRET		; BYTEPTR < BUFFEREND
	
	MOVEM.L A0-A6/D0-D6,-(SP)	; SAVE REGS
	MOVE.L A0,D0			; FIB
	MOVE.L CURRPOS(A0),D1		; CURRPOS
	BSR FILLWRITE
	MOVEM.L (SP)+,A0-A6/D0-D6	; RESTORE
	RTS
    
    ; CALLIOERROR
      
      CALLIOERROR:
	; D0 = ADDRESS OF FIB
	; D1 = PARM
	MOVE.L D0,A0
	TST.L IOERRORLOC(A0)
	  BNE.S @1
	RTS
      @1:
	MOVE.L IOERRORLOC(A0),A0
	JMP (A0)
    
    ;setIOError(fib, errorloc)
      ;struct FIB *fib;
      ;char *errorloc;
      ;{
      ;fib->ioErrorLoc = errorloc;
      ;};
      
      XDEF SETIOERROR
      SETIOERROR:
      
	MOVE.L D0,A0
	MOVE.L D1,IOERRORLOC(A0)
	RTS
    
    #endasm
    };
  
  void _flushfile(fib)
    struct FIB *fib;
    {
    struct FCB *fcb;
    if (fib != 0) 
      {
      waitIODone(fib);
      fcb = (struct FCB *)fib->fcb;
      if (fib->access != 1) 
	{
	fib->lastpos = LMAX(fib->lastpos, fib->currpos);
	flushBuffer(fib, &fib->bufferA);
	flushBuffer(fib, &fib->bufferB);
	MACseteof(fcb, fib->lastpos);
	/*OSflush(fcb); */
	};
      };
    };
    
  
  short closefile(fib)
    struct FIB *fib;
    {
    short result;
    int i;
    struct FCB *fcb;
    
    if (fib != 0) 
      {
      i = 0;
      while (++i <= maxfiles) 
	if (fibvec[i] == fib)  break;
      if (i > maxfiles)  return 0; /* didn't find it */
      
      _flushfile(fib);
      fcb = (struct FCB *)fib->fcb;
      result = OSclose(fcb);
      retmem(fib->bufferA.address);
      retmem(fib->bufferB.address);
      retmem(fcb);
      retmem(fib);
      fibvec[i] = 0;
      return result;
      };
    return 0;
    };
    
  
  struct FIB *openfile(filename, parms)
    char *filename;
    long *parms;
    {
    char resourceflag;
    short dir, newfile;
    int fileno, filesize;
    long buffersize, altBuffersize;
    
    struct FCB *fcb;
    struct FIB *fib;
    
    if (Linrange(parms, 0, 0x100))
      
	{
	dir = (short)parms;
	buffersize = defBufferSize;
	altBuffersize = 0;
	}
      else
	{
	dir = parms[0];
	buffersize = parms[1];
	altBuffersize = parms[2];
	};
    
    if (dir < 0)
      
	{
	resourceflag = 1;
	dir &= 0xF
	}
      else resourceflag = 0;
    
    if ((fileno = findfileno()) != 0) 
      {
      
      newfile = 0;
      if (findfile(filename) == 0)  /* It's a new file */
	if (dir == 1)
	   return 0;
	  else /*  create the file */
	    {
	    if (OScreate(filename) == 0)  return 0; /* an error */
	    newfile = 1;
	    };
      
      fcb = (struct FCB *)getmemz(sizeof(struct FCB));
      
      if (OSopen(fcb, filename, dir, resourceflag)) 
	{
	fib = (struct FIB *)getmemz(sizeof(struct FIB));
	
	/* fib->currpos = 0 */
	/* fib->bufferorg = 0 */
	/* fib->byteptr = 0; */
	
	fib->fcb = (char *)fcb;
	
	allocBuff(&fib->bufferA, buffersize);
	allocBuff(&fib->bufferB, altBuffersize);
	
	fib->access = dir;
	fib->buffer = &fib->bufferA;
	fib->lastpos = MACgeteof(fcb);
	fibvec[fileno] = fib;
	return fib;
	};
      if (fcb->misc.IOOwnBuf != 0) 
	retmem(fcb->misc.IOOwnBuf);
      retmem(fcb);
      };
    return 0;
    };
    
  
  static void allocBuff(buffer, size)
    struct BUFFER *buffer;
    long size;
    {
    /* buffer->status = bufferEmtpy */
    if (size != 0) 
      {
      buffer->size = size;
      buffer->address = getmemz(size+2);
      /* buffer->pos = 0 */
      /* buffer->dirty = 0 */
      };
    };
  
  setfileposition(fib, position)
    struct FIB *fib;
    long position;
    {
    long offset;
    if (fib != 0) 
      {
      waitIODone(fib);
      if (fib->access == 1)
	 fillRead(fib, position);
	else
	  {
	  fib->lastpos = LMAX(fib->lastpos, fib->currpos);
	  fillWrite(fib, position);
	  };
      
      waitIODone(fib);
      OSflush(fib->fcb); /* PATCH */
      };
    };
    
  static void waitIODone(fib)
    struct FIB *fib;
    {
    int result;
    while ((result = ((struct FCB *)fib->fcb)->IOResult) > 0) ;
    if (result < 0) 
      if (result != EOF_Error)  callIOError(fib, result);
    if (fib->bufferA.status == bufferBusy) 
      fib->bufferA.status = bufferValid;
    if (fib->bufferB.status == bufferBusy) 
      fib->bufferB.status = bufferValid;
    };
  
  static void startRead(fib, buffer, pos)
    struct FIB *fib;
    struct BUFFER *buffer;
    long pos;
    {
    long nbytes;
    
    if (buffer->address != 0) 
      {
      pos &=  -buffer->size;
      nbytes = LMIN(buffer->size, fib->lastpos - pos);
      if (nbytes > 0) 
	{
	MACByteIO(ReadAsynch, fib->fcb, buffer->address, pos, nbytes);
	buffer->status = bufferBusy;
	buffer->pos = pos;
	buffer->dirty = 0;
	};
      };
    };
  
  static long setBuffer(fib, buffer)
    struct FIB *fib;
    struct BUFFER *buffer;
    {
    /* return next position */
    /* buffer is valid */
    fib->buffer = buffer;
    fib->byteptr = buffer->address;
    fib->bufferend = buffer->address + buffer->size;
    fib->currpos = fib->bufferorg = buffer->pos;
    return buffer->pos + buffer->size;
    };
  
  static char validBuffer(buffer, pos)
    struct BUFFER *buffer;
    long pos;
    {
    if (buffer->status != bufferValid)  return 0;
    return Linrange(pos - buffer->pos, 0, buffer->size-1);
    };
  
  static char checkBuffer(fib, buffer, altbuffer, position)
    struct FIB *fib;
    struct BUFFER *buffer, *altbuffer;
    long position;
    {
    long nextpos;
    switch ( buffer->status )
      {
      case bufferBusy:
	waitIODone(fib);
      
      case bufferValid:
	{
	if (validBuffer(buffer, position)) 
	  {
	  nextpos = setBuffer(fib, buffer);
	  if (!startFlush(fib, altbuffer)) 
	    startRead(fib, altbuffer, nextpos);
	  return(1);
	  };
	};
      };
    return(0);
    };
  
  static void startWrite(fib, buffer)
    struct FIB *fib;
    struct BUFFER *buffer;
    {
    long nbytes;
    
    waitIODone(fib);
    buffer->status = bufferBusy;
    buffer->dirty = 0;
    nbytes = LMAX(0,
      LMIN(LMAX(fib->lastpos, fib->currpos) - buffer->pos, buffer->size));
    MACByteIO(WriteAsynch,
      fib->fcb, buffer->address, buffer->pos, nbytes);
    };
  
  static char startFlush(fib, buffer)
    struct FIB *fib;
    struct BUFFER *buffer;
    {
    long nbytes;
    
    if (buffer->status == bufferValid) 
      {
      if (buffer->dirty) 
	{
	startWrite(fib, buffer);
	return(1);
	};
      };
    return(0);
    };
  
  static void flushBuffer(fib, buffer)
    struct FIB *fib;
    struct BUFFER *buffer;
    {
    long nbytes;
    if (startFlush(fib, buffer))  waitIODone(fib);
    };
  
  static void fillRead(fib, position)
    struct FIB *fib;
    long position;
    {
    long bufferorg;
    struct BUFFER *buffer;
    struct BUFFER *altbuffer;
    
    if (position >= fib->lastpos) 
      {
      fib->byteptr = 0;
      fib->currpos = fib->lastpos;
      return;
      };
    
    /* position is guaranteed to be valid */
    
    buffer = &fib->bufferA;
    altbuffer = &fib->bufferB;
    
    if (!checkBuffer(fib, buffer, altbuffer, position)) 
      if (!checkBuffer(fib, altbuffer, buffer, position)) 
	{
	flushBuffer(fib, buffer);
	startRead(fib, buffer, position);
	checkBuffer(fib, buffer, altbuffer, position);
	};
    
    fib->currpos = position;
    fib->byteptr +=  (position - fib->bufferorg);
    };
    
  
  static void fillWrite(fib, position)
    struct FIB *fib;
    long position;
    {
    long basepos;
    struct BUFFER *buffer;
    struct BUFFER *altbuffer;
    
    buffer = &fib->bufferA;
    altbuffer = &fib->bufferB;
    
    if (position < fib->lastpos) 
      {
      fillRead(fib, position);
      return;
      };
    
    if (!validBuffer(buffer, position)) 
      if (validBuffer(altbuffer, position))
	 swapLong(&altbuffer, &buffer);
	else
	  {
	  if (altbuffer->address != 0) 
	    if (fib->buffer == buffer) 
	      {
	      setBuffer(fib, altbuffer);
	      swapLong(&altbuffer, &buffer);
	      };
	  
	  flushBuffer(fib, buffer);
	  basepos = position & -buffer->size;
	  if (basepos < fib->lastpos)
	    
	      {
	      startRead(fib, buffer, position);
	      waitIODone(fib);
	      }
	    else
	      {
	      buffer->pos = basepos;
	      buffer->status = bufferValid;
	      };
	  
	  };
	
    setBuffer(fib, buffer);
    startFlush(fib, altbuffer);
    fib->currpos = position;
    fib->byteptr += (position - fib->bufferorg);
    };
    















