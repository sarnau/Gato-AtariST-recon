/*
 * files.c - File access: the resource file and FSOpen-style wrappers
 *
 * Reconstructed from GATO.PRG with Ghidra. Function bodies retain the
 * decompiler's control flow and the project's hand-applied names, types,
 * local names, comments, call fixups, and switch overrides. Functions are
 * in the original's address order. See ../../README.md.
 */

#include "gato.h"

/* Ghidra address 0x000121e0: load_resource_file */
/* rsrc_load */

int load_resource_file(char *name)

{
  int ok;
  
  ok = rsrc_load(name);
  return ok;
}

/* Ghidra address 0x000122e4: FSOpen */
void FSOpen(char *name,int perm,int *fd)

{
  int fd2;
  
  fd2 = open(name,O_RAW|O_RDWR);
  *fd = fd2;
}

/* Ghidra address 0x00012304: FSRead */
void FSRead(int fd,uint n,void *buf)

{
  read(fd,buf,n);
}

/* Ghidra address 0x00012322: FSWrite */
void FSWrite(int fd,uint n,void *buf)

{
  write(fd,buf,n);
}

/* Ghidra address 0x00012340: FSClose */
void FSClose(int fd)

{
  close(fd);
}

/* Ghidra address 0x00012354: SetFPos */
void SetFPos(int fd,PosMode mode,long pos)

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
