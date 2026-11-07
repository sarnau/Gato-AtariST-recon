/*
 * quickdraw.c - QuickDraw-like ports, rectangles, pens, lines, fills and text
 *
 * Reconstructed from GATO.PRG with Ghidra. Function bodies retain the
 * decompiler's control flow and the project's hand-applied names, types,
 * local names, comments, call fixups, and switch overrides. Functions are
 * in the original's address order. See ../../README.md.
 */

#include "gato.h"

/* Ghidra address 0x00010954: set_port_clip */
/* vs_clip to the current port's clip rect */

void set_port_clip(void)

{
  short pxyarray [4];
  GrafPort *port;
  
  port = qd->thePort;
  pxyarray[0] = (port->clipRect).left;
  pxyarray[1] = (port->clipRect).top;
  pxyarray[2] = (port->clipRect).right;
  pxyarray[3] = (port->clipRect).bottom;
  vs_clip(vdi_handle,1,pxyarray);
}

/* Ghidra address 0x0001099a: SetPort */
/* Make port current and apply its clip rect */

void SetPort(GrafPort *port)

{
  qd->thePort = port;
  set_port_clip();
}

/* Ghidra address 0x000109b0: GetPort */
void GetPort(GrafPort **port)

{
  *port = qd->thePort;
}

/* Ghidra address 0x000109c6: GlobalToLocal */
/* Point minus the current port's origin */

void GlobalToLocal(Point *pt)

{
  GrafPort *port;
  
  port = qd->thePort;
  pt->h = pt->h - (port->portRect).left;
  pt->v = pt->v - (port->portRect).top;
}

/* Ghidra address 0x00010a3a: SetRect */
/* SetRect(r, left, top, right, bottom); Rect is {top, left, bottom, right} */

void SetRect(Rect *r,int left,int top,int right,int bottom)

{
  r->left = left;
  r->top = top;
  r->right = right;
  r->bottom = bottom;
}

/* Ghidra address 0x00010a64: InsetRect */
void InsetRect(Rect *r,int dh,int dv)

{
  r->top = (short)dv + r->top;
  r->bottom = r->bottom - (short)dv;
  r->left = (short)dh + r->left;
  r->right = r->right - (short)dh;
}

/* Ghidra address 0x00010aa4: OffsetRect */
void OffsetRect(Rect *r,int dh,int dv)

{
  r->top = (short)dv + r->top;
  r->bottom = (short)dv + r->bottom;
  r->left = (short)dh + r->left;
  r->right = (short)dh + r->right;
}

/* Ghidra address 0x00010ae4: PtInRect */
bool PtInRect(Point *pt,Rect *r)

{
  if ((r->left <= pt->h) && (pt->h <= r->right)) {
    if ((r->top <= pt->v) && (pt->v <= r->bottom)) {
      return true;
    }
  }
  return false;
}

/* Ghidra address 0x00010b2e: EraseRect */
void EraseRect(Rect *r)

{
  short pxyarray [4];
  GrafPort *port;
  
  port = qd->thePort;
  pxyarray[0] = (port->portRect).left + r->left;
  pxyarray[1] = (port->portRect).top + r->top;
  pxyarray[2] = (port->portRect).left + r->right;
  pxyarray[3] = (port->portRect).top + r->bottom;
  vswr_mode(vdi_handle,MD_REPLACE);
  vsf_color(vdi_handle,COLOR_BLACK);
  HideCursor();
  vr_recfl(vdi_handle,pxyarray);
  ShowCursor();
}

/* Ghidra address 0x00010bc2: InvertRect */
/* XOR fill */

void InvertRect(Rect *r)

{
  short pxyarray [4];
  GrafPort *port;
  
  port = qd->thePort;
  pxyarray[0] = (port->portRect).left + r->left;
  pxyarray[1] = (port->portRect).top + r->top;
  pxyarray[2] = (port->portRect).left + r->right;
  pxyarray[3] = (port->portRect).top + r->bottom;
  vswr_mode(vdi_handle,MD_XOR);
  HideCursor();
  vr_recfl(vdi_handle,pxyarray);
  ShowCursor();
}

/* Ghidra address 0x00010c42: FillRect */
/* Fill with the current fill colour; the 8-byte pattern argument is copied but not used */

void FillRect(Rect *r,uchar *pat)

{
  short i;
  uchar buf [8];
  short pxyarray [4];
  uchar *bp;
  GrafPort *port;
  
  i = 7;
  bp = buf;
  do {
    *bp = *pat;
    i = i + -1;
    pat = pat + 1;
    bp = bp + 1;
  } while (i != -1);
  port = qd->thePort;
  pxyarray[0] = (port->portRect).left + r->left;
  pxyarray[1] = (port->portRect).top + r->top;
  pxyarray[2] = (port->portRect).left + r->right;
  pxyarray[3] = (port->portRect).top + r->bottom;
  HideCursor();
  vr_recfl(vdi_handle,pxyarray);
  ShowCursor();
}

/* Ghidra address 0x00010cbc: set_write_mode */
void set_write_mode(VDI_WRMODE mode)

{
  vswr_mode(vdi_handle,mode);
}

/* Ghidra address 0x00010cda: set_line_width */
void set_line_width(int width)

{
  vsl_width(vdi_handle,width);
}

/* Ghidra address 0x00010cf8: LineTo */
void LineTo(int h,int v)

{
  short pxyarray [4];
  GrafPort *port;
  
  port = qd->thePort;
  pxyarray[0] = (port->portRect).left + (port->pnLoc).h;
  pxyarray[1] = (port->portRect).top + (port->pnLoc).v;
  pxyarray[2] = (port->portRect).left + (short)h;
  pxyarray[3] = (port->portRect).top + (short)v;
  HideCursor();
  v_pline(vdi_handle,2,pxyarray);
  ShowCursor();
  port = qd->thePort;
  (port->pnLoc).h = h;
  (port->pnLoc).v = v;
}

/* Ghidra address 0x00010d84: MoveTo */
void MoveTo(int h,int v)

{
  GrafPort *port;
  
  port = qd->thePort;
  (port->pnLoc).h = h;
  (port->pnLoc).v = v;
}

/* Ghidra address 0x00010da6: Line */
/* Relative LineTo */

void Line(int dh,int dv)

{
  LineTo(dh + (qd->thePort->pnLoc).h,dv + (qd->thePort->pnLoc).v);
}

/* Ghidra address 0x00010e12: set_fill_color */
void set_fill_color(GameColor color)

{
  vsf_color(vdi_handle,color);
}

/* Ghidra address 0x00010e30: set_line_color */
void set_line_color(GameColor color)

{
  vsl_color(vdi_handle,color);
}

/* Ghidra address 0x000119fe: DrawString */
/* v_gtext at the pen position */

void DrawString(char *s)

{
  GrafPort *port;
  
  HideCursor();
  port = qd->thePort;
  v_gtext(vdi_handle,(port->pnLoc).h + (port->portRect).left,
          (port->pnLoc).v + (port->portRect).top,s);
  ShowCursor();
}

/* Ghidra address 0x00011a50: DrawChar */
void DrawChar(char c)

{
  short right_delta;
  short left_delta;
  short cell_width;
  Point pt;
  char str [2];
  GrafPort *port;
  
  HideCursor();
  str[0] = c;
  str[1] = 0;
  vqt_width(vdi_handle,c,&cell_width,&left_delta,&right_delta);
  GetPen(&pt);
  MoveTo(cell_width + pt.h,pt.v);
  port = qd->thePort;
  v_gtext(vdi_handle,(port->pnLoc).h + (port->portRect).left,
          (port->pnLoc).v + (port->portRect).top,str);
  MoveTo(cell_width + pt.h,pt.v);
  ShowCursor();
}

/* Ghidra address 0x00011b16: GetPen */
void GetPen(Point *pt)

{
  GrafPort *port;
  
  port = qd->thePort;
  pt->h = (port->pnLoc).h;
  pt->v = (port->pnLoc).v;
}

/* Ghidra address 0x000121f4: NewPort */
/* Allocate a 0x76-byte port with the given rect as port and clip rect, register it in 0x1BA2C */

GrafPort * NewPort(int id,Rect *bounds)

{
  static int port_count; /* 000299f2 */
  static GrafPort *port_list[8]; /* 0002ba2c */
  GrafPort *port;
  
  port = (GrafPort *)malloc(sizeof(GrafPort));
  port_list[port_count] = port;
  port_count = port_count + 1;
  (port->portRect).top = bounds->top;
  (port->portRect).left = bounds->left;
  (port->portRect).right = bounds->right;
  (port->portRect).bottom = bounds->bottom;
  (port->clipRect).top = bounds->top;
  (port->clipRect).left = bounds->left;
  (port->clipRect).right = bounds->right;
  (port->clipRect).bottom = bounds->bottom;
  return port;
}

/* Ghidra address 0x000122b6: draw_string_at_pen */
void draw_string_at_pen(char *s)

{
  DrawString(s);
}

/* Ghidra address 0x000122ca: SetPt */
/* SetPt(pt, h, v); Point is {v, h} */

void SetPt(Point *pt,int h,int v)

{
  pt->h = h;
  pt->v = v;
}

/* Known single-RTS functions not created as Ghidra Function objects. */
void unused_empty_1(void) { } /* 0x000119f6 */
void unused_empty_2(void) { } /* 0x00012266 */
void unused_empty_3(void) { } /* 0x0001226e */
void unused_empty_4(void) { } /* 0x00012276 */
void unused_empty_5(void) { } /* 0x0001227e */
