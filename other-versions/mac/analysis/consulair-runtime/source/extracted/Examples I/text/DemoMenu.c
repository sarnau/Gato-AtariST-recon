// DemoMenu.C - Handle menu selections
// Bob Denny  October, 1984
 
#include	<Demo.H>

//	SETUP_MENU() - Initialize menu system for this program
// Fills in an array of menu handles.  Not used in this version
// of the program, but may be useful for controlling the appearance
// of menus at run-time.

setup_menu()
	{
	#InitMenus();
	#InsertMenu(menus[APPLE] = (MenuHandle)#GetMenu(APPLE_ID), 0);
	#AddResMenu(menus[APPLE], 'DRVR');
	#InsertMenu(menus[FILE] = (MenuHandle)#GetMenu(FILE_ID), 0);
	#InsertMenu(menus[EDIT] = (MenuHandle)#GetMenu(EDIT_ID), 0);
	#InsertMenu(menus[MISC] = (MenuHandle)#GetMenu(MISC_ID), 0);
	#DrawMenuBar();
	}
	
// DO_MENU() - Handle menu selection
// Input:
//		Result longword from MenuSelect or MenuKey

do_menu(result)
unsigned result;
	{
	unsigned short menu_id;						// Resource ID of selected menu
	unsigned short item_no;						// Item number selected
	char item_name[64];							// Item name (for desk acc.)
	Ptr dp;											// Dialog pointer for "about ..."
	unsigned short item_hit;					// Dialog item that was hit 
	
	if(result == 0)								// Just for safety with MenuKey
		return;										// Ignore zero results
	
	menu_id = (short)#HiWord(result);		// Use toolbox for example
	item_no = (short)#LoWord(result);
	
	switch(menu_id)
		{
		case APPLE_ID:								// "Apple" menu
			if(item_no > 1)						// If desk accessory
				{
				#GetItem(menus[APPLE], item_no, item_name);
				#OpenDeskAcc(item_name);
				}
			else										// Our About ... dialog
				{
				dp = #GetNewDialog(ABOUT_ID, 0, -1); // Bring in dialog to front
				#SetPort(dp);						// Hook QuickDraw up to dialog
				#ModalDialog(0, &item_hit);	// Do the dialog return item # hit
				#DisposeDialog(dp);				// Close & free heap space
				}
			break;	

		case FILE_ID:								// File menu
			if(item_no == FM_EXIT)
				#ExitToShell();					// Ugly exit
			break;
		
		case EDIT_ID:
			//
			// First we must hand off any desk-accessory edit commands.
			// Note the comments in Demo.H regarding implicit assumptions
			// in numbering items in the Edit menu (boo).
			//
			if(#SystemEdit(item_no - 1))		// Relies on item numbering!!
				break;
				
			//
			// Do the requested edit function only if this is an editing
			// window and there is a window open.
			//
			// NOTE:  In reality, the edit options should be dimmed until
			// a live editing window is in front and active.
			//
			if(dwp == NULL || (dwp->te_handle) == NULL)	// Ignore if not editing window
				break;

			#SetPort(dwp->wp);					// Arm QuickDraw for this window
				
			switch(item_no)
				{
				case EM_CUT:
					#TECut(dwp->te_handle);
					break;
						
				case EM_COPY:
					#TECopy(dwp->te_handle);
					break;
						
				case EM_PASTE:
					#TEPaste(dwp->te_handle);
					break;
					
				case EM_CLEAR:
					#TEDelete(dwp->te_handle);
					break;
						
				default:
				}
			break;
		
		case MISC_ID:
			switch(item_no)
				{
				case MM_MUSIC:
					play_tune();
					break;
					
				case MM_EDIT_WINDOW:
					edit_window();
					break;
				
				case MM_SCRAWL_WINDOW:
					scrawl_window();
					break;
				
				default:
				}
			break;
		
		default:
		}
	#HiliteMenu(0);									// Turn off highlighted title
	}
