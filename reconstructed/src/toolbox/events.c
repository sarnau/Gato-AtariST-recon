/*
 * events.c - Events, the mouse pointer and the tick counter
 *
 * Reconstructed from GATO.PRG with Ghidra. Function bodies retain the
 * decompiler's control flow and the project's hand-applied names, types,
 * local names, comments, call fixups, and switch overrides. Functions are
 * in the original's address order. See ../../README.md.
 */

#include "gato.h"

/* Ghidra address 0x000109f4: InitCursor */
/* Arrow cursor */

void InitCursor(void)

{
  graf_mouse(ARROW,0);
  cursor_state = CURSOR_ARROW;
}

/* Ghidra address 0x00010a0a: HideCursor */
void HideCursor(void)

{
  v_hide_c(vdi_handle);
}

/* Ghidra address 0x00010a22: ShowCursor */
void ShowCursor(void)

{
  v_show_c(vdi_handle,1);
}

/* Ghidra address 0x00010dd6: TickCount */
/* Pseudo-random number: the VBL counter _vbclock, read in supervisor mode (not XBIOS Random) */

int TickCount(void)

{
  void *stack;
  uint ticks;
  
  stack = (void *)gemdos(Super,(void *)0x0);
  ticks = _vbclock;
  gemdos(Super,stack);
  return (int)ticks;
}

#ifdef GATO_TIMED_DELAYS
/* Not in the original (see DELAY_LOOP in gato.h): waits as long as an empty for loop of count passes
   takes on an 8 MHz ST, 68 cycles a pass (cmpi.l, bge.b, addq.l and bra.b on the counter in memory)
   at 8.0107 MHz, but on the 200 Hz timer _hz200 instead of the CPU. Times are in half cycles: a 5 ms
   tick is 80,107 of them. Waiting for n ticks to pass, from wherever in a tick the call starts,
   takes n - 1/2 ticks on average, so the call waits for the time it should take plus half a tick,
   rounded to whole ticks, and carry keeps what it waited too long or too short (at most half a tick
   either way) for the next call. */
void delay_loop(long count)

{
  static long carry; /* not in the original */
  long total;
  long ticks;
  uint start;
  void *stack;

  total = count * 136 + carry + 80107;
  ticks = total / 80107;
  carry = total % 80107 - 40053;
  stack = (void *)gemdos(Super,(void *)0x0);
  start = _hz200;
  while ((long)(_hz200 - start) < ticks) {
  }
  gemdos(Super,stack);
}
#endif

/* Ghidra address 0x00012286: FindWindow */
/* Where is a point: 1 menu bar, 3 content */

WindowPart FindWindow(Point *where,GrafPort **window)

{
  WindowPart part;
  
  if (where->v < 11) {
    part = inMenuBar;
  }
  else {
    part = inContent;
  }
  return part;
}

/* Ghidra address 0x000123a6: GetNextEvent */
/* Fill an EventRecord and return true if an event was found: 1 mouse down, 3 key down (Crawcin
   value), 6 update; modifiers from graf_mkstate */

bool GetNextEvent(int mask,EventRecord *ev)

{
  int tmp;
  short kstate;
  short mstate;
  short my;
  short mx;
  
  ev->what = nullEvent;
  tmp = gemdos(Cconis);
  if (tmp != 0) {
    tmp = gemdos(Crawcin);
    ev->what = keyDown;
    ev->message = tmp;
    /* mx and my are read before graf_mkstate sets them, in the original too; nothing reads a key
       event's position */
    (ev->where).h = mx;
    (ev->where).v = my;
    tmp = TickCount();
    ev->when = tmp;
    graf_mkstate(&mx,&my,&mstate,&kstate);
    ev->modifiers = kstate;
  }
  graf_mkstate(&mx,&my,&mstate,&kstate);
  if (((mstate == 1) && (mouse_latch == MOUSE_RELEASED)) && (update_pending != UPDATE_REQUESTED)) {
    ev->what = mouseDown;
    (ev->where).h = mx;
    (ev->where).v = my;
    tmp = TickCount();
    ev->when = tmp;
    mouse_latch = MOUSE_HELD;
  }
  if (mstate == 0) {
    mouse_latch = MOUSE_RELEASED;
  }
  if (((my < 11) && (update_pending != UPDATE_REQUESTED)) && (mstate == 0)) {
    track_menu_bar(ev);
  }
  if (update_pending == UPDATE_REQUESTED) {
    ev->what = updateEvt;
    (ev->where).h = mx;
    (ev->where).v = my;
    tmp = TickCount();
    ev->when = tmp;
    update_pending = UPDATE_NONE;
  }
  if (ev->what == nullEvent) {
    return false;
  }
  return true;
}
