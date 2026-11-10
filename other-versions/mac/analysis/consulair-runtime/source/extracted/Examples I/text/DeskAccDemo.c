// deskAccDemo.c

// Copyright Consulair Corporation, 1984
// All Rights Reserved

#Options R=4 L=500 F=7000 Z

#include "MacCDefs.h"
#include "window.h"
#include "osio.h"
#include "Desk.h"
#include "events.h"
#include "textedit.h"

// Declared Here

  char validWindow();
  Rect windowRect = {100, 120, 250, 330};
  TEHandle openTE();
  WindowPtr openWindow();
  
// Declared Elsewhere
  
  extern char *PtoCstr();
  extern struct P_Str *CtoPstr();

int main(parameterBlock, DeviceControlEntry)
	CntrlParam *parameterBlock;
	DeviceControl *DeviceControlEntry;
	{
	WindowPtr window;
	GrafPtr port;
	
	/* This is really the open routine for the desk accessory*/
	
	if ((window = DeviceControlEntry->dCtlWindow) == 0) // Open Window
	   {
	   GetPort(&port);			// must preserve port
		window =   openWindow(&windowRect, "Desk Accessory", 
          "\r    Sample Desk Accessory\r\251 Consulair Corporation 1984\r    All Rights Reserved\r");
        if (window == 0) return(-1);
		((WindowPeek)window)->windowKind = DeviceControlEntry->dCtlRefNum;
		DeviceControlEntry->dCtlWindow = window;
		SetPort(port);			// must preserve port
		}

	return 0;
	}

int Close(parameterBlock, DeviceControlEntry)
	CntrlParam *parameterBlock;
	DeviceControl *DeviceControlEntry;
	{
	WindowPtr window;

	if (validWindow(window = DeviceControlEntry->dCtlWindow))
	   {
		DisposeWindow(window);
		DeviceControlEntry->dCtlWindow = 0;
		}

	return 0;
	}
  
Prime(parameterBlock, DeviceControlEntry)
	CntrlParam *parameterBlock;
	DeviceControl *DeviceControlEntry;
   {
	}

Status(parameterBlock, DeviceControlEntry)
	CntrlParam *parameterBlock;
	DeviceControl *DeviceControlEntry;
	{
	}

Control(parameterBlock, DeviceControlEntry)
	CntrlParam *parameterBlock;
	DeviceControl *DeviceControlEntry;
   {
	GrafPtr port;
	TEHandle hTE;
	WindowPtr window;
	
	if (validWindow(window = DeviceControlEntry->dCtlWindow))
	   {
	   GetPort(&port);
	   SetPort(window);			// preserve users port
	   hTE = (TEHandle)GetWRefCon(window);
		switch (parameterBlock->CSCode)
			{
			case accRun:
			    TEIdle(hTE);
				break;
			case accEvent:
				doEvent(parameterBlock->csp.event, window);
				break;
			case accCut:
				TECut(hTE);
				break;
			case accCopy:
				TECopy(hTE);
				break;
			case accPaste:
				TEPaste(hTE);
				break;
			case accClear:
				TEDelete(hTE);
				break;
			case accUndo:
				SysBeep(2);
				break;
			}
		SetPort(port);				// preserve users port
		}
	}

	
doEvent(event, window)
   EventRecord *event;
   WindowPtr window;
	{
	TEHandle hTE;
	hTE = (TEHandle)GetWRefCon(window);
	switch (event->what)
	   {
		case keyDown:
		case autoKey:
		  if ((event->modifiers & cmdKey))
		    {
			switch ((char)(event->message))
			  {
			  case 'c':
			  case 'C':
			    TECopy(hTE);
				return;
			  case 'v':
			  case 'V':
			    TEPaste(hTE);
				return;
			  case 'x':
			  case 'X':
			    TECut(hTE);
				return;
			  default:  SysBeep(2);
			  }
			break;
			}
		  else TEKey(event->message, hTE);
		  return;

		case mouseDown:
			GlobalToLocal(&event->where);
			TEClick(&event->where,
			  (event->modifiers & shiftKey)? 1:0, hTE);
			return;

		case updateEvt:
			SetPort(window);
			BeginUpdate(window);
			TEUpdate(&window->portRect, hTE);
			EndUpdate(window);
			return;
			
		case activateEvt:
		  if (event->modifiers & activeFlag)
			TEActivate(hTE);
			else TEDeactivate(hTE);
		  return;
		}
		
	SysBeep(2);
	}

  Rect *TERect(window, rect)
    WindowPtr window;
    Rect *rect;
    {
    BlockMove(&window->portRect, rect, sizeof(Rect));
    rect->right -= 16;	/* Make room for scroll bar */
    rect->bottom -= 16;	/* Make room for scroll bar */
    }
    
  TEHandle openTE(window)
    WindowPtr window;
    {
    Rect destRect, viewRect;
    TEHandle hTE;
    
    TERect(window, &viewRect);
    TERect(window, &destRect);
    destRect.left += 4;			/* indent a bit */
    return TENew(&destRect, &viewRect);
    }
  
  WindowPtr openWindow(rect, title, str)
    Rect *rect;
    char *title, *str;
    {
    WindowPtr window;
    TEHandle hTE;
    window = NewWindow(0, rect, CtoPstr(title), 0, rDocProc, -1, 1, 0);
	PtoCstr(title);
    SetPort(window);
    hTE = openTE(window);
    SetWRefCon(window, hTE);
    TESetText(str, strlen(str), hTE);
    TEUpdate(&(*hTE)->viewRect, hTE);
    return window;
    }

char ValidWindow(window)
  WindowPtr window;
  {
  WindowPtr nextWindow;
  if (window)
    {
	 nextWindow = FrontWindow();
	 while (nextWindow)
	   if (window == nextWindow) return (1);
		else nextWindow = (WindowPtr)(((WindowPeek)nextWindow)->nextWindow);
    }
  return (0);
  }
  
int strlen(str)
  char *str;
  {
  int i=0;
  while (str[i++]);
  return i-1;
  }

