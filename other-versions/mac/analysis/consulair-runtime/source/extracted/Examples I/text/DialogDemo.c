/* dialogDemo.c  */

/* © Copyright 1983, 1986 Consulair Corporation, All rights reserved */

/* This file implements three basic types of dialogs, one for 
   displaying messages, one for collecting yes/no/cancel answers,
   and one for reading text strings.  It uses three dialogs which 
   are included in the file "Sample Dialogs" on this disk.
   
   The major routines are:
   
    SysMessage(str1, str2)
      Displays a dialog box whose text is the concatenation of str1 and str2.
      Waits for the OK button to be clicked
      
    char *GetString(str1, str2)
      Displays a dialog box with str1 as a prompt, str2 as default input,
      and then  reads a string from the keyboard, terminated by CR or OK.  
      Returns a copy of the input text in C string format.
      
    Confirm(str1, str2)
      Displays a dialog box whose text is the concatenation of str1 and str2.
      Then waits for an OK, NO,; else CANCEL button to be clicked.  Returns
      1 for OK, 0 for NO; else CANCEL.
  
  There are other useful routines, such as GetAnswer and getDialogStr.  
  Explore the code a bit to see what they do.
  
  Be sure to call initdialog before you use the stuff in this file.  It
  is mostly offered as an example of how the dialog manager is to be called,
  but feel free to use it in your system if you have purchased Consulair
  Mac C.  Of course any such usage is accompanied by the usual caveats --
  use at your own risk (no guarantees) -- and acknowledgments.
  
  Much of this code was written in the days before inline traps, so the
  code may seem illogical.  Don't let that bother you; just assume that 
  if it were being written today, it would be modernized in the obvious
  manner.
  
  Modified on 1-Jul-85 to include a filter procedure (filterProc) passed
  to modalDialog() from waitOK().  It acceps the key 'a' in lieu of the
  OK button in the system message dialog.
  */
  
/* Aug 28, 1984 8:07 PM: New Traps */
/* Jun 1, 1984 11:18 AM: Added call to initdialogs */
/* Feb 14, 1984 10:02 AM: Added ErrorItem to GetAnswer */
/* Jan 16, 1984 5:53 PM: MOVED SOME STUFF TO ASM */
/* Aug 29, 1983 8:21 AM */

/* Declarations */

  #Options -N Z

  #include "MacCDefs.h"
  #include "Events.h" 
  #include "Dialog.h"
  
  /* Declared Here */
  
    char Confirm(); 
    char GetAnswer();
    
    char *getDialogStr(); /* getDialogStr(dialog, itemNo); */
    char *GetString(); /* GetString(str1, str2) */
    
    static short saveCursor;
    short GetDialogItem();
    
    #define alertDialogNumber 96
    #define confirmDialogNumber 97
    #define textDialogNumber 98
    
    #define strlength 200
    #define staticText 8
    #define editText 16
    #define itemDisable 128
    
    #define OKBox 1
    #define CancelBox 2
    #define staticTextItem 3
    #define editTextItem 4
    #define ErrorItem 5
    #define ArrowCursor 0
    #define IBeamCursor 1
    #define CrossCursor 2
  
    struct ITEM
      {
      short **itemHandle;
      Rect displayRect;
      char type;
      char length;
      /* Data Follows */
      };
    
    struct ITEMLIST
      {
      short count; /* really count-1 */
      struct ITEM item[1]; /* really many of these */
      };
    
    
    DialogRecord *alertDialog;
    DialogRecord *confirmDialog;
    DialogRecord *OpenDialog();
    DialogRecord *textDialog;
    
  /* Declared Elsewhere */
    
    extern char *CatchSignal();
    extern char *CloneString();
    extern char *ConcatString();
    extern char *getmem();
    extern char *getmemz();
    extern char *tempCstr();
    
    short CurrentCursor; /* used globally to save the value of the */
    			/* current cursor number -- useful only */
			/* in conjuction with the "ChangeCursor" */
			/* function at the end of this file. */
    
    extern P_Str *MacString();
    extern P_Str *tempMacstr();

/* Code */

  main()
    {
    char *str;
    initdialog("Sample Dialogs");
    ChangeCursor(CrossCursor); // Just for fun
    SysMessage("This is a System ", "Message ");
    while (1)
      {
      if (!(str = GetString("Enter Some Text Please: ", "Default Text")))
        {
	SysMessage("Text Input Cancelled", 0);
	continue;
	}
      if (Confirm("The text you entered was: ", str))  break;
      retmem(str);
      }
    }
    
  initdialog(resfilename)
    char *resfilename;
    {
    /*
    Call this function first with the name of a file containing the three
    dialogs for alertDialog, confirmDialog, and textDialog.  If the dialogs
    are included with the application resources, call it with resfilename
    equal to 0.
      Opens the three dialogs and reads them into memory.
      */
    short resourcefile;
    #initDialogs(0);
    if (resfilename != 0) 
      resourcefile = #openResFile(tempMacstr(resfilename));
    alertDialog = OpenDialog(alertDialogNumber, 0);
    confirmDialog = OpenDialog(confirmDialogNumber, 0);
    textDialog = OpenDialog(textDialogNumber, 0);
    };
  
  DialogRecord *OpenDialog(dialogNumber, goAwayFlag)
    short dialogNumber;
    char goAwayFlag;
    {
    DialogTemplate **THandle;
    
    if ((THandle = (DialogTemplate **)#getResource('DLOG', dialogNumber)) != 0) 
      {
      (*THandle)->visible = 0;
      (*THandle)->goAwayFlag = goAwayFlag;
      return(#getNewDialog(dialogNumber, 0, -1));
      };
    return(0);
    };
  
  /*
  struct ITEM *findItem(dialog, itemNo)
    DialogRecord *dialog;
    short itemNo;
    {
    if (itemNo <= ((*(dialog->itemList))->count+1)) 
      {
      short i;
      struct ITEM *item;
      item = (*(dialog->itemList))->item;
      for (i = 1; i < itemNo; i+=1)
	item = (struct ITEM *)
	  ((char *)item + sizeof(struct ITEM) + ((item->length+1)&0xFE));
      return(item);
      };
    return(0);
    };
    */
  
  static short asmprocs()
    {
    #asm
    
    INCLUDE MACTRAPS.D
    
    ;short GetDialogItem(dialog, itemNo, itemHandlePtr)
      ;DialogRecord *dialog;
      ;short itemNo;
      ;short ***itemHandlePtr;
      ;{
      ;short type;
      ;Rect *junkRect;
      ;*itemHandlePtr = 0;
      ;GetDItem(dialog, itemNo, &type, itemHandlePtr, &junkRect);
      ;return(type);
      ;};
      
      XDEF GetDialogItem
      GetDialogItem:
	; D0 = DIALOG
	; D1 = ITEMNO
	; D2 = ITEMHANDLE PTR
	
	LINK A6,#-10		; SPACE FOR TYPE, RECT
	
	MOVE.L D0,-(SP)	; DIALOG
	MOVE D1,-(SP)		; ITEM NO
	PEA -2(A6)		; ADDRESS OF TYPE
	
	MOVE.L D2,A0		; ITEMHANDLE PTR
	CLR.L (A0)		; CLEAR IT
	MOVE.L A0,-(SP)	; ITEMHANDLE PTR
	
	PEA -10(A6)		; ADDRESS OF RECT
	
	_GetDItem
	MOVE -2(A6),D0		; TYPE
	UNLK A6		; DISPOSE SPACE
	RTS
    
    ;SetItemValue(dialog, itemNo, value)
      ;DialogRecord *dialog;
      ;short itemNo, value;
      ;{
      ;short **itemHandle;
      ;GetDialogItem(dialog, itemNo, &itemHandle)
      ;SetCtlValue(itemHandle, value & 1);
      ;};
      
      SETUPITEM:
	; SET UP ITEMHANDLE ON STACK AND CALL DIALOGITEM
	; RETURN D0 = ITEMHANDLE
	
	CLR.L -(SP)		; ITEMHANDLE
	MOVE.L SP,D2		; &ITEMHANDLE
	BSR GETDIALOGITEM
	MOVE.L (SP)+,D0	; ITEMHANDLE
	RTS
      
      SETUPVALUEITEM:
	; D2 = VALUE TO BE PRESERVED
	; SET UP ITEMHANDLE ON STACK AND CALL DIALOGITEM
	; RETURN D0 = ITEMHANDLE, D1 = VALUE (IN D2 ON ENTRY)
	
	MOVE.W D2,-(SP)	; VALUE
	BSR SetUpItem
	MOVE.W (SP)+,D1	; VALUE
	RTS
      
      XDEF SetItemValue
      SetItemValue:
	BSR SETUPVALUEITEM
	MOVE.L D0,-(SP)	; CONTROL HANDLE
	AND #1,D1		; MASK OFF UNWANTED BITS
	MOVE D1,-(SP)		; VALUE
	_SETCTLVALUE
	RTS
    
    ;short GetItemValue(dialog, itemNo)
      ;DialogRecord *dialog;
      ;short itemNo;
      ;{
      ;short **itemHandle;
      ;GetDialogItem(dialog, itemNo, &itemHandle)
      ;return(GetCtlValue(itemHandle));
      ;};
      
      XDEF GetItemValue
      GetItemValue:
	BSR SETUPITEM
	CLR -(SP)		; RESULT
	MOVE.L D0,-(SP)	; CONTROL HANDLE
	_GETCTLVALUE
	MOVE (SP)+,D0		; RESULT
	RTS
    
    ;enableDialogItem(dialog, itemNo)
      ;DialogRecord *dialog;
      ;short itemNo;
      ;{
      ;HiLiteItem(dialog, itemNo, 0);
      ;};
      
      XDEF enableDialogItem
      enableDialogItem:
      
	CLR.W D2
    
    ; #### FALL THROUGH #####
    ;HiLiteItem(dialog, itemNo, value)
      ;DialogRecord *dialog;
      ;short itemNo, value;
      ;{
      ;short **itemHandle;
      ;GetDialogItem(dialog, itemNo, &itemHandle)
      ;HiliteControl(itemHandle, value);
      ;};
      
      XDEF HiLiteItem
      HiLiteItem:
	BSR SETUPVALUEITEM
	MOVE.L D0,-(SP)	; CONTROL HANDLE
	MOVE D1,-(SP)
	_HILITECONTROL
	RTS
    
    ;disableDialogItem(dialog, itemNo)
      ;DialogRecord *dialog;
      ;short itemNo;
      ;{
      ;HiLiteItem(dialog, itemNo, 255);
      ;};
      
      XDEF disableDialogItem
      disableDialogItem:
	MOVE.W #255,D2
	BRA HiLiteItem
    
    #endasm
    };
  
  char setItemText(dialog, str, item)
    DialogRecord *dialog;
    char *str;
    short item;
    {
    char nullString;
    short type;
    short **itemHandle;
    Rect junkRect;
    
    type = GetDialogItem(dialog, item, &itemHandle);
    
    if (itemHandle != 0) 
      if ((type & editText) | (type & staticText)) 
	{
	if (str == 0) 
	  {
	  nullString = 0;
	  str = &nullString;
	  };
	#setIText(itemHandle, tempMacstr(str));
	return(1);
	};
    return(0);
    };
  
  setDialog(dialog, str1, str2)
    DialogRecord *dialog;
    char *str1, *str2;
    {
    setItemText(dialog, str1, staticTextItem);
    if (setItemText(dialog, str2, editTextItem)) 
      #selIText(dialog, editTextItem, 0, 0x7FFF);
    saveCursor = CurrentCursor;
    ChangeCursor(ArrowCursor);
    enableDialog(dialog);
    };
  
  updateDialog(dialog)
    DialogRecord *dialog;
    {
    #beginUpdate(dialog);
    #drawDialog(dialog);
    #endUpdate(dialog);
    };
  
  enableDialog(dialog)
    DialogRecord *dialog;
    {
    #selectWindow(dialog);
    #showWindow(dialog);
    updateDialog(dialog);
    };
  
  endDialog(dialog)
    DialogRecord *dialog;
    {
    #hideWindow(dialog);
    ChangeCursor(saveCursor);
    };
  
  char *getDialogStr(dialog, item)
    DialogRecord *dialog;
    short item;
    {
    short **itemHandle;
    P_Str MacText;
    
    if (GetDialogItem(dialog, item, &itemHandle) & editText) 
      {
      #getIText(itemHandle, &MacText);
      return(CloneString(tempCstr(&MacText)));
      };
    return(0);
    };
    
 /* Added 1-Jul-85 */  
 
  extern char filterProc();  
  char filter(theDialog, theEvent, itemHit)
    DialogRecord *theDialog;
    EventRecord *theEvent;
    short *itemHit;
    {
    char result;
    if (theEvent->what == keyDown)
      if ((theEvent->message & 0xFF) == 'a')
        {*itemHit = OKBox; return (0xFF);}
	     
    return (0);
    
    #asm
    filterProc:			; GLUE CODE FOR filter
      MOVE.L (SP)+,A0		; RETURN LOCATION
      MOVE.L (SP)+,D2		; theDialog
      MOVE.L (SP)+,D1		; theEvent
      MOVE.L (SP)+,D0		; &itemHit
      MOVE.L A0,-(SP)		; RETURN LOCATION
      MOVEM.L A2-A4/D3-D7,-(SP)	; SAVE REGS FOR OS
      JSR filter		; CALL FILTER
      MOVEM.L (SP)+,A2-A4/D3-D7	; RESTORE REGS
      MOVE.B D0,4(SP)		; STORE RESULT
      RTS
    #endasm
    }
  
  waitOK()
    {
    short result;
    while (1) 
      {
      #modalDialog(&filterProc, &result);
      if (result == OKBox)  return(1);
      };
    return(0);
    };
  
  char GetAnswer()
    {
    short result;
    while (1) 
      {
      #modalDialog(0, &result);
      if (result == OKBox)  return(1);
      if (result == CancelBox)  return(0);
      if (result == ErrorItem)  Signal(1);
      };
    };
  
  SysMessage(str1, str2)
    char *str1, *str2;
    {
    char *str;
    setDialog(alertDialog, str = ConcatString(str1, str2), 0);
    retmem(str);
    #SysBeep(2);
    waitOK();
    endDialog(alertDialog);
    };
  
  char Confirm(str1, str2)
    char *str1, *str2;
    {
    char result;
    char *str;
    setDialog(confirmDialog, str = ConcatString(str1, str2), 0);
    retmem(str);
    result = 0;
    if (CatchSignal() == 0)  result = GetAnswer();
    endDialog(confirmDialog);
    return(result);
    };
  
  char *ReadDString()
    {
    if (CatchSignal() != 0)
       return(0);
      else
	if (!GetAnswer())  return(0);
    return(getDialogStr(textDialog, editTextItem));
    };
  
  char *GetString(str1, str2)
    char *str1, *str2;
    {
    char *str;
    setDialog(textDialog, str1, str2);
    str = ReadDString();
    endDialog(textDialog);
    return (str);
    };

  ChangeCursor(number)
    short number;
    {
    short **CursorHandle;
    if ((CursorHandle = (short **)#getResource('CURS',number))) 
    			#setCursor(*CursorHandle);
    else #initCursor()
    };






