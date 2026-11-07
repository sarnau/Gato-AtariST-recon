/*
 * screen.c - VDI workstation, screen resolution, palette, NEO pictures and screen copies
 *
 * Reconstructed from GATO.PRG with Ghidra. Function bodies retain the
 * decompiler's control flow and the project's hand-applied names, types,
 * local names, comments, call fixups, and switch overrides. Functions are
 * in the original's address order. See ../../README.md.
 */

#include "gato.h"

/* Ghidra address 0x000101c8: open_vwork */
/* v_opnvwk on the AES physical handle; handle in 0x1A8F0 */

void open_vwork(void)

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

void init_toolbox(void)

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

/* Ghidra address 0x00012bee: toggle_shifter_rez */
/* Switch the Shifter between low and medium resolution directly, without telling GEM (for the
   low-res title picture) */

void toggle_shifter_rez(void)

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

void load_neo_to_screen(MFDB *mfdb,char *name,short *palette)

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

void load_neo(MFDB *mfdb,char *name,short *palette)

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

void CopyBits(MFDB *src,Rect *dstRect,Rect *srcRect)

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
void copy_mfdb_rects(MFDB *dst,MFDB *src,Rect *srcRect,Rect *dstRect)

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

void copy_mfdb(MFDB *dst,MFDB *src,Rect *r)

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

void save_palette(void)

{
  int color;
  int i;
  
  for (i = 0; i < 16; i = i + 1) {
    color = xbios(Setcolor,i,-1);
    saved_palette[i] = color;
  }
}

/* Ghidra address 0x00012f78: restore_palette */
void restore_palette(void)

{
  int i;
  
  for (i = 0; i < 16; i = i + 1) {
    xbios(Setcolor,i,saved_palette[i]);
  }
}
