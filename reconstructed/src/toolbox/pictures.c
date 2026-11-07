/*
 * pictures.c - GEX metafile pictures: loading, drawing, mirroring and bounds
 *
 * Reconstructed from GATO.PRG with Ghidra. Function bodies retain the
 * decompiler's control flow and the project's hand-applied names, types,
 * local names, comments, call fixups, and switch overrides. Functions are
 * in the original's address order. See ../../README.md.
 */

#include "gato.h"

/* Ghidra address 0x00010e4e: DrawPicture */
/* Draw a picture (GEM metafile, see FORMATS.md) scaled into a rect */

void DrawPicture(Picture *pic,Rect *r)

{
  draw_metafile(pic->data,r,pic);
}

/* Ghidra address 0x00010e6c: draw_metafile */
/* Interpret metafile records, scaling points from the picture frame to the target rect */

void draw_metafile(short *data,Rect *r,Picture *pic)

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

void load_gex_picture(Picture *pic,char *name)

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

/* Ghidra address 0x00011b36: swap16 */
short swap16(short w)

{
  return (short)(w * 256 + (w >> 8));
}

/* Ghidra address 0x00011b68: swap_word_bytes */
/* Swap each byte pair in place (metafiles are little-endian) */

void swap_word_bytes(char *p,int n)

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
int mirror_metafile_horizontally(short *data)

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

int metafile_bounds(short *data,int *left,int *top,int *right,int *bottom)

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
