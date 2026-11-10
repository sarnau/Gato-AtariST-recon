
; ---- CODE10:0000 ----
0000  42a7         clr.l    -(a7)                               
0002  4e56fff0     link.w   a6, #65520                          
0006  486efff4     pea.l    -12(a6)                             
000a  4267         clr.w    -(a7)                               
000c  4267         clr.w    -(a7)                               
000e  3f3c0137     move.w   #311, -(a7)                         
0012  3f3c00dd     move.w   #221, -(a7)                         
0016  a8a7         _SetRect                                     ; trap $a8a7
0018  486efff4     pea.l    -12(a6)                             
001c  a87b         _ClipRect                                    ; trap $a87b
001e  4ead00ea     jsr      $ea(a5)                             ; -> CODE1:1b50 (jt 25)
0022  486deb28     pea.l    -$14d8(a5)                          
0026  a89d         _PenPat                                      ; trap $a89d
0028  3f3c0008     move.w   #8, -(a7)                           
002c  a89c         _PenMode                                     ; trap $a89c
002e  2d7c00000037 move.l   #55, -16(a6)                        
0036  0cae000000dc cmpi.l   #220, -16(a6)                       
003e  6c000026     bge.w    $66                                 
0042  4efa000e     jmp      $52(pc)                             ; pc -> 0052
0046  06ae00000037 addi.l   #55, -16(a6)                        
004e  4efaffe6     jmp      $36(pc)                             ; pc -> 0036
0052  4267         clr.w    -(a7)                               
0054  3f2efff2     move.w   -14(a6), -(a7)                      
0058  a893         _MoveTo                                      ; trap $a893
005a  3f3c0124     move.w   #292, -(a7)                         
005e  4267         clr.w    -(a7)                               
0060  a892         _Line                                        ; trap $a892
0062  4efaffe2     jmp      $46(pc)                             ; pc -> 0046
0066  2d7c00000049 move.l   #73, -16(a6)                        
006e  0cae00000122 cmpi.l   #290, -16(a6)                       
0076  6c000026     bge.w    $9e                                 
007a  4efa000e     jmp      $8a(pc)                             ; pc -> 008a
007e  06ae00000037 addi.l   #55, -16(a6)                        
0086  4efaffe6     jmp      $6e(pc)                             ; pc -> 006e
008a  3f2efff2     move.w   -14(a6), -(a7)                      
008e  4267         clr.w    -(a7)                               
0090  a893         _MoveTo                                      ; trap $a893
0092  4267         clr.w    -(a7)                               
0094  3f3c00dc     move.w   #220, -(a7)                         
0098  a892         _Line                                        ; trap $a892
009a  4efaffe2     jmp      $7e(pc)                             ; pc -> 007e
009e  486deb20     pea.l    -$14e0(a5)                          
00a2  a89d         _PenPat                                      ; trap $a89d
00a4  486efff4     pea.l    -12(a6)                             
00a8  3f3cffff     move.w   #65535, -(a7)                       
00ac  3f3cffff     move.w   #65535, -(a7)                       
00b0  3f3c0012     move.w   #18, -(a7)                          
00b4  3f3c00dd     move.w   #221, -(a7)                         
00b8  a8a7         _SetRect                                     ; trap $a8a7
00ba  486efff4     pea.l    -12(a6)                             
00be  486deb38     pea.l    -$14c8(a5)                          
00c2  a8a5         _FillRect                                    ; trap $a8a5
00c4  486efff4     pea.l    -12(a6)                             
00c8  a8a1         _FrameRect                                   ; trap $a8a1
00ca  486efff4     pea.l    -12(a6)                             
00ce  3f3c0125     move.w   #293, -(a7)                         
00d2  3f3cffff     move.w   #65535, -(a7)                       
00d6  3f3c0137     move.w   #311, -(a7)                         
00da  3f3c00dd     move.w   #221, -(a7)                         
00de  a8a7         _SetRect                                     ; trap $a8a7
00e0  486efff4     pea.l    -12(a6)                             
00e4  486deb38     pea.l    -$14c8(a5)                          
00e8  a8a5         _FillRect                                    ; trap $a8a5
00ea  486efff4     pea.l    -12(a6)                             
00ee  a8a1         _FrameRect                                   ; trap $a8a1
00f0  42aefff0     clr.l    -16(a6)                             
00f4  0cae0000000c cmpi.l   #12, -16(a6)                        
00fc  6c000046     bge.w    $144                                
0100  4efa0010     jmp      $112(pc)                            ; pc -> 0112
0104  52aefff0     addq.l   #1, -16(a6)                         
0108  202efff0     move.l   -16(a6), d0                         
010c  5380         subq.l   #1, d0                              
010e  4efaffe4     jmp      $f4(pc)                             ; pc -> 00f4
0112  42a7         clr.l    -(a7)                               
0114  41edeb40     lea.l    -$14c0(a5), a0                      
0118  202efff0     move.l   -16(a6), d0                         
011c  e588         lsl.l    #2, d0                              
011e  d1c0         adda.l   d0, a0                              
0120  2010         move.l   (a0), d0                            
0122  068000000190 addi.l   #400, d0                            
0128  3f00         move.w   d0, -(a7)                           
012a  a9bc         _GetPicture                                  ; trap $a9bc
012c  205f         movea.l  (a7)+, a0                           
012e  2f08         move.l   a0, -(a7)                           
0130  41edea90     lea.l    -$1570(a5), a0                      
0134  202efff0     move.l   -16(a6), d0                         
0138  e788         lsl.l    #3, d0                              
013a  d1c0         adda.l   d0, a0                              
013c  2f08         move.l   a0, -(a7)                           
013e  a8f6         _DrawPicture                                 ; trap $a8f6
0140  4efaffc2     jmp      $104(pc)                            ; pc -> 0104
0144  3f3c000a     move.w   #10, -(a7)                          
0148  a89c         _PenMode                                     ; trap $a89c
014a  486efff4     pea.l    -12(a6)                             
014e  3f3c0013     move.w   #19, -(a7)                          
0152  4267         clr.w    -(a7)                               
0154  3f3c0124     move.w   #292, -(a7)                         
0158  3f3c00dd     move.w   #221, -(a7)                         
015c  a8a7         _SetRect                                     ; trap $a8a7
015e  486efff4     pea.l    -12(a6)                             
0162  a87b         _ClipRect                                    ; trap $a87b
0164  4e5e         unlk     a6                                  
0166  588f         addq.l   #4, a7                              
0168  4e75         rts                                          

; ---- CODE10:016a ----
016a  42a7         clr.l    -(a7)                               
016c  4e56ffec     link.w   a6, #65516                          
0170  2d40fff8     move.l   d0, -8(a6)                          
0174  4ead00ea     jsr      $ea(a5)                             ; -> CODE1:1b50 (jt 25)
0178  486efff0     pea.l    -16(a6)                             
017c  4267         clr.w    -(a7)                               
017e  4267         clr.w    -(a7)                               
0180  3f3c006d     move.w   #109, -(a7)                         
0184  3f3c006d     move.w   #109, -(a7)                         
0188  a8a7         _SetRect                                     ; trap $a8a7
018a  2d7c00000016 move.l   #22, -20(a6)                        
0192  0cae0000006e cmpi.l   #110, -20(a6)                       
019a  6c000038     bge.w    $1d4                                
019e  4efa000e     jmp      $1ae(pc)                            ; pc -> 01ae
01a2  06ae00000016 addi.l   #22, -20(a6)                        
01aa  4efaffe6     jmp      $192(pc)                            ; pc -> 0192
01ae  4267         clr.w    -(a7)                               
01b0  3f2effee     move.w   -18(a6), -(a7)                      
01b4  a893         _MoveTo                                      ; trap $a893
01b6  3f3c0003     move.w   #3, -(a7)                           
01ba  4267         clr.w    -(a7)                               
01bc  a892         _Line                                        ; trap $a892
01be  3f3c006a     move.w   #106, -(a7)                         
01c2  3f2effee     move.w   -18(a6), -(a7)                      
01c6  a893         _MoveTo                                      ; trap $a893
01c8  3f3c0003     move.w   #3, -(a7)                           
01cc  4267         clr.w    -(a7)                               
01ce  a892         _Line                                        ; trap $a892
01d0  4efaffd0     jmp      $1a2(pc)                            ; pc -> 01a2
01d4  2d7c00000016 move.l   #22, -20(a6)                        
01dc  0cae0000006e cmpi.l   #110, -20(a6)                       
01e4  6c000038     bge.w    $21e                                
01e8  4efa000e     jmp      $1f8(pc)                            ; pc -> 01f8
01ec  06ae00000016 addi.l   #22, -20(a6)                        
01f4  4efaffe6     jmp      $1dc(pc)                            ; pc -> 01dc
01f8  3f2effee     move.w   -18(a6), -(a7)                      
01fc  4267         clr.w    -(a7)                               
01fe  a893         _MoveTo                                      ; trap $a893
0200  4267         clr.w    -(a7)                               
0202  3f3c0003     move.w   #3, -(a7)                           
0206  a892         _Line                                        ; trap $a892
0208  3f2effee     move.w   -18(a6), -(a7)                      
020c  3f3c006a     move.w   #106, -(a7)                         
0210  a893         _MoveTo                                      ; trap $a893
0212  4267         clr.w    -(a7)                               
0214  3f3c0003     move.w   #3, -(a7)                           
0218  a892         _Line                                        ; trap $a892
021a  4efaffd0     jmp      $1ec(pc)                            ; pc -> 01ec
021e  42aeffec     clr.l    -20(a6)                             
0222  0cae0000000c cmpi.l   #12, -20(a6)                        
022a  6c00012c     bge.w    $358                                
022e  4efa0010     jmp      $240(pc)                            ; pc -> 0240
0232  52aeffec     addq.l   #1, -20(a6)                         
0236  202effec     move.l   -20(a6), d0                         
023a  5380         subq.l   #1, d0                              
023c  4efaffe4     jmp      $222(pc)                            ; pc -> 0222
0240  41edeb40     lea.l    -$14c0(a5), a0                      
0244  202effec     move.l   -20(a6), d0                         
0248  e588         lsl.l    #2, d0                              
024a  d1c0         adda.l   d0, a0                              
024c  202efff8     move.l   -8(a6), d0                          
0250  b090         cmp.l    (a0), d0                            
0252  66000100     bne.w    $354                                
0256  41edea90     lea.l    -$1570(a5), a0                      
025a  202effec     move.l   -20(a6), d0                         
025e  e788         lsl.l    #3, d0                              
0260  d1c0         adda.l   d0, a0                              
0262  30280002     move.w   2(a0), d0                           
0266  04400012     subi.w   #18, d0                             
026a  48c0         ext.l    d0                                  
026c  81fc0037     divs.w   #55, d0                             
0270  4840         swap     d0                                  
0272  e348         lsl.w    #1, d0                              
0274  3d40fff2     move.w   d0, -14(a6)                         
0278  41edea90     lea.l    -$1570(a5), a0                      
027c  202effec     move.l   -20(a6), d0                         
0280  e788         lsl.l    #3, d0                              
0282  d1c0         adda.l   d0, a0                              
0284  30280006     move.w   6(a0), d0                           
0288  04400012     subi.w   #18, d0                             
028c  48c0         ext.l    d0                                  
028e  81fc0037     divs.w   #55, d0                             
0292  4840         swap     d0                                  
0294  e348         lsl.w    #1, d0                              
0296  3d40fff6     move.w   d0, -10(a6)                         
029a  41edea90     lea.l    -$1570(a5), a0                      
029e  202effec     move.l   -20(a6), d0                         
02a2  e788         lsl.l    #3, d0                              
02a4  d1c0         adda.l   d0, a0                              
02a6  3010         move.w   (a0), d0                            
02a8  48c0         ext.l    d0                                  
02aa  81fc0037     divs.w   #55, d0                             
02ae  4840         swap     d0                                  
02b0  e348         lsl.w    #1, d0                              
02b2  3d40fff0     move.w   d0, -16(a6)                         
02b6  41edea90     lea.l    -$1570(a5), a0                      
02ba  202effec     move.l   -20(a6), d0                         
02be  e788         lsl.l    #3, d0                              
02c0  d1c0         adda.l   d0, a0                              
02c2  30280004     move.w   4(a0), d0                           
02c6  48c0         ext.l    d0                                  
02c8  81fc0037     divs.w   #55, d0                             
02cc  4840         swap     d0                                  
02ce  e348         lsl.w    #1, d0                              
02d0  3d40fff4     move.w   d0, -12(a6)                         
02d4  42a7         clr.l    -(a7)                               
02d6  202efff8     move.l   -8(a6), d0                          
02da  068000000190 addi.l   #400, d0                            
02e0  3f00         move.w   d0, -(a7)                           
02e2  a9bc         _GetPicture                                  ; trap $a9bc
02e4  205f         movea.l  (a7)+, a0                           
02e6  2f08         move.l   a0, -(a7)                           
02e8  486efff0     pea.l    -16(a6)                             
02ec  a8f6         _DrawPicture                                 ; trap $a8f6
02ee  486efff0     pea.l    -16(a6)                             
02f2  41edea90     lea.l    -$1570(a5), a0                      
02f6  202effec     move.l   -20(a6), d0                         
02fa  e788         lsl.l    #3, d0                              
02fc  d1c0         adda.l   d0, a0                              
02fe  43edea90     lea.l    -$1570(a5), a1                      
0302  202effec     move.l   -20(a6), d0                         
0306  e788         lsl.l    #3, d0                              
0308  d3c0         adda.l   d0, a1                              
030a  30280002     move.w   2(a0), d0                           
030e  90690006     sub.w    6(a1), d0                           
0312  48c0         ext.l    d0                                  
0314  81fc0006     divs.w   #6, d0                              
0318  3f00         move.w   d0, -(a7)                           
031a  41edea90     lea.l    -$1570(a5), a0                      
031e  202effec     move.l   -20(a6), d0                         
0322  e788         lsl.l    #3, d0                              
0324  d1c0         adda.l   d0, a0                              
0326  43edea90     lea.l    -$1570(a5), a1                      
032a  202effec     move.l   -20(a6), d0                         
032e  e788         lsl.l    #3, d0                              
0330  d3c0         adda.l   d0, a1                              
0332  3010         move.w   (a0), d0                            
0334  90690004     sub.w    4(a1), d0                           
0338  48c0         ext.l    d0                                  
033a  81fc0006     divs.w   #6, d0                              
033e  3f00         move.w   d0, -(a7)                           
0340  a8a9         _InsetRect                                   ; trap $a8a9
0342  486deb28     pea.l    -$14d8(a5)                          
0346  a89d         _PenPat                                      ; trap $a89d
0348  486efff0     pea.l    -16(a6)                             
034c  a8b7         _FrameOval                                   ; trap $a8b7
034e  486deb20     pea.l    -$14e0(a5)                          
0352  a89d         _PenPat                                      ; trap $a89d
0354  4efafedc     jmp      $232(pc)                            ; pc -> 0232
0358  4e5e         unlk     a6                                  
035a  588f         addq.l   #4, a7                              
035c  4e75         rts                                          

; ---- CODE10:035e ----
035e  42a7         clr.l    -(a7)                               
0360  4e56fff4     link.w   a6, #65524                          
0364  2d40fff8     move.l   d0, -8(a6)                          
0368  486efff4     pea.l    -12(a6)                             
036c  a874         _GetPort                                     ; trap $a874
036e  202deb72     move.l   -$148e(a5), d0                      
0372  222efff8     move.l   -8(a6), d1                          
0376  4eba009c     jsr      $414(pc)                            ; pc -> 0414
037a  0c2d00ffeb71 cmpi.b   #255, -$148f(a5)                    
0380  66000026     bne.w    $3a8                                
0384  202deb76     move.l   -$148a(a5), d0                      
0388  222efff8     move.l   -8(a6), d1                          
038c  4eba0086     jsr      $414(pc)                            ; pc -> 0414
0390  202deb7a     move.l   -$1486(a5), d0                      
0394  222efff8     move.l   -8(a6), d1                          
0398  4eba007a     jsr      $414(pc)                            ; pc -> 0414
039c  202deb7e     move.l   -$1482(a5), d0                      
03a0  222efff8     move.l   -8(a6), d1                          
03a4  4eba006e     jsr      $414(pc)                            ; pc -> 0414
03a8  0c2d00ffeb70 cmpi.b   #255, -$1490(a5)                    
03ae  6600001a     bne.w    $3ca                                
03b2  202deb8e     move.l   -$1472(a5), d0                      
03b6  222efff8     move.l   -8(a6), d1                          
03ba  4eba0058     jsr      $414(pc)                            ; pc -> 0414
03be  202deb86     move.l   -$147a(a5), d0                      
03c2  222efff8     move.l   -8(a6), d1                          
03c6  4eba004c     jsr      $414(pc)                            ; pc -> 0414
03ca  4a2deb70     tst.b    -$1490(a5)                          
03ce  6604         bne.b    $3d4                                
03d0  4a2deb71     tst.b    -$148f(a5)                          
03d4  66000026     bne.w    $3fc                                
03d8  202deb76     move.l   -$148a(a5), d0                      
03dc  222efff8     move.l   -8(a6), d1                          
03e0  4eba0032     jsr      $414(pc)                            ; pc -> 0414
03e4  202deb7a     move.l   -$1486(a5), d0                      
03e8  222efff8     move.l   -8(a6), d1                          
03ec  4eba0026     jsr      $414(pc)                            ; pc -> 0414
03f0  202deb8a     move.l   -$1476(a5), d0                      
03f4  222efff8     move.l   -8(a6), d1                          
03f8  4eba001a     jsr      $414(pc)                            ; pc -> 0414
03fc  202deb82     move.l   -$147e(a5), d0                      
0400  222efff8     move.l   -8(a6), d1                          
0404  4eba000e     jsr      $414(pc)                            ; pc -> 0414
0408  2f2efff4     move.l   -12(a6), -(a7)                      
040c  a873         _SetPort                                     ; trap $a873
040e  4e5e         unlk     a6                                  
0410  588f         addq.l   #4, a7                              
0412  4e75         rts                                          

; ---- CODE10:0414 ----
0414  42a7         clr.l    -(a7)                               
0416  4e56ffe8     link.w   a6, #65512                          
041a  48ee0003fff4 movem.l  d0-d1, -12(a6)                      
0420  2f2efff4     move.l   -12(a6), -(a7)                      
0424  a873         _SetPort                                     ; trap $a873
0426  206efff4     movea.l  -12(a6), a0                         
042a  b1edeb72     cmpa.l   -$148e(a5), a0                      
042e  6600002e     bne.w    $45e                                
0432  486effec     pea.l    -20(a6)                             
0436  4267         clr.w    -(a7)                               
0438  4267         clr.w    -(a7)                               
043a  3f3c00c4     move.w   #196, -(a7)                         
043e  3f3c006d     move.w   #109, -(a7)                         
0442  a8a7         _SetRect                                     ; trap $a8a7
0444  42a7         clr.l    -(a7)                               
0446  3f3c0001     move.w   #1, -(a7)                           
044a  a9bc         _GetPicture                                  ; trap $a9bc
044c  205f         movea.l  (a7)+, a0                           
044e  2f08         move.l   a0, -(a7)                           
0450  486effec     pea.l    -20(a6)                             
0454  a8f6         _DrawPicture                                 ; trap $a8f6
0456  202efff8     move.l   -8(a6), d0                          
045a  4ead0092     jsr      $92(a5)                             ; -> CODE1:22b2 (jt 14)
045e  206efff4     movea.l  -12(a6), a0                         
0462  b1edeb76     cmpa.l   -$148a(a5), a0                      
0466  6600003a     bne.w    $4a2                                
046a  206efff8     movea.l  -8(a6), a0                          
046e  30280484     move.w   1156(a0), d0                        
0472  48c0         ext.l    d0                                  
0474  81fc1388     divs.w   #5000, d0                           
0478  323c0003     move.w   #3, d1                              
047c  9240         sub.w    d0, d1                              
047e  c3fc0005     muls.w   #5, d1                              
0482  206efff8     movea.l  -8(a6), a0                          
0486  30280482     move.w   1154(a0), d0                        
048a  48c0         ext.l    d0                                  
048c  81fc1388     divs.w   #5000, d0                           
0490  5240         addq.w   #1, d0                              
0492  48c0         ext.l    d0                                  
0494  d280         add.l    d0, d1                              
0496  2d41ffe8     move.l   d1, -24(a6)                         
049a  202effe8     move.l   -24(a6), d0                         
049e  4ebafcca     jsr      $16a(pc)                            ; pc -> 016a
04a2  206efff4     movea.l  -12(a6), a0                         
04a6  b1edeb7a     cmpa.l   -$1486(a5), a0                      
04aa  66000060     bne.w    $50c                                
04ae  486effec     pea.l    -20(a6)                             
04b2  4267         clr.w    -(a7)                               
04b4  4267         clr.w    -(a7)                               
04b6  3f3c00c9     move.w   #201, -(a7)                         
04ba  3f3c006d     move.w   #109, -(a7)                         
04be  a8a7         _SetRect                                     ; trap $a8a7
04c0  42a7         clr.l    -(a7)                               
04c2  3f3c0003     move.w   #3, -(a7)                           
04c6  a9bc         _GetPicture                                  ; trap $a9bc
04c8  205f         movea.l  (a7)+, a0                           
04ca  2f08         move.l   a0, -(a7)                           
04cc  486effec     pea.l    -20(a6)                             
04d0  a8f6         _DrawPicture                                 ; trap $a8f6
04d2  42aeffe8     clr.l    -24(a6)                             
04d6  0cae0000000e cmpi.l   #14, -24(a6)                        
04de  6c00002c     bge.w    $50c                                
04e2  4efa0010     jmp      $4f4(pc)                            ; pc -> 04f4
04e6  52aeffe8     addq.l   #1, -24(a6)                         
04ea  202effe8     move.l   -24(a6), d0                         
04ee  5380         subq.l   #1, d0                              
04f0  4efaffe4     jmp      $4d6(pc)                            ; pc -> 04d6
04f4  206efff8     movea.l  -8(a6), a0                          
04f8  d1fc000000f2 adda.l   #242, a0                            
04fe  2008         move.l   a0, d0                              
0500  222effe8     move.l   -24(a6), d1                         
0504  4ead00ba     jsr      $ba(a5)                             ; -> CODE1:481a (jt 19)
0508  4efaffdc     jmp      $4e6(pc)                            ; pc -> 04e6
050c  206efff4     movea.l  -12(a6), a0                         
0510  b1edeb7e     cmpa.l   -$1482(a5), a0                      
0514  66000072     bne.w    $588                                
0518  486effec     pea.l    -20(a6)                             
051c  4267         clr.w    -(a7)                               
051e  4267         clr.w    -(a7)                               
0520  3f3c01fc     move.w   #508, -(a7)                         
0524  3f3c006e     move.w   #110, -(a7)                         
0528  a8a7         _SetRect                                     ; trap $a8a7
052a  486effec     pea.l    -20(a6)                             
052e  a87b         _ClipRect                                    ; trap $a87b
0530  486effec     pea.l    -20(a6)                             
0534  4267         clr.w    -(a7)                               
0536  4267         clr.w    -(a7)                               
0538  3f3c0047     move.w   #71, -(a7)                          
053c  3f3c006e     move.w   #110, -(a7)                         
0540  a8a7         _SetRect                                     ; trap $a8a7
0542  42a7         clr.l    -(a7)                               
0544  3f3c0004     move.w   #4, -(a7)                           
0548  a9bc         _GetPicture                                  ; trap $a9bc
054a  205f         movea.l  (a7)+, a0                           
054c  2f08         move.l   a0, -(a7)                           
054e  486effec     pea.l    -20(a6)                             
0552  a8f6         _DrawPicture                                 ; trap $a8f6
0554  486effec     pea.l    -20(a6)                             
0558  3f3c01b5     move.w   #437, -(a7)                         
055c  4267         clr.w    -(a7)                               
055e  3f3c01fc     move.w   #508, -(a7)                         
0562  3f3c006e     move.w   #110, -(a7)                         
0566  a8a7         _SetRect                                     ; trap $a8a7
0568  42a7         clr.l    -(a7)                               
056a  3f3c0005     move.w   #5, -(a7)                           
056e  a9bc         _GetPicture                                  ; trap $a9bc
0570  205f         movea.l  (a7)+, a0                           
0572  2f08         move.l   a0, -(a7)                           
0574  486effec     pea.l    -20(a6)                             
0578  a8f6         _DrawPicture                                 ; trap $a8f6
057a  2f2deafc     move.l   -$1504(a5), -(a7)                   
057e  a879         _SetClip                                     ; trap $a879
0580  202efff8     move.l   -8(a6), d0                          
0584  4ead012a     jsr      $12a(a5)                            ; -> CODE1:2f72 (jt 33)
0588  206efff4     movea.l  -12(a6), a0                         
058c  b1edeb82     cmpa.l   -$147e(a5), a0                      
0590  660000ec     bne.w    $67e                                
0594  486effec     pea.l    -20(a6)                             
0598  4267         clr.w    -(a7)                               
059a  4267         clr.w    -(a7)                               
059c  3f3c0154     move.w   #340, -(a7)                         
05a0  3f3c0063     move.w   #99, -(a7)                          
05a4  a8a7         _SetRect                                     ; trap $a8a7
05a6  42a7         clr.l    -(a7)                               
05a8  3f3c0006     move.w   #6, -(a7)                           
05ac  a9bc         _GetPicture                                  ; trap $a9bc
05ae  205f         movea.l  (a7)+, a0                           
05b0  2f08         move.l   a0, -(a7)                           
05b2  486effec     pea.l    -20(a6)                             
05b6  a8f6         _DrawPicture                                 ; trap $a8f6
05b8  486effec     pea.l    -20(a6)                             
05bc  3f3c0154     move.w   #340, -(a7)                         
05c0  4267         clr.w    -(a7)                               
05c2  3f3c01fc     move.w   #508, -(a7)                         
05c6  3f3c0063     move.w   #99, -(a7)                          
05ca  a8a7         _SetRect                                     ; trap $a8a7
05cc  42a7         clr.l    -(a7)                               
05ce  3f3c0007     move.w   #7, -(a7)                           
05d2  a9bc         _GetPicture                                  ; trap $a9bc
05d4  205f         movea.l  (a7)+, a0                           
05d6  2f08         move.l   a0, -(a7)                           
05d8  486effec     pea.l    -20(a6)                             
05dc  a8f6         _DrawPicture                                 ; trap $a8f6
05de  206efff8     movea.l  -8(a6), a0                          
05e2  d1fc000000f2 adda.l   #242, a0                            
05e8  2008         move.l   a0, d0                              
05ea  4ead00d2     jsr      $d2(a5)                             ; -> CODE1:300e (jt 22)
05ee  4a2debe3     tst.b    -$141d(a5)                          
05f2  6700002a     beq.w    $61e                                
05f6  486effec     pea.l    -20(a6)                             
05fa  3f3c0054     move.w   #84, -(a7)                          
05fe  3f3c0010     move.w   #16, -(a7)                          
0602  3f3c0094     move.w   #148, -(a7)                         
0606  3f3c0050     move.w   #80, -(a7)                          
060a  a8a7         _SetRect                                     ; trap $a8a7
060c  42a7         clr.l    -(a7)                               
060e  3f3c0457     move.w   #1111, -(a7)                        
0612  a9bc         _GetPicture                                  ; trap $a9bc
0614  205f         movea.l  (a7)+, a0                           
0616  2f08         move.l   a0, -(a7)                           
0618  486effec     pea.l    -20(a6)                             
061c  a8f6         _DrawPicture                                 ; trap $a8f6
061e  4a2debe5     tst.b    -$141b(a5)                          
0622  6700002a     beq.w    $64e                                
0626  486effec     pea.l    -20(a6)                             
062a  3f3c009d     move.w   #157, -(a7)                         
062e  3f3c0010     move.w   #16, -(a7)                          
0632  3f3c00dd     move.w   #221, -(a7)                         
0636  3f3c0050     move.w   #80, -(a7)                          
063a  a8a7         _SetRect                                     ; trap $a8a7
063c  42a7         clr.l    -(a7)                               
063e  3f3c0457     move.w   #1111, -(a7)                        
0642  a9bc         _GetPicture                                  ; trap $a9bc
0644  205f         movea.l  (a7)+, a0                           
0646  2f08         move.l   a0, -(a7)                           
0648  486effec     pea.l    -20(a6)                             
064c  a8f6         _DrawPicture                                 ; trap $a8f6
064e  4a2debe4     tst.b    -$141c(a5)                          
0652  6700002a     beq.w    $67e                                
0656  486effec     pea.l    -20(a6)                             
065a  3f3c000b     move.w   #11, -(a7)                          
065e  3f3c0010     move.w   #16, -(a7)                          
0662  3f3c004b     move.w   #75, -(a7)                          
0666  3f3c0050     move.w   #80, -(a7)                          
066a  a8a7         _SetRect                                     ; trap $a8a7
066c  42a7         clr.l    -(a7)                               
066e  3f3c0457     move.w   #1111, -(a7)                        
0672  a9bc         _GetPicture                                  ; trap $a9bc
0674  205f         movea.l  (a7)+, a0                           
0676  2f08         move.l   a0, -(a7)                           
0678  486effec     pea.l    -20(a6)                             
067c  a8f6         _DrawPicture                                 ; trap $a8f6
067e  206efff4     movea.l  -12(a6), a0                         
0682  b1edeb86     cmpa.l   -$147a(a5), a0                      
0686  66000006     bne.w    $68e                                
068a  4ebaf974     jsr      $0(pc)                              ; pc -> 0000
068e  206efff4     movea.l  -12(a6), a0                         
0692  b1edeb8e     cmpa.l   -$1472(a5), a0                      
0696  66000036     bne.w    $6ce                                
069a  486effec     pea.l    -20(a6)                             
069e  4267         clr.w    -(a7)                               
06a0  4267         clr.w    -(a7)                               
06a2  3f3c00c4     move.w   #196, -(a7)                         
06a6  3f3c006e     move.w   #110, -(a7)                         
06aa  a8a7         _SetRect                                     ; trap $a8a7
06ac  42a7         clr.l    -(a7)                               
06ae  3f3c0020     move.w   #32, -(a7)                          
06b2  a9bc         _GetPicture                                  ; trap $a9bc
06b4  205f         movea.l  (a7)+, a0                           
06b6  2f08         move.l   a0, -(a7)                           
06b8  486effec     pea.l    -20(a6)                             
06bc  a8f6         _DrawPicture                                 ; trap $a8f6
06be  206efff8     movea.l  -8(a6), a0                          
06c2  d1fc000000f2 adda.l   #242, a0                            
06c8  2008         move.l   a0, d0                              
06ca  4ead009a     jsr      $9a(a5)                             ; -> CODE1:35a0 (jt 15)
06ce  206efff4     movea.l  -12(a6), a0                         
06d2  b1edeb8a     cmpa.l   -$1476(a5), a0                      
06d6  66000052     bne.w    $72a                                
06da  486effec     pea.l    -20(a6)                             
06de  4267         clr.w    -(a7)                               
06e0  4267         clr.w    -(a7)                               
06e2  3f3c01fe     move.w   #510, -(a7)                         
06e6  3f3c0045     move.w   #69, -(a7)                          
06ea  a8a7         _SetRect                                     ; trap $a8a7
06ec  4a2debd8     tst.b    -$1428(a5)                          
06f0  67000010     beq.w    $702                                
06f4  486effec     pea.l    -20(a6)                             
06f8  486deb30     pea.l    -$14d0(a5)                          
06fc  a8a5         _FillRect                                    ; trap $a8a5
06fe  4efa000c     jmp      $70c(pc)                            ; pc -> 070c
0702  486effec     pea.l    -20(a6)                             
0706  486deb20     pea.l    -$14e0(a5)                          
070a  a8a5         _FillRect                                    ; trap $a8a5
070c  486effec     pea.l    -20(a6)                             
0710  4267         clr.w    -(a7)                               
0712  3f3c0045     move.w   #69, -(a7)                          
0716  3f3c01fe     move.w   #510, -(a7)                         
071a  3f3c006e     move.w   #110, -(a7)                         
071e  a8a7         _SetRect                                     ; trap $a8a7
0720  486effec     pea.l    -20(a6)                             
0724  486deb28     pea.l    -$14d8(a5)                          
0728  a8a5         _FillRect                                    ; trap $a8a5
072a  4e5e         unlk     a6                                  
072c  588f         addq.l   #4, a7                              
072e  4e75         rts                                          
