#Options +M Z

// List Manager Glue Routines									*/
//	Copyright 1986 by Turning Point Software
//	Permisssion Granted to Consulair Corp for any use forever.
//	All other rights reserved./
//	Version 1.0	Eric Olson	4/16/86

#include "macdefs.h"
#include "dialog.h"
#include "osio.h"
#include "pbdefs.h"
#include "packages.h"
#include "listman.h"

ListHandle LNew(rView,dataBounds,cSize,theProc,theWindow,drawIt,
	hasGrow,scrollHoriz,scrollVert)
	Rect *		rView;
	Rect *		dataBounds;
	Point *		cSize;
	short		theProc;
	WindowPtr	theWindow;
	char		drawIt;
	char		hasGrow;
	char		scrollHoriz;
	char		scrollVert;
{
	#asm
	.TRAP	_Pack0	$A9E7

	arg8	equ	4	;(SP) is return address
	arg9	equ	8

	MOVE.L	SP,A1		;Save SP
	CLR.L	-(SP)		;ListHandle (Returned)
	MOVE.L	D0,-(SP)	;rView *
	MOVE.L	D1,-(SP)	;dataBounds *
	MOVE.L	D2,A0		;dereference cSize
	MOVE.L	(A0),-(SP)	;cSize
	MOVE.W	D3,-(SP)	;theProc
	MOVE.L	D4,-(SP)	;theWindow
	TST.B	D5		;Test
	SNE	D5		;Set
	EXT.W	D5		;Extend
	MOVE.W	D5,-(SP)	;drawIt
	TST.B	D6		;Test
	SNE	D6		;Set
	EXT.W	D6		;Extend
	MOVE.W	D6,-(SP)	;hasGrow
	MOVE.B	arg8+3(A1),D0	;get into reg
	TST.B	D0		;Test
	SNE	D0		;Set
	EXT.W	D0		;Extend
	MOVE.W	D0,-(SP)	;scrollHoriz
	MOVE.B	arg9+3(A1),D0	;get into reg
	TST.B	D0		;Test
	SNE	D0		;Set
	EXT.W	D0		;Extend
	MOVE.W	D0,-(SP)	;scrollVert
	MOVE.W	#68,-(SP)	;lNew
	_Pack0			;Invoke List Manager
	MOVE.L	(SP)+,A0	;Returned ListHandle
	#endasm
	}

LDispose(lHandle)
	ListHandle	lHandle;
{
	#asm
	MOVE.L	D0,-(SP)	;lHandle
	MOVE.W	#40,-(SP)	;lDispose
	_Pack0			;Invoke List Manager
	#endasm
	}

short LAddColumn(count,colNum,lHandle)
	short		count;
	short		colNum;
	ListHandle	lHandle;
{
	#asm
	CLR.W	-(SP)		;return code
	MOVE.W	D0,-(SP)	;count
	MOVE.W	D1,-(SP)	;colNum
	MOVE.L	D2,-(SP)	;lHandle
	MOVE.W	#4,-(SP)	;lAddColumn
	_Pack0			;Invoke List Manager
	MOVE.W	(SP)+,D0	;Returned Colnum
	#endasm
	}

short LAddRow(count,rowNum,lHandle)
	short		count;
	short		rowNum;
	ListHandle	lHandle;
{
	#asm
	CLR.W	-(SP)		;return code
	MOVE.W	D0,-(SP)	;count
	MOVE.W	D1,-(SP)	;rowNum
	MOVE.L	D2,-(SP)	;lHandle
	MOVE.W	#8,-(SP)	;lAddRow
	_Pack0			;Invoke List Manager
	MOVE.W	(SP)+,D0	;Returned colNum
	#endasm
	}

LDelColumn(count,colNum,lHandle)
	short		count;
	short		colNum;
	ListHandle	lHandle;
{
	#asm
	MOVE.W	D0,-(SP)	;count
	MOVE.W	D1,-(SP)	;colNum
	MOVE.L	D2,-(SP)	;lHandle
	MOVE.W	#32,-(SP)	;lDelColumn
	_Pack0			;Invoke List Manager
	#endasm
	}

LDelRow(count,rowNum,lHandle)
	short		count;
	short		rowNum;
	ListHandle	lHandle;
{
	#asm
	MOVE.W	D0,-(SP)	;count
	MOVE.W	D1,-(SP)	;rowNum
	MOVE.L	D2,-(SP)	;lHandle
	MOVE.W	#36,-(SP)	;lDelRow
	_Pack0			;Invoke List Manager
	#endasm
	}

LAddToCell(dataPtr,dataLen,theCell,lHandle)
	Ptr		dataPtr;
	short		dataLen;
	Cell *		theCell;
	ListHandle	lHandle;
{
	#asm
	MOVE.L	D0,-(SP)	;dataPtr
	MOVE.W	D1,-(SP)	;dataLen
	MOVE.L	D2,A0		;get cell into A0
	MOVE.L	(A0),-(SP)	;dereference and push
	MOVE.L	D3,-(SP)	;lHandle
	MOVE.W	#12,-(SP)	;lAddToCell
	_Pack0			;Invoke List Manager
	#endasm
	}

LClrCell(theCell,lHandle)
	Cell *		theCell;
	ListHandle	lHandle;
{
	#asm
	MOVE.L	D0,A0		;get cell into A0
	MOVE.L	(A0),-(SP)	;dereference and push
	MOVE.L	D1,-(SP)	;lHandle
	MOVE.W	#28,-(SP)	;lClrCell
	_Pack0			;Invoke List Manager
	#endasm
	}

LGetCell(dataPtr,dataLen,theCell,lHandle)
	Ptr		dataPtr;
	short *		dataLen;
	Cell *		theCell;
	ListHandle	lHandle;
{
	#asm
	MOVE.L	D0,-(SP)	;dataPtr
	MOVE.L	D1,-(SP)	;dataLen *
	MOVE.L	D2,A0		;get cell into A0
	MOVE.L	(A0),-(SP)	;dereference and push
	MOVE.L	D3,-(SP)	;lHandle
	MOVE.W	#56,-(SP)	;lGetCell
	_Pack0			;Invoke List Manager
	#endasm
	}

LSetCell(dataPtr,dataLen,theCell,lHandle)
	Ptr		dataPtr;
	short		dataLen;
	Cell *		theCell;
	ListHandle	lHandle;
{
	#asm
	MOVE.L	D0,-(SP)	;dataPtr
	MOVE.W	D1,-(SP)	;dataLen
	MOVE.L	D2,A0		;get cell into A0
	MOVE.L	(A0),-(SP)	;dereference and push
	MOVE.L	D3,-(SP)	;lHandle
	MOVE.W	#88,-(SP)	;lSetCell
	_Pack0			;Invoke List Manager
	#endasm
	}

LCellSize(cSize,lHandle)
	Point *		cSize;
	ListHandle	lHandle;
{
	#asm
	MOVE.L	D0,A0		;get cSize * into A0
	MOVE.L	(A0),-(SP)	;dereference and push
	MOVE.L	D1,-(SP)	;lHandle
	MOVE.W	#20,-(SP)	;lCellSize
	_Pack0			;Invoke List Manager
	#endasm
	}

char LGetSelect(next,theCell,lHandle)
	char		next;
	Cell *		theCell;
	ListHandle	lHandle;
{
	#asm
	CLR.W	-(SP)		;return code
	TST.B	D0		;Test
	SNE	D0		;Set
	EXT.W	D0		;Extend
	MOVE.W	D0,-(SP)	;next
	MOVE.L	D1,-(SP)	;theCell *
	MOVE.L	D2,-(SP)	;lHandle
	MOVE.W	#60,-(SP)	;lGetSelect
	_Pack0			;Invoke List Manager
	MOVE.W	(SP)+,D0	;Returned Boolean
	TST.W	D0		;Test
	SNE	D0		;Set
	EXT.W	D0		;Extend
	#endasm
	}

LSetSelect(setIt,theCell,lHandle)
	char		setIt;
	Cell *		theCell;
	ListHandle	lHandle;
{
	#asm
	TST.B	D0		;Test
	SNE	D0		;Set
	EXT.W	D0		;Extend
	MOVE.W	D0,-(SP)	;setIt
	MOVE.L	D1,A0		;get into a0
	MOVE.L	(A0),-(SP)	;theCell
	MOVE.L	D2,-(SP)	;lHandle
	MOVE.W	#92,-(SP)	;lSetSelect
	_Pack0			;Invoke List Manager
	#endasm
	}

char LClick(pt,modifiers,lHandle)
	Point *		pt;
	short		modifiers;
	ListHandle	lHandle;
{
	#asm
	CLR.W	-(SP)		;return code
	MOVE.L	D0,A0		;get into A0
	MOVE.L	(A0),-(SP)	;pt
	MOVE.W	D1,-(SP)	;modifiers
	MOVE.L	D2,-(SP)	;lHandle
	MOVE.W	#24,-(SP)	;lClick
	_Pack0			;Invoke List Manager
	MOVE.W	(SP)+,D0	;Returned Boolean
	TST.W	D0		;Test
	SNE	D0		;Set
	EXT.W	D0		;Extend
	#endasm
	}

Point LLastClick(lHandle)
	ListHandle	lHandle;
{
	#asm
	CLR.L	-(SP)		;return code
	MOVE.L	D0,-(SP)	;lHandle
	MOVE.W	#64,-(SP)	;lLastClick
	_Pack0			;Invoke List Manager
	MOVE.L	(SP)+,D0	;Returned Point
	#endasm
	}

LFind(offset,len,theCell,lHandle)
	short *		offset;
	short *		len;
	Cell *		theCell;
	ListHandle	lHandle;
{
	#asm
	MOVE.L	D0,-(SP)	;offset *
	MOVE.L	D1,-(SP)	;len *
	MOVE.L	D2,A0		;get into A0
	MOVE.L	(A0),-(SP)	;theCell
	MOVE.L	D3,-(SP)	;lHandle
	MOVE.W	#52,-(SP)	;lFind
	_Pack0			;Invoke List Manager
	#endasm
	}

char LNextCell(hNext,vNext,theCell,lHandle)
	char		hNext;
	char		vNext;
	Cell *		theCell;
	ListHandle	lHandle;
{
	#asm
	CLR.W	-(SP)		;space for return
	TST.B	D0		;Test
	SNE	D0		;Set
	EXT.W	D0		;Extend
	MOVE.W	D0,-(SP)	;hNext
	TST.B	D1		;Test
	SNE	D1		;Set
	EXT.W	D1		;Extend
	MOVE.W	D1,-(SP)	;vNext
	MOVE.L	D2,-(SP)	;theCell *
	MOVE.L	D3,-(SP)	;lHandle
	MOVE.W	#72,-(SP)	;lNextCell
	_Pack0			;Invoke List Manager
	MOVE.W	(SP)+,D0	;returned char
	TST.W	D0		;Test
	SNE	D0		;Set
	EXT.W	D0		;Extend
	#endasm
	}

LRect(cellRect,theCell,lHandle)
	Rect *		cellRect;
	Cell *		theCell;
	ListHandle	lHandle;
{
	#asm
	MOVE.L	D0,-(SP)	;cellRect *
	MOVE.L	D1,A0		;get into A0
	MOVE.L	(A0),-(SP)	;theCell
	MOVE.L	D2,-(SP)	;lHandle
	MOVE.W	#76,-(SP)	;lRect
	_Pack0			;Invoke List Manager
	#endasm
	}

char LSearch(dataPtr,dataLen,searchProc,theCell,lHandle)
	Ptr		dataPtr;
	short		dataLen;
	Ptr		searchProc;
	Cell *		theCell;
	ListHandle	lHandle;
{
	#asm
	CLR.W	-(SP)		;space for return
	MOVE.L	D0,-(SP)	;dataPtr
	MOVE.W	D1,-(SP)	;dataLen
	MOVE.L	D2,-(SP)	;searchProc
	MOVE.L	D3,-(SP)	;theCell *
	MOVE.L	D4,-(SP)	;lHandle
	MOVE.W	#84,-(SP)	;lSearch
	_Pack0			;Invoke List Manager
	MOVE.W	(SP)+,D0	;returned char
	TST.W	D0		;Test
	SNE	D0		;Set
	EXT.W	D0		;Extend
	#endasm
	}

LSize(listWidth,listHeight,lHandle)
	short		listWidth;
	short		listHeight;
	ListHandle	lHandle;
{
	#asm
	MOVE.W	D0,-(SP)	;listWidth
	MOVE.W	D1,-(SP)	;listHeight
	MOVE.L	D2,-(SP)	;lHandle
	MOVE.W	#96,-(SP)	;lSize
	_Pack0			;Invoke List Manager
	#endasm
	}

LDraw(theCell,lHandle)
	Cell *		theCell;
	ListHandle	lHandle;
{
	#asm
	MOVE.L	D0,A0		;get into A0
	MOVE.L	(A0),-(SP)	;theCell
	MOVE.L	D1,-(SP)	;lHandle
	MOVE.W	#48,-(SP)	;lDraw
	_Pack0			;Invoke List Manager
	#endasm
	}

LDoDraw(drawIt,lHandle)
	char		drawIt;
	ListHandle	lHandle;
{
	#asm
	TST.B	D0		;Test
	SNE	D0		;Set
	EXT.W	D0		;Extend
	MOVE.W	D0,-(SP)	;drawIt
	MOVE.L	D1,-(SP)	;lHandle
	MOVE.W	#44,-(SP)	;lDoDraw
	_Pack0			;Invoke List Manager
	#endasm
	}

LScroll(dCols,dRows,lHandle)
	short		dCols;
	short		dRows;
	ListHandle	lHandle;
{
	#asm
	MOVE.W	D0,-(SP)	;dCols
	MOVE.W	D1,-(SP)	;dRows
	MOVE.L	D2,-(SP)	;lHandle
	MOVE.W	#80,-(SP)	;lScroll
	_Pack0			;Invoke List Manager
	#endasm
	}

LAutoScroll(lHandle)
	ListHandle	lHandle;
{
	#asm
	MOVE.L	D0,-(SP)	;lHandle
	MOVE.W	#16,-(SP)	;lAutoScroll
	_Pack0			;Invoke List Manager
	#endasm
	}

LUpdate(theRgn,lHandle)
	RgnHandle	theRgn;
	ListHandle	lHandle;
{
	#asm
	MOVE.L	D0,-(SP)	;theRgn
	MOVE.L	D1,-(SP)	;lHandle
	MOVE.W	#100,-(SP)	;lUpdate
	_Pack0			;Invoke List Manager
	#endasm
	}

LActivate(act,lHandle)
	char		act;
	ListHandle	lHandle;
{
	#asm
	TST.B	D0		;Test
	SNE	D0		;Set
	EXT.W	D0		;Extend
	MOVE.W	D0,-(SP)	;act
	MOVE.L	D1,-(SP)	;lHandle
	MOVE.W	#0,-(SP)	;lActivate
	_Pack0			;Invoke List Manager
	#endasm
	}

short SearchGEProc(aPtr,bPtr,aLen,bLen)
	char *		aPtr;
	char *		bPtr;
	short		aLen;
	short		bLen;
{
	#asm
;	CLR.W	-(SP)		;16 bit result
;	MOVE.L	D0,-(SP)	;aPtr
;	MOVE.L	D1,-(SP)	;bPtr
;	MOVE.W	D2,-(SP)	;aLen
;	MOVE.W	D3,-(SP)	;bLen

	MOVE.L	A0,-(SP)	;Save A0
	LEA	myret,A0	;Get Address
	MOVE.L	4(SP),(A0)	;return address
	MOVE.L	(SP)+,A0	;restore A0
	ADDQ.L	#4,SP		;Throw away return address
	MOVE.W	#10,-(SP)	;selector
	DC.W	$A9ED		;Invoke Package 6
	MOVE.L	D0,-(SP)	;Save D0
	NEG.W	4(SP)		;Negate the return (a<->b)
	MOVE.W	4(SP),D0	;Get return Code
	BMI.S	@2		;Minus, return zero
	BRA.S	@1		;Otherwise return unaltered
@2:	CLR.W	4(SP)		;Clear return code and return
@1:	MOVE.L	(SP)+,D0	;Restore D0
	MOVE.L	myret,-(SP)	;Return Address
	RTS
myret:	DC.L	0		;Space to store return
	#endasm
	}

char LSearchGE(dataPtr,dataLen,searchProc,theCell,lHandle)
	Ptr		dataPtr;
	short		dataLen;
	Ptr		searchProc;
	Cell *		theCell;
	ListHandle	lHandle;
{
	if (!searchProc) searchProc=(Ptr) SearchGEProc;
	return LSearch(dataPtr,dataLen,searchProc,theCell,lHandle);
	}

char LSearchColGE(dataPtr,dataLen,theCell,lHandle)
	Ptr		dataPtr;
	short		dataLen;
	Cell *		theCell;
	ListHandle	lHandle;
{
	short		lastrow;
	short		offset;
	short		len;
	short		rc;
	Ptr		data;
	Handle		datahand;
	
	lastrow=(*lHandle)->dataBounds.bottom;
	for (;(theCell->v)<lastrow;(theCell->v)++) {
		LFind(&offset,&len,theCell,lHandle);
		datahand=(*lHandle)->cells;
		HLock(datahand);
		data=*datahand;
		data+=offset;
		rc=IUMagString(data,dataPtr,len,dataLen);
		HUnlock(datahand);
		if (rc>=0) return TRUE;
		}
	return FALSE;
	}

LAddCell(dataPtr,dataLen,theCell,lHandle)
	Ptr		dataPtr;
	short		dataLen;
	Cell *		theCell;
	ListHandle	lHandle;
{
	LSearchColGE(dataPtr,dataLen,theCell,lHandle);
	LAddRow(1,theCell->v,lHandle);
	LSetCell(dataPtr,dataLen,theCell,lHandle);
	}
