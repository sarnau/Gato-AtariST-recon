// DEMO.H
// Common stuff for MacC demo program
// Bob Denny  October, 1984
//	NOTE:	Some of this is dependent on the menu structure contained in 
// 		the resources used.  Changes in assignments there must be
//			tracked here.
// 11-Aug-85 RBD	For Mac C V4.0 & Consulair linker


//
// Turn off implicit toolbox trap name recognition.  Toolbox
// traps must start with '#' now.  Disable module generation.
//

#Options -N -M

//
// If using a hard disk, assume H files are on the "Lib:" volume
//
#define HARD_DISK 1

//
// Be careful ... other files are implicitly included.
// Order is of paramount importance.  This restriction
// should not apply to released system.
//
#ifdef HARD_DISK
	#include 	"Lib:MacDefs.H"
	#include		"Lib:QuickDraw.H"
	#include		"Lib:Window.H"
	#include		"Lib:Control.H"
	#include		"Lib:Events.H"
	#include		"Lib:Menu.H"
	#include		"Lib:TextEdit.H"
#else
	#include 	<MacDefs.H>
	#include		<QuickDraw.H>
	#include		<Window.H>
	#include		<Control.H>
	#include		<Events.H>
	#include		<Menu.H>
	#include		<TextEdit.H>
#endif

#define	MAX_WINDOWS	8
#define	MAX_MENUS	8

#define	TRUE		1
#define	FALSE		0
#define	NULL		0

// This structure holds the context of our
// flavor of window.  One of these is needed
// for each window.
// wcb = Window Control Block

struct wcb
	{
	WindowPtr		wp;					// Pointer to window record in heap
	Rect				drag_rect;			// Dragging limits
	Rect				grow_rect;			// Window size limits
	TEHandle			te_handle;			// Handle to textEdit record in heap
	Point				te_origin;			// Text origin
	ControlHandle	vs_handle;			// Vertical scroller's handle
	ControlHandle	hs_handle;			// Horizontal scroller's handle
	};

//
// Supress extern declarations in module containing the real
// declarations.
//
#ifndef GLOB_DATA
extern struct wcb dw[MAX_WINDOWS];	// Our window contexts
extern struct wcb *dwp;					// --> Current doc-window
extern unsigned n_windows;				// Number of open windows

extern EventRecord Event;				// Our event record (duh)
extern short EvType;						// Event result type
extern WindowPtr EvWindow;				// Event window

// Array of menu handles & definitions of indexes

extern MenuHandle menus[];				// Our menu contexts
#define	APPLE	1
#define	FILE	2
#define	EDIT	3
#define	MISC	4

#endif

// Resource ID's of menus in resource file.

#define	APPLE_ID	1
#define	FILE_ID	256 
#define	EDIT_ID	257
#define	MISC_ID	258
//Add more menu resource ID's here

// File menu item numbers

#define	FM_EXIT		1
// This should reflect the file menu resource

// Edit menu item numbers
// Note that SystemEdit expects the Edit menu items as
// follows:
//				0:	undo			(** YES, zero-based **)
//				1:	--------
//				2:	cut 
//				3: copy
//				4:	paste
//
// The rest of the items may be chosen at will by the 
// application.

#define	EM_UNDO		1
#define	EM_CUT		3
#define	EM_COPY		4
#define	EM_PASTE		5
#define	EM_CLEAR		6

// Misc menu assignments
 
#define MM_EDIT_WINDOW		1
#define MM_SCRAWL_WINDOW	2
#define MM_MUSIC				4

 
// Other resource ID's

#define	ABOUT_ID		256
#define	WINDOW_ID	256
