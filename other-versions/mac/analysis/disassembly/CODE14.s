
; ---- CODE14:0000 ----
0000  42a7         clr.l    -(a7)                               
0002  4e56ffec     link.w   a6, #65516                          
0006  2d40fff8     move.l   d0, -8(a6)                          
000a  0c2d00ffeb70 cmpi.b   #255, -$1490(a5)                    
0010  66000048     bne.w    $5a                                 
0014  422deb70     clr.b    -$1490(a5)                          
0018  1b7c00ffeb71 move.b   #255, -$148f(a5)                    
001e  2f2deb7e     move.l   -$1482(a5), -(a7)                   
0022  a91f         _SelectWindow                                ; trap $a91f
0024  2f2deb76     move.l   -$148a(a5), -(a7)                   
0028  a91f         _SelectWindow                                ; trap $a91f
002a  2f2deb7a     move.l   -$1486(a5), -(a7)                   
002e  a91f         _SelectWindow                                ; trap $a91f
0030  202deb7e     move.l   -$1482(a5), d0                      
0034  222efff8     move.l   -8(a6), d1                          
0038  4ead03f2     jsr      $3f2(a5)                            ; -> CODE10:0414 (jt 122)
003c  202deb76     move.l   -$148a(a5), d0                      
0040  222efff8     move.l   -8(a6), d1                          
0044  4ead03f2     jsr      $3f2(a5)                            ; -> CODE10:0414 (jt 122)
0048  202deb7a     move.l   -$1486(a5), d0                      
004c  222efff8     move.l   -8(a6), d1                          
0050  4ead03f2     jsr      $3f2(a5)                            ; -> CODE10:0414 (jt 122)
0054  486d03f2     pea.l    $3f2(a5)                            
0058  a9f1         _UnloadSeg                                   ; trap $a9f1
005a  4a2deb71     tst.b    -$148f(a5)                          
005e  66000024     bne.w    $84                                 
0062  422deb70     clr.b    -$1490(a5)                          
0066  1b7c00ffeb71 move.b   #255, -$148f(a5)                    
006c  2f2deb7e     move.l   -$1482(a5), -(a7)                   
0070  a91f         _SelectWindow                                ; trap $a91f
0072  202deb7e     move.l   -$1482(a5), d0                      
0076  222efff8     move.l   -8(a6), d1                          
007a  4ead03f2     jsr      $3f2(a5)                            ; -> CODE10:0414 (jt 122)
007e  486d03f2     pea.l    $3f2(a5)                            
0082  a9f1         _UnloadSeg                                   ; trap $a9f1
0084  41fa034e     lea.l    $3d4(pc), a0                        ; pc -> 03d4
0088  2008         move.l   a0, d0                              
008a  223c00000001 move.l   #1, d1                              
0090  4ead00ca     jsr      $ca(a5)                             ; -> CODE1:026a (jt 21)
0094  2f2deb7e     move.l   -$1482(a5), -(a7)                   
0098  a873         _SetPort                                     ; trap $a873
009a  486efff0     pea.l    -16(a6)                             
009e  3f3c0001     move.w   #1, -(a7)                           
00a2  3f3c0001     move.w   #1, -(a7)                           
00a6  3f3c01fe     move.w   #510, -(a7)                         
00aa  3f3c006d     move.w   #109, -(a7)                         
00ae  a8a7         _SetRect                                     ; trap $a8a7
00b0  42a7         clr.l    -(a7)                               
00b2  3f3c0458     move.w   #1112, -(a7)                        
00b6  a9bc         _GetPicture                                  ; trap $a9bc
00b8  205f         movea.l  (a7)+, a0                           
00ba  2f08         move.l   a0, -(a7)                           
00bc  486efff0     pea.l    -16(a6)                             
00c0  a8f6         _DrawPicture                                 ; trap $a8f6
00c2  2f2deb82     move.l   -$147e(a5), -(a7)                   
00c6  a873         _SetPort                                     ; trap $a873
00c8  4a2debe3     tst.b    -$141d(a5)                          
00cc  6600003a     bne.w    $108                                
00d0  41fa0302     lea.l    $3d4(pc), a0                        ; pc -> 03d4
00d4  2008         move.l   a0, d0                              
00d6  223c00000001 move.l   #1, d1                              
00dc  4ead00ca     jsr      $ca(a5)                             ; -> CODE1:026a (jt 21)
00e0  486efff0     pea.l    -16(a6)                             
00e4  3f3c0054     move.w   #84, -(a7)                          
00e8  3f3c0010     move.w   #16, -(a7)                          
00ec  3f3c0094     move.w   #148, -(a7)                         
00f0  3f3c0050     move.w   #80, -(a7)                          
00f4  a8a7         _SetRect                                     ; trap $a8a7
00f6  42a7         clr.l    -(a7)                               
00f8  3f3c0457     move.w   #1111, -(a7)                        
00fc  a9bc         _GetPicture                                  ; trap $a9bc
00fe  205f         movea.l  (a7)+, a0                           
0100  2f08         move.l   a0, -(a7)                           
0102  486efff0     pea.l    -16(a6)                             
0106  a8f6         _DrawPicture                                 ; trap $a8f6
0108  4a2debe5     tst.b    -$141b(a5)                          
010c  6600003a     bne.w    $148                                
0110  41fa02c2     lea.l    $3d4(pc), a0                        ; pc -> 03d4
0114  2008         move.l   a0, d0                              
0116  223c00000001 move.l   #1, d1                              
011c  4ead00ca     jsr      $ca(a5)                             ; -> CODE1:026a (jt 21)
0120  486efff0     pea.l    -16(a6)                             
0124  3f3c009d     move.w   #157, -(a7)                         
0128  3f3c0010     move.w   #16, -(a7)                          
012c  3f3c00dd     move.w   #221, -(a7)                         
0130  3f3c0050     move.w   #80, -(a7)                          
0134  a8a7         _SetRect                                     ; trap $a8a7
0136  42a7         clr.l    -(a7)                               
0138  3f3c0457     move.w   #1111, -(a7)                        
013c  a9bc         _GetPicture                                  ; trap $a9bc
013e  205f         movea.l  (a7)+, a0                           
0140  2f08         move.l   a0, -(a7)                           
0142  486efff0     pea.l    -16(a6)                             
0146  a8f6         _DrawPicture                                 ; trap $a8f6
0148  4a2debe4     tst.b    -$141c(a5)                          
014c  6600003a     bne.w    $188                                
0150  41fa0282     lea.l    $3d4(pc), a0                        ; pc -> 03d4
0154  2008         move.l   a0, d0                              
0156  223c00000001 move.l   #1, d1                              
015c  4ead00ca     jsr      $ca(a5)                             ; -> CODE1:026a (jt 21)
0160  486efff0     pea.l    -16(a6)                             
0164  3f3c000b     move.w   #11, -(a7)                          
0168  3f3c0010     move.w   #16, -(a7)                          
016c  3f3c004b     move.w   #75, -(a7)                          
0170  3f3c0050     move.w   #80, -(a7)                          
0174  a8a7         _SetRect                                     ; trap $a8a7
0176  42a7         clr.l    -(a7)                               
0178  3f3c0457     move.w   #1111, -(a7)                        
017c  a9bc         _GetPicture                                  ; trap $a9bc
017e  205f         movea.l  (a7)+, a0                           
0180  2f08         move.l   a0, -(a7)                           
0182  486efff0     pea.l    -16(a6)                             
0186  a8f6         _DrawPicture                                 ; trap $a8f6
0188  3f3c0008     move.w   #8, -(a7)                           
018c  a89c         _PenMode                                     ; trap $a89c
018e  486deb28     pea.l    -$14d8(a5)                          
0192  a89d         _PenPat                                      ; trap $a89d
0194  2d7c00000062 move.l   #98, -20(a6)                        
019c  4aaeffec     tst.l    -20(a6)                             
01a0  6d00006a     blt.w    $20c                                
01a4  4efa0010     jmp      $1b6(pc)                            ; pc -> 01b6 " <"
01a8  53aeffec     subq.l   #1, -20(a6)                         
01ac  202effec     move.l   -20(a6), d0                         
01b0  5280         addq.l   #1, d0                              
01b2  4efaffe8     jmp      $19c(pc)                            ; pc -> 019c
01b6  203c0000000a move.l   #10, d0                             
01bc  222effec     move.l   -20(a6), d1                         
01c0  4ead01c2     jsr      $1c2(a5)                            ; -> CODE1:0178 (jt 52)
01c4  2200         move.l   d0, d1                              
01c6  4a81         tst.l    d1                                  
01c8  6600002c     bne.w    $1f6                                
01cc  41fa0206     lea.l    $3d4(pc), a0                        ; pc -> 03d4
01d0  2008         move.l   a0, d0                              
01d2  223c00000001 move.l   #1, d1                              
01d8  4ead00ca     jsr      $ca(a5)                             ; -> CODE1:026a (jt 21)
01dc  203c0000012c move.l   #300, d0                            
01e2  4ead01da     jsr      $1da(a5)                            ; -> CODE1:5164 (jt 55)
01e6  41fa01ec     lea.l    $3d4(pc), a0                        ; pc -> 03d4
01ea  2008         move.l   a0, d0                              
01ec  223c00000001 move.l   #1, d1                              
01f2  4ead00ca     jsr      $ca(a5)                             ; -> CODE1:026a (jt 21)
01f6  4267         clr.w    -(a7)                               
01f8  3f2effee     move.w   -18(a6), -(a7)                      
01fc  a893         _MoveTo                                      ; trap $a893
01fe  3f3c01ff     move.w   #511, -(a7)                         
0202  3f2effee     move.w   -18(a6), -(a7)                      
0206  a891         _LineTo                                      ; trap $a891
0208  4efaff9e     jmp      $1a8(pc)                            ; pc -> 01a8
020c  3f3c000a     move.w   #10, -(a7)                          
0210  a89c         _PenMode                                     ; trap $a89c
0212  486deb20     pea.l    -$14e0(a5)                          
0216  a89d         _PenPat                                      ; trap $a89d
0218  2f2deb7e     move.l   -$1482(a5), -(a7)                   
021c  a873         _SetPort                                     ; trap $a873
021e  3f3c0008     move.w   #8, -(a7)                           
0222  a89c         _PenMode                                     ; trap $a89c
0224  486deb28     pea.l    -$14d8(a5)                          
0228  a89d         _PenPat                                      ; trap $a89d
022a  486dea20     pea.l    -$15e0(a5)                          
022e  a87b         _ClipRect                                    ; trap $a87b
0230  2d7c0000006f move.l   #111, -20(a6)                       
0238  4aaeffec     tst.l    -20(a6)                             
023c  6d00006a     blt.w    $2a8                                
0240  4efa0010     jmp      $252(pc)                            ; pc -> 0252 " <"
0244  53aeffec     subq.l   #1, -20(a6)                         
0248  202effec     move.l   -20(a6), d0                         
024c  5280         addq.l   #1, d0                              
024e  4efaffe8     jmp      $238(pc)                            ; pc -> 0238
0252  203c0000000a move.l   #10, d0                             
0258  222effec     move.l   -20(a6), d1                         
025c  4ead01c2     jsr      $1c2(a5)                            ; -> CODE1:0178 (jt 52)
0260  2200         move.l   d0, d1                              
0262  4a81         tst.l    d1                                  
0264  6600002c     bne.w    $292                                
0268  41fa016a     lea.l    $3d4(pc), a0                        ; pc -> 03d4
026c  2008         move.l   a0, d0                              
026e  223c00000001 move.l   #1, d1                              
0274  4ead00ca     jsr      $ca(a5)                             ; -> CODE1:026a (jt 21)
0278  203c0000012c move.l   #300, d0                            
027e  4ead01da     jsr      $1da(a5)                            ; -> CODE1:5164 (jt 55)
0282  41fa0150     lea.l    $3d4(pc), a0                        ; pc -> 03d4
0286  2008         move.l   a0, d0                              
0288  223c00000001 move.l   #1, d1                              
028e  4ead00ca     jsr      $ca(a5)                             ; -> CODE1:026a (jt 21)
0292  4267         clr.w    -(a7)                               
0294  3f2effee     move.w   -18(a6), -(a7)                      
0298  a893         _MoveTo                                      ; trap $a893
029a  3f3c01ff     move.w   #511, -(a7)                         
029e  3f2effee     move.w   -18(a6), -(a7)                      
02a2  a891         _LineTo                                      ; trap $a891
02a4  4efaff9e     jmp      $244(pc)                            ; pc -> 0244
02a8  3f3c000a     move.w   #10, -(a7)                          
02ac  a89c         _PenMode                                     ; trap $a89c
02ae  486deb20     pea.l    -$14e0(a5)                          
02b2  a89d         _PenPat                                      ; trap $a89d
02b4  2f2deb72     move.l   -$148e(a5), -(a7)                   
02b8  a873         _SetPort                                     ; trap $a873
02ba  3f3c0008     move.w   #8, -(a7)                           
02be  a89c         _PenMode                                     ; trap $a89c
02c0  486deb28     pea.l    -$14d8(a5)                          
02c4  a89d         _PenPat                                      ; trap $a89d
02c6  2f2deb76     move.l   -$148a(a5), -(a7)                   
02ca  a873         _SetPort                                     ; trap $a873
02cc  3f3c0008     move.w   #8, -(a7)                           
02d0  a89c         _PenMode                                     ; trap $a89c
02d2  486deb28     pea.l    -$14d8(a5)                          
02d6  a89d         _PenPat                                      ; trap $a89d
02d8  2f2deb7a     move.l   -$1486(a5), -(a7)                   
02dc  a873         _SetPort                                     ; trap $a873
02de  3f3c0008     move.w   #8, -(a7)                           
02e2  a89c         _PenMode                                     ; trap $a89c
02e4  486deb28     pea.l    -$14d8(a5)                          
02e8  a89d         _PenPat                                      ; trap $a89d
02ea  2d7c0000006c move.l   #108, -20(a6)                       
02f2  4aaeffec     tst.l    -20(a6)                             
02f6  6d0000a0     blt.w    $398                                
02fa  4efa0010     jmp      $30c(pc)                            ; pc -> 030c
02fe  53aeffec     subq.l   #1, -20(a6)                         
0302  202effec     move.l   -20(a6), d0                         
0306  5280         addq.l   #1, d0                              
0308  4efaffe8     jmp      $2f2(pc)                            ; pc -> 02f2
030c  2f2deb72     move.l   -$148e(a5), -(a7)                   
0310  a873         _SetPort                                     ; trap $a873
0312  4267         clr.w    -(a7)                               
0314  3f2effee     move.w   -18(a6), -(a7)                      
0318  a893         _MoveTo                                      ; trap $a893
031a  3f3c00c3     move.w   #195, -(a7)                         
031e  3f2effee     move.w   -18(a6), -(a7)                      
0322  a891         _LineTo                                      ; trap $a891
0324  2f2deb76     move.l   -$148a(a5), -(a7)                   
0328  a873         _SetPort                                     ; trap $a873
032a  4267         clr.w    -(a7)                               
032c  3f2effee     move.w   -18(a6), -(a7)                      
0330  a893         _MoveTo                                      ; trap $a893
0332  3f3c006c     move.w   #108, -(a7)                         
0336  3f2effee     move.w   -18(a6), -(a7)                      
033a  a891         _LineTo                                      ; trap $a891
033c  2f2deb7a     move.l   -$1486(a5), -(a7)                   
0340  a873         _SetPort                                     ; trap $a873
0342  4267         clr.w    -(a7)                               
0344  3f2effee     move.w   -18(a6), -(a7)                      
0348  a893         _MoveTo                                      ; trap $a893
034a  3f3c00c8     move.w   #200, -(a7)                         
034e  3f2effee     move.w   -18(a6), -(a7)                      
0352  a891         _LineTo                                      ; trap $a891
0354  203c0000000a move.l   #10, d0                             
035a  222effec     move.l   -20(a6), d1                         
035e  4ead01c2     jsr      $1c2(a5)                            ; -> CODE1:0178 (jt 52)
0362  2200         move.l   d0, d1                              
0364  4a81         tst.l    d1                                  
0366  6600002c     bne.w    $394                                
036a  41fa0068     lea.l    $3d4(pc), a0                        ; pc -> 03d4
036e  2008         move.l   a0, d0                              
0370  223c00000001 move.l   #1, d1                              
0376  4ead00ca     jsr      $ca(a5)                             ; -> CODE1:026a (jt 21)
037a  203c0000012c move.l   #300, d0                            
0380  4ead01da     jsr      $1da(a5)                            ; -> CODE1:5164 (jt 55)
0384  41fa004e     lea.l    $3d4(pc), a0                        ; pc -> 03d4
0388  2008         move.l   a0, d0                              
038a  223c00000001 move.l   #1, d1                              
0390  4ead00ca     jsr      $ca(a5)                             ; -> CODE1:026a (jt 21)
0394  4efaff68     jmp      $2fe(pc)                            ; pc -> 02fe
0398  2f2deb72     move.l   -$148e(a5), -(a7)                   
039c  a873         _SetPort                                     ; trap $a873
039e  3f3c000a     move.w   #10, -(a7)                          
03a2  a89c         _PenMode                                     ; trap $a89c
03a4  486deb20     pea.l    -$14e0(a5)                          
03a8  a89d         _PenPat                                      ; trap $a89d
03aa  2f2deb76     move.l   -$148a(a5), -(a7)                   
03ae  a873         _SetPort                                     ; trap $a873
03b0  3f3c000a     move.w   #10, -(a7)                          
03b4  a89c         _PenMode                                     ; trap $a89c
03b6  486deb20     pea.l    -$14e0(a5)                          
03ba  a89d         _PenPat                                      ; trap $a89d
03bc  2f2deb7a     move.l   -$1486(a5), -(a7)                   
03c0  a873         _SetPort                                     ; trap $a873
03c2  3f3c000a     move.w   #10, -(a7)                          
03c6  a89c         _PenMode                                     ; trap $a89c
03c8  486deb20     pea.l    -$14e0(a5)                          
03cc  a89d         _PenPat                                      ; trap $a89d
03ce  4e5e         unlk     a6                                  
03d0  588f         addq.l   #4, a7                              
03d2  4e75         rts                                          
03d4  000e         dc.w $000e                                   
03d6  ffff         dc.w     $ffff                               
03d8  2099         move.l   (a1)+, (a0)                         
03da  00ff         dc.w $00ff                                   
03dc  00060000     ori.b    #0, d6                              
03e0  00000000     ori.b    #0, d0                              
03e4  4e75         rts                                          

; ---- CODE14:03e6 ----
03e6  42a7         clr.l    -(a7)                               
03e8  4e56ffd8     link.w   a6, #65496                          
03ec  48ee000fffec movem.l  d0-d3, -20(a6)                      
03f2  42aeffd8     clr.l    -40(a6)                             
03f6  defcffae     adda.w   #65454, a7                          
03fa  0c2e00fffffb cmpi.b   #255, -5(a6)                        
0400  660000ea     bne.w    $4ec                                
0404  206effec     movea.l  -20(a6), a0                         
0408  117c0063001f move.b   #99, 31(a0)                         
040e  202efff4     move.l   -12(a6), d0                         
0412  4ead0122     jsr      $122(a5)                            ; -> CODE1:51ba (jt 32)
0416  206effec     movea.l  -20(a6), a0                         
041a  4228001f     clr.b    31(a0)                              
041e  206effec     movea.l  -20(a6), a0                         
0422  0c28000500e8 cmpi.b   #5, 232(a0)                         
0428  670000c2     beq.w    $4ec                                
042c  41eeffe0     lea.l    -32(a6), a0                         
0430  a039         _ReadDateTime                                ; trap $a039
0432  202effe0     move.l   -32(a6), d0                         
0436  41eeff86     lea.l    -122(a6), a0                        
043a  a9c6         _Secs2Date                                   ; trap $a9c6
043c  302eff88     move.w   -120(a6), d0                        
0440  e148         lsl.w    #8, d0                              
0442  d06eff8a     add.w    -118(a6), d0                        
0446  206effec     movea.l  -20(a6), a0                         
044a  43edfe4a     lea.l    -$1b6(a5), a1                       
044e  222800ea     move.l   234(a0), d1                         
0452  e389         lsl.l    #1, d1                              
0454  d3c1         adda.l   d1, a1                              
0456  3280         move.w   d0, (a1)                            
0458  2d7c00000001 move.l   #1, -36(a6)                         
0460  206efff4     movea.l  -12(a6), a0                         
0464  102805c2     move.b   1474(a0), d0                        
0468  4880         ext.w    d0                                  
046a  48c0         ext.l    d0                                  
046c  b0aeffdc     cmp.l    -36(a6), d0                         
0470  6d00003e     blt.w    $4b0                                
0474  4efa0010     jmp      $486(pc)                            ; pc -> 0486
0478  52aeffdc     addq.l   #1, -36(a6)                         
047c  202effdc     move.l   -36(a6), d0                         
0480  5380         subq.l   #1, d0                              
0482  4efaffdc     jmp      $460(pc)                            ; pc -> 0460
0486  206efff4     movea.l  -12(a6), a0                         
048a  202effdc     move.l   -36(a6), d0                         
048e  223c000000f2 move.l   #242, d1                            
0494  4ead00e2     jsr      $e2(a5)                             ; -> CODE1:0138 (jt 24)
0498  d1c1         adda.l   d1, a0                              
049a  4a2805e7     tst.b    1511(a0)                            
049e  6e00000c     bgt.w    $4ac                                
04a2  52aeffd8     addq.l   #1, -40(a6)                         
04a6  202effd8     move.l   -40(a6), d0                         
04aa  5380         subq.l   #1, d0                              
04ac  4efaffca     jmp      $478(pc)                            ; pc -> 0478
04b0  206efff4     movea.l  -12(a6), a0                         
04b4  102805c2     move.b   1474(a0), d0                        
04b8  4880         ext.w    d0                                  
04ba  48c0         ext.l    d0                                  
04bc  b0aeffd8     cmp.l    -40(a6), d0                         
04c0  6e00002a     bgt.w    $4ec                                
04c4  2f2dea1c     move.l   -$15e4(a5), -(a7)                   
04c8  3f3c0001     move.w   #1, -(a7)                           
04cc  a939         _EnableItem                                  ; trap $a939
04ce  2f2dea14     move.l   -$15ec(a5), -(a7)                   
04d2  3f3c0001     move.w   #1, -(a7)                           
04d6  a939         _EnableItem                                  ; trap $a939
04d8  2f2dea18     move.l   -$15e8(a5), -(a7)                   
04dc  3f3c0001     move.w   #1, -(a7)                           
04e0  a939         _EnableItem                                  ; trap $a939
04e2  2f2dea18     move.l   -$15e8(a5), -(a7)                   
04e6  3f3c000f     move.w   #15, -(a7)                          
04ea  a939         _EnableItem                                  ; trap $a939
04ec  4a2deb70     tst.b    -$1490(a5)                          
04f0  660006f2     bne.w    $be4                                
04f4  206efff4     movea.l  -12(a6), a0                         
04f8  4a28040e     tst.b    1038(a0)                            
04fc  6714         beq.b    $512                                
04fe  206efff4     movea.l  -12(a6), a0                         
0502  0ca8000013ec cmpi.l   #5100, 932(a0)                      
050a  6e06         bgt.b    $512                                
050c  103c0001     move.b   #1, d0                              
0510  6002         bra.b    $514                                
0512  4200         clr.b    d0                                  
0514  4a00         tst.b    d0                                  
0516  670c         beq.b    $524                                
0518  4a2debe0     tst.b    -$1420(a5)                          
051c  6606         bne.b    $524                                
051e  103c0001     move.b   #1, d0                              
0522  6002         bra.b    $526                                
0524  4200         clr.b    d0                                  
0526  4a00         tst.b    d0                                  
0528  6606         bne.b    $530                                
052a  4a2deb71     tst.b    -$148f(a5)                          
052e  6606         bne.b    $536                                
0530  103c0001     move.b   #1, d0                              
0534  6002         bra.b    $538                                
0536  4200         clr.b    d0                                  
0538  4a00         tst.b    d0                                  
053a  670006a4     beq.w    $be0                                
053e  206effec     movea.l  -20(a6), a0                         
0542  362800e0     move.w   224(a0), d3                         
0546  48c3         ext.l    d3                                  
0548  206effec     movea.l  -20(a6), a0                         
054c  342800de     move.w   222(a0), d2                         
0550  48c2         ext.l    d2                                  
0552  206efff4     movea.l  -12(a6), a0                         
0556  32280484     move.w   1156(a0), d1                        
055a  48c1         ext.l    d1                                  
055c  206efff4     movea.l  -12(a6), a0                         
0560  30280482     move.w   1154(a0), d0                        
0564  48c0         ext.l    d0                                  
0566  4ead0112     jsr      $112(a5)                            ; -> CODE1:312c (jt 30)
056a  2d40ffd4     move.l   d0, -44(a6)                         
056e  0cae00000c4e cmpi.l   #3150, -44(a6)                      
0576  6c000668     bge.w    $be0                                
057a  206effec     movea.l  -20(a6), a0                         
057e  362800e0     move.w   224(a0), d3                         
0582  48c3         ext.l    d3                                  
0584  206effec     movea.l  -20(a6), a0                         
0588  342800de     move.w   222(a0), d2                         
058c  48c2         ext.l    d2                                  
058e  206efff4     movea.l  -12(a6), a0                         
0592  32280484     move.w   1156(a0), d1                        
0596  48c1         ext.l    d1                                  
0598  206efff4     movea.l  -12(a6), a0                         
059c  30280482     move.w   1154(a0), d0                        
05a0  48c0         ext.l    d0                                  
05a2  4ead016a     jsr      $16a(a5)                            ; -> CODE1:4158 (jt 41)
05a6  48c0         ext.l    d0                                  
05a8  2d40ffd0     move.l   d0, -48(a6)                         
05ac  206efff4     movea.l  -12(a6), a0                         
05b0  203c00000064 move.l   #100, d0                            
05b6  222803f0     move.l   1008(a0), d1                        
05ba  4ead01d2     jsr      $1d2(a5)                            ; -> CODE1:0178 (jt 54)
05be  203c00000168 move.l   #360, d0                            
05c4  9081         sub.l    d1, d0                              
05c6  206efff4     movea.l  -12(a6), a0                         
05ca  1228040f     move.b   1039(a0), d1                        
05ce  4881         ext.w    d1                                  
05d0  c3fc005a     muls.w   #90, d1                             
05d4  9081         sub.l    d1, d0                              
05d6  d0aeffd0     add.l    -48(a6), d0                         
05da  068000000168 addi.l   #360, d0                            
05e0  223c00000168 move.l   #360, d1                            
05e6  c141         exg.l    d0, d1                              
05e8  4ead01c2     jsr      $1c2(a5)                            ; -> CODE1:0178 (jt 52)
05ec  2d40ffcc     move.l   d0, -52(a6)                         
05f0  0cae0000010e cmpi.l   #270, -52(a6)                       
05f8  6f10         ble.b    $60a                                
05fa  0cae00000167 cmpi.l   #359, -52(a6)                       
0602  6e06         bgt.b    $60a                                
0604  103c0001     move.b   #1, d0                              
0608  6002         bra.b    $60c                                
060a  4200         clr.b    d0                                  
060c  4a00         tst.b    d0                                  
060e  661a         bne.b    $62a                                
0610  4aaeffcc     tst.l    -52(a6)                             
0614  6d10         blt.b    $626                                
0616  0cae0000005a cmpi.l   #90, -52(a6)                        
061e  6c06         bge.b    $626                                
0620  103c0001     move.b   #1, d0                              
0624  6002         bra.b    $628                                
0626  4200         clr.b    d0                                  
0628  4a00         tst.b    d0                                  
062a  670005b4     beq.w    $be0                                
062e  206effec     movea.l  -20(a6), a0                         
0632  102800e8     move.b   232(a0), d0                         
0636  4880         ext.w    d0                                  
0638  c1fc0064     muls.w   #100, d0                            
063c  0680000007d0 addi.l   #2000, d0                           
0642  206effec     movea.l  -20(a6), a0                         
0646  226efff4     movea.l  -12(a6), a1                         
064a  222800da     move.l   218(a0), d1                         
064e  92a903f0     sub.l    1008(a1), d1                        
0652  206efff4     movea.l  -12(a6), a0                         
0656  1428040f     move.b   1039(a0), d2                        
065a  4882         ext.w    d2                                  
065c  c5fc2328     muls.w   #9000, d2                           
0660  9282         sub.l    d2, d1                              
0662  068100011f1c addi.l   #73500, d1                          
0668  243c00008ca0 move.l   #36000, d2                          
066e  c540         exg.l    d2, d0                              
0670  4ead01c2     jsr      $1c2(a5)                            ; -> CODE1:0178 (jt 52)
0674  2200         move.l   d0, d1                              
0676  2002         move.l   d2, d0                              
0678  243c00000bb8 move.l   #3000, d2                           
067e  c540         exg.l    d2, d0                              
0680  4ead01d2     jsr      $1d2(a5)                            ; -> CODE1:0178 (jt 54)
0684  2002         move.l   d2, d0                              
0686  d081         add.l    d1, d0                              
0688  2d40ffa0     move.l   d0, -96(a6)                         
068c  202effcc     move.l   -52(a6), d0                         
0690  06800000002d addi.l   #45, d0                             
0696  223c00000168 move.l   #360, d1                            
069c  c141         exg.l    d0, d1                              
069e  4ead01c2     jsr      $1c2(a5)                            ; -> CODE1:0178 (jt 52)
06a2  223c00000220 move.l   #544, d1                            
06a8  4ead00e2     jsr      $e2(a5)                             ; -> CODE1:0138 (jt 24)
06ac  2001         move.l   d1, d0                              
06ae  223c00000064 move.l   #100, d1                            
06b4  c141         exg.l    d0, d1                              
06b6  4ead01d2     jsr      $1d2(a5)                            ; -> CODE1:0178 (jt 54)
06ba  2001         move.l   d1, d0                              
06bc  2d40ffc8     move.l   d0, -56(a6)                         
06c0  42a7         clr.l    -(a7)                               
06c2  3f2effa2     move.w   -94(a6), -(a7)                      
06c6  a9bc         _GetPicture                                  ; trap $a9bc
06c8  205f         movea.l  (a7)+, a0                           
06ca  2d48ff98     move.l   a0, -104(a6)                        
06ce  206eff98     movea.l  -104(a6), a0                        
06d2  2250         movea.l  (a0), a1                            
06d4  5489         addq.l   #2, a1                              
06d6  2009         move.l   a1, d0                              
06d8  41eeffe4     lea.l    -28(a6), a0                         
06dc  2208         move.l   a0, d1                              
06de  4ead0072     jsr      $72(a5)                             ; -> CODE1:51b0 (jt 10)
06e2  486effe4     pea.l    -28(a6)                             
06e6  202effd4     move.l   -44(a6), d0                         
06ea  048000000627 subi.l   #1575, d0                           
06f0  322effea     move.w   -22(a6), d1                         
06f4  926effe6     sub.w    -26(a6), d1                         
06f8  48c1         ext.l    d1                                  
06fa  4ead00e2     jsr      $e2(a5)                             ; -> CODE1:0138 (jt 24)
06fe  2001         move.l   d1, d0                              
0700  223c00000c4e move.l   #3150, d1                           
0706  c141         exg.l    d0, d1                              
0708  4ead01d2     jsr      $1d2(a5)                            ; -> CODE1:0178 (jt 54)
070c  2001         move.l   d1, d0                              
070e  3f00         move.w   d0, -(a7)                           
0710  202effd4     move.l   -44(a6), d0                         
0714  048000000627 subi.l   #1575, d0                           
071a  322effe8     move.w   -24(a6), d1                         
071e  926effe4     sub.w    -28(a6), d1                         
0722  48c1         ext.l    d1                                  
0724  4ead00e2     jsr      $e2(a5)                             ; -> CODE1:0138 (jt 24)
0728  2001         move.l   d1, d0                              
072a  223c00000c4e move.l   #3150, d1                           
0730  c141         exg.l    d0, d1                              
0732  4ead01d2     jsr      $1d2(a5)                            ; -> CODE1:0178 (jt 54)
0736  2001         move.l   d1, d0                              
0738  3f00         move.w   d0, -(a7)                           
073a  a8a9         _InsetRect                                   ; trap $a8a9
073c  486effe4     pea.l    -28(a6)                             
0740  302effea     move.w   -22(a6), d0                         
0744  5f40         subq.w   #7, d0                              
0746  d06effe6     add.w    -26(a6), d0                         
074a  5f40         subq.w   #7, d0                              
074c  e240         asr.w    #1, d0                              
074e  48c0         ext.l    d0                                  
0750  222effc8     move.l   -56(a6), d1                         
0754  9280         sub.l    d0, d1                              
0756  3f01         move.w   d1, -(a7)                           
0758  302effe8     move.w   -24(a6), d0                         
075c  48c0         ext.l    d0                                  
075e  222debd2     move.l   -$142e(a5), d1                      
0762  9280         sub.l    d0, d1                              
0764  203c00000c4e move.l   #3150, d0                           
076a  90aeffd4     sub.l    -44(a6), d0                         
076e  243c00000007 move.l   #7, d2                              
0774  c541         exg.l    d2, d1                              
0776  4ead00e2     jsr      $e2(a5)                             ; -> CODE1:0138 (jt 24)
077a  2001         move.l   d1, d0                              
077c  2202         move.l   d2, d1                              
077e  243c00000c4e move.l   #3150, d2                           
0784  c541         exg.l    d2, d1                              
0786  c141         exg.l    d0, d1                              
0788  4ead01d2     jsr      $1d2(a5)                            ; -> CODE1:0178 (jt 54)
078c  2001         move.l   d1, d0                              
078e  2202         move.l   d2, d1                              
0790  5480         addq.l   #2, d0                              
0792  d280         add.l    d0, d1                              
0794  3f01         move.w   d1, -(a7)                           
0796  a8a8         _OffsetRect                                  ; trap $a8a8
0798  4a2deb71     tst.b    -$148f(a5)                          
079c  6700000c     beq.w    $7aa                                
07a0  2d6deb7eff94 move.l   -$1482(a5), -108(a6)                
07a6  4efa0008     jmp      $7b0(pc)                            ; pc -> 07b0
07aa  2d6deb8aff94 move.l   -$1476(a5), -108(a6)                
07b0  2f2eff94     move.l   -108(a6), -(a7)                     
07b4  a873         _SetPort                                     ; trap $a873
07b6  3f3c0008     move.w   #8, -(a7)                           
07ba  a89c         _PenMode                                     ; trap $a89c
07bc  486deb28     pea.l    -$14d8(a5)                          
07c0  a89d         _PenPat                                      ; trap $a89d
07c2  4a2efffb     tst.b    -5(a6)                              
07c6  66000020     bne.w    $7e8                                
07ca  486effe4     pea.l    -28(a6)                             
07ce  302effea     move.w   -22(a6), d0                         
07d2  906effe6     sub.w    -26(a6), d0                         
07d6  e440         asr.w    #2, d0                              
07d8  3f00         move.w   d0, -(a7)                           
07da  302effe8     move.w   -24(a6), d0                         
07de  906effe4     sub.w    -28(a6), d0                         
07e2  e440         asr.w    #2, d0                              
07e4  3f00         move.w   d0, -(a7)                           
07e6  a8a9         _InsetRect                                   ; trap $a8a9
07e8  302effe4     move.w   -28(a6), d0                         
07ec  48c0         ext.l    d0                                  
07ee  222debd2     move.l   -$142e(a5), d1                      
07f2  9280         sub.l    d0, d1                              
07f4  2001         move.l   d1, d0                              
07f6  e389         lsl.l    #1, d1                              
07f8  d280         add.l    d0, d1                              
07fa  e481         asr.l    #2, d1                              
07fc  202debd2     move.l   -$142e(a5), d0                      
0800  9081         sub.l    d1, d0                              
0802  2d40ffbc     move.l   d0, -68(a6)                         
0806  302effea     move.w   -22(a6), d0                         
080a  5f40         subq.w   #7, d0                              
080c  d06effe6     add.w    -26(a6), d0                         
0810  5f40         subq.w   #7, d0                              
0812  e240         asr.w    #1, d0                              
0814  48c0         ext.l    d0                                  
0816  2d40ffa4     move.l   d0, -92(a6)                         
081a  302effea     move.w   -22(a6), d0                         
081e  906effe6     sub.w    -26(a6), d0                         
0822  48c0         ext.l    d0                                  
0824  81fc000c     divs.w   #12, d0                             
0828  48c0         ext.l    d0                                  
082a  222effa4     move.l   -92(a6), d1                         
082e  9280         sub.l    d0, d1                              
0830  2d41ffb8     move.l   d1, -72(a6)                         
0834  302effea     move.w   -22(a6), d0                         
0838  906effe6     sub.w    -26(a6), d0                         
083c  48c0         ext.l    d0                                  
083e  81fc000c     divs.w   #12, d0                             
0842  48c0         ext.l    d0                                  
0844  222effa4     move.l   -92(a6), d1                         
0848  d280         add.l    d0, d1                              
084a  2d41ffb4     move.l   d1, -76(a6)                         
084e  202effb4     move.l   -76(a6), d0                         
0852  90aeffb8     sub.l    -72(a6), d0                         
0856  2d40ffb0     move.l   d0, -80(a6)                         
085a  302effe4     move.w   -28(a6), d0                         
085e  48c0         ext.l    d0                                  
0860  222debd2     move.l   -$142e(a5), d1                      
0864  9280         sub.l    d0, d1                              
0866  2d41ffac     move.l   d1, -84(a6)                         
086a  202effb0     move.l   -80(a6), d0                         
086e  222effac     move.l   -84(a6), d1                         
0872  4ead01d2     jsr      $1d2(a5)                            ; -> CODE1:0178 (jt 54)
0876  e589         lsl.l    #2, d1                              
0878  2d41ffa8     move.l   d1, -88(a6)                         
087c  42aeffc0     clr.l    -64(a6)                             
0880  42aeffc4     clr.l    -60(a6)                             
0884  2d6debd2ffdc move.l   -$142e(a5), -36(a6)                 
088a  202effdc     move.l   -36(a6), d0                         
088e  b0aeffbc     cmp.l    -68(a6), d0                         
0892  6d000070     blt.w    $904                                
0896  4efa001a     jmp      $8b2(pc)                            ; pc -> 08b2
089a  53aeffdc     subq.l   #1, -36(a6)                         
089e  202effdc     move.l   -36(a6), d0                         
08a2  5280         addq.l   #1, d0                              
08a4  52aeffc0     addq.l   #1, -64(a6)                         
08a8  202effc0     move.l   -64(a6), d0                         
08ac  5380         subq.l   #1, d0                              
08ae  4efaffda     jmp      $88a(pc)                            ; pc -> 088a
08b2  202effc0     move.l   -64(a6), d0                         
08b6  b0aeffa8     cmp.l    -88(a6), d0                         
08ba  66000010     bne.w    $8cc                                
08be  52aeffc4     addq.l   #1, -60(a6)                         
08c2  202effc4     move.l   -60(a6), d0                         
08c6  5380         subq.l   #1, d0                              
08c8  42aeffc0     clr.l    -64(a6)                             
08cc  202effb8     move.l   -72(a6), d0                         
08d0  d0aeffc4     add.l    -60(a6), d0                         
08d4  3f00         move.w   d0, -(a7)                           
08d6  3f2effde     move.w   -34(a6), -(a7)                      
08da  a893         _MoveTo                                      ; trap $a893
08dc  202effb4     move.l   -76(a6), d0                         
08e0  90aeffc4     sub.l    -60(a6), d0                         
08e4  3f00         move.w   d0, -(a7)                           
08e6  3f2effde     move.w   -34(a6), -(a7)                      
08ea  a891         _LineTo                                      ; trap $a891
08ec  2f2deb72     move.l   -$148e(a5), -(a7)                   
08f0  a873         _SetPort                                     ; trap $a873
08f2  202efff4     move.l   -12(a6), d0                         
08f6  4ead003a     jsr      $3a(a5)                             ; -> CODE1:20de (jt 3)
08fa  2f2eff94     move.l   -108(a6), -(a7)                     
08fe  a873         _SetPort                                     ; trap $a873
0900  4efaff98     jmp      $89a(pc)                            ; pc -> 089a
0904  4a2debd8     tst.b    -$1428(a5)                          
0908  6700000c     beq.w    $916                                
090c  486deb30     pea.l    -$14d0(a5)                          
0910  a89d         _PenPat                                      ; trap $a89d
0912  4efa0008     jmp      $91c(pc)                            ; pc -> 091c
0916  486deb20     pea.l    -$14e0(a5)                          
091a  a89d         _PenPat                                      ; trap $a89d
091c  2d6effa8ffc0 move.l   -88(a6), -64(a6)                    
0922  53aeffc4     subq.l   #1, -60(a6)                         
0926  202effc4     move.l   -60(a6), d0                         
092a  5280         addq.l   #1, d0                              
092c  2d6effbcffdc move.l   -68(a6), -36(a6)                    
0932  202effdc     move.l   -36(a6), d0                         
0936  b0adebd2     cmp.l    -$142e(a5), d0                      
093a  6c000070     bge.w    $9ac                                
093e  4efa001a     jmp      $95a(pc)                            ; pc -> 095a
0942  52aeffdc     addq.l   #1, -36(a6)                         
0946  202effdc     move.l   -36(a6), d0                         
094a  5380         subq.l   #1, d0                              
094c  52aeffc0     addq.l   #1, -64(a6)                         
0950  202effc0     move.l   -64(a6), d0                         
0954  5380         subq.l   #1, d0                              
0956  4efaffda     jmp      $932(pc)                            ; pc -> 0932
095a  202effc0     move.l   -64(a6), d0                         
095e  b0aeffa8     cmp.l    -88(a6), d0                         
0962  66000010     bne.w    $974                                
0966  53aeffc4     subq.l   #1, -60(a6)                         
096a  202effc4     move.l   -60(a6), d0                         
096e  5280         addq.l   #1, d0                              
0970  42aeffc0     clr.l    -64(a6)                             
0974  202effb8     move.l   -72(a6), d0                         
0978  d0aeffc4     add.l    -60(a6), d0                         
097c  3f00         move.w   d0, -(a7)                           
097e  3f2effde     move.w   -34(a6), -(a7)                      
0982  a893         _MoveTo                                      ; trap $a893
0984  202effb4     move.l   -76(a6), d0                         
0988  90aeffc4     sub.l    -60(a6), d0                         
098c  3f00         move.w   d0, -(a7)                           
098e  3f2effde     move.w   -34(a6), -(a7)                      
0992  a891         _LineTo                                      ; trap $a891
0994  2f2deb72     move.l   -$148e(a5), -(a7)                   
0998  a873         _SetPort                                     ; trap $a873
099a  202efff4     move.l   -12(a6), d0                         
099e  4ead003a     jsr      $3a(a5)                             ; -> CODE1:20de (jt 3)
09a2  2f2eff94     move.l   -108(a6), -(a7)                     
09a6  a873         _SetPort                                     ; trap $a873
09a8  4efaff98     jmp      $942(pc)                            ; pc -> 0942
09ac  0c2e00fffffb cmpi.b   #255, -5(a6)                        
09b2  6600022c     bne.w    $be0                                
09b6  41fa03a2     lea.l    $d5a(pc), a0                        ; pc -> 0d5a
09ba  2008         move.l   a0, d0                              
09bc  223c00000001 move.l   #1, d1                              
09c2  4ead00ca     jsr      $ca(a5)                             ; -> CODE1:026a (jt 21)
09c6  3f3c0008     move.w   #8, -(a7)                           
09ca  a89c         _PenMode                                     ; trap $a89c
09cc  42aeffdc     clr.l    -36(a6)                             
09d0  0cae00000046 cmpi.l   #70, -36(a6)                        
09d8  6c0000f6     bge.w    $ad0                                
09dc  4efa0010     jmp      $9ee(pc)                            ; pc -> 09ee
09e0  52aeffdc     addq.l   #1, -36(a6)                         
09e4  202effdc     move.l   -36(a6), d0                         
09e8  5380         subq.l   #1, d0                              
09ea  4efaffe4     jmp      $9d0(pc)                            ; pc -> 09d0
09ee  4267         clr.w    -(a7)                               
09f0  a861         _Random                                      ; trap $a861
09f2  301f         move.w   (a7)+, d0                           
09f4  48c0         ext.l    d0                                  
09f6  4ead0132     jsr      $132(a5)                            ; -> CODE1:2b32 (jt 34)
09fa  0c8000004097 cmpi.l   #16535, d0                          
0a00  6f00000c     ble.w    $a0e                                
0a04  486deb20     pea.l    -$14e0(a5)                          
0a08  a89d         _PenPat                                      ; trap $a89d
0a0a  4efa0008     jmp      $a14(pc)                            ; pc -> 0a14
0a0e  486deb30     pea.l    -$14d0(a5)                          
0a12  a89d         _PenPat                                      ; trap $a89d
0a14  4267         clr.w    -(a7)                               
0a16  a861         _Random                                      ; trap $a861
0a18  301f         move.w   (a7)+, d0                           
0a1a  48c0         ext.l    d0                                  
0a1c  4ead0132     jsr      $132(a5)                            ; -> CODE1:2b32 (jt 34)
0a20  322effea     move.w   -22(a6), d1                         
0a24  926effe6     sub.w    -26(a6), d1                         
0a28  48c1         ext.l    d1                                  
0a2a  4ead00e2     jsr      $e2(a5)                             ; -> CODE1:0138 (jt 24)
0a2e  2001         move.l   d1, d0                              
0a30  223c00030000 move.l   #196608, d1                         
0a36  c141         exg.l    d0, d1                              
0a38  4ead01d2     jsr      $1d2(a5)                            ; -> CODE1:0178 (jt 54)
0a3c  2001         move.l   d1, d0                              
0a3e  d0aeffb8     add.l    -72(a6), d0                         
0a42  3f00         move.w   d0, -(a7)                           
0a44  3f2debd4     move.w   -$142c(a5), -(a7)                   
0a48  a893         _MoveTo                                      ; trap $a893
0a4a  4267         clr.w    -(a7)                               
0a4c  a861         _Random                                      ; trap $a861
0a4e  301f         move.w   (a7)+, d0                           
0a50  48c0         ext.l    d0                                  
0a52  4ead0132     jsr      $132(a5)                            ; -> CODE1:2b32 (jt 34)
0a56  322effea     move.w   -22(a6), d1                         
0a5a  926effe6     sub.w    -26(a6), d1                         
0a5e  48c1         ext.l    d1                                  
0a60  4ead00e2     jsr      $e2(a5)                             ; -> CODE1:0138 (jt 24)
0a64  2001         move.l   d1, d0                              
0a66  223c00008000 move.l   #32768, d1                          
0a6c  c141         exg.l    d0, d1                              
0a6e  4ead01d2     jsr      $1d2(a5)                            ; -> CODE1:0178 (jt 54)
0a72  2001         move.l   d1, d0                              
0a74  322effe6     move.w   -26(a6), d1                         
0a78  48c1         ext.l    d1                                  
0a7a  d081         add.l    d1, d0                              
0a7c  3f00         move.w   d0, -(a7)                           
0a7e  4267         clr.w    -(a7)                               
0a80  a861         _Random                                      ; trap $a861
0a82  301f         move.w   (a7)+, d0                           
0a84  48c0         ext.l    d0                                  
0a86  4ead0132     jsr      $132(a5)                            ; -> CODE1:2b32 (jt 34)
0a8a  222effac     move.l   -84(a6), d1                         
0a8e  4ead00e2     jsr      $e2(a5)                             ; -> CODE1:0138 (jt 24)
0a92  2001         move.l   d1, d0                              
0a94  e480         asr.l    #2, d0                              
0a96  223c00008000 move.l   #32768, d1                          
0a9c  c141         exg.l    d0, d1                              
0a9e  4ead01d2     jsr      $1d2(a5)                            ; -> CODE1:0178 (jt 54)
0aa2  2001         move.l   d1, d0                              
0aa4  322effe4     move.w   -28(a6), d1                         
0aa8  48c1         ext.l    d1                                  
0aaa  d081         add.l    d1, d0                              
0aac  222effac     move.l   -84(a6), d1                         
0ab0  e481         asr.l    #2, d1                              
0ab2  9081         sub.l    d1, d0                              
0ab4  3f00         move.w   d0, -(a7)                           
0ab6  a891         _LineTo                                      ; trap $a891
0ab8  2f2deb72     move.l   -$148e(a5), -(a7)                   
0abc  a873         _SetPort                                     ; trap $a873
0abe  202efff4     move.l   -12(a6), d0                         
0ac2  4ead003a     jsr      $3a(a5)                             ; -> CODE1:20de (jt 3)
0ac6  2f2eff94     move.l   -108(a6), -(a7)                     
0aca  a873         _SetPort                                     ; trap $a873
0acc  4efaff12     jmp      $9e0(pc)                            ; pc -> 09e0
0ad0  3f3c0008     move.w   #8, -(a7)                           
0ad4  a89c         _PenMode                                     ; trap $a89c
0ad6  42aeffdc     clr.l    -36(a6)                             
0ada  0cae00000046 cmpi.l   #70, -36(a6)                        
0ae2  6c0000f6     bge.w    $bda                                
0ae6  4efa0010     jmp      $af8(pc)                            ; pc -> 0af8
0aea  52aeffdc     addq.l   #1, -36(a6)                         
0aee  202effdc     move.l   -36(a6), d0                         
0af2  5380         subq.l   #1, d0                              
0af4  4efaffe4     jmp      $ada(pc)                            ; pc -> 0ada
0af8  4267         clr.w    -(a7)                               
0afa  a861         _Random                                      ; trap $a861
0afc  301f         move.w   (a7)+, d0                           
0afe  48c0         ext.l    d0                                  
0b00  4ead0132     jsr      $132(a5)                            ; -> CODE1:2b32 (jt 34)
0b04  0c8000004097 cmpi.l   #16535, d0                          
0b0a  6f00000c     ble.w    $b18                                
0b0e  486deb20     pea.l    -$14e0(a5)                          
0b12  a89d         _PenPat                                      ; trap $a89d
0b14  4efa0008     jmp      $b1e(pc)                            ; pc -> 0b1e
0b18  486deb30     pea.l    -$14d0(a5)                          
0b1c  a89d         _PenPat                                      ; trap $a89d
0b1e  4267         clr.w    -(a7)                               
0b20  a861         _Random                                      ; trap $a861
0b22  301f         move.w   (a7)+, d0                           
0b24  48c0         ext.l    d0                                  
0b26  4ead0132     jsr      $132(a5)                            ; -> CODE1:2b32 (jt 34)
0b2a  322effea     move.w   -22(a6), d1                         
0b2e  926effe6     sub.w    -26(a6), d1                         
0b32  48c1         ext.l    d1                                  
0b34  4ead00e2     jsr      $e2(a5)                             ; -> CODE1:0138 (jt 24)
0b38  2001         move.l   d1, d0                              
0b3a  223c00030000 move.l   #196608, d1                         
0b40  c141         exg.l    d0, d1                              
0b42  4ead01d2     jsr      $1d2(a5)                            ; -> CODE1:0178 (jt 54)
0b46  2001         move.l   d1, d0                              
0b48  d0aeffb8     add.l    -72(a6), d0                         
0b4c  3f00         move.w   d0, -(a7)                           
0b4e  3f2debd4     move.w   -$142c(a5), -(a7)                   
0b52  a893         _MoveTo                                      ; trap $a893
0b54  4267         clr.w    -(a7)                               
0b56  a861         _Random                                      ; trap $a861
0b58  301f         move.w   (a7)+, d0                           
0b5a  48c0         ext.l    d0                                  
0b5c  4ead0132     jsr      $132(a5)                            ; -> CODE1:2b32 (jt 34)
0b60  322effea     move.w   -22(a6), d1                         
0b64  926effe6     sub.w    -26(a6), d1                         
0b68  48c1         ext.l    d1                                  
0b6a  4ead00e2     jsr      $e2(a5)                             ; -> CODE1:0138 (jt 24)
0b6e  2001         move.l   d1, d0                              
0b70  223c00008000 move.l   #32768, d1                          
0b76  c141         exg.l    d0, d1                              
0b78  4ead01d2     jsr      $1d2(a5)                            ; -> CODE1:0178 (jt 54)
0b7c  2001         move.l   d1, d0                              
0b7e  322effe6     move.w   -26(a6), d1                         
0b82  48c1         ext.l    d1                                  
0b84  d081         add.l    d1, d0                              
0b86  3f00         move.w   d0, -(a7)                           
0b88  4267         clr.w    -(a7)                               
0b8a  a861         _Random                                      ; trap $a861
0b8c  301f         move.w   (a7)+, d0                           
0b8e  48c0         ext.l    d0                                  
0b90  4ead0132     jsr      $132(a5)                            ; -> CODE1:2b32 (jt 34)
0b94  222effac     move.l   -84(a6), d1                         
0b98  4ead00e2     jsr      $e2(a5)                             ; -> CODE1:0138 (jt 24)
0b9c  2001         move.l   d1, d0                              
0b9e  e480         asr.l    #2, d0                              
0ba0  223c00008000 move.l   #32768, d1                          
0ba6  c141         exg.l    d0, d1                              
0ba8  4ead01d2     jsr      $1d2(a5)                            ; -> CODE1:0178 (jt 54)
0bac  2001         move.l   d1, d0                              
0bae  322effe4     move.w   -28(a6), d1                         
0bb2  48c1         ext.l    d1                                  
0bb4  d081         add.l    d1, d0                              
0bb6  222effac     move.l   -84(a6), d1                         
0bba  e481         asr.l    #2, d1                              
0bbc  9081         sub.l    d1, d0                              
0bbe  3f00         move.w   d0, -(a7)                           
0bc0  a891         _LineTo                                      ; trap $a891
0bc2  2f2deb72     move.l   -$148e(a5), -(a7)                   
0bc6  a873         _SetPort                                     ; trap $a873
0bc8  202efff4     move.l   -12(a6), d0                         
0bcc  4ead003a     jsr      $3a(a5)                             ; -> CODE1:20de (jt 3)
0bd0  2f2eff94     move.l   -108(a6), -(a7)                     
0bd4  a873         _SetPort                                     ; trap $a873
0bd6  4efaff12     jmp      $aea(pc)                            ; pc -> 0aea
0bda  486deb20     pea.l    -$14e0(a5)                          
0bde  a89d         _PenPat                                      ; trap $a89d
0be0  4efa0012     jmp      $bf4(pc)                            ; pc -> 0bf4
0be4  41fa0174     lea.l    $d5a(pc), a0                        ; pc -> 0d5a
0be8  2008         move.l   a0, d0                              
0bea  223c00000001 move.l   #1, d1                              
0bf0  4ead00ca     jsr      $ca(a5)                             ; -> CODE1:026a (jt 21)
0bf4  206effec     movea.l  -20(a6), a0                         
0bf8  0c28000500e8 cmpi.b   #5, 232(a0)                         
0bfe  6606         bne.b    $c06                                
0c00  0c2e00fffffb cmpi.b   #255, -5(a6)                        
0c06  6600000c     bne.w    $c14                                
0c0a  41fa03bf     lea.l    $fcb(pc), a0                        ; pc -> 0fcb "That was a good shot, too bad it was your subtender!"
0c0e  2008         move.l   a0, d0                              
0c10  4ead017a     jsr      $17a(a5)                            ; -> CODE1:5d58 (jt 43)
0c14  206effec     movea.l  -20(a6), a0                         
0c18  0c28000500e8 cmpi.b   #5, 232(a0)                         
0c1e  670e         beq.b    $c2e                                
0c20  0c2e00fffffb cmpi.b   #255, -5(a6)                        
0c26  6606         bne.b    $c2e                                
0c28  103c0001     move.b   #1, d0                              
0c2c  6002         bra.b    $c30                                
0c2e  4200         clr.b    d0                                  
0c30  4a00         tst.b    d0                                  
0c32  6700008e     beq.w    $cc2                                
0c36  206efff0     movea.l  -16(a6), a0                         
0c3a  0c2800010102 cmpi.b   #1, 258(a0)                         
0c40  6604         bne.b    $c46                                
0c42  4a2dec06     tst.b    -$13fa(a5)                          
0c46  6600007a     bne.w    $cc2                                
0c4a  52adebfe     addq.l   #1, -$1402(a5)                      
0c4e  202debfe     move.l   -$1402(a5), d0                      
0c52  5380         subq.l   #1, d0                              
0c54  206efff0     movea.l  -16(a6), a0                         
0c58  10280100     move.b   256(a0), d0                         
0c5c  4880         ext.w    d0                                  
0c5e  48c0         ext.l    d0                                  
0c60  b0adebfe     cmp.l    -$1402(a5), d0                      
0c64  6712         beq.b    $c78                                
0c66  206efff0     movea.l  -16(a6), a0                         
0c6a  10280106     move.b   262(a0), d0                         
0c6e  4880         ext.w    d0                                  
0c70  48c0         ext.l    d0                                  
0c72  b0adebfe     cmp.l    -$1402(a5), d0                      
0c76  6e06         bgt.b    $c7e                                
0c78  103c0001     move.b   #1, d0                              
0c7c  6002         bra.b    $c80                                
0c7e  4200         clr.b    d0                                  
0c80  4a00         tst.b    d0                                  
0c82  672a         beq.b    $cae                                
0c84  206efff0     movea.l  -16(a6), a0                         
0c88  0c28000f0105 cmpi.b   #15, 261(a0)                        
0c8e  6d14         blt.b    $ca4                                
0c90  226efff0     movea.l  -16(a6), a1                         
0c94  10290105     move.b   261(a1), d0                         
0c98  4880         ext.w    d0                                  
0c9a  c1fc0e10     muls.w   #3600, d0                           
0c9e  b0adebee     cmp.l    -$1412(a5), d0                      
0ca2  6f06         ble.b    $caa                                
0ca4  103c0001     move.b   #1, d0                              
0ca8  6002         bra.b    $cac                                
0caa  4200         clr.b    d0                                  
0cac  4a00         tst.b    d0                                  
0cae  67000012     beq.w    $cc2                                
0cb2  41fa02b0     lea.l    $f64(pc), a0                        ; pc -> 0f64 "Required number of ships have been sunk. Return to allied quadrant immediately to complete the mission"
0cb6  2008         move.l   a0, d0                              
0cb8  4ead017a     jsr      $17a(a5)                            ; -> CODE1:5d58 (jt 43)
0cbc  1b7c00ffec06 move.b   #255, -$13fa(a5)                    
0cc2  2f2deb72     move.l   -$148e(a5), -(a7)                   
0cc6  a873         _SetPort                                     ; trap $a873
0cc8  3f3c0008     move.w   #8, -(a7)                           
0ccc  a89c         _PenMode                                     ; trap $a89c
0cce  486deb20     pea.l    -$14e0(a5)                          
0cd2  a89d         _PenPat                                      ; trap $a89d
0cd4  206effec     movea.l  -20(a6), a0                         
0cd8  322800e4     move.w   228(a0), d1                         
0cdc  48c1         ext.l    d1                                  
0cde  206effec     movea.l  -20(a6), a0                         
0ce2  302800e2     move.w   226(a0), d0                         
0ce6  48c0         ext.l    d0                                  
0ce8  4ead0052     jsr      $52(a5)                             ; -> CODE1:462c (jt 6)
0cec  3f3c000a     move.w   #10, -(a7)                          
0cf0  a89c         _PenMode                                     ; trap $a89c
0cf2  2f2deb7e     move.l   -$1482(a5), -(a7)                   
0cf6  a873         _SetPort                                     ; trap $a873
0cf8  3f3c000a     move.w   #10, -(a7)                          
0cfc  a89c         _PenMode                                     ; trap $a89c
0cfe  486deb20     pea.l    -$14e0(a5)                          
0d02  a89d         _PenPat                                      ; trap $a89d
0d04  0c2e00fffffb cmpi.b   #255, -5(a6)                        
0d0a  66000040     bne.w    $d4c                                
0d0e  4a2deb71     tst.b    -$148f(a5)                          
0d12  6700000a     beq.w    $d1e                                
0d16  202efff4     move.l   -12(a6), d0                         
0d1a  4ead012a     jsr      $12a(a5)                            ; -> CODE1:2f72 (jt 33)
0d1e  4a2deb71     tst.b    -$148f(a5)                          
0d22  6604         bne.b    $d28                                
0d24  4a2deb70     tst.b    -$1490(a5)                          
0d28  6600001e     bne.w    $d48                                
0d2c  486effe4     pea.l    -28(a6)                             
0d30  4267         clr.w    -(a7)                               
0d32  4267         clr.w    -(a7)                               
0d34  3f3c01fe     move.w   #510, -(a7)                         
0d38  3f3c0045     move.w   #69, -(a7)                          
0d3c  a8a7         _SetRect                                     ; trap $a8a7
0d3e  486effe4     pea.l    -28(a6)                             
0d42  486deb30     pea.l    -$14d0(a5)                          
0d46  a8a5         _FillRect                                    ; trap $a8a5
0d48  4efa000a     jmp      $d54(pc)                            ; pc -> 0d54
0d4c  202efff4     move.l   -12(a6), d0                         
0d50  4ead0122     jsr      $122(a5)                            ; -> CODE1:51ba (jt 32)
0d54  4e5e         unlk     a6                                  
0d56  588f         addq.l   #4, a7                              
0d58  4e75         rts                                          
0d5a  02060000     andi.b   #0, d6                              
0d5e  000005e6     ori.b    #230, d0                            
0d62  80fd         dc.w $80fd                                   
0d64  fd01         dc.w     $fd01                               
0d66  fd02         dc.w     $fd02                               
0d68  fc03         dc.w     $fc03                               
0d6a  fc04         dc.w     $fc04                               
0d6c  fc05         dc.w     $fc05                               
0d6e  fcfc         dc.w     $fcfc                               
0d70  06fc         dc.w $06fc                                   
0d72  07fc         dc.w $07fc                                   
0d74  0808         dc.w $0808                                   
0d76  fc09         dc.w     $fc09                               
0d78  09fc         dc.w $09fc                                   
0d7a  0afc         dc.w $0afc                                   
0d7c  0b0b0bfc     movep.w  3068(a3), d5                        
0d80  0cfc         dc.w $0cfc                                   
0d82  0c0c         dc.w $0c0c                                   
0d84  fb0d         dc.w     $fb0d                               
0d86  0dfb         dc.w $0dfb                                   
0d88  0efa         dc.w $0efa                                   
0d8a  0e0f         dc.w $0e0f                                   
0d8c  fa0f         dc.w     $fa0f                               
0d8e  f9f1         dc.w     $f9f1                               
0d90  0ff910f81e10 bset.b   d7, $10f81e10.l                     
0d96  f719         dc.w     $f719                               
0d98  10f71111     move.b   ([a7, d1.w]), (a0)+                 
0d9c  f611eff511ee dc.w     $f611                               
0da2  f512         dc.w     $f512                               
0da4  12f41213     move.b   $13(a4, d1.w), (a1)+                
0da8  f413         dc.w     $f413                               
0daa  13f3eb14f3ea move.b   (a3, a6.l * 2), $f3ea15f3.l         
0db2  1620         move.b   -(a0), d3                           
0db4  16f217e6f218 move.b   ([$f218]), (a3)+                    
0dba  df19         add.b    d7, (a1)+                           
0dbc  f219         dc.w     $f219                               
0dbe  1af11a80     move.b   -$80(a1, d1.l), (a5)+               
0dc2  1bf0         dc.w $1bf0                                   
0dc4  1b361cf0     move.b   -$10(a6, d1.l), -(a5)               
0dc8  1def         dc.w $1def                                   
0dca  1d22         move.b   -(a2), -(a6)                        
0dcc  ee1e         ror.b    #7, d6                              
0dce  e1ee1fed     asl.w    8173(a6)                            
0dd2  2022         move.l   -(a2), d0                           
0dd4  ed20         asl.b    d6, d0                              
0dd6  5ced80a9     sge.b    -$7f57(a5)                          
0dda  ec22         asr.b    d6, d2                              
0ddc  31eb6822ea23 move.w   26658(a3), $ea23.w                  
0de2  8536ea24     or.b     d2, $24(a6, a6.l)                   
0de6  80e9f124     divu.w   -3804(a1), d0                       
0dea  e825         asr.b    d4, d5                              
0dec  25e8         dc.w $25e8                                   
0dee  253d         dc.w $253d                                   
0df0  e738         rol.b    d3, d0                              
0df2  26e7         move.l   -(a7), (a3)+                        
0df4  2629e6c5     move.l   -6459(a1), d3                       
0df8  27e6         dc.w $27e6                                   
0dfa  28e5         move.l   -(a5), (a4)+                        
0dfc  2829e529     move.l   -6871(a1), d4                       
0e00  64e4         bcc.b    $de6                                
0e02  562ae37f     addq.b   #3, -7297(a2)                       
0e06  2be2         dc.w $2be2                                   
0e08  2c46         movea.l  d6, a6                              
0e0a  2ce1         move.l   -(a1), (a6)+                        
0e0c  3f2de0c5     move.w   -$1f3b(a5), -(a7)                   
0e10  2e292ee0     move.l   12000(a1), d7                       
0e14  2ebf         dc.w $2ebf                                   
0e16  cee0         mulu.w   -(a0), d7                           
0e18  e72f         lsl.b    d3, d7                              
0e1a  dfa6         add.l    d7, -(a6)                           
0e1c  2f29df30     move.l   -8400(a1), -(a7)                    
0e20  9080         sub.l    d0, d0                              
0e22  df4e         addx.w   -(a6), -(a7)                        
0e24  c9de         muls.w   (a6)+, d4                           
0e26  6b77         bmi.b    $e9f                                
0e28  ddb7dc33     add.l    d6, $33(a7, a5.l)                   
0e2c  4ddb         dc.w $4ddb                                   
0e2e  3331da80     move.w   -$80(a1, a5.l), -(a1)               
0e32  c6d9         mulu.w   (a1)+, d3                           
0e34  96b1d880     sub.l    -$80(a1, a5.l), d3                  
0e38  6bd7         bmi.b    $e11                                
0e3a  3fd7         dc.w $3fd7                                   
0e3c  363cd65c     move.w   #54876, d3                          
0e40  36d5         move.w   (a5), (a3)+                         
0e42  8f372f3a3758 or.b     d7, ([$37585ad1, a7, d2.l * 8], $383c) 
0e4c  5e38c13a     addq.b   #7, $c13a.w                         
0e50  39a7c0cf     move.w   -(a7), -$31(a4, a4.w)               
0e54  3980a33ad66e move.w   d0, ([$d66e9c3a, a4, a2.w * 2], $78cd) 
0e5e  3b9a80cc     move.w   (a2)+, -$34(a5, a0.w)               
0e62  803b37cb3ca6 or.b     ([$e64], $3ca63cca), d0             
0e6a  3d8ac93d80c8 move.w   a2, ([$80c83eae, a6], a4.l)         
0e72  c63e         dc.w $c63e                                   
0e74  3f9bc53f4041 move.w   (a3)+, ([$4041c444, a7], a4.w * 4, $aaaaaaaa) 
0e7e  c358         and.w    d1, (a0)+                           
0e80  42b4c243     clr.l    $43(a4, a4.w)                       
0e84  a33a         _SetDateTime                                 ; trap $a33a
0e86  44c2         move.w   d2, ccr                             
0e88  3f6c4599c046 move.w   17817(a4), -16314(a7)               
0e8e  46705636     not.w    $36(a0, d5.w)                       
0e92  4780         chk.w    d0, d3                              
0e94  bcb8478e     cmp.l    $478e.w, d6                         
0e98  b74a         cmpm.w   (a2)+, (a3)+                        
0e9a  4346         dc.w $4346                                   
0e9c  a1b7         dc.w $a1b7                                   ; trap $a1b7
0e9e  ba364cb6     cmp.b    -$4a(a6, d4.l), d5                  
0ea2  4c5a         dc.w $4c5a                                   
0ea4  80b5d250     or.l     $50(a5, a5.w), d0                   
0ea8  b89b         cmp.l    (a3)+, d4                           
0eaa  4978         dc.w $4978                                   
0eac  b7b8b24f     eor.l    d3, $b24f.w                         
0eb0  52b6a150     addq.l   #1, (a6, invalid.w)                 
0eb4  b353         eor.w    d1, (a3)                            
0eb6  b589         cmpm.l   (a1)+, (a2)+                        
0eb8  54b3b454     addq.l   #2, $54(a3, a3.w)                   
0ebc  87b35155     or.l     d3, ([a3])                          
0ec0  80b35680     or.l     -$80(a3, d5.w), d0                  
0ec4  81b3b282     or.l     d0, -$7e(a3, a3.w)                  
0ec8  b357         eor.w    d1, (a7)                            
0eca  91b3c658     sub.l    d0, $58(a3, a4.w)                   
0ece  5b59         subq.w   #5, (a1)+                           
0ed0  b3c6         cmpa.l   d6, a1                              
0ed2  aeb3         dc.w $aeb3                                   ; trap $aeb3
0ed4  5ac6         spl.b    d6                                  
0ed6  5d5b         subq.w   #6, (a3)+                           
0ed8  9596         sub.l    d2, (a6)                            
0eda  5c80         addq.l   #6, d0                              
0edc  5f80         subq.l   #7, d0                              
0ede  ac80         _SetPt                                       ; trap $ac80
0ee0  5f7f         dc.w $5f7f                                   
0ee2  7e61         moveq    #97, d7                             
0ee4  607d         bra.b    $f63                                
0ee6  6288         bhi.b    $e70                                
0ee8  6162         bsr.b    $f4c                                
0eea  aa80         dc.w $aa80                                   ; trap $aa80
0eec  62b5         bhi.b    $ea3                                
0eee  805e         or.w     (a6)+, d0                           
0ef0  6279         bhi.b    $f6b                                
0ef2  b580         eor.l    d2, d0                              
0ef4  a87a         _GetClip                                     ; trap $a87a
0ef6  c880         and.l    d0, d4                              
0ef8  635e         bls.b    $f58                                
0efa  8063         or.w     -(a3), d0                           
0efc  b363         eor.w    d1, -(a3)                           
0efe  a663         dc.w $a663                                   ; trap $a663
0f00  80b3a56ebda4 or.l     ([$bda4, a3]), d0                   
0f06  6463         bcc.b    $f6b                                
0f08  a3c5         dc.w $a3c5                                   ; trap $a3c5
0f0a  64a2         bcc.b    $eae                                
0f0c  64a1         bcc.b    $eaf                                
0f0e  65a0         bcs.b    $eb0                                
0f10  9f80         subx.l   d0, d7                              
0f12  9f9e         sub.l    d7, (a6)+                           
0f14  9e9d         sub.l    (a5)+, d7                           
0f16  9dbd         dc.w $9dbd                                   
0f18  9c689c9b     sub.w    -25445(a0), d6                      
0f1c  699b         bvs.b    $eb9                                
0f1e  809b         or.l     (a3)+, d0                           
0f20  6a9a         bpl.b    $ebc                                
0f22  bd9a         eor.l    d6, (a2)+                           
0f24  6b9a         bmi.b    $ec0                                
0f26  9aab9979     sub.l    -26247(a3), d5                      
0f2a  99a4         sub.l    d4, -(a4)                           
0f2c  8599         or.l     d2, (a1)+                           
0f2e  6d99         blt.b    $ec9                                
0f30  9ba5         sub.l    d5, -(a5)                           
0f32  99759898     sub.w    d4, -$68(a5, a1.l)                  
0f36  9898         sub.l    (a0)+, d4                           
0f38  986f977b     sub.w    -26757(a7), d4                      
0f3c  9774979b966f sub.w    d3, ([, a1.w * 8], $966fa196)       
0f44  6f95         ble.b    $edb                                
0f46  b795         eor.l    d3, (a5)                            
0f48  6f95         ble.b    $edf                                
0f4a  9481         sub.l    d1, d2                              

; ---- CODE14:0f4c ----
0f4c  9494         sub.l    (a4), d2                            
0f4e  a593         dc.w $a593                                   ; trap $a593
0f50  6f93         ble.b    $ee5                                
0f52  936f9292     sub.w    d1, -28014(a7)                      
0f56  9c92         sub.l    (a2), d6                            
0f58  6f92         ble.b    $eec                                
0f5a  7092         moveq    #146, d0                            
0f5c  9191         sub.l    d0, (a1)                            
0f5e  9090         sub.l    (a0), d0                            
0f60  8080         or.l     d0, d0                              
0f62  4e75         rts                                          
0f64  526571756972 dc.b "Required number of ships have been sunk. Return to allied quadrant immediately to complete the mission" 
0fcb  546861742077 dc.b "That was a good shot, too bad it was your subtender!" 
