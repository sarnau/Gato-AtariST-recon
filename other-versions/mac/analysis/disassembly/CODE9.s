
; ---- CODE9:0000 ----
0000  42a7         clr.l    -(a7)                               
0002  4e56ffe8     link.w   a6, #65512                          
0006  48ee0003fff4 movem.l  d0-d1, -12(a6)                      
000c  42aeffe8     clr.l    -24(a6)                             
0010  42aefff0     clr.l    -16(a6)                             
0014  0cae00000059 cmpi.l   #89, -16(a6)                        
001c  6c000034     bge.w    $52                                 
0020  4efa0010     jmp      $32(pc)                             ; pc -> 0032
0024  52aefff0     addq.l   #1, -16(a6)                         
0028  202efff0     move.l   -16(a6), d0                         
002c  5380         subq.l   #1, d0                              
002e  4efaffe4     jmp      $14(pc)                             ; pc -> 0014
0032  41edfe4a     lea.l    -$1b6(a5), a0                       
0036  202efff0     move.l   -16(a6), d0                         
003a  e388         lsl.l    #1, d0                              
003c  d1c0         adda.l   d0, a0                              
003e  4a50         tst.w    (a0)                                
0040  6f00000c     ble.w    $4e                                 
0044  52aeffe8     addq.l   #1, -24(a6)                         
0048  202effe8     move.l   -24(a6), d0                         
004c  5380         subq.l   #1, d0                              
004e  4efaffd4     jmp      $24(pc)                             ; pc -> 0024
0052  0cae0000004f cmpi.l   #79, -24(a6)                        
005a  6f000010     ble.w    $6c                                 
005e  41fa1a45     lea.l    $1aa5(pc), a0                       ; pc -> 1aa5 "You sunk so many ships, there are not enough to start a new mission. Congratulations ... try a new game at a higher level"
0062  2008         move.l   a0, d0                              
0064  4ead017a     jsr      $17a(a5)                            ; -> CODE1:5d58 (jt 43)
0068  4efa0132     jmp      $19c(pc)                            ; pc -> 019c
006c  4eba0fd0     jsr      $103e(pc)                           ; pc -> 103e
0070  206efff4     movea.l  -12(a6), a0                         
0074  d1fc000006ba adda.l   #1722, a0                           
007a  226efff4     movea.l  -12(a6), a1                         
007e  d3fc000004bc adda.l   #1212, a1                           
0084  2009         move.l   a1, d0                              
0086  2208         move.l   a0, d1                              
0088  242efff8     move.l   -8(a6), d2                          
008c  4eba0d3a     jsr      $dc8(pc)                            ; pc -> 0dc8
0090  2d7c00000001 move.l   #1, -16(a6)                         
0098  206efff4     movea.l  -12(a6), a0                         
009c  102805c2     move.b   1474(a0), d0                        
00a0  4880         ext.w    d0                                  
00a2  48c0         ext.l    d0                                  
00a4  b0aefff0     cmp.l    -16(a6), d0                         
00a8  6d000058     blt.w    $102                                
00ac  4efa0010     jmp      $be(pc)                             ; pc -> 00be
00b0  52aefff0     addq.l   #1, -16(a6)                         
00b4  202efff0     move.l   -16(a6), d0                         
00b8  5380         subq.l   #1, d0                              
00ba  4efaffdc     jmp      $98(pc)                             ; pc -> 0098
00be  206efff4     movea.l  -12(a6), a0                         
00c2  202efff0     move.l   -16(a6), d0                         
00c6  223c000000f2 move.l   #242, d1                            
00cc  4ead00e2     jsr      $e2(a5)                             ; -> CODE1:0138 (jt 24)
00d0  d1c1         adda.l   d1, a0                              
00d2  d1fc000005c8 adda.l   #1480, a0                           
00d8  2008         move.l   a0, d0                              
00da  4eba0e8e     jsr      $f6a(pc)                            ; pc -> 0f6a
00de  206efff4     movea.l  -12(a6), a0                         
00e2  202efff0     move.l   -16(a6), d0                         
00e6  223c000000f2 move.l   #242, d1                            
00ec  4ead00e2     jsr      $e2(a5)                             ; -> CODE1:0138 (jt 24)
00f0  d1c1         adda.l   d1, a0                              
00f2  d1fc000005c8 adda.l   #1480, a0                           
00f8  2008         move.l   a0, d0                              
00fa  4ead01ca     jsr      $1ca(a5)                            ; -> CODE1:36d0 (jt 53)
00fe  4efaffb0     jmp      $b0(pc)                             ; pc -> 00b0
0102  0c2d0008ebdc cmpi.b   #8, -$1424(a5)                      
0108  5dc1         slt.b    d1                                  
010a  4881         ext.w    d1                                  
010c  48c1         ext.l    d1                                  
010e  206efff4     movea.l  -12(a6), a0                         
0112  d1fc000004bc adda.l   #1212, a0                           
0118  2008         move.l   a0, d0                              
011a  243c000000ff move.l   #255, d2                            
0120  4eba0124     jsr      $246(pc)                            ; pc -> 0246
0124  42adebee     clr.l    -$1412(a5)                          
0128  42adebfe     clr.l    -$1402(a5)                          
012c  422dec06     clr.b    -$13fa(a5)                          
0130  206efff4     movea.l  -12(a6), a0                         
0134  0c28000305be cmpi.b   #3, 1470(a0)                        
013a  66000030     bne.w    $16c                                
013e  202efff4     move.l   -12(a6), d0                         
0142  4ead0412     jsr      $412(a5)                            ; -> CODE12:0236 (jt 126)
0146  486d0412     pea.l    $412(a5)                            
014a  a9f1         _UnloadSeg                                   ; trap $a9f1
014c  206efff4     movea.l  -12(a6), a0                         
0150  d1fc000001d0 adda.l   #464, a0                            
0156  2008         move.l   a0, d0                              
0158  4ead0042     jsr      $42(a5)                             ; -> CODE1:1c68 (jt 4)
015c  206efff4     movea.l  -12(a6), a0                         
0160  d1fc000000f2 adda.l   #242, a0                            
0166  2008         move.l   a0, d0                              
0168  4ead008a     jsr      $8a(a5)                             ; -> CODE1:354c (jt 13)
016c  206efff4     movea.l  -12(a6), a0                         
0170  0c28000e05c1 cmpi.b   #14, 1473(a0)                       
0176  6f000010     ble.w    $188                                
017a  2f2dea10     move.l   -$15f0(a5), -(a7)                   
017e  3f3c0004     move.w   #4, -(a7)                           
0182  a939         _EnableItem                                  ; trap $a939
0184  4efa000c     jmp      $192(pc)                            ; pc -> 0192
0188  2f2dea10     move.l   -$15f0(a5), -(a7)                   
018c  3f3c0004     move.w   #4, -(a7)                           
0190  a93a         _DisableItem                                 ; trap $a93a
0192  2f2dea18     move.l   -$15e8(a5), -(a7)                   
0196  3f3c0002     move.w   #2, -(a7)                           
019a  a939         _EnableItem                                  ; trap $a939
019c  4e5e         unlk     a6                                  
019e  588f         addq.l   #4, a7                              
01a0  4e75         rts                                          

; ---- CODE9:01a2 ----
01a2  42a7         clr.l    -(a7)                               
01a4  4e56ffe8     link.w   a6, #65512                          
01a8  48ee0007fff0 movem.l  d0-d2, -16(a6)                      
01ae  206efff0     movea.l  -16(a6), a0                         
01b2  4a10         tst.b    (a0)                                
01b4  67000088     beq.w    $23e                                
01b8  4227         clr.b    -(a7)                               
01ba  a974         _Button                                      ; trap $a974
01bc  101f         move.b   (a7)+, d0                           
01be  4a00         tst.b    d0                                  
01c0  67000014     beq.w    $1d6                                
01c4  203c0000ffff move.l   #65535, d0                          
01ca  a032         _FlushEvents                                 ; trap $a032
01cc  103c00ff     move.b   #255, d0                            
01d0  4e5e         unlk     a6                                  
01d2  588f         addq.l   #4, a7                              
01d4  4e75         rts                                          
01d6  486effe8     pea.l    -24(a6)                             
01da  a89a         _GetPen                                      ; trap $a89a
01dc  0c6e0186ffea cmpi.w   #390, -22(a6)                       
01e2  6f0c         ble.b    $1f0                                
01e4  4a2efff7     tst.b    -9(a6)                              
01e8  6706         beq.b    $1f0                                
01ea  103c0001     move.b   #1, d0                              
01ee  6002         bra.b    $1f2                                
01f0  4200         clr.b    d0                                  
01f2  4a00         tst.b    d0                                  
01f4  67000012     beq.w    $208                                
01f8  3f3c0003     move.w   #3, -(a7)                           
01fc  302effe8     move.w   -24(a6), d0                         
0200  0640000e     addi.w   #14, d0                             
0204  3f00         move.w   d0, -(a7)                           
0206  a893         _MoveTo                                      ; trap $a893
0208  4a2efff7     tst.b    -9(a6)                              
020c  6700000e     beq.w    $21c                                
0210  206efff0     movea.l  -16(a6), a0                         
0214  1010         move.b   (a0), d0                            
0216  4880         ext.w    d0                                  
0218  3f00         move.w   d0, -(a7)                           
021a  a883         _DrawChar                                    ; trap $a883
021c  4a2efffb     tst.b    -5(a6)                              
0220  67000010     beq.w    $232                                
0224  206efff0     movea.l  -16(a6), a0                         
0228  1010         move.b   (a0), d0                            
022a  4880         ext.w    d0                                  
022c  48c0         ext.l    d0                                  
022e  4eba025e     jsr      $48e(pc)                            ; pc -> 048e
0232  52aefff0     addq.l   #1, -16(a6)                         
0236  206efff0     movea.l  -16(a6), a0                         
023a  4efaff72     jmp      $1ae(pc)                            ; pc -> 01ae
023e  4200         clr.b    d0                                  
0240  4e5e         unlk     a6                                  
0242  588f         addq.l   #4, a7                              
0244  4e75         rts                                          

; ---- CODE9:0246 ----
0246  42a7         clr.l    -(a7)                               
0248  4e56ffe4     link.w   a6, #65508                          
024c  48ee0007fff0 movem.l  d0-d2, -16(a6)                      
0252  486effe8     pea.l    -24(a6)                             
0256  3f3c0032     move.w   #50, -(a7)                          
025a  3f3c003c     move.w   #60, -(a7)                          
025e  3f3c01c2     move.w   #450, -(a7)                         
0262  3f3c00d2     move.w   #210, -(a7)                         
0266  a8a7         _SetRect                                     ; trap $a8a7
0268  41eeffe8     lea.l    -24(a6), a0                         
026c  2008         move.l   a0, d0                              
026e  223c0000000c move.l   #12, d1                             
0274  243c00000001 move.l   #1, d2                              
027a  4ead00f2     jsr      $f2(a5)                             ; -> CODE1:1a84 (jt 26)
027e  2d48ffe4     move.l   a0, -28(a6)                         
0282  2f2effe4     move.l   -28(a6), -(a7)                      
0286  a873         _SetPort                                     ; trap $a873
0288  3f3c0003     move.w   #3, -(a7)                           
028c  3f3c0014     move.w   #20, -(a7)                          
0290  a893         _MoveTo                                      ; trap $a893
0292  3f3c0004     move.w   #4, -(a7)                           
0296  a887         _TextFont                                    ; trap $a887
0298  3f3c000c     move.w   #12, -(a7)                          
029c  a88a         _TextSize                                    ; trap $a88a
029e  4a2debd7     tst.b    -$1429(a5)                          
02a2  6704         beq.b    $2a8                                
02a4  4a2efffb     tst.b    -5(a6)                              
02a8  56c2         sne.b    d2                                  
02aa  4882         ext.w    d2                                  
02ac  48c2         ext.l    d2                                  
02ae  122efff7     move.b   -9(a6), d1                          
02b2  4881         ext.w    d1                                  
02b4  48c1         ext.l    d1                                  
02b6  41fa17df     lea.l    $1a97(pc), a0                       ; pc -> 1a97 "  TO: GROWLER"
02ba  2008         move.l   a0, d0                              
02bc  4ebafee4     jsr      $1a2(pc)                            ; pc -> 01a2
02c0  4a00         tst.b    d0                                  
02c2  6600005e     bne.w    $322                                
02c6  3f3c0003     move.w   #3, -(a7)                           
02ca  3f3c0022     move.w   #34, -(a7)                          
02ce  a893         _MoveTo                                      ; trap $a893
02d0  4a2debd7     tst.b    -$1429(a5)                          
02d4  6704         beq.b    $2da                                
02d6  4a2efffb     tst.b    -5(a6)                              
02da  56c2         sne.b    d2                                  
02dc  4882         ext.w    d2                                  
02de  48c2         ext.l    d2                                  
02e0  122efff7     move.b   -9(a6), d1                          
02e4  4881         ext.w    d1                                  
02e6  48c1         ext.l    d1                                  
02e8  41fa1835     lea.l    $1b1f(pc), a0                       ; pc -> 1b1f "FROM: COMSUBPAC"
02ec  2008         move.l   a0, d0                              
02ee  4ebafeb2     jsr      $1a2(pc)                            ; pc -> 01a2
02f2  4a00         tst.b    d0                                  
02f4  6600002c     bne.w    $322                                
02f8  3f3c0003     move.w   #3, -(a7)                           
02fc  3f3c003e     move.w   #62, -(a7)                          
0300  a893         _MoveTo                                      ; trap $a893
0302  4a2debd7     tst.b    -$1429(a5)                          
0306  6704         beq.b    $30c                                
0308  4a2efffb     tst.b    -5(a6)                              
030c  56c2         sne.b    d2                                  
030e  4882         ext.w    d2                                  
0310  48c2         ext.l    d2                                  
0312  122efff7     move.b   -9(a6), d1                          
0316  4881         ext.w    d1                                  
0318  48c1         ext.l    d1                                  
031a  202efff0     move.l   -16(a6), d0                         
031e  4ebafe82     jsr      $1a2(pc)                            ; pc -> 01a2
0322  4227         clr.b    -(a7)                               
0324  a974         _Button                                      ; trap $a974
0326  101f         move.b   (a7)+, d0                           
0328  4a00         tst.b    d0                                  
032a  66000006     bne.w    $332                                
032e  4efafff2     jmp      $322(pc)                            ; pc -> 0322
0332  203c0000ffff move.l   #65535, d0                          
0338  a032         _FlushEvents                                 ; trap $a032
033a  2f2effe4     move.l   -28(a6), -(a7)                      
033e  a914         _DisposWindow                                ; trap $a914
0340  4e5e         unlk     a6                                  
0342  588f         addq.l   #4, a7                              
0344  4e75         rts                                          

; ---- CODE9:0346 ----
0346  42a7         clr.l    -(a7)                               
0348  4e56ffe8     link.w   a6, #65512                          
034c  48ee0003fff4 movem.l  d0-d1, -12(a6)                      
0352  486effec     pea.l    -20(a6)                             
0356  3f3c0032     move.w   #50, -(a7)                          
035a  3f3c003c     move.w   #60, -(a7)                          
035e  3f3c01c2     move.w   #450, -(a7)                         
0362  3f3c0064     move.w   #100, -(a7)                         
0366  a8a7         _SetRect                                     ; trap $a8a7
0368  41eeffec     lea.l    -20(a6), a0                         
036c  2008         move.l   a0, d0                              
036e  223c0000000c move.l   #12, d1                             
0374  243c00000001 move.l   #1, d2                              
037a  4ead00f2     jsr      $f2(a5)                             ; -> CODE1:1a84 (jt 26)
037e  2d48ffe8     move.l   a0, -24(a6)                         
0382  2f2effe8     move.l   -24(a6), -(a7)                      
0386  a873         _SetPort                                     ; trap $a873
0388  3f3c0003     move.w   #3, -(a7)                           
038c  3f3c0014     move.w   #20, -(a7)                          
0390  a893         _MoveTo                                      ; trap $a893
0392  3f3c0004     move.w   #4, -(a7)                           
0396  a887         _TextFont                                    ; trap $a887
0398  3f3c000c     move.w   #12, -(a7)                          
039c  a88a         _TextSize                                    ; trap $a88a
039e  3f3c0003     move.w   #3, -(a7)                           
03a2  3f3c0014     move.w   #20, -(a7)                          
03a6  a893         _MoveTo                                      ; trap $a893
03a8  4a2debd7     tst.b    -$1429(a5)                          
03ac  6704         beq.b    $3b2                                
03ae  4a2efffb     tst.b    -5(a6)                              
03b2  56c2         sne.b    d2                                  
03b4  4882         ext.w    d2                                  
03b6  48c2         ext.l    d2                                  
03b8  0c2d0008ebdc cmpi.b   #8, -$1424(a5)                      
03be  5dc1         slt.b    d1                                  
03c0  4881         ext.w    d1                                  
03c2  48c1         ext.l    d1                                  
03c4  202efff4     move.l   -12(a6), d0                         
03c8  4ebafdd8     jsr      $1a2(pc)                            ; pc -> 01a2
03cc  4227         clr.b    -(a7)                               
03ce  a974         _Button                                      ; trap $a974
03d0  101f         move.b   (a7)+, d0                           
03d2  4a00         tst.b    d0                                  
03d4  66000006     bne.w    $3dc                                
03d8  4efafff2     jmp      $3cc(pc)                            ; pc -> 03cc
03dc  203c0000ffff move.l   #65535, d0                          
03e2  a032         _FlushEvents                                 ; trap $a032
03e4  2f2effe8     move.l   -24(a6), -(a7)                      
03e8  a914         _DisposWindow                                ; trap $a914
03ea  4e5e         unlk     a6                                  
03ec  588f         addq.l   #4, a7                              
03ee  4e75         rts                                          

; ---- CODE9:03f0 ----
03f0  42a7         clr.l    -(a7)                               
03f2  4e56fee8     link.w   a6, #65256                          
03f6  42a7         clr.l    -(a7)                               
03f8  3f3c08fc     move.w   #2300, -(a7)                        
03fc  42a7         clr.l    -(a7)                               
03fe  2f3cffffffff move.l   #4294967295, -(a7)                  
0404  a97c         _GetNewDialog                                ; trap $a97c
0406  205f         movea.l  (a7)+, a0                           
0408  2d48fff8     move.l   a0, -8(a6)                          
040c  2f2efff8     move.l   -8(a6), -(a7)                       
0410  3f3c0003     move.w   #3, -(a7)                           
0414  486effe8     pea.l    -24(a6)                             
0418  486effea     pea.l    -22(a6)                             
041c  486effee     pea.l    -18(a6)                             
0420  a98d         _GetDItem                                    ; trap $a98d
0422  42a7         clr.l    -(a7)                               
0424  486efff6     pea.l    -10(a6)                             
0428  a991         _ModalDialog                                 ; trap $a991
042a  302efff6     move.w   -10(a6), d0                         
042e  4efa0042     jmp      $472(pc)                            ; pc -> 0472
0432  2f2effea     move.l   -22(a6), -(a7)                      
0436  486efee8     pea.l    -280(a6)                            
043a  a990         _GetIText                                    ; trap $a990
043c  41eefee8     lea.l    -280(a6), a0                        
0440  2008         move.l   a0, d0                              
0442  4ead0032     jsr      $32(a5)                             ; -> CODE1:020a (jt 2)
0446  4281         clr.l    d1                                  
0448  243c000000ff move.l   #255, d2                            
044e  4ebafd52     jsr      $1a2(pc)                            ; pc -> 01a2
0452  41eefee8     lea.l    -280(a6), a0                        
0456  2008         move.l   a0, d0                              
0458  4ead00a2     jsr      $a2(a5)                             ; -> CODE1:01ee (jt 16)
045c  4efa0026     jmp      $484(pc)                            ; pc -> 0484
0460  2f2efff8     move.l   -8(a6), -(a7)                       
0464  a983         _DisposDialog                                ; trap $a983
0466  4200         clr.b    d0                                  
0468  4e5e         unlk     a6                                  
046a  588f         addq.l   #4, a7                              
046c  4e75         rts                                          
046e  4efa0014     jmp      $484(pc)                            ; pc -> 0484
0472  0c400003     cmpi.w   #3, d0                              
0476  67ba         beq.b    $432                                
0478  0c400001     cmpi.w   #1, d0                              
047c  67b4         beq.b    $432                                
047e  0c400002     cmpi.w   #2, d0                              
0482  67dc         beq.b    $460                                
0484  4efaff9c     jmp      $422(pc)                            ; pc -> 0422
0488  4e5e         unlk     a6                                  
048a  588f         addq.l   #4, a7                              
048c  4e75         rts                                          

; ---- CODE9:048e ----
048e  42a7         clr.l    -(a7)                               
0490  4e56ffec     link.w   a6, #65516                          
0494  2d40fff8     move.l   d0, -8(a6)                          
0498  41fa1540     lea.l    $19da(pc), a0                       ; pc -> 19da
049c  2d48ffec     move.l   a0, -20(a6)                         
04a0  102efffb     move.b   -5(a6), d0                          
04a4  4880         ext.w    d0                                  
04a6  48c0         ext.l    d0                                  
04a8  4eba09fe     jsr      $ea8(pc)                            ; pc -> 0ea8
04ac  1d40fffb     move.b   d0, -5(a6)                          
04b0  102efffb     move.b   -5(a6), d0                          
04b4  4880         ext.w    d0                                  
04b6  48c0         ext.l    d0                                  
04b8  4eba0a28     jsr      $ee2(pc)                            ; pc -> 0ee2
04bc  4a00         tst.b    d0                                  
04be  670000e0     beq.w    $5a0                                
04c2  102efffb     move.b   -5(a6), d0                          
04c6  04000030     subi.b   #48, d0                             
04ca  1d40fff2     move.b   d0, -14(a6)                         
04ce  102efff2     move.b   -14(a6), d0                         
04d2  024000ff     andi.w   #255, d0                            
04d6  206effec     movea.l  -20(a6), a0                         
04da  02800000ffff andi.l   #65535, d0                          
04e0  d1c0         adda.l   d0, a0                              
04e2  1010         move.b   (a0), d0                            
04e4  4880         ext.w    d0                                  
04e6  48c0         ext.l    d0                                  
04e8  223c00000007 move.l   #7, d1                              
04ee  243c00000003 move.l   #3, d2                              
04f4  4eba00b0     jsr      $5a6(pc)                            ; pc -> 05a6
04f8  2d40fff4     move.l   d0, -12(a6)                         
04fc  422efff0     clr.b    -16(a6)                             
0500  102efff0     move.b   -16(a6), d0                         
0504  4880         ext.w    d0                                  
0506  48c0         ext.l    d0                                  
0508  b0aefff4     cmp.l    -12(a6), d0                         
050c  6c000074     bge.w    $582                                
0510  4efa0010     jmp      $522(pc)                            ; pc -> 0522
0514  522efff0     addq.b   #1, -16(a6)                         
0518  102efff0     move.b   -16(a6), d0                         
051c  5300         subq.b   #1, d0                              
051e  4efaffe0     jmp      $500(pc)                            ; pc -> 0500
0522  123c0004     move.b   #4, d1                              
0526  922efff0     sub.b    -16(a6), d1                         
052a  4881         ext.w    d1                                  
052c  48c1         ext.l    d1                                  
052e  102efff2     move.b   -14(a6), d0                         
0532  024000ff     andi.w   #255, d0                            
0536  206effec     movea.l  -20(a6), a0                         
053a  02800000ffff andi.l   #65535, d0                          
0540  d1c0         adda.l   d0, a0                              
0542  1010         move.b   (a0), d0                            
0544  4880         ext.w    d0                                  
0546  48c0         ext.l    d0                                  
0548  243c00000001 move.l   #1, d2                              
054e  4eba0056     jsr      $5a6(pc)                            ; pc -> 05a6
0552  4a80         tst.l    d0                                  
0554  67000012     beq.w    $568                                
0558  41fa09ec     lea.l    $f46(pc), a0                        ; pc -> 0f46
055c  2008         move.l   a0, d0                              
055e  4281         clr.l    d1                                  
0560  4ead00ca     jsr      $ca(a5)                             ; -> CODE1:026a (jt 21)
0564  4efa000e     jmp      $574(pc)                            ; pc -> 0574 " <"
0568  41fa09ee     lea.l    $f58(pc), a0                        ; pc -> 0f58
056c  2008         move.l   a0, d0                              
056e  4281         clr.l    d1                                  
0570  4ead00ca     jsr      $ca(a5)                             ; -> CODE1:026a (jt 21)
0574  203c00000032 move.l   #50, d0                             
057a  4ead01da     jsr      $1da(a5)                            ; -> CODE1:5164 (jt 55)
057e  4efaff94     jmp      $514(pc)                            ; pc -> 0514
0582  203c0000005a move.l   #90, d0                             
0588  4ead01da     jsr      $1da(a5)                            ; -> CODE1:5164 (jt 55)
058c  0c2d0007ebdc cmpi.b   #7, -$1424(a5)                      
0592  6f00000c     ble.w    $5a0                                
0596  203c00000046 move.l   #70, d0                             
059c  4ead01da     jsr      $1da(a5)                            ; -> CODE1:5164 (jt 55)
05a0  4e5e         unlk     a6                                  
05a2  588f         addq.l   #4, a7                              
05a4  4e75         rts                                          

; ---- CODE9:05a6 ----
05a6  42a7         clr.l    -(a7)                               
05a8  4e56fff0     link.w   a6, #65520                          
05ac  48ee0007fff0 movem.l  d0-d2, -16(a6)                      
05b2  202efff4     move.l   -12(a6), d0                         
05b6  5280         addq.l   #1, d0                              
05b8  90aefff8     sub.l    -8(a6), d0                          
05bc  122efff3     move.b   -13(a6), d1                         
05c0  4881         ext.w    d1                                  
05c2  48c1         ext.l    d1                                  
05c4  e0a9         lsr.l    d0, d1                              
05c6  202efff8     move.l   -8(a6), d0                          
05ca  243cffffffff move.l   #4294967295, d2                     
05d0  e1aa         lsl.l    d0, d2                              
05d2  4682         not.l    d2                                  
05d4  c282         and.l    d2, d1                              
05d6  2001         move.l   d1, d0                              
05d8  4e5e         unlk     a6                                  
05da  588f         addq.l   #4, a7                              
05dc  4e75         rts                                          

; ---- CODE9:05de ----
05de  42a7         clr.l    -(a7)                               
05e0  4e56fee6     link.w   a6, #65254                          
05e4  48ee0003fff4 movem.l  d0-d1, -12(a6)                      
05ea  41eefee6     lea.l    -282(a6), a0                        
05ee  2008         move.l   a0, d0                              
05f0  222efff8     move.l   -8(a6), d1                          
05f4  4eba06f2     jsr      $ce8(pc)                            ; pc -> 0ce8
05f8  42a7         clr.l    -(a7)                               
05fa  3f3c1392     move.w   #5010, -(a7)                        
05fe  42a7         clr.l    -(a7)                               
0600  2f3cffffffff move.l   #4294967295, -(a7)                  
0606  a97c         _GetNewDialog                                ; trap $a97c
0608  205f         movea.l  (a7)+, a0                           
060a  2d48fff0     move.l   a0, -16(a6)                         
060e  2f2efff0     move.l   -16(a6), -(a7)                      
0612  a873         _SetPort                                     ; trap $a873
0614  486deb28     pea.l    -$14d8(a5)                          
0618  a89d         _PenPat                                      ; trap $a89d
061a  3f3c0128     move.w   #296, -(a7)                         
061e  3f3c0023     move.w   #35, -(a7)                          
0622  a893         _MoveTo                                      ; trap $a893
0624  3f3c0128     move.w   #296, -(a7)                         
0628  3f3c00f7     move.w   #247, -(a7)                         
062c  a891         _LineTo                                      ; trap $a891
062e  486deb20     pea.l    -$14e0(a5)                          
0632  a89d         _PenPat                                      ; trap $a89d
0634  41eefee6     lea.l    -282(a6), a0                        
0638  2008         move.l   a0, d0                              
063a  222efff0     move.l   -16(a6), d1                         
063e  4eba0242     jsr      $882(pc)                            ; pc -> 0882
0642  202efff0     move.l   -16(a6), d0                         
0646  223c00000004 move.l   #4, d1                              
064c  41eefee6     lea.l    -282(a6), a0                        
0650  2408         move.l   a0, d2                              
0652  4eba05ce     jsr      $c22(pc)                            ; pc -> 0c22
0656  42a7         clr.l    -(a7)                               
0658  486effee     pea.l    -18(a6)                             
065c  a991         _ModalDialog                                 ; trap $a991
065e  0c6e0004ffee cmpi.w   #4, -18(a6)                         
0664  6f0e         ble.b    $674                                
0666  0c6e0008ffee cmpi.w   #8, -18(a6)                         
066c  6c06         bge.b    $674                                
066e  103c0001     move.b   #1, d0                              
0672  6002         bra.b    $676                                
0674  4200         clr.b    d0                                  
0676  4a00         tst.b    d0                                  
0678  6700001a     beq.w    $694                                
067c  302effee     move.w   -18(a6), d0                         
0680  5940         subq.w   #4, d0                              
0682  1d40ffe8     move.b   d0, -24(a6)                         
0686  41eefee6     lea.l    -282(a6), a0                        
068a  2008         move.l   a0, d0                              
068c  222efff0     move.l   -16(a6), d1                         
0690  4eba01f0     jsr      $882(pc)                            ; pc -> 0882
0694  0c6e0007ffee cmpi.w   #7, -18(a6)                         
069a  6f0e         ble.b    $6aa                                
069c  0c6e001cffee cmpi.w   #28, -18(a6)                        
06a2  6c06         bge.b    $6aa                                
06a4  103c0001     move.b   #1, d0                              
06a8  6002         bra.b    $6ac                                
06aa  4200         clr.b    d0                                  
06ac  4a00         tst.b    d0                                  
06ae  67000034     beq.w    $6e4                                
06b2  122effea     move.b   -22(a6), d1                         
06b6  5e01         addq.b   #7, d1                              
06b8  4881         ext.w    d1                                  
06ba  48c1         ext.l    d1                                  
06bc  202efff0     move.l   -16(a6), d0                         
06c0  4282         clr.l    d2                                  
06c2  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
06c6  322effee     move.w   -18(a6), d1                         
06ca  48c1         ext.l    d1                                  
06cc  202efff0     move.l   -16(a6), d0                         
06d0  243c000000ff move.l   #255, d2                            
06d6  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
06da  302effee     move.w   -18(a6), d0                         
06de  5f40         subq.w   #7, d0                              
06e0  1d40ffea     move.b   d0, -22(a6)                         
06e4  0c6e001bffee cmpi.w   #27, -18(a6)                        
06ea  6f0e         ble.b    $6fa                                
06ec  0c6e0024ffee cmpi.w   #36, -18(a6)                        
06f2  6c06         bge.b    $6fa                                
06f4  103c0001     move.b   #1, d0                              
06f8  6002         bra.b    $6fc                                
06fa  4200         clr.b    d0                                  
06fc  4a00         tst.b    d0                                  
06fe  67000038     beq.w    $738                                
0702  122effec     move.b   -20(a6), d1                         
0706  0601001b     addi.b   #27, d1                             
070a  4881         ext.w    d1                                  
070c  48c1         ext.l    d1                                  
070e  202efff0     move.l   -16(a6), d0                         
0712  4282         clr.l    d2                                  
0714  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
0718  322effee     move.w   -18(a6), d1                         
071c  48c1         ext.l    d1                                  
071e  202efff0     move.l   -16(a6), d0                         
0722  243c000000ff move.l   #255, d2                            
0728  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
072c  302effee     move.w   -18(a6), d0                         
0730  0440001b     subi.w   #27, d0                             
0734  1d40ffec     move.b   d0, -20(a6)                         
0738  0c6e0023ffee cmpi.w   #35, -18(a6)                        
073e  6f0e         ble.b    $74e                                
0740  0c6e002cffee cmpi.w   #44, -18(a6)                        
0746  6c06         bge.b    $74e                                
0748  103c0001     move.b   #1, d0                              
074c  6002         bra.b    $750                                
074e  4200         clr.b    d0                                  
0750  4a00         tst.b    d0                                  
0752  67000038     beq.w    $78c                                
0756  122effe6     move.b   -26(a6), d1                         
075a  06010023     addi.b   #35, d1                             
075e  4881         ext.w    d1                                  
0760  48c1         ext.l    d1                                  
0762  202efff0     move.l   -16(a6), d0                         
0766  4282         clr.l    d2                                  
0768  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
076c  322effee     move.w   -18(a6), d1                         
0770  48c1         ext.l    d1                                  
0772  202efff0     move.l   -16(a6), d0                         
0776  243c000000ff move.l   #255, d2                            
077c  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
0780  302effee     move.w   -18(a6), d0                         
0784  04400023     subi.w   #35, d0                             
0788  1d40ffe6     move.b   d0, -26(a6)                         
078c  0c6e002bffee cmpi.w   #43, -18(a6)                        
0792  6f0e         ble.b    $7a2                                
0794  0c6e0032ffee cmpi.w   #50, -18(a6)                        
079a  6c06         bge.b    $7a2                                
079c  103c0001     move.b   #1, d0                              
07a0  6002         bra.b    $7a4                                
07a2  4200         clr.b    d0                                  
07a4  4a00         tst.b    d0                                  
07a6  67000042     beq.w    $7ea                                
07aa  122effeb     move.b   -21(a6), d1                         
07ae  4881         ext.w    d1                                  
07b0  48c1         ext.l    d1                                  
07b2  83fc000f     divs.w   #15, d1                             
07b6  0641002c     addi.w   #44, d1                             
07ba  48c1         ext.l    d1                                  
07bc  202efff0     move.l   -16(a6), d0                         
07c0  4282         clr.l    d2                                  
07c2  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
07c6  322effee     move.w   -18(a6), d1                         
07ca  48c1         ext.l    d1                                  
07cc  202efff0     move.l   -16(a6), d0                         
07d0  243c000000ff move.l   #255, d2                            
07d6  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
07da  302effee     move.w   -18(a6), d0                         
07de  0440002c     subi.w   #44, d0                             
07e2  c1fc000f     muls.w   #15, d0                             
07e6  1d40ffeb     move.b   d0, -21(a6)                         
07ea  0c6e0001ffee cmpi.w   #1, -18(a6)                         
07f0  66000032     bne.w    $824                                
07f4  202efff0     move.l   -16(a6), d0                         
07f8  223c00000004 move.l   #4, d1                              
07fe  41eefee6     lea.l    -282(a6), a0                        
0802  2408         move.l   a0, d2                              
0804  4eba045c     jsr      $c62(pc)                            ; pc -> 0c62
0808  41eefee6     lea.l    -282(a6), a0                        
080c  2008         move.l   a0, d0                              
080e  222efff8     move.l   -8(a6), d1                          
0812  4eba062e     jsr      $e42(pc)                            ; pc -> 0e42
0816  2f2efff0     move.l   -16(a6), -(a7)                      
081a  a983         _DisposDialog                                ; trap $a983
081c  4200         clr.b    d0                                  
081e  4e5e         unlk     a6                                  
0820  588f         addq.l   #4, a7                              
0822  4e75         rts                                          
0824  0c6e0002ffee cmpi.w   #2, -18(a6)                         
082a  66000010     bne.w    $83c                                
082e  2f2efff0     move.l   -16(a6), -(a7)                      
0832  a983         _DisposDialog                                ; trap $a983
0834  4200         clr.b    d0                                  
0836  4e5e         unlk     a6                                  
0838  588f         addq.l   #4, a7                              
083a  4e75         rts                                          
083c  0c6e0003ffee cmpi.w   #3, -18(a6)                         
0842  66000034     bne.w    $878                                
0846  202efff0     move.l   -16(a6), d0                         
084a  223c00000004 move.l   #4, d1                              
0850  41eefee6     lea.l    -282(a6), a0                        
0854  2408         move.l   a0, d2                              
0856  4eba040a     jsr      $c62(pc)                            ; pc -> 0c62
085a  41eefee6     lea.l    -282(a6), a0                        
085e  2008         move.l   a0, d0                              
0860  222efff8     move.l   -8(a6), d1                          
0864  4eba05dc     jsr      $e42(pc)                            ; pc -> 0e42
0868  2f2efff0     move.l   -16(a6), -(a7)                      
086c  a983         _DisposDialog                                ; trap $a983
086e  102effec     move.b   -20(a6), d0                         
0872  4e5e         unlk     a6                                  
0874  588f         addq.l   #4, a7                              
0876  4e75         rts                                          
0878  4efafddc     jmp      $656(pc)                            ; pc -> 0656
087c  4e5e         unlk     a6                                  
087e  588f         addq.l   #4, a7                              
0880  4e75         rts                                          

; ---- CODE9:0882 ----
0882  42a7         clr.l    -(a7)                               
0884  4e56ffec     link.w   a6, #65516                          
0888  48ee0003fff4 movem.l  d0-d1, -12(a6)                      
088e  206efff4     movea.l  -12(a6), a0                         
0892  10280102     move.b   258(a0), d0                         
0896  4efa032a     jmp      $bc2(pc)                            ; pc -> 0bc2
089a  206efff4     movea.l  -12(a6), a0                         
089e  12280104     move.b   260(a0), d1                         
08a2  5e01         addq.b   #7, d1                              
08a4  4881         ext.w    d1                                  
08a6  48c1         ext.l    d1                                  
08a8  202efff8     move.l   -8(a6), d0                          
08ac  4282         clr.l    d2                                  
08ae  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
08b2  202efff8     move.l   -8(a6), d0                          
08b6  223c00000005 move.l   #5, d1                              
08bc  243c000000ff move.l   #255, d2                            
08c2  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
08c6  202efff8     move.l   -8(a6), d0                          
08ca  223c00000006 move.l   #6, d1                              
08d0  4282         clr.l    d2                                  
08d2  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
08d6  202efff8     move.l   -8(a6), d0                          
08da  223c00000007 move.l   #7, d1                              
08e0  4282         clr.l    d2                                  
08e2  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
08e6  2d7c00000024 move.l   #36, -16(a6)                        
08ee  0cae0000002c cmpi.l   #44, -16(a6)                        
08f6  6c000026     bge.w    $91e                                
08fa  4efa0010     jmp      $90c(pc)                            ; pc -> 090c
08fe  52aefff0     addq.l   #1, -16(a6)                         
0902  202efff0     move.l   -16(a6), d0                         
0906  5380         subq.l   #1, d0                              
0908  4efaffe4     jmp      $8ee(pc)                            ; pc -> 08ee
090c  202efff8     move.l   -8(a6), d0                          
0910  222efff0     move.l   -16(a6), d1                         
0914  4282         clr.l    d2                                  
0916  4eba039e     jsr      $cb6(pc)                            ; pc -> 0cb6
091a  4efaffe2     jmp      $8fe(pc)                            ; pc -> 08fe
091e  2d7c00000008 move.l   #8, -16(a6)                         
0926  0cae0000001c cmpi.l   #28, -16(a6)                        
092e  6c00002a     bge.w    $95a                                
0932  4efa0010     jmp      $944(pc)                            ; pc -> 0944
0936  52aefff0     addq.l   #1, -16(a6)                         
093a  202efff0     move.l   -16(a6), d0                         
093e  5380         subq.l   #1, d0                              
0940  4efaffe4     jmp      $926(pc)                            ; pc -> 0926
0944  202efff8     move.l   -8(a6), d0                          
0948  222efff0     move.l   -16(a6), d1                         
094c  243c000000ff move.l   #255, d2                            
0952  4eba0362     jsr      $cb6(pc)                            ; pc -> 0cb6
0956  4efaffde     jmp      $936(pc)                            ; pc -> 0936
095a  206efff4     movea.l  -12(a6), a0                         
095e  12280100     move.b   256(a0), d1                         
0962  06010023     addi.b   #35, d1                             
0966  4881         ext.w    d1                                  
0968  48c1         ext.l    d1                                  
096a  202efff8     move.l   -8(a6), d0                          
096e  243c000000ff move.l   #255, d2                            
0974  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
0978  4efa0260     jmp      $bda(pc)                            ; pc -> 0bda
097c  206efff4     movea.l  -12(a6), a0                         
0980  10280104     move.b   260(a0), d0                         
0984  024000ff     andi.w   #255, d0                            
0988  41edfdc8     lea.l    -$238(a5), a0                       
098c  02800000ffff andi.l   #65535, d0                          
0992  d1c0         adda.l   d0, a0                              
0994  4a10         tst.b    (a0)                                
0996  66000024     bne.w    $9bc                                
099a  206efff4     movea.l  -12(a6), a0                         
099e  12280104     move.b   260(a0), d1                         
09a2  5e01         addq.b   #7, d1                              
09a4  4881         ext.w    d1                                  
09a6  48c1         ext.l    d1                                  
09a8  202efff8     move.l   -8(a6), d0                          
09ac  4282         clr.l    d2                                  
09ae  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
09b2  206efff4     movea.l  -12(a6), a0                         
09b6  117c00130104 move.b   #19, 260(a0)                        
09bc  202efff8     move.l   -8(a6), d0                          
09c0  223c00000006 move.l   #6, d1                              
09c6  243c000000ff move.l   #255, d2                            
09cc  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
09d0  202efff8     move.l   -8(a6), d0                          
09d4  223c00000005 move.l   #5, d1                              
09da  4282         clr.l    d2                                  
09dc  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
09e0  202efff8     move.l   -8(a6), d0                          
09e4  223c00000007 move.l   #7, d1                              
09ea  4282         clr.l    d2                                  
09ec  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
09f0  206efff4     movea.l  -12(a6), a0                         
09f4  12280104     move.b   260(a0), d1                         
09f8  5e01         addq.b   #7, d1                              
09fa  4881         ext.w    d1                                  
09fc  48c1         ext.l    d1                                  
09fe  202efff8     move.l   -8(a6), d0                          
0a02  243c000000ff move.l   #255, d2                            
0a08  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
0a0c  2d7c00000024 move.l   #36, -16(a6)                        
0a14  0cae0000002c cmpi.l   #44, -16(a6)                        
0a1c  6c00002a     bge.w    $a48                                
0a20  4efa0010     jmp      $a32(pc)                            ; pc -> 0a32
0a24  52aefff0     addq.l   #1, -16(a6)                         
0a28  202efff0     move.l   -16(a6), d0                         
0a2c  5380         subq.l   #1, d0                              
0a2e  4efaffe4     jmp      $a14(pc)                            ; pc -> 0a14
0a32  202efff8     move.l   -8(a6), d0                          
0a36  222efff0     move.l   -16(a6), d1                         
0a3a  243c000000ff move.l   #255, d2                            
0a40  4eba0274     jsr      $cb6(pc)                            ; pc -> 0cb6
0a44  4efaffde     jmp      $a24(pc)                            ; pc -> 0a24
0a48  206efff4     movea.l  -12(a6), a0                         
0a4c  12280100     move.b   256(a0), d1                         
0a50  06010023     addi.b   #35, d1                             
0a54  4881         ext.w    d1                                  
0a56  48c1         ext.l    d1                                  
0a58  202efff8     move.l   -8(a6), d0                          
0a5c  4282         clr.l    d2                                  
0a5e  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
0a62  2d7c00000001 move.l   #1, -16(a6)                         
0a6a  0cae00000015 cmpi.l   #21, -16(a6)                        
0a72  6c00004e     bge.w    $ac2                                
0a76  4efa0010     jmp      $a88(pc)                            ; pc -> 0a88
0a7a  52aefff0     addq.l   #1, -16(a6)                         
0a7e  202efff0     move.l   -16(a6), d0                         
0a82  5380         subq.l   #1, d0                              
0a84  4efaffe4     jmp      $a6a(pc)                            ; pc -> 0a6a
0a88  41edfdc8     lea.l    -$238(a5), a0                       
0a8c  d1eefff0     adda.l   -16(a6), a0                         
0a90  4a10         tst.b    (a0)                                
0a92  67000016     beq.w    $aaa                                
0a96  222efff0     move.l   -16(a6), d1                         
0a9a  5e81         addq.l   #7, d1                              
0a9c  202efff8     move.l   -8(a6), d0                          
0aa0  4282         clr.l    d2                                  
0aa2  4eba0212     jsr      $cb6(pc)                            ; pc -> 0cb6
0aa6  4efa0016     jmp      $abe(pc)                            ; pc -> 0abe
0aaa  222efff0     move.l   -16(a6), d1                         
0aae  5e81         addq.l   #7, d1                              
0ab0  202efff8     move.l   -8(a6), d0                          
0ab4  243c000000ff move.l   #255, d2                            
0aba  4eba01fa     jsr      $cb6(pc)                            ; pc -> 0cb6
0abe  4efaffba     jmp      $a7a(pc)                            ; pc -> 0a7a
0ac2  4efa0116     jmp      $bda(pc)                            ; pc -> 0bda
0ac6  206efff4     movea.l  -12(a6), a0                         
0aca  12280100     move.b   256(a0), d1                         
0ace  06010023     addi.b   #35, d1                             
0ad2  4881         ext.w    d1                                  
0ad4  48c1         ext.l    d1                                  
0ad6  202efff8     move.l   -8(a6), d0                          
0ada  4282         clr.l    d2                                  
0adc  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
0ae0  202efff8     move.l   -8(a6), d0                          
0ae4  223c00000007 move.l   #7, d1                              
0aea  243c000000ff move.l   #255, d2                            
0af0  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
0af4  202efff8     move.l   -8(a6), d0                          
0af8  223c00000005 move.l   #5, d1                              
0afe  4282         clr.l    d2                                  
0b00  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
0b04  202efff8     move.l   -8(a6), d0                          
0b08  223c00000006 move.l   #6, d1                              
0b0e  4282         clr.l    d2                                  
0b10  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
0b14  206efff4     movea.l  -12(a6), a0                         
0b18  12280104     move.b   260(a0), d1                         
0b1c  5e01         addq.b   #7, d1                              
0b1e  4881         ext.w    d1                                  
0b20  48c1         ext.l    d1                                  
0b22  202efff8     move.l   -8(a6), d0                          
0b26  243c000000ff move.l   #255, d2                            
0b2c  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
0b30  2d7c00000024 move.l   #36, -16(a6)                        
0b38  0cae0000002c cmpi.l   #44, -16(a6)                        
0b40  6c000026     bge.w    $b68                                
0b44  4efa0010     jmp      $b56(pc)                            ; pc -> 0b56
0b48  52aefff0     addq.l   #1, -16(a6)                         
0b4c  202efff0     move.l   -16(a6), d0                         
0b50  5380         subq.l   #1, d0                              
0b52  4efaffe4     jmp      $b38(pc)                            ; pc -> 0b38
0b56  202efff8     move.l   -8(a6), d0                          
0b5a  222efff0     move.l   -16(a6), d1                         
0b5e  4282         clr.l    d2                                  
0b60  4eba0154     jsr      $cb6(pc)                            ; pc -> 0cb6
0b64  4efaffe2     jmp      $b48(pc)                            ; pc -> 0b48
0b68  2d7c00000008 move.l   #8, -16(a6)                         
0b70  0cae0000001c cmpi.l   #28, -16(a6)                        
0b78  6c000026     bge.w    $ba0                                
0b7c  4efa0010     jmp      $b8e(pc)                            ; pc -> 0b8e
0b80  52aefff0     addq.l   #1, -16(a6)                         
0b84  202efff0     move.l   -16(a6), d0                         
0b88  5380         subq.l   #1, d0                              
0b8a  4efaffe4     jmp      $b70(pc)                            ; pc -> 0b70
0b8e  202efff8     move.l   -8(a6), d0                          
0b92  222efff0     move.l   -16(a6), d1                         
0b96  4282         clr.l    d2                                  
0b98  4eba011c     jsr      $cb6(pc)                            ; pc -> 0cb6
0b9c  4efaffe2     jmp      $b80(pc)                            ; pc -> 0b80
0ba0  206efff4     movea.l  -12(a6), a0                         
0ba4  12280100     move.b   256(a0), d1                         
0ba8  06010023     addi.b   #35, d1                             
0bac  4881         ext.w    d1                                  
0bae  48c1         ext.l    d1                                  
0bb0  202efff8     move.l   -8(a6), d0                          
0bb4  243c000000ff move.l   #255, d2                            
0bba  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
0bbe  4efa001a     jmp      $bda(pc)                            ; pc -> 0bda
0bc2  0c000001     cmpi.b   #1, d0                              
0bc6  6700fcd2     beq.w    $89a                                
0bca  0c000002     cmpi.b   #2, d0                              
0bce  6700fdac     beq.w    $97c                                
0bd2  0c000003     cmpi.b   #3, d0                              
0bd6  6700feee     beq.w    $ac6                                
0bda  206efff4     movea.l  -12(a6), a0                         
0bde  12280106     move.b   262(a0), d1                         
0be2  0601001b     addi.b   #27, d1                             
0be6  4881         ext.w    d1                                  
0be8  48c1         ext.l    d1                                  
0bea  202efff8     move.l   -8(a6), d0                          
0bee  243c000000ff move.l   #255, d2                            
0bf4  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
0bf8  206efff4     movea.l  -12(a6), a0                         
0bfc  12280105     move.b   261(a0), d1                         
0c00  4881         ext.w    d1                                  
0c02  48c1         ext.l    d1                                  
0c04  83fc000f     divs.w   #15, d1                             
0c08  0641002c     addi.w   #44, d1                             
0c0c  48c1         ext.l    d1                                  
0c0e  202efff8     move.l   -8(a6), d0                          
0c12  243c000000ff move.l   #255, d2                            
0c18  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
0c1c  4e5e         unlk     a6                                  
0c1e  588f         addq.l   #4, a7                              
0c20  4e75         rts                                          

; ---- CODE9:0c22 ----
0c22  42a7         clr.l    -(a7)                               
0c24  4e56ffe2     link.w   a6, #65506                          
0c28  48ee0007fff0 movem.l  d0-d2, -16(a6)                      
0c2e  2f2efff0     move.l   -16(a6), -(a7)                      
0c32  3f2efff6     move.w   -10(a6), -(a7)                      
0c36  486effe2     pea.l    -30(a6)                             
0c3a  486effe4     pea.l    -28(a6)                             
0c3e  486effe8     pea.l    -24(a6)                             
0c42  a98d         _GetDItem                                    ; trap $a98d
0c44  2f2effe4     move.l   -28(a6), -(a7)                      
0c48  202efff8     move.l   -8(a6), d0                          
0c4c  4ead00a2     jsr      $a2(a5)                             ; -> CODE1:01ee (jt 16)
0c50  2f08         move.l   a0, -(a7)                           
0c52  a98f         _SetIText                                    ; trap $a98f
0c54  202efff8     move.l   -8(a6), d0                          
0c58  4ead0032     jsr      $32(a5)                             ; -> CODE1:020a (jt 2)
0c5c  4e5e         unlk     a6                                  
0c5e  588f         addq.l   #4, a7                              
0c60  4e75         rts                                          

; ---- CODE9:0c62 ----
0c62  42a7         clr.l    -(a7)                               
0c64  4e56fee2     link.w   a6, #65250                          
0c68  48ee0007fff0 movem.l  d0-d2, -16(a6)                      
0c6e  2f2efff0     move.l   -16(a6), -(a7)                      
0c72  3f2efff6     move.w   -10(a6), -(a7)                      
0c76  486effe2     pea.l    -30(a6)                             
0c7a  486effe4     pea.l    -28(a6)                             
0c7e  486effe8     pea.l    -24(a6)                             
0c82  a98d         _GetDItem                                    ; trap $a98d
0c84  2f2effe4     move.l   -28(a6), -(a7)                      
0c88  486efee2     pea.l    -286(a6)                            
0c8c  a990         _GetIText                                    ; trap $a990
0c8e  41eefee2     lea.l    -286(a6), a0                        
0c92  2008         move.l   a0, d0                              
0c94  4ead0032     jsr      $32(a5)                             ; -> CODE1:020a (jt 2)
0c98  202efff8     move.l   -8(a6), d0                          
0c9c  41eefee2     lea.l    -286(a6), a0                        
0ca0  2208         move.l   a0, d1                              
0ca2  4ead018a     jsr      $18a(a5)                            ; -> CODE1:5dda (jt 45)
0ca6  41eefee2     lea.l    -286(a6), a0                        
0caa  2008         move.l   a0, d0                              
0cac  4ead00a2     jsr      $a2(a5)                             ; -> CODE1:01ee (jt 16)
0cb0  4e5e         unlk     a6                                  
0cb2  588f         addq.l   #4, a7                              
0cb4  4e75         rts                                          

; ---- CODE9:0cb6 ----
0cb6  42a7         clr.l    -(a7)                               
0cb8  4e56ffe2     link.w   a6, #65506                          
0cbc  48ee0007fff0 movem.l  d0-d2, -16(a6)                      
0cc2  2f2efff0     move.l   -16(a6), -(a7)                      
0cc6  3f2efff6     move.w   -10(a6), -(a7)                      
0cca  486effe2     pea.l    -30(a6)                             
0cce  486effe4     pea.l    -28(a6)                             
0cd2  486effe8     pea.l    -24(a6)                             
0cd6  a98d         _GetDItem                                    ; trap $a98d
0cd8  2f2effe4     move.l   -28(a6), -(a7)                      
0cdc  3f2efffa     move.w   -6(a6), -(a7)                       
0ce0  a95d         _HiliteControl                               ; trap $a95d
0ce2  4e5e         unlk     a6                                  
0ce4  588f         addq.l   #4, a7                              
0ce6  4e75         rts                                          

; ---- CODE9:0ce8 ----
0ce8  42a7         clr.l    -(a7)                               
0cea  4e56ffee     link.w   a6, #65518                          
0cee  48ee0003fff4 movem.l  d0-d1, -12(a6)                      
0cf4  41fa0d92     lea.l    $1a88(pc), a0                       ; pc -> 1a88 "Mission File"
0cf8  2008         move.l   a0, d0                              
0cfa  4281         clr.l    d1                                  
0cfc  41eefff2     lea.l    -14(a6), a0                         
0d00  2408         move.l   a0, d2                              
0d02  4ead0192     jsr      $192(a5)                            ; -> CODE1:5e70 (jt 46)
0d06  242efff8     move.l   -8(a6), d2                          
0d0a  5382         subq.l   #1, d2                              
0d0c  203c00000898 move.l   #2200, d0                           
0d12  c541         exg.l    d2, d1                              
0d14  4ead00e2     jsr      $e2(a5)                             ; -> CODE1:0138 (jt 24)
0d18  c541         exg.l    d2, d1                              
0d1a  302efff2     move.w   -14(a6), d0                         
0d1e  48c0         ext.l    d0                                  
0d20  223c00000001 move.l   #1, d1                              
0d26  4ead0182     jsr      $182(a5)                            ; -> CODE1:5f20 (jt 44)
0d2a  302efff2     move.w   -14(a6), d0                         
0d2e  48c0         ext.l    d0                                  
0d30  223c00000108 move.l   #264, d1                            
0d36  242efff4     move.l   -12(a6), d2                         
0d3a  4ead005a     jsr      $5a(a5)                             ; -> CODE1:5eb4 (jt 7)
0d3e  302efff2     move.w   -14(a6), d0                         
0d42  48c0         ext.l    d0                                  
0d44  4ead01ba     jsr      $1ba(a5)                            ; -> CODE1:5f08 (jt 51)
0d48  4e5e         unlk     a6                                  
0d4a  588f         addq.l   #4, a7                              
0d4c  4e75         rts                                          

; ---- CODE9:0d4e ----
0d4e  42a7         clr.l    -(a7)                               
0d50  4e56ffee     link.w   a6, #65518                          
0d54  48ee0007fff0 movem.l  d0-d2, -16(a6)                      
0d5a  41fa0d2c     lea.l    $1a88(pc), a0                       ; pc -> 1a88 "Mission File"
0d5e  2008         move.l   a0, d0                              
0d60  4281         clr.l    d1                                  
0d62  41eeffee     lea.l    -18(a6), a0                         
0d66  2408         move.l   a0, d2                              
0d68  4ead0192     jsr      $192(a5)                            ; -> CODE1:5e70 (jt 46)
0d6c  242efff8     move.l   -8(a6), d2                          
0d70  5382         subq.l   #1, d2                              
0d72  203c00000898 move.l   #2200, d0                           
0d78  c541         exg.l    d2, d1                              
0d7a  4ead00e2     jsr      $e2(a5)                             ; -> CODE1:0138 (jt 24)
0d7e  c541         exg.l    d2, d1                              
0d80  302effee     move.w   -18(a6), d0                         
0d84  48c0         ext.l    d0                                  
0d86  223c00000001 move.l   #1, d1                              
0d8c  4ead0182     jsr      $182(a5)                            ; -> CODE1:5f20 (jt 44)
0d90  302effee     move.w   -18(a6), d0                         
0d94  48c0         ext.l    d0                                  
0d96  223c00000108 move.l   #264, d1                            
0d9c  242efff0     move.l   -16(a6), d2                         
0da0  4ead00aa     jsr      $aa(a5)                             ; -> CODE1:5ee0 (jt 17)
0da4  302effee     move.w   -18(a6), d0                         
0da8  48c0         ext.l    d0                                  
0daa  223c00000790 move.l   #1936, d1                           
0db0  242efff4     move.l   -12(a6), d2                         
0db4  4ead00aa     jsr      $aa(a5)                             ; -> CODE1:5ee0 (jt 17)
0db8  302effee     move.w   -18(a6), d0                         
0dbc  48c0         ext.l    d0                                  
0dbe  4ead01ba     jsr      $1ba(a5)                            ; -> CODE1:5f08 (jt 51)
0dc2  4e5e         unlk     a6                                  
0dc4  588f         addq.l   #4, a7                              
0dc6  4e75         rts                                          

; ---- CODE9:0dc8 ----
0dc8  42a7         clr.l    -(a7)                               
0dca  4e56ffee     link.w   a6, #65518                          
0dce  48ee0007fff0 movem.l  d0-d2, -16(a6)                      
0dd4  41fa0cb2     lea.l    $1a88(pc), a0                       ; pc -> 1a88 "Mission File"
0dd8  2008         move.l   a0, d0                              
0dda  4281         clr.l    d1                                  
0ddc  41eeffee     lea.l    -18(a6), a0                         
0de0  2408         move.l   a0, d2                              
0de2  4ead0192     jsr      $192(a5)                            ; -> CODE1:5e70 (jt 46)
0de6  242efff8     move.l   -8(a6), d2                          
0dea  5382         subq.l   #1, d2                              
0dec  203c00000898 move.l   #2200, d0                           
0df2  c541         exg.l    d2, d1                              
0df4  4ead00e2     jsr      $e2(a5)                             ; -> CODE1:0138 (jt 24)
0df8  c541         exg.l    d2, d1                              
0dfa  302effee     move.w   -18(a6), d0                         
0dfe  48c0         ext.l    d0                                  
0e00  223c00000001 move.l   #1, d1                              
0e06  4ead0182     jsr      $182(a5)                            ; -> CODE1:5f20 (jt 44)
0e0a  302effee     move.w   -18(a6), d0                         
0e0e  48c0         ext.l    d0                                  
0e10  223c00000108 move.l   #264, d1                            
0e16  242efff0     move.l   -16(a6), d2                         
0e1a  4ead005a     jsr      $5a(a5)                             ; -> CODE1:5eb4 (jt 7)
0e1e  302effee     move.w   -18(a6), d0                         
0e22  48c0         ext.l    d0                                  
0e24  223c00000790 move.l   #1936, d1                           
0e2a  242efff4     move.l   -12(a6), d2                         
0e2e  4ead005a     jsr      $5a(a5)                             ; -> CODE1:5eb4 (jt 7)
0e32  302effee     move.w   -18(a6), d0                         
0e36  48c0         ext.l    d0                                  
0e38  4ead01ba     jsr      $1ba(a5)                            ; -> CODE1:5f08 (jt 51)
0e3c  4e5e         unlk     a6                                  
0e3e  588f         addq.l   #4, a7                              
0e40  4e75         rts                                          

; ---- CODE9:0e42 ----
0e42  42a7         clr.l    -(a7)                               
0e44  4e56fff2     link.w   a6, #65522                          
0e48  48ee0003fff4 movem.l  d0-d1, -12(a6)                      
0e4e  41fa0c38     lea.l    $1a88(pc), a0                       ; pc -> 1a88 "Mission File"
0e52  2008         move.l   a0, d0                              
0e54  4281         clr.l    d1                                  
0e56  41eefff2     lea.l    -14(a6), a0                         
0e5a  2408         move.l   a0, d2                              
0e5c  4ead0192     jsr      $192(a5)                            ; -> CODE1:5e70 (jt 46)
0e60  242efff8     move.l   -8(a6), d2                          
0e64  5382         subq.l   #1, d2                              
0e66  203c00000898 move.l   #2200, d0                           
0e6c  c541         exg.l    d2, d1                              
0e6e  4ead00e2     jsr      $e2(a5)                             ; -> CODE1:0138 (jt 24)
0e72  c541         exg.l    d2, d1                              
0e74  302efff2     move.w   -14(a6), d0                         
0e78  48c0         ext.l    d0                                  
0e7a  223c00000001 move.l   #1, d1                              
0e80  4ead0182     jsr      $182(a5)                            ; -> CODE1:5f20 (jt 44)
0e84  302efff2     move.w   -14(a6), d0                         
0e88  48c0         ext.l    d0                                  
0e8a  223c00000108 move.l   #264, d1                            
0e90  242efff4     move.l   -12(a6), d2                         
0e94  4ead00aa     jsr      $aa(a5)                             ; -> CODE1:5ee0 (jt 17)
0e98  302efff2     move.w   -14(a6), d0                         
0e9c  48c0         ext.l    d0                                  
0e9e  4ead01ba     jsr      $1ba(a5)                            ; -> CODE1:5f08 (jt 51)
0ea2  4e5e         unlk     a6                                  
0ea4  588f         addq.l   #4, a7                              
0ea6  4e75         rts                                          

; ---- CODE9:0ea8 ----
0ea8  42a7         clr.l    -(a7)                               
0eaa  4e56fff8     link.w   a6, #65528                          
0eae  2d40fff8     move.l   d0, -8(a6)                          
0eb2  0c2e007afffb cmpi.b   #122, -5(a6)                        
0eb8  6e0e         bgt.b    $ec8                                
0eba  0c2e0061fffb cmpi.b   #97, -5(a6)                         
0ec0  6d06         blt.b    $ec8                                
0ec2  103c0001     move.b   #1, d0                              
0ec6  6002         bra.b    $eca                                
0ec8  4200         clr.b    d0                                  
0eca  4a00         tst.b    d0                                  
0ecc  670a         beq.b    $ed8                                
0ece  102efffb     move.b   -5(a6), d0                          
0ed2  04000020     subi.b   #32, d0                             
0ed6  6004         bra.b    $edc                                
0ed8  102efffb     move.b   -5(a6), d0                          
0edc  4e5e         unlk     a6                                  
0ede  588f         addq.l   #4, a7                              
0ee0  4e75         rts                                          

; ---- CODE9:0ee2 ----
0ee2  42a7         clr.l    -(a7)                               
0ee4  4e56fff8     link.w   a6, #65528                          
0ee8  2d40fff8     move.l   d0, -8(a6)                          
0eec  0c2e0030fffb cmpi.b   #48, -5(a6)                         
0ef2  6d0e         blt.b    $f02                                
0ef4  0c2e0039fffb cmpi.b   #57, -5(a6)                         
0efa  6e06         bgt.b    $f02                                
0efc  103c0001     move.b   #1, d0                              
0f00  6002         bra.b    $f04                                
0f02  4200         clr.b    d0                                  
0f04  4a00         tst.b    d0                                  
0f06  661a         bne.b    $f22                                
0f08  0c2e0061fffb cmpi.b   #97, -5(a6)                         
0f0e  6d0e         blt.b    $f1e                                
0f10  0c2e007afffb cmpi.b   #122, -5(a6)                        
0f16  6e06         bgt.b    $f1e                                
0f18  103c0001     move.b   #1, d0                              
0f1c  6002         bra.b    $f20                                
0f1e  4200         clr.b    d0                                  
0f20  4a00         tst.b    d0                                  
0f22  661a         bne.b    $f3e                                
0f24  0c2e0041fffb cmpi.b   #65, -5(a6)                         
0f2a  6d0e         blt.b    $f3a                                
0f2c  0c2e005afffb cmpi.b   #90, -5(a6)                         
0f32  6e06         bgt.b    $f3a                                
0f34  103c0001     move.b   #1, d0                              
0f38  6002         bra.b    $f3c                                
0f3a  4200         clr.b    d0                                  
0f3c  4a00         tst.b    d0                                  
0f3e  56c0         sne.b    d0                                  
0f40  4e5e         unlk     a6                                  
0f42  588f         addq.l   #4, a7                              
0f44  4e75         rts                                          
0f46  000e         dc.w $000e                                   
0f48  ffff         dc.w     $ffff                               
0f4a  056f0025     bchg.b   d2, 37(a7)                          
0f4e  00070000     ori.b    #0, d7                              
0f52  00000000     ori.b    #0, d0                              
0f56  4e75         rts                                          
0f58  000e         dc.w $000e                                   
0f5a  ffff         dc.w     $ffff                               
0f5c  056f0025     bchg.b   d2, 37(a7)                          
0f60  00040000     ori.b    #0, d4                              
0f64  00000000     ori.b    #0, d0                              
0f68  4e75         rts                                          

; ---- CODE9:0f6a ----
0f6a  42a7         clr.l    -(a7)                               
0f6c  4e56fff4     link.w   a6, #65524                          
0f70  2d40fff8     move.l   d0, -8(a6)                          
0f74  206efff8     movea.l  -8(a6), a0                          
0f78  102800e8     move.b   232(a0), d0                         
0f7c  4efa003e     jmp      $fbc(pc)                            ; pc -> 0fbc
0f80  2d7c0000002d move.l   #45, -12(a6)                        
0f88  4efa0050     jmp      $fda(pc)                            ; pc -> 0fda
0f8c  2d7c00000041 move.l   #65, -12(a6)                        
0f94  4efa0044     jmp      $fda(pc)                            ; pc -> 0fda
0f98  42aefff4     clr.l    -12(a6)                             
0f9c  4efa003c     jmp      $fda(pc)                            ; pc -> 0fda
0fa0  2d7c00000023 move.l   #35, -12(a6)                        
0fa8  4efa0030     jmp      $fda(pc)                            ; pc -> 0fda
0fac  2d7c00000019 move.l   #25, -12(a6)                        
0fb4  4efa0024     jmp      $fda(pc)                            ; pc -> 0fda
0fb8  4efa0020     jmp      $fda(pc)                            ; pc -> 0fda
0fbc  0c000000     cmpi.b   #0, d0                              
0fc0  67be         beq.b    $f80                                
0fc2  0c000001     cmpi.b   #1, d0                              
0fc6  67c4         beq.b    $f8c                                
0fc8  0c000002     cmpi.b   #2, d0                              
0fcc  67ca         beq.b    $f98                                
0fce  0c000003     cmpi.b   #3, d0                              
0fd2  67cc         beq.b    $fa0                                
0fd4  0c000004     cmpi.b   #4, d0                              
0fd8  67d2         beq.b    $fac                                
0fda  41edfe4a     lea.l    -$1b6(a5), a0                       
0fde  202efff4     move.l   -12(a6), d0                         
0fe2  e388         lsl.l    #1, d0                              
0fe4  d1c0         adda.l   d0, a0                              
0fe6  4a50         tst.w    (a0)                                
0fe8  67000020     beq.w    $100a                               
0fec  52aefff4     addq.l   #1, -12(a6)                         
0ff0  202efff4     move.l   -12(a6), d0                         
0ff4  5380         subq.l   #1, d0                              
0ff6  0cae00000059 cmpi.l   #89, -12(a6)                        
0ffe  66000006     bne.w    $1006                               
1002  42aefff4     clr.l    -12(a6)                             
1006  4efaffd2     jmp      $fda(pc)                            ; pc -> 0fda
100a  41edfe4a     lea.l    -$1b6(a5), a0                       
100e  202efff4     move.l   -12(a6), d0                         
1012  e388         lsl.l    #1, d0                              
1014  d1c0         adda.l   d0, a0                              
1016  30bcffff     move.w   #65535, (a0)                        
101a  202efff4     move.l   -12(a6), d0                         
101e  4eba0072     jsr      $1092(pc)                           ; pc -> 1092
1022  206efff8     movea.l  -8(a6), a0                          
1026  114000e8     move.b   d0, 232(a0)                         
102a  206efff8     movea.l  -8(a6), a0                          
102e  216efff400ea move.l   -12(a6), 234(a0)                    
1034  202efff4     move.l   -12(a6), d0                         
1038  4e5e         unlk     a6                                  
103a  588f         addq.l   #4, a7                              
103c  4e75         rts                                          

; ---- CODE9:103e ----
103e  42a7         clr.l    -(a7)                               
1040  4e56fff8     link.w   a6, #65528                          
1044  42aefff8     clr.l    -8(a6)                              
1048  0cae00000059 cmpi.l   #89, -8(a6)                         
1050  6c00003a     bge.w    $108c                               
1054  4efa0010     jmp      $1066(pc)                           ; pc -> 1066
1058  52aefff8     addq.l   #1, -8(a6)                          
105c  202efff8     move.l   -8(a6), d0                          
1060  5380         subq.l   #1, d0                              
1062  4efaffe4     jmp      $1048(pc)                           ; pc -> 1048
1066  41edfe4a     lea.l    -$1b6(a5), a0                       
106a  202efff8     move.l   -8(a6), d0                          
106e  e388         lsl.l    #1, d0                              
1070  d1c0         adda.l   d0, a0                              
1072  0c50ffff     cmpi.w   #65535, (a0)                        
1076  66000010     bne.w    $1088                               
107a  41edfe4a     lea.l    -$1b6(a5), a0                       
107e  202efff8     move.l   -8(a6), d0                          
1082  e388         lsl.l    #1, d0                              
1084  d1c0         adda.l   d0, a0                              
1086  4250         clr.w    (a0)                                
1088  4efaffce     jmp      $1058(pc)                           ; pc -> 1058
108c  4e5e         unlk     a6                                  
108e  588f         addq.l   #4, a7                              
1090  4e75         rts                                          

; ---- CODE9:1092 ----
1092  42a7         clr.l    -(a7)                               
1094  4e56fff8     link.w   a6, #65528                          
1098  2d40fff8     move.l   d0, -8(a6)                          
109c  0cae00000019 cmpi.l   #25, -8(a6)                         
10a4  6c00000c     bge.w    $10b2                               
10a8  103c0002     move.b   #2, d0                              
10ac  4e5e         unlk     a6                                  
10ae  588f         addq.l   #4, a7                              
10b0  4e75         rts                                          
10b2  0cae00000018 cmpi.l   #24, -8(a6)                         
10ba  6f10         ble.b    $10cc                               
10bc  0cae00000023 cmpi.l   #35, -8(a6)                         
10c4  6c06         bge.b    $10cc                               
10c6  103c0001     move.b   #1, d0                              
10ca  6002         bra.b    $10ce                               
10cc  4200         clr.b    d0                                  
10ce  4a00         tst.b    d0                                  
10d0  6700000c     beq.w    $10de                               
10d4  103c0004     move.b   #4, d0                              
10d8  4e5e         unlk     a6                                  
10da  588f         addq.l   #4, a7                              
10dc  4e75         rts                                          
10de  0cae00000022 cmpi.l   #34, -8(a6)                         
10e6  6f10         ble.b    $10f8                               
10e8  0cae0000002d cmpi.l   #45, -8(a6)                         
10f0  6c06         bge.b    $10f8                               
10f2  103c0001     move.b   #1, d0                              
10f6  6002         bra.b    $10fa                               
10f8  4200         clr.b    d0                                  
10fa  4a00         tst.b    d0                                  
10fc  6700000c     beq.w    $110a                               
1100  103c0003     move.b   #3, d0                              
1104  4e5e         unlk     a6                                  
1106  588f         addq.l   #4, a7                              
1108  4e75         rts                                          
110a  0cae0000002c cmpi.l   #44, -8(a6)                         
1112  6f10         ble.b    $1124                               
1114  0cae00000041 cmpi.l   #65, -8(a6)                         
111c  6c06         bge.b    $1124                               
111e  103c0001     move.b   #1, d0                              
1122  6002         bra.b    $1126                               
1124  4200         clr.b    d0                                  
1126  4a00         tst.b    d0                                  
1128  6700000a     beq.w    $1134                               
112c  4200         clr.b    d0                                  
112e  4e5e         unlk     a6                                  
1130  588f         addq.l   #4, a7                              
1132  4e75         rts                                          
1134  0cae00000040 cmpi.l   #64, -8(a6)                         
113c  6f00000c     ble.w    $114a                               
1140  103c0001     move.b   #1, d0                              
1144  4e5e         unlk     a6                                  
1146  588f         addq.l   #4, a7                              
1148  4e75         rts                                          
114a  4e5e         unlk     a6                                  
114c  588f         addq.l   #4, a7                              
114e  4e75         rts                                          

; ---- CODE9:1150 ----
1150  42a7         clr.l    -(a7)                               
1152  4e56ffee     link.w   a6, #65518                          
1156  48ee0007fff0 movem.l  d0-d2, -16(a6)                      
115c  41fa092a     lea.l    $1a88(pc), a0                       ; pc -> 1a88 "Mission File"
1160  2008         move.l   a0, d0                              
1162  4281         clr.l    d1                                  
1164  41eeffee     lea.l    -18(a6), a0                         
1168  2408         move.l   a0, d2                              
116a  4ead0192     jsr      $192(a5)                            ; -> CODE1:5e70 (jt 46)
116e  242efff4     move.l   -12(a6), d2                         
1172  5382         subq.l   #1, d2                              
1174  203c00000898 move.l   #2200, d0                           
117a  c541         exg.l    d2, d1                              
117c  4ead00e2     jsr      $e2(a5)                             ; -> CODE1:0138 (jt 24)
1180  c541         exg.l    d2, d1                              
1182  068200000108 addi.l   #264, d2                            
1188  202efff8     move.l   -8(a6), d0                          
118c  5380         subq.l   #1, d0                              
118e  223c000000f2 move.l   #242, d1                            
1194  4ead00e2     jsr      $e2(a5)                             ; -> CODE1:0138 (jt 24)
1198  2001         move.l   d1, d0                              
119a  d480         add.l    d0, d2                              
119c  302effee     move.w   -18(a6), d0                         
11a0  48c0         ext.l    d0                                  
11a2  223c00000001 move.l   #1, d1                              
11a8  4ead0182     jsr      $182(a5)                            ; -> CODE1:5f20 (jt 44)
11ac  302effee     move.w   -18(a6), d0                         
11b0  48c0         ext.l    d0                                  
11b2  223c000000f2 move.l   #242, d1                            
11b8  242efff0     move.l   -16(a6), d2                         
11bc  4ead005a     jsr      $5a(a5)                             ; -> CODE1:5eb4 (jt 7)
11c0  302effee     move.w   -18(a6), d0                         
11c4  48c0         ext.l    d0                                  
11c6  4ead01ba     jsr      $1ba(a5)                            ; -> CODE1:5f08 (jt 51)
11ca  4e5e         unlk     a6                                  
11cc  588f         addq.l   #4, a7                              
11ce  4e75         rts                                          

; ---- CODE9:11d0 ----
11d0  42a7         clr.l    -(a7)                               
11d2  4e56ffee     link.w   a6, #65518                          
11d6  48ee0007fff0 movem.l  d0-d2, -16(a6)                      
11dc  41fa08aa     lea.l    $1a88(pc), a0                       ; pc -> 1a88 "Mission File"
11e0  2008         move.l   a0, d0                              
11e2  4281         clr.l    d1                                  
11e4  41eeffee     lea.l    -18(a6), a0                         
11e8  2408         move.l   a0, d2                              
11ea  4ead0192     jsr      $192(a5)                            ; -> CODE1:5e70 (jt 46)
11ee  242efff4     move.l   -12(a6), d2                         
11f2  5382         subq.l   #1, d2                              
11f4  203c00000898 move.l   #2200, d0                           
11fa  c541         exg.l    d2, d1                              
11fc  4ead00e2     jsr      $e2(a5)                             ; -> CODE1:0138 (jt 24)
1200  c541         exg.l    d2, d1                              
1202  068200000108 addi.l   #264, d2                            
1208  202efff8     move.l   -8(a6), d0                          
120c  5380         subq.l   #1, d0                              
120e  223c000000f2 move.l   #242, d1                            
1214  4ead00e2     jsr      $e2(a5)                             ; -> CODE1:0138 (jt 24)
1218  2001         move.l   d1, d0                              
121a  d480         add.l    d0, d2                              
121c  302effee     move.w   -18(a6), d0                         
1220  48c0         ext.l    d0                                  
1222  223c00000001 move.l   #1, d1                              
1228  4ead0182     jsr      $182(a5)                            ; -> CODE1:5f20 (jt 44)
122c  302effee     move.w   -18(a6), d0                         
1230  48c0         ext.l    d0                                  
1232  223c000000f2 move.l   #242, d1                            
1238  242efff0     move.l   -16(a6), d2                         
123c  4ead00aa     jsr      $aa(a5)                             ; -> CODE1:5ee0 (jt 17)
1240  302effee     move.w   -18(a6), d0                         
1244  48c0         ext.l    d0                                  
1246  4ead01ba     jsr      $1ba(a5)                            ; -> CODE1:5f08 (jt 51)
124a  4e5e         unlk     a6                                  
124c  588f         addq.l   #4, a7                              
124e  4e75         rts                                          

; ---- CODE9:1250 ----
1250  42a7         clr.l    -(a7)                               
1252  4e56fee2     link.w   a6, #65250                          
1256  48ee0007fff0 movem.l  d0-d2, -16(a6)                      
125c  1d7c0001fee2 move.b   #1, -286(a6)                        
1262  defcfff6     adda.w   #65526, a7                          
1266  203c00800000 move.l   #8388608, d0                        
126c  a14d         _PurgeMem                                    ; trap $a14d
126e  203c00800000 move.l   #8388608, d0                        
1274  a04c         _CompactMem                                  ; trap $a04c
1276  42a7         clr.l    -(a7)                               
1278  3f3c164e     move.w   #5710, -(a7)                        
127c  42a7         clr.l    -(a7)                               
127e  2f3cffffffff move.l   #4294967295, -(a7)                  
1284  a97c         _GetNewDialog                                ; trap $a97c
1286  205f         movea.l  (a7)+, a0                           
1288  2d48ffec     move.l   a0, -20(a6)                         
128c  202effec     move.l   -20(a6), d0                         
1290  223c00000006 move.l   #6, d1                              
1296  243c000000ff move.l   #255, d2                            
129c  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
12a0  422eff04     clr.b    -252(a6)                            
12a4  422effcc     clr.b    -52(a6)                             
12a8  1d7c0001ff05 move.b   #1, -251(a6)                        
12ae  2f2effec     move.l   -20(a6), -(a7)                      
12b2  a873         _SetPort                                     ; trap $a873
12b4  3f3c0008     move.w   #8, -(a7)                           
12b8  a889         _TextMode                                    ; trap $a889
12ba  3f3c006a     move.w   #106, -(a7)                         
12be  3f3c0030     move.w   #48, -(a7)                          
12c2  a893         _MoveTo                                      ; trap $a893
12c4  41fa07cf     lea.l    $1a95(pc), a0                       ; pc -> 1a95 "-"
12c8  2008         move.l   a0, d0                              
12ca  4ead015a     jsr      $15a(a5)                            ; -> CODE1:4652 (jt 39)
12ce  3f3c0063     move.w   #99, -(a7)                          
12d2  3f3c0068     move.w   #104, -(a7)                         
12d6  a893         _MoveTo                                      ; trap $a893
12d8  102efee2     move.b   -286(a6), d0                        
12dc  4880         ext.w    d0                                  
12de  48c0         ext.l    d0                                  
12e0  41eefed8     lea.l    -296(a6), a0                        
12e4  2208         move.l   a0, d1                              
12e6  4ead007a     jsr      $7a(a5)                             ; -> CODE1:2ed8 (jt 11)
12ea  41eefed8     lea.l    -296(a6), a0                        
12ee  2008         move.l   a0, d0                              
12f0  4ead015a     jsr      $15a(a5)                            ; -> CODE1:4652 (jt 39)
12f4  203c00800000 move.l   #8388608, d0                        
12fa  a14d         _PurgeMem                                    ; trap $a14d
12fc  203c00800000 move.l   #8388608, d0                        
1302  a04c         _CompactMem                                  ; trap $a04c
1304  a9b4         _SystemTask                                  ; trap $a9b4
1306  4227         clr.b    -(a7)                               
1308  3f3cffff     move.w   #65535, -(a7)                       
130c  486effd6     pea.l    -42(a6)                             
1310  a970         _GetNextEvent                                ; trap $a970
1312  101f         move.b   (a7)+, d0                           
1314  4a00         tst.b    d0                                  
1316  670000f6     beq.w    $140e                               
131a  4227         clr.b    -(a7)                               
131c  486effd6     pea.l    -42(a6)                             
1320  a97f         _IsDialogEvent                               ; trap $a97f
1322  101f         move.b   (a7)+, d0                           
1324  4a00         tst.b    d0                                  
1326  67000040     beq.w    $1368                               
132a  182efff7     move.b   -9(a6), d4                          
132e  4884         ext.w    d4                                  
1330  48c4         ext.l    d4                                  
1332  41eefee4     lea.l    -284(a6), a0                        
1336  2008         move.l   a0, d0                              
1338  41eeffd6     lea.l    -42(a6), a0                         
133c  2208         move.l   a0, d1                              
133e  41eefee2     lea.l    -286(a6), a0                        
1342  2408         move.l   a0, d2                              
1344  262effec     move.l   -20(a6), d3                         
1348  2a2efff8     move.l   -8(a6), d5                          
134c  4eba026e     jsr      $15bc(pc)                           ; pc -> 15bc
1350  4a00         tst.b    d0                                  
1352  67000010     beq.w    $1364                               
1356  2f2effec     move.l   -20(a6), -(a7)                      
135a  a983         _DisposDialog                                ; trap $a983
135c  4200         clr.b    d0                                  
135e  4e5e         unlk     a6                                  
1360  588f         addq.l   #4, a7                              
1362  4e75         rts                                          
1364  4efa00a8     jmp      $140e(pc)                           ; pc -> 140e
1368  302effd6     move.w   -42(a6), d0                         
136c  4efa0088     jmp      $13f6(pc)                           ; pc -> 13f6
1370  3f3c000a     move.w   #10, -(a7)                          
1374  a9c8         _SysBeep                                     ; trap $a9c8
1376  4efa0096     jmp      $140e(pc)                           ; pc -> 140e
137a  4267         clr.w    -(a7)                               
137c  2f2effe0     move.l   -32(a6), -(a7)                      
1380  486effe6     pea.l    -26(a6)                             
1384  a92c         _FindWindow                                  ; trap $a92c
1386  301f         move.w   (a7)+, d0                           
1388  3d40ffea     move.w   d0, -22(a6)                         
138c  302effea     move.w   -22(a6), d0                         
1390  4efa004e     jmp      $13e0(pc)                           ; pc -> 13e0
1394  3f3c000a     move.w   #10, -(a7)                          
1398  a9c8         _SysBeep                                     ; trap $a9c8
139a  4efa0056     jmp      $13f2(pc)                           ; pc -> 13f2
139e  486effd6     pea.l    -42(a6)                             
13a2  2f2effe6     move.l   -26(a6), -(a7)                      
13a6  a9b3         _SystemClick                                 ; trap $a9b3
13a8  4efa0048     jmp      $13f2(pc)                           ; pc -> 13f2
13ac  206effe6     movea.l  -26(a6), a0                         
13b0  b1edeb86     cmpa.l   -$147a(a5), a0                      
13b4  66000020     bne.w    $13d6                               
13b8  41eefee4     lea.l    -284(a6), a0                        
13bc  2008         move.l   a0, d0                              
13be  41eeffd6     lea.l    -42(a6), a0                         
13c2  2208         move.l   a0, d1                              
13c4  41eefee2     lea.l    -286(a6), a0                        
13c8  2408         move.l   a0, d2                              
13ca  262effec     move.l   -20(a6), d3                         
13ce  4eba0048     jsr      $1418(pc)                           ; pc -> 1418
13d2  4efa0008     jmp      $13dc(pc)                           ; pc -> 13dc
13d6  3f3c000a     move.w   #10, -(a7)                          
13da  a9c8         _SysBeep                                     ; trap $a9c8
13dc  4efa0014     jmp      $13f2(pc)                           ; pc -> 13f2
13e0  0c400001     cmpi.w   #1, d0                              
13e4  67ae         beq.b    $1394                               
13e6  0c400002     cmpi.w   #2, d0                              
13ea  67b2         beq.b    $139e                               
13ec  0c400003     cmpi.w   #3, d0                              
13f0  67ba         beq.b    $13ac                               
13f2  4efa001a     jmp      $140e(pc)                           ; pc -> 140e
13f6  0c400005     cmpi.w   #5, d0                              
13fa  6700ff74     beq.w    $1370                               
13fe  0c400003     cmpi.w   #3, d0                              
1402  6700ff6c     beq.w    $1370                               
1406  0c400001     cmpi.w   #1, d0                              
140a  6700ff6e     beq.w    $137a                               
140e  4efafef4     jmp      $1304(pc)                           ; pc -> 1304
1412  4e5e         unlk     a6                                  
1414  588f         addq.l   #4, a7                              
1416  4e75         rts                                          

; ---- CODE9:1418 ----
1418  42a7         clr.l    -(a7)                               
141a  4e56ffe2     link.w   a6, #65506                          
141e  48ee000fffec movem.l  d0-d3, -20(a6)                      
1424  2f2deb86     move.l   -$147a(a5), -(a7)                   
1428  a873         _SetPort                                     ; trap $a873
142a  3f3c0008     move.w   #8, -(a7)                           
142e  a89c         _PenMode                                     ; trap $a89c
1430  206efff0     movea.l  -16(a6), a0                         
1434  d1fc0000000a adda.l   #10, a0                             
143a  2f08         move.l   a0, -(a7)                           
143c  a871         _GlobalToLocal                               ; trap $a871
143e  4227         clr.b    -(a7)                               
1440  206efff0     movea.l  -16(a6), a0                         
1444  2f28000a     move.l   10(a0), -(a7)                       
1448  2f2deaf4     move.l   -$150c(a5), -(a7)                   
144c  a8e8         _PtInRgn                                     ; trap $a8e8
144e  101f         move.b   (a7)+, d0                           
1450  4a00         tst.b    d0                                  
1452  66000162     bne.w    $15b6                               
1456  206effec     movea.l  -20(a6), a0                         
145a  4a280020     tst.b    32(a0)                              
145e  6600002e     bne.w    $148e                               
1462  206efff0     movea.l  -16(a6), a0                         
1466  3228000a     move.w   10(a0), d1                          
146a  48c1         ext.l    d1                                  
146c  206efff0     movea.l  -16(a6), a0                         
1470  3028000c     move.w   12(a0), d0                          
1474  48c0         ext.l    d0                                  
1476  4ead0052     jsr      $52(a5)                             ; -> CODE1:462c (jt 6)
147a  202efff8     move.l   -8(a6), d0                          
147e  223c00000005 move.l   #5, d1                              
1484  243c000000ff move.l   #255, d2                            
148a  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
148e  206effec     movea.l  -20(a6), a0                         
1492  0c2800140020 cmpi.b   #20, 32(a0)                         
1498  670c         beq.b    $14a6                               
149a  226efff0     movea.l  -16(a6), a1                         
149e  0c690012000c cmpi.w   #18, 12(a1)                         
14a4  6c06         bge.b    $14ac                               
14a6  103c0001     move.b   #1, d0                              
14aa  6002         bra.b    $14ae                               
14ac  4200         clr.b    d0                                  
14ae  4a00         tst.b    d0                                  
14b0  660c         bne.b    $14be                               
14b2  246efff0     movea.l  -16(a6), a2                         
14b6  0c6a0123000c cmpi.w   #291, 12(a2)                        
14bc  6f06         ble.b    $14c4                               
14be  103c0001     move.b   #1, d0                              
14c2  6002         bra.b    $14c6                               
14c4  4200         clr.b    d0                                  
14c6  4a00         tst.b    d0                                  
14c8  6700000c     beq.w    $14d6                               
14cc  3f3c000a     move.w   #10, -(a7)                          
14d0  a9c8         _SysBeep                                     ; trap $a9c8
14d2  4efa008a     jmp      $155e(pc)                           ; pc -> 155e
14d6  206efff0     movea.l  -16(a6), a0                         
14da  3f28000c     move.w   12(a0), -(a7)                       
14de  206efff0     movea.l  -16(a6), a0                         
14e2  3f28000a     move.w   10(a0), -(a7)                       
14e6  a891         _LineTo                                      ; trap $a891
14e8  206effec     movea.l  -20(a6), a0                         
14ec  52280020     addq.b   #1, 32(a0)                          
14f0  10280020     move.b   32(a0), d0                          
14f4  5300         subq.b   #1, d0                              
14f6  206efff0     movea.l  -16(a6), a0                         
14fa  3028000c     move.w   12(a0), d0                          
14fe  04400012     subi.w   #18, d0                             
1502  c1fc038d     muls.w   #909, d0                            
1506  206effec     movea.l  -20(a6), a0                         
150a  226effec     movea.l  -20(a6), a1                         
150e  12290020     move.b   32(a1), d1                          
1512  024100ff     andi.w   #255, d1                            
1516  02810000ffff andi.l   #65535, d1                          
151c  e589         lsl.l    #2, d1                              
151e  d1c1         adda.l   d1, a0                              
1520  21400022     move.l   d0, 34(a0)                          
1524  206efff0     movea.l  -16(a6), a0                         
1528  3028000a     move.w   10(a0), d0                          
152c  c1fc038d     muls.w   #909, d0                            
1530  206effec     movea.l  -20(a6), a0                         
1534  226effec     movea.l  -20(a6), a1                         
1538  12290020     move.b   32(a1), d1                          
153c  024100ff     andi.w   #255, d1                            
1540  02810000ffff andi.l   #65535, d1                          
1546  e589         lsl.l    #2, d1                              
1548  d1c1         adda.l   d1, a0                              
154a  21400076     move.l   d0, 118(a0)                         
154e  202efff8     move.l   -8(a6), d0                          
1552  223c00000005 move.l   #5, d1                              
1558  4282         clr.l    d2                                  
155a  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
155e  2f2efff8     move.l   -8(a6), -(a7)                       
1562  a873         _SetPort                                     ; trap $a873
1564  3f3c006a     move.w   #106, -(a7)                         
1568  3f3c0030     move.w   #48, -(a7)                          
156c  a893         _MoveTo                                      ; trap $a893
156e  206effec     movea.l  -20(a6), a0                         
1572  10280020     move.b   32(a0), d0                          
1576  4880         ext.w    d0                                  
1578  48c0         ext.l    d0                                  
157a  41eeffe2     lea.l    -30(a6), a0                         
157e  2208         move.l   a0, d1                              
1580  4ead007a     jsr      $7a(a5)                             ; -> CODE1:2ed8 (jt 11)
1584  41eeffe2     lea.l    -30(a6), a0                         
1588  2008         move.l   a0, d0                              
158a  4ead015a     jsr      $15a(a5)                            ; -> CODE1:4652 (jt 39)
158e  3f3c0063     move.w   #99, -(a7)                          
1592  3f3c0068     move.w   #104, -(a7)                         
1596  a893         _MoveTo                                      ; trap $a893
1598  206efff4     movea.l  -12(a6), a0                         
159c  1010         move.b   (a0), d0                            
159e  4880         ext.w    d0                                  
15a0  48c0         ext.l    d0                                  
15a2  41eeffe2     lea.l    -30(a6), a0                         
15a6  2208         move.l   a0, d1                              
15a8  4ead007a     jsr      $7a(a5)                             ; -> CODE1:2ed8 (jt 11)
15ac  41eeffe2     lea.l    -30(a6), a0                         
15b0  2008         move.l   a0, d0                              
15b2  4ead015a     jsr      $15a(a5)                            ; -> CODE1:4652 (jt 39)
15b6  4e5e         unlk     a6                                  
15b8  588f         addq.l   #4, a7                              
15ba  4e75         rts                                          

; ---- CODE9:15bc ----
15bc  42a7         clr.l    -(a7)                               
15be  4e56ffb2     link.w   a6, #65458                          
15c2  48ee003fffe4 movem.l  d0-d5, -28(a6)                      
15c8  4227         clr.b    -(a7)                               
15ca  2f2effe8     move.l   -24(a6), -(a7)                      
15ce  486effe0     pea.l    -32(a6)                             
15d2  486effde     pea.l    -34(a6)                             
15d6  a980         _DialogSelect                                ; trap $a980
15d8  101f         move.b   (a7)+, d0                           
15da  4a00         tst.b    d0                                  
15dc  6700019e     beq.w    $177c                               
15e0  302effde     move.w   -34(a6), d0                         
15e4  4efa016a     jmp      $1750(pc)                           ; pc -> 1750
15e8  206effe4     movea.l  -28(a6), a0                         
15ec  4a280020     tst.b    32(a0)                              
15f0  6f000018     ble.w    $160a                               
15f4  206effec     movea.l  -20(a6), a0                         
15f8  1410         move.b   (a0), d2                            
15fa  4882         ext.w    d2                                  
15fc  48c2         ext.l    d2                                  
15fe  202effe4     move.l   -28(a6), d0                         
1602  222efff8     move.l   -8(a6), d1                          
1606  4ebafbc8     jsr      $11d0(pc)                           ; pc -> 11d0
160a  206effec     movea.l  -20(a6), a0                         
160e  1010         move.b   (a0), d0                            
1610  b02efff7     cmp.b    -9(a6), d0                          
1614  6600000c     bne.w    $1622                               
1618  103c00ff     move.b   #255, d0                            
161c  4e5e         unlk     a6                                  
161e  588f         addq.l   #4, a7                              
1620  4e75         rts                                          
1622  206effec     movea.l  -20(a6), a0                         
1626  5210         addq.b   #1, (a0)                            
1628  1010         move.b   (a0), d0                            
162a  5300         subq.b   #1, d0                              
162c  202efff0     move.l   -16(a6), d0                         
1630  223c00000005 move.l   #5, d1                              
1636  243c000000ff move.l   #255, d2                            
163c  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
1640  2d7c00000006 move.l   #6, -38(a6)                         
1648  0cae0000000b cmpi.l   #11, -38(a6)                        
1650  6c000026     bge.w    $1678                               
1654  4efa0010     jmp      $1666(pc)                           ; pc -> 1666
1658  52aeffda     addq.l   #1, -38(a6)                         
165c  202effda     move.l   -38(a6), d0                         
1660  5380         subq.l   #1, d0                              
1662  4efaffe4     jmp      $1648(pc)                           ; pc -> 1648
1666  202efff0     move.l   -16(a6), d0                         
166a  222effda     move.l   -38(a6), d1                         
166e  4282         clr.l    d2                                  
1670  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
1674  4efaffe2     jmp      $1658(pc)                           ; pc -> 1658
1678  202efff0     move.l   -16(a6), d0                         
167c  223c00000006 move.l   #6, d1                              
1682  243c000000ff move.l   #255, d2                            
1688  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
168c  206effe4     movea.l  -28(a6), a0                         
1690  42280020     clr.b    32(a0)                              
1694  206effe4     movea.l  -28(a6), a0                         
1698  422800e8     clr.b    232(a0)                             
169c  206effe4     movea.l  -28(a6), a0                         
16a0  117c00010021 move.b   #1, 33(a0)                          
16a6  2f2efff0     move.l   -16(a6), -(a7)                      
16aa  a873         _SetPort                                     ; trap $a873
16ac  3f3c006a     move.w   #106, -(a7)                         
16b0  3f3c0030     move.w   #48, -(a7)                          
16b4  a893         _MoveTo                                      ; trap $a893
16b6  41fa03dd     lea.l    $1a95(pc), a0                       ; pc -> 1a95 "-"
16ba  2008         move.l   a0, d0                              
16bc  4ead015a     jsr      $15a(a5)                            ; -> CODE1:4652 (jt 39)
16c0  3f3c0063     move.w   #99, -(a7)                          
16c4  3f3c0068     move.w   #104, -(a7)                         
16c8  a893         _MoveTo                                      ; trap $a893
16ca  206effec     movea.l  -20(a6), a0                         
16ce  1010         move.b   (a0), d0                            
16d0  4880         ext.w    d0                                  
16d2  48c0         ext.l    d0                                  
16d4  41eeffc6     lea.l    -58(a6), a0                         
16d8  2208         move.l   a0, d1                              
16da  4ead007a     jsr      $7a(a5)                             ; -> CODE1:2ed8 (jt 11)
16de  41eeffc6     lea.l    -58(a6), a0                         
16e2  2008         move.l   a0, d0                              
16e4  4ead015a     jsr      $15a(a5)                            ; -> CODE1:4652 (jt 39)
16e8  4efa0092     jmp      $177c(pc)                           ; pc -> 177c "B"
16ec  206effe4     movea.l  -28(a6), a0                         
16f0  226effe4     movea.l  -28(a6), a1                         
16f4  136800200021 move.b   32(a0), 33(a1)                      
16fa  202efff0     move.l   -16(a6), d0                         
16fe  223c00000005 move.l   #5, d1                              
1704  243c000000ff move.l   #255, d2                            
170a  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
170e  4efa006c     jmp      $177c(pc)                           ; pc -> 177c "B"
1712  206effe4     movea.l  -28(a6), a0                         
1716  122800e8     move.b   232(a0), d1                         
171a  5c01         addq.b   #6, d1                              
171c  4881         ext.w    d1                                  
171e  48c1         ext.l    d1                                  
1720  202efff0     move.l   -16(a6), d0                         
1724  4282         clr.l    d2                                  
1726  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
172a  302effde     move.w   -34(a6), d0                         
172e  5d40         subq.w   #6, d0                              
1730  206effe4     movea.l  -28(a6), a0                         
1734  114000e8     move.b   d0, 232(a0)                         
1738  322effde     move.w   -34(a6), d1                         
173c  48c1         ext.l    d1                                  
173e  202efff0     move.l   -16(a6), d0                         
1742  243c000000ff move.l   #255, d2                            
1748  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
174c  4efa002e     jmp      $177c(pc)                           ; pc -> 177c "B"
1750  0c400001     cmpi.w   #1, d0                              
1754  6700fe92     beq.w    $15e8                               
1758  0c400005     cmpi.w   #5, d0                              
175c  678e         beq.b    $16ec                               
175e  0c400006     cmpi.w   #6, d0                              
1762  67ae         beq.b    $1712                               
1764  0c400007     cmpi.w   #7, d0                              
1768  67a8         beq.b    $1712                               
176a  0c400008     cmpi.w   #8, d0                              
176e  67a2         beq.b    $1712                               
1770  0c400009     cmpi.w   #9, d0                              
1774  679c         beq.b    $1712                               
1776  0c40000a     cmpi.w   #10, d0                             
177a  6796         beq.b    $1712                               
177c  4200         clr.b    d0                                  
177e  4e5e         unlk     a6                                  
1780  588f         addq.l   #4, a7                              
1782  4e75         rts                                          

; ---- CODE9:1784 ----
1784  42a7         clr.l    -(a7)                               
1786  4e56ffec     link.w   a6, #65516                          
178a  2d40fff8     move.l   d0, -8(a6)                          
178e  426effec     clr.w    -20(a6)                             
1792  426effee     clr.w    -18(a6)                             
1796  0c6e0059ffee cmpi.w   #89, -18(a6)                        
179c  6c000034     bge.w    $17d2                               
17a0  4efa0010     jmp      $17b2(pc)                           ; pc -> 17b2
17a4  526effee     addq.w   #1, -18(a6)                         
17a8  302effee     move.w   -18(a6), d0                         
17ac  5340         subq.w   #1, d0                              
17ae  4efaffe6     jmp      $1796(pc)                           ; pc -> 1796
17b2  41edfe4a     lea.l    -$1b6(a5), a0                       
17b6  302effee     move.w   -18(a6), d0                         
17ba  e348         lsl.w    #1, d0                              
17bc  d0c0         adda.w   d0, a0                              
17be  4a50         tst.w    (a0)                                
17c0  6f00000c     ble.w    $17ce                               
17c4  526effec     addq.w   #1, -20(a6)                         
17c8  302effec     move.w   -20(a6), d0                         
17cc  5340         subq.w   #1, d0                              
17ce  4efaffd4     jmp      $17a4(pc)                           ; pc -> 17a4
17d2  0c6e004fffec cmpi.w   #79, -20(a6)                        
17d8  6f000010     ble.w    $17ea                               
17dc  41fa02c7     lea.l    $1aa5(pc), a0                       ; pc -> 1aa5 "You sunk so many ships, there are not enough to start a new mission. Congratulations ... try a new game at a higher level"
17e0  2008         move.l   a0, d0                              
17e2  4ead017a     jsr      $17a(a5)                            ; -> CODE1:5d58 (jt 43)
17e6  4efa00fc     jmp      $18e4(pc)                           ; pc -> 18e4
17ea  3d7c0004fff0 move.w   #4, -16(a6)                         
17f0  42a7         clr.l    -(a7)                               
17f2  3f3c15ea     move.w   #5610, -(a7)                        
17f6  42a7         clr.l    -(a7)                               
17f8  2f3cffffffff move.l   #4294967295, -(a7)                  
17fe  a97c         _GetNewDialog                                ; trap $a97c
1800  205f         movea.l  (a7)+, a0                           
1802  2d48fff4     move.l   a0, -12(a6)                         
1806  322efff0     move.w   -16(a6), d1                         
180a  48c1         ext.l    d1                                  
180c  202efff4     move.l   -12(a6), d0                         
1810  243c000000ff move.l   #255, d2                            
1816  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
181a  42a7         clr.l    -(a7)                               
181c  486efff2     pea.l    -14(a6)                             
1820  a991         _ModalDialog                                 ; trap $a991
1822  302efff2     move.w   -14(a6), d0                         
1826  4efa006e     jmp      $1896(pc)                           ; pc -> 1896
182a  2f2efff4     move.l   -12(a6), -(a7)                      
182e  a983         _DisposDialog                                ; trap $a983
1830  322efff0     move.w   -16(a6), d1                         
1834  5e41         addq.w   #7, d1                              
1836  48c1         ext.l    d1                                  
1838  202efff8     move.l   -8(a6), d0                          
183c  4ebae7c2     jsr      $0(pc)                              ; pc -> 0000
1840  103c0001     move.b   #1, d0                              
1844  4e5e         unlk     a6                                  
1846  588f         addq.l   #4, a7                              
1848  4e75         rts                                          
184a  2f2efff4     move.l   -12(a6), -(a7)                      
184e  a983         _DisposDialog                                ; trap $a983
1850  4200         clr.b    d0                                  
1852  4e5e         unlk     a6                                  
1854  588f         addq.l   #4, a7                              
1856  4e75         rts                                          
1858  302efff0     move.w   -16(a6), d0                         
185c  b06efff2     cmp.w    -14(a6), d0                         
1860  6700002c     beq.w    $188e                               
1864  322efff0     move.w   -16(a6), d1                         
1868  48c1         ext.l    d1                                  
186a  202efff4     move.l   -12(a6), d0                         
186e  4282         clr.l    d2                                  
1870  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
1874  322efff2     move.w   -14(a6), d1                         
1878  48c1         ext.l    d1                                  
187a  202efff4     move.l   -12(a6), d0                         
187e  243c000000ff move.l   #255, d2                            
1884  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
1888  3d6efff2fff0 move.w   -14(a6), -16(a6)                    
188e  4efa0050     jmp      $18e0(pc)                           ; pc -> 18e0
1892  4efa004c     jmp      $18e0(pc)                           ; pc -> 18e0
1896  0c400001     cmpi.w   #1, d0                              
189a  678e         beq.b    $182a                               
189c  0c400002     cmpi.w   #2, d0                              
18a0  67a8         beq.b    $184a                               
18a2  0c400004     cmpi.w   #4, d0                              
18a6  67b0         beq.b    $1858                               
18a8  0c400005     cmpi.w   #5, d0                              
18ac  67aa         beq.b    $1858                               
18ae  0c400006     cmpi.w   #6, d0                              
18b2  67a4         beq.b    $1858                               
18b4  0c400007     cmpi.w   #7, d0                              
18b8  679e         beq.b    $1858                               
18ba  0c400008     cmpi.w   #8, d0                              
18be  6798         beq.b    $1858                               
18c0  0c400009     cmpi.w   #9, d0                              
18c4  6792         beq.b    $1858                               
18c6  0c40000a     cmpi.w   #10, d0                             
18ca  678c         beq.b    $1858                               
18cc  0c40000b     cmpi.w   #11, d0                             
18d0  6786         beq.b    $1858                               
18d2  0c40000c     cmpi.w   #12, d0                             
18d6  6780         beq.b    $1858                               
18d8  0c40000d     cmpi.w   #13, d0                             
18dc  6700ff7a     beq.w    $1858                               
18e0  4efaff38     jmp      $181a(pc)                           ; pc -> 181a
18e4  4e5e         unlk     a6                                  
18e6  588f         addq.l   #4, a7                              
18e8  4e75         rts                                          

; ---- CODE9:18ea ----
18ea  42a7         clr.l    -(a7)                               
18ec  4e56fff8     link.w   a6, #65528                          
18f0  2d40fff8     move.l   d0, -8(a6)                          
18f4  41fa014e     lea.l    $1a44(pc), a0                       ; pc -> 1a44 "MAYDAY... MAYDAY... USS GROWLER REQUEST EMERGENCY       ASSISTANCE."
18f8  2008         move.l   a0, d0                              
18fa  223c000000ff move.l   #255, d1                            
1900  4ebaea44     jsr      $346(pc)                            ; pc -> 0346
1904  206efff8     movea.l  -8(a6), a0                          
1908  20280476     move.l   1142(a0), d0                        
190c  048000000708 subi.l   #1800, d0                           
1912  206efff8     movea.l  -8(a6), a0                          
1916  214005ea     move.l   d0, 1514(a0)                        
191a  206efff8     movea.l  -8(a6), a0                          
191e  2028047a     move.l   1146(a0), d0                        
1922  048000000708 subi.l   #1800, d0                           
1928  206efff8     movea.l  -8(a6), a0                          
192c  2140063e     move.l   d0, 1598(a0)                        
1930  206efff8     movea.l  -8(a6), a0                          
1934  422805c8     clr.b    1480(a0)                            
1938  4e5e         unlk     a6                                  
193a  588f         addq.l   #4, a7                              
193c  4e75         rts                                          

; ---- CODE9:193e ----
193e  42a7         clr.l    -(a7)                               
1940  4e56fff0     link.w   a6, #65520                          
1944  2d40fff8     move.l   d0, -8(a6)                          
1948  42aefff0     clr.l    -16(a6)                             
194c  41fa00b7     lea.l    $1a05(pc), a0                       ; pc -> 1a05 "Congratulations, you have successfully completed this mission."
1950  2008         move.l   a0, d0                              
1952  4ead017a     jsr      $17a(a5)                            ; -> CODE1:5d58 (jt 43)
1956  2f2dea14     move.l   -$15ec(a5), -(a7)                   
195a  3f3c0001     move.w   #1, -(a7)                           
195e  a939         _EnableItem                                  ; trap $a939
1960  2f2dea1c     move.l   -$15e4(a5), -(a7)                   
1964  3f3c0001     move.w   #1, -(a7)                           
1968  a939         _EnableItem                                  ; trap $a939
196a  2f2dea18     move.l   -$15e8(a5), -(a7)                   
196e  3f3c0001     move.w   #1, -(a7)                           
1972  a939         _EnableItem                                  ; trap $a939
1974  2f2dea18     move.l   -$15e8(a5), -(a7)                   
1978  3f3c000f     move.w   #15, -(a7)                          
197c  a939         _EnableItem                                  ; trap $a939
197e  206efff8     movea.l  -8(a6), a0                          
1982  117c00ff05bd move.b   #255, 1469(a0)                      
1988  206efff8     movea.l  -8(a6), a0                          
198c  102805be     move.b   1470(a0), d0                        
1990  4efa0030     jmp      $19c2(pc)                           ; pc -> 19c2
1994  52adebf2     addq.l   #1, -$140e(a5)                      
1998  202debf2     move.l   -$140e(a5), d0                      
199c  5380         subq.l   #1, d0                              
199e  4efa0034     jmp      $19d4(pc)                           ; pc -> 19d4
19a2  52adebf6     addq.l   #1, -$140a(a5)                      
19a6  202debf6     move.l   -$140a(a5), d0                      
19aa  5380         subq.l   #1, d0                              
19ac  4efa0026     jmp      $19d4(pc)                           ; pc -> 19d4
19b0  52adebfa     addq.l   #1, -$1406(a5)                      
19b4  202debfa     move.l   -$1406(a5), d0                      
19b8  5380         subq.l   #1, d0                              
19ba  4efa0018     jmp      $19d4(pc)                           ; pc -> 19d4
19be  4efa0014     jmp      $19d4(pc)                           ; pc -> 19d4
19c2  0c000001     cmpi.b   #1, d0                              
19c6  67cc         beq.b    $1994                               
19c8  0c000002     cmpi.b   #2, d0                              
19cc  67d4         beq.b    $19a2                               
19ce  0c000003     cmpi.b   #3, d0                              
19d2  67dc         beq.b    $19b0                               
19d4  4e5e         unlk     a6                                  
19d6  588f         addq.l   #4, a7                              
19d8  4e75         rts                                          
19da  bfafa7a3     eor.l    d7, -22621(a7)                      
19de  a1a0         dc.w $a1a0                                   ; trap $a1a0
19e0  b0b8bcbe     cmp.l    $bcbe.w, d0                         
19e4  00000000     ori.b    #0, d0                              
19e8  00000048     ori.b    #72, d0                             
19ec  9094         sub.l    (a4), d0                            
19ee  7020         moveq    #32, d0                             
19f0  84788040     or.w     $8040.w, d2                         
19f4  8e748858     or.w     $58(a4, a0.l), d7                   
19f8  507c         dc.w $507c                                   
19fa  8c9a         or.l     (a2)+, d6                           
19fc  6860         bvc.b    $1a5e                               
19fe  3064         movea.w  -(a4), a0                           
1a00  826c9296     or.w     -28010(a4), d1                      
1a04  9843         sub.w    d3, d4                              
1a06  6f6e         ble.b    $1a76                               
1a08  6772         beq.b    $1a7c                               
1a0a  6174         bsr.b    $1a80                               
1a0c  756c         dc.w $756c                                   
1a0e  6174         bsr.b    $1a84                               
1a10  696f         bvs.b    $1a81                               
1a12  6e73         bgt.b    $1a87                               
1a14  2c20         move.l   -(a0), d6                           
1a16  796f         dc.w $796f                                   
1a18  7520         dc.w $7520                                   
1a1a  6861         bvc.b    $1a7d                               
1a1c  7665         moveq    #101, d3                            
1a1e  207375636365 movea.l  ([$6365, a3], $73736675), a0        
1a28  6c6c         bge.b    $1a96                               
1a2a  7920         dc.w $7920                                   
1a2c  636f         bls.b    $1a9d                               
1a2e  6d70         blt.b    $1aa0                               
1a30  6c65         bge.b    $1a97                               
1a32  7465         moveq    #101, d2                            
1a34  6420         bcc.b    $1a56                               
1a36  7468         moveq    #104, d2                            
1a38  6973         bvs.b    $1aad                               
1a3a  206d6973     movea.l  $6973(a5), a0                       
1a3e  7369         dc.w $7369                                   
1a40  6f6e         ble.b    $1ab0                               
1a42  2e00         move.l   d0, d7                              
1a44  4d41         dc.w $4d41                                   
1a46  5944         subq.w   #4, d4                              
1a48  4159         dc.w $4159                                   
1a4a  2e2e2e20     move.l   11808(a6), d7                       
1a4e  4d41         dc.w $4d41                                   
1a50  5944         subq.w   #4, d4                              
1a52  4159         dc.w $4159                                   
1a54  2e2e2e20     move.l   11808(a6), d7                       
1a58  5553         subq.w   #2, (a3)                            
1a5a  5320         subq.b   #1, -(a0)                           
1a5c  4752         dc.w $4752                                   
1a5e  4f57         dc.w $4f57                                   
1a60  4c45         dc.w $4c45                                   
1a62  5220         addq.b   #1, -(a0)                           
1a64  5245         addq.w   #1, d5                              
1a66  5155         subq.w   #8, (a5)                            
1a68  4553         dc.w $4553                                   
1a6a  5420         addq.b   #2, -(a0)                           
1a6c  454d         dc.w $454d                                   
1a6e  4552         dc.w $4552                                   
1a70  4745         dc.w $4745                                   
1a72  4e43         trap     #3                                  
1a74  5920         subq.b   #4, -(a0)                           
1a76  2020         move.l   -(a0), d0                           
1a78  2020         move.l   -(a0), d0                           
1a7a  2020         move.l   -(a0), d0                           
1a7c  4153         dc.w $4153                                   
1a7e  5349         subq.w   #1, a1                              

; ---- CODE9:1a80 ----
1a80  5354         subq.w   #1, (a4)                            
1a82  414e         dc.w $414e                                   

; ---- CODE9:1a84 ----
1a84  4345         dc.w $4345                                   
1a86  2e00         move.l   d0, d7                              
1a88  4d69         dc.w $4d69                                   
1a8a  7373         dc.w $7373                                   
1a8c  696f         bvs.b    $1afd                               
1a8e  6e20         bgt.b    $1ab0                               
1a90  46696c65     not.w    27749(a1)                           
1a94  002d00202054 ori.b    #32, $2054(a5)                      
1a9a  4f3a         dc.w     $4f3a                               
1a9c  2047         movea.l  d7, a0                              
1a9e  524f         addq.w   #1, a7                              
1aa0  574c         subq.w   #3, a4                              
1aa2  4552         dc.w $4552                                   
1aa4  00596f75     ori.w    #28533, (a1)+                       
1aa8  2073756e6b20 movea.l  ([$6b20, a3]), a0                   
1aae  736f         dc.w $736f                                   
1ab0  206d616e     movea.l  $616e(a5), a0                       
1ab4  7920         dc.w $7920                                   
1ab6  7368         dc.w $7368                                   
1ab8  6970         bvs.b    $1b2a                               
1aba  732c         dc.w $732c                                   
1abc  20746865     movea.l  $65(a4, d6.l), a0                   
1ac0  7265         moveq    #101, d1                            
1ac2  2061         movea.l  -(a1), a0                           
1ac4  7265         moveq    #101, d1                            
1ac6  206e6f74     movea.l  28532(a6), a0                       
1aca  2065         movea.l  -(a5), a0                           
1acc  6e6f         bgt.b    $1b3d                               
1ace  7567         dc.w $7567                                   
1ad0  6820         bvc.b    $1af2                               
1ad2  746f         moveq    #111, d2                            
1ad4  20737461     movea.l  $61(a3, d7.w), a0                   
1ad8  7274         moveq    #116, d1                            
1ada  2061         movea.l  -(a1), a0                           
1adc  206e6577     movea.l  25975(a6), a0                       
1ae0  206d6973     movea.l  $6973(a5), a0                       
1ae4  7369         dc.w $7369                                   
1ae6  6f6e         ble.b    $1b56                               
1ae8  2e20         move.l   -(a0), d7                           
1aea  436f         dc.w $436f                                   
1aec  6e67         bgt.b    $1b55                               
1aee  7261         moveq    #97, d1                             
1af0  7475         moveq    #117, d2                            
1af2  6c61         bge.b    $1b55                               
1af4  7469         moveq    #105, d2                            
1af6  6f6e         ble.b    $1b66                               
1af8  7320         dc.w $7320                                   
1afa  2e2e2e20     move.l   11808(a6), d7                       
1afe  7472         moveq    #114, d2                            
1b00  7920         dc.w $7920                                   
1b02  6120         bsr.b    $1b24                               
1b04  6e65         bgt.b    $1b6b                               
1b06  7720         dc.w $7720                                   
1b08  6761         beq.b    $1b6b                               
1b0a  6d65         blt.b    $1b71                               
1b0c  2061         movea.l  -(a1), a0                           
1b0e  7420         moveq    #32, d2                             
1b10  6120         bsr.b    $1b32                               
1b12  6869         bvc.b    $1b7d                               
1b14  6768         beq.b    $1b7e                               
1b16  6572         bcs.b    $1b8a                               
1b18  206c6576     movea.l  25974(a4), a0                       
1b1c  656c         bcs.b    $1b8a                               
1b1e  0046524f     ori.w    #21071, d6                          
1b22  4d3a         dc.w     $4d3a                               

; ---- CODE9:1b24 ----
1b24  2043         movea.l  d3, a0                              
1b26  4f4d         dc.w $4f4d                                   
1b28  5355         subq.w   #1, (a5)                            
1b2a  4250         clr.w    (a0)                                
1b2c  4143         dc.w $4143                                   
1b2e  0000         ori.b    #170, d0                            
