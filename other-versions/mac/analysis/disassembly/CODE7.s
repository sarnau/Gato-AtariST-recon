
; ---- CODE7:0000 ----
0000  42a7         clr.l    -(a7)                               
0002  4e56ffe2     link.w   a6, #65506                          
0006  48ee0007fff0 movem.l  d0-d2, -16(a6)                      
000c  2f2efff0     move.l   -16(a6), -(a7)                      
0010  3f2efff6     move.w   -10(a6), -(a7)                      
0014  486effe2     pea.l    -30(a6)                             
0018  486effe4     pea.l    -28(a6)                             
001c  486effe8     pea.l    -24(a6)                             
0020  a98d         _GetDItem                                    ; trap $a98d
0022  2f2effe4     move.l   -28(a6), -(a7)                      
0026  3f2efffa     move.w   -6(a6), -(a7)                       
002a  a963         _SetCtlValue                                 ; trap $a963
002c  4e5e         unlk     a6                                  
002e  588f         addq.l   #4, a7                              
0030  4e75         rts                                          

; ---- CODE7:0032 ----
0032  42a7         clr.l    -(a7)                               
0034  4e56fff0     link.w   a6, #65520                          
0038  48ee0003fff4 movem.l  d0-d1, -12(a6)                      
003e  4267         clr.w    -(a7)                               
0040  2f2efff4     move.l   -12(a6), -(a7)                      
0044  a86a         _HiWord                                      ; trap $a86a
0046  301f         move.w   (a7)+, d0                           
0048  3d40fff2     move.w   d0, -14(a6)                         
004c  3d6efff6fff0 move.w   -10(a6), -16(a6)                    
0052  defcfff6     adda.w   #65526, a7                          
0056  302efff2     move.w   -14(a6), d0                         
005a  4efa062c     jmp      $688(pc)                            ; pc -> 0688
005e  0c6e0001fff0 cmpi.w   #1, -16(a6)                         
0064  66000010     bne.w    $76                                 
0068  4ead031a     jsr      $31a(a5)                            ; -> CODE4:0000 (jt 95)
006c  486d031a     pea.l    $31a(a5)                            
0070  a9f1         _UnloadSeg                                   ; trap $a9f1
0072  4efa0034     jmp      $a8(pc)                             ; pc -> 00a8
0076  203c00800000 move.l   #8388608, d0                        
007c  a14d         _PurgeMem                                    ; trap $a14d
007e  203c00800000 move.l   #8388608, d0                        
0084  a04c         _CompactMem                                  ; trap $a04c
0086  defcff00     adda.w   #65280, a7                          
008a  2f2dea00     move.l   -$1600(a5), -(a7)                   
008e  3f2efff0     move.w   -16(a6), -(a7)                      
0092  486efee6     pea.l    -282(a6)                            
0096  a946         _GetItem                                     ; trap $a946
0098  4267         clr.w    -(a7)                               
009a  486efee6     pea.l    -282(a6)                            
009e  a9b6         _OpenDeskAcc                                 ; trap $a9b6
00a0  301f         move.w   (a7)+, d0                           
00a2  a937         _DrawMenuBar                                 ; trap $a937
00a4  defc0100     adda.w   #256, a7                            
00a8  4efa061e     jmp      $6c8(pc)                            ; pc -> 06c8
00ac  302efff0     move.w   -16(a6), d0                         
00b0  4efa00b2     jmp      $164(pc)                            ; pc -> 0164
00b4  202efff8     move.l   -8(a6), d0                          
00b8  4ead0362     jsr      $362(a5)                            ; -> CODE6:0104 (jt 104)
00bc  1d40ffee     move.b   d0, -18(a6)                         
00c0  486d0362     pea.l    $362(a5)                            
00c4  a9f1         _UnloadSeg                                   ; trap $a9f1
00c6  4a2effee     tst.b    -18(a6)                             
00ca  6700004e     beq.w    $11a                                
00ce  203c00800000 move.l   #8388608, d0                        
00d4  a14d         _PurgeMem                                    ; trap $a14d
00d6  203c00800000 move.l   #8388608, d0                        
00dc  a04c         _CompactMem                                  ; trap $a04c
00de  202efff8     move.l   -8(a6), d0                          
00e2  4ead03ea     jsr      $3ea(a5)                            ; -> CODE10:035e (jt 121)
00e6  486d03ea     pea.l    $3ea(a5)                            
00ea  a9f1         _UnloadSeg                                   ; trap $a9f1
00ec  202efff8     move.l   -8(a6), d0                          
00f0  4ead0412     jsr      $412(a5)                            ; -> CODE12:0236 (jt 126)
00f4  486d0412     pea.l    $412(a5)                            
00f8  a9f1         _UnloadSeg                                   ; trap $a9f1
00fa  206efff8     movea.l  -8(a6), a0                          
00fe  d1fc000001d0 adda.l   #464, a0                            
0104  2008         move.l   a0, d0                              
0106  4ead0042     jsr      $42(a5)                             ; -> CODE1:1c68 (jt 4)
010a  206efff8     movea.l  -8(a6), a0                          
010e  d1fc000000f2 adda.l   #242, a0                            
0114  2008         move.l   a0, d0                              
0116  4ead008a     jsr      $8a(a5)                             ; -> CODE1:354c (jt 13)
011a  4efa0074     jmp      $190(pc)                            ; pc -> 0190
011e  322efff0     move.w   -16(a6), d1                         
0122  5541         subq.w   #2, d1                              
0124  48c1         ext.l    d1                                  
0126  202efff8     move.l   -8(a6), d0                          
012a  4ead037a     jsr      $37a(a5)                            ; -> CODE6:0000 (jt 107)
012e  1d40ffee     move.b   d0, -18(a6)                         
0132  486d037a     pea.l    $37a(a5)                            
0136  a9f1         _UnloadSeg                                   ; trap $a9f1
0138  4a2effee     tst.b    -18(a6)                             
013c  67000010     beq.w    $14e                                
0140  202efff8     move.l   -8(a6), d0                          
0144  4ead03ea     jsr      $3ea(a5)                            ; -> CODE10:035e (jt 121)
0148  486d03ea     pea.l    $3ea(a5)                            
014c  a9f1         _UnloadSeg                                   ; trap $a9f1
014e  4efa0040     jmp      $190(pc)                            ; pc -> 0190
0152  4ead036a     jsr      $36a(a5)                            ; -> CODE6:00ae (jt 105)
0156  486d036a     pea.l    $36a(a5)                            
015a  a9f1         _UnloadSeg                                   ; trap $a9f1
015c  4efa0032     jmp      $190(pc)                            ; pc -> 0190
0160  4efa002e     jmp      $190(pc)                            ; pc -> 0190
0164  0c400001     cmpi.w   #1, d0                              
0168  6700ff4a     beq.w    $b4                                 
016c  0c400003     cmpi.w   #3, d0                              
0170  67ac         beq.b    $11e                                
0172  0c400004     cmpi.w   #4, d0                              
0176  67a6         beq.b    $11e                                
0178  0c400005     cmpi.w   #5, d0                              
017c  67a0         beq.b    $11e                                
017e  0c400006     cmpi.w   #6, d0                              
0182  679a         beq.b    $11e                                
0184  0c400007     cmpi.w   #7, d0                              
0188  6794         beq.b    $11e                                
018a  0c400009     cmpi.w   #9, d0                              
018e  67c2         beq.b    $152                                
0190  4efa0536     jmp      $6c8(pc)                            ; pc -> 06c8
0194  4227         clr.b    -(a7)                               
0196  302efff0     move.w   -16(a6), d0                         
019a  5340         subq.w   #1, d0                              
019c  3f00         move.w   d0, -(a7)                           
019e  a9c2         _SysEdit                                     ; trap $a9c2
01a0  101f         move.b   (a7)+, d0                           
01a2  4efa0524     jmp      $6c8(pc)                            ; pc -> 06c8
01a6  302efff0     move.w   -16(a6), d0                         
01aa  4efa0044     jmp      $1f0(pc)                            ; pc -> 01f0
01ae  1b7c00ffebd9 move.b   #255, -$1427(a5)                    
01b4  2f2dea0c     move.l   -$15f4(a5), -(a7)                   
01b8  3f3c0001     move.w   #1, -(a7)                           
01bc  a93a         _DisableItem                                 ; trap $a93a
01be  2f2dea0c     move.l   -$15f4(a5), -(a7)                   
01c2  3f3c0002     move.w   #2, -(a7)                           
01c6  a939         _EnableItem                                  ; trap $a939
01c8  4efa0032     jmp      $1fc(pc)                            ; pc -> 01fc
01cc  2f2dea0c     move.l   -$15f4(a5), -(a7)                   
01d0  3f3c0002     move.w   #2, -(a7)                           
01d4  a93a         _DisableItem                                 ; trap $a93a
01d6  2f2dea0c     move.l   -$15f4(a5), -(a7)                   
01da  3f3c0001     move.w   #1, -(a7)                           
01de  a939         _EnableItem                                  ; trap $a939
01e0  422debd9     clr.b    -$1427(a5)                          
01e4  4efa0016     jmp      $1fc(pc)                            ; pc -> 01fc
01e8  4efa0012     jmp      $1fc(pc)                            ; pc -> 01fc
01ec  4efa000e     jmp      $1fc(pc)                            ; pc -> 01fc
01f0  0c400001     cmpi.w   #1, d0                              
01f4  67b8         beq.b    $1ae                                
01f6  0c400002     cmpi.w   #2, d0                              
01fa  67d0         beq.b    $1cc                                
01fc  4efa04ca     jmp      $6c8(pc)                            ; pc -> 06c8
0200  302efff0     move.w   -16(a6), d0                         
0204  4efa0086     jmp      $28c(pc)                            ; pc -> 028c
0208  202efff8     move.l   -8(a6), d0                          
020c  4ead0392     jsr      $392(a5)                            ; -> CODE8:0000 (jt 110)
0210  486d0392     pea.l    $392(a5)                            
0214  a9f1         _UnloadSeg                                   ; trap $a9f1
0216  4efa009a     jmp      $2b2(pc)                            ; pc -> 02b2
021a  202efff8     move.l   -8(a6), d0                          
021e  4ead039a     jsr      $39a(a5)                            ; -> CODE8:03f0 (jt 111)
0222  486d039a     pea.l    $39a(a5)                            
0226  a9f1         _UnloadSeg                                   ; trap $a9f1
0228  4efa0088     jmp      $2b2(pc)                            ; pc -> 02b2
022c  4ead033a     jsr      $33a(a5)                            ; -> CODE4:0156 (jt 99)
0230  486d033a     pea.l    $33a(a5)                            
0234  a9f1         _UnloadSeg                                   ; trap $a9f1
0236  203c00800000 move.l   #8388608, d0                        
023c  a14d         _PurgeMem                                    ; trap $a14d
023e  203c00800000 move.l   #8388608, d0                        
0244  a04c         _CompactMem                                  ; trap $a04c
0246  4efa006a     jmp      $2b2(pc)                            ; pc -> 02b2
024a  202efff8     move.l   -8(a6), d0                          
024e  4ead0332     jsr      $332(a5)                            ; -> CODE4:044c (jt 98)
0252  486d0332     pea.l    $332(a5)                            
0256  a9f1         _UnloadSeg                                   ; trap $a9f1
0258  4efa0058     jmp      $2b2(pc)                            ; pc -> 02b2
025c  206efff8     movea.l  -8(a6), a0                          
0260  d1fc000005c4 adda.l   #1476, a0                           
0266  2008         move.l   a0, d0                              
0268  4ead03fa     jsr      $3fa(a5)                            ; -> CODE11:0000 (jt 123)
026c  486d03fa     pea.l    $3fa(a5)                            
0270  a9f1         _UnloadSeg                                   ; trap $a9f1
0272  4efa003e     jmp      $2b2(pc)                            ; pc -> 02b2
0276  4ead0402     jsr      $402(a5)                            ; -> CODE11:0378 (jt 124)
027a  486d0402     pea.l    $402(a5)                            
027e  a9f1         _UnloadSeg                                   ; trap $a9f1
0280  4efa0030     jmp      $2b2(pc)                            ; pc -> 02b2
0284  4efa002c     jmp      $2b2(pc)                            ; pc -> 02b2
0288  4efa0028     jmp      $2b2(pc)                            ; pc -> 02b2
028c  0c400001     cmpi.w   #1, d0                              
0290  6700ff76     beq.w    $208                                
0294  0c400002     cmpi.w   #2, d0                              
0298  6780         beq.b    $21a                                
029a  0c400003     cmpi.w   #3, d0                              
029e  678c         beq.b    $22c                                
02a0  0c400004     cmpi.w   #4, d0                              
02a4  67a4         beq.b    $24a                                
02a6  0c400006     cmpi.w   #6, d0                              
02aa  67b0         beq.b    $25c                                
02ac  0c400007     cmpi.w   #7, d0                              
02b0  67c4         beq.b    $276                                
02b2  4efa0414     jmp      $6c8(pc)                            ; pc -> 06c8
02b6  302efff0     move.w   -16(a6), d0                         
02ba  4efa0112     jmp      $3ce(pc)                            ; pc -> 03ce
02be  4ead0322     jsr      $322(a5)                            ; -> CODE4:003c (jt 96)
02c2  486d0322     pea.l    $322(a5)                            
02c6  a9f1         _UnloadSeg                                   ; trap $a9f1
02c8  4efa0130     jmp      $3fa(pc)                            ; pc -> 03fa
02cc  4a2debd7     tst.b    -$1429(a5)                          
02d0  57c0         seq.b    d0                                  
02d2  1b40ebd7     move.b   d0, -$1429(a5)                      
02d6  2f2dea14     move.l   -$15ec(a5), -(a7)                   
02da  3f3c0002     move.w   #2, -(a7)                           
02de  1f2debd7     move.b   -$1429(a5), -(a7)                   
02e2  a945         _CheckItem                                   ; trap $a945
02e4  4efa0114     jmp      $3fa(pc)                            ; pc -> 03fa
02e8  1b7c00ffebd8 move.b   #255, -$1428(a5)                    
02ee  2f2dea14     move.l   -$15ec(a5), -(a7)                   
02f2  3f3c0004     move.w   #4, -(a7)                           
02f6  a93a         _DisableItem                                 ; trap $a93a
02f8  2f2dea14     move.l   -$15ec(a5), -(a7)                   
02fc  3f3c0005     move.w   #5, -(a7)                           
0300  a939         _EnableItem                                  ; trap $a939
0302  4a2deb71     tst.b    -$148f(a5)                          
0306  6700000a     beq.w    $312                                
030a  202efff8     move.l   -8(a6), d0                          
030e  4ead012a     jsr      $12a(a5)                            ; -> CODE1:2f72 (jt 33)
0312  4a2deb71     tst.b    -$148f(a5)                          
0316  6604         bne.b    $31c                                
0318  4a2deb70     tst.b    -$1490(a5)                          
031c  66000024     bne.w    $342                                
0320  2f2deb8a     move.l   -$1476(a5), -(a7)                   
0324  a873         _SetPort                                     ; trap $a873
0326  486effe6     pea.l    -26(a6)                             
032a  4267         clr.w    -(a7)                               
032c  4267         clr.w    -(a7)                               
032e  3f3c01fe     move.w   #510, -(a7)                         
0332  3f3c0045     move.w   #69, -(a7)                          
0336  a8a7         _SetRect                                     ; trap $a8a7
0338  486effe6     pea.l    -26(a6)                             
033c  486deb30     pea.l    -$14d0(a5)                          
0340  a8a5         _FillRect                                    ; trap $a8a5
0342  4efa00b6     jmp      $3fa(pc)                            ; pc -> 03fa
0346  422debd8     clr.b    -$1428(a5)                          
034a  2f2dea14     move.l   -$15ec(a5), -(a7)                   
034e  3f3c0005     move.w   #5, -(a7)                           
0352  a93a         _DisableItem                                 ; trap $a93a
0354  2f2dea14     move.l   -$15ec(a5), -(a7)                   
0358  3f3c0004     move.w   #4, -(a7)                           
035c  a939         _EnableItem                                  ; trap $a939
035e  202efff8     move.l   -8(a6), d0                          
0362  4ead012a     jsr      $12a(a5)                            ; -> CODE1:2f72 (jt 33)
0366  4a2deb71     tst.b    -$148f(a5)                          
036a  6700000a     beq.w    $376                                
036e  202efff8     move.l   -8(a6), d0                          
0372  4ead012a     jsr      $12a(a5)                            ; -> CODE1:2f72 (jt 33)
0376  4a2deb71     tst.b    -$148f(a5)                          
037a  6604         bne.b    $380                                
037c  4a2deb70     tst.b    -$1490(a5)                          
0380  66000024     bne.w    $3a6                                
0384  2f2deb8a     move.l   -$1476(a5), -(a7)                   
0388  a873         _SetPort                                     ; trap $a873
038a  486effe6     pea.l    -26(a6)                             
038e  4267         clr.w    -(a7)                               
0390  4267         clr.w    -(a7)                               
0392  3f3c01fe     move.w   #510, -(a7)                         
0396  3f3c0045     move.w   #69, -(a7)                          
039a  a8a7         _SetRect                                     ; trap $a8a7
039c  486effe6     pea.l    -26(a6)                             
03a0  486deb20     pea.l    -$14e0(a5)                          
03a4  a8a5         _FillRect                                    ; trap $a8a5
03a6  4efa0052     jmp      $3fa(pc)                            ; pc -> 03fa
03aa  4ead034a     jsr      $34a(a5)                            ; -> CODE5:0000 (jt 101)
03ae  486d034a     pea.l    $34a(a5)                            
03b2  a9f1         _UnloadSeg                                   ; trap $a9f1
03b4  4efa0044     jmp      $3fa(pc)                            ; pc -> 03fa
03b8  202efff8     move.l   -8(a6), d0                          
03bc  4ead0352     jsr      $352(a5)                            ; -> CODE5:01e0 (jt 102)
03c0  486d0352     pea.l    $352(a5)                            
03c4  a9f1         _UnloadSeg                                   ; trap $a9f1
03c6  4efa0032     jmp      $3fa(pc)                            ; pc -> 03fa
03ca  4efa002e     jmp      $3fa(pc)                            ; pc -> 03fa
03ce  0c400001     cmpi.w   #1, d0                              
03d2  6700feea     beq.w    $2be                                
03d6  0c400002     cmpi.w   #2, d0                              
03da  6700fef0     beq.w    $2cc                                
03de  0c400004     cmpi.w   #4, d0                              
03e2  6700ff04     beq.w    $2e8                                
03e6  0c400005     cmpi.w   #5, d0                              
03ea  6700ff5a     beq.w    $346                                
03ee  0c400007     cmpi.w   #7, d0                              
03f2  67b6         beq.b    $3aa                                
03f4  0c400008     cmpi.w   #8, d0                              
03f8  67be         beq.b    $3b8                                
03fa  4efa02cc     jmp      $6c8(pc)                            ; pc -> 06c8
03fe  302efff0     move.w   -16(a6), d0                         
0402  4efa0180     jmp      $584(pc)                            ; pc -> 0584
0406  0c2d0005ebdc cmpi.b   #5, -$1424(a5)                      
040c  6f000024     ble.w    $432                                
0410  42a7         clr.l    -(a7)                               
0412  a975         _TickCount                                   ; trap $a975
0414  201f         move.l   (a7)+, d0                           
0416  223c0000001e move.l   #30, d1                             
041c  c141         exg.l    d0, d1                              
041e  4ead01c2     jsr      $1c2(a5)                            ; -> CODE1:0178 (jt 52)
0422  5280         addq.l   #1, d0                              
0424  2200         move.l   d0, d1                              
0426  202efff8     move.l   -8(a6), d0                          
042a  4ead03d2     jsr      $3d2(a5)                            ; -> CODE9:0000 (jt 118)
042e  4efa0020     jmp      $450(pc)                            ; pc -> 0450
0432  42a7         clr.l    -(a7)                               
0434  a975         _TickCount                                   ; trap $a975
0436  201f         move.l   (a7)+, d0                           
0438  223c00000019 move.l   #25, d1                             
043e  c141         exg.l    d0, d1                              
0440  4ead01c2     jsr      $1c2(a5)                            ; -> CODE1:0178 (jt 52)
0444  5280         addq.l   #1, d0                              
0446  2200         move.l   d0, d1                              
0448  202efff8     move.l   -8(a6), d0                          
044c  4ead03d2     jsr      $3d2(a5)                            ; -> CODE9:0000 (jt 118)
0450  486d03d2     pea.l    $3d2(a5)                            
0454  a9f1         _UnloadSeg                                   ; trap $a9f1
0456  203c00800000 move.l   #8388608, d0                        
045c  a14d         _PurgeMem                                    ; trap $a14d
045e  203c00800000 move.l   #8388608, d0                        
0464  a04c         _CompactMem                                  ; trap $a04c
0466  4efa0182     jmp      $5ea(pc)                            ; pc -> 05ea
046a  206efff8     movea.l  -8(a6), a0                          
046e  d1fc000004bc adda.l   #1212, a0                           
0474  2008         move.l   a0, d0                              
0476  223c000000ff move.l   #255, d1                            
047c  4282         clr.l    d2                                  
047e  4ead03a2     jsr      $3a2(a5)                            ; -> CODE9:0246 (jt 112)
0482  486d03a2     pea.l    $3a2(a5)                            
0486  a9f1         _UnloadSeg                                   ; trap $a9f1
0488  4efa0160     jmp      $5ea(pc)                            ; pc -> 05ea
048c  322efff0     move.w   -16(a6), d1                         
0490  5e41         addq.w   #7, d1                              
0492  48c1         ext.l    d1                                  
0494  202efff8     move.l   -8(a6), d0                          
0498  4ead03aa     jsr      $3aa(a5)                            ; -> CODE9:05de (jt 113)
049c  1d40ffee     move.b   d0, -18(a6)                         
04a0  486d03aa     pea.l    $3aa(a5)                            
04a4  a9f1         _UnloadSeg                                   ; trap $a9f1
04a6  4a2effee     tst.b    -18(a6)                             
04aa  6f0000be     ble.w    $56a                                
04ae  203c00800000 move.l   #8388608, d0                        
04b4  a14d         _PurgeMem                                    ; trap $a14d
04b6  203c00800000 move.l   #8388608, d0                        
04bc  a04c         _CompactMem                                  ; trap $a04c
04be  2f2deb86     move.l   -$147a(a5), -(a7)                   
04c2  a91f         _SelectWindow                                ; trap $a91f
04c4  2f2deb8e     move.l   -$1472(a5), -(a7)                   
04c8  a91f         _SelectWindow                                ; trap $a91f
04ca  2f2deb86     move.l   -$147a(a5), -(a7)                   
04ce  a922         _BeginUpdate                                 ; trap $a922
04d0  202deb86     move.l   -$147a(a5), d0                      
04d4  222efff8     move.l   -8(a6), d1                          
04d8  4ead03f2     jsr      $3f2(a5)                            ; -> CODE10:0414 (jt 122)
04dc  2f2deb86     move.l   -$147a(a5), -(a7)                   
04e0  a923         _EndUpdate                                   ; trap $a923
04e2  202deb8e     move.l   -$1472(a5), d0                      
04e6  222efff8     move.l   -8(a6), d1                          
04ea  4ead03f2     jsr      $3f2(a5)                            ; -> CODE10:0414 (jt 122)
04ee  2f2deb72     move.l   -$148e(a5), -(a7)                   
04f2  a922         _BeginUpdate                                 ; trap $a922
04f4  202deb72     move.l   -$148e(a5), d0                      
04f8  222efff8     move.l   -8(a6), d1                          
04fc  4ead03f2     jsr      $3f2(a5)                            ; -> CODE10:0414 (jt 122)
0500  2f2deb72     move.l   -$148e(a5), -(a7)                   
0504  a923         _EndUpdate                                   ; trap $a923
0506  2f2deb82     move.l   -$147e(a5), -(a7)                   
050a  a922         _BeginUpdate                                 ; trap $a922
050c  202deb82     move.l   -$147e(a5), d0                      
0510  222efff8     move.l   -8(a6), d1                          
0514  4ead03f2     jsr      $3f2(a5)                            ; -> CODE10:0414 (jt 122)
0518  2f2deb82     move.l   -$147e(a5), -(a7)                   
051c  a923         _EndUpdate                                   ; trap $a923
051e  486d03f2     pea.l    $3f2(a5)                            
0522  a9f1         _UnloadSeg                                   ; trap $a9f1
0524  1b7c00ffeb70 move.b   #255, -$1490(a5)                    
052a  422deb71     clr.b    -$148f(a5)                          
052e  203c00800000 move.l   #8388608, d0                        
0534  a14d         _PurgeMem                                    ; trap $a14d
0536  203c00800000 move.l   #8388608, d0                        
053c  a04c         _CompactMem                                  ; trap $a04c
053e  342efff0     move.w   -16(a6), d2                         
0542  5e42         addq.w   #7, d2                              
0544  48c2         ext.l    d2                                  
0546  122effee     move.b   -18(a6), d1                         
054a  4881         ext.w    d1                                  
054c  48c1         ext.l    d1                                  
054e  202efff8     move.l   -8(a6), d0                          
0552  4ead03ca     jsr      $3ca(a5)                            ; -> CODE9:1250 (jt 117)
0556  486d03ca     pea.l    $3ca(a5)                            
055a  a9f1         _UnloadSeg                                   ; trap $a9f1
055c  202deb86     move.l   -$147a(a5), d0                      
0560  4ead03f2     jsr      $3f2(a5)                            ; -> CODE10:0414 (jt 122)
0564  486d03f2     pea.l    $3f2(a5)                            
0568  a9f1         _UnloadSeg                                   ; trap $a9f1
056a  4efa007e     jmp      $5ea(pc)                            ; pc -> 05ea
056e  202efff8     move.l   -8(a6), d0                          
0572  4ead03ba     jsr      $3ba(a5)                            ; -> CODE9:1784 (jt 115)
0576  486d03ba     pea.l    $3ba(a5)                            
057a  a9f1         _UnloadSeg                                   ; trap $a9f1
057c  4efa006c     jmp      $5ea(pc)                            ; pc -> 05ea
0580  4efa0068     jmp      $5ea(pc)                            ; pc -> 05ea
0584  0c400001     cmpi.w   #1, d0                              
0588  6700fe7c     beq.w    $406                                
058c  0c400002     cmpi.w   #2, d0                              
0590  6700fed8     beq.w    $46a                                
0594  0c400004     cmpi.w   #4, d0                              
0598  6700fef2     beq.w    $48c                                
059c  0c400005     cmpi.w   #5, d0                              
05a0  6700feea     beq.w    $48c                                
05a4  0c400006     cmpi.w   #6, d0                              
05a8  6700fee2     beq.w    $48c                                
05ac  0c400007     cmpi.w   #7, d0                              
05b0  6700feda     beq.w    $48c                                
05b4  0c400008     cmpi.w   #8, d0                              
05b8  6700fed2     beq.w    $48c                                
05bc  0c400009     cmpi.w   #9, d0                              
05c0  6700feca     beq.w    $48c                                
05c4  0c40000a     cmpi.w   #10, d0                             
05c8  6700fec2     beq.w    $48c                                
05cc  0c40000b     cmpi.w   #11, d0                             
05d0  6700feba     beq.w    $48c                                
05d4  0c40000c     cmpi.w   #12, d0                             
05d8  6700feb2     beq.w    $48c                                
05dc  0c40000d     cmpi.w   #13, d0                             
05e0  6700feaa     beq.w    $48c                                
05e4  0c40000f     cmpi.w   #15, d0                             
05e8  6784         beq.b    $56e                                
05ea  4efa00dc     jmp      $6c8(pc)                            ; pc -> 06c8
05ee  302efff0     move.w   -16(a6), d0                         
05f2  4efa006e     jmp      $662(pc)                            ; pc -> 0662
05f6  103c000b     move.b   #11, d0                             
05fa  902debdb     sub.b    -$1425(a5), d0                      
05fe  1b40ebdb     move.b   d0, -$1425(a5)                      
0602  4a2debd6     tst.b    -$142a(a5)                          
0606  57c0         seq.b    d0                                  
0608  1b40ebd6     move.b   d0, -$142a(a5)                      
060c  2f2dea1c     move.l   -$15e4(a5), -(a7)                   
0610  3f3c0001     move.w   #1, -(a7)                           
0614  1f2debd6     move.b   -$142a(a5), -(a7)                   
0618  a945         _CheckItem                                   ; trap $a945
061a  4efa0064     jmp      $680(pc)                            ; pc -> 0680
061e  4ead032a     jsr      $32a(a5)                            ; -> CODE4:0332 (jt 97)
0622  486d032a     pea.l    $32a(a5)                            
0626  a9f1         _UnloadSeg                                   ; trap $a9f1
0628  4efa0056     jmp      $680(pc)                            ; pc -> 0680
062c  4ead0342     jsr      $342(a5)                            ; -> CODE4:03cc (jt 100)
0630  486d0342     pea.l    $342(a5)                            
0634  a9f1         _UnloadSeg                                   ; trap $a9f1
0636  4efa0048     jmp      $680(pc)                            ; pc -> 0680
063a  4ead03da     jsr      $3da(a5)                            ; -> CODE9:03f0 (jt 119)
063e  486d03da     pea.l    $3da(a5)                            
0642  a9f1         _UnloadSeg                                   ; trap $a9f1
0644  4efa003a     jmp      $680(pc)                            ; pc -> 0680
0648  202efff8     move.l   -8(a6), d0                          
064c  4ead03c2     jsr      $3c2(a5)                            ; -> CODE9:18ea (jt 116)
0650  486d03c2     pea.l    $3c2(a5)                            
0654  a9f1         _UnloadSeg                                   ; trap $a9f1
0656  4efa0028     jmp      $680(pc)                            ; pc -> 0680
065a  4efa0024     jmp      $680(pc)                            ; pc -> 0680
065e  4efa0020     jmp      $680(pc)                            ; pc -> 0680
0662  0c400001     cmpi.w   #1, d0                              
0666  678e         beq.b    $5f6                                
0668  0c400002     cmpi.w   #2, d0                              
066c  67b0         beq.b    $61e                                
066e  0c400003     cmpi.w   #3, d0                              
0672  67b8         beq.b    $62c                                
0674  0c400004     cmpi.w   #4, d0                              
0678  67c0         beq.b    $63a                                
067a  0c400005     cmpi.w   #5, d0                              
067e  67c8         beq.b    $648                                
0680  4efa0046     jmp      $6c8(pc)                            ; pc -> 06c8
0684  4efa0042     jmp      $6c8(pc)                            ; pc -> 06c8
0688  0c4000c8     cmpi.w   #200, d0                            
068c  6700f9d0     beq.w    $5e                                 
0690  0c4000c9     cmpi.w   #201, d0                            
0694  6700fa16     beq.w    $ac                                 
0698  0c4000ca     cmpi.w   #202, d0                            
069c  6700faf6     beq.w    $194                                
06a0  0c4000cb     cmpi.w   #203, d0                            
06a4  6700fb00     beq.w    $1a6                                
06a8  0c4000cc     cmpi.w   #204, d0                            
06ac  6700fb52     beq.w    $200                                
06b0  0c4000cd     cmpi.w   #205, d0                            
06b4  6700fc00     beq.w    $2b6                                
06b8  0c4000ce     cmpi.w   #206, d0                            
06bc  6700fd40     beq.w    $3fe                                
06c0  0c4000cf     cmpi.w   #207, d0                            
06c4  6700ff28     beq.w    $5ee                                
06c8  4267         clr.w    -(a7)                               
06ca  a938         _HiliteMenu                                  ; trap $a938
06cc  4e5e         unlk     a6                                  
06ce  588f         addq.l   #4, a7                              
06d0  4e75         rts                                          
