
; ---- CODE4:0000 ----
0000  42a7         clr.l    -(a7)                               
0002  4e56fff6     link.w   a6, #65526                          
0006  42a7         clr.l    -(a7)                               
0008  3f3c0101     move.w   #257, -(a7)                         
000c  42a7         clr.l    -(a7)                               
000e  2f3cffffffff move.l   #4294967295, -(a7)                  
0014  a97c         _GetNewDialog                                ; trap $a97c
0016  205f         movea.l  (a7)+, a0                           
0018  2d48fff8     move.l   a0, -8(a6)                          
001c  2f2efff8     move.l   -8(a6), -(a7)                       
0020  a873         _SetPort                                     ; trap $a873
0022  3f3c0002     move.w   #2, -(a7)                           
0026  a887         _TextFont                                    ; trap $a887
0028  42a7         clr.l    -(a7)                               
002a  486efff6     pea.l    -10(a6)                             
002e  a991         _ModalDialog                                 ; trap $a991
0030  2f2efff8     move.l   -8(a6), -(a7)                       
0034  a983         _DisposDialog                                ; trap $a983
0036  4e5e         unlk     a6                                  
0038  588f         addq.l   #4, a7                              
003a  4e75         rts                                          

; ---- CODE4:003c ----
003c  42a7         clr.l    -(a7)                               
003e  4e56fff0     link.w   a6, #65520                          
0042  1d7c00fffff0 move.b   #255, -16(a6)                       
0048  3d7c00fffff6 move.w   #255, -10(a6)                       
004e  102debdc     move.b   -$1424(a5), d0                      
0052  5600         addq.b   #3, d0                              
0054  4880         ext.w    d0                                  
0056  3d40fff4     move.w   d0, -12(a6)                         
005a  42a7         clr.l    -(a7)                               
005c  3f3c012d     move.w   #301, -(a7)                         
0060  42a7         clr.l    -(a7)                               
0062  2f3cffffffff move.l   #4294967295, -(a7)                  
0068  a97c         _GetNewDialog                                ; trap $a97c
006a  205f         movea.l  (a7)+, a0                           
006c  2d48fff8     move.l   a0, -8(a6)                          
0070  322efff4     move.w   -12(a6), d1                         
0074  48c1         ext.l    d1                                  
0076  202efff8     move.l   -8(a6), d0                          
007a  243c000000ff move.l   #255, d2                            
0080  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
0084  4a2efff0     tst.b    -16(a6)                             
0088  670000c6     beq.w    $150                                
008c  42a7         clr.l    -(a7)                               
008e  486efff6     pea.l    -10(a6)                             
0092  a991         _ModalDialog                                 ; trap $a991
0094  302efff6     move.w   -10(a6), d0                         
0098  4efa0068     jmp      $102(pc)                            ; pc -> 0102
009c  302efff4     move.w   -12(a6), d0                         
00a0  5740         subq.w   #3, d0                              
00a2  1b40ebdc     move.b   d0, -$1424(a5)                      
00a6  2f2efff8     move.l   -8(a6), -(a7)                       
00aa  a983         _DisposDialog                                ; trap $a983
00ac  103c0001     move.b   #1, d0                              
00b0  4e5e         unlk     a6                                  
00b2  588f         addq.l   #4, a7                              
00b4  4e75         rts                                          
00b6  2f2efff8     move.l   -8(a6), -(a7)                       
00ba  a983         _DisposDialog                                ; trap $a983
00bc  4200         clr.b    d0                                  
00be  4e5e         unlk     a6                                  
00c0  588f         addq.l   #4, a7                              
00c2  4e75         rts                                          
00c4  302efff4     move.w   -12(a6), d0                         
00c8  b06efff6     cmp.w    -10(a6), d0                         
00cc  6700002c     beq.w    $fa                                 
00d0  322efff4     move.w   -12(a6), d1                         
00d4  48c1         ext.l    d1                                  
00d6  202efff8     move.l   -8(a6), d0                          
00da  4282         clr.l    d2                                  
00dc  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
00e0  322efff6     move.w   -10(a6), d1                         
00e4  48c1         ext.l    d1                                  
00e6  202efff8     move.l   -8(a6), d0                          
00ea  243c000000ff move.l   #255, d2                            
00f0  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
00f4  3d6efff6fff4 move.w   -10(a6), -12(a6)                    
00fa  4efa0050     jmp      $14c(pc)                            ; pc -> 014c
00fe  4efa004c     jmp      $14c(pc)                            ; pc -> 014c
0102  0c400001     cmpi.w   #1, d0                              
0106  6794         beq.b    $9c                                 
0108  0c400002     cmpi.w   #2, d0                              
010c  67a8         beq.b    $b6                                 
010e  0c400003     cmpi.w   #3, d0                              
0112  67b0         beq.b    $c4                                 
0114  0c400004     cmpi.w   #4, d0                              
0118  67aa         beq.b    $c4                                 
011a  0c400005     cmpi.w   #5, d0                              
011e  67a4         beq.b    $c4                                 
0120  0c400006     cmpi.w   #6, d0                              
0124  679e         beq.b    $c4                                 
0126  0c400007     cmpi.w   #7, d0                              
012a  6798         beq.b    $c4                                 
012c  0c400008     cmpi.w   #8, d0                              
0130  6792         beq.b    $c4                                 
0132  0c400009     cmpi.w   #9, d0                              
0136  678c         beq.b    $c4                                 
0138  0c40000a     cmpi.w   #10, d0                             
013c  6786         beq.b    $c4                                 
013e  0c40000b     cmpi.w   #11, d0                             
0142  6780         beq.b    $c4                                 
0144  0c40000c     cmpi.w   #12, d0                             
0148  6700ff7a     beq.w    $c4                                 
014c  4efaff36     jmp      $84(pc)                             ; pc -> 0084
0150  4e5e         unlk     a6                                  
0152  588f         addq.l   #4, a7                              
0154  4e75         rts                                          

; ---- CODE4:0156 ----
0156  42a7         clr.l    -(a7)                               
0158  4e56fff0     link.w   a6, #65520                          
015c  486efff0     pea.l    -16(a6)                             
0160  3f3c0014     move.w   #20, -(a7)                          
0164  3f3c0050     move.w   #80, -(a7)                          
0168  3f3c01ea     move.w   #490, -(a7)                         
016c  3f3c0122     move.w   #290, -(a7)                         
0170  a8a7         _SetRect                                     ; trap $a8a7
0172  41eefff0     lea.l    -16(a6), a0                         
0176  2008         move.l   a0, d0                              
0178  223c0000000d move.l   #13, d1                             
017e  243c00000001 move.l   #1, d2                              
0184  4ead00f2     jsr      $f2(a5)                             ; -> CODE1:1a84 (jt 26)
0188  2d48fff8     move.l   a0, -8(a6)                          
018c  2f2efff8     move.l   -8(a6), -(a7)                       
0190  a873         _SetPort                                     ; trap $a873
0192  3f3c000c     move.w   #12, -(a7)                          
0196  a88a         _TextSize                                    ; trap $a88a
0198  3f3c0002     move.w   #2, -(a7)                           
019c  a887         _TextFont                                    ; trap $a887
019e  3f3c0001     move.w   #1, -(a7)                           
01a2  a888         _TextFace                                    ; trap $a888
01a4  486efff0     pea.l    -16(a6)                             
01a8  3f3c000a     move.w   #10, -(a7)                          
01ac  3f3c002d     move.w   #45, -(a7)                          
01b0  3f3c0092     move.w   #146, -(a7)                         
01b4  3f3c004e     move.w   #78, -(a7)                          
01b8  a8a7         _SetRect                                     ; trap $a8a7
01ba  42a7         clr.l    -(a7)                               
01bc  3f3c07d3     move.w   #2003, -(a7)                        
01c0  a9bc         _GetPicture                                  ; trap $a9bc
01c2  205f         movea.l  (a7)+, a0                           
01c4  2f08         move.l   a0, -(a7)                           
01c6  486efff0     pea.l    -16(a6)                             
01ca  a8f6         _DrawPicture                                 ; trap $a8f6
01cc  3f3c000a     move.w   #10, -(a7)                          
01d0  3f3c005f     move.w   #95, -(a7)                          
01d4  a893         _MoveTo                                      ; trap $a893
01d6  41fa0377     lea.l    $54f(pc), a0                        ; pc -> 054f "PT Boat"
01da  2008         move.l   a0, d0                              
01dc  4ead015a     jsr      $15a(a5)                            ; -> CODE1:4652 (jt 39)
01e0  486efff0     pea.l    -16(a6)                             
01e4  3f3c00a7     move.w   #167, -(a7)                         
01e8  3f3c0014     move.w   #20, -(a7)                          
01ec  3f3c012f     move.w   #303, -(a7)                         
01f0  3f3c004e     move.w   #78, -(a7)                          
01f4  a8a7         _SetRect                                     ; trap $a8a7
01f6  42a7         clr.l    -(a7)                               
01f8  3f3c0837     move.w   #2103, -(a7)                        
01fc  a9bc         _GetPicture                                  ; trap $a9bc
01fe  205f         movea.l  (a7)+, a0                           
0200  2f08         move.l   a0, -(a7)                           
0202  486efff0     pea.l    -16(a6)                             
0206  a8f6         _DrawPicture                                 ; trap $a8f6
0208  3f3c00a7     move.w   #167, -(a7)                         
020c  3f3c005f     move.w   #95, -(a7)                          
0210  a893         _MoveTo                                      ; trap $a893
0212  41fa031c     lea.l    $530(pc), a0                        ; pc -> 0530 "Destroyer"
0216  2008         move.l   a0, d0                              
0218  4ead015a     jsr      $15a(a5)                            ; -> CODE1:4652 (jt 39)
021c  486efff0     pea.l    -16(a6)                             
0220  3f3c014e     move.w   #334, -(a7)                         
0224  3f3c0019     move.w   #25, -(a7)                          
0228  3f3c01c2     move.w   #450, -(a7)                         
022c  3f3c004e     move.w   #78, -(a7)                          
0230  a8a7         _SetRect                                     ; trap $a8a7
0232  42a7         clr.l    -(a7)                               
0234  3f3c089b     move.w   #2203, -(a7)                        
0238  a9bc         _GetPicture                                  ; trap $a9bc
023a  205f         movea.l  (a7)+, a0                           
023c  2f08         move.l   a0, -(a7)                           
023e  486efff0     pea.l    -16(a6)                             
0242  a8f6         _DrawPicture                                 ; trap $a8f6
0244  3f3c0144     move.w   #324, -(a7)                         
0248  3f3c005f     move.w   #95, -(a7)                          
024c  a893         _MoveTo                                      ; trap $a893
024e  41fa0307     lea.l    $557(pc), a0                        ; pc -> 0557 "Freighter"
0252  2008         move.l   a0, d0                              
0254  4ead015a     jsr      $15a(a5)                            ; -> CODE1:4652 (jt 39)
0258  486efff0     pea.l    -16(a6)                             
025c  3f3c000a     move.w   #10, -(a7)                          
0260  3f3c0090     move.w   #144, -(a7)                         
0264  3f3c0092     move.w   #146, -(a7)                         
0268  3f3c00bb     move.w   #187, -(a7)                         
026c  a8a7         _SetRect                                     ; trap $a8a7
026e  42a7         clr.l    -(a7)                               
0270  3f3c08ff     move.w   #2303, -(a7)                        
0274  a9bc         _GetPicture                                  ; trap $a9bc
0276  205f         movea.l  (a7)+, a0                           
0278  2f08         move.l   a0, -(a7)                           
027a  486efff0     pea.l    -16(a6)                             
027e  a8f6         _DrawPicture                                 ; trap $a8f6
0280  3f3c000a     move.w   #10, -(a7)                          
0284  3f3c00cc     move.w   #204, -(a7)                         
0288  a893         _MoveTo                                      ; trap $a893
028a  41fa02b5     lea.l    $541(pc), a0                        ; pc -> 0541 "Troop Carrier"
028e  2008         move.l   a0, d0                              
0290  4ead015a     jsr      $15a(a5)                            ; -> CODE1:4652 (jt 39)
0294  486efff0     pea.l    -16(a6)                             
0298  3f3c00a7     move.w   #167, -(a7)                         
029c  3f3c0086     move.w   #134, -(a7)                         
02a0  3f3c012f     move.w   #303, -(a7)                         
02a4  3f3c00bb     move.w   #187, -(a7)                         
02a8  a8a7         _SetRect                                     ; trap $a8a7
02aa  42a7         clr.l    -(a7)                               
02ac  3f3c0963     move.w   #2403, -(a7)                        
02b0  a9bc         _GetPicture                                  ; trap $a9bc
02b2  205f         movea.l  (a7)+, a0                           
02b4  2f08         move.l   a0, -(a7)                           
02b6  486efff0     pea.l    -16(a6)                             
02ba  a8f6         _DrawPicture                                 ; trap $a8f6
02bc  3f3c00a7     move.w   #167, -(a7)                         
02c0  3f3c00cc     move.w   #204, -(a7)                         
02c4  a893         _MoveTo                                      ; trap $a893
02c6  41fa0272     lea.l    $53a(pc), a0                        ; pc -> 053a "Tanker"
02ca  2008         move.l   a0, d0                              
02cc  4ead015a     jsr      $15a(a5)                            ; -> CODE1:4652 (jt 39)
02d0  486efff0     pea.l    -16(a6)                             
02d4  3f3c0144     move.w   #324, -(a7)                         
02d8  3f3c0086     move.w   #134, -(a7)                         
02dc  3f3c01cc     move.w   #460, -(a7)                         
02e0  3f3c00bb     move.w   #187, -(a7)                         
02e4  a8a7         _SetRect                                     ; trap $a8a7
02e6  42a7         clr.l    -(a7)                               
02e8  3f3c09c7     move.w   #2503, -(a7)                        
02ec  a9bc         _GetPicture                                  ; trap $a9bc
02ee  205f         movea.l  (a7)+, a0                           
02f0  2f08         move.l   a0, -(a7)                           
02f2  486efff0     pea.l    -16(a6)                             
02f6  a8f6         _DrawPicture                                 ; trap $a8f6
02f8  3f3c0144     move.w   #324, -(a7)                         
02fc  3f3c00cc     move.w   #204, -(a7)                         
0300  a893         _MoveTo                                      ; trap $a893
0302  41fa0222     lea.l    $526(pc), a0                        ; pc -> 0526 "Subtender"
0306  2008         move.l   a0, d0                              
0308  4ead015a     jsr      $15a(a5)                            ; -> CODE1:4652 (jt 39)
030c  4227         clr.b    -(a7)                               
030e  a974         _Button                                      ; trap $a974
0310  101f         move.b   (a7)+, d0                           
0312  4a00         tst.b    d0                                  
0314  66000006     bne.w    $31c                                
0318  4efafff2     jmp      $30c(pc)                            ; pc -> 030c
031c  a9b4         _SystemTask                                  ; trap $a9b4
031e  203c0000ffff move.l   #65535, d0                          
0324  a032         _FlushEvents                                 ; trap $a032
0326  2f2efff8     move.l   -8(a6), -(a7)                       
032a  a914         _DisposWindow                                ; trap $a914
032c  4e5e         unlk     a6                                  
032e  588f         addq.l   #4, a7                              
0330  4e75         rts                                          

; ---- CODE4:0332 ----
0332  42a7         clr.l    -(a7)                               
0334  4e56fff2     link.w   a6, #65522                          
0338  42aefff2     clr.l    -14(a6)                             
033c  0cae00000007 cmpi.l   #7, -14(a6)                         
0344  6c000080     bge.w    $3c6                                
0348  42a7         clr.l    -(a7)                               
034a  202efff2     move.l   -14(a6), d0                         
034e  0680000007e4 addi.l   #2020, d0                           
0354  3f00         move.w   d0, -(a7)                           
0356  42a7         clr.l    -(a7)                               
0358  2f3cffffffff move.l   #4294967295, -(a7)                  
035e  a97c         _GetNewDialog                                ; trap $a97c
0360  205f         movea.l  (a7)+, a0                           
0362  2d48fff8     move.l   a0, -8(a6)                          
0366  2f2efff8     move.l   -8(a6), -(a7)                       
036a  a873         _SetPort                                     ; trap $a873
036c  3f3c0002     move.w   #2, -(a7)                           
0370  a887         _TextFont                                    ; trap $a887
0372  42a7         clr.l    -(a7)                               
0374  486efff6     pea.l    -10(a6)                             
0378  a991         _ModalDialog                                 ; trap $a991
037a  302efff6     move.w   -10(a6), d0                         
037e  4efa0030     jmp      $3b0(pc)                            ; pc -> 03b0
0382  52aefff2     addq.l   #1, -14(a6)                         
0386  2f2efff8     move.l   -8(a6), -(a7)                       
038a  a983         _DisposDialog                                ; trap $a983
038c  4efa0034     jmp      $3c2(pc)                            ; pc -> 03c2
0390  2f2efff8     move.l   -8(a6), -(a7)                       
0394  a983         _DisposDialog                                ; trap $a983
0396  4200         clr.b    d0                                  
0398  4e5e         unlk     a6                                  
039a  588f         addq.l   #4, a7                              
039c  4e75         rts                                          
039e  53aefff2     subq.l   #1, -14(a6)                         
03a2  2f2efff8     move.l   -8(a6), -(a7)                       
03a6  a983         _DisposDialog                                ; trap $a983
03a8  4efa0018     jmp      $3c2(pc)                            ; pc -> 03c2
03ac  4efa0014     jmp      $3c2(pc)                            ; pc -> 03c2
03b0  0c400001     cmpi.w   #1, d0                              
03b4  67cc         beq.b    $382                                
03b6  0c400002     cmpi.w   #2, d0                              
03ba  67d4         beq.b    $390                                
03bc  0c400003     cmpi.w   #3, d0                              
03c0  67dc         beq.b    $39e                                
03c2  4efaff78     jmp      $33c(pc)                            ; pc -> 033c
03c6  4e5e         unlk     a6                                  
03c8  588f         addq.l   #4, a7                              
03ca  4e75         rts                                          

; ---- CODE4:03cc ----
03cc  42a7         clr.l    -(a7)                               
03ce  4e56ffec     link.w   a6, #65516                          
03d2  486efff4     pea.l    -12(a6)                             
03d6  3f3c0042     move.w   #66, -(a7)                          
03da  3f3c0028     move.w   #40, -(a7)                          
03de  3f3c01af     move.w   #431, -(a7)                         
03e2  3f3c0139     move.w   #313, -(a7)                         
03e6  a8a7         _SetRect                                     ; trap $a8a7
03e8  41eefff4     lea.l    -12(a6), a0                         
03ec  2008         move.l   a0, d0                              
03ee  223c0000000c move.l   #12, d1                             
03f4  243c00000001 move.l   #1, d2                              
03fa  4ead00f2     jsr      $f2(a5)                             ; -> CODE1:1a84 (jt 26)
03fe  2d48fff0     move.l   a0, -16(a6)                         
0402  42a7         clr.l    -(a7)                               
0404  3f3c0459     move.w   #1113, -(a7)                        
0408  a9bc         _GetPicture                                  ; trap $a9bc
040a  205f         movea.l  (a7)+, a0                           
040c  2d48ffec     move.l   a0, -20(a6)                         
0410  2f2efff0     move.l   -16(a6), -(a7)                      
0414  a873         _SetPort                                     ; trap $a873
0416  2f2effec     move.l   -20(a6), -(a7)                      
041a  206effec     movea.l  -20(a6), a0                         
041e  2250         movea.l  (a0), a1                            
0420  5489         addq.l   #2, a1                              
0422  2f09         move.l   a1, -(a7)                           
0424  a8f6         _DrawPicture                                 ; trap $a8f6
0426  4227         clr.b    -(a7)                               
0428  a974         _Button                                      ; trap $a974
042a  101f         move.b   (a7)+, d0                           
042c  4a00         tst.b    d0                                  
042e  66000006     bne.w    $436                                
0432  4efafff2     jmp      $426(pc)                            ; pc -> 0426
0436  a9b4         _SystemTask                                  ; trap $a9b4
0438  203c0000ffff move.l   #65535, d0                          
043e  a032         _FlushEvents                                 ; trap $a032
0440  2f2efff0     move.l   -16(a6), -(a7)                      
0444  a914         _DisposWindow                                ; trap $a914
0446  4e5e         unlk     a6                                  
0448  588f         addq.l   #4, a7                              
044a  4e75         rts                                          

; ---- CODE4:044c ----
044c  42a7         clr.l    -(a7)                               
044e  4e56ffc2     link.w   a6, #65474                          
0452  2d40fff8     move.l   d0, -8(a6)                          
0456  42a7         clr.l    -(a7)                               
0458  3f3c14be     move.w   #5310, -(a7)                        
045c  42a7         clr.l    -(a7)                               
045e  2f3cffffffff move.l   #4294967295, -(a7)                  
0464  a97c         _GetNewDialog                                ; trap $a97c
0466  205f         movea.l  (a7)+, a0                           
0468  2d48fff4     move.l   a0, -12(a6)                         
046c  206efff8     movea.l  -8(a6), a0                          
0470  102805c1     move.b   1473(a0), d0                        
0474  4880         ext.w    d0                                  
0476  48c0         ext.l    d0                                  
0478  41eeffe2     lea.l    -30(a6), a0                         
047c  2208         move.l   a0, d1                              
047e  4ead007a     jsr      $7a(a5)                             ; -> CODE1:2ed8 (jt 11)
0482  203c00000e10 move.l   #3600, d0                           
0488  222debee     move.l   -$1412(a5), d1                      
048c  4ead01d2     jsr      $1d2(a5)                            ; -> CODE1:0178 (jt 54)
0490  2001         move.l   d1, d0                              
0492  41eeffd2     lea.l    -46(a6), a0                         
0496  2208         move.l   a0, d1                              
0498  4ead007a     jsr      $7a(a5)                             ; -> CODE1:2ed8 (jt 11)
049c  206efff8     movea.l  -8(a6), a0                          
04a0  203c00000e10 move.l   #3600, d0                           
04a6  222debee     move.l   -$1412(a5), d1                      
04aa  4ead01d2     jsr      $1d2(a5)                            ; -> CODE1:0178 (jt 54)
04ae  102805c1     move.b   1473(a0), d0                        
04b2  4880         ext.w    d0                                  
04b4  48c0         ext.l    d0                                  
04b6  9081         sub.l    d1, d0                              
04b8  41eeffc2     lea.l    -62(a6), a0                         
04bc  2208         move.l   a0, d1                              
04be  4ead007a     jsr      $7a(a5)                             ; -> CODE1:2ed8 (jt 11)
04c2  41eeffe2     lea.l    -30(a6), a0                         
04c6  2008         move.l   a0, d0                              
04c8  4ead00a2     jsr      $a2(a5)                             ; -> CODE1:01ee (jt 16)
04cc  2f08         move.l   a0, -(a7)                           
04ce  41eeffd2     lea.l    -46(a6), a0                         
04d2  2008         move.l   a0, d0                              
04d4  4ead00a2     jsr      $a2(a5)                             ; -> CODE1:01ee (jt 16)
04d8  2f08         move.l   a0, -(a7)                           
04da  41eeffc2     lea.l    -62(a6), a0                         
04de  2008         move.l   a0, d0                              
04e0  4ead00a2     jsr      $a2(a5)                             ; -> CODE1:01ee (jt 16)
04e4  2f08         move.l   a0, -(a7)                           
04e6  42a7         clr.l    -(a7)                               
04e8  a98b         _ParamText                                   ; trap $a98b
04ea  41eeffe2     lea.l    -30(a6), a0                         
04ee  2008         move.l   a0, d0                              
04f0  4ead0032     jsr      $32(a5)                             ; -> CODE1:020a (jt 2)
04f4  41eeffd2     lea.l    -46(a6), a0                         
04f8  2008         move.l   a0, d0                              
04fa  4ead0032     jsr      $32(a5)                             ; -> CODE1:020a (jt 2)
04fe  41eeffc2     lea.l    -62(a6), a0                         
0502  2008         move.l   a0, d0                              
0504  4ead0032     jsr      $32(a5)                             ; -> CODE1:020a (jt 2)
0508  42a7         clr.l    -(a7)                               
050a  486efff2     pea.l    -14(a6)                             
050e  a991         _ModalDialog                                 ; trap $a991
0510  42a7         clr.l    -(a7)                               
0512  42a7         clr.l    -(a7)                               
0514  42a7         clr.l    -(a7)                               
0516  42a7         clr.l    -(a7)                               
0518  a98b         _ParamText                                   ; trap $a98b
051a  2f2efff4     move.l   -12(a6), -(a7)                      
051e  a983         _DisposDialog                                ; trap $a983
0520  4e5e         unlk     a6                                  
0522  588f         addq.l   #4, a7                              
0524  4e75         rts                                          
0526  53756274656e dc.b "Subtender"                             
0530  44657374726f dc.b "Destroyer"                             
053a  54616e6b6572 dc.b "Tanker"                                
0541  54726f6f7020 dc.b "Troop Carrier"                         
054f  505420426f61 dc.b "PT Boat"                               
0557  467265696768 dc.b "Freighter"                             
