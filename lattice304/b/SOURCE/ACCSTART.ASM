;========================================================
;
; Copyright (C) 1986  Metacomco plc. All rights reserved
;
; Desk accessory startup code for Lattice C on the Atari
;
;========================================================
;
; Text section
;
         TEXT
;
         XREF     main              ; all we need from outside
;
XCINIT:
         lea      _base,a7          ; set-up our own little stack
         jsr      main              ; call the C code
         clr.w    -(sp)             ; push code for PtermO
         trap     #1                ; exit
;
; Unitialised data section
;
         BSS
;
         DS.L     256               ; user stack for the accessory
_base:
;
         END
