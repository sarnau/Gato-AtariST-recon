/* ModDates.c 

 © Copyright 1984, 1985, 1986 Consulair Corp
   All Rights Reserved 

 Aug 10, 1986   Updated for Mac C 5.0
 Aug 16, 1985	Updated to Mac C 4.0
 Feb 15, 1985	New File 

 This program optionally accepts a date and an extension, and
 writes the name of all of the files on the default volume which 
 have that extension (or any file if no extension is specified), 
 and were modified after the specified date (or the beginning of time
 if no date is specified).  The modification date of each file is
 printed after its name. 
 
 */

/* Declarations */
  
  #Options -N Z
  
  #include "stdio.h"
  #include "macdefs.h"
  #include "pbdefs.h"
  #include "HFSdefs.h"
  #include "packages.h"
  

/* Declared Here */
  
    char dateString[40];
    
    char *Months[] = 
       {"Jan","Feb","Mar","Apr","May","Jun",
        "Jul","Aug","Sep","Oct","Nov","Dec"};
      
    char *Days[] = 
      {"Sun","Mon","Tue","Wed","Thu","Fri","Sat"};
    
    short isHFS;
    
    #define false 0
    #define true 1

    /* Declared Elsewhere */
    
    extern char eof();
    extern char *PtoCstr();
    extern short MacCVRefNum;
    extern long bytelength();
    
/* Code */

  char checkExt(name, ext)
    char *name, *ext;
    {
    short i, j;
    if (ext == 0) return 1;
    i = strlen(name);
    j = strlen(ext);
    if (j < i)
      {
      while (j > 0) if (uc(name[--i]) != uc(ext[--j])) return 0;
      if (name[--i] == '.') return 1;
      }
    return 0;
    }
    
    
 short NextFileInfo(info, FileNo, FileCount, ext)
    fileParam *info;
    short FileNo, *FileCount;
    char *ext;
    {
    short io;
    
    // return < 0 when done
    
/*  Debugging Aids

      printf("\rEntering NextFileInfo: FileNo = %d, FileCount = %d,",
    		FileNo, *FileCount); 
      printf("\r                       Extension = '%s', isHFS = %d", 
    		ext, isHFS);
*/   
    while (1)
      {
      if (*FileCount <= 0) return 0;
      info->ioFDirIndex = FileNo++;	// Cycle through files until match
      info->ioCompletion = 0;
      
      if ((io = PBGetFInfo(info,false)) == 0)
        {
	*FileCount -=1;
	if (CheckExt(PtoCstr(info->ioNamePtr), ext))
	       {
	       CtoPstr(info->ioNamePtr);
	       return(FileNo);
	       }
         }
      else 
         {
	 if (io == -43)  // File not found, must be a directory! 
	 	{
		printf("\r  SubDirectory was found and skipped");
	 	*FileCount -=1;
		}
	 else  		// A real problem - get out of here! 
	 	{
		printf("\r  OSErr = %d",io);
		return 0;
		}
	 }
      }
    }
  
  main()
    {
    // Print a list of Files and Modification Dates
    char FileName[255], VolName[255], *name;
    char extension[255], *ext, c;
    short FileCount, FileNum, i;
    unsigned long secs;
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
    fileParam info;
    HvolumeParam vinfo;
    CInfoPBRec cp;
    SFTypeList typeList;
    SFReply reply;
    Point loc;
    
    #InitCursor();
    loc.v = 80;
    loc.h = 100;

//  Make call to Standard File for the Output file

    secs = 0;
    typeList.ftype[0] = 'TEXT';
    SFPutFile(&loc, "\pOutput File", "\pFile Mod Dates", 0, &reply);
    while (1)
      {
      if (reply.good)
	{
	MacCVRefNum = reply.vRefNum;
	if (file = fopen(name = PtoCstr(&reply.Namelength), "W"))
	  {
	  setFileType(name, 'TEXT');
	  setFileSignature(name, 'EDIT');
	  MacCVRefNum = 0; // back to default volume
	  break;
	  }
	}
      printf("\rCould Not Open Output File");
      getchar();
      exit(0);
      }
      
    ClearBytes(&info, sizeof info);
    ClearBytes(&vinfo, sizeof vinfo);
 
    vinfo.ioNamePtr = (StringPtr)VolName;
    PBGetVol(&vinfo, 0);
    MacCVRefNum = vinfo.ioVRefNum;
	
    info.ioNamePtr = (StringPtr)FileName;
    vinfo.ioVRefNum = MacCVRefNum;
    vinfo.ioVSigWord = 0;
    PBHGetVInfo(&vinfo, false);
    
    isHFS = HFS_Volume(vinfo);		    // are we on an HFS volume?
    if (isHFS) 				    // look at the stuff we have to 
      {				    	    // go through just to get the
      cp.ioVRefNum = MacCVRefNum;	    // directory name!!!  See 
      cp.ioNamePtr = (StringPtr)VolName;    // page 67 of the File Manager
      cp.CInfoUnion.dirInfo.ioDrDirID = 0;  // chapter for more info.
      cp.ioFDirIndex = -1;
      PBGetCatInfo(&cp,false);
      }
    
    PtoCstr(VolName);
    printf("\rDirectory %s\rSince Date (MM/DD/YY HH:MM:SS): ", VolName);
    ClearBytes(&date, sizeof date);
    scanf("%hd/%hd/%hd %hd:%hd:%hd", &date.month, &date.day, &date.year
      , &date.hour, &date.minute, &date.second);
    date.year += 1900;
    secs = #Date2Secs(&date);
    #Secs2Date(secs, &date);
    printf("\rFiles Since %s %d-%s-%d %d:%02d:%02d",Days[date.dayOfWeek-1],
      date.day, Months[date.month-1], date.year, date.hour, date.minute,
      date.second);
    while (1)
      {
      FileNum = 1;
      FileCount = vinfo.ioVNmFls;
      printf("\rFile Extension = ");
      extension[0] = 0;
      scanf("%s", extension);
      ext = (extension[0] == 0)? 0:extension;
      fprintf(file, "\r\rFile Modification Dates for Volume %s, Extension .%s\r",
        vinfo.ioNamePtr, ext == 0? "Any Extension":ext);
      if (secs != 0)
        {
	#Secs2Date(secs, &date);
	fprintf(file, "\rSince %s %d-%s-%d %d:%02d:%02d",Days[date.dayOfWeek-1],
	  date.day, Months[date.month-1], date.year, date.hour, date.minute,
	  date.second);
	}
      while (1)
	{
	if (FileCount <= 0) break;
	if ((FileNum = NextFileInfo(&info, FileNum, &FileCount, ext)) <= 0)
	  break;
	if (secs < (unsigned long)info.ioFlMdDat)
	  {
	  PtoCstr(FileName);
	  printf("\r%s", FileName);
	  #Secs2Date(info.ioFlMdDat, &date);
	  fprintf(file, "\r%s", FileName);
	  i = 50-strlen(FileName);
	  while (i-- > 0) fprintf(file, " ");
	  fprintf(file, "%s %d-%s-%d %d:%02d:%02d",Days[date.dayOfWeek-1],
	    date.day, Months[date.month-1], date.year, date.hour, date.minute,
	    date.second);
	  CtoPstr(FileName);
	  }
	}
      printf("\rType M for More, Anything else for Quit");
      c = getchar();;
      if ((c != 'm') && (c != 'M')) break;
      }
    fclose(file);
    exit(0);
    }
