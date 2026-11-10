
; ---- CODE3:0000 ----
0000  42a7         clr.l    -(a7)                               
0002  4e56fff8     link.w   a6, #65528                          
0006  2d40fff8     move.l   d0, -8(a6)                          
000a  41edea60     lea.l    -$15a0(a5), a0                      
000e  2008         move.l   a0, d0                              
0010  223c00000008 move.l   #8, d1                              
0016  243c00000002 move.l   #2, d2                              
001c  4ead00f2     jsr      $f2(a5)                             ; -> CODE1:1a84 (jt 26)
0020  2b48eb8e     move.l   a0, -$1472(a5)                      
0024  41edea58     lea.l    -$15a8(a5), a0                      
0028  2008         move.l   a0, d0                              
002a  223c00000007 move.l   #7, d1                              
0030  243c00000002 move.l   #2, d2                              
0036  4ead00f2     jsr      $f2(a5)                             ; -> CODE1:1a84 (jt 26)
003a  2b48eb8a     move.l   a0, -$1476(a5)                      
003e  41edea50     lea.l    -$15b0(a5), a0                      
0042  2008         move.l   a0, d0                              
0044  223c00000006 move.l   #6, d1                              
004a  243c00000002 move.l   #2, d2                              
0050  4ead00f2     jsr      $f2(a5)                             ; -> CODE1:1a84 (jt 26)
0054  2b48eb86     move.l   a0, -$147a(a5)                      
0058  41edea48     lea.l    -$15b8(a5), a0                      
005c  2008         move.l   a0, d0                              
005e  223c00000005 move.l   #5, d1                              
0064  243c00000002 move.l   #2, d2                              
006a  4ead00f2     jsr      $f2(a5)                             ; -> CODE1:1a84 (jt 26)
006e  2b48eb82     move.l   a0, -$147e(a5)                      
0072  41edea40     lea.l    -$15c0(a5), a0                      
0076  2008         move.l   a0, d0                              
0078  223c00000004 move.l   #4, d1                              
007e  243c00000002 move.l   #2, d2                              
0084  4ead00f2     jsr      $f2(a5)                             ; -> CODE1:1a84 (jt 26)
0088  2b48eb7e     move.l   a0, -$1482(a5)                      
008c  41edea38     lea.l    -$15c8(a5), a0                      
0090  2008         move.l   a0, d0                              
0092  223c00000003 move.l   #3, d1                              
0098  243c00000002 move.l   #2, d2                              
009e  4ead00f2     jsr      $f2(a5)                             ; -> CODE1:1a84 (jt 26)
00a2  2b48eb7a     move.l   a0, -$1486(a5)                      
00a6  41edea30     lea.l    -$15d0(a5), a0                      
00aa  2008         move.l   a0, d0                              
00ac  223c00000002 move.l   #2, d1                              
00b2  243c00000002 move.l   #2, d2                              
00b8  4ead00f2     jsr      $f2(a5)                             ; -> CODE1:1a84 (jt 26)
00bc  2b48eb76     move.l   a0, -$148a(a5)                      
00c0  41edea28     lea.l    -$15d8(a5), a0                      
00c4  2008         move.l   a0, d0                              
00c6  223c00000001 move.l   #1, d1                              
00cc  243c00000002 move.l   #2, d2                              
00d2  4ead00f2     jsr      $f2(a5)                             ; -> CODE1:1a84 (jt 26)
00d6  2b48eb72     move.l   a0, -$148e(a5)                      
00da  1b6efffbfda8 move.b   -5(a6), -$258(a5)                   
00e0  4e5e         unlk     a6                                  
00e2  588f         addq.l   #4, a7                              
00e4  4e75         rts                                          

; ---- CODE3:00e6 ----
00e6  42a7         clr.l    -(a7)                               
00e8  4e56ffe8     link.w   a6, #65512                          
00ec  2d40fff8     move.l   d0, -8(a6)                          
00f0  41fa0b54     lea.l    $c46(pc), a0                        ; pc -> 0c46
00f4  2d48ffe8     move.l   a0, -24(a6)                         
00f8  42a7         clr.l    -(a7)                               
00fa  42a7         clr.l    -(a7)                               
00fc  486dea20     pea.l    -$15e0(a5)                          
0100  202effe8     move.l   -24(a6), d0                         
0104  4ead00a2     jsr      $a2(a5)                             ; -> CODE1:01ee (jt 16)
0108  2f08         move.l   a0, -(a7)                           
010a  1f3c00ff     move.b   #255, -(a7)                         
010e  3f3c0002     move.w   #2, -(a7)                           
0112  2f3cffffffff move.l   #4294967295, -(a7)                  
0118  4227         clr.b    -(a7)                               
011a  2f3c0000000b move.l   #11, -(a7)                          
0120  a913         _NewWindow                                   ; trap $a913
0122  205f         movea.l  (a7)+, a0                           
0124  2d48ffec     move.l   a0, -20(a6)                         
0128  202effe8     move.l   -24(a6), d0                         
012c  4ead0032     jsr      $32(a5)                             ; -> CODE1:020a (jt 2)
0130  2f2effec     move.l   -20(a6), -(a7)                      
0134  a873         _SetPort                                     ; trap $a873
0136  defcfff8     adda.w   #65528, a7                          
013a  42aeffe4     clr.l    -28(a6)                             
013e  0cae00000008 cmpi.l   #8, -28(a6)                         
0146  6c000024     bge.w    $16c                                
014a  4efa0010     jmp      $15c(pc)                            ; pc -> 015c
014e  52aeffe4     addq.l   #1, -28(a6)                         
0152  202effe4     move.l   -28(a6), d0                         
0156  5380         subq.l   #1, d0                              
0158  4efaffe4     jmp      $13e(pc)                            ; pc -> 013e
015c  41edeb20     lea.l    -$14e0(a5), a0                      
0160  d1eeffe4     adda.l   -28(a6), a0                         
0164  10bc00ff     move.b   #255, (a0)                          
0168  4efaffe4     jmp      $14e(pc)                            ; pc -> 014e
016c  42aeffe4     clr.l    -28(a6)                             
0170  0cae00000007 cmpi.l   #7, -28(a6)                         
0178  6c00004e     bge.w    $1c8                                
017c  4efa000a     jmp      $188(pc)                            ; pc -> 0188
0180  54aeffe4     addq.l   #2, -28(a6)                         
0184  4efaffea     jmp      $170(pc)                            ; pc -> 0170
0188  41edeb28     lea.l    -$14d8(a5), a0                      
018c  d1eeffe4     adda.l   -28(a6), a0                         
0190  10bc0055     move.b   #85, (a0)                           
0194  202effe4     move.l   -28(a6), d0                         
0198  5280         addq.l   #1, d0                              
019a  41edeb28     lea.l    -$14d8(a5), a0                      
019e  d1c0         adda.l   d0, a0                              
01a0  10bc00aa     move.b   #170, (a0)                          
01a4  1b6efffbfda8 move.b   -5(a6), -$258(a5)                   
01aa  41edeb38     lea.l    -$14c8(a5), a0                      
01ae  d1eeffe4     adda.l   -28(a6), a0                         
01b2  10bc00aa     move.b   #170, (a0)                          
01b6  202effe4     move.l   -28(a6), d0                         
01ba  5280         addq.l   #1, d0                              
01bc  41edeb38     lea.l    -$14c8(a5), a0                      
01c0  d1c0         adda.l   d0, a0                              
01c2  4210         clr.b    (a0)                                
01c4  4efaffba     jmp      $180(pc)                            ; pc -> 0180
01c8  4eba0184     jsr      $34e(pc)                            ; pc -> 034e
01cc  4eba002e     jsr      $1fc(pc)                            ; pc -> 01fc
01d0  203c000003e8 move.l   #1000, d0                           
01d6  4ead01da     jsr      $1da(a5)                            ; -> CODE1:5164 (jt 55)
01da  4eba01b2     jsr      $38e(pc)                            ; pc -> 038e
01de  203c000005dc move.l   #1500, d0                           
01e4  4ead01da     jsr      $1da(a5)                            ; -> CODE1:5164 (jt 55)
01e8  4ead00ea     jsr      $ea(a5)                             ; -> CODE1:1b50 (jt 25)
01ec  4eba01e0     jsr      $3ce(pc)                            ; pc -> 03ce
01f0  2f2effec     move.l   -20(a6), -(a7)                      
01f4  a914         _DisposWindow                                ; trap $a914
01f6  4e5e         unlk     a6                                  
01f8  588f         addq.l   #4, a7                              
01fa  4e75         rts                                          

; ---- CODE3:01fc ----
01fc  42a7         clr.l    -(a7)                               
01fe  4e56fff4     link.w   a6, #65524                          
0202  3f3c0008     move.w   #8, -(a7)                           
0206  a89c         _PenMode                                     ; trap $a89c
0208  486deb20     pea.l    -$14e0(a5)                          
020c  a89d         _PenPat                                      ; trap $a89d
020e  3f3c00f8     move.w   #248, -(a7)                         
0212  3f3c00c2     move.w   #194, -(a7)                         
0216  a893         _MoveTo                                      ; trap $a893
0218  3f3c00e8     move.w   #232, -(a7)                         
021c  3f3c00e2     move.w   #226, -(a7)                         
0220  a891         _LineTo                                      ; trap $a891
0222  3f3c0108     move.w   #264, -(a7)                         
0226  3f3c00e2     move.w   #226, -(a7)                         
022a  a891         _LineTo                                      ; trap $a891
022c  3f3c00f8     move.w   #248, -(a7)                         
0230  3f3c00c2     move.w   #194, -(a7)                         
0234  a891         _LineTo                                      ; trap $a891
0236  3f3c0002     move.w   #2, -(a7)                           
023a  3f3c0002     move.w   #2, -(a7)                           
023e  a89b         _PenSize                                     ; trap $a89b
0240  3f3c0028     move.w   #40, -(a7)                          
0244  3f3c00d2     move.w   #210, -(a7)                         
0248  a893         _MoveTo                                      ; trap $a893
024a  2d7c00000001 move.l   #1, -8(a6)                          
0252  0cae000000c8 cmpi.l   #200, -8(a6)                        
025a  6c00004a     bge.w    $2a6                                
025e  4efa0010     jmp      $270(pc)                            ; pc -> 0270 "?<"
0262  52aefff8     addq.l   #1, -8(a6)                          
0266  202efff8     move.l   -8(a6), d0                          
026a  5380         subq.l   #1, d0                              
026c  4efaffe4     jmp      $252(pc)                            ; pc -> 0252
0270  3f3c0001     move.w   #1, -(a7)                           
0274  4267         clr.w    -(a7)                               
0276  a892         _Line                                        ; trap $a892
0278  2d7c00000001 move.l   #1, -12(a6)                         
0280  0cae00000064 cmpi.l   #100, -12(a6)                       
0288  6c000018     bge.w    $2a2                                
028c  4efa0010     jmp      $29e(pc)                            ; pc -> 029e
0290  52aefff4     addq.l   #1, -12(a6)                         
0294  202efff4     move.l   -12(a6), d0                         
0298  5380         subq.l   #1, d0                              
029a  4efaffe4     jmp      $280(pc)                            ; pc -> 0280
029e  4efafff0     jmp      $290(pc)                            ; pc -> 0290
02a2  4efaffbe     jmp      $262(pc)                            ; pc -> 0262
02a6  3f3c0002     move.w   #2, -(a7)                           
02aa  3f3c0002     move.w   #2, -(a7)                           
02ae  a89b         _PenSize                                     ; trap $a89b
02b0  2d7c00000001 move.l   #1, -8(a6)                          
02b8  0cae0000001d cmpi.l   #29, -8(a6)                         
02c0  6c000086     bge.w    $348                                
02c4  4efa0010     jmp      $2d6(pc)                            ; pc -> 02d6
02c8  52aefff8     addq.l   #1, -8(a6)                          
02cc  202efff8     move.l   -8(a6), d0                          
02d0  5380         subq.l   #1, d0                              
02d2  4efaffe4     jmp      $2b8(pc)                            ; pc -> 02b8
02d6  486deb20     pea.l    -$14e0(a5)                          
02da  a89d         _PenPat                                      ; trap $a89d
02dc  3f3c0100     move.w   #256, -(a7)                         
02e0  3f3c00d2     move.w   #210, -(a7)                         
02e4  a893         _MoveTo                                      ; trap $a893
02e6  3f3c01f4     move.w   #500, -(a7)                         
02ea  203c000000b6 move.l   #182, d0                            
02f0  90aefff8     sub.l    -8(a6), d0                          
02f4  3f00         move.w   d0, -(a7)                           
02f6  a891         _LineTo                                      ; trap $a891
02f8  486deb28     pea.l    -$14d8(a5)                          
02fc  a89d         _PenPat                                      ; trap $a89d
02fe  3f3c0100     move.w   #256, -(a7)                         
0302  3f3c00d2     move.w   #210, -(a7)                         
0306  a893         _MoveTo                                      ; trap $a893
0308  3f3c01f4     move.w   #500, -(a7)                         
030c  202efff8     move.l   -8(a6), d0                          
0310  0680000000b6 addi.l   #182, d0                            
0316  3f00         move.w   d0, -(a7)                           
0318  a891         _LineTo                                      ; trap $a891
031a  2d7c00000001 move.l   #1, -12(a6)                         
0322  0cae00000190 cmpi.l   #400, -12(a6)                       
032a  6c000018     bge.w    $344                                
032e  4efa0010     jmp      $340(pc)                            ; pc -> 0340
0332  52aefff4     addq.l   #1, -12(a6)                         
0336  202efff4     move.l   -12(a6), d0                         
033a  5380         subq.l   #1, d0                              
033c  4efaffe4     jmp      $322(pc)                            ; pc -> 0322
0340  4efafff0     jmp      $332(pc)                            ; pc -> 0332
0344  4efaff82     jmp      $2c8(pc)                            ; pc -> 02c8
0348  4e5e         unlk     a6                                  
034a  588f         addq.l   #4, a7                              
034c  4e75         rts                                          

; ---- CODE3:034e ----
034e  42a7         clr.l    -(a7)                               
0350  4e56fff0     link.w   a6, #65520                          
0354  486efff4     pea.l    -12(a6)                             
0358  3f3c0035     move.w   #53, -(a7)                          
035c  3f3c003c     move.w   #60, -(a7)                          
0360  3f3c01ca     move.w   #458, -(a7)                         
0364  3f3c00a1     move.w   #161, -(a7)                         
0368  a8a7         _SetRect                                     ; trap $a8a7
036a  42a7         clr.l    -(a7)                               
036c  3f3c0014     move.w   #20, -(a7)                          
0370  a9bc         _GetPicture                                  ; trap $a9bc
0372  205f         movea.l  (a7)+, a0                           
0374  2d48fff0     move.l   a0, -16(a6)                         
0378  2f2efff0     move.l   -16(a6), -(a7)                      
037c  486efff4     pea.l    -12(a6)                             
0380  a8f6         _DrawPicture                                 ; trap $a8f6
0382  2f2efff0     move.l   -16(a6), -(a7)                      
0386  a8f5         _KillPicture                                 ; trap $a8f5
0388  4e5e         unlk     a6                                  
038a  588f         addq.l   #4, a7                              
038c  4e75         rts                                          

; ---- CODE3:038e ----
038e  42a7         clr.l    -(a7)                               
0390  4e56fff0     link.w   a6, #65520                          
0394  486efff4     pea.l    -12(a6)                             
0398  3f3c009c     move.w   #156, -(a7)                         
039c  3f3c00fa     move.w   #250, -(a7)                         
03a0  3f3c0164     move.w   #356, -(a7)                         
03a4  3f3c0124     move.w   #292, -(a7)                         
03a8  a8a7         _SetRect                                     ; trap $a8a7
03aa  42a7         clr.l    -(a7)                               
03ac  3f3c0015     move.w   #21, -(a7)                          
03b0  a9bc         _GetPicture                                  ; trap $a9bc
03b2  205f         movea.l  (a7)+, a0                           
03b4  2d48fff0     move.l   a0, -16(a6)                         
03b8  2f2efff0     move.l   -16(a6), -(a7)                      
03bc  486efff4     pea.l    -12(a6)                             
03c0  a8f6         _DrawPicture                                 ; trap $a8f6
03c2  2f2efff0     move.l   -16(a6), -(a7)                      
03c6  a8f5         _KillPicture                                 ; trap $a8f5
03c8  4e5e         unlk     a6                                  
03ca  588f         addq.l   #4, a7                              
03cc  4e75         rts                                          

; ---- CODE3:03ce ----
03ce  42a7         clr.l    -(a7)                               
03d0  4e56ffe8     link.w   a6, #65512                          
03d4  42a7         clr.l    -(a7)                               
03d6  a8d8         _NewRgn                                      ; trap $a8d8
03d8  205f         movea.l  (a7)+, a0                           
03da  2d48ffec     move.l   a0, -20(a6)                         
03de  486efff4     pea.l    -12(a6)                             
03e2  3f3c0030     move.w   #48, -(a7)                          
03e6  3f3c004f     move.w   #79, -(a7)                          
03ea  3f3c01d0     move.w   #464, -(a7)                         
03ee  3f3c010f     move.w   #271, -(a7)                         
03f2  a8a7         _SetRect                                     ; trap $a8a7
03f4  42a7         clr.l    -(a7)                               
03f6  3f3c0016     move.w   #22, -(a7)                          
03fa  a9bc         _GetPicture                                  ; trap $a9bc
03fc  205f         movea.l  (a7)+, a0                           
03fe  2d48fff0     move.l   a0, -16(a6)                         
0402  2f2efff0     move.l   -16(a6), -(a7)                      
0406  486efff4     pea.l    -12(a6)                             
040a  a8f6         _DrawPicture                                 ; trap $a8f6
040c  486efff4     pea.l    -12(a6)                             
0410  3f3c0030     move.w   #48, -(a7)                          
0414  3f3c004f     move.w   #79, -(a7)                          
0418  3f3c01d0     move.w   #464, -(a7)                         
041c  3f3c0156     move.w   #342, -(a7)                         
0420  a8a7         _SetRect                                     ; trap $a8a7
0422  203c0000076c move.l   #1900, d0                           
0428  4ead01da     jsr      $1da(a5)                            ; -> CODE1:5164 (jt 55)
042c  42aeffe8     clr.l    -24(a6)                             
0430  0cae00000108 cmpi.l   #264, -24(a6)                       
0438  6c000028     bge.w    $462                                
043c  4efa0010     jmp      $44e(pc)                            ; pc -> 044e
0440  52aeffe8     addq.l   #1, -24(a6)                         
0444  202effe8     move.l   -24(a6), d0                         
0448  5380         subq.l   #1, d0                              
044a  4efaffe4     jmp      $430(pc)                            ; pc -> 0430
044e  486efff4     pea.l    -12(a6)                             
0452  4267         clr.w    -(a7)                               
0454  3f3c0001     move.w   #1, -(a7)                           
0458  2f2effec     move.l   -20(a6), -(a7)                      
045c  a8ef         _ScrollRect                                  ; trap $a8ef
045e  4efaffe0     jmp      $440(pc)                            ; pc -> 0440
0462  2f2efff0     move.l   -16(a6), -(a7)                      
0466  a8f5         _KillPicture                                 ; trap $a8f5
0468  2f2effec     move.l   -20(a6), -(a7)                      
046c  a8d9         _DisposRgn                                   ; trap $a8d9
046e  4e5e         unlk     a6                                  
0470  588f         addq.l   #4, a7                              
0472  4e75         rts                                          

; ---- CODE3:0474 ----
0474  42a7         clr.l    -(a7)                               
0476  4e56fffc     link.w   a6, #65532                          
047a  42a7         clr.l    -(a7)                               
047c  a97b         _InitDialogs                                 ; trap $a97b
047e  a930         _InitMenus                                   ; trap $a930
0480  a9cc         _TEInit                                      ; trap $a9cc
0482  4eba0010     jsr      $494(pc)                            ; pc -> 0494
0486  4eba0070     jsr      $4f8(pc)                            ; pc -> 04f8
048a  4eba01e0     jsr      $66c(pc)                            ; pc -> 066c
048e  4e5e         unlk     a6                                  
0490  588f         addq.l   #4, a7                              
0492  4e75         rts                                          

; ---- CODE3:0494 ----
0494  42a7         clr.l    -(a7)                               
0496  4e56fff8     link.w   a6, #65528                          
049a  42aefff8     clr.l    -8(a6)                              
049e  0cae00000008 cmpi.l   #8, -8(a6)                          
04a6  6c00003e     bge.w    $4e6                                
04aa  4efa0010     jmp      $4bc(pc)                            ; pc -> 04bc
04ae  52aefff8     addq.l   #1, -8(a6)                          
04b2  202efff8     move.l   -8(a6), d0                          
04b6  5380         subq.l   #1, d0                              
04b8  4efaffe4     jmp      $49e(pc)                            ; pc -> 049e
04bc  42a7         clr.l    -(a7)                               
04be  202efff8     move.l   -8(a6), d0                          
04c2  0680000000c8 addi.l   #200, d0                            
04c8  3f00         move.w   d0, -(a7)                           
04ca  a9bf         _GetRMenu                                    ; trap $a9bf
04cc  205f         movea.l  (a7)+, a0                           
04ce  43edea00     lea.l    -$1600(a5), a1                      
04d2  202efff8     move.l   -8(a6), d0                          
04d6  e588         lsl.l    #2, d0                              
04d8  d3c0         adda.l   d0, a1                              
04da  2288         move.l   a0, (a1)                            
04dc  2f08         move.l   a0, -(a7)                           
04de  4267         clr.w    -(a7)                               
04e0  a935         _InsertMenu                                  ; trap $a935
04e2  4efaffca     jmp      $4ae(pc)                            ; pc -> 04ae
04e6  2f2dea00     move.l   -$1600(a5), -(a7)                   
04ea  2f3c44525652 move.l   #1146246738, -(a7)                  
04f0  a94d         _AddResMenu                                  ; trap $a94d
04f2  4e5e         unlk     a6                                  
04f4  588f         addq.l   #4, a7                              
04f6  4e75         rts                                          

; ---- CODE3:04f8 ----
04f8  42a7         clr.l    -(a7)                               
04fa  4e56fffc     link.w   a6, #65532                          
04fe  486dea90     pea.l    -$1570(a5)                          
0502  3f3c0062     move.w   #98, -(a7)                          
0506  3f3c00b5     move.w   #181, -(a7)                         
050a  3f3c0072     move.w   #114, -(a7)                         
050e  3f3c00ca     move.w   #202, -(a7)                         
0512  a8a7         _SetRect                                     ; trap $a8a7
0514  486dea98     pea.l    -$1568(a5)                          
0518  3f3c00c9     move.w   #201, -(a7)                         
051c  3f3c00b3     move.w   #179, -(a7)                         
0520  3f3c00da     move.w   #218, -(a7)                         
0524  3f3c00c7     move.w   #199, -(a7)                         
0528  a8a7         _SetRect                                     ; trap $a8a7
052a  486deaa0     pea.l    -$1560(a5)                          
052e  3f3c00ff     move.w   #255, -(a7)                         
0532  3f3c00c1     move.w   #193, -(a7)                         
0536  3f3c0116     move.w   #278, -(a7)                         
053a  3f3c00d2     move.w   #210, -(a7)                         
053e  a8a7         _SetRect                                     ; trap $a8a7
0540  486deaa8     pea.l    -$1558(a5)                          
0544  3f3c002f     move.w   #47, -(a7)                          
0548  3f3c0089     move.w   #137, -(a7)                         
054c  3f3c003f     move.w   #63, -(a7)                          
0550  3f3c009b     move.w   #155, -(a7)                         
0554  a8a7         _SetRect                                     ; trap $a8a7
0556  486deab0     pea.l    -$1550(a5)                          
055a  3f3c00bd     move.w   #189, -(a7)                         
055e  3f3c007d     move.w   #125, -(a7)                         
0562  3f3c00ce     move.w   #206, -(a7)                         
0566  3f3c008f     move.w   #143, -(a7)                         
056a  a8a7         _SetRect                                     ; trap $a8a7
056c  486deab8     pea.l    -$1548(a5)                          
0570  3f3c00fb     move.w   #251, -(a7)                         
0574  3f3c0082     move.w   #130, -(a7)                         
0578  3f3c010d     move.w   #269, -(a7)                         
057c  3f3c0097     move.w   #151, -(a7)                         
0580  a8a7         _SetRect                                     ; trap $a8a7
0582  486deac0     pea.l    -$1540(a5)                          
0586  3f3c0020     move.w   #32, -(a7)                          
058a  3f3c0051     move.w   #81, -(a7)                          
058e  3f3c0033     move.w   #51, -(a7)                          
0592  3f3c0064     move.w   #100, -(a7)                         
0596  a8a7         _SetRect                                     ; trap $a8a7
0598  486deac8     pea.l    -$1538(a5)                          
059c  3f3c009b     move.w   #155, -(a7)                         
05a0  3f3c0051     move.w   #81, -(a7)                          
05a4  3f3c00ac     move.w   #172, -(a7)                         
05a8  3f3c0064     move.w   #100, -(a7)                         
05ac  a8a7         _SetRect                                     ; trap $a8a7
05ae  486dead0     pea.l    -$1530(a5)                          
05b2  3f3c00cc     move.w   #204, -(a7)                         
05b6  3f3c0049     move.w   #73, -(a7)                          
05ba  3f3c00dc     move.w   #220, -(a7)                         
05be  3f3c005c     move.w   #92, -(a7)                          
05c2  a8a7         _SetRect                                     ; trap $a8a7
05c4  486dead8     pea.l    -$1528(a5)                          
05c8  3f3c002a     move.w   #42, -(a7)                          
05cc  3f3c000b     move.w   #11, -(a7)                          
05d0  3f3c003e     move.w   #62, -(a7)                          
05d4  3f3c001f     move.w   #31, -(a7)                          
05d8  a8a7         _SetRect                                     ; trap $a8a7
05da  486deae0     pea.l    -$1520(a5)                          
05de  3f3c0093     move.w   #147, -(a7)                         
05e2  3f3c001a     move.w   #26, -(a7)                          
05e6  3f3c00a6     move.w   #166, -(a7)                         
05ea  3f3c002d     move.w   #45, -(a7)                          
05ee  a8a7         _SetRect                                     ; trap $a8a7
05f0  486deae8     pea.l    -$1518(a5)                          
05f4  3f3c00bf     move.w   #191, -(a7)                         
05f8  3f3c000c     move.w   #12, -(a7)                          
05fc  3f3c00cd     move.w   #205, -(a7)                         
0600  3f3c0023     move.w   #35, -(a7)                          
0604  a8a7         _SetRect                                     ; trap $a8a7
0606  2b7c00000002 move.l   #2, -$14c0(a5)                      
060e  2b7c00000004 move.l   #4, -$14bc(a5)                      
0616  2b7c00000005 move.l   #5, -$14b8(a5)                      
061e  2b7c00000006 move.l   #6, -$14b4(a5)                      
0626  2b7c00000009 move.l   #9, -$14b0(a5)                      
062e  2b7c0000000a move.l   #10, -$14ac(a5)                     
0636  2b7c0000000b move.l   #11, -$14a8(a5)                     
063e  2b7c0000000d move.l   #13, -$14a4(a5)                     
0646  2b7c0000000e move.l   #14, -$14a0(a5)                     
064e  2b7c00000010 move.l   #16, -$149c(a5)                     
0656  2b7c00000012 move.l   #18, -$1498(a5)                     
065e  2b7c00000013 move.l   #19, -$1494(a5)                     
0666  4e5e         unlk     a6                                  
0668  588f         addq.l   #4, a7                              
066a  4e75         rts                                          

; ---- CODE3:066c ----
066c  42a7         clr.l    -(a7)                               
066e  4e56ffd8     link.w   a6, #65496                          
0672  42a7         clr.l    -(a7)                               
0674  a8d8         _NewRgn                                      ; trap $a8d8
0676  205f         movea.l  (a7)+, a0                           
0678  2d48ffe8     move.l   a0, -24(a6)                         
067c  a8da         _OpenRgn                                     ; trap $a8da
067e  486efff4     pea.l    -12(a6)                             
0682  3f3c0012     move.w   #18, -(a7)                          
0686  4267         clr.w    -(a7)                               
0688  3f3c007e     move.w   #126, -(a7)                         
068c  3f3c006e     move.w   #110, -(a7)                         
0690  a8a7         _SetRect                                     ; trap $a8a7
0692  486efff4     pea.l    -12(a6)                             
0696  a8b7         _FrameOval                                   ; trap $a8b7
0698  2f2effe8     move.l   -24(a6), -(a7)                      
069c  a8db         _CloseRgn                                    ; trap $a8db
069e  42a7         clr.l    -(a7)                               
06a0  a8d8         _NewRgn                                      ; trap $a8d8
06a2  205f         movea.l  (a7)+, a0                           
06a4  2d48ffe4     move.l   a0, -28(a6)                         
06a8  a8da         _OpenRgn                                     ; trap $a8da
06aa  486efff4     pea.l    -12(a6)                             
06ae  3f3c0048     move.w   #72, -(a7)                          
06b2  4267         clr.w    -(a7)                               
06b4  3f3c01b4     move.w   #436, -(a7)                         
06b8  3f3c006e     move.w   #110, -(a7)                         
06bc  a8a7         _SetRect                                     ; trap $a8a7
06be  486efff4     pea.l    -12(a6)                             
06c2  a8a1         _FrameRect                                   ; trap $a8a1
06c4  2f2effe4     move.l   -28(a6), -(a7)                      
06c8  a8db         _CloseRgn                                    ; trap $a8db
06ca  42a7         clr.l    -(a7)                               
06cc  a8d8         _NewRgn                                      ; trap $a8d8
06ce  205f         movea.l  (a7)+, a0                           
06d0  2d48ffdc     move.l   a0, -36(a6)                         
06d4  2f2effe8     move.l   -24(a6), -(a7)                      
06d8  2f2effe4     move.l   -28(a6), -(a7)                      
06dc  2f2effdc     move.l   -36(a6), -(a7)                      
06e0  a8e5         _UnionRgn                                    ; trap $a8e5
06e2  42a7         clr.l    -(a7)                               
06e4  a8d8         _NewRgn                                      ; trap $a8d8
06e6  205f         movea.l  (a7)+, a0                           
06e8  2d48ffe0     move.l   a0, -32(a6)                         
06ec  a8da         _OpenRgn                                     ; trap $a8da
06ee  486efff4     pea.l    -12(a6)                             
06f2  3f3c017e     move.w   #382, -(a7)                         
06f6  4267         clr.w    -(a7)                               
06f8  3f3c01ea     move.w   #490, -(a7)                         
06fc  3f3c006e     move.w   #110, -(a7)                         
0700  a8a7         _SetRect                                     ; trap $a8a7
0702  486efff4     pea.l    -12(a6)                             
0706  a8b7         _FrameOval                                   ; trap $a8b7
0708  2f2effe0     move.l   -32(a6), -(a7)                      
070c  a8db         _CloseRgn                                    ; trap $a8db
070e  42a7         clr.l    -(a7)                               
0710  a8d8         _NewRgn                                      ; trap $a8d8
0712  205f         movea.l  (a7)+, a0                           
0714  2b48eafc     move.l   a0, -$1504(a5)                      
0718  2f2effdc     move.l   -36(a6), -(a7)                      
071c  2f2effe0     move.l   -32(a6), -(a7)                      
0720  2f2deafc     move.l   -$1504(a5), -(a7)                   
0724  a8e5         _UnionRgn                                    ; trap $a8e5
0726  42a7         clr.l    -(a7)                               
0728  a8d8         _NewRgn                                      ; trap $a8d8
072a  205f         movea.l  (a7)+, a0                           
072c  2b48eb18     move.l   a0, -$14e8(a5)                      
0730  a8da         _OpenRgn                                     ; trap $a8da
0732  3f3c01b9     move.w   #441, -(a7)                         
0736  3f3c002a     move.w   #42, -(a7)                          
073a  a893         _MoveTo                                      ; trap $a893
073c  3f3c01c6     move.w   #454, -(a7)                         
0740  3f3c001f     move.w   #31, -(a7)                          
0744  a891         _LineTo                                      ; trap $a891
0746  3f3c01d2     move.w   #466, -(a7)                         
074a  3f3c002a     move.w   #42, -(a7)                          
074e  a891         _LineTo                                      ; trap $a891
0750  3f3c01b9     move.w   #441, -(a7)                         
0754  3f3c002a     move.w   #42, -(a7)                          
0758  a891         _LineTo                                      ; trap $a891
075a  2f2deb18     move.l   -$14e8(a5), -(a7)                   
075e  a8db         _CloseRgn                                    ; trap $a8db
0760  42a7         clr.l    -(a7)                               
0762  a8d8         _NewRgn                                      ; trap $a8d8
0764  205f         movea.l  (a7)+, a0                           
0766  2b48eb10     move.l   a0, -$14f0(a5)                      
076a  a8da         _OpenRgn                                     ; trap $a8da
076c  3f3c01b9     move.w   #441, -(a7)                         
0770  3f3c0011     move.w   #17, -(a7)                          
0774  a893         _MoveTo                                      ; trap $a893
0776  3f3c01c6     move.w   #454, -(a7)                         
077a  3f3c001e     move.w   #30, -(a7)                          
077e  a891         _LineTo                                      ; trap $a891
0780  3f3c01d2     move.w   #466, -(a7)                         
0784  3f3c0011     move.w   #17, -(a7)                          
0788  a891         _LineTo                                      ; trap $a891
078a  3f3c01b9     move.w   #441, -(a7)                         
078e  3f3c0011     move.w   #17, -(a7)                          
0792  a891         _LineTo                                      ; trap $a891
0794  2f2deb10     move.l   -$14f0(a5), -(a7)                   
0798  a8db         _CloseRgn                                    ; trap $a8db
079a  42a7         clr.l    -(a7)                               
079c  a8d8         _NewRgn                                      ; trap $a8d8
079e  205f         movea.l  (a7)+, a0                           
07a0  2b48eb1c     move.l   a0, -$14e4(a5)                      
07a4  a8da         _OpenRgn                                     ; trap $a8da
07a6  3f3c01b9     move.w   #441, -(a7)                         
07aa  3f3c002a     move.w   #42, -(a7)                          
07ae  a893         _MoveTo                                      ; trap $a893
07b0  3f3c01c6     move.w   #454, -(a7)                         
07b4  3f3c001e     move.w   #30, -(a7)                          
07b8  a891         _LineTo                                      ; trap $a891
07ba  3f3c01b9     move.w   #441, -(a7)                         
07be  3f3c0011     move.w   #17, -(a7)                          
07c2  a891         _LineTo                                      ; trap $a891
07c4  3f3c01b9     move.w   #441, -(a7)                         
07c8  3f3c002a     move.w   #42, -(a7)                          
07cc  a891         _LineTo                                      ; trap $a891
07ce  2f2deb1c     move.l   -$14e4(a5), -(a7)                   
07d2  a8db         _CloseRgn                                    ; trap $a8db
07d4  42a7         clr.l    -(a7)                               
07d6  a8d8         _NewRgn                                      ; trap $a8d8
07d8  205f         movea.l  (a7)+, a0                           
07da  2b48eb14     move.l   a0, -$14ec(a5)                      
07de  a8da         _OpenRgn                                     ; trap $a8da
07e0  3f3c01d2     move.w   #466, -(a7)                         
07e4  3f3c002a     move.w   #42, -(a7)                          
07e8  a893         _MoveTo                                      ; trap $a893
07ea  3f3c01c7     move.w   #455, -(a7)                         
07ee  3f3c001e     move.w   #30, -(a7)                          
07f2  a891         _LineTo                                      ; trap $a891
07f4  3f3c01d2     move.w   #466, -(a7)                         
07f8  3f3c0011     move.w   #17, -(a7)                          
07fc  a891         _LineTo                                      ; trap $a891
07fe  3f3c01d2     move.w   #466, -(a7)                         
0802  3f3c002a     move.w   #42, -(a7)                          
0806  a891         _LineTo                                      ; trap $a891
0808  2f2deb14     move.l   -$14ec(a5), -(a7)                   
080c  a8db         _CloseRgn                                    ; trap $a8db
080e  42a7         clr.l    -(a7)                               
0810  a8d8         _NewRgn                                      ; trap $a8d8
0812  205f         movea.l  (a7)+, a0                           
0814  2b48eb08     move.l   a0, -$14f8(a5)                      
0818  a8da         _OpenRgn                                     ; trap $a8da
081a  3f3c019b     move.w   #411, -(a7)                         
081e  3f3c0027     move.w   #39, -(a7)                          
0822  a893         _MoveTo                                      ; trap $a893
0824  3f3c019b     move.w   #411, -(a7)                         
0828  3f3c001d     move.w   #29, -(a7)                          
082c  a891         _LineTo                                      ; trap $a891
082e  3f3c01a0     move.w   #416, -(a7)                         
0832  3f3c001d     move.w   #29, -(a7)                          
0836  a891         _LineTo                                      ; trap $a891
0838  3f3c0194     move.w   #404, -(a7)                         
083c  3f3c0011     move.w   #17, -(a7)                          
0840  a891         _LineTo                                      ; trap $a891
0842  3f3c0188     move.w   #392, -(a7)                         
0846  3f3c001d     move.w   #29, -(a7)                          
084a  a891         _LineTo                                      ; trap $a891
084c  3f3c018e     move.w   #398, -(a7)                         
0850  3f3c001d     move.w   #29, -(a7)                          
0854  a891         _LineTo                                      ; trap $a891
0856  3f3c018e     move.w   #398, -(a7)                         
085a  3f3c0027     move.w   #39, -(a7)                          
085e  a891         _LineTo                                      ; trap $a891
0860  3f3c019b     move.w   #411, -(a7)                         
0864  3f3c0027     move.w   #39, -(a7)                          
0868  a891         _LineTo                                      ; trap $a891
086a  2f2deb08     move.l   -$14f8(a5), -(a7)                   
086e  a8db         _CloseRgn                                    ; trap $a8db
0870  42a7         clr.l    -(a7)                               
0872  a8d8         _NewRgn                                      ; trap $a8d8
0874  205f         movea.l  (a7)+, a0                           
0876  2b48eb0c     move.l   a0, -$14f4(a5)                      
087a  a8da         _OpenRgn                                     ; trap $a8da
087c  3f3c019b     move.w   #411, -(a7)                         
0880  3f3c003a     move.w   #58, -(a7)                          
0884  a893         _MoveTo                                      ; trap $a893
0886  3f3c019b     move.w   #411, -(a7)                         
088a  3f3c0044     move.w   #68, -(a7)                          
088e  a891         _LineTo                                      ; trap $a891
0890  3f3c01a0     move.w   #416, -(a7)                         
0894  3f3c0044     move.w   #68, -(a7)                          
0898  a891         _LineTo                                      ; trap $a891
089a  3f3c0194     move.w   #404, -(a7)                         
089e  3f3c0050     move.w   #80, -(a7)                          
08a2  a891         _LineTo                                      ; trap $a891
08a4  3f3c0188     move.w   #392, -(a7)                         
08a8  3f3c0044     move.w   #68, -(a7)                          
08ac  a891         _LineTo                                      ; trap $a891
08ae  3f3c018e     move.w   #398, -(a7)                         
08b2  3f3c0044     move.w   #68, -(a7)                          
08b6  a891         _LineTo                                      ; trap $a891
08b8  3f3c018e     move.w   #398, -(a7)                         
08bc  3f3c003a     move.w   #58, -(a7)                          
08c0  a891         _LineTo                                      ; trap $a891
08c2  3f3c019b     move.w   #411, -(a7)                         
08c6  3f3c003a     move.w   #58, -(a7)                          
08ca  a891         _LineTo                                      ; trap $a891
08cc  2f2deb0c     move.l   -$14f4(a5), -(a7)                   
08d0  a8db         _CloseRgn                                    ; trap $a8db
08d2  42a7         clr.l    -(a7)                               
08d4  a8d8         _NewRgn                                      ; trap $a8d8
08d6  205f         movea.l  (a7)+, a0                           
08d8  2b48eb00     move.l   a0, -$1500(a5)                      
08dc  a8da         _OpenRgn                                     ; trap $a8da
08de  3f3c018b     move.w   #395, -(a7)                         
08e2  3f3c002a     move.w   #42, -(a7)                          
08e6  a893         _MoveTo                                      ; trap $a893
08e8  3f3c0181     move.w   #385, -(a7)                         
08ec  3f3c002a     move.w   #42, -(a7)                          
08f0  a891         _LineTo                                      ; trap $a891
08f2  3f3c0181     move.w   #385, -(a7)                         
08f6  3f3c0024     move.w   #36, -(a7)                          
08fa  a891         _LineTo                                      ; trap $a891
08fc  3f3c0174     move.w   #372, -(a7)                         
0900  3f3c0030     move.w   #48, -(a7)                          
0904  a891         _LineTo                                      ; trap $a891
0906  3f3c0181     move.w   #385, -(a7)                         
090a  3f3c003c     move.w   #60, -(a7)                          
090e  a891         _LineTo                                      ; trap $a891
0910  3f3c0181     move.w   #385, -(a7)                         
0914  3f3c0037     move.w   #55, -(a7)                          
0918  a891         _LineTo                                      ; trap $a891
091a  3f3c018b     move.w   #395, -(a7)                         
091e  3f3c0037     move.w   #55, -(a7)                          
0922  a891         _LineTo                                      ; trap $a891
0924  3f3c018b     move.w   #395, -(a7)                         
0928  3f3c002a     move.w   #42, -(a7)                          
092c  a891         _LineTo                                      ; trap $a891
092e  2f2deb00     move.l   -$1500(a5), -(a7)                   
0932  a8db         _CloseRgn                                    ; trap $a8db
0934  42a7         clr.l    -(a7)                               
0936  a8d8         _NewRgn                                      ; trap $a8d8
0938  205f         movea.l  (a7)+, a0                           
093a  2b48eb04     move.l   a0, -$14fc(a5)                      
093e  a8da         _OpenRgn                                     ; trap $a8da
0940  3f3c019e     move.w   #414, -(a7)                         
0944  3f3c002a     move.w   #42, -(a7)                          
0948  a893         _MoveTo                                      ; trap $a893
094a  3f3c01a8     move.w   #424, -(a7)                         
094e  3f3c002a     move.w   #42, -(a7)                          
0952  a891         _LineTo                                      ; trap $a891
0954  3f3c01a8     move.w   #424, -(a7)                         
0958  3f3c0025     move.w   #37, -(a7)                          
095c  a891         _LineTo                                      ; trap $a891
095e  3f3c01b4     move.w   #436, -(a7)                         
0962  3f3c0030     move.w   #48, -(a7)                          
0966  a891         _LineTo                                      ; trap $a891
0968  3f3c01a8     move.w   #424, -(a7)                         
096c  3f3c003c     move.w   #60, -(a7)                          
0970  a891         _LineTo                                      ; trap $a891
0972  3f3c01a8     move.w   #424, -(a7)                         
0976  3f3c0037     move.w   #55, -(a7)                          
097a  a891         _LineTo                                      ; trap $a891
097c  3f3c019e     move.w   #414, -(a7)                         
0980  3f3c0037     move.w   #55, -(a7)                          
0984  a891         _LineTo                                      ; trap $a891
0986  3f3c019e     move.w   #414, -(a7)                         
098a  3f3c002a     move.w   #42, -(a7)                          
098e  a891         _LineTo                                      ; trap $a891
0990  2f2deb04     move.l   -$14fc(a5), -(a7)                   
0994  a8db         _CloseRgn                                    ; trap $a8db
0996  486dea68     pea.l    -$1598(a5)                          
099a  3f3c00ec     move.w   #236, -(a7)                         
099e  3f3c002a     move.w   #42, -(a7)                          
09a2  3f3c014a     move.w   #330, -(a7)                         
09a6  3f3c0054     move.w   #84, -(a7)                          
09aa  a8a7         _SetRect                                     ; trap $a8a7
09ac  486dea70     pea.l    -$1590(a5)                          
09b0  3f3c0154     move.w   #340, -(a7)                         
09b4  3f3c0015     move.w   #21, -(a7)                          
09b8  3f3c0172     move.w   #370, -(a7)                         
09bc  3f3c004a     move.w   #74, -(a7)                          
09c0  a8a7         _SetRect                                     ; trap $a8a7
09c2  486dea78     pea.l    -$1588(a5)                          
09c6  3f3c0175     move.w   #373, -(a7)                         
09ca  3f3c0011     move.w   #17, -(a7)                          
09ce  3f3c01b3     move.w   #435, -(a7)                         
09d2  3f3c004f     move.w   #79, -(a7)                          
09d6  a8a7         _SetRect                                     ; trap $a8a7
09d8  486dea80     pea.l    -$1580(a5)                          
09dc  3f3c01b9     move.w   #441, -(a7)                         
09e0  3f3c0011     move.w   #17, -(a7)                          
09e4  3f3c01e3     move.w   #483, -(a7)                         
09e8  3f3c002a     move.w   #42, -(a7)                          
09ec  a8a7         _SetRect                                     ; trap $a8a7
09ee  486dea88     pea.l    -$1578(a5)                          
09f2  3f3c01ba     move.w   #442, -(a7)                         
09f6  3f3c002f     move.w   #47, -(a7)                          
09fa  3f3c01e3     move.w   #483, -(a7)                         
09fe  3f3c0051     move.w   #81, -(a7)                          
0a02  a8a7         _SetRect                                     ; trap $a8a7
0a04  42a7         clr.l    -(a7)                               
0a06  a8d8         _NewRgn                                      ; trap $a8d8
0a08  205f         movea.l  (a7)+, a0                           
0a0a  2b48eaf0     move.l   a0, -$1510(a5)                      
0a0e  a8da         _OpenRgn                                     ; trap $a8da
0a10  42aeffd8     clr.l    -40(a6)                             
0a14  0cae0000000c cmpi.l   #12, -40(a6)                        
0a1c  6c00008a     bge.w    $aa8                                
0a20  4efa0010     jmp      $a32(pc)                            ; pc -> 0a32
0a24  52aeffd8     addq.l   #1, -40(a6)                         
0a28  202effd8     move.l   -40(a6), d0                         
0a2c  5380         subq.l   #1, d0                              
0a2e  4efaffe4     jmp      $a14(pc)                            ; pc -> 0a14
0a32  41edea90     lea.l    -$1570(a5), a0                      
0a36  202effd8     move.l   -40(a6), d0                         
0a3a  e788         lsl.l    #3, d0                              
0a3c  d1c0         adda.l   d0, a0                              
0a3e  2008         move.l   a0, d0                              
0a40  41eeffec     lea.l    -20(a6), a0                         
0a44  2208         move.l   a0, d1                              
0a46  4ead0072     jsr      $72(a5)                             ; -> CODE1:51b0 (jt 10)
0a4a  486effec     pea.l    -20(a6)                             
0a4e  41edea90     lea.l    -$1570(a5), a0                      
0a52  202effd8     move.l   -40(a6), d0                         
0a56  e788         lsl.l    #3, d0                              
0a58  d1c0         adda.l   d0, a0                              
0a5a  43edea90     lea.l    -$1570(a5), a1                      
0a5e  202effd8     move.l   -40(a6), d0                         
0a62  e788         lsl.l    #3, d0                              
0a64  d3c0         adda.l   d0, a1                              
0a66  30280002     move.w   2(a0), d0                           
0a6a  90690006     sub.w    6(a1), d0                           
0a6e  48c0         ext.l    d0                                  
0a70  81fc0006     divs.w   #6, d0                              
0a74  3f00         move.w   d0, -(a7)                           
0a76  41edea90     lea.l    -$1570(a5), a0                      
0a7a  202effd8     move.l   -40(a6), d0                         
0a7e  e788         lsl.l    #3, d0                              
0a80  d1c0         adda.l   d0, a0                              
0a82  43edea90     lea.l    -$1570(a5), a1                      
0a86  202effd8     move.l   -40(a6), d0                         
0a8a  e788         lsl.l    #3, d0                              
0a8c  d3c0         adda.l   d0, a1                              
0a8e  3010         move.w   (a0), d0                            
0a90  90690004     sub.w    4(a1), d0                           
0a94  48c0         ext.l    d0                                  
0a96  81fc0006     divs.w   #6, d0                              
0a9a  3f00         move.w   d0, -(a7)                           
0a9c  a8a9         _InsetRect                                   ; trap $a8a9
0a9e  486effec     pea.l    -20(a6)                             
0aa2  a8b7         _FrameOval                                   ; trap $a8b7
0aa4  4efaff7e     jmp      $a24(pc)                            ; pc -> 0a24
0aa8  2f2deaf0     move.l   -$1510(a5), -(a7)                   
0aac  a8db         _CloseRgn                                    ; trap $a8db
0aae  42a7         clr.l    -(a7)                               
0ab0  a8d8         _NewRgn                                      ; trap $a8d8
0ab2  205f         movea.l  (a7)+, a0                           
0ab4  2b48eaf4     move.l   a0, -$150c(a5)                      
0ab8  a8da         _OpenRgn                                     ; trap $a8da
0aba  42aeffd8     clr.l    -40(a6)                             
0abe  0cae0000000c cmpi.l   #12, -40(a6)                        
0ac6  6c00008a     bge.w    $b52                                
0aca  4efa0010     jmp      $adc(pc)                            ; pc -> 0adc
0ace  52aeffd8     addq.l   #1, -40(a6)                         
0ad2  202effd8     move.l   -40(a6), d0                         
0ad6  5380         subq.l   #1, d0                              
0ad8  4efaffe4     jmp      $abe(pc)                            ; pc -> 0abe
0adc  41edea90     lea.l    -$1570(a5), a0                      
0ae0  202effd8     move.l   -40(a6), d0                         
0ae4  e788         lsl.l    #3, d0                              
0ae6  d1c0         adda.l   d0, a0                              
0ae8  2008         move.l   a0, d0                              
0aea  41eeffec     lea.l    -20(a6), a0                         
0aee  2208         move.l   a0, d1                              
0af0  4ead0072     jsr      $72(a5)                             ; -> CODE1:51b0 (jt 10)
0af4  486effec     pea.l    -20(a6)                             
0af8  41edea90     lea.l    -$1570(a5), a0                      
0afc  202effd8     move.l   -40(a6), d0                         
0b00  e788         lsl.l    #3, d0                              
0b02  d1c0         adda.l   d0, a0                              
0b04  43edea90     lea.l    -$1570(a5), a1                      
0b08  202effd8     move.l   -40(a6), d0                         
0b0c  e788         lsl.l    #3, d0                              
0b0e  d3c0         adda.l   d0, a1                              
0b10  30280002     move.w   2(a0), d0                           
0b14  90690006     sub.w    6(a1), d0                           
0b18  48c0         ext.l    d0                                  
0b1a  81fc0003     divs.w   #3, d0                              
0b1e  3f00         move.w   d0, -(a7)                           
0b20  41edea90     lea.l    -$1570(a5), a0                      
0b24  202effd8     move.l   -40(a6), d0                         
0b28  e788         lsl.l    #3, d0                              
0b2a  d1c0         adda.l   d0, a0                              
0b2c  43edea90     lea.l    -$1570(a5), a1                      
0b30  202effd8     move.l   -40(a6), d0                         
0b34  e788         lsl.l    #3, d0                              
0b36  d3c0         adda.l   d0, a1                              
0b38  3010         move.w   (a0), d0                            
0b3a  90690004     sub.w    4(a1), d0                           
0b3e  48c0         ext.l    d0                                  
0b40  81fc0003     divs.w   #3, d0                              
0b44  3f00         move.w   d0, -(a7)                           
0b46  a8a9         _InsetRect                                   ; trap $a8a9
0b48  486effec     pea.l    -20(a6)                             
0b4c  a8b7         _FrameOval                                   ; trap $a8b7
0b4e  4efaff7e     jmp      $ace(pc)                            ; pc -> 0ace
0b52  2f2deaf4     move.l   -$150c(a5), -(a7)                   
0b56  a8db         _CloseRgn                                    ; trap $a8db
0b58  42a7         clr.l    -(a7)                               
0b5a  a8d8         _NewRgn                                      ; trap $a8d8
0b5c  205f         movea.l  (a7)+, a0                           
0b5e  2b48eaf8     move.l   a0, -$1508(a5)                      
0b62  a8da         _OpenRgn                                     ; trap $a8da
0b64  42aeffd8     clr.l    -40(a6)                             
0b68  0cae0000000c cmpi.l   #12, -40(a6)                        
0b70  6c000044     bge.w    $bb6                                
0b74  4efa0010     jmp      $b86(pc)                            ; pc -> 0b86
0b78  52aeffd8     addq.l   #1, -40(a6)                         
0b7c  202effd8     move.l   -40(a6), d0                         
0b80  5380         subq.l   #1, d0                              
0b82  4efaffe4     jmp      $b68(pc)                            ; pc -> 0b68
0b86  41edea90     lea.l    -$1570(a5), a0                      
0b8a  202effd8     move.l   -40(a6), d0                         
0b8e  e788         lsl.l    #3, d0                              
0b90  d1c0         adda.l   d0, a0                              
0b92  2008         move.l   a0, d0                              
0b94  41eeffec     lea.l    -20(a6), a0                         
0b98  2208         move.l   a0, d1                              
0b9a  4ead0072     jsr      $72(a5)                             ; -> CODE1:51b0 (jt 10)
0b9e  486effec     pea.l    -20(a6)                             
0ba2  3f3c0002     move.w   #2, -(a7)                           
0ba6  3f3c0002     move.w   #2, -(a7)                           
0baa  a8a9         _InsetRect                                   ; trap $a8a9
0bac  486effec     pea.l    -20(a6)                             
0bb0  a8b7         _FrameOval                                   ; trap $a8b7
0bb2  4efaffc4     jmp      $b78(pc)                            ; pc -> 0b78
0bb6  2f2deaf8     move.l   -$1508(a5), -(a7)                   
0bba  a8db         _CloseRgn                                    ; trap $a8db
0bbc  2f2effe8     move.l   -24(a6), -(a7)                      
0bc0  a8d9         _DisposRgn                                   ; trap $a8d9
0bc2  2f2effe4     move.l   -28(a6), -(a7)                      
0bc6  a8d9         _DisposRgn                                   ; trap $a8d9
0bc8  2f2effe0     move.l   -32(a6), -(a7)                      
0bcc  a8d9         _DisposRgn                                   ; trap $a8d9
0bce  2f2effdc     move.l   -36(a6), -(a7)                      
0bd2  a8d9         _DisposRgn                                   ; trap $a8d9
0bd4  4e5e         unlk     a6                                  
0bd6  588f         addq.l   #4, a7                              
0bd8  4e75         rts                                          

; ---- CODE3:0bda ----
0bda  42a7         clr.l    -(a7)                               
0bdc  4e56fffc     link.w   a6, #65532                          
0be0  2f2deb8e     move.l   -$1472(a5), -(a7)                   
0be4  a922         _BeginUpdate                                 ; trap $a922
0be6  2f2deb8e     move.l   -$1472(a5), -(a7)                   
0bea  a923         _EndUpdate                                   ; trap $a923
0bec  2f2deb8a     move.l   -$1476(a5), -(a7)                   
0bf0  a922         _BeginUpdate                                 ; trap $a922
0bf2  2f2deb8a     move.l   -$1476(a5), -(a7)                   
0bf6  a923         _EndUpdate                                   ; trap $a923
0bf8  2f2deb86     move.l   -$147a(a5), -(a7)                   
0bfc  a922         _BeginUpdate                                 ; trap $a922
0bfe  2f2deb86     move.l   -$147a(a5), -(a7)                   
0c02  a923         _EndUpdate                                   ; trap $a923
0c04  2f2deb82     move.l   -$147e(a5), -(a7)                   
0c08  a922         _BeginUpdate                                 ; trap $a922
0c0a  2f2deb82     move.l   -$147e(a5), -(a7)                   
0c0e  a923         _EndUpdate                                   ; trap $a923
0c10  2f2deb7e     move.l   -$1482(a5), -(a7)                   
0c14  a922         _BeginUpdate                                 ; trap $a922
0c16  2f2deb7e     move.l   -$1482(a5), -(a7)                   
0c1a  a923         _EndUpdate                                   ; trap $a923
0c1c  2f2deb7a     move.l   -$1486(a5), -(a7)                   
0c20  a922         _BeginUpdate                                 ; trap $a922
0c22  2f2deb7a     move.l   -$1486(a5), -(a7)                   
0c26  a923         _EndUpdate                                   ; trap $a923
0c28  2f2deb76     move.l   -$148a(a5), -(a7)                   
0c2c  a922         _BeginUpdate                                 ; trap $a922
0c2e  2f2deb76     move.l   -$148a(a5), -(a7)                   
0c32  a923         _EndUpdate                                   ; trap $a923
0c34  2f2deb72     move.l   -$148e(a5), -(a7)                   
0c38  a922         _BeginUpdate                                 ; trap $a922
0c3a  2f2deb72     move.l   -$148e(a5), -(a7)                   
0c3e  a923         _EndUpdate                                   ; trap $a923
0c40  4e5e         unlk     a6                                  
0c42  588f         addq.l   #4, a7                              
0c44  4e75         rts                                          
0c46  0000         ori.b    #170, d0                            
