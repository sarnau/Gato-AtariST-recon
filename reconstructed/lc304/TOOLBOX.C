/* TOOLBOX.C - the toolbox files of src/, in the original's address order (prepare_lc304.py) */

#include <GATO.H>

/* Ghidra address 0x000101c8: open_vwork */
/* v_opnvwk on the AES physical handle; handle in 0x1A8F0 */

void open_vwork()

{
  static short work_in[11]; /* 0002ad36 */
  static short work_out[57]; /* 0002ad4c */
  int i;
  
  i = 0;
  while (i < 10) {
    work_in[i] = 1;
    i = i + 1;
  }
  work_in[10] = 2;
  vdi_handle = phys_handle;
  v_opnvwk(work_in,&vdi_handle,work_out);
}

/* Ghidra address 0x00010224: init_toolbox */
/* appl_init, graf_handle, open VDI workstation, allocate QuickDraw globals (0x1ADE0) and the screen
   port (0x1ADE4) */

void init_toolbox()

{
  static short gl_hchar; /* 0002a8e6 */
  static short gl_wbox; /* 0002a8e8 */
  static short gl_wchar; /* 0002a8ea */
  static short gl_hbox; /* 0002a8ec */
  static short desk_x; /* 0002a90a */
  static short desk_y; /* 0002a90c */
  static short desk_h; /* 0002a90e */
  static short desk_w; /* 0002a910 */
  static short unused_toolbox_word; /* 0002a91c */
  int rez;
  int j;
  int i;
  Rect r;
  
  appl_init();
  rez = graf_handle(&gl_wchar,&gl_hchar,&gl_wbox,&gl_hbox);
  phys_handle = rez;
  wind_get(0,4,&desk_x,&desk_y,&desk_w,&desk_h);
  open_vwork();
  cursor_state = CURSOR_ARROW;
  unused_toolbox_word = 0;
  mouse_latch = MOUSE_RELEASED;
  qd = (QDGlobals *)malloc(sizeof(QDGlobals));
  screen_port = (GrafPort *)malloc(sizeof(GrafPort));
  qd->thePort = screen_port;
  SetRect(&r,0,0,640,200);
  screen_port->portRect = r;
  screen_port->clipRect = r;
  rez = xbios(Getrez);
  if (rez == 2) {
    screen_mfdb.fd_w = 640;
    screen_mfdb.fd_h = 400;
    screen_mfdb.fd_nplanes = 1;
    screen_mfdb.fd_wdwidth = 40;
  }
  else if (rez == 1) {
    screen_mfdb.fd_w = 640;
    screen_mfdb.fd_h = 200;
    screen_mfdb.fd_nplanes = 2;
    screen_mfdb.fd_wdwidth = 40;
  }
  else if (rez == 0) {
    screen_mfdb.fd_w = 320;
    screen_mfdb.fd_h = 200;
    screen_mfdb.fd_nplanes = 4;
    screen_mfdb.fd_wdwidth = 20;
  }
  screen_mfdb.fd_addr = (void *)xbios(Logbase);
  menu_save_mfdb.fd_w = 640;
  menu_save_mfdb.fd_h = 200;
  menu_save_mfdb.fd_nplanes = 2;
  menu_save_mfdb.fd_wdwidth = 40;
  menu_save_mfdb.fd_addr = malloc(32000);
  for (i = 0; i < 9; i = i + 1) {
    for (j = 0; j < 20; j = j + 1) {
      menus[i].items[j].text = (char *)malloc(50);
      menus[i].items[j].shortcut = (char *)malloc(2);
      strcpy(menus[i].items[j].shortcut,"");
    }
  }
}

/* Ghidra address 0x00010502: DrawMenuBar */
/* Draw the 9-entry menu table at 0x1AE10 (0x158 bytes per menu); '-' items are separators. */

void DrawMenuBar()

{
  int len;
  int x;
  GrafPort *port;
  int j;
  int len2;
  int i;
  bool found_end;
  
  x = 15;
  found_end = false;
  GetPort(&port);
  SetPort(screen_port);
  for (i = 0; i < 9; i = i + 1) {
    len = strlen(menus[i].title);
    if ((len == 0) && (!found_end)) {
      menu_count = i;
      found_end = true;
    }
  }
  for (i = 0; i < menu_count; i = i + 1) {
    for (j = 0; j < 20; j = j + 1) {
      if (*menus[i].items[j].text == '-') {
        menus[i].disabled[j] = 1;
      }
    }
  }
  for (i = 0; i < menu_count; i = i + 1) {
    if (i == 0) {
      MoveTo(15,9);
      len2 = strlen(menus[i].title);
      SetRect(&menus[i].titleRect,15,0,len2 * 10 + 15,10);
      x = len2 * 10 + 15;
    }
    else {
      MoveTo(x,9);
      len2 = strlen(menus[i].title);
      SetRect(&menus[i].titleRect,x,0,x + len2 * 10,10);
      x = len2 * 10 + x;
    }
    DrawString(menus[i].title);
  }
  SetPort(port);
}

/* Ghidra address 0x00010758: MenuSelect */
/* Store the clicked point as the menu hit (0x1BA4C / 0x1BA50) */

int MenuSelect(where)
Point *where;

{
  int result;
  
  menu_hit_menu = where->h;
  menu_hit_item = where->v;
  /* result is never set, in the original too; handle_menu_command, which gets it, does not read it */
  return result;
}

/* Ghidra address 0x0001077e: HiliteMenu */
/* Invert the highlighted menu title */

void HiliteMenu(menu)
MenuId menu;

{
  GrafPort *port;
  
  GetPort(&port);
  SetPort(screen_port);
  if ((menu == MENU_DESK) && (menu_hit_menu != MENU_NONE)) {
    vsf_color(vdi_handle,COLOR_WHITE);
    vsf_style(vdi_handle,PAT_SHADE_1);
    vsl_color(vdi_handle,COLOR_WHITE);
    vsm_color(vdi_handle,COLOR_WHITE);
    vsf_interior(vdi_handle,FIS_SOLID);
    InvertRect(&menus[menu_hit_menu].titleRect);
  }
  SetPort(port);
}

/* Ghidra address 0x00010858: EnableItem */
/* menu, item: clear the item's disabled flag. Item numbers here are 1-based */

void EnableItem(menu,item)
MenuId menu;
int item;

{
  menus[menu].disabled[item - 1] = 0;
}

/* Ghidra address 0x00010888: DisableItem */
/* menu, item: set the item's disabled flag (drawn greyed, like separators). Item numbers here are
   1-based */

void DisableItem(menu,item)
MenuId menu;
int item;

{
  menus[menu].disabled[item - 1] = 1;
}

/* Ghidra address 0x000108ba: CheckItem */
/* menu, item, checked: mark char 8 (tick) or space. Item numbers here are 1-based */

void CheckItem(menu,item,checked)
MenuId menu;
int item;
int checked;

{
  if (checked == 0) {
    *menus[menu].items[item - 1].text = 0x20;
    menus[menu].checked[item - 1] = 0;
  }
  else {
    *menus[menu].items[item - 1].text = 8;
    menus[menu].checked[item - 1] = 1;
  }
}

/* Ghidra address 0x00010954: set_port_clip */
/* vs_clip to the current port's clip rect */

void set_port_clip()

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

void SetPort(port)
GrafPort *port;

{
  qd->thePort = port;
  set_port_clip();
}

/* Ghidra address 0x000109b0: GetPort */
void GetPort(port)
GrafPort **port;

{
  *port = qd->thePort;
}

/* Ghidra address 0x000109c6: GlobalToLocal */
/* Point minus the current port's origin */

void GlobalToLocal(pt)
Point *pt;

{
  GrafPort *port;
  
  port = qd->thePort;
  pt->h = pt->h - (port->portRect).left;
  pt->v = pt->v - (port->portRect).top;
}

/* Ghidra address 0x000109f4: InitCursor */
/* Arrow cursor */

void InitCursor()

{
  graf_mouse(ARROW,0);
  cursor_state = CURSOR_ARROW;
}

/* Ghidra address 0x00010a0a: HideCursor */
void HideCursor()

{
  v_hide_c(vdi_handle);
}

/* Ghidra address 0x00010a22: ShowCursor */
void ShowCursor()

{
  v_show_c(vdi_handle,1);
}

/* Ghidra address 0x00010a3a: SetRect */
/* SetRect(r, left, top, right, bottom); Rect is {top, left, bottom, right} */

void SetRect(r,left,top,right,bottom)
Rect *r;
int left;
int top;
int right;
int bottom;

{
  r->left = left;
  r->top = top;
  r->right = right;
  r->bottom = bottom;
}

/* Ghidra address 0x00010a64: InsetRect */
void InsetRect(r,dh,dv)
Rect *r;
int dh;
int dv;

{
  r->top = (short)dv + r->top;
  r->bottom = r->bottom - (short)dv;
  r->left = (short)dh + r->left;
  r->right = r->right - (short)dh;
}

/* Ghidra address 0x00010aa4: OffsetRect */
void OffsetRect(r,dh,dv)
Rect *r;
int dh;
int dv;

{
  r->top = (short)dv + r->top;
  r->bottom = (short)dv + r->bottom;
  r->left = (short)dh + r->left;
  r->right = (short)dh + r->right;
}

/* Ghidra address 0x00010ae4: PtInRect */
bool PtInRect(pt,r)
Point *pt;
Rect *r;

{
  if ((r->left <= pt->h) && (pt->h <= r->right)) {
    if ((r->top <= pt->v) && (pt->v <= r->bottom)) {
      return true;
    }
  }
  return false;
}

/* Ghidra address 0x00010b2e: EraseRect */
void EraseRect(r)
Rect *r;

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

void InvertRect(r)
Rect *r;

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

void FillRect(r,pat)
Rect *r;
uchar *pat;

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
void set_write_mode(mode)
VDI_WRMODE mode;

{
  vswr_mode(vdi_handle,mode);
}

/* Ghidra address 0x00010cda: set_line_width */
void set_line_width(width)
int width;

{
  vsl_width(vdi_handle,width);
}

/* Ghidra address 0x00010cf8: LineTo */
void LineTo(h,v)
int h;
int v;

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
void MoveTo(h,v)
int h;
int v;

{
  GrafPort *port;
  
  port = qd->thePort;
  (port->pnLoc).h = h;
  (port->pnLoc).v = v;
}

/* Ghidra address 0x00010da6: Line */
/* Relative LineTo */

void Line(dh,dv)
int dh;
int dv;

{
  LineTo(dh + (qd->thePort->pnLoc).h,dv + (qd->thePort->pnLoc).v);
}

/* Ghidra address 0x00010dd6: TickCount */
/* Pseudo-random number: the VBL counter _vbclock, read in supervisor mode (not XBIOS Random) */

int TickCount()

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
void delay_loop(count)
long count;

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

/* Ghidra address 0x00010e12: set_fill_color */
void set_fill_color(color)
GameColor color;

{
  vsf_color(vdi_handle,color);
}

/* Ghidra address 0x00010e30: set_line_color */
void set_line_color(color)
GameColor color;

{
  vsl_color(vdi_handle,color);
}

/* Ghidra address 0x00010e4e: DrawPicture */
/* Draw a picture (GEM metafile, see FORMATS.md) scaled into a rect */

void DrawPicture(pic,r)
Picture *pic;
Rect *r;

{
  draw_metafile(pic->data,r,pic);
}

/* Ghidra address 0x00010e6c: draw_metafile */
/* Interpret metafile records, scaling points from the picture frame to the target rect */

void draw_metafile(data,r,pic)
short *data;
Rect *r;
Picture *pic;

{
  int target_size;
  int source_size;
  int index;
  int gdp_opcode;
  short vertical_alignment_out;
  short horizontal_alignment_out;
  short intin [25];
  short ptsin [250];
  short subopcode;
  short intin_count;
  short point_count;
  short opcode;
  bool done;
  short data_pos;
  
  data_pos = 0;
  done = false;
next_record:
  do {
    do {
      if (done) {
        return;
      }
      opcode = data[data_pos];
      if (opcode == -1) {
        done = true;
      }
      else {
        point_count = data[data_pos + 1];
        intin_count = data[data_pos + 2];
        subopcode = data[data_pos + 3];
        data_pos = data_pos + 4;
        if (0 < point_count) {
          for (index = 0; index < point_count * 2; index = index + 2) {
            ptsin[index] = data[data_pos];
            if (1 < point_count) {
              target_size = r->right - r->left;
              source_size = (pic->frame).right - (pic->frame).left;
              if (source_size < target_size) {
                ptsin[index] = ((((target_size * 100) / source_size) * ptsin[index]) / 100);
              }
              else {
                target_size = r->right - r->left;
                source_size = (pic->frame).right - (pic->frame).left;
                if (target_size < source_size) {
                  ptsin[index] = ((ptsin[index] * 100) / ((source_size * 100) / target_size));
                }
                else {
                  if ((r->left == (pic->frame).left) &&
                     (pic->left != (pic->frame).left)) {
                    ptsin[index] = (pic->frame).left + ptsin[index];
                  }
                }
              }
              ptsin[index] = (qd->thePort->portRect).left + r->left + ptsin[index];
            }
            ptsin[index + 1] = data[data_pos + 1];
            if (1 < point_count) {
              target_size = r->bottom - r->top;
              source_size = (pic->frame).bottom - (pic->frame).top;
              if (source_size < target_size) {
                ptsin[index + 1] = ((((target_size * 100) / source_size) * ptsin[index + 1]) / 100);
              }
              else {
                target_size = r->bottom - r->top;
                source_size = (pic->frame).bottom - (pic->frame).top;
                if (target_size < source_size) {
                  ptsin[index + 1] = ((ptsin[index + 1] * 100) / ((source_size * 100) / target_size));
                }
                else {
                  if ((r->top == (pic->frame).top) &&
                     (pic->top != (pic->frame).top)) {
                    ptsin[index + 1] = (pic->frame).left + ptsin[index + 1];
                  }
                }
              }
              ptsin[index + 1] = (qd->thePort->portRect).top + r->top + ptsin[index + 1];
            }
            data_pos = data_pos + 2;
          }
        }
        if (0 < intin_count) {
          for (index = 0; index < intin_count; index = index + 1) {
            intin[index] = data[data_pos];
            data_pos = data_pos + 1;
          }
        }
      }
    } while (done || (subopcode == 100));
    switch (opcode) {
    case 11:
      gdp_opcode = subopcode - 1;
      if ((0 < subopcode) && (gdp_opcode < 10)) {
        switch (gdp_opcode) {
        case 0:
          HideCursor();
          v_bar(vdi_handle,ptsin);
          ShowCursor();
          break;
        case 1:
          HideCursor();
          v_arc(vdi_handle,ptsin[0],ptsin[1],ptsin[2],intin[0],intin[1]);
          ShowCursor();
          break;
        case 2:
          HideCursor();
          v_pieslice(vdi_handle,ptsin[0],ptsin[1],ptsin[2],intin[0],intin[1]);
          ShowCursor();
          break;
        case 3:
          HideCursor();
          v_circle(vdi_handle,ptsin[0],ptsin[1],ptsin[2]);
          ShowCursor();
          break;
        case 4:
          HideCursor();
          v_ellipse(vdi_handle,ptsin[0],ptsin[1],ptsin[2],ptsin[3]);
          ShowCursor();
          break;
        case 5:
          HideCursor();
          v_ellarc(vdi_handle,ptsin[0],ptsin[1],ptsin[2],ptsin[3],intin[0],
                   intin[1]);
          ShowCursor();
          break;
        case 6:
          HideCursor();
          v_ellpie(vdi_handle,ptsin[0],ptsin[1],ptsin[2],ptsin[3],intin[0],
                   intin[1]);
          ShowCursor();
          break;
        case 7:
          HideCursor();
          v_rbox(vdi_handle,ptsin);
          ShowCursor();
          break;
        case 8:
          HideCursor();
          v_rfbox(vdi_handle,ptsin);
          ShowCursor();
          break;
        case 9:
          break;
        }
      }
      break;
    case 129:
      break;
    case 114:
      HideCursor();
      vr_recfl(vdi_handle,ptsin);
      ShowCursor();
      break;
    case 113:
      vsl_udsty(vdi_handle,intin[0]);
      break;
    case 112:
      break;
    case 108:
      vsl_ends(vdi_handle,intin[0],intin[1]);
      break;
    case 107:
      break;
    case 106:
      vst_effects(vdi_handle,intin[0]);
      break;
    case 104:
      vsf_perimeter(vdi_handle,intin[0]);
      break;
    case 39:
      vst_alignment(vdi_handle,intin[0],intin[1],&horizontal_alignment_out,&vertical_alignment_out);
      break;
    case 32:
      vswr_mode(vdi_handle,intin[0]);
      break;
    case 25:
      vsf_color(vdi_handle,intin[0]);
      break;
    case 24:
      vsf_style(vdi_handle,intin[0]);
      break;
    case 23:
      vsf_interior(vdi_handle,intin[0]);
      break;
    case 22:
      vst_color(vdi_handle,intin[0]);
      break;
    case 21:
      vst_font(vdi_handle,intin[0]);
      break;
    case 20:
      vsm_color(vdi_handle,intin[0]);
      break;
    case 19:
      vsm_height(vdi_handle,ptsin[0]);
      break;
    case 18:
      vsm_type(vdi_handle,intin[0]);
      break;
    case 17:
      vsl_color(vdi_handle,intin[0]);
      break;
    case 16:
      ptsin[0] = ptsin[0] >> 8;
      vsl_width(vdi_handle,1);
      break;
    case 15:
      vsl_type(vdi_handle,intin[0]);
      break;
    case 14:
      break;
    case 13:
      vst_rotation(vdi_handle,intin[0]);
      break;
    case 12:
      break;
    case 9:
      HideCursor();
      v_fillarea(vdi_handle,point_count,ptsin);
      ShowCursor();
      break;
    case 8:
      break;
    case 7:
      HideCursor();
      v_pmarker(vdi_handle,point_count,ptsin);
      ShowCursor();
      break;
    case 6:
      HideCursor();
      v_pline(vdi_handle,point_count,ptsin);
      ShowCursor();
      break;
    default:
      goto next_record;
    }
  } while( true );
}

/* Ghidra address 0x000118a4: load_gex_picture */
/* Read <name>.gex (up to 10000 bytes), byte-swap it and work out its frame */

void load_gex_picture(pic,name)
Picture *pic;
char *name;

{
  void *mem;
  int bottom;
  int right;
  int left;
  int top;
  int fd;
  char *memptr;
  char fname [20];
  uint nread;
  
  memptr = (char *)malloc(10000);
  if (memptr == 0) {
    form_alert(1,"[3][No mem allocated for Gem picture][OK]");
  }
  strcpy(fname,name);
  strcat(fname,".gex");
  fd = open(fname,O_RAW|O_RDWR);
  nread = read(fd,memptr,10000);
  close(fd);
  mem = malloc(nread);
  pic->data = mem;
  if (mem == 0) {
    form_alert(1,"[3][No mem allocated for Gem picture2][OK]");
  }
  pic->size = nread;
  movmem(memptr,pic->data,nread);
  free(memptr);
  swap_word_bytes(pic->data,nread);
  metafile_bounds(pic->data,&left,&top,&right,&bottom);
  pic->left = 0;
  pic->top = 0;
  pic->width = right - left;
  pic->height = bottom - top;
  SetRect(&pic->frame,0,0,right - left,bottom - top);
}

/* Ghidra address 0x000119fe: DrawString */
/* v_gtext at the pen position */

void DrawString(s)
char *s;

{
  GrafPort *port;
  
  HideCursor();
  port = qd->thePort;
  v_gtext(vdi_handle,(port->pnLoc).h + (port->portRect).left,
          (port->pnLoc).v + (port->portRect).top,s);
  ShowCursor();
}

/* Ghidra address 0x00011a50: DrawChar */
void DrawChar(c)
char c;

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
void GetPen(pt)
Point *pt;

{
  GrafPort *port;
  
  port = qd->thePort;
  pt->h = (port->pnLoc).h;
  pt->v = (port->pnLoc).v;
}

/* Ghidra address 0x00011b36: swap16 */
short swap16(w)
short w;

{
  return (short)(w * 256 + (w >> 8));
}

/* Ghidra address 0x00011b68: swap_word_bytes */
/* Swap each byte pair in place (metafiles are little-endian) */

void swap_word_bytes(p,n)
char *p;
int n;

{
  int i;
  char c;
  
  for (i = 0; i < n; i = i + 2) {
    c = p[i];
    p[i] = p[i + 1];
    p[i + 1] = c;
  }
}

/* Ghidra address 0x00011b9c: mirror_metafile_horizontally */
/* Reflect every point across the metafile's right edge */
int mirror_metafile_horizontally(data)
short *data;

{
  int iVar1;
  short max_y;
  short max_x;
  short min_y;
  short min_x;
  short ints [26];
  short n_ints;
  short done;
  short pos;
  int i;
  bool done2;
  short n_ints2;
  short n_pts;
  
  pos = 0;
  max_y = 0;
  max_x = 0;
  done = 0;
  min_y = 1000;
  min_x = 1000;
  while (done == 0) {
    if (data[pos] == -1) {
      done = 1;
    }
    else {
      n_pts = data[pos + 1];
      n_ints = data[pos + 2];
      pos = pos + 4;
      if (0 < n_pts) {
        for (i = 0; i < n_pts; i = i + 1) {
          if (data[pos] < min_x) {
            min_x = data[pos];
          }
          if (max_x < data[pos]) {
            max_x = data[pos];
          }
          if ((data[pos + 1] < min_y) && (1 < n_pts)) {
            min_y = data[pos + 1];
          }
          if ((max_y < data[pos + 1]) && (1 < n_pts)) {
            max_y = data[pos + 1];
          }
          pos = pos + 2;
        }
      }
      if (0 < n_ints) {
        for (i = 0; i < n_ints; i = i + 1) {
          ints[i] = data[pos];
          pos = pos + 1;
        }
      }
    }
  }
  iVar1 = 0;
  pos = 0;
  done2 = false;
  while (!done2) {
    iVar1 = data[pos] + 1;
    if (data[pos] == -1) {
      done2 = true;
    }
    else {
      n_pts = data[pos + 1];
      iVar1 = n_pts;
      n_ints2 = data[pos + 2];
      pos = pos + 4;
      if (0 < n_pts) {
        for (i = 0; iVar1 = n_pts, i < iVar1; i = i + 1) {
          data[pos] = max_x - data[pos];
          pos = pos + 2;
        }
      }
      if (0 < n_ints2) {
        for (i = 0; iVar1 = n_ints2, i < iVar1; i = i + 1) {
          pos = pos + 1;
        }
      }
    }
  }
  return iVar1;
}

/* Ghidra address 0x00011e50: metafile_bounds */
/* Bounding box of a metafile's points */

int metafile_bounds(data,left,top,right,bottom)
short *data;
int *left;
int *top;
int *right;
int *bottom;

{
  int iVar1;
  short max_y;
  short max_x;
  short min_y;
  short min_x;
  short ints [26];
  short n_ints;
  short done;
  short j;
  int i;
  bool done2;
  short n_ints2;
  short n_pts;
  
  j = 0;
  max_y = 0;
  max_x = 0;
  done = 0;
  min_y = 10000;
  min_x = 10000;
  while (done == 0) {
    if (data[j] == -1) {
      done = 1;
    }
    else {
      n_pts = data[j + 1];
      n_ints = data[j + 2];
      j = j + 4;
      if (0 < n_pts) {
        for (i = 0; i < n_pts; i = i + 1) {
          data[j] = ((data[j] * 100) / 2000);
          if ((data[j] < min_x) && (1 < n_pts)) {
            min_x = data[j];
          }
          if ((max_x < data[j]) && (1 < n_pts)) {
            max_x = data[j];
          }
          data[j + 1] = ((data[j + 1] * 100) / 4000);
          if ((data[j + 1] < min_y) && (1 < n_pts)) {
            min_y = data[j + 1];
          }
          if ((max_y < data[j + 1]) && (1 < n_pts)) {
            max_y = data[j + 1];
          }
          j = j + 2;
        }
      }
      if (0 < n_ints) {
        for (i = 0; i < n_ints; i = i + 1) {
          ints[i] = data[j];
          j = j + 1;
        }
      }
    }
  }
  iVar1 = 0;
  *left = min_x;
  *top = min_y;
  *right = max_x;
  *bottom = max_y;
  j = 0;
  done2 = false;
  while (!done2) {
    iVar1 = data[j] + 1;
    if (data[j] == -1) {
      done2 = true;
    }
    else {
      n_pts = data[j + 1];
      iVar1 = n_pts;
      n_ints2 = data[j + 2];
      j = j + 4;
      if (0 < n_pts) {
        for (i = 0; iVar1 = n_pts, i < iVar1; i = i + 1) {
          data[j] = data[j] - min_x;
          data[j + 1] = data[j + 1] - min_y;
          j = j + 2;
        }
      }
      if (0 < n_ints2) {
        for (i = 0; iVar1 = n_ints2, i < iVar1; i = i + 1) {
          j = j + 1;
        }
      }
    }
  }
  return iVar1;
}

/* Ghidra address 0x000121e0: load_resource_file */
/* rsrc_load */

int load_resource_file(name)
char *name;

{
  int ok;
  
  ok = rsrc_load(name);
  return ok;
}

/* Ghidra address 0x000121f4: NewPort */
/* Allocate a 0x76-byte port with the given rect as port and clip rect, register it in 0x1BA2C */

GrafPort * NewPort(id,bounds)
int id;
Rect *bounds;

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

/* Ghidra address 0x00012286: FindWindow */
/* Where is a point: 1 menu bar, 3 content */

WindowPart FindWindow(where,window)
Point *where;
GrafPort **window;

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

/* Ghidra address 0x000122b6: draw_string_at_pen */
void draw_string_at_pen(s)
char *s;

{
  DrawString(s);
}

/* Ghidra address 0x000122ca: SetPt */
/* SetPt(pt, h, v); Point is {v, h} */

void SetPt(pt,h,v)
Point *pt;
int h;
int v;

{
  pt->h = h;
  pt->v = v;
}

/* Ghidra address 0x000122e4: FSOpen */
void FSOpen(name,perm,fd)
char *name;
int perm;
int *fd;

{
  int fd2;
  
  fd2 = open(name,O_RAW|O_RDWR);
  *fd = fd2;
}

/* Ghidra address 0x00012304: FSRead */
void FSRead(fd,n,buf)
int fd;
uint n;
void *buf;

{
  read(fd,buf,n);
}

/* Ghidra address 0x00012322: FSWrite */
void FSWrite(fd,n,buf)
int fd;
uint n;
void *buf;

{
  write(fd,buf,n);
}

/* Ghidra address 0x00012340: FSClose */
void FSClose(fd)
int fd;

{
  close(fd);
}

/* Ghidra address 0x00012354: SetFPos */
void SetFPos(fd,mode,pos)
int fd;
PosMode mode;
long pos;

{
  SeekWhence whence;
  
  switch(mode) {
  case fsAtMark:
    whence = SEEK_SET;
    break;
  case fsFromStart:
    whence = SEEK_SET;
    break;
  case fsFromLEOF:
    whence = SEEK_END;
    break;
  case fsFromMark:
    whence = SEEK_CUR;
  }
  lseek(fd,pos,whence);
}

/* Ghidra address 0x000123a6: GetNextEvent */
/* Fill an EventRecord and return true if an event was found: 1 mouse down, 3 key down (Crawcin
   value), 6 update; modifiers from graf_mkstate */

bool GetNextEvent(mask,ev)
int mask;
EventRecord *ev;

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

/* Ghidra address 0x000124fe: track_menu_bar */
/* WARNING: Removing unreachable block (ram,0x0001262e) */
/* Mouse in the menu bar: highlight titles and pull down menus */

void track_menu_bar(ev)
EventRecord *ev;

{
  bool hit;
  GrafPort *port;
  Point pt;
  int local_14;
  MenuId i;
  short kstate;
  short mstate;
  short my;
  short mx;
  MenuId last_hit;
  
  last_hit = MENU_NONE;
  GetPort(&port);
  SetPort(screen_port);
  vsf_color(vdi_handle,COLOR_WHITE);
  vsf_style(vdi_handle,PAT_SHADE_1);
  vsl_color(vdi_handle,COLOR_WHITE);
  vsm_color(vdi_handle,COLOR_WHITE);
  vsf_interior(vdi_handle,FIS_SOLID);
  graf_mkstate(&mx,&my,&mstate,&kstate);
  while (my < 11) {
    graf_mkstate(&mx,&my,&mstate,&kstate);
    for (i = MENU_DESK; i < menu_count; i = i + MENU_FILE) {
      pt.h = mx;
      pt.v = my;
      hit = PtInRect(&pt,&menus[i].titleRect);
      if (hit && (i != last_hit)) {
        /* last_hit is MENU_NONE again after every pull_down_menu, so this never runs */
        if (last_hit != MENU_NONE) {
          InvertRect(&menus[last_hit].titleRect);
        }
        InvertRect(&menus[i].titleRect);
        last_hit = i;
        pull_down_menu(i,ev);
        last_hit = MENU_NONE;
        local_14 = 0;
        graf_mkstate(&mx,&my,&mstate,&kstate);
      }
    }
  }
  SetPort(port);
}

/* Ghidra address 0x000126c4: pull_down_menu */
/* Draw a menu, track the mouse over its items, restore the screen. */

void pull_down_menu(menu,ev)
MenuId menu;
EventRecord *ev;

{
  int tmp;
  char item_text [50];
  int hilite_item;
  short kstate;
  short mstate;
  Point pt;                      /* the mouse, as graf_mkstate leaves it */
  int item;
  int y;
  int x;
  int i;
  int bottom;
  int right;
  int top;
  int left;
  Rect r2;
  Rect r;
  bool chosen;
  
  hilite_item = -1;
  chosen = false;
  left = menus[menu].titleRect.left;
  right = left + 160;
  bottom = menus[menu].item_count * 8 + 11;
  top = 11;
  SetRect(&r,left,11,right,bottom);
  copy_mfdb(&menu_save_mfdb,&screen_mfdb,&r);
  EraseRect(&r);
  x = menus[menu].titleRect.left;
  y = 18;
  for (i = 0; i < menus[menu].item_count; i = i + 1) {
    MoveTo(x,y);
    if (*menus[menu].items[i].text == '-') {
      strcpy(item_text,"--------------------");
    }
    else {
      strcpy(item_text,menus[menu].items[i].text);
    }
    if (menus[menu].disabled[i] == 1) {
      vst_effects(vdi_handle,TXT_LIGHT);
    }
    else {
      vst_effects(vdi_handle,TXT_NORMAL);
    }
    DrawString(item_text);
    tmp = strlen(menus[menu].items[i].shortcut);
    if (tmp != 0) {
      MoveTo(left + 150,y);
      DrawString(menus[menu].items[i].shortcut);
    }
    y = y + 8;
  }
  vst_effects(vdi_handle,TXT_NORMAL);
  graf_mkstate(&pt.h,&pt.v,&mstate,&kstate);
  while ((PtInRect(&pt,&r) || PtInRect(&pt,&menus[menu].titleRect)) && !chosen) {
    item = (pt.v + -11) / 8;
    if (((item != hilite_item) && (11 < pt.v)) && (pt.v < bottom + -1)) {
      if (hilite_item != -1) {
        InvertRect(&r2);
      }
      if (menus[menu].disabled[item] == 0) {
        if (item == 0) {
          SetRect(&r2,left,11,right,19);
        }
        else {
          SetRect(&r2,left,item * 8 + 12,right,item * 8 + 19);
        }
        InvertRect(&r2);
        hilite_item = item;
      }
      else {
        hilite_item = -1;
      }
    }
    graf_mkstate(&pt.h,&pt.v,&mstate,&kstate);
    if ((mstate == 1) && (11 < pt.v)) {
      ev->what = mouseDown;
      (ev->where).h = menu;
      (ev->where).v = hilite_item + 1;
      tmp = TickCount();
      ev->when = tmp;
      chosen = true;
      mouse_latch = MOUSE_HELD;
    }
  }
  copy_mfdb(&screen_mfdb,&menu_save_mfdb,&r);
  if (!chosen) {
    vsf_color(vdi_handle,COLOR_WHITE);
    vsf_style(vdi_handle,PAT_SHADE_1);
    vsl_color(vdi_handle,COLOR_WHITE);
    vsm_color(vdi_handle,COLOR_WHITE);
    vsf_interior(vdi_handle,FIS_SOLID);
    vswr_mode(vdi_handle,MD_REPLACE);
    InvertRect(&menus[menu].titleRect);
  }
}

/* Ghidra address 0x00012bee: toggle_shifter_rez */
/* Switch the Shifter between low and medium resolution directly, without telling GEM (for the
   low-res title picture) */

void toggle_shifter_rez()

{
  int rez;
  void *stack;
  
  rez = xbios(Getrez);
  stack = (void *)gemdos(Super,(void *)0x0);
  if (rez == 1) {
    shiftmd = 0xf8;
  }
  else if (rez == 0) {
    shiftmd = 0xf9;
  }
  gemdos(Super,stack);
}

/* Ghidra address 0x00012c52: load_neo_to_screen */
/* Read a NEOchrome file's palette and pixels straight into the physical screen */

void load_neo_to_screen(mfdb,name,palette)
MFDB *mfdb;
char *name;
short *palette;

{
  char *buf;
  int fd;
  
  buf = (char *)xbios(Physbase);
  if (mfdb->fd_addr == 0) {
    mfdb->fd_w = 320;
    mfdb->fd_h = 200;
    mfdb->fd_nplanes = 4;
    mfdb->fd_wdwidth = 20;
    fd = open(name,O_RAW);
    lseek(fd,4,SEEK_SET);
    read(fd,(char *)palette,0x20);
    lseek(fd,0x80,SEEK_SET);
    read(fd,buf,32000);
    close(fd);
  }
}

/* Ghidra address 0x00012d04: load_neo */
/* Read a NEOchrome file into a new 32 KB buffer described by an MFDB */

void load_neo(mfdb,name,palette)
MFDB *mfdb;
char *name;
short *palette;

{
  void *mem;
  int fd;
  
  if (mfdb->fd_addr == 0) {
    mem = malloc(0x8000);
    mfdb->fd_addr = mem;
    mfdb->fd_w = 640;
    mfdb->fd_h = 200;
    mfdb->fd_nplanes = 2;
    mfdb->fd_wdwidth = 40;
    fd = open(name,O_RAW);
    lseek(fd,4,SEEK_SET);
    read(fd,(char *)palette,0x20);
    lseek(fd,0x80,SEEK_SET);
    read(fd,mfdb->fd_addr,32000);
    close(fd);
  }
}

/* Ghidra address 0x00012dbc: CopyBits */
/* vro_cpyfm from an MFDB rect to a rect in the current port (screen) */

void CopyBits(src,dstRect,srcRect)
MFDB *src;
Rect *dstRect;
Rect *srcRect;

{
  short pxyarray [8];
  GrafPort *port;
  
  pxyarray[0] = srcRect->left;
  pxyarray[1] = srcRect->top;
  pxyarray[2] = srcRect->right;
  pxyarray[3] = srcRect->bottom;
  port = qd->thePort;
  pxyarray[4] = (port->portRect).left + dstRect->left;
  pxyarray[5] = (port->portRect).top + dstRect->top;
  pxyarray[6] = (port->portRect).left + dstRect->right;
  pxyarray[7] = (port->portRect).top + dstRect->bottom;
  HideCursor();
  vro_cpyfm(vdi_handle,S_ONLY,pxyarray,src,&screen_mfdb);
  ShowCursor();
}

/* Ghidra address 0x00012e54: copy_mfdb_rects */
void copy_mfdb_rects(dst,src,srcRect,dstRect)
MFDB *dst;
MFDB *src;
Rect *srcRect;
Rect *dstRect;

{
  short pxyarray [8];
  
  pxyarray[0] = srcRect->left;
  pxyarray[1] = srcRect->top;
  pxyarray[2] = srcRect->right;
  pxyarray[3] = srcRect->bottom;
  pxyarray[4] = dstRect->left;
  pxyarray[5] = dstRect->top;
  pxyarray[6] = dstRect->right;
  pxyarray[7] = dstRect->bottom;
  HideCursor();
  vro_cpyfm(vdi_handle,S_ONLY,pxyarray,src,dst);
  ShowCursor();
}

/* Ghidra address 0x00012ec0: copy_mfdb */
/* Copy the same rect between two MFDBs */

void copy_mfdb(dst,src,r)
MFDB *dst;
MFDB *src;
Rect *r;

{
  short pxyarray [8];
  
  pxyarray[0] = r->left;
  pxyarray[1] = r->top;
  pxyarray[2] = r->right;
  pxyarray[3] = r->bottom;
  pxyarray[4] = r->left;
  pxyarray[5] = r->top;
  pxyarray[6] = r->right;
  pxyarray[7] = r->bottom;
  HideCursor();
  vro_cpyfm(vdi_handle,S_ONLY,pxyarray,src,dst);
  ShowCursor();
}

/* Ghidra address 0x00012f30: save_palette */
/* Setcolor(n, -1) x 16 into 0x1BA54 */

void save_palette()

{
  int color;
  int i;
  
  for (i = 0; i < 16; i = i + 1) {
    color = xbios(Setcolor,i,-1);
    saved_palette[i] = color;
  }
}

/* Ghidra address 0x00012f78: restore_palette */
void restore_palette()

{
  int i;
  
  for (i = 0; i < 16; i = i + 1) {
    xbios(Setcolor,i,saved_palette[i]);
  }
}

/* Ghidra address 0x00012fb8: open_dialog */
/* rsrc_gaddr tree, form_center, form_dial(FMD_START), objc_draw */

Dialog * open_dialog(tree)
DialogTree tree;

{
  Dialog *mem;
  
  mem = (Dialog *)malloc(sizeof(Dialog));
  rsrc_gaddr(R_TREE,tree,&dlg_tree);
  form_center(dlg_tree,&dlg_x,&dlg_y,&dlg_w,&dlg_h);
  form_dial(FMD_START,0,0,0,0,dlg_x,dlg_y,dlg_w,dlg_h);
  objc_draw(dlg_tree,0,10,dlg_x,dlg_y,dlg_w,dlg_h);
  return mem;
}

/* Ghidra address 0x0001309a: do_dialog */
/* form_do, deselect the exit button, return its object number */

void do_dialog(dialog,exit_object)
Dialog *dialog;
int *exit_object;

{
  int exit_obj;
  
  exit_obj = form_do(dlg_tree,0);
  objc_change(dlg_tree,exit_obj,0,dlg_x,dlg_y,dlg_w,dlg_h,0,0);
  *exit_object = exit_obj;
}

/* Ghidra address 0x0001310e: close_dialog */
/* form_dial(FMD_FINISH) and request a redraw */

void close_dialog(dialog)
Dialog *dialog;

{
  form_dial(FMD_FINISH,0,0,0,0,dlg_x,dlg_y,dlg_w,dlg_h);
  update_pending = UPDATE_REQUESTED;
}

/* Known single-RTS functions not created as Ghidra Function objects. */
void unused_empty_1(void) { } /* 0x000119f6 */
void unused_empty_2(void) { } /* 0x00012266 */
void unused_empty_3(void) { } /* 0x0001226e */
void unused_empty_4(void) { } /* 0x00012276 */
void unused_empty_5(void) { } /* 0x0001227e */
