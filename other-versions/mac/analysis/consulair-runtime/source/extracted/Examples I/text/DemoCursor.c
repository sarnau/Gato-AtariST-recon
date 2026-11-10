//	DemoCursor.C

// Cursor handling functions for the Demo Program.
// This module contains the cursor definitions for the special
// cursors that we use, plus the initialization code which 
// reads the "I-beam" cursor from the system resource file and
// makes it available for our program.
// Bob Denny	17-Nov-84
// 11-Aug-85 RBD	For Mac C V4.0

#Options F=4400
#include <Demo.H>

// Cursor Tables

static Cursor drag_curs = 					// Drag Region cursor
	{0x0100, 0x0380, 0x07C0, 0x0100, 0x0100, 0x27C8, 0x644C, 0xFC7E,
	 0x644C, 0x27C8, 0x0100, 0x0100, 0x07C0, 0x0380, 0x0100, 0x0000,
	 
	 0x0100, 0x0380, 0x07C0, 0x0100, 0x0100, 0x27C8, 0x67CC, 0xFFFE,
	 0x67CC, 0x27C8, 0x0100, 0x0100, 0x07C0, 0x0380, 0x0100, 0x0000,
	 
	 7, 7};

static Cursor vs_curs = 					// Vertical scroller cursor
	{0x0000, 0x0000, 0x0100, 0x0380, 0x07C0, 0x0FE0, 0x0380, 0x0380,
	 0x0380, 0x0380, 0x0FE0, 0x07C0, 0x0380, 0x0100, 0x0000, 0x0000,
	 
	 0x0000, 0x0000, 0x0100, 0x0380, 0x07C0, 0x0FE0, 0x0380, 0x0380,
	 0x0380, 0x0380, 0x0FE0, 0x07C0, 0x0380, 0x0100, 0x0000, 0x0000,
	 
	 8, 7};
	 
static Cursor hs_curs =						// Horiz. scroller cursor
	{0x0000, 0x0000, 0x0000, 0x0000, 0x0420, 0x0C30, 0x1FF8, 0x3FFC,
	 0x1FF8, 0x0C30, 0x0420, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	 
	 0x0000, 0x0000, 0x0000, 0x0000, 0x0420, 0x0C30, 0x1FF8, 0x3FFC,
	 0x1FF8, 0x0C30, 0x0420, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	 
	 7, 8};
	 
static Cursor grow_curs = 
	{0x0000, 0x0000, 0x3F00, 0x3E00, 0x3E00, 0x3F00, 0x3F80, 0x27C0,
	 0x03E4, 0x01FC, 0x00FC, 0x007C, 0x007C, 0x00FC, 0x0000, 0x0000,
	 
	 0x0000, 0x0000, 0x3F00, 0x3E00, 0x3E00, 0x3F00, 0x3F80, 0x27C0,
	 0x03E4, 0x01FC, 0x00FC, 0x007C, 0x007C, 0x00FC, 0x0000, 0x0000,
	 
	 8, 8};
	 
static Cursor scrawl_curs = 
	{0x000C, 0x0012, 0x0021, 0x0059, 0x00BA, 0x0114, 0x0248, 0x0490,
	 0x0920, 0x1240, 0x2480, 0xC900, 0x9200, 0x8400, 0x8800, 0xF800,
	 
	 0x000C, 0x001E, 0x003F, 0x007F, 0x00FE, 0x01FC, 0x03F8, 0x07F0,
	 0x0FE0, 0x1FC0, 0x3F80, 0xFF00, 0xFE00, 0xFC00, 0xF800, 0xF800,
	 
	 14, 0};

static CursHandle edit_crs_hand;
static CursHandle wait_crs_hand;

// INIT_CURS() - Initialize Cursors
// Sets the cursor initially to the arrow, and loads the I-beam 
// and watch cursors from the system resource.

init_curs()
	{
	#InitCursor();								// Start off with the arrow
	edit_crs_hand = (CursHandle)#GetCursor(1);		// Load I-beam
	#HNoPurge(&edit_crs_hand);			// Make not purgable
	wait_crs_hand = (CursHandle)#GetCursor(4);		// Load watch
	#HNoPurge(&wait_crs_hand);			// Make not purgable
	}

// UPD_CURS() - Change cursor shape depending on where it is
// This routine changes the cursor as it is moved around the 
// screen.  Changes occur only if the cursor in in the frontmost
// (active) window.  If it's a scrawl window, the do_scrawl routine
// is also called.

upd_curs()
	{
	Point cpt;
	WindowPtr cwp;
	short w_part, c_part;
	ControlHandle ch;
	
	#GetMouse(&cpt);								// Mouse loc. (local coord's)
	#LocalToGlobal(&cpt);						// Convert to global coord's;
	w_part = (short)#FindWindow(&cpt, &cwp);	// Where in what window?
	
	if(cwp == NULL || cwp != dwp->wp)		// If not in live front window
		{
		#InitCursor();								// Cursor is the arrow
		return;
		}
	
	//
	// Cursor in live front window.
	//
	switch(w_part)									// Dispatch on what part of desk
		{
		case inDesk:								// Out on the Desktop
		case inMenuBar:							// Menu Bar
		case inSysWindow:							// Desk Accessory
		case inGoAway:								// Go away box
			#InitCursor();							// ... all use the Arrow
			break;
			
		case inDrag:								// Drag region
			#SetCursor(&drag_curs);				// Use drag cursor
			break;
			
		case inGrow:								// Grow region
			#SetCursor(&grow_curs);				// Use grow cursor
			break;
			
		case inContent:							// Content region ...
			#GlobalToLocal(&cpt);				// Convert back to local coord's

			if(dwp->te_handle == NULL)			// If scrawl window
				{
				#SetCursor(&scrawl_curs);		// Show scrawl pencil
				do_scrawl();						// DO SCRAWLING HERE!!
				break;								// and that's it.
				}

			if(#PtInRect(&cpt, &((*(dwp->te_handle))->viewRect)))
				#SetCursor(*edit_crs_hand);	// I-Beam if in editable text
			else										// Must be in a scroller
				{
				#FindControl(&cpt, cwp, &ch); // Which control?
				if(ch == dwp->vs_handle)		// If vertical scroller
					#SetCursor(&vs_curs);		// Use vertical arrows
				else if(ch == dwp->hs_handle)	// If horiz scroller
					#SetCursor(&hs_curs);		// Use horiz arrows
				else									// No man's land ...
					#InitCursor();					// Use the arrow
				}
			break;
		
		default:
			#InitCursor();
		}
	}
