/*
 DEMO.C - Demo program for Mac C

 Note that window records are allocated out of the heap,
 not a good idea, as they aren't movable.
 
 Oct 1984	Bob Denny
 27-Nov-84	Bob Denny	Updated for "real" Mac C release 10-Nov-84
 11-Aug-85  RBD			For Mac C 4.0 ... No more external resource file, 
 								fix reported bugs & rattling scrollers, etc.
 */

#define GLOB_DATA
#include <Demo.H>

// GLOBAL DATA
 
struct wcb dw[MAX_WINDOWS];			// Our window contexts
struct wcb *dwp = NULL;					// --> Current doc-window
unsigned n_windows = 0;					// Number of open windows

EventRecord Event;						// Our event record (duh)
short EvType;								// Event result type
WindowPtr EvWindow;						// Event window

MenuHandle menus[MAX_MENUS];			// Our menu contexts

	
// MAIN PROGRAM 
// Written as an example.  Function nesting is a bit extreme for
// the real world.

main()
	{
	register WindowPtr wp;						// Try to save space/time
	int i;

	#InitDialogs(0);								// No restart function
	setup_menu();									// Set up our menus
	#TEInit();										// Initialize TextEdit
	#FlushEvents(0x0000FFFF);					// Flush all events
	init_curs();									// Initialize cursor handling
	for(i=0; i<MAX_WINDOWS; i++)				// Mark all WCB's free
		dw[i].wp = NULL;
	dwp = NULL;										// No windows
	n_windows = 0;
	
	//
	// 							--- EVENT LOOP ---
	//
	// This is the "outer loop" of a typical application.  All event types
	// are dequeued, most are processed.  Those not processed are ignored.
	// 
	while(TRUE)										// Loop here forever
		{
		//
		// dwp always points to the WCB for the active (front) window.
		// If dwp = NULL, than it's not "our" window. (Is this possible??)
		//
		if((dwp = (struct wcb *)find_wcb(#FrontWindow())) != NULL)
			{
			#SetPort(dwp->wp);					// Hook QuickDraw up
			upd_curs();								// Update the cursor shape
			if(dwp->te_handle != 0) 			// If it's a text window
				#TEIdle(dwp->te_handle);		// Flash the insertion mark
			}
		
		#SystemTask();								// Handle desk accessories
		
		if(!#GetNextEvent(-1, &Event))		// Process only our events
			continue;

		switch(Event.what)						// Dispatch on event type
			{
			case mouseDown:						// Mouse click
				do_mouse();							// Dispatch on mouse click location
				break;

			case mouseUp:							// Mouse release 
				content_release();				// HACK!!! Should be smarter!!
				break;
				
			case keyDown:							// Keypress
			case autoKey:							// Repeat-key generator
				do_key();
				break;
				
			case updateEvt:						// Someone said window needs refresh
				EvWindow = (WindowPtr)Event.message; // Which window?
				upd_wind(EvWindow);				// Do the update
				break;
				
			case activateEvt:						// Activate/deactivate
				EvWindow = (WindowPtr)Event.message; // Which window?
				if(Event.modifiers & 1)			// If Activate
					act_wind(EvWindow);			// Activate the proper window
				else									// If Deactivate
					deact_wind(EvWindow);		// Deactivate the window
			
			// Additional cases for other event types as we support them
			
			default:									// Do nothing for other events
			}
		}
	//
	// --- END OF EVENT LOOP ---
	//
	}


//  LOCAL FUNCTIONS
 
//	DO_MOUSE - Handle mouse-down events

do_mouse()
	{
	short window_part;								// FindWindow result code	

	//
	// Following fills in EvWindow with --> window in which the click
	// occurred (or NULL if none).
	//
	window_part = #FindWindow(&Event.where, &EvWindow);
	
	switch(window_part)								// Dispatch on where clicked
		{
		case inMenuBar:
			do_menu(#MenuSelect(&Event.where));	// Handle menu selection
			break;
			
		case inSysWindow:
			#SystemClick(&Event, EvWindow);
			break;
			
		case inContent:								// Click in content of a window
			#SelectWindow(EvWindow);				// Activate the window
			#SetPort(EvWindow);						// Hook QuickDraw up to window
			if(EvWindow == dwp->wp)					// If this is front
				content_click(dwp);					// Handle mouse in this window
			break;
			
		case inDrag:
			#SelectWindow(EvWindow);				// Activate the window
			#SetPort(EvWindow);						// Hook QuickDraw up to window
			if(EvWindow == dwp->wp)					// If was in front window
				#DragWindow(dwp->wp, &Event.where, &(dwp->drag_rect));
			break;
			
		case inGoAway:									// Go-away handling
			if(#TrackGoAway(EvWindow, &Event.where))
				{
				if(EvWindow == dwp->wp)				// If was front window
					delete_window(dwp);				// Kill it
				else										// else select it
					#SelectWindow(EvWindow);
				}
			break;

		case inGrow:
			if(EvWindow == dwp->wp)					// If was already front
				do_grow(dwp);							// Do grow
			else											// else select it
				#SelectWindow(EvWindow);
			break;
				
		
		// Add dispatches for other area types
			
		default:
		}
	}

// DO_KEY() - Handle keypress and command keys
 
 do_key()
	{
	unsigned short ch;
		
	ch = (unsigned short)Event.message;			// Isolate key codes
	
	if(Event.modifiers & cmdKey)					// If command character
		do_menu(#MenuKey(ch));						// Try for menu shortcut command
	else													// Otherwise
		{
		if(dwp != NULL && dwp->te_handle != NULL)	// If it's an editing window
			#TEKey(ch, dwp->te_handle);			// Insert character in window
		}
	}
