/*
 * dialogs.c - AES dialogs from the resource file
 *
 * Reconstructed from GATO.PRG with Ghidra. Function bodies retain the
 * decompiler's control flow and the project's hand-applied names, types,
 * local names, comments, call fixups, and switch overrides. Functions are
 * in the original's address order. See ../../README.md.
 */

#include "gato.h"

/* Ghidra address 0x00012fb8: open_dialog */
/* rsrc_gaddr tree, form_center, form_dial(FMD_START), objc_draw */

Dialog * open_dialog(DialogTree tree)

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

void do_dialog(Dialog *dialog,int *exit_object)

{
  int exit_obj;
  
  exit_obj = form_do(dlg_tree,0);
  objc_change(dlg_tree,exit_obj,0,dlg_x,dlg_y,dlg_w,dlg_h,0,0);
  *exit_object = exit_obj;
}

/* Ghidra address 0x0001310e: close_dialog */
/* form_dial(FMD_FINISH) and request a redraw */

void close_dialog(Dialog *dialog)

{
  form_dial(FMD_FINISH,0,0,0,0,dlg_x,dlg_y,dlg_w,dlg_h);
  update_pending = UPDATE_REQUESTED;
}
