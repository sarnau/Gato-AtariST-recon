/**
*
* This header file defines useful macros and typedefs for use with the
* Line 'A' functions
*
**/

/**
*
* The following defines the structure of LA_INFO.
* The contents of which are set up by calling linea0()
*
**/
typedef struct linea_info
{
  long    li_d0;       /* 0 if old system bugs persist */
  LA_DATA *li_a0;      /* linea data structure pointer */
  LA_FONT **li_a1;     /* system font vector */
  long    (*li_a2)();  /* linea function vector */
} LINEA_INFO;

extern LINEA_INFO la_info;

/**
*
* The following defines the Line 'A' parameter block
*
**/
typedef struct
{
  short ld_vplanes;         /* number of video planes: 1, 2, or 4 */
  short ld_vwrap;           /* number of bytes/video line */
  short *ld_contrl;         /* pointer to CONTRL array */
  short *ld_intin;          /* pointer to INTIN array */
  short *ld_ptsin;          /* pointer to PTSIN array */
  short *ld_intout;         /* pointer to INTOUT array */
  short *ld_ptsout;         /* pointer to PTSOUT array */
  short ld_colbit[4];       /* color bit-plane[i] value */
  short ld_lstlin;          /* -1 */
  short ld_lnmask;          /* line style mask */
  short ld_wmode;           /* writing mode 0:replace, 1:transparent, */
                            /* 2:exclusive or, 3:inverse transparent */
  short ld_x1;              /* x1 coordinate */
  short ld_y1;              /* y1 coordinate */
  short ld_x2;              /* x2 coordinate */
  short ld_y2;              /* y2 coordinate */
  short *ld_patptr;         /* fill pattern pointer */
  short ld_patmsk;          /* fill pattern mask */
  short ld_mfill;           /* multi-plane fill flag */
  short ld_clip;            /* clipping flag */
  short ld_xmincl;          /* minimum x clipping value */
  short ld_ymincl;          /* minimum y clipping value */
  short ld_xmaxcl;          /* maximum x clipping value */
  short ld_ymaxcl;          /* maximum y clipping value */
  short ld_xdda;            /* accumulator for textblt dda */
  short ld_ddainc;          /* fixed point scale factor */
  short ld_scaldir;         /* scale direction flag */
  short ld_mono;            /* current font is monospaced */
  short ld_srcx;            /* x coord of character in font */
  short ld_srcy;            /* y coord of character in font */
  short ld_dstx;            /* x coord of character on screen */
  short ld_dsty;            /* y coord of character on screen */
  short ld_delx;            /* width of character */
  short ld_dely;            /* height of character */
  short *ld_fbase;          /* pointer to start of font form */
  short ld_fwidth;          /* width of font form */
  short ld_style;           /* textblt special effects flags */
  short ld_litemsk;         /* lightening mask */
  short ld_skewmsk;         /* skewing mask */
  short ld_weight;          /* thickening factor */
  short ld_roff;            /* skew offset above baseline */
  short ld_loff;            /* skew offset below baseline */
  short ld_scale;           /* scaling flag */
  short ld_chup;            /* character rotation vector */
  short ld_textfg;          /* text foreground color */
  short *ld_scrtchp;        /* text special effects buffer */
  short ld_scrpt2;          /* offset to scaling buffer from above */
  short ld_textbg;          /* text background color */
  short ld_copytran;        /* copy raster form type flag */
  short (*ld_seedabort)();  /* seedfill end detect function */
} LA_DATA;

/**
*
* The following macros define the standard names used for the
* Line 'A' parameters
*
**/
#define VPLANES   la_info.li_a0->ld_vplanes
#define VWRAP     la_info.li_a0->ld_vwrap
#define CONTRL    la_info.li_a0->ld_contrl
#define INTIN     la_info.li_a0->ld_intin
#define PTSIN     la_info.li_a0->ld_ptsin
#define INTOUT    la_info.li_a0->ld_intout
#define PTSOUT    la_info.li_a0->ld_ptsout
#define COLBIT0   la_info.li_a0->ld_colbit[0]
#define COLBIT1   la_info.li_a0->ld_colbit[1]
#define COLBIT2   la_info.li_a0->ld_colbit[2]
#define COLBIT3   la_info.li_a0->ld_colbit[3]
#define LSTLIN    la_info.li_a0->ld_lstlin
#define LNMASK    la_info.li_a0->ld_lnmask
#define WMODE     la_info.li_a0->ld_wmode
#define X1        la_info.li_a0->ld_x1
#define Y1        la_info.li_a0->ld_y1
#define X2        la_info.li_a0->ld_x2
#define Y2        la_info.li_a0->ld_y2
#define PATPTR    la_info.li_a0->ld_patptr
#define PATMSK    la_info.li_a0->ld_patmsk
#define MFILL     la_info.li_a0->ld_mfill
#define CLIP      la_info.li_a0->ld_clip
#define XMINCL    la_info.li_a0->ld_xmincl
#define YMINCL    la_info.li_a0->ld_ymincl
#define XMAXCL    la_info.li_a0->ld_xmaxcl
#define YMAXCL    la_info.li_a0->ld_ymaxcl
#define XDDA      la_info.li_a0->ld_xdda
#define DDAINC    la_info.li_a0->ld_ddainc
#define SCALDIR   la_info.li_a0->ld_scaldir
#define MONO      la_info.li_a0->ld_mono
#define SRCX      la_info.li_a0->ld_srcx
#define SRCY      la_info.li_a0->ld_srcy
#define DSTX      la_info.li_a0->ld_dstx
#define DSTY      la_info.li_a0->ld_dsty
#define DELX      la_info.li_a0->ld_delx
#define DELY      la_info.li_a0->ld_dely
#define FBASE     la_info.li_a0->ld_fbase
#define FWIDTH    la_info.li_a0->ld_fwidth
#define STYLE     la_info.li_a0->ld_style
#define LITEMSK   la_info.li_a0->ld_litemsk
#define SKEWMSK   la_info.li_a0->ld_skewmsk
#define WEIGHT    la_info.li_a0->ld_weight
#define ROFF      la_info.li_a0->ld_roff
#define LOFF      la_info.li_a0->ld_loff
#define SCALE     la_info.li_a0->ld_scale
#define CHUP      la_info.li_a0->ld_chup
#define TEXTFG    la_info.li_a0->ld_textfg
#define SCRTCHP   la_info.li_a0->ld_scrtchp
#define SCRPT2    la_info.li_a0->ld_scrpt2
#define TEXTBG    la_info.li_a0->ld_textbg
#define COPYTRAN  la_info.li_a0->ld_copytran
#define SEEDABORT la_info.li_a0->ld_seedabort

/**
*
* The following macros define four reasonable Line 'A' functions
*
**/
#define putpixel(x,y,v) ((PTSIN[0]=x),(PTSIN[1]=y),(INTIN[0]=v),linea1())
#define getpixel(x,y)   ((PTSIN[0]=x),(PTSIN[1]=y),linea2())
#define showmouse()     (linea9())
#define hidemouse()     (lineaa())

/**
*
* The following structures are used when calling linea7()
*
**/
typedef struct
{
  short bl_xmin;   /* Minimum x */
  short bl_ymin;   /* Minimum y */
  short *bl_form;  /* Word aligned memory form */
  short bl_nxwd;   /* Offset to next word in line */
  short bl_nxln;   /* Offset to next line in plane */
  short bl_nxpl;   /* Offset to next plane */
} LA_BLK;

typedef struct
{
  short  bb_b_wd;       /* width of block in pixels */
  short  bb_b_ht;       /* height of block in pixels */
  short  bb_plane_ct;   /* number of planes to blit */
  short  bb_fg_col;     /* foreground color */
  short  bb_bg_col;     /* background color */
  char   bb_op_tab[4];  /* logic for fg x bg combination */
  LA_BLK bb_s;          /* source info block */
  LA_BLK bb_d;          /* destination info block */
  short  *bb_p_addr;    /* pattern buffer address */
  short  bb_p_nxln;     /* offset to next line in pattern */
  short  bb_p_nxpl;     /* offset to next plane in pattern */
  short  bb_p_mask;     /* pattern index mask */
  char   bb_fill[24];   /* work space */
} LA_BLIT

/* Offsets to next word in plane */
#define HIGH_NXWD 2
#define MED_NXWD  4
#define LOW_NXWD  8

/* Scan line widths of the screen */
#define HIG
#define MED_NXLN 160
#define LOW_NXLN 160

/* Offsets between planes */
#define NXPL 2

/**
*
* The following structure is used when calling linead()
*
**/
typedef struct
{
  short ls_xhot;       /* x hot spot offset */
  short ls_yhot;       /* y hot spot offset */
  short ls_form;       /* 1 for VDI, -1 for XOR */
  short ls_bgcol       /* background color index */
  short ls_fgcol;      /* foreground color index */
  short ls_image[32];  /* background/foreground interleaved image */
} LA_SPRITE;

/**
*
* The following defines the structure of the font header
*
**/
typedef struct
{
  short    font_id;           /* face identifier */
  short    font_size;         /* font size in points */
  char     font_name[32];     /* face name */
  short    font_low_ade;      /* lowest ascii value in face */
  short    font_hi_ade;       /* highest ascii value in face */
                              /* distance measured from char baseline */
  short    font_top_dst;      /* top line distance */
  short    font_ascent_dst;   /* ascent line distance */
  short    font_half_dst;     /* half line distance */
  short    font_descent_dst;  /* descent line distance */
  short    font_bottom_dist;  /* bottom line distance */
  short    font_fatest;       /* width of widest char in font */
  short    font_fat_cell;     /* width of widest char cell in font */
  short    font_left_off;     /* left offset */
  short    font_right_off;    /* right offset */
  short    font_thickening;   /* number of pixles to widen chars */
  short    font_underline;    /* width in pixles of underline */
  short    font_lightening;   /* mask used to drop pixles out */
  short    font_skewing;      /* mask used to determine skewing */
  unsigned default_font: 1;   /* set if default system font */
  unsigned horiz_ofset: 1;    /* horizontal ofset tables should be used */
  unsigned byte_swap: 1;      /* byte swap flag */
  unsigned mono_space: 1;     /* mono spaced font */
  short    *font_horiz_off;   /* pointer to horizontal offset table */
  short    *font_char_off;    /* pointer to char offset table */
  char     *font_data;        /* pointer to font data */
  short    font_width;        /* font width */
  short    font_height;       /* font height */
  char     *font_next;        /* pointer to next font */
} LA_FONT;

/**
*
* LineA function declarations
*
**/
#ifndef NARGS
extern void linea0();
extern void linea1();
extern void linea2();
extern void linea3();
extern void linea4();
extern void linea5();
extern void linea6();
extern void linea7(LA_BLIT *);
extern void linea8();
extern void linea9();
extern void lineaa();
extern void lineab();
extern void lineac(char *);
extern void linead(long, long, char *, char *);
extern void lineae();
extern void lineaf();
#else
extern void linea0();  /* Initialize the Line 'A' */
extern void linea1();  /* Plot a pixel */
extern void linea2();  /* Get a pixel */
extern void linea3();  /* Draw a line */
extern void linea4();  /* Draw a horizontal line */
extern void linea5();  /* Draw a filled rectangle */
extern void linea6();  /* Draw 1 scan line of a filled polygon */
extern void linea7();  /* Perform a BIT block transfer */
extern void linea8();  /* Perform a TEXT block transfer */
extern void linea9();  /* Show the mouse */
extern void lineaa();  /* Hide the mouse */
extern void lineab();  /* Transform the mouse's form */
extern void lineac();  /* Undraw the previously drawn sprite */
extern void linead();  /* Draw a sprite */
extern void lineae();  /* Copy a raster form */
extern void lineaf();  /* Perform a seedfill */
#endif
