/* 
   PrintSample.c  
   © Copyright 1984,1985,1986 Consulair Corp
   All Rights Reserved 
*/

// Updated for Mac C 5.0 - Fri  Aug 8, 1986 19:29:42    JSF
// 				Jan 14,1985 New File    WSD

// This file shows a good example of how to use the Print Manager to
// do printing on the Mac.  Note that we change the frontmost window
// name to the file name before printing.  This causes the filename to 
// show up in the LaserWriter status dialog.

// The program is fairly straight forward.  The "main" function finds
// and opens files and sets up the date.  PrintFile is the function
// which contains the actual printing code.  PrintPage and PrintLine
// generate the image to be printed.  PrintFormat is used to initialize
// the Printing Record for the printing software.  The glue routines for 
// calling routines in PrintCalls.rel are in "Print.h".

// Declarations 

  #Options -N S=600 Z
  
  #include "packedmac.h"
  #include "stdio.h"
  #include "print.h"
  
/*  #include "window.h"
  #include "font.h"
  #include "packages.h"
  #include "pbdefs.h"
  #include "hfsdefs.h" */
  
/* Declared Here */
  
    char dateString[40];
    char header[21];
    char linebuffer[255];
    char *Months[] = 
     {"Jan","Feb","Mar","Apr","May","Jun","Jul","Aug","Sep","Oct","Nov","Dec"};
      
    char *Days[] = 
     {"Sun","Mon","Tue","Wed","Thu","Fri","Sat"};
    
    short linesPerPage = 60;		// Default to 60 lines/page
    short tabwidth = 8*3;		// Default to 8 spaces/tab
    short fontSize = 9;			// Default to 9 point
    short fontNumber = 4;		// Default to Monoco

    long printPage();
    short myline_Height();
    
    THPrint hPrint = 0;
    
    #define DisplayDevice 0
    #define TTY 0
    #define FormFeedSignal 1
    #define CR '\r'
    #define leftMargin(port) (port->portRect.left + 32)
    #define topMargin(port) (port->portRect.top + 12)
    #define fontResType 0x45464E54 /* 'EFNT' */
    #define fontResID 1003
    #define tabResType 0x45544142 /* 'ETAB' */
    #define tabResID 1004
    
    struct FONTRSRC
      {
      short size;
      unsigned char count;
      char contents[1]; /* really openended */
      };
    
    struct TABRSRC
      {
      short width;
      short count;
      };
  
/* Declared Elsewhere */
    
    extern char eof();
    extern long bytelength();
    extern short MacCVRefNum;
    extern WindowPtr console, createtty();

/* Code */

  main()
    {
    long secs;
    char filename[255];
    struct DateTimeRec
    { 
      short	year;
      short	month;
      short	day;
      short	hour;
      short	minute;
      short	second;
      short	dayOfWeek;
      } date;
      
    FILE *file;
    SFTypeList typeList;
    SFReply reply;
    Point loc;
    WDPBRec pblock;

    #InitCursor();
   
    console = createtty( 20, 272, 460, 64, "\pPrintSample", 0);
    printf("PrintSample - \xA9 Copyright 1986, Consulair Corp");
    
    PrintFormat();
    #ReadDateTime(&secs);
    #Secs2Date(secs, &date);
    sprintf(dateString, "%s %d-%s-%d %d:%02d:%02d",Days[date.dayOfWeek-1],
      date.day, Months[date.month-1], date.year, date.hour, date.minute,
      date.second);
    header[20] = 0;
    loc.v = 42;
    loc.h = 75;
        
    typeList.ftype[0] = 'TEXT';
    
    while (1)
      {
      SFGetFile(&loc, 0, 0, 1, &typeList, 0, &reply);
      if (!reply.good) break;
      MacCVRefNum = reply.vRefNum;	/* set Mac C to know VRefNum */
      pblock.ioNamePtr = 0;		/* set Mac OS Default Volume */	
      pblock.ioVRefNum = MacCVRefNum;
      PBSetVol(&pblock, 0);
      strcpy(filename, PtoCstr(&reply.Namelength));
      if ((long)(file = fopen(filename, "R")) < 0) continue;
      strncpy(header, filename, 20);
      readEditResInfo(CtoPstr(filename)); /* get the font/tab info from Edit */
      
/* set front window name so LaserWriter status will show correct filename */      
      
      #SetWTitle(console,filename);	
      #SelectWindow(console);		
      PrintFile(file, 1);
      #SetWTitle(console,"\pPrintSample");
      fclose(file);
      }
    exit(0);
    }
         
  PrintFormat()
    {
    /* Initialize the printing software */
    
      PrOpen();
      if (!hPrint) 
	{
	hPrint = (THPrint )#NewHandle(iPrintSize);
	PrintDefault(hPrint);
	}
	
      PrStlDialog(hPrint);
      PrClose();
      }
  
  PrintFile(File, jobFlag)
    FILE *File;
    char jobFlag;
    {
    char jobOK;
    short  pageNo;
    long pos;
    
    TPPrPort PrPort;
    TPrStatus Status;
    WindowPtr window;
    
    /* Initialize the printing software */
    
      PrOpen();
      if (!hPrint) 
	{
	hPrint = (THPrint )#NewHandle(iPrintSize);
	PrintDefault(hPrint);
	}
      
      jobOK = 1;
      if (jobFlag) 
	{
	(*hPrint)->PrJob.bJDocLoop = 0;
	jobOK = PrJobDialog(hPrint);
	}
	
      if (jobOK) 
	{
	while (1) 
	  {
	  window = (WindowPtr )(PrPort = PrOpenDoc(hPrint, 0, 0));
	  #TextFont(fontNumber);
	  #TextSize(fontSize);
	  #SetPort(window);	  
	  #GrafDevice((*hPrint)->PrInfo.iDev);
	  
	  /* print it */
	    
	    pos = 0;
	    pageNo = 0;
	    while (1) 
	      {
	      PrOpenPage(PrPort, 0);
	      pos = printPage(File, pos, ++pageNo);
	      PrClosePage(PrPort);
	      if (!eof(TTY))
	        if (getchar() == ('.' & 0x1F)) break;
	      if (pos == -1) break;
	      }
	      
	  PrCloseDoc(PrPort);
	  
	  if ((*hPrint)->PrJob.bJDocLoop != 0 /* spooled */)
	      {
	      PrPicFile(hPrint, 0, 0, 0, &Status);
	      break;
	      }
	    else
	      if (--((*hPrint)->PrJob.iCopies) <= 0)  break;
	  }
	PrClose();
	#GrafDevice(DisplayDevice);
	}
    }
    
  void newline()
    {
    putchar(CR);
    }
  
  char myapchr(c, str)
    char c;
    char **str;
    {
    **str = c;
    *(++*str) = 0;
    }
  
  void dpyStr(str)
    char *str;
    {
    #DrawText(str, 0, strlen(str));
    }
    
  void dpySpaces(count)
    short count;
    {
    GrafPort *gPort;
    if (count > 0)
      {
      #GetPort(&gPort);
      #MoveTo(gPort->pnLoc.h+count*#CharWidth(' '), gPort->pnLoc.v);
      }
    }
    
  void dpyTab()
    {
    GrafPort *gPort;
    short targetX;
    #GetPort(&gPort);
    targetX = leftMargin(gPort) + 
      ((gPort->pnLoc.h-leftMargin(gPort))/tabwidth+1)*tabwidth;
    #MoveTo(targetX, gPort->pnLoc.v);
    }
    
  void newLines(count)
    short count;
    {
    GrafPort *gPort;
    if (count > 0)
      {
      #GetPort(&gPort);
      #MoveTo(leftMargin(gPort), gPort->pnLoc.v+count*myline_Height());
      }
    }
    
  char printLine(File, str, pos, lineNo)
    FILE *File;
    char **str;
    long *pos;
    short lineNo;
    {
    int c;
    **str = 0;
    while (1)
      {
      *pos +=1;
      switch (c = getc(File))
        {
	case EOF: 
	  {
	  *pos = -1;
	  return(1);
	  }
	case '\n': return(0);
	case '\014': Signal(FormFeedSignal); // formfeed.  Eject Page
	case '\012': break; // line feed
	case '\t': 
	  dpyStr(linebuffer);
	  *str = linebuffer;
	  linebuffer[0] = 0;
	  dpyTab();
	default: myapchr(c, str);
	}
      }
    return 0;
    }
  
  long printPage(File, pos, pageNo)
    FILE *File;
    long pos;
    short pageNo;
    {
    char *str, tempStr[255];
    short i, lineNo;
    GrafPort *gPort;
    Rect Frame;
    
    if (CatchSignal())
      {
      dpyStr(linebuffer);
      #MoveTo(leftMargin(gPort), Frame.bottom+myline_Height());
      sprintf(linebuffer, "Page #%d", pageNo);
      #TextFace(boldStyle);
      #TextFont(4);
      #TextSize(9);
      dpySpaces(30);
      dpyStr(linebuffer);
      #TextFace(0);
      #TextFont(4);		// Monoco
      #TextSize(6);
      newLines(2);
      dpyStr("PrintSample Program              \xA9 Copyright 1986 by Consulair Corp.");
      #TextFont(fontNumber);
      #TextSize(fontSize);
      return(pos);
      }
    #GetPort(&gPort);
    #BlockMove(&gPort->portRect, &Frame, sizeof(Rect));
    
    linesPerPage = ((Frame.bottom - Frame.top - 7)/myline_Height())-6;

    Frame.top = topMargin(gPort) + myline_Height();
    Frame.bottom = Frame.top+(linesPerPage+2)*myline_Height();
    Frame.left = leftMargin(gPort)-8;
    Frame.right = Frame.right - 10;
    #FrameRoundRect(&Frame, 10, 10);
    
    #MoveTo(leftMargin(gPort), topMargin(gPort));
    lineNo = 0;
    #TextFace(boldStyle);
    #TextFont(4);
    #TextSize(9);
    dpyStr(header);
    dpySpaces(30);
    dpyStr(dateString);
    #TextFace(0);
    #TextFont(fontNumber);
    #TextSize(fontSize);
    #MoveTo(leftMargin(gPort), topMargin(gPort)+3*myline_Height());
    
    while (1)
      {
      str = linebuffer;
      if (printLine(File, &str, &pos, ++lineNo))
        localSignal(FormFeedSignal);
      dpyStr(linebuffer);
      newLines(1);
      if (lineNo >= linesPerPage) break;
      }
    linebuffer[0] = 0;
    localSignal(FormFeedSignal);
    }
 
 
 short myline_Height()
    {
    FontInfo info;
    #GetFontInfo(&info);
    return info.ascent+info.descent+info.leading;
    }
    
    
  readEditResInfo(filename)
    char *filename;
    {
    short file, width;
    char *fontName;
    struct TABRSRC **tabRsrc;
    struct FONTRSRC **fontRsrc;
    GrafPtr savePort;
  
      #GetPort(&savePort);
      #SetPort(console);

      file = #OpenResFile(filename);
      printf("\n\n\nThe filename is %p with ID = %d\n",filename,file);
      
      fontRsrc = (struct FONTRSRC **)#GetResource(fontResType, fontResID);
      if ( fontRsrc != 0 )
      	{
	fontSize = (*fontRsrc)->size;
	fontName = (char *)&(*fontRsrc)->count;
	#GetFNum(fontName,&fontNumber);
	}
 	else 
	{
	fontSize = 9;
	fontNumber = 4;
	fontName = "\pMonoco";
	#SysBeep(10);
        }
      
      tabRsrc = (struct TABRSRC **)#GetResource(tabResType, tabResID);
      if ( tabRsrc != 0 )
	{
	tabwidth = (*tabRsrc)->count*(*tabRsrc)->width;
	}
	else 
	{
	(*tabRsrc)->width = 6;
	tabwidth = 8*6;
	#SysBeep(30);
	}
	
      printf("\nThe fontSize is %d, the fontNumber is %d, the fontName is %p",
			fontSize,fontNumber,fontName);
      printf("\nthe tabwidth is %d, and the charWidth is %d",
			tabwidth,(*tabRsrc)->width);
      #SetPort(savePort);
      #CloseResFile(file);
    }