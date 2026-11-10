// List Manager .h file
// © Copyright 1986 Consulair Corp

#include "macdefs.h"
#include "quickdraw.h"
#include "control.h"

#define TRUE 0xFF
#define FALSE 0

//	Structures and datatypes

typedef	Point	Cell;
typedef struct {
	Rect		rView;
	GrafPtr		port;
	Point		indent;
	Point		cellSize;
	Rect		visible;
	ControlHandle	vScroll;
	ControlHandle	hScroll;
	char		selFlags;
	char		lActive;
	char		lReserved;
	char		listFlags;
	long		clikTime;
	Point		clikLoc;
	Point		mouseLoc;
	Ptr		lClikLoop;
	Cell		lastClick;
	long		refCon;
	Handle		listDefProc;
	Handle		userHandle;
	Rect		dataBounds;
	Handle		cells;
	short		maxIndex;
	short		cellArray[1];
	} ListRec, *ListPtr, **ListHandle;

// Constants

#define	lDoVAutoScroll	2
#define	lDoHAutoScroll	1

#define	lOnlyOne	128
#define	lExtendDrag	64
#define lNoDisjoint	32
#define lNoExtend	16
#define lNoRect		8
#define lUseSense	4
#define lNoNilHilite	2

#define	lInitMsg	0
#define lDrawMsg	1
#define	lHiliteMsg	2
#define	lCloseMsg	3

// Functions returning other than int

ListHandle	LNew();
short		LAddColumn();
short		LAddRow();
char		LGetSelect();
char		LClick();
Cell		LLastClick();
char		LNextCell();
char		LSearch();

// Extentions

short		IUMagIDString();
char 		LSearchGE();