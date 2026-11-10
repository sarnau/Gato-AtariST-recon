
; ---- CODE13:0000 ----
0000  42a7         clr.l    -(a7)                               
0002  4e56fff0     link.w   a6, #65520                          
0006  48ee0007fff0 movem.l  d0-d2, -16(a6)                      
000c  206efff0     movea.l  -16(a6), a0                         
0010  b1edeb72     cmpa.l   -$148e(a5), a0                      
0014  66000010     bne.w    $26                                 
0018  202efff4     move.l   -12(a6), d0                         
001c  4ead0392     jsr      $392(a5)                            ; -> CODE8:0000 (jt 110)
0020  486d0392     pea.l    $392(a5)                            
0024  a9f1         _UnloadSeg                                   ; trap $a9f1
0026  206efff0     movea.l  -16(a6), a0                         
002a  b1edeb76     cmpa.l   -$148a(a5), a0                      
002e  66000018     bne.w    $48                                 
0032  1b7c00ffeb70 move.b   #255, -$1490(a5)                    
0038  422deb71     clr.b    -$148f(a5)                          
003c  2f2deb86     move.l   -$147a(a5), -(a7)                   
0040  a91f         _SelectWindow                                ; trap $a91f
0042  2f2deb8e     move.l   -$1472(a5), -(a7)                   
0046  a91f         _SelectWindow                                ; trap $a91f
0048  206efff0     movea.l  -16(a6), a0                         
004c  b1edeb7a     cmpa.l   -$1486(a5), a0                      
0050  66000010     bne.w    $62                                 
0054  202efff4     move.l   -12(a6), d0                         
0058  4ead039a     jsr      $39a(a5)                            ; -> CODE8:03f0 (jt 111)
005c  486d039a     pea.l    $39a(a5)                            
0060  a9f1         _UnloadSeg                                   ; trap $a9f1
0062  206efff0     movea.l  -16(a6), a0                         
0066  b1edeb7e     cmpa.l   -$1482(a5), a0                      
006a  6614         bne.b    $80                                 
006c  206efff4     movea.l  -12(a6), a0                         
0070  0ca8000005dc cmpi.l   #1500, 932(a0)                      
0078  6c06         bge.b    $80                                 
007a  103c0001     move.b   #1, d0                              
007e  6002         bra.b    $82                                 
0080  4200         clr.b    d0                                  
0082  4a00         tst.b    d0                                  
0084  67000010     beq.w    $96                                 
0088  422deb71     clr.b    -$148f(a5)                          
008c  422deb70     clr.b    -$1490(a5)                          
0090  2f2deb8a     move.l   -$1476(a5), -(a7)                   
0094  a91f         _SelectWindow                                ; trap $a91f
0096  206efff0     movea.l  -16(a6), a0                         
009a  b1edeb8a     cmpa.l   -$1476(a5), a0                      
009e  6600000e     bne.w    $ae                                 
00a2  2f2deb7e     move.l   -$1482(a5), -(a7)                   
00a6  a91f         _SelectWindow                                ; trap $a91f
00a8  1b7c00ffeb71 move.b   #255, -$148f(a5)                    
00ae  206efff0     movea.l  -16(a6), a0                         
00b2  b1edeb86     cmpa.l   -$147a(a5), a0                      
00b6  6600001e     bne.w    $d6                                 
00ba  422deb70     clr.b    -$1490(a5)                          
00be  1b7c00ffeb71 move.b   #255, -$148f(a5)                    
00c4  2f2deb76     move.l   -$148a(a5), -(a7)                   
00c8  a91f         _SelectWindow                                ; trap $a91f
00ca  2f2deb7a     move.l   -$1486(a5), -(a7)                   
00ce  a91f         _SelectWindow                                ; trap $a91f
00d0  2f2deb7e     move.l   -$1482(a5), -(a7)                   
00d4  a91f         _SelectWindow                                ; trap $a91f
00d6  206efff0     movea.l  -16(a6), a0                         
00da  b1edeb8e     cmpa.l   -$1472(a5), a0                      
00de  6600001e     bne.w    $fe                                 
00e2  206efff8     movea.l  -8(a6), a0                          
00e6  d1fc0000000a adda.l   #10, a0                             
00ec  226efff4     movea.l  -12(a6), a1                         
00f0  d3fc000000f2 adda.l   #242, a1                            
00f6  2009         move.l   a1, d0                              
00f8  2208         move.l   a0, d1                              
00fa  4eba0606     jsr      $702(pc)                            ; pc -> 0702
00fe  206efff0     movea.l  -16(a6), a0                         
0102  b1edeb82     cmpa.l   -$147e(a5), a0                      
0106  66000016     bne.w    $11e                                
010a  206efff8     movea.l  -8(a6), a0                          
010e  d1fc0000000a adda.l   #10, a0                             
0114  202efff4     move.l   -12(a6), d0                         
0118  2208         move.l   a0, d1                              
011a  4eba0008     jsr      $124(pc)                            ; pc -> 0124
011e  4e5e         unlk     a6                                  
0120  588f         addq.l   #4, a7                              
0122  4e75         rts                                          

; ---- CODE13:0124 ----
0124  42a7         clr.l    -(a7)                               
0126  4e56ffec     link.w   a6, #65516                          
012a  48ee0003fff4 movem.l  d0-d1, -12(a6)                      
0130  2f2efff8     move.l   -8(a6), -(a7)                       
0134  a871         _GlobalToLocal                               ; trap $a871
0136  2d7cffffffff move.l   #4294967295, -20(a6)                
013e  42aefff0     clr.l    -16(a6)                             
0142  0cae00000005 cmpi.l   #5, -16(a6)                         
014a  6c00003e     bge.w    $18a                                
014e  4efa0010     jmp      $160(pc)                            ; pc -> 0160
0152  52aefff0     addq.l   #1, -16(a6)                         
0156  202efff0     move.l   -16(a6), d0                         
015a  5380         subq.l   #1, d0                              
015c  4efaffe4     jmp      $142(pc)                            ; pc -> 0142
0160  4227         clr.b    -(a7)                               
0162  206efff8     movea.l  -8(a6), a0                          
0166  2f10         move.l   (a0), -(a7)                         
0168  41edea68     lea.l    -$1598(a5), a0                      
016c  202efff0     move.l   -16(a6), d0                         
0170  e788         lsl.l    #3, d0                              
0172  d1c0         adda.l   d0, a0                              
0174  2f08         move.l   a0, -(a7)                           
0176  a8ad         _PtInRect                                    ; trap $a8ad
0178  101f         move.b   (a7)+, d0                           
017a  4a00         tst.b    d0                                  
017c  67000008     beq.w    $186                                
0180  2d6efff0ffec move.l   -16(a6), -20(a6)                    
0186  4efaffca     jmp      $152(pc)                            ; pc -> 0152
018a  202effec     move.l   -20(a6), d0                         
018e  4efa0076     jmp      $206(pc)                            ; pc -> 0206
0192  206efff4     movea.l  -12(a6), a0                         
0196  d1fc000000f2 adda.l   #242, a0                            
019c  2008         move.l   a0, d0                              
019e  222efff8     move.l   -8(a6), d1                          
01a2  4eba0090     jsr      $234(pc)                            ; pc -> 0234
01a6  4efa0086     jmp      $22e(pc)                            ; pc -> 022e
01aa  206efff4     movea.l  -12(a6), a0                         
01ae  d1fc00000410 adda.l   #1040, a0                           
01b4  2008         move.l   a0, d0                              
01b6  222efff8     move.l   -8(a6), d1                          
01ba  4eba0912     jsr      $ace(pc)                            ; pc -> 0ace
01be  4efa006e     jmp      $22e(pc)                            ; pc -> 022e
01c2  206efff4     movea.l  -12(a6), a0                         
01c6  d1fc000000f2 adda.l   #242, a0                            
01cc  2008         move.l   a0, d0                              
01ce  222efff8     move.l   -8(a6), d1                          
01d2  4eba078c     jsr      $960(pc)                            ; pc -> 0960
01d6  4efa0056     jmp      $22e(pc)                            ; pc -> 022e
01da  202efff4     move.l   -12(a6), d0                         
01de  222efff8     move.l   -8(a6), d1                          
01e2  4eba02b8     jsr      $49c(pc)                            ; pc -> 049c
01e6  4efa0046     jmp      $22e(pc)                            ; pc -> 022e
01ea  206efff4     movea.l  -12(a6), a0                         
01ee  d1fc000000f2 adda.l   #242, a0                            
01f4  2008         move.l   a0, d0                              
01f6  222efff8     move.l   -8(a6), d1                          
01fa  4eba03b8     jsr      $5b4(pc)                            ; pc -> 05b4
01fe  4efa002e     jmp      $22e(pc)                            ; pc -> 022e
0202  4efa002a     jmp      $22e(pc)                            ; pc -> 022e
0206  0c8000000000 cmpi.l   #0, d0                              
020c  6784         beq.b    $192                                
020e  0c8000000001 cmpi.l   #1, d0                              
0214  6794         beq.b    $1aa                                
0216  0c8000000002 cmpi.l   #2, d0                              
021c  67a4         beq.b    $1c2                                
021e  0c8000000003 cmpi.l   #3, d0                              
0224  67b4         beq.b    $1da                                
0226  0c8000000004 cmpi.l   #4, d0                              
022c  67bc         beq.b    $1ea                                
022e  4e5e         unlk     a6                                  
0230  588f         addq.l   #4, a7                              
0232  4e75         rts                                          

; ---- CODE13:0234 ----
0234  42a7         clr.l    -(a7)                               
0236  4e56ffec     link.w   a6, #65516                          
023a  48ee0003fff4 movem.l  d0-d1, -12(a6)                      
0240  206efff4     movea.l  -12(a6), a0                         
0244  d1fc000000de adda.l   #222, a0                            
024a  2d48fff0     move.l   a0, -16(a6)                         
024e  4227         clr.b    -(a7)                               
0250  206efff8     movea.l  -8(a6), a0                          
0254  2f10         move.l   (a0), -(a7)                         
0256  206efff0     movea.l  -16(a6), a0                         
025a  d1fc000001ac adda.l   #428, a0                            
0260  2f08         move.l   a0, -(a7)                           
0262  a8ad         _PtInRect                                    ; trap $a8ad
0264  101f         move.b   (a7)+, d0                           
0266  4a00         tst.b    d0                                  
0268  670c         beq.b    $276                                
026a  4a2debe7     tst.b    -$1419(a5)                          
026e  6606         bne.b    $276                                
0270  103c0001     move.b   #1, d0                              
0274  6002         bra.b    $278                                
0276  4200         clr.b    d0                                  
0278  4a00         tst.b    d0                                  
027a  6700002e     beq.w    $2aa                                
027e  206efff0     movea.l  -16(a6), a0                         
0282  4a10         tst.b    (a0)                                
0284  206efff0     movea.l  -16(a6), a0                         
0288  57c0         seq.b    d0                                  
028a  1080         move.b   d0, (a0)                            
028c  206efff0     movea.l  -16(a6), a0                         
0290  d1fc000001ac adda.l   #428, a0                            
0296  2f08         move.l   a0, -(a7)                           
0298  a8ba         _InvertOval                                  ; trap $a8ba
029a  41fa09b2     lea.l    $c4e(pc), a0                        ; pc -> 0c4e
029e  2008         move.l   a0, d0                              
02a0  223c00000001 move.l   #1, d1                              
02a6  4ead00ca     jsr      $ca(a5)                             ; -> CODE1:026a (jt 21)
02aa  4227         clr.b    -(a7)                               
02ac  206efff8     movea.l  -8(a6), a0                          
02b0  2f10         move.l   (a0), -(a7)                         
02b2  206efff0     movea.l  -16(a6), a0                         
02b6  d1fc000001b4 adda.l   #436, a0                            
02bc  2f08         move.l   a0, -(a7)                           
02be  a8ad         _PtInRect                                    ; trap $a8ad
02c0  101f         move.b   (a7)+, d0                           
02c2  4a00         tst.b    d0                                  
02c4  670c         beq.b    $2d2                                
02c6  4a2debe6     tst.b    -$141a(a5)                          
02ca  6606         bne.b    $2d2                                
02cc  103c0001     move.b   #1, d0                              
02d0  6002         bra.b    $2d4                                
02d2  4200         clr.b    d0                                  
02d4  4a00         tst.b    d0                                  
02d6  67000032     beq.w    $30a                                
02da  206efff0     movea.l  -16(a6), a0                         
02de  4a280001     tst.b    1(a0)                               
02e2  206efff0     movea.l  -16(a6), a0                         
02e6  57c0         seq.b    d0                                  
02e8  11400001     move.b   d0, 1(a0)                           
02ec  206efff0     movea.l  -16(a6), a0                         
02f0  d1fc000001b4 adda.l   #436, a0                            
02f6  2f08         move.l   a0, -(a7)                           
02f8  a8ba         _InvertOval                                  ; trap $a8ba
02fa  41fa0952     lea.l    $c4e(pc), a0                        ; pc -> 0c4e
02fe  2008         move.l   a0, d0                              
0300  223c00000001 move.l   #1, d1                              
0306  4ead00ca     jsr      $ca(a5)                             ; -> CODE1:026a (jt 21)
030a  206efff4     movea.l  -12(a6), a0                         
030e  0ca800001770 cmpi.l   #6000, 690(a0)                      
0316  6c00017e     bge.w    $496                                
031a  422effee     clr.b    -18(a6)                             
031e  1d7c0001ffec move.b   #1, -20(a6)                         
0324  0c2e000bffec cmpi.b   #11, -20(a6)                        
032a  6c000056     bge.w    $382                                
032e  4efa0010     jmp      $340(pc)                            ; pc -> 0340
0332  522effec     addq.b   #1, -20(a6)                         
0336  102effec     move.b   -20(a6), d0                         
033a  5300         subq.b   #1, d0                              
033c  4efaffe6     jmp      $324(pc)                            ; pc -> 0324
0340  4227         clr.b    -(a7)                               
0342  206efff8     movea.l  -8(a6), a0                          
0346  2f10         move.l   (a0), -(a7)                         
0348  206efff0     movea.l  -16(a6), a0                         
034c  102effec     move.b   -20(a6), d0                         
0350  024000ff     andi.w   #255, d0                            
0354  02800000ffff andi.l   #65535, d0                          
035a  223c00000026 move.l   #38, d1                             
0360  4ead00fa     jsr      $fa(a5)                             ; -> CODE1:015e (jt 27)
0364  d1c1         adda.l   d1, a0                              
0366  d1fc00000020 adda.l   #32, a0                             
036c  2f08         move.l   a0, -(a7)                           
036e  a8ad         _PtInRect                                    ; trap $a8ad
0370  101f         move.b   (a7)+, d0                           
0372  4a00         tst.b    d0                                  
0374  67000008     beq.w    $37e                                
0378  1d6effecffee move.b   -20(a6), -18(a6)                    
037e  4efaffb2     jmp      $332(pc)                            ; pc -> 0332
0382  4a2effee     tst.b    -18(a6)                             
0386  6700010e     beq.w    $496                                
038a  206efff0     movea.l  -16(a6), a0                         
038e  102effee     move.b   -18(a6), d0                         
0392  024000ff     andi.w   #255, d0                            
0396  02800000ffff andi.l   #65535, d0                          
039c  223c00000026 move.l   #38, d1                             
03a2  4ead00fa     jsr      $fa(a5)                             ; -> CODE1:015e (jt 27)
03a6  d1c1         adda.l   d1, a0                              
03a8  4aa80014     tst.l    20(a0)                              
03ac  6e44         bgt.b    $3f2                                
03ae  206efff0     movea.l  -16(a6), a0                         
03b2  0c2800ff0001 cmpi.b   #255, 1(a0)                         
03b8  660e         bne.b    $3c8                                
03ba  0c2e0006ffee cmpi.b   #6, -18(a6)                         
03c0  6f06         ble.b    $3c8                                
03c2  103c0001     move.b   #1, d0                              
03c6  6002         bra.b    $3ca                                
03c8  4200         clr.b    d0                                  
03ca  4a00         tst.b    d0                                  
03cc  661c         bne.b    $3ea                                
03ce  226efff0     movea.l  -16(a6), a1                         
03d2  0c1100ff     cmpi.b   #255, (a1)                          
03d6  660e         bne.b    $3e6                                
03d8  0c2e0007ffee cmpi.b   #7, -18(a6)                         
03de  6c06         bge.b    $3e6                                
03e0  103c0001     move.b   #1, d0                              
03e4  6002         bra.b    $3e8                                
03e6  4200         clr.b    d0                                  
03e8  4a00         tst.b    d0                                  
03ea  6706         beq.b    $3f2                                
03ec  103c0001     move.b   #1, d0                              
03f0  6002         bra.b    $3f4                                
03f2  4200         clr.b    d0                                  
03f4  4a00         tst.b    d0                                  
03f6  6700009e     beq.w    $496                                
03fa  206efff0     movea.l  -16(a6), a0                         
03fe  102effee     move.b   -18(a6), d0                         
0402  024000ff     andi.w   #255, d0                            
0406  02800000ffff andi.l   #65535, d0                          
040c  223c00000026 move.l   #38, d1                             
0412  4ead00fa     jsr      $fa(a5)                             ; -> CODE1:015e (jt 27)
0416  d1c1         adda.l   d1, a0                              
0418  4a280007     tst.b    7(a0)                               
041c  6700004c     beq.w    $46a                                
0420  182effee     move.b   -18(a6), d4                         
0424  4884         ext.w    d4                                  
0426  48c4         ext.l    d4                                  
0428  206efff4     movea.l  -12(a6), a0                         
042c  36280392     move.w   914(a0), d3                         
0430  48c3         ext.l    d3                                  
0432  206efff4     movea.l  -12(a6), a0                         
0436  34280390     move.w   912(a0), d2                         
043a  48c2         ext.l    d2                                  
043c  206efff0     movea.l  -16(a6), a0                         
0440  102effee     move.b   -18(a6), d0                         
0444  024000ff     andi.w   #255, d0                            
0448  02800000ffff andi.l   #65535, d0                          
044e  223c00000026 move.l   #38, d1                             
0454  4ead00fa     jsr      $fa(a5)                             ; -> CODE1:015e (jt 27)
0458  d1c1         adda.l   d1, a0                              
045a  5c88         addq.l   #6, a0                              
045c  2008         move.l   a0, d0                              
045e  222efff4     move.l   -12(a6), d1                         
0462  4ead0142     jsr      $142(a5)                            ; -> CODE1:3332 (jt 36)
0466  4efa002e     jmp      $496(pc)                            ; pc -> 0496
046a  206efff0     movea.l  -16(a6), a0                         
046e  4aa80002     tst.l    2(a0)                               
0472  6f000022     ble.w    $496                                
0476  122effee     move.b   -18(a6), d1                         
047a  4881         ext.w    d1                                  
047c  48c1         ext.l    d1                                  
047e  202efff4     move.l   -12(a6), d0                         
0482  4ead0172     jsr      $172(a5)                            ; -> CODE1:1b74 (jt 42)
0486  41fa07d8     lea.l    $c60(pc), a0                        ; pc -> 0c60
048a  2008         move.l   a0, d0                              
048c  223c00000001 move.l   #1, d1                              
0492  4ead00ca     jsr      $ca(a5)                             ; -> CODE1:026a (jt 21)
0496  4e5e         unlk     a6                                  
0498  588f         addq.l   #4, a7                              
049a  4e75         rts                                          

; ---- CODE13:049c ----
049c  42a7         clr.l    -(a7)                               
049e  4e56ffe4     link.w   a6, #65508                          
04a2  48ee0003fff4 movem.l  d0-d1, -12(a6)                      
04a8  206efff4     movea.l  -12(a6), a0                         
04ac  d1fc00000406 adda.l   #1030, a0                           
04b2  2d48fff0     move.l   a0, -16(a6)                         
04b6  4227         clr.b    -(a7)                               
04b8  206efff8     movea.l  -8(a6), a0                          
04bc  2f10         move.l   (a0), -(a7)                         
04be  2f2efff0     move.l   -16(a6), -(a7)                      
04c2  a8ad         _PtInRect                                    ; trap $a8ad
04c4  101f         move.b   (a7)+, d0                           
04c6  4a00         tst.b    d0                                  
04c8  670c         beq.b    $4d6                                
04ca  4a2debe0     tst.b    -$1420(a5)                          
04ce  6606         bne.b    $4d6                                
04d0  103c0001     move.b   #1, d0                              
04d4  6002         bra.b    $4d8                                
04d6  4200         clr.b    d0                                  
04d8  4a00         tst.b    d0                                  
04da  67000028     beq.w    $504                                
04de  206efff0     movea.l  -16(a6), a0                         
04e2  4a280008     tst.b    8(a0)                               
04e6  206efff0     movea.l  -16(a6), a0                         
04ea  57c0         seq.b    d0                                  
04ec  11400008     move.b   d0, 8(a0)                           
04f0  202efff0     move.l   -16(a6), d0                         
04f4  4ead01e2     jsr      $1e2(a5)                            ; -> CODE1:1e86 (jt 56)
04f8  202efff4     move.l   -12(a6), d0                         
04fc  4ead012a     jsr      $12a(a5)                            ; -> CODE1:2f72 (jt 33)
0500  4efa00ac     jmp      $5ae(pc)                            ; pc -> 05ae
0504  42aeffec     clr.l    -20(a6)                             
0508  0cae00000004 cmpi.l   #4, -20(a6)                         
0510  6c00009c     bge.w    $5ae                                
0514  4efa0010     jmp      $526(pc)                            ; pc -> 0526
0518  52aeffec     addq.l   #1, -20(a6)                         
051c  202effec     move.l   -20(a6), d0                         
0520  5380         subq.l   #1, d0                              
0522  4efaffe4     jmp      $508(pc)                            ; pc -> 0508
0526  4227         clr.b    -(a7)                               
0528  206efff8     movea.l  -8(a6), a0                          
052c  2f10         move.l   (a0), -(a7)                         
052e  41edeb10     lea.l    -$14f0(a5), a0                      
0532  202effec     move.l   -20(a6), d0                         
0536  e588         lsl.l    #2, d0                              
0538  d1c0         adda.l   d0, a0                              
053a  2f10         move.l   (a0), -(a7)                         
053c  a8e8         _PtInRgn                                     ; trap $a8e8
053e  101f         move.b   (a7)+, d0                           
0540  4a00         tst.b    d0                                  
0542  6710         beq.b    $554                                
0544  206efff0     movea.l  -16(a6), a0                         
0548  10280009     move.b   9(a0), d0                           
054c  4880         ext.w    d0                                  
054e  48c0         ext.l    d0                                  
0550  b0aeffec     cmp.l    -20(a6), d0                         
0554  67000054     beq.w    $5aa                                
0558  206efff0     movea.l  -16(a6), a0                         
055c  116effef0009 move.b   -17(a6), 9(a0)                      
0562  202efff0     move.l   -16(a6), d0                         
0566  4ead011a     jsr      $11a(a5)                            ; -> CODE1:1cc6 (jt 31)
056a  4a2deb71     tst.b    -$148f(a5)                          
056e  6700000a     beq.w    $57a                                
0572  202efff4     move.l   -12(a6), d0                         
0576  4ead012a     jsr      $12a(a5)                            ; -> CODE1:2f72 (jt 33)
057a  4a2deb71     tst.b    -$148f(a5)                          
057e  6604         bne.b    $584                                
0580  4a2deb70     tst.b    -$1490(a5)                          
0584  66000024     bne.w    $5aa                                
0588  2f2deb8a     move.l   -$1476(a5), -(a7)                   
058c  a873         _SetPort                                     ; trap $a873
058e  486effe4     pea.l    -28(a6)                             
0592  4267         clr.w    -(a7)                               
0594  4267         clr.w    -(a7)                               
0596  3f3c01fe     move.w   #510, -(a7)                         
059a  3f3c0045     move.w   #69, -(a7)                          
059e  a8a7         _SetRect                                     ; trap $a8a7
05a0  486effe4     pea.l    -28(a6)                             
05a4  486deb30     pea.l    -$14d0(a5)                          
05a8  a8a5         _FillRect                                    ; trap $a8a5
05aa  4efaff6c     jmp      $518(pc)                            ; pc -> 0518
05ae  4e5e         unlk     a6                                  
05b0  588f         addq.l   #4, a7                              
05b2  4e75         rts                                          

; ---- CODE13:05b4 ----
05b4  42a7         clr.l    -(a7)                               
05b6  4e56fff0     link.w   a6, #65520                          
05ba  48ee0003fff4 movem.l  d0-d1, -12(a6)                      
05c0  206efff8     movea.l  -8(a6), a0                          
05c4  3010         move.w   (a0), d0                            
05c6  0440002f     subi.w   #47, d0                             
05ca  48c0         ext.l    d0                                  
05cc  81fc000c     divs.w   #12, d0                             
05d0  48c0         ext.l    d0                                  
05d2  2d40fff0     move.l   d0, -16(a6)                         
05d6  202efff0     move.l   -16(a6), d0                         
05da  4efa00f4     jmp      $6d0(pc)                            ; pc -> 06d0
05de  206efff4     movea.l  -12(a6), a0                         
05e2  102dfde4     move.b   -$21c(a5), d0                       
05e6  4880         ext.w    d0                                  
05e8  c1fc03e8     muls.w   #1000, d0                           
05ec  068000000064 addi.l   #100, d0                            
05f2  b0a802b2     cmp.l    690(a0), d0                         
05f6  6f08         ble.b    $600                                
05f8  206efff4     movea.l  -12(a6), a0                         
05fc  4aa80354     tst.l    852(a0)                             
0600  6f0c         ble.b    $60e                                
0602  4a2debeb     tst.b    -$1415(a5)                          
0606  6606         bne.b    $60e                                
0608  103c0001     move.b   #1, d0                              
060c  6002         bra.b    $610                                
060e  4200         clr.b    d0                                  
0610  4a00         tst.b    d0                                  
0612  67000048     beq.w    $65c                                
0616  206efff4     movea.l  -12(a6), a0                         
061a  117c000203b4 move.b   #2, 948(a0)                         
0620  206efff4     movea.l  -12(a6), a0                         
0624  0ca8000f4240 cmpi.l   #1000000, 820(a0)                   
062c  6c0c         bge.b    $63a                                
062e  4a2debea     tst.b    -$1416(a5)                          
0632  6606         bne.b    $63a                                
0634  103c0001     move.b   #1, d0                              
0638  6002         bra.b    $63c                                
063a  4200         clr.b    d0                                  
063c  4a00         tst.b    d0                                  
063e  6700001c     beq.w    $65c                                
0642  206efff4     movea.l  -12(a6), a0                         
0646  117c00ff03b6 move.b   #255, 950(a0)                       
064c  206efff4     movea.l  -12(a6), a0                         
0650  d1fc000003b6 adda.l   #950, a0                            
0656  2008         move.l   a0, d0                              
0658  4ead0102     jsr      $102(a5)                            ; -> CODE1:1ecc (jt 28)
065c  4efa008e     jmp      $6ec(pc)                            ; pc -> 06ec
0660  206efff4     movea.l  -12(a6), a0                         
0664  4aa80334     tst.l    820(a0)                             
0668  6f0c         ble.b    $676                                
066a  4a2debea     tst.b    -$1416(a5)                          
066e  6606         bne.b    $676                                
0670  103c0001     move.b   #1, d0                              
0674  6002         bra.b    $678                                
0676  4200         clr.b    d0                                  
0678  4a00         tst.b    d0                                  
067a  67000024     beq.w    $6a0                                
067e  206efff4     movea.l  -12(a6), a0                         
0682  422803b4     clr.b    948(a0)                             
0686  206efff4     movea.l  -12(a6), a0                         
068a  117c000103b6 move.b   #1, 950(a0)                         
0690  206efff4     movea.l  -12(a6), a0                         
0694  d1fc000003b6 adda.l   #950, a0                            
069a  2008         move.l   a0, d0                              
069c  4ead0102     jsr      $102(a5)                            ; -> CODE1:1ecc (jt 28)
06a0  4efa004a     jmp      $6ec(pc)                            ; pc -> 06ec
06a4  206efff4     movea.l  -12(a6), a0                         
06a8  117c000103b4 move.b   #1, 948(a0)                         
06ae  206efff4     movea.l  -12(a6), a0                         
06b2  117c000103b6 move.b   #1, 950(a0)                         
06b8  206efff4     movea.l  -12(a6), a0                         
06bc  d1fc000003b6 adda.l   #950, a0                            
06c2  2008         move.l   a0, d0                              
06c4  4ead0102     jsr      $102(a5)                            ; -> CODE1:1ecc (jt 28)
06c8  4efa0022     jmp      $6ec(pc)                            ; pc -> 06ec
06cc  4efa001e     jmp      $6ec(pc)                            ; pc -> 06ec
06d0  0c8000000002 cmpi.l   #2, d0                              
06d6  6700ff06     beq.w    $5de                                
06da  0c8000000000 cmpi.l   #0, d0                              
06e0  6700ff7e     beq.w    $660                                
06e4  0c8000000001 cmpi.l   #1, d0                              
06ea  67b8         beq.b    $6a4                                
06ec  206efff4     movea.l  -12(a6), a0                         
06f0  d1fc00000394 adda.l   #916, a0                            
06f6  2008         move.l   a0, d0                              
06f8  4ead00da     jsr      $da(a5)                             ; -> CODE1:1f42 (jt 23)
06fc  4e5e         unlk     a6                                  
06fe  588f         addq.l   #4, a7                              
0700  4e75         rts                                          

; ---- CODE13:0702 ----
0702  42a7         clr.l    -(a7)                               
0704  4e56fff0     link.w   a6, #65520                          
0708  48ee0003fff4 movem.l  d0-d1, -12(a6)                      
070e  42aefff0     clr.l    -16(a6)                             
0712  defcfff8     adda.w   #65528, a7                          
0716  2d6efff4ffec move.l   -12(a6), -20(a6)                    
071c  2f2deb8e     move.l   -$1472(a5), -(a7)                   
0720  a873         _SetPort                                     ; trap $a873
0722  2f2efff8     move.l   -8(a6), -(a7)                       
0726  a871         _GlobalToLocal                               ; trap $a871
0728  2d7c00000001 move.l   #1, -24(a6)                         
0730  0cae00000006 cmpi.l   #6, -24(a6)                         
0738  6c000040     bge.w    $77a                                
073c  4efa0010     jmp      $74e(pc)                            ; pc -> 074e
0740  52aeffe8     addq.l   #1, -24(a6)                         
0744  202effe8     move.l   -24(a6), d0                         
0748  5380         subq.l   #1, d0                              
074a  4efaffe4     jmp      $730(pc)                            ; pc -> 0730
074e  4227         clr.b    -(a7)                               
0750  206efff8     movea.l  -8(a6), a0                          
0754  2f10         move.l   (a0), -(a7)                         
0756  206effec     movea.l  -20(a6), a0                         
075a  202effe8     move.l   -24(a6), d0                         
075e  e788         lsl.l    #3, d0                              
0760  d1c0         adda.l   d0, a0                              
0762  5488         addq.l   #2, a0                              
0764  2f08         move.l   a0, -(a7)                           
0766  a8ad         _PtInRect                                    ; trap $a8ad
0768  101f         move.b   (a7)+, d0                           
076a  4a00         tst.b    d0                                  
076c  67000008     beq.w    $776                                
0770  2d6effe8fff0 move.l   -24(a6), -16(a6)                    
0776  4efaffc8     jmp      $740(pc)                            ; pc -> 0740
077a  202efff0     move.l   -16(a6), d0                         
077e  4efa01a8     jmp      $928(pc)                            ; pc -> 0928
0782  206effec     movea.l  -20(a6), a0                         
0786  0ca80000000a cmpi.l   #10, 218(a0)                        
078e  6c000012     bge.w    $7a2                                
0792  206effec     movea.l  -20(a6), a0                         
0796  52a800da     addq.l   #1, 218(a0)                         
079a  202efff4     move.l   -12(a6), d0                         
079e  4ead009a     jsr      $9a(a5)                             ; -> CODE1:35a0 (jt 15)
07a2  4efa01b6     jmp      $95a(pc)                            ; pc -> 095a
07a6  206effec     movea.l  -20(a6), a0                         
07aa  0ca800000001 cmpi.l   #1, 218(a0)                         
07b2  6f000012     ble.w    $7c6                                
07b6  206effec     movea.l  -20(a6), a0                         
07ba  53a800da     subq.l   #1, 218(a0)                         
07be  202efff4     move.l   -12(a6), d0                         
07c2  4ead009a     jsr      $9a(a5)                             ; -> CODE1:35a0 (jt 15)
07c6  4efa0192     jmp      $95a(pc)                            ; pc -> 095a
07ca  206efff4     movea.l  -12(a6), a0                         
07ce  226effec     movea.l  -20(a6), a1                         
07d2  202900da     move.l   218(a1), d0                         
07d6  223c00000026 move.l   #38, d1                             
07dc  4ead00e2     jsr      $e2(a5)                             ; -> CODE1:0138 (jt 24)
07e0  d1c1         adda.l   d1, a0                              
07e2  0ca80000000a cmpi.l   #10, 234(a0)                        
07ea  6c000026     bge.w    $812                                
07ee  206efff4     movea.l  -12(a6), a0                         
07f2  226effec     movea.l  -20(a6), a1                         
07f6  202900da     move.l   218(a1), d0                         
07fa  223c00000026 move.l   #38, d1                             
0800  4ead00e2     jsr      $e2(a5)                             ; -> CODE1:0138 (jt 24)
0804  d1c1         adda.l   d1, a0                              
0806  52a800ea     addq.l   #1, 234(a0)                         
080a  202efff4     move.l   -12(a6), d0                         
080e  4ead009a     jsr      $9a(a5)                             ; -> CODE1:35a0 (jt 15)
0812  4efa0146     jmp      $95a(pc)                            ; pc -> 095a
0816  206efff4     movea.l  -12(a6), a0                         
081a  226effec     movea.l  -20(a6), a1                         
081e  202900da     move.l   218(a1), d0                         
0822  223c00000026 move.l   #38, d1                             
0828  4ead00e2     jsr      $e2(a5)                             ; -> CODE1:0138 (jt 24)
082c  d1c1         adda.l   d1, a0                              
082e  0ca800000001 cmpi.l   #1, 234(a0)                         
0836  6f000026     ble.w    $85e                                
083a  206efff4     movea.l  -12(a6), a0                         
083e  226effec     movea.l  -20(a6), a1                         
0842  202900da     move.l   218(a1), d0                         
0846  223c00000026 move.l   #38, d1                             
084c  4ead00e2     jsr      $e2(a5)                             ; -> CODE1:0138 (jt 24)
0850  d1c1         adda.l   d1, a0                              
0852  53a800ea     subq.l   #1, 234(a0)                         
0856  202efff4     move.l   -12(a6), d0                         
085a  4ead009a     jsr      $9a(a5)                             ; -> CODE1:35a0 (jt 15)
085e  4efa00fa     jmp      $95a(pc)                            ; pc -> 095a
0862  206efff4     movea.l  -12(a6), a0                         
0866  226effec     movea.l  -20(a6), a1                         
086a  202900da     move.l   218(a1), d0                         
086e  223c00000026 move.l   #38, d1                             
0874  4ead00e2     jsr      $e2(a5)                             ; -> CODE1:0138 (jt 24)
0878  d1c1         adda.l   d1, a0                              
087a  4aa800f2     tst.l    242(a0)                             
087e  6e0000a0     bgt.w    $920                                
0882  206efff4     movea.l  -12(a6), a0                         
0886  226effec     movea.l  -20(a6), a1                         
088a  202900da     move.l   218(a1), d0                         
088e  223c00000026 move.l   #38, d1                             
0894  4ead00e2     jsr      $e2(a5)                             ; -> CODE1:0138 (jt 24)
0898  d1c1         adda.l   d1, a0                              
089a  0c2800ff00e5 cmpi.b   #255, 229(a0)                       
08a0  66000028     bne.w    $8ca                                
08a4  206efff4     movea.l  -12(a6), a0                         
08a8  226effec     movea.l  -20(a6), a1                         
08ac  202900da     move.l   218(a1), d0                         
08b0  223c00000026 move.l   #38, d1                             
08b6  4ead00e2     jsr      $e2(a5)                             ; -> CODE1:0138 (jt 24)
08ba  d1c1         adda.l   d1, a0                              
08bc  422800e5     clr.b    229(a0)                             
08c0  206effec     movea.l  -20(a6), a0                         
08c4  5210         addq.b   #1, (a0)                            
08c6  4efa0030     jmp      $8f8(pc)                            ; pc -> 08f8
08ca  206effec     movea.l  -20(a6), a0                         
08ce  4a10         tst.b    (a0)                                
08d0  6f000026     ble.w    $8f8                                
08d4  206efff4     movea.l  -12(a6), a0                         
08d8  226effec     movea.l  -20(a6), a1                         
08dc  202900da     move.l   218(a1), d0                         
08e0  223c00000026 move.l   #38, d1                             
08e6  4ead00e2     jsr      $e2(a5)                             ; -> CODE1:0138 (jt 24)
08ea  d1c1         adda.l   d1, a0                              
08ec  117c00ff00e5 move.b   #255, 229(a0)                       
08f2  206effec     movea.l  -20(a6), a0                         
08f6  5310         subq.b   #1, (a0)                            
08f8  206effec     movea.l  -20(a6), a0                         
08fc  226efff4     movea.l  -12(a6), a1                         
0900  d3fc000000de adda.l   #222, a1                            
0906  2009         move.l   a1, d0                              
0908  222800da     move.l   218(a0), d1                         
090c  4ead006a     jsr      $6a(a5)                             ; -> CODE1:3464 (jt 9)
0910  202efff4     move.l   -12(a6), d0                         
0914  4ead009a     jsr      $9a(a5)                             ; -> CODE1:35a0 (jt 15)
0918  202effec     move.l   -20(a6), d0                         
091c  4ead008a     jsr      $8a(a5)                             ; -> CODE1:354c (jt 13)
0920  4efa0038     jmp      $95a(pc)                            ; pc -> 095a
0924  4efa0034     jmp      $95a(pc)                            ; pc -> 095a
0928  0c8000000001 cmpi.l   #1, d0                              
092e  6700fe52     beq.w    $782                                
0932  0c8000000002 cmpi.l   #2, d0                              
0938  6700fe6c     beq.w    $7a6                                
093c  0c8000000003 cmpi.l   #3, d0                              
0942  6700fe86     beq.w    $7ca                                
0946  0c8000000004 cmpi.l   #4, d0                              
094c  6700fec8     beq.w    $816                                
0950  0c8000000005 cmpi.l   #5, d0                              
0956  6700ff0a     beq.w    $862                                
095a  4e5e         unlk     a6                                  
095c  588f         addq.l   #4, a7                              
095e  4e75         rts                                          

; ---- CODE13:0960 ----
0960  42a7         clr.l    -(a7)                               
0962  4e56fff4     link.w   a6, #65524                          
0966  48ee0003fff4 movem.l  d0-d1, -12(a6)                      
096c  4a2debed     tst.b    -$1413(a5)                          
0970  660000a0     bne.w    $a12                                
0974  4227         clr.b    -(a7)                               
0976  206efff8     movea.l  -8(a6), a0                          
097a  2f10         move.l   (a0), -(a7)                         
097c  2f2deb08     move.l   -$14f8(a5), -(a7)                   
0980  a8e8         _PtInRgn                                     ; trap $a8e8
0982  101f         move.b   (a7)+, d0                           
0984  4a00         tst.b    d0                                  
0986  6710         beq.b    $998                                
0988  206efff4     movea.l  -12(a6), a0                         
098c  4aa802b2     tst.l    690(a0)                             
0990  6f06         ble.b    $998                                
0992  103c0001     move.b   #1, d0                              
0996  6002         bra.b    $99a                                
0998  4200         clr.b    d0                                  
099a  4a00         tst.b    d0                                  
099c  6700001c     beq.w    $9ba                                
09a0  206efff4     movea.l  -12(a6), a0                         
09a4  117cffff0320 move.b   #255, 800(a0)                       
09aa  206efff4     movea.l  -12(a6), a0                         
09ae  d1fc00000320 adda.l   #800, a0                            
09b4  2008         move.l   a0, d0                              
09b6  4ead01b2     jsr      $1b2(a5)                            ; -> CODE1:3168 (jt 50)
09ba  4227         clr.b    -(a7)                               
09bc  206efff8     movea.l  -8(a6), a0                          
09c0  2f10         move.l   (a0), -(a7)                         
09c2  2f2deb0c     move.l   -$14f4(a5), -(a7)                   
09c6  a8e8         _PtInRgn                                     ; trap $a8e8
09c8  101f         move.b   (a7)+, d0                           
09ca  4a00         tst.b    d0                                  
09cc  67000044     beq.w    $a12                                
09d0  4a2debde     tst.b    -$1422(a5)                          
09d4  6600003c     bne.w    $a12                                
09d8  206efff4     movea.l  -12(a6), a0                         
09dc  117c00010320 move.b   #1, 800(a0)                         
09e2  206efff4     movea.l  -12(a6), a0                         
09e6  d1fc00000320 adda.l   #800, a0                            
09ec  2008         move.l   a0, d0                              
09ee  4ead01b2     jsr      $1b2(a5)                            ; -> CODE1:3168 (jt 50)
09f2  206efff4     movea.l  -12(a6), a0                         
09f6  0ca8000003e8 cmpi.l   #1000, 690(a0)                      
09fe  6c000012     bge.w    $a12                                
0a02  41fa0166     lea.l    $b6a(pc), a0                        ; pc -> 0b6a
0a06  2008         move.l   a0, d0                              
0a08  223c00000001 move.l   #1, d1                              
0a0e  4ead00ca     jsr      $ca(a5)                             ; -> CODE1:026a (jt 21)
0a12  4a2debec     tst.b    -$1414(a5)                          
0a16  66000062     bne.w    $a7a                                
0a1a  4227         clr.b    -(a7)                               
0a1c  206efff8     movea.l  -8(a6), a0                          
0a20  2f10         move.l   (a0), -(a7)                         
0a22  2f2deb00     move.l   -$1500(a5), -(a7)                   
0a26  a8e8         _PtInRgn                                     ; trap $a8e8
0a28  101f         move.b   (a7)+, d0                           
0a2a  4a00         tst.b    d0                                  
0a2c  6700001c     beq.w    $a4a                                
0a30  206efff4     movea.l  -12(a6), a0                         
0a34  117cffff0321 move.b   #255, 801(a0)                       
0a3a  206efff4     movea.l  -12(a6), a0                         
0a3e  d1fc00000320 adda.l   #800, a0                            
0a44  2008         move.l   a0, d0                              
0a46  4ead01b2     jsr      $1b2(a5)                            ; -> CODE1:3168 (jt 50)
0a4a  4227         clr.b    -(a7)                               
0a4c  206efff8     movea.l  -8(a6), a0                          
0a50  2f10         move.l   (a0), -(a7)                         
0a52  2f2deb04     move.l   -$14fc(a5), -(a7)                   
0a56  a8e8         _PtInRgn                                     ; trap $a8e8
0a58  101f         move.b   (a7)+, d0                           
0a5a  4a00         tst.b    d0                                  
0a5c  6700001c     beq.w    $a7a                                
0a60  206efff4     movea.l  -12(a6), a0                         
0a64  117c00010321 move.b   #1, 801(a0)                         
0a6a  206efff4     movea.l  -12(a6), a0                         
0a6e  d1fc00000320 adda.l   #800, a0                            
0a74  2008         move.l   a0, d0                              
0a76  4ead01b2     jsr      $1b2(a5)                            ; -> CODE1:3168 (jt 50)
0a7a  4227         clr.b    -(a7)                               
0a7c  206efff8     movea.l  -8(a6), a0                          
0a80  2f10         move.l   (a0), -(a7)                         
0a82  206efff4     movea.l  -12(a6), a0                         
0a86  d1fc00000322 adda.l   #802, a0                            
0a8c  2f08         move.l   a0, -(a7)                           
0a8e  a8ad         _PtInRect                                    ; trap $a8ad
0a90  101f         move.b   (a7)+, d0                           
0a92  4a00         tst.b    d0                                  
0a94  67000032     beq.w    $ac8                                
0a98  4a2debec     tst.b    -$1414(a5)                          
0a9c  6600000a     bne.w    $aa8                                
0aa0  206efff4     movea.l  -12(a6), a0                         
0aa4  42280321     clr.b    801(a0)                             
0aa8  4a2debed     tst.b    -$1413(a5)                          
0aac  6600000a     bne.w    $ab8                                
0ab0  206efff4     movea.l  -12(a6), a0                         
0ab4  42280320     clr.b    800(a0)                             
0ab8  206efff4     movea.l  -12(a6), a0                         
0abc  d1fc00000320 adda.l   #800, a0                            
0ac2  2008         move.l   a0, d0                              
0ac4  4ead01b2     jsr      $1b2(a5)                            ; -> CODE1:3168 (jt 50)
0ac8  4e5e         unlk     a6                                  
0aca  588f         addq.l   #4, a7                              
0acc  4e75         rts                                          

; ---- CODE13:0ace ----
0ace  42a7         clr.l    -(a7)                               
0ad0  4e56ffe8     link.w   a6, #65512                          
0ad4  48ee0003fff4 movem.l  d0-d1, -12(a6)                      
0ada  206efff8     movea.l  -8(a6), a0                          
0ade  3010         move.w   (a0), d0                            
0ae0  04400015     subi.w   #21, d0                             
0ae4  48c0         ext.l    d0                                  
0ae6  81fc0009     divs.w   #9, d0                              
0aea  323c0004     move.w   #4, d1                              
0aee  9240         sub.w    d0, d1                              
0af0  206efff4     movea.l  -12(a6), a0                         
0af4  1081         move.b   d1, (a0)                            
0af6  206efff4     movea.l  -12(a6), a0                         
0afa  226efff4     movea.l  -12(a6), a1                         
0afe  1010         move.b   (a0), d0                            
0b00  b0290001     cmp.b    1(a1), d0                           
0b04  6700005e     beq.w    $b64                                
0b08  206efff4     movea.l  -12(a6), a0                         
0b0c  103c0004     move.b   #4, d0                              
0b10  90280001     sub.b    1(a0), d0                           
0b14  4880         ext.w    d0                                  
0b16  c1fc0009     muls.w   #9, d0                              
0b1a  068000000016 addi.l   #22, d0                             
0b20  2d40fff0     move.l   d0, -16(a6)                         
0b24  486effe8     pea.l    -24(a6)                             
0b28  3f3c0160     move.w   #352, -(a7)                         
0b2c  3f2efff2     move.w   -14(a6), -(a7)                      
0b30  3f3c0171     move.w   #369, -(a7)                         
0b34  202efff0     move.l   -16(a6), d0                         
0b38  5e80         addq.l   #7, d0                              
0b3a  3f00         move.w   d0, -(a7)                           
0b3c  a8a7         _SetRect                                     ; trap $a8a7
0b3e  42a7         clr.l    -(a7)                               
0b40  3f3c005c     move.w   #92, -(a7)                          
0b44  a9bc         _GetPicture                                  ; trap $a9bc
0b46  205f         movea.l  (a7)+, a0                           
0b48  2f08         move.l   a0, -(a7)                           
0b4a  486effe8     pea.l    -24(a6)                             
0b4e  a8f6         _DrawPicture                                 ; trap $a8f6
0b50  202efff4     move.l   -12(a6), d0                         
0b54  4ead004a     jsr      $4a(a5)                             ; -> CODE1:32ac (jt 5)
0b58  206efff4     movea.l  -12(a6), a0                         
0b5c  226efff4     movea.l  -12(a6), a1                         
0b60  13500001     move.b   (a0), 1(a1)                         
0b64  4e5e         unlk     a6                                  
0b66  588f         addq.l   #4, a7                              
0b68  4e75         rts                                          
0b6a  00e0         dc.w $00e0                                   
0b6c  ffff         dc.w     $ffff                               
0b6e  09a9007f     bclr.b   d4, 127(a1)                         
0b72  00010946     ori.b    #70, d1                             
0b76  007f         dc.w $007f                                   
0b78  000108b1     ori.b    #177, d1                            
0b7c  007f         dc.w $007f                                   
0b7e  00010826     ori.b    #38, d1                             
0b82  007f         dc.w $007f                                   
0b84  000107ba     ori.b    #186, d1                            
0b88  007f         dc.w $007f                                   
0b8a  0001073f     ori.b    #63, d1                             
0b8e  007f         dc.w $007f                                   
0b90  000106f4     ori.b    #244, d1                            
0b94  007f         dc.w $007f                                   
0b96  000106a0     ori.b    #160, d1                            
0b9a  007f         dc.w $007f                                   
0b9c  0001062f     ori.b    #47, d1                             
0ba0  007f         dc.w $007f                                   
0ba2  000105cc     ori.b    #204, d1                            
0ba6  007f         dc.w $007f                                   
0ba8  0001056f     ori.b    #111, d1                            
0bac  007f         dc.w $007f                                   
0bae  00010527     ori.b    #39, d1                             
0bb2  007f         dc.w $007f                                   
0bb4  000104d4     ori.b    #212, d1                            
0bb8  007f         dc.w $007f                                   
0bba  000104a3     ori.b    #163, d1                            
0bbe  007f         dc.w $007f                                   
0bc0  00010459     ori.b    #89, d1                             
0bc4  007f         dc.w $007f                                   
0bc6  00010413     ori.b    #19, d1                             
0bca  007f         dc.w $007f                                   
0bcc  000103dd     ori.b    #221, d1                            
0bd0  007f         dc.w $007f                                   
0bd2  0001039f     ori.b    #159, d1                            
0bd6  007f         dc.w $007f                                   
0bd8  000109a9     ori.b    #169, d1                            
0bdc  007f         dc.w $007f                                   
0bde  00010946     ori.b    #70, d1                             
0be2  007f         dc.w $007f                                   
0be4  000108b1     ori.b    #177, d1                            
0be8  007f         dc.w $007f                                   
0bea  00010826     ori.b    #38, d1                             
0bee  007f         dc.w $007f                                   
0bf0  000107ba     ori.b    #186, d1                            
0bf4  007f         dc.w $007f                                   
0bf6  0001073f     ori.b    #63, d1                             
0bfa  007f         dc.w $007f                                   
0bfc  000106f4     ori.b    #244, d1                            
0c00  007f         dc.w $007f                                   
0c02  000106a0     ori.b    #160, d1                            
0c06  007f         dc.w $007f                                   
0c08  0001062f     ori.b    #47, d1                             
0c0c  007f         dc.w $007f                                   
0c0e  000105cc     ori.b    #204, d1                            
0c12  007f         dc.w $007f                                   
0c14  0001056f     ori.b    #111, d1                            
0c18  007f         dc.w $007f                                   
0c1a  00010527     ori.b    #39, d1                             
0c1e  007f         dc.w $007f                                   
0c20  000104d4     ori.b    #212, d1                            
0c24  007f         dc.w $007f                                   
0c26  000104a3     ori.b    #163, d1                            
0c2a  007f         dc.w $007f                                   
0c2c  00010459     ori.b    #89, d1                             
0c30  007f         dc.w $007f                                   
0c32  00010413     ori.b    #19, d1                             
0c36  007f         dc.w $007f                                   
0c38  000103dd     ori.b    #221, d1                            
0c3c  007f         dc.w $007f                                   
0c3e  0001039f     ori.b    #159, d1                            
0c42  007f         dc.w $007f                                   
0c44  00010000     ori.b    #0, d1                              
0c48  00000000     ori.b    #0, d0                              
0c4c  4e75         rts                                          
0c4e  000e         dc.w $000e                                   
0c50  ffff         dc.w     $ffff                               
0c52  08b100550003 bclr.b   #85, $3(a1, d0.w)                   
0c58  00000000     ori.b    #0, d0                              
0c5c  00004e75     ori.b    #117, d0                            
0c60  0106         btst.l   d0, d6                              
0c62  00000000     ori.b    #0, d0                              
0c66  09896f6e     movep.w  d4, 28526(a1)                       
0c6a  956f8d8e     sub.w    d2, -29298(a7)                      
0c6e  956f6e6e     sub.w    d2, 28270(a7)                       
0c72  946f6e77     sub.w    28279(a7), d2                       
0c76  6f94         ble.b    $c0c                                
0c78  6f81         ble.b    $bfb                                
0c7a  6f73         ble.b    $cef                                
0c7c  8b8b         dc.w     $8b8b                               
0c7e  6f7f         ble.b    $cff                                
0c80  6f7f         ble.b    $d01                                
0c82  7f7f         dc.w $7f7f                                   
0c84  7196         dc.w $7196                                   
0c86  7c6f         moveq    #111, d6                            
0c88  6f89         ble.b    $c13                                
0c8a  976f6f97     sub.w    d3, 28567(a7)                       
0c8e  976f8197     sub.w    d3, -32361(a7)                      
0c92  976f6f97     sub.w    d3, 28567(a7)                       
0c96  966e6e97     sub.w    28311(a6), d3                       
0c9a  7677         moveq    #119, d3                            
0c9c  97707f96708f sub.w    d3, ([], d7.l * 8, $708f)           
0ca2  968d         sub.l    a5, d3                              
0ca4  9797         sub.l    d3, (a7)                            
0ca6  95717d77978d sub.w    d2, ([$978d758d, a1])               
0cae  86718a97     or.w     -$69(a1, a0.l), d3                  
0cb2  897171967596 or.w     d4, ([], d7.w, $7596)               
0cb8  989a         sub.l    (a2)+, d4                           
0cba  7796         dc.w $7796                                   
0cbc  718b         dc.w $718b                                   
0cbe  8b8a         dc.w     $8b8a                               
0cc0  8997         or.l     d4, (a7)                            
0cc2  7a9d         moveq    #157, d5                            
0cc4  6e86         bgt.b    $c4c                                
0cc6  857d         dc.w $857d                                   
0cc8  7397         dc.w $7397                                   
0cca  977d         dc.w $977d                                   
0ccc  919b         sub.l    d0, (a3)+                           
0cce  6c6c         bge.b    $d3c                                
0cd0  9599         sub.l    d2, (a1)+                           
0cd2  859a         or.l     d2, (a2)+                           
0cd4  6c99         bge.b    $c6f                                
0cd6  6f7f         ble.b    $d57                                
0cd8  749f         moveq    #159, d2                            
0cda  9f6b7779     sub.w    d7, 30585(a3)                       
0cde  988d         sub.l    a5, d4                              
0ce0  779d         dc.w $779d                                   
0ce2  99779f776e6c sub.w    d4, ([$6e6c6ea2, a7])               
0cea  817b         dc.w $817b                                   
0cec  7b74         dc.w $7b74                                   
0cee  74a5         moveq    #165, d2                            
0cf0  7495         moveq    #149, d2                            
0cf2  7a6d         moveq    #109, d5                            
0cf4  6d71         blt.b    $d67                                
0cf6  92686879     sub.w    26745(a0), d1                       
0cfa  6982         bvs.b    $c7e                                
0cfc  79ab         dc.w $79ab                                   
0cfe  7e7d         moveq    #125, d7                            
0d00  ac6f         _OpenPort                                    ; trap $ac6f
0d02  6e93         bgt.b    $c97                                
0d04  6e9c         bgt.b    $ca2                                
0d06  6664         bne.b    $d6c                                
0d08  6163         bsr.b    $d6d                                
0d0a  6376         bls.b    $d82                                
0d0c  7461         moveq    #97, d2                             
0d0e  6163         bsr.b    $d73                                
0d10  6a7f         bpl.b    $d91                                
0d12  6262         bhi.b    $d76                                
0d14  9f90         sub.l    d7, (a0)                            
0d16  60b8         bra.b    $cd0                                
0d18  5e8c         addq.l   #7, a4                              
0d1a  62a9         bhi.b    $cc5                                
0d1c  6e60         bgt.b    $d7e                                
0d1e  b6bc7d585eb9 cmp.l    #2102943417, d3                     
0d24  5dba         dc.w $5dba                                   
0d26  92c0         suba.w   d0, a1                              
0d28  5252         addq.w   #1, (a2)                            
0d2a  a1af         dc.w $a1af                                   ; trap $a1af
0d2c  507d         dc.w $507d                                   
0d2e  644f         bcc.b    $d7f                                
0d30  c653         and.w    (a3), d3                            
0d32  8da99050     or.l     d6, -28592(a1)                      
0d36  ca4f         dc.w $ca4f                                   
0d38  46cb         dc.w $46cb                                   
0d3a  c5c5         muls.w   d5, d2                              
0d3c  7793         dc.w $7793                                   
0d3e  9b45         subx.w   d5, d5                              
0d40  7f6e         dc.w $7f6e                                   
0d42  a8c8         _ErasePoly                                   ; trap $a8c8
0d44  c98e         exg.l    d4, a6                              
0d46  5f4e         subq.w   #7, a6                              
0d48  7171         dc.w $7171                                   
0d4a  6f55         ble.b    $da1                                
0d4c  b09d         cmp.l    (a5)+, d0                           
0d4e  a0ba         dc.w $a0ba                                   ; trap $a0ba
0d50  d336cf3f3e3e add.b    d1, ([$3e3e409e, a6], a4.l * 8, $aaaaaaaa) 
0d5a  3c49         movea.w  a1, a6                              
0d5c  c39f         and.l    d1, (a7)+                           
0d5e  865e         or.w     (a6)+, d3                           
0d60  31bd         dc.w $31bd                                   
0d62  8c64         or.w     -(a4), d6                           
0d64  7887         moveq    #135, d4                            
0d66  7480         moveq    #128, d2                            
0d68  4e75         rts                                          
