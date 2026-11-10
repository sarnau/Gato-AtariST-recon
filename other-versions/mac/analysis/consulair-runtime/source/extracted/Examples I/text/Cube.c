/* Cube.c
	Demo by Mike Schuster, 1984

How to make it:
	compile 	cube.c		(makes "cube.rel")
	link		cube.link	(makes "cube")
	rmaker		cube.r		(makes "cube file")
	deskmaker	cube.desk	(updates "cube")
	
	try it out before quitting deskmaker.

How to work it:
	click (or press) on the lower right icon to scramble the cube.
	click (or press) on the lower left icon to solve the cube.
	click on and drag any face of the cube to a new (valid) position.
	hold down the command key while dragging to rotate the whole cube.
	use copy and paste commands to save and restore a cube state.

How to install it:
	use font/da mover to open "cube" and move it into your system file.
	be sure that "cube file" is always on your boot disk!
*/

#Options R=4 F=6400

#define Nil 0
#define False 0
#define True 1

#include "CubeMacDefs.h"
#include "Device.h"
#include "Events.h"
#include "OSio.h"
#include "QuickDraw.h"
#include "Window.h"

#define cubeSizeH 8
#define cubeSizeHQ 12
#define cubeSize 16

#define Up 0
#define Left 1
#define Down 2
#define Right 3
#define Front 4
#define Back 5

#define UpCube 0
#define FrontCube 1
#define RightCube 2

struct _FR
	{
	char savestate[9];
	char state[9];
	char oldstate[9];
	long side;
	};

#define Face struct _FR
typedef Face *FacePtr;

struct
	{
	RgnHandle cubies[3];
	RgnHandle facies[3];
	Face faces[6];
	Handle restore;
	Handle saverestore;
	} cube;

Rect bounds = {100, 100, 100 + cubeSize*9, 100 + cubeSize*8};
Rect contents = {0, 0, cubeSize*9, cubeSize*8};

long patterns[] =
	{0xAA55AA55, 0xAA55AA55,
	 0xB130031B, 0xD8C00C8D,
	 0x11224488, 0x11224488,
	 0x88228822, 0x88228822,
	 0x80000800, 0x80000800,
	 0x00000000, 0x00000000};

#define Side(u,l,d,r) (((u)<<24)+((l)<<16)+((d)<<8)+(r))

char identityTable[] = {Up, Left, Down, Right, Front, Back};
char turnTable[] = {Right, Up, Left, Down};
char antiTurnTable[] = {Left, Down, Right, Up};
char acrossTable[] = {Down, Right, Up, Left, Back, Front};

char sideTable[] = {2, 1, 0, 0, 3, 6, 6, 7, 8, 8, 5, 2};
char centerTable[] = {1, 4, 7, 3, 4, 5, 7, 4, 1, 5, 4, 3};

char cubeToFace[] = {Up, Front, Right, 0};

char centerFace[] = {Up, Up, Front, Front, Right, Right};
char centerRef[] = {Right, Left, Up, Down, Front, Back};

char rollCube1[] = {0, 14, 13, 15, 0, 16, 12, 17, 0};
char rollCube2[] = {0,  7,  8,  6, 0,  1,  9,  0, 0};
char rollCube3[] = {0,  2, 11,  3, 0,  4, 10,  5, 0};

char rollFace1[] =
	{ 0,  0,  0,  0,  0,  0,  0,  0,  0,  // U U
	  2, 14,  7,  2, 14,  7,  2, 14,  7,  // U F
	 11, 11, 11, 13, 13, 13,  8,  8,  8,  // U R
	  3, 15,  6,  3, 15,  6,  3, 15,  6,  // F U
	  0,  0,  0,  0,  0,  0,  0,  0,  0,  // F F
	  1,  1,  1, 16, 16, 16,  4,  4,  4,  // F R
	  9, 12, 10,  9, 12, 10,  9, 12, 10,  // R U
	  0,  0,  0, 17, 17, 17,  5,  5,  5,  // R F
	  0,  0,  0,  0,  0,  0,  0,  0,  0}; // R R

short drawTable[] =
	{cubeSize*4, cubeSize*2, cubeSize, cubeSizeH,
	 -cubeSize*4, -cubeSize, -cubeSize, -cubeSize*3 - cubeSizeH,
	 cubeSize*2, cubeSize*3, cubeSize, cubeSizeH, 
	 -cubeSize*3, -cubeSizeH, -cubeSize*2, -cubeSize*6,
	 cubeSize*4, cubeSize*4, cubeSize, -cubeSizeH,
	 -cubeSize*3, cubeSize*2 + cubeSizeH, -cubeSize*4, -cubeSize*7};

PicHandle cleanPic;
PicHandle dirtyPic;
Handle cubeState;

Rect cleanRect = {111, 8, 136, 33};
Rect dirtyRect = {111, 95, 136, 120};

#define RSRCFILE "\011Cube File"
int rsrcFile;

main()
	{
	}

int Open(pb, dce)
	CntrlParam *pb;
	DCEntry *dce;
	{
	WindowPtr window;
	GrafPtr port;
	
	if (!dce->dCtlWindow)
	   {
		if (!(window = (WindowPtr) NewPtr(sizeof(WindowRecord))))
		   return -1;
		if (!(cube.restore = (Handle) NewHandle(0)))
		   return -1;
		if (!(cube.saverestore = (Handle) NewHandle(0)))
			return -1;
		if ((rsrcFile = OpenResFile(RSRCFILE)) <= 0)
			return -1;
			
		window = NewWindow
		   (window, &bounds, "\004Cube", False, rDocProc, -1, True, 0);
		((WindowPeek) window)->windowKind = dce->dCtlRefNum;
		dce->dCtlWindow = (Ptr) window;
		
		cleanPic = (PicHandle) GetResource('PICT', 128);
		dirtyPic = (PicHandle) GetResource('PICT', 129);
		cubeState = (Handle) GetResource('CUBE', 128);
		}

	GetPort(&port);
	SetPort((GrafPtr) dce->dCtlWindow);
	initCube();
	loadCube();
	SetPort(port);

	return 0;
	}

int Close(pb, dce)
	CntrlParam *pb;
	DCEntry *dce;
	{
	WindowPtr window;

	if (dce->dCtlWindow)
	   {
		window = FrontWindow();
		while (window && window != (WindowPtr) dce->dCtlWindow)
			window = (WindowPtr) ((WindowPeek) window)->nextWindow;
		if (window)
		   DisposeWindow(window);
		dce->dCtlWindow = Nil;
		
		if (cleanPic)
			ReleaseResource((Handle) cleanPic);
		if (dirtyPic)
			ReleaseResource((Handle) dirtyPic);
		unLoadCube();
		
		DisposHandle(cube.restore);
		DisposHandle(cube.saverestore);
		CloseResFile(rsrcFile);
		}

	return 0;
	}

Prime(pb, dce)
	CntrlParam *pb;
	DCEntry *dce;
   {
	}

Status(pb, dce)
	CntrlParam *pb;
	DCEntry *dce;
	{
	}

Control(pb, dce)
	CntrlParam *pb;
	DCEntry *dce;
   {
	GrafPtr port;
	
	if (pb->CSCode < 0)
		Close(pb, dce);

	if (dce->dCtlWindow)
	   {
		GetPort(&port);
		SetPort((GrafPtr) dce->dCtlWindow);
		switch (pb->CSCode)
			{
			case accEvent:
				handleEvent((EventRecord *) pb->csp.event));
				break;
			
			case accCut:
			case accCopy:
				copyCube();
				break;
				
			case accPaste:
			   pasteCube();
				break;
			}
		SetPort(port);
		}
	}

loadCube()
	{
	short i;
	long l;
	char *p;

	if (cubeState)
		{
		LoadResource(cubeState);
		HLock(cubeState);
		l = GetHandleSize(cubeState);
		p = *cubeState;
		PtrToXHand(p + 54, cube.restore, l - 54);
		for (i = 0; i <= 5; i++)
		   {
			strncpy(cube.faces[i].state, p, 9);
			p += 9;
			}
		HUnlock(cubeState);
		}
	else
		{
		for (i = 0; i <= 5; i++)
	   	strnfill(cube.faces[i].state, i, 9);
		}
	updateCube();
	copyCube();
	}

unLoadCube()
	{
	short i;
	char *p;
	
	if (cubeState)
		{
		LoadResource(cubeState);
		HLock(cubeState);
		SetHandleSize(cubeState, 54);
		p = *cubeState;
		for (i = 0; i <= 5; i++)
			{
			strncpy(p, cube.faces[i].state, 9);
			p += 9;
			}
		HandAndHand(cube.restore, cubeState);
		ChangedResData(cubeState);
		WriteResource(cubeState);
		UpdateResFile(HomeResFile(cubeState));
		HUnlock(cubeState);
		ReleaseResource(cubeState);
		}
	}

RgnHandle initRgn(h0, v0, a, b, c, d)
	short h0;
	short v0;
	short a;
	short b;
	short c;
	short d;
	{
	RgnHandle rgn;
	
	OpenRgn();
	MoveTo(h0, v0);
	Line(a, b);
	Line(c, d);
	Line(-a, -b);
	Line(-c, -d);
	CloseRgn(rgn = NewRgn());
	return rgn;
	}

initCube()
	{
	cube.faces[Up].side = Side(Back, Left, Front, Right);
	cube.faces[Left].side = Side(Up, Back, Down, Front);
	cube.faces[Down].side = Side(Front, Left, Back, Right);
	cube.faces[Right].side = Side(Up, Front, Down, Back);
	cube.faces[Front].side = Side(Up, Left, Down, Right);
	cube.faces[Back].side = Side(Up, Right, Down, Left);

	cube.cubies[UpCube] = 
	   initRgn(0, 0, cubeSize, -cubeSizeH, -cubeSize, -cubeSizeH);
	cube.cubies[FrontCube] =
		initRgn(0, 0, -cubeSize, -cubeSizeH, 0, cubeSize);
	cube.cubies[RightCube] = 
		initRgn(0, 0, cubeSize, -cubeSizeH, 0, cubeSize);
	cube.facies[UpCube] =
		initRgn(cubeSize*4, cubeSize*4, 
		   cubeSize*3, -cubeSize-cubeSizeH, -cubeSize*3, -cubeSize-cubeSizeH);
	cube.facies[FrontCube] =
		initRgn(cubeSize*4, cubeSize*4,
			-cubeSize*3, -cubeSize-cubeSizeH, 0, cubeSize*3);
	cube.facies[RightCube] =
		initRgn(cubeSize*4, cubeSize*4,
			cubeSize*3, -cubeSize-cubeSizeH, 0, cubeSize*3);
	}
	
handleEvent(event)
   EventRecord *event;
	{
	switch (event->what)
	   {
		case mouseDown:
			mouseEvent(event);
			break;

		case updateEvt:
			updateEvent(event);
			break;
		}
	}

mouseEvent(event)
   EventRecord *event;
	{
	Point p1;
	Point p2;
	short i;
	short j;
	
	p1.l = event->where.l;
	GlobalToLocal(&p1);
	i = 0;
	while (i < 3 && !ptInRgn(p1.l, cube.facies[i]))
		i++;

	if (i >= 3)
	   {
		if (ptInRect(p1.l, &cleanRect))
		   solveCube(event->modifiers & cmdKey);
		else if (ptInRect(p1.l, &dirtyRect))
			scrambleCube(event->modifiers & cmdKey);
		}
	else
		{
		do GetMouse(&p2);
		while (StillDown());
		j = 0;
		while (j < 3 && !ptInRgn(p2.l, cube.facies[j]))
	   	j++;
	
		if (i != j && j < 3)
			{
			if (event->modifiers & cmdKey)
				rollCube(i, j);
			else
				rollFace(p1.l, i, j);
			}
		}
	}

rollCube(face1, face2)
	short face1;
	short face2;
	{
	short i = face1 * 3 + face2;
	
	operate(rollCube1[i]);
	operate(rollCube2[i]);
	operate(rollCube3[i]);
	reDrawCube(False);
	if (pristineCube(False))
		SetHandleSize(cube.restore, 0);
	}

rollFace(p, face1, face2)
	long p;
	short face1;
	short face2;
	{
	operate(rollFace1[face1*27 + face2*9 + findSide(p, face1)]);
	reDrawCube(False);
	if (pristineCube(True))
		SetHandleSize(cube.restore, 0);
	}

updateEvent(event)
   EventRecord *event;
	{
	BeginUpdate((GrafPtr) event->message);
	drawCube(True);
	drawFrame();
	if (cleanPic)
	   {
		LoadResource(cleanPic);
	   DrawPicture(cleanPic, &cleanRect);
		}
	if (dirtyPic)
		{
		LoadResource(dirtyPic);
	   DrawPicture(dirtyPic, &dirtyRect);
		}
	EndUpdate((GrafPtr) event->message);
	}

drawFrame()
   {
	short i;
	
	MoveTo(cubeSize*4, cubeSize*7);
	for (i = 4; i; i--)
		{
		Line(0, -cubeSize*3);
		Line(cubeSize*3, -cubeSize - cubeSizeH);
		Move(-cubeSize*4, cubeSize*4);
		}
	
	MoveTo(cubeSize*4, cubeSize*7);
	for (i = 4; i; i--)
	   {
		Line(0, -cubeSize*3);
		Line(-cubeSize*3, -cubeSize - cubeSizeH);
		Move(cubeSize*4, cubeSize*4);
		}
	
	MoveTo(cubeSize, cubeSize*5 + cubeSizeH);
	for (i = 3; i; i--)
	   {
		Line(cubeSize*3, cubeSize + cubeSizeH);
		Line(cubeSize*3, -cubeSize - cubeSizeH);
		Move(-cubeSize*6, -cubeSize);
		}
	}

int findSide(p, side)
	long p;
	char side;
	{
	short *table;
	short i;
	short j;
	short k;
	RgnHandle r;

	table = &drawTable[side * 8];
	r = cube.cubies[side];
	OffsetRgn(r, table[0], table[1]);
	k = 0;
	for (i = 0; i <= 2; i++)
		{
		for (j = 0; j <= 2; j++)
			{
			if (!k && ptInRgn(p, r))
				k = i * 3 + j;
			OffsetRgn(r, table[2], table[3]);
			}
		OffsetRgn(r, table[4], table[5]);
		}
	OffsetRgn(r, table[6], table[7]);
	return k;
	}

drawSide(force, side)
	short force;
	char side;
	{
	short *table;
	short i;
	short j;
	RgnHandle r;
	char *p;
	char *q;
	
	table = &drawTable[side * 8];
	r = cube.cubies[side];
	OffsetRgn(r, table[0], table[1]);
	p = cube.faces[cubeToFace[side]].state;
	q = cube.faces[cubeToFace[side]].oldstate;
	for (i = 0; i <= 2; i++)
		{
		for (j = 0; j <= 2; j++)
			{
			if (force || *p != *q)
			   {
				EraseRgn(r);
				FillRgn(r, &patterns[*p * 2]);
				}
			p++;
			q++;
			OffsetRgn(r, table[2], table[3]);
			}
		OffsetRgn(r, table[4], table[5]);
		}
	OffsetRgn(r, table[6], table[7]);
	}
	
drawCube(force)
	short force;
	{
	drawSide(force, UpCube);
	drawSide(force, FrontCube);
	drawSide(force, RightCube);
	}
	
updateCube()
	{
	short i;

	for (i = 0; i <= 5; i++)
		strncpy(cube.faces[i].oldstate, cube.faces[i].state, 9);
	}

reDrawCube(force)
	short force;
	{
	drawCube(force);
	drawFrame();
	updateCube();
	}

Handle handToHand(hand)
	Handle hand;
	{
	#asm
	move.l	d0,a0
	dc.w		$A9E1
	#endasm
	}

copyCube()
   {
	short i;

	for (i = 0; i <= 5; i++)
		strncpy(cube.faces[i].savestate, cube.faces[i].state, 9);
	DisposHandle(cube.saverestore);
	cube.saverestore = handToHand(cube.restore);
	}

pasteCube()
   {
	short i;

	for (i = 0; i <= 5; i++)
		strncpy(cube.faces[i].state, cube.faces[i].savestate, 9);
	DisposHandle(cube.restore);
	cube.restore = handToHand(cube.saverestore);
	reDrawCube(False);
	}

solveCube(quick)
	short quick;
	{
	short i;
	char *p;
	char *q;
	
	if (quick)
	   {
		for (i = 0; i <= 5; i++)
			strnfill(cube.faces[i].state, i, 9);
		reDrawCube(False);
		}
	else
		{
		HLock(cube.restore);
		p = *cube.restore;
		q = p + GetHandleSize(cube.restore);
		while (StillDown() && q > p)
			{
			Poperate((*--q) ^ 1);
			reDrawCube(False);
			}
		SetHandleSize(cube.restore, q - p);
		HUnlock(cube.restore);
		}
	if (pristineCube(True))
		SetHandleSize(cube.restore, 0);
	}

scrambleCube(quick)
	short quick;
   {
	short i;
	
	if (quick)
		{
		for (i = 0; i < 50; i++)
			operate(((unsigned short) Random()) % 18);
		reDrawCube(False);
		}
	else
		{
		while (StillDown())
			{
			operate(((unsigned short) Random()) % 18);
			reDrawCube(False);
			}
		}
	}

int pristineCube(talk)
	short talk;
	{
	short i;
	short j;
	short k;
	char *p;
	
	for (i = 0; i <= 5; i++)
	   {
		p = cube.faces[i].state;
		k = *p++;
		for (j = 1; j <= 8; j++)
			{
			if (*p++ != k)
				return False;
			}
		}
	if (talk)
		SysBeep(8);
	return True;
	}

operate(move)
	char move;
	{
	PtrAndHand(&move, cube.restore, 1);
	Poperate(move);
	}

Poperate(move)
	char move;
	{
	if (move < 12)
		turn(move >> 1, move & 1);
	else
		center(centerFace[move - 12], centerRef[move - 12]);
	}

center(face, ref)
   char face;
	char ref;
	{
	char state[12];
	short i;
	short get;
	char t;
	
	for (get = True; get >= False; get--)
	   {
		for (i = 0; i <= 3; i++)
	   	{
			getPut(get, centerTable, &state[i*3], face, ref);
			t = face;
			face = acrossTable[ref];
			ref = t;
			}
		t = face;
		face = acrossTable[ref];
		ref = t;
		}
	}

turn(face, dir)
   char face;
	char dir;
	{
	char state1[12];
	char state2[12];
	union {long l; char c[4]} side;
	char *table;
	short i;
	short j;
	short get;
	
	side.l = cube.faces[face].side;
	table = identityTable;
	for (get = True; get >= False; get--)
		{
		for (i = 0; i <= 3; i++)
	   	{
			j = table[i];
	   	getPut(get, sideTable, &state1[i*3], face, side.c[j]);
			getPut(get, sideTable, &state2[i*3], side.c[j], face);
			}
		table = (dir) ? antiTurnTable : turnTable;
		}
	}

getPut(get, table, s, face, ref)
	char get;
   char *table;
   char *s;
	char face;
	char ref;
	{
	union {long l; char c[4]} side;
	char *t;
	short i;
	short j;
	
	i = 0;
	side.l = cube.faces[face].side;
	while (side.c[i] != ref)
	   i++;
	
	i *= 3;
	t = cube.faces[face].state;
	for (j = 0; j <= 2; j++)
		{
		if (get)
			*s++ = t[table[i++]];
		else
			t[table[i++]] = *s++;
		}
	}

strnfill(s, c, n)
   char *s;
	char c;
	short n;
	{
	#asm
	move.l	d0,a0
	bra		@2
@1	move.b	d1,(a0)+
@2	dbra		d2,@1
	#endasm
	}

strncpy(s, t, n)
   char *s;
	char *t;
	short n;
	{
	#asm
	move.l	d0,a0
	move.l	d1,a1
	bra	@2
@1	move.b	(a1)+,(a0)+
@2 dbra		d2,@1
	#endasm
	}

ptInRgn(p, r)
   long p;
	RgnHandle r;
	{
	#asm
	clr.w		-(sp)
	move.l	d0,-(sp)
	move.l	d1,-(sp)
	dc.w		$A8E8
	clr.l		d0
	move.w	(sp)+,d0
	#endasm
	}

ptInRect(p, r)
   long p;
	Rect *r;
	{
	#asm
	clr.w		-(sp)
	move.l	d0,-(sp)
	move.l	d1,-(sp)
	dc.w		$A8AD
	clr.l		d0
	move.w	(sp)+,d0
	#endasm
	}
