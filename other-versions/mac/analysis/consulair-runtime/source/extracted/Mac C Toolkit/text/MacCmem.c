//	MacCmem.C
//	© Copyright 1984 Consulair Corp
//	All Rights Reserved

// Fixed Growzone dummy proc

#Options -P -I -N

/* Routines in this file:
  
  allocate
  getmem
  getmemz
  initallocate
  initmem
  MemAvail
  retmem
  resetarea
  
  */

/* Declarations; */
  
  #include "MacCDefs.h"
  #include "MacCmemdefs.h"
  
  /* Declared Here */
    
    static char *alloc();
    char *allocate();
    static char *freemem();
    char *getmem();
    char *getmemz();
    char *retmem();
    
    int resetarea();
    
    struct AREA *AreaList;
    struct AREA *initallocate();
    static struct MEMREGION *sysmem;
  
  /* Declared Elsehwere */
    
    extern int clearbytes();
  
/* Code; */
  
  #asm
    INCLUDE MACTRAPS.D
    Module 'MemAvail'
    #endasm
    
  long MemAvail()
    {
    #asm
      _MAXMEM
      ; D0 = LARGEST BLOCK, A0 = GROW AMOUNT
      CMP.L A0,D0
	BHI.S MAXMEM_DONE
      MOVE.L A0,D0		; GROW AMOUNT IS LARGER
      
      MAXMEM_DONE:		; D0.L = SIZE
    #endasm
    };


  long initmem() /* dummy for initialization */
    {
    AreaList = 0;
    #asm
            
      _MAXMEM
      MOVE.L A7,D0
      SUBI #$2000,D0; LEAVE SOME STACK SPACE
      MOVE.L D0,A0
      _SETAPPLLIMIT
      _GETZONE
      LEA GROWZONEPROC,A0
      _SETGROWZONE
      _FREEMEM
      MOVE.L A0,D0
      RETX
      
      GROWZONEPROC: ; PUNT FOR NOW
	; NORMALLY, STACK TOP IS RLOC, STACK+4 IS LONG OF NEEDED SPACE
	; RETURN NEWLY AVAILABLE SPACE AT STACK + 4
	MOVE.L (SP)+,(SP)
	RTS
    #endasm
    };
  
  char *getmemz(size) /* get memory -- zero */
    int size;
    {
    char *mem;
    clearbytes(mem = getmem(size), size);
    return(mem);
    };
  
  char *getmem(size) /* get memory; */
    int size;
    {
    return alloc(sysmem, size);
    };
  
  static char *allocx(region, size)
    struct MEMREGION *region;
    int size;
    {
    /* return address of first usable character */
    /* return 0 on error */
    #asm
      ; D1 = NBYTES
      MOVE D1,D0; NBYTES
      ADDQ #1,D0
      ANDI.L #$FFFE,D0 ; MASK OFF UPPER BITS AND MAKE EVEN
      _NEWPTR; GET THE AREA
      ; A0 = RESULT
    #endasm
    };
  
  static char *alloc(region, size)
    struct MEMREGION *region;
    int size;
    {
    char *mem;
    if ((mem = allocx(region, size)) == 0) //  Signal("Out of Memory");
      { // because of new string literals
      #asm
      Xref Signal
      lea 'Out of Memory',A0
      move.l A0,D0
      jsr Signal
      #endasm
      }
    return(mem);
    };
  
  char *retmem(memory) /* return memory; */
    char *memory;
    {
    if (memory != 0)  freemem(sysmem, memory);
    return(0);
    };
  
  static char *freememx(region, memory) /* return memory; */
    char *memory;
    struct MEMREGION *region;
    {
    /* always return a 0 */
    #asm
      ; D1 = ADDRESS
      MOVE.L D1,A0
      _DISPOSPTR
      SUB.L A0,A0
    #endasm
    }; 
  
  static char *freemem(region, memory) /* return memory; */
    char *memory;
    struct MEMREGION *region;
    {
    return freememx(sysmem, memory);
    }; 
  
/* Simpleton Allocator */

  #asm
    Module 'Allocator'
    #endasm
    
  struct AREA *initallocate(Size) 
    int Size;
    {
    char *mem;
    struct AREA *area;
    area = (struct AREA *)(mem = getmem(Size + sizeof(struct AREA)));
    area->link = AreaList;
    AreaList = area;
    area->start = mem + sizeof(struct AREA);
    area->end = area->start + Size;
    area->ptr = area->start;
    return area;
    };
  
  char *allocate(area, Size)
    struct AREA *area;
    int Size;
    {
    char *result, *nextptr;
    Size = (Size+1) & 0xFFFE; 
    result = area->ptr;
    if ((nextptr =  result + Size) >= area->end)  
	Signal("Out of Space");
    area->ptr = nextptr;
    clearbytes(result, Size);
    return result;
    };
  
  resetarea(area)
    struct AREA *area;
    {
    area->ptr = area->start;
    };
  


