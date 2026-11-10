// Marquis.c

// © Copyright 1985, Consulair Corp, All rights reserved.
// Written by Bill Duvall of Consulair

#include "stdio.h"
#include "quickdraw.h"
#include "resource.h"
#include "font.h"

#define shiftFactor 1
#define boxleft 160
#define boxright 512
#define boxtop 2
#define flashRate 2
#define flashPause 30
#define flashCount 4
#define maxStrs 25

//#define useAlone

struct VBLEntry
  {
  struct VBLEntry *vblink;
  short vblType;
  void (*vblAddr)();
  short vblCount;
  short vblPhase;
  } vblQ = {0, 1, 0, 0, 0};
     
short copyReady, flashDir;
short vblPeriod, flashCycle, shiftMode;
short lastx, maxx, windowWidth, windowHeight;
Point textLoc[4];
Rect box[4];
struct STR
  {
  short startPos;
  char *contents;
  } strs[maxStrs];
short lastStr;
char *lastUsedStr;

int bufferSize;
char *destSlice;

GrafPort gp1, gp2;
BitMap myBitMap, srcBits, dstBits, origBits, bufferBits;
FontInfo fontInfo;
static Rect sourceRect, destRect, bufferRect, flashRect,
  sliceRect, origRect;

void startTimer();
extern char *ConcatString();
extern char equalstr();

#ifdef useAlone
main()
  {
  initMarquis();
  while (1)
   stepMarquis();
  }
  #endif
  
Rect makeRect(y, x, y0, x0)
  short y, x, y0, x0;
  {
  Rect r;
  r.top = y;
  r.bottom = y0;
  r.left = x;
  r.right = x0;
  return(r);
  }
  
initMarquis()
  {
  char *str1, *str2;
  unsigned short str1Pos, str2Pos;
  short i;
  
  OpenPort(&gp1);
  SetPort(&gp1);
  TextFont(0);
  TextSize(12);
  DrawChar(' ');
  
  QD->randSeed = TickCount();
  
  strs[0].contents = "\pConsulair Corp (415) 851-3272";
  strs[1].contents = "\pWritten in Mac C by Jay Friedland of Consulair";
  strs[2].contents = "\p****Buy HFS Compatible Consulair Mac C 5.0****";
  strs[3].contents = "\pWelcome to MacWorld";
  strs[4].contents = "\pConsulair Professional Development Tools";
  strs[5].contents = "\pGraphics by Anne Tregay";
  strs[6].contents = "\pMenu Bar by Bill Duvall of Consulair";
  strs[7].contents = "\pHFS Compatible for C and Assembly Programming";
  strs[8].contents = "\pThe First HFS Compatible Development System!";
  strs[9].contents = "\pAsk about the Consulair Utilities";
  strs[10].contents = "\pThe Consulair Professional Development Workstation";
  strs[11].contents = "\pConsulair Corp (415) 851-3272";
  strs[12].contents = "\pThe First HFS Compatible Development System!";
  
  lastStr = 13;
  windowHeight =  Line_Height();
  lastx = windowWidth = boxright-boxleft;
  for (i = 0; i < lastStr; i++)
    strs[i].startPos = MAX(0, windowWidth-
      TextWidth(strs[i].contents, 1, *(unsigned char *)strs[i].contents))/2;

  OpenPort(&gp2);
  
  makeBitMap(&myBitMap, windowHeight*2, windowWidth*2);
  
  SetPort(&gp2);
  SetPortBits(&myBitMap);
  RectRgn(gp2.visRgn, &myBitMap.bounds);
  PortSize(myBitMap.bounds.right+1, myBitMap.bounds.bottom+1);
  TextFont(0);
  TextSize(12);
  

  GetFontInfo(&fontInfo);
  textLoc[0].h = 0; textLoc[0].v = fontInfo.ascent;
  textLoc[1].h = windowWidth; textLoc[1].v = fontInfo.ascent;
  textLoc[2].h = 0; textLoc[2].v = windowHeight + fontInfo.ascent;
  textLoc[3].h = windowWidth; textLoc[3].v = windowHeight + fontInfo.ascent;
  
  box[0] = makeRect(0, 0, windowHeight, windowWidth);
  box[1] = makeRect(0, windowWidth, windowHeight, windowWidth*2);
  box[2] = makeRect(windowHeight, 0, windowHeight*2, windowWidth);
  box[3] = makeRect(windowHeight, windowWidth, windowHeight*2, windowWidth*2);
  
  showStr(0);
  showStr(1);
  showStr(3);
  showStr(2);
  
  destRect = makeRect(boxtop, boxleft, Line_Height()+boxtop, boxright);
  destSlice = gp1.portBits.baseAddr + destRect.top*gp1.portBits.rowBytes;
  
  sourceRect = makeRect(0, 0, Line_Height(), windowWidth);
  origRect = sourceRect;
    
  sliceRect = makeRect(0, gp1.portBits.bounds.left,
    destRect.bottom - destRect.top, gp1.portBits.bounds.right);  
  
  bufferSize = makeBitMap(&bufferBits, sliceRect.bottom, sliceRect.right);
  
  bufferRect = makeRect(0, destRect.left,
    destRect.bottom - destRect.top, destRect.right);

  makeBitMap(&origBits, sourceRect.bottom, sourceRect.right);
  
  SetPort(&gp1);
  srcBits = myBitMap;
  dstBits = gp1.portBits;
  
  movebytes(bufferSize, bufferBits.baseAddr, destSlice);
  CopyBits(&dstBits, &origBits, &destRect, &origRect, srcCopy, 0);
  CopyBits(&srcBits, &dstBits, &sourceRect, &destRect, srcOr, 0);
  startTimer(2);
  }
  
showStr(boxNo)
  short boxNo;
  {
  unsigned short index;
  GrafPtr savePort;
  GetPort(&savePort);
  SetPort(&gp2);
  while (1)
    {
    index =((unsigned short) Random()) % lastStr;
    if (!equalstr(strs[index].contents, lastUsedStr)) break;
    }
  lastUsedStr = strs[index].contents;
  EraseRect(&box[boxNo]);
  MoveTo(strs[index].startPos+textLoc[boxNo].h, textLoc[boxNo].v);
  DrawString(strs[index].contents);
  SetPort(savePort);
  }
 
stepMarquis()
  {
  if (copyReady)
    {
    
    #ifdef useAlone
      if (!eof(0)) pauseChar();
      #endif
      
    return;
    }
  if (flashCycle <= 0)
    {
    switch(shiftMode)
      {
      case 0: // shift right
	if ((sourceRect.left += shiftFactor) > lastx)
	  {
	  sourceRect.left = lastx;
	  flashCycle = flashCount*(destRect.bottom-1);
	  vblQ.vblCount = flashRate;
	  shiftMode = 1;
	  showStr(3);
	  vblPeriod = 1;
	  flashRect = destRect;
	  flashRect.top = flashRect.bottom-1;
	  flashDir = 0;
	  }
	break;
      case 1: // shift down
	if ((sourceRect.top += 1) > windowHeight)
	  {
	  sourceRect.top = windowHeight;
	  shiftMode = 2;
	  showStr(2);
	  vblPeriod = 1;
	  vblQ.vblCount = flashPause;
	  }
	break;
      case 2: // shift left
	if ((sourceRect.left -= shiftFactor) < 0)
	  {
	  flashCycle = flashCount*(destRect.bottom-1);
	  sourceRect.left = 0;
	  vblQ.vblCount = flashRate;
	  shiftMode = 3;
	  showStr(0);
	  vblPeriod = 1;
	  flashRect = destRect;
	  flashRect.top = flashRect.bottom-1;
	  flashDir = 0;
	  }
	break;
      case 3: // shift up
	if ((sourceRect.top -= 1) < 0)
	  {
	  sourceRect.top = 0;
	  shiftMode = 0;
	  showStr(1);
	  vblPeriod = 1;
	  vblQ.vblCount = flashPause;
	  }
	break;
      }
      
    sourceRect.right = sourceRect.left + windowWidth;
    sourceRect.bottom = sourceRect.top + windowHeight;
    CopyBits(&origBits, &bufferBits, &origRect, &bufferRect, srcCopy, 0);
    CopyBits(&srcBits, &bufferBits, &sourceRect, &bufferRect, srcOr, 0);
    copyReady = 1;
    }
  }

 int makeBitMap(bmap, nrows, nbits)
   BitMap *bmap;
   {
   int size;
   bmap->rowBytes = ((nbits+7)/8+1)&-2;
   bmap->bounds.left = 0;
   bmap->bounds.right = nbits;
   bmap->bounds.top = 0;
   bmap->bounds.bottom = nrows;
   bmap->baseAddr = malloc(size = bmap->rowBytes * (nrows+1));
   clearbytes(bmap->baseAddr, size);
   return(size);
   }

   
 void myTimerInterrupt()
    {
    #asm
      savedA5		EQU	$904	; current value of A5 [pointer]
      vblPCOffset	EQU	$2E	; for locating interrupt PC
      MOVE.L	vblPCOffset(A7),D0
      AND.L	#$FFFFFF,D0
      MOVEM.L	D3-D7/A2-A5,-(SP)
      MOVE.L	savedA5,A5		; Use A0 for global pointer
      JSR	MYTIMER
      MOVEM.L	(SP)+,D3-D7/A2-A5
    #endasm
    }
  
 void myTimer()
   {
   register char *sourcePtr, *destPtr;
   int nbytes, rowBytes;
   short i;
   GrafPtr savePort;
   if (copyReady)
     {
     if (flashCycle)
       {
       if (flashCycle)
         {
	 GetPort(&savePort);
	 SetPort(&gp1);
	 InvertRect(&flashRect);
	 SetPort(savePort);
	 if (flashDir) // going down
	   {
	   if (++(flashRect.top) >= destRect.bottom)
	     {
	     flashDir = 0;
	     flashRect.top -=1;
	     vblQ.vblCount = flashPause;
	     }
	   else
	     vblQ.vblCount = flashRate;
	   }
	 else
	   {
	   if (--(flashRect.top) < 1)
	     {
	     flashDir = 1;
	     flashRect.top = 1;
	     vblQ.vblCount = flashPause;
	     }
	   else
	     vblQ.vblCount = flashRate;
	   }
	 flashRect.bottom = flashRect.top+1;
	 }
	 
      if (--flashCycle == 0)
	 {
	 vblQ.vblCount = flashPause;
	 vblPeriod = 2;
	 copyReady = 0;
	 }
       }
     else
       {
       rowBytes = gp1.portBits.rowBytes;
       if ((nbytes = rowBytes-boxleft/8) < 0) nbytes = 0;
       if (nbytes > 512/8) nbytes = 44;
       sourcePtr = &bufferBits.baseAddr[boxleft/8];
       destPtr = &destSlice[boxleft/8];
       for (i = 0; i < bufferBits.bounds.bottom; i++)
	   {
	   /*
	     BlockMove(sourcePtr, destPtr, nbytes);
	     sourcePtr += rowBytes;
	     destPtr += rowBytes;
	     */
	     #asm
	     ; Make it fast -- nbytes is 44 (11 long words)
	     movem.l (a4)+,d0-d7
	       movem.l d0-d7,(a3)
	     Add #32,a3
	     movem.l (a4)+,d0-d2
	       movem.l d0-d2,(a3)
	     Add #12,a3
	     #endasm
	   destPtr += boxleft/8;
	   sourcePtr += boxleft/8;
	   }
       // movebytes(bufferSize, destSlice, bufferBits.baseAddr);
       vblQ.vblCount = vblPeriod;
       copyReady = 0;
       }
     }
   else vblQ.vblCount = vblPeriod;
   }
   
 void startTimer(period)
   short period;
   {
   vblQ.vblAddr = myTimerInterrupt;
   vblPeriod = period;
   vblQ.vblCount = period;
   VInstall(&vblQ);
   };
   
 void stopTimer()
   {
   VRemove(&vblQ);
   };
   
#ifdef useAlone   
  pauseChar()
    {
    int c;
    static pauseFlag = 1;
    if (pauseFlag)
      {
      if ((c = getchar()) == '.') { stopTimer(); exit(0);}
      if (c == '\n') pauseFlag = 0;
      }
    }
  #endif
  