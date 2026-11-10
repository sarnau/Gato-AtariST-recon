// SFExample.c	(c) Copyright 1986 Consulair Corp.
// Demonstration of MFS & HFS standard file interface
// Consult Mac Tech Support Tech Note #47 for more info on HFS StdFile

#include "stdio.h"
#include "packages.h"
#include "HFSdefs.h"
#include "dialog.h"
#include "control.h"

/*  This file shows the use of SFGetFile and SFPutFile.
The "main" function contains an example of how they are called.  You
should be able to extract the routines directly and include them in your
program.  The "glue" routines are in the Standard Library, and the source
can be found in Mac C Toolkit:Standardr Library Files:Sources:stdfile.c
*/

extern WindowPtr console;
extern WindowPtr createtty();

#define TRUE (-1)
#define FALSE 0

short textOnly;
short NumFileTypes;
      
pascal char fileFilter(fileinfo)
	fileParam *fileinfo;
	{
	short result;
	
	result = FALSE;
	if (textOnly) 
		{
		if (fileinfo->ioFlFndrInfo.fdType == 'APPL') result = TRUE;
		}
	return (result);
	}

#define textButton 	11	/* DITL item of text button */
#define textAppButton 	12
#define quitButton 	13
#define stayInSF 	0
#define firstTime	-1
#define reDrawList	101
#define btnOn		1
#define btnOff		0
      
pascal short DialogHook(MySFItem,theDialog)
	short MySFItem;
	DialogPtr theDialog;
	{
	Handle itemToChange;
	Rect itemBox;
	short itemType;
	short result;
		
	switch (MySFItem) 
		{
		case firstTime: 	
			GetDItem(theDialog,textAppButton,&itemType,&itemToChange,&itemBox);
			SetCtlValue((ControlHandle)itemToChange,btnOff);
			GetDItem(theDialog,textButton,&itemType,&itemToChange,&itemBox);
			SetCtlValue((ControlHandle)itemToChange,btnOn);
			GetDItem(theDialog,getOpen,&itemType,&itemToChange,&itemBox);
			SetCTitle((ControlHandle)itemToChange,"\pLookAt");
			result = MySFItem;
			break;
		case textButton:
			if (!textOnly) 
				{
				GetDItem(theDialog,textAppButton,&itemType,&itemToChange,&itemBox);
				SetCtlValue((ControlHandle)itemToChange,btnOff);
				GetDItem(theDialog,textButton,&itemType,&itemToChange,&itemBox);
				SetCtlValue((ControlHandle)itemToChange,btnOn);
				textOnly = 1;
				NumFileTypes = 1;
				result = reDrawList;
				}
			break;
		case textAppButton:
			if (textOnly) 
				{
				GetDItem(theDialog,textButton,&itemType,&itemToChange,&itemBox);
				SetCtlValue((ControlHandle)itemToChange,btnOff);
				GetDItem(theDialog,textAppButton,&itemType,&itemToChange,&itemBox);
				SetCtlValue((ControlHandle)itemToChange,btnOn);
				textOnly = 0;
				NumFileTypes = 2;
				result = reDrawList;
				}
			break;
		case quitButton:
			result = getCancel;
			break;
		default:
			result = MySFItem;
			break;
		}
	return (result);
}


main()
	{
	SFTypeList myFileTypes;
	SFReply reply;
	Point loc;
	
	console = createtty( 20, 290, 460, 48, "\pStandard File Test", 0);
	loc.v = 50;
	loc.h = 80;
	NumFileTypes = 2;
	myFileTypes.ftype[0] = 'TEXT';
	myFileTypes.ftype[1] = 'APPL';
	reply.good = TRUE;
	reply.Namelength = 0;
	
	while (reply.good != FALSE) 
		{
		textOnly = 1;
		SFGetFile(&loc, (struct PStr)0, fileFilter, NumFileTypes, &myFileTypes, DialogHook, &reply);
		if (reply.good)
			{
			if (!reply.Namelength) continue;
			printf("\nResult = (good: %d),(copy: %d),(ftype: %4x),
						(vrefnum: %d),(version: %d)",reply.good, 
						reply.copy, reply.ftype, reply.vRefNum, 
						reply.version);
			printf(", (name = %s)", PtoCstr(&reply.Namelength));
 			if (getchar() == '.') break;
			}
		}
	if (reply.good) CtoPstr(&reply.Namelength);
	SFPutFile(&loc, CtoPstr("Output File"), &reply.Namelength, 0, &reply);
	PtoCstr("Output File");			// Restore Constant String
	printf("\rResult = (good: %d),(copy: %d),(ftype: %4x),
		(vrefnum: %d),(version: %d)",reply.good, reply.copy, 
		reply.ftype, reply.vRefNum, reply.version);
	printf(", (name = %s)", PtoCstr(&reply.Namelength));
	getchar();
	}