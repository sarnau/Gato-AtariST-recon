// PictDemo.c
// Copyright 1985 Consulair Corporation.  All rights reserved

/* This program creates a picture without drawing it on the screen, writes
it out to the file 'PicResFile' as a resource of type 'PICT', and then
reads it in and displays it using DrawPicture.  The logic for reading
and displaying the picture can be used for displaying any 'PICT' resource
including those created by MacPaint.  Finally, it does a copybits just
as an example of the call
*/

#Options Z

#include "stdio.h"
#include "QuickDraw.h"
#include "Resource.h"

Rect picFrame = {50, 150, 150, 250};
Rect destRect = {50, 300, 150, 400};

extern GrafPtr console;

main()
  {
  Handle tempH;
  PicHandle ph;
  short x, y, x1, y1;
  short resFile;
  
  // Create a picture and store it into a resource file
    
    x = picFrame.left;
    y = picFrame.top;
    x1 = picFrame.right;
    y1 = picFrame.bottom;
    
    ph = OpenPicture(&picFrame);
    while ((x1 - x - 4) > 0)
      {
      MoveTo(x, (y+y1)/2);
      LineTo((x+x1)/2, y);
      LineTo(x1, (y+y1)/2);
      LineTo((x+x1)/2, y1);
      LineTo(x, (y+y1)/2);
      x +=2;
      x1 -=2;
      y +=2;
      y1 -=2;
      }
      
    ClosePicture();
    
    // Now Write out to resource file
    
    CtoPstr("PicResFile");	// "PicResFile" is now a P Str
    CreateResFile("PicResFile"); // create it if not already there
    resFile = OpenResFile("PicResFile");
    CtoPstr("PictDemo");	// "PictDemo" is now a P Str
    
    if (tempH = GetNamedResource('PICT', "PictDemo"))
      { // remove old copy
      RmveResource(tempH);
      DisposHandle(tempH);
      }
      
    AddResource(ph, 'PICT', UniqueID('PICT'), "PictDemo");
    CloseResFile(resFile);
    KillPicture(ph);
    
  // Now open the Resource file, and read the picture into picFrame
  
     resFile = OpenResFile("PicResFile");
     if (ph = (PicHandle)GetNamedResource('PICT', "PictDemo"))
       DrawPicture(ph, &(*ph)->picFrame);

   // Throw in an example of CopyBits
     CopyBits(&console->portBits,		// srcBits
       &console->portBits,			// dstBits
       &(*ph)->picFrame,			// srcRect
       &destRect,				// dstRect
       srcCopy,					// mode
       0);					// no mask region
       
     CloseResFile(resFile);
     
   MoveTo(150,200);
   printf("Strike any Key to exit");  
   getchar();
   }