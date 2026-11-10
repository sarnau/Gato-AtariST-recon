//	Citgo.c   
//	An experiment in live art
//	Written in Consulair Mac C version 5.0
//	© Copyright 1985 by Jay Friedland and Anne Tregay
//	Please contact us at (415) 851-3272 for more information.
//
//	Last Modified  8/11/86		Jay Friedland and Anne Tregay
//	Billboard menu bar added 10/8/85 by Bill Duvall

#include <stdio.h>
#include "font.h"
#include "events.h"
#include "Menu.h"
#include "Control.h"
#include "PBdefs.h"

 #define 	False		0
 #define 	True 		0xFF
 #define	NewYork		2
    
 #define	TFwindsx	0
 #define	TFwindsy	20
 #define	TFwindw		512
 #define	TFwindh		322
 #define	TFlocx		11
 #define	TFlocy		14
 #define	TFxoffset	0
 #define 	Desk_ID 	200		
 #define 	TFMenu_ID 	202
 #define 	MyMenu_ID 	204
 #define	TimeLoop	35
 
 #define starWidth 8
 #define starHeight 8
 #define starX 300
 #define starDX 4
 #define starY 20
 #define starDY 2
 #define starOnInterval 2
 #define starOffInterval 1
 #define starFrequency 8192
 
 char starState, starFlag, debugStar;
 GrafPort starPort;
 BitMap starBits;
 Rect starRect, starDest;
 struct VBLEntry
   {
   struct VBLEntry *vblink;
   short vblType;
   void (*vblAddr)();
   short vblCount;
   short vblPhase;
   } starVbl = {0, 1, 0, 0, 0};

 int	starth,startv,starcolor;

 Pattern ourwhite = { 0, 0, 0, 0, 0, 0, 0, 0 } ;
 Pattern ourblack = { 255, 255, 255, 255, 255, 255, 255, 255 } ;
  
 struct Tri {
 	Point a,b,c; 
	};
 
 struct Tri CitgoInsides[10] = { 
 	{{50, 3}, {11,69}, {89,69}},
 	{{50, 8}, {15,67}, {85,67}},
 	{{50,13}, {19,65}, {81,65}},
 	{{50,18}, {23,63}, {77,63}},
 	{{50,23}, {28,61}, {72,61}},
 	{{50,28}, {32,59}, {68,59}},
 	{{50,33}, {36,57}, {64,57}},
 	{{50,38}, {40,55}, {60,55}},
 	{{50,43}, {45,53}, {55,53}},
 	{{50,48}, {49,51}, {51,51}}
	};

 struct Bar {
	int count;
	Point pts[18];
	};
	
 struct Bar CitgoBars[35] = {
 	{ 2, { 4,-1,  96,-1} },		/*  0th  */
 	{ 4, { 2, 2,  46, 2,  54, 2,  98, 2} },		
 	{ 4, { 0, 5,  46, 5,  54, 5, 100, 5} },	
 	{ 4, { 0, 8,  45, 8,  56, 8, 100, 8} },	
 	{ 4, { 0,11,  42,11,  58,11, 100,11} },	
 	{ 4, { 0,14,  40,14,  60,14, 100,14} },	
 	{ 4, { 0,17,  39,17,  61,17, 100,17} },	
 	{ 4, { 0,20,  37,20,  63,20, 100,20} },	
 	{ 4, { 0,23,  35,23,  65,23, 100,23} },	
 	{ 4, { 0,26,  33,26,  67,26, 100,26} },	
 	{ 4, { 0,29,  31,29,  69,29, 100,29} }, 	
 	{ 4, { 0,32,  29,32,  70,32, 100,32} },	/*  11th  */
 	{ 4, { 0,35,  27,35,  72,35, 100,35} },	
 	{ 4, { 0,38,  26,38,  74,38, 100,38} },	
 	{ 4, { 0,41,  24,41,  76,41, 100,41} },	
 	{ 4, { 0,44,  22,44,  78,44, 100,44} },	
 	{ 4, { 0,47,  21,47,  79,47, 100,47} },	
 	{ 4, { 0,50,  19,50,  81,50, 100,50} },	
 	{ 4, { 0,53,  17,53,  83,53, 100,53} },	
 	{ 4, { 0,56,  16,56,  84,56, 100,56} },	
 	{ 4, { 0,59,  14,59,  86,59, 100,59} },	
 	{ 4, { 0,62,  12,62,  88,62, 100,62} },		/*  21th  */	
 	{ 4, { 0,65,  10,65,  90,65, 100,65} },	
 	{ 4, { 0,68,   8,68,  92,68, 100,68} },	
 	{ 2, { 0,71,  100,71} },	
 	{12, { 0,74,  12,74,  23,74,  25,74, 34,74, 34,74, 53,74, 58,74, 
	      69,74,  79,74,  89,74, 100,74}},	
 	{12, { 0,77,   8,77,  25,77,  25,77, 34,77, 34,77, 53,77, 54,77
	      71,77,  75,77,  93,77, 100,77} },	
{18, { 0,80, 6,80, 16,80, 19,80, 25,80,  25,80, 34,80, 34,80, 53,80, 53,80
	      62,80,  65,80, 71,80,  74,80, 83,80, 85,80, 94,80, 100,80} },	
 	{16, { 0,83,   6,83, 14,83,  25,83, 34,83, 39,83, 48,83, 53,83
	      60,83,  62,83, 73,83,  73,83, 81,83, 87,83, 94,83, 100,83} },	
 	{16, { 0,86,   6,86, 14,86,  25,86, 34,86, 39,86, 48,86, 53,86
	      60,86,  62,86, 73,86,  73,86, 81,86, 87,86, 94,86, 100,86} },	
 	{18, { 0,89,   6,89, 15,89,  19,89, 25,89,  25,89, 34,89, 39,89, 48,89, 53,89
	      61,89,  65,89, 73,89,  73,89, 82,89, 86,89, 94,89, 100,89} },	
 	{12, { 0,92,   8,92, 25,92,  25,92, 34,92, 39,92, 48,92, 54,92
	      73,92,  75,92, 94,92, 100,92} },	
 	{12, { 0,95,  11,95, 24,95,  25,95, 34,95, 39,95, 48,95, 57,95, 
	      70,95,  78,95, 90,95, 100,95}},	
 	{ 2, {4,98,  96,98} },		/*  34th  */
  };
  
   MenuHandle DeskMenu;
   MenuHandle TFMenu;
 
   Rect controlrect	= { 276,385,296,465 };		/* Exit */
   ControlHandle controlhand;
   
   WindowPtr TFwindow;
   extern WindowPtr console;
   extern WindowPtr CreateTTY();
    
    Rect screenRect 	= {0, 0, 342, 512};
    Rect erasearea	= {0, 0, 342, 512};
    Rect TFrect		= {TFwindsy,TFwindsx,TFwindsy+TFwindh,TFwindsx+TFwindw};
    Rect Flashrect	= {0,0,TFwindh,TFwindw};

    Rect Timersquare	= { 25, 138, 131, 247};
    Rect Innersquare	= { 27, 140, 129, 245};
    
    ControlHandle controlhandles[10];
    int iconx, icony, TFhidevar;
    
    PicHandle TFpicture;		/* handle for picture save */
    
    abs(value)
       int value;
      {
       return((value < 0) ? -value : value);
     }
     
    rand() { return(abs(Random())); }
    

//  Main program

main()
{
 int i, j, k, flag;
 short resFile;
 char *reshandle;

	Mac_Init();
	ObscureCursor();
	if(CatchSignal()) { exit(); }
	
	SetTTY(TFwindow);
	FillRect(&Flashrect,&ourblack);
	
//	resFile = OpenResFile("\pKenmore.Pict");

	reshandle = GetResource('PICT',1983);
    	if (reshandle != 0) DrawPicture(reshandle,&TFrect);
    	ReleaseResource(reshandle);

	PenPat(&ourwhite);
	PenSize(1,1);
	MoveTo(0,0);
	FrameRoundRect(&Timersquare,20,20);
     	FrameRoundRect(&Innersquare,20,20);
	startv = 142;
	starth = 30;
	flag = 0;
	while (1) {
		stepMarquis();
		if (!starFlag)
		  if ((debugStar) || (rand()/starFrequency == 0))
		    {
		    SetRect(&starDest, starX, starY,
		      starX+starWidth, starY+starHeight);
		    CopyBits(&starBits, &TFwindow->portBits, &starRect, &starDest, srcXor, 0);
		    starFlag = 1;
		    starState = 1;
		    debugStar = 0;
		    }
		for (i=0; i<10; i++) 
			{
			stepMarquis();
			drawtriangle(CitgoInsides[i],1);
			}
		;
		if ((flag % 3) == 0) {
			for (i=0; i<35; i++)
				{
				stepMarquis();
				drawbar(CitgoBars[i],flag % 2);
				}
			}
		for (i=9; i>=0; i--)
		  {
		  stepMarquis();
		  drawtriangle(CitgoInsides[i],0);
		  }
		if (flag++ % 2 == 0)  PenPat(&ourblack);
		else PenPat(&ourwhite);
		FrameRoundRect(&Timersquare,20,20);
	 }
//      CloseResFile(resFile);
}

  
drawtriangle(triangle,color)
  struct Tri triangle;
  int color;
  {
  int i;
  
  if (color == 1) PenPat(&ourwhite);
  else PenPat(&ourblack);
  MoveTo(triangle.a.v+startv, triangle.a.h+starth);
  LineTo(triangle.b.v+startv, triangle.b.h+starth);
  LineTo(triangle.c.v+startv, triangle.c.h+starth);
  LineTo(triangle.a.v+startv, triangle.a.h+starth);
  idle(TimeLoop);
  }

  
drawbar(whichbar,color)
  struct Bar whichbar;
  int color;
  {
  int i;
  
  if (color == 1) PenPat(&ourwhite);
   else PenPat(&ourblack);
  for (i=0; i<whichbar.count; i+=2)
	{
  	MoveTo(whichbar.pts[i].v+startv, whichbar.pts[i].h+starth);
  	LineTo(whichbar.pts[i+1].v+startv, whichbar.pts[i+1].h+starth);
	stepMarquis();
	}
  idle(TimeLoop);
  }

drawstar()
  {
  CopyBits(&starBits, &TFwindow->portBits, &starRect, &starDest, srcXor, 0);
  if (starState = 1-starState) return;
  if ((starDest.left += starDX) >= 512)
     {
     starFlag = 0;
     return;
     };
  starDest.right+=starDX;
  starDest.top+=starDY;
  starDest.bottom+=starDY;
  }
  
 void starTimerInterrupt()
    {
    #asm
      savedA5		EQU	$904	; current value of A5 [pointer]
      MOVEM.L	D3-D7/A2-A5,-(SP)
      MOVE.L	savedA5,A5		; Use A0 for global pointer
      JSR	starTimer
      MOVEM.L	(SP)+,D3-D7/A2-A5
    #endasm
    }
  
 void starTimer()
   {
   GrafPtr savePort;
   if (starFlag)
     {
     GetPort(&savePort);
     SetPort(TFwindow);
     drawstar();
     if (starState) starVbl.vblCount = starOnInterval;
     else starVbl.vblCount = starOffInterval;
     SetPort(savePort);
     }
   else starVbl.vblCount = starOnInterval;
   }
   
 void startStar()
   {
   starVbl.vblAddr = starTimerInterrupt;
   starVbl.vblCount = starOnInterval;
   VInstall(&starVbl);
   };
   
 void stopStar()
   {
   VRemove(&starVbl);
   };

init_Star()
  {
  OpenPort(&starPort);
  makeBitMap(&starBits, 8, 8);
  SetPort(&starPort);
  SetPortBits(&starBits);
  SetRect(&starRect, 0, 0, starWidth, starHeight);
  MoveTo(0,0);
  LineTo(1,1);
  MoveTo(2,1);
  LineTo(3,2);
  MoveTo(4,3);
  LineTo(5,4);
  MoveTo(7,6);
  LineTo(7,8);
  MoveTo(8,7);
  LineTo(6,7);
  startStar();
  }

idle(time)
  int time;
  {
  int i;
  for (i=0; i<time; i++) if (mac_getkey(0) == 'X') Signal("Done");
  }


Mac_Init()
    {
    int i;
    MenuHandle MyMenu;

    InitMenus();
    InitFonts();
    TEInit();
    if (console) DisposeWindow(console);
    
  /*  Desk Accessory menu 	*/
      DeskMenu = NewMenu(Desk_ID,"\p\024");
      AppendMenu(DeskMenu,"\pCitgo;\xA9 Copyright 1986 Consulair Corp;(-;");
      AppendMenu(DeskMenu,"\p   Boston's Kenmore Square at Night;");
      AppendMenu(DeskMenu,"\p    An experiment in aninimated art;");
      AppendMenu(DeskMenu,"\pWritten in Consulair Mac C Version 5.0 ;");
      AppendMenu(DeskMenu,"\p    by Anne Tregay and Jay Friedland;");
      AppendMenu(DeskMenu,"\p            Consulair Corporation");
      AppendMenu(DeskMenu,"\p                415-851-3272;");
/*       AddResMenu(DeskMenu, 'DRVR');	*/	
      InsertMenu(DeskMenu, 0);  	
    
     
    /* "Menu" menu 		*/
      TFMenu = NewMenu(TFMenu_ID,
        "\pKenmore Square.");
      AppendMenu(TFMenu,
	    "\p(-;Quit/.;(ReBoot/R");
      InsertMenu(TFMenu, 0);
     /* MyMenu = NewMenu(MyMenu_ID,
        "\pWritten in Mac C by Jay Friedland and Anne Tregay");
      InsertMenu(MyMenu, 0);
      DisableItem(MyMenu, 0);*/
      
    DrawMenuBar();
    initMarquis();
    init_Star();
    TFwindow = CreateTTY(TFwindsx,TFwindsy,TFwindw,TFwindh,"\p Citgo ",False);
    TextFont(NewYork);
    TextSize(14);
    SetFontLock(True);
    InitCursor();
    FlushEvents(0xFFFF0000);
    SelectWindow(TFwindow);
    ObscureCursor();    
}				


mac_getkey(mouseactions)
 int mouseactions;
{
 char c, *str;
 short windowcode;
 long menuResult;
 int i,controlcode;
 
 EventRecord event;
 WindowPtr mouseWindow,window;
 ControlHandle whichcontrol;   
   
      SystemTask();
      stepMarquis();
      if (GetNextEvent(everyEvent, &event)) 
	{
	switch ( event.what )
	  {
	  case autoKey:
	  case keyDown:
	    {
	    c = event.message;
	    
	    /*
	    if ((event.modifiers & (optionKey+cmdKey+shiftKey)) && c == 3)
	        {
		Signal("Leave Here!");
		return ;
		}
		*/
	  
	    if ((event.modifiers & cmdKey))
	       DoMenu(MenuKey(c));
	    else 
	      {
	      if ((c == 's') || (c == 'S')) debugStar = 1;
	      return(c);
	      }
	    
	    break;
	    }
	  
	  case mouseDown:
	    {
	    
	    windowcode = FindWindow(&event.where, &mouseWindow);
	    
	    if (FrontWindow() != mouseWindow) 
	      if (mouseWindow != 0) 
		{
		SelectWindow(mouseWindow);
		break;
		}
	    
	    if (TFwindow == mouseWindow)
	      
		{
		if (mouseWindow != 0) 
		  {
		  SetPort(mouseWindow);
		  switch ( windowcode )
		    {
		    case inContent:
		      {
		      GlobalToLocal(&event.where);
		      controlcode = FindControl(&event.where, mouseWindow, &whichcontrol);
		      if (controlcode == inButton) {
//		      	if (TestControl(whichcontrol,&event.where))
//		      		if (controlhand == whichcontrol) {
//					c = 'X';
//					HiliteControl(whichcontrol,controlcode);
//				}
			return(c)
		        }
		      break;
		      }
		    case inDrag:
		      {
		      break;
		      }
		    case inGrow:
		      {
		      break;
		      }
		    case inGoAway:
		      {
		      break;
		      }
		    }
		  }
		}
	      else
		{
		switch ( windowcode )
		  {
		  case inMenuBar:
		    {
		    c = DoMenu(MenuSelect(&event.where));
		    return(c);
		    break;
		    }
		  case inSysWindow:
		    {
		    SystemClick(&event, mouseWindow);
		    break;
		    }
		  case inDrag:
		    {
		    break;
		    }
		  case inGoAway:
		    {
		    break;
		    }
		  }
		}
	    
	    break;
	    }
	    
	   case updateEvt:
	    {
	    WindowPtr tempWindow;
	    
	    SetPort(tempWindow = (WindowPtr)event.message);
	    BeginUpdate(tempWindow);
	    EndUpdate(tempWindow);
	    break;
	    }
	  
	  case activateEvt:
	    {
	    WindowPtr tempWindow;
	    
	    SetPort(tempWindow = (WindowPtr)event.message);
	    if ((event.modifiers & activeFlag))
		{
		window = tempWindow;
		}
	    break;
	    }
	    
	  }
	  return(c=0);
	 }
    else return(0);
 } 
      
  DoMenu(menuresult)
    long menuresult;
    { 
    short menuID, itemNumber;
    int c;
    
    c = 0;
    menuID = HiWord(menuresult);
    itemNumber = menuresult;
    
    switch ( menuID )
      {
      case TFMenu_ID:
	{
	switch ( itemNumber )
	  {
	  case 1: { break; }			/* skip! */
	  case 2: { stopTimer(); stopStar(); Signal("Bye"); }		/* item 2 is quit */
	  case 3: { freeze(); }			/* Reboot! */
/*		 "\p(-;Quit/.;ReBoot/R");		*/
 
/*	    Signal("All Done");		*/
	  }
	  break;
	}
      }
    HiliteMenu(0);
    return(c);
    }


freeze()
{
  eject(1);
  eject(2);
  
 #asm
  ResetVector 	EQU 	$40000A
    		JMP 	ResetVector
 #endasm
}
 
eject(drive)
  int drive;
{
short data[12];
clearBytes(data, 12*sizeof(short));
data[11] = drive;
PBFlshVol(data, 0);
PBEject(data, 0);
}
