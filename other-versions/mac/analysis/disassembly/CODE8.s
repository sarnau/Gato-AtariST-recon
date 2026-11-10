
; ---- CODE8:0000 ----
0000  42a7         clr.l    -(a7)                               
0002  4e56fe72     link.w   a6, #65138                          
0006  2d40fff8     move.l   d0, -8(a6)                          
000a  42aeffe6     clr.l    -26(a6)                             
000e  42aeffee     clr.l    -18(a6)                             
0012  42aeffda     clr.l    -38(a6)                             
0016  2d7c00000fa0 move.l   #4000, -22(a6)                      
001e  42a7         clr.l    -(a7)                               
0020  3f3c07d4     move.w   #2004, -(a7)                        
0024  42a7         clr.l    -(a7)                               
0026  2f3cffffffff move.l   #4294967295, -(a7)                  
002c  a97c         _GetNewDialog                                ; trap $a97c
002e  205f         movea.l  (a7)+, a0                           
0030  2d48fff4     move.l   a0, -12(a6)                         
0034  2f2efff4     move.l   -12(a6), -(a7)                      
0038  a873         _SetPort                                     ; trap $a873
003a  4a2debe2     tst.b    -$141e(a5)                          
003e  6600031c     bne.w    $35c                                
0042  206efff8     movea.l  -8(a6), a0                          
0046  0ca800001388 cmpi.l   #5000, 932(a0)                      
004e  6c0002ec     bge.w    $33c                                
0052  42aeffe2     clr.l    -30(a6)                             
0056  206efff8     movea.l  -8(a6), a0                          
005a  102805c2     move.b   1474(a0), d0                        
005e  4880         ext.w    d0                                  
0060  48c0         ext.l    d0                                  
0062  b0aeffe2     cmp.l    -30(a6), d0                         
0066  6d0000c8     blt.w    $130                                
006a  4efa0010     jmp      $7c(pc)                             ; pc -> 007c
006e  52aeffe2     addq.l   #1, -30(a6)                         
0072  202effe2     move.l   -30(a6), d0                         
0076  5380         subq.l   #1, d0                              
0078  4efaffdc     jmp      $56(pc)                             ; pc -> 0056
007c  206efff8     movea.l  -8(a6), a0                          
0080  262effe2     move.l   -30(a6), d3                         
0084  203c000000f2 move.l   #242, d0                            
008a  c741         exg.l    d3, d1                              
008c  4ead00e2     jsr      $e2(a5)                             ; -> CODE1:0138 (jt 24)
0090  c741         exg.l    d3, d1                              
0092  d1c3         adda.l   d3, a0                              
0094  302806a8     move.w   1704(a0), d0                        
0098  48c0         ext.l    d0                                  
009a  206efff8     movea.l  -8(a6), a0                          
009e  242effe2     move.l   -30(a6), d2                         
00a2  223c000000f2 move.l   #242, d1                            
00a8  c540         exg.l    d2, d0                              
00aa  4ead00e2     jsr      $e2(a5)                             ; -> CODE1:0138 (jt 24)
00ae  2002         move.l   d2, d0                              
00b0  d1c1         adda.l   d1, a0                              
00b2  322806a6     move.w   1702(a0), d1                        
00b6  48c1         ext.l    d1                                  
00b8  206efff8     movea.l  -8(a6), a0                          
00bc  34280484     move.w   1156(a0), d2                        
00c0  48c2         ext.l    d2                                  
00c2  206efff8     movea.l  -8(a6), a0                          
00c6  36280482     move.w   1154(a0), d3                        
00ca  48c3         ext.l    d3                                  
00cc  c143         exg.l    d0, d3                              
00ce  c342         exg.l    d1, d2                              
00d0  4ead0112     jsr      $112(a5)                            ; -> CODE1:312c (jt 30)
00d4  2d40ffde     move.l   d0, -34(a6)                         
00d8  0cae00000dac cmpi.l   #3500, -34(a6)                      
00e0  6c20         bge.b    $102                                
00e2  206efff8     movea.l  -8(a6), a0                          
00e6  202effe2     move.l   -30(a6), d0                         
00ea  223c000000f2 move.l   #242, d1                            
00f0  4ead00e2     jsr      $e2(a5)                             ; -> CODE1:0138 (jt 24)
00f4  d1c1         adda.l   d1, a0                              
00f6  4a2805e7     tst.b    1511(a0)                            
00fa  6f06         ble.b    $102                                
00fc  103c0001     move.b   #1, d0                              
0100  6002         bra.b    $104                                
0102  4200         clr.b    d0                                  
0104  4a00         tst.b    d0                                  
0106  67000024     beq.w    $12c                                
010a  52aeffee     addq.l   #1, -18(a6)                         
010e  202effee     move.l   -18(a6), d0                         
0112  5380         subq.l   #1, d0                              
0114  202effde     move.l   -34(a6), d0                         
0118  b0aeffea     cmp.l    -22(a6), d0                         
011c  6c00000e     bge.w    $12c                                
0120  2d6effdeffea move.l   -34(a6), -22(a6)                    
0126  2d6effe2ffe6 move.l   -30(a6), -26(a6)                    
012c  4efaff40     jmp      $6e(pc)                             ; pc -> 006e
0130  4aaeffee     tst.l    -18(a6)                             
0134  6f0001e6     ble.w    $31c                                
0138  0cae00000001 cmpi.l   #1, -18(a6)                         
0140  6f000016     ble.w    $158                                
0144  41eeff9e     lea.l    -98(a6), a0                         
0148  2008         move.l   a0, d0                              
014a  41fa08ac     lea.l    $9f8(pc), a0                        ; pc -> 09f8 " objects on the scope. Nearest object..."
014e  2208         move.l   a0, d1                              
0150  4ead018a     jsr      $18a(a5)                            ; -> CODE1:5dda (jt 45)
0154  4efa0012     jmp      $168(pc)                            ; pc -> 0168
0158  41eeff9e     lea.l    -98(a6), a0                         
015c  2008         move.l   a0, d0                              
015e  41fa073a     lea.l    $89a(pc), a0                        ; pc -> 089a " object on the scope. Nearest object..."
0162  2208         move.l   a0, d1                              
0164  4ead018a     jsr      $18a(a5)                            ; -> CODE1:5dda (jt 45)
0168  202effee     move.l   -18(a6), d0                         
016c  41eeff62     lea.l    -158(a6), a0                        
0170  2208         move.l   a0, d1                              
0172  4ead007a     jsr      $7a(a5)                             ; -> CODE1:2ed8 (jt 11)
0176  41eeff62     lea.l    -158(a6), a0                        
017a  2008         move.l   a0, d0                              
017c  41eeff9e     lea.l    -98(a6), a0                         
0180  2208         move.l   a0, d1                              
0182  4ead0062     jsr      $62(a5)                             ; -> CODE1:5e0e (jt 8)
0186  41eeff26     lea.l    -218(a6), a0                        
018a  2008         move.l   a0, d0                              
018c  41fa07aa     lea.l    $938(pc), a0                        ; pc -> 0938 "Heading is "
0190  2208         move.l   a0, d1                              
0192  4ead018a     jsr      $18a(a5)                            ; -> CODE1:5dda (jt 45)
0196  206efff8     movea.l  -8(a6), a0                          
019a  202effe6     move.l   -26(a6), d0                         
019e  223c000000f2 move.l   #242, d1                            
01a4  4ead00e2     jsr      $e2(a5)                             ; -> CODE1:0138 (jt 24)
01a8  d1c1         adda.l   d1, a0                              
01aa  203c00000064 move.l   #100, d0                            
01b0  222806a2     move.l   1698(a0), d1                        
01b4  4ead01d2     jsr      $1d2(a5)                            ; -> CODE1:0178 (jt 54)
01b8  2001         move.l   d1, d0                              
01ba  41eeff9e     lea.l    -98(a6), a0                         
01be  2208         move.l   a0, d1                              
01c0  4ead007a     jsr      $7a(a5)                             ; -> CODE1:2ed8 (jt 11)
01c4  41eefe72     lea.l    -398(a6), a0                        
01c8  2008         move.l   a0, d0                              
01ca  41fa07a8     lea.l    $974(pc), a0                        ; pc -> 0974
01ce  2208         move.l   a0, d1                              
01d0  4ead018a     jsr      $18a(a5)                            ; -> CODE1:5dda (jt 45)
01d4  41eeff26     lea.l    -218(a6), a0                        
01d8  2008         move.l   a0, d0                              
01da  41eeff9e     lea.l    -98(a6), a0                         
01de  2208         move.l   a0, d1                              
01e0  4ead0062     jsr      $62(a5)                             ; -> CODE1:5e0e (jt 8)
01e4  41eeff26     lea.l    -218(a6), a0                        
01e8  2008         move.l   a0, d0                              
01ea  41eefe72     lea.l    -398(a6), a0                        
01ee  2208         move.l   a0, d1                              
01f0  4ead0062     jsr      $62(a5)                             ; -> CODE1:5e0e (jt 8)
01f4  41eefeea     lea.l    -278(a6), a0                        
01f8  2008         move.l   a0, d0                              
01fa  41fa0842     lea.l    $a3e(pc), a0                        ; pc -> 0a3e "Speed is "
01fe  2208         move.l   a0, d1                              
0200  4ead018a     jsr      $18a(a5)                            ; -> CODE1:5dda (jt 45)
0204  4aadebbe     tst.l    -$1442(a5)                          
0208  6e000016     bgt.w    $220                                
020c  102dec17     move.b   -$13e9(a5), d0                      
0210  d02debdc     add.b    -$1424(a5), d0                      
0214  4880         ext.w    d0                                  
0216  48c0         ext.l    d0                                  
0218  2d40ffda     move.l   d0, -38(a6)                         
021c  4efa0040     jmp      $25e(pc)                            ; pc -> 025e
0220  4aaeffe6     tst.l    -26(a6)                             
0224  67000038     beq.w    $25e                                
0228  206efff8     movea.l  -8(a6), a0                          
022c  202effe6     move.l   -26(a6), d0                         
0230  223c000000f2 move.l   #242, d1                            
0236  4ead00e2     jsr      $e2(a5)                             ; -> CODE1:0138 (jt 24)
023a  d1c1         adda.l   d1, a0                              
023c  102806b0     move.b   1712(a0), d0                        
0240  024000ff     andi.w   #255, d0                            
0244  41edec18     lea.l    -$13e8(a5), a0                      
0248  02800000ffff andi.l   #65535, d0                          
024e  d1c0         adda.l   d0, a0                              
0250  1010         move.b   (a0), d0                            
0252  d02debdc     add.b    -$1424(a5), d0                      
0256  4880         ext.w    d0                                  
0258  48c0         ext.l    d0                                  
025a  2d40ffda     move.l   d0, -38(a6)                         
025e  4aaeffe6     tst.l    -26(a6)                             
0262  66000028     bne.w    $28c                                
0266  102debdc     move.b   -$1424(a5), d0                      
026a  d02dec17     add.b    -$13e9(a5), d0                      
026e  4880         ext.w    d0                                  
0270  48c0         ext.l    d0                                  
0272  2d40ffda     move.l   d0, -38(a6)                         
0276  206efff8     movea.l  -8(a6), a0                          
027a  4a2805c8     tst.b    1480(a0)                            
027e  6600000c     bne.w    $28c                                
0282  202effda     move.l   -38(a6), d0                         
0286  e388         lsl.l    #1, d0                              
0288  2d40ffda     move.l   d0, -38(a6)                         
028c  202effda     move.l   -38(a6), d0                         
0290  41eeff9e     lea.l    -98(a6), a0                         
0294  2208         move.l   a0, d1                              
0296  4ead007a     jsr      $7a(a5)                             ; -> CODE1:2ed8 (jt 11)
029a  41eefe72     lea.l    -398(a6), a0                        
029e  2008         move.l   a0, d0                              
02a0  41fa0620     lea.l    $8c2(pc), a0                        ; pc -> 08c2 " knots..."
02a4  2208         move.l   a0, d1                              
02a6  4ead018a     jsr      $18a(a5)                            ; -> CODE1:5dda (jt 45)
02aa  41eefeea     lea.l    -278(a6), a0                        
02ae  2008         move.l   a0, d0                              
02b0  41eeff9e     lea.l    -98(a6), a0                         
02b4  2208         move.l   a0, d1                              
02b6  4ead0062     jsr      $62(a5)                             ; -> CODE1:5e0e (jt 8)
02ba  41eefeea     lea.l    -278(a6), a0                        
02be  2008         move.l   a0, d0                              
02c0  41eefe72     lea.l    -398(a6), a0                        
02c4  2208         move.l   a0, d1                              
02c6  4ead0062     jsr      $62(a5)                             ; -> CODE1:5e0e (jt 8)
02ca  41eefeae     lea.l    -338(a6), a0                        
02ce  2008         move.l   a0, d0                              
02d0  41fa07d1     lea.l    $aa3(pc), a0                        ; pc -> 0aa3 "Range "
02d4  2208         move.l   a0, d1                              
02d6  4ead018a     jsr      $18a(a5)                            ; -> CODE1:5dda (jt 45)
02da  202effea     move.l   -22(a6), d0                         
02de  41eeff9e     lea.l    -98(a6), a0                         
02e2  2208         move.l   a0, d1                              
02e4  4ead007a     jsr      $7a(a5)                             ; -> CODE1:2ed8 (jt 11)
02e8  41eefeae     lea.l    -338(a6), a0                        
02ec  2008         move.l   a0, d0                              
02ee  41eeff9e     lea.l    -98(a6), a0                         
02f2  2208         move.l   a0, d1                              
02f4  4ead0062     jsr      $62(a5)                             ; -> CODE1:5e0e (jt 8)
02f8  41eefe72     lea.l    -398(a6), a0                        
02fc  2008         move.l   a0, d0                              
02fe  41fa06c3     lea.l    $9c3(pc), a0                        ; pc -> 09c3 " units."
0302  2208         move.l   a0, d1                              
0304  4ead018a     jsr      $18a(a5)                            ; -> CODE1:5dda (jt 45)
0308  41eefeae     lea.l    -338(a6), a0                        
030c  2008         move.l   a0, d0                              
030e  41eefe72     lea.l    -398(a6), a0                        
0312  2208         move.l   a0, d1                              
0314  4ead0062     jsr      $62(a5)                             ; -> CODE1:5e0e (jt 8)
0318  4efa001e     jmp      $338(pc)                            ; pc -> 0338
031c  41eeff62     lea.l    -158(a6), a0                        
0320  2008         move.l   a0, d0                              
0322  41fa0686     lea.l    $9aa(pc), a0                        ; pc -> 09aa "No objects on the scope."
0326  2208         move.l   a0, d1                              
0328  4ead018a     jsr      $18a(a5)                            ; -> CODE1:5dda (jt 45)
032c  422efeae     clr.b    -338(a6)                            
0330  422efeea     clr.b    -278(a6)                            
0334  422eff26     clr.b    -218(a6)                            
0338  4efa001e     jmp      $358(pc)                            ; pc -> 0358
033c  41eeff62     lea.l    -158(a6), a0                        
0340  2008         move.l   a0, d0                              
0342  41fa072b     lea.l    $a6f(pc), a0                        ; pc -> 0a6f "Sub to deep for radar to operate."
0346  2208         move.l   a0, d1                              
0348  4ead018a     jsr      $18a(a5)                            ; -> CODE1:5dda (jt 45)
034c  422efeae     clr.b    -338(a6)                            
0350  422efeea     clr.b    -278(a6)                            
0354  422eff26     clr.b    -218(a6)                            
0358  4efa001e     jmp      $378(pc)                            ; pc -> 0378
035c  41eeff62     lea.l    -158(a6), a0                        
0360  2008         move.l   a0, d0                              
0362  41fa0621     lea.l    $985(pc), a0                        ; pc -> 0985 "Radar damaged."
0366  2208         move.l   a0, d1                              
0368  4ead018a     jsr      $18a(a5)                            ; -> CODE1:5dda (jt 45)
036c  422efeae     clr.b    -338(a6)                            
0370  422efeea     clr.b    -278(a6)                            
0374  422eff26     clr.b    -218(a6)                            
0378  41eeff62     lea.l    -158(a6), a0                        
037c  2008         move.l   a0, d0                              
037e  4ead00a2     jsr      $a2(a5)                             ; -> CODE1:01ee (jt 16)
0382  2f08         move.l   a0, -(a7)                           
0384  41eeff26     lea.l    -218(a6), a0                        
0388  2008         move.l   a0, d0                              
038a  4ead00a2     jsr      $a2(a5)                             ; -> CODE1:01ee (jt 16)
038e  2f08         move.l   a0, -(a7)                           
0390  41eefeea     lea.l    -278(a6), a0                        
0394  2008         move.l   a0, d0                              
0396  4ead00a2     jsr      $a2(a5)                             ; -> CODE1:01ee (jt 16)
039a  2f08         move.l   a0, -(a7)                           
039c  41eefeae     lea.l    -338(a6), a0                        
03a0  2008         move.l   a0, d0                              
03a2  4ead00a2     jsr      $a2(a5)                             ; -> CODE1:01ee (jt 16)
03a6  2f08         move.l   a0, -(a7)                           
03a8  a98b         _ParamText                                   ; trap $a98b
03aa  41eeff62     lea.l    -158(a6), a0                        
03ae  2008         move.l   a0, d0                              
03b0  4ead0032     jsr      $32(a5)                             ; -> CODE1:020a (jt 2)
03b4  41eeff26     lea.l    -218(a6), a0                        
03b8  2008         move.l   a0, d0                              
03ba  4ead0032     jsr      $32(a5)                             ; -> CODE1:020a (jt 2)
03be  41eefeea     lea.l    -278(a6), a0                        
03c2  2008         move.l   a0, d0                              
03c4  4ead0032     jsr      $32(a5)                             ; -> CODE1:020a (jt 2)
03c8  41eefeae     lea.l    -338(a6), a0                        
03cc  2008         move.l   a0, d0                              
03ce  4ead0032     jsr      $32(a5)                             ; -> CODE1:020a (jt 2)
03d2  42a7         clr.l    -(a7)                               
03d4  486efff2     pea.l    -14(a6)                             
03d8  a991         _ModalDialog                                 ; trap $a991
03da  42a7         clr.l    -(a7)                               
03dc  42a7         clr.l    -(a7)                               
03de  42a7         clr.l    -(a7)                               
03e0  42a7         clr.l    -(a7)                               
03e2  a98b         _ParamText                                   ; trap $a98b
03e4  2f2efff4     move.l   -12(a6), -(a7)                      
03e8  a983         _DisposDialog                                ; trap $a983
03ea  4e5e         unlk     a6                                  
03ec  588f         addq.l   #4, a7                              
03ee  4e75         rts                                          

; ---- CODE8:03f0 ----
03f0  42a7         clr.l    -(a7)                               
03f2  4e56fe82     link.w   a6, #65154                          
03f6  2d40fff8     move.l   d0, -8(a6)                          
03fa  42aefe82     clr.l    -382(a6)                            
03fe  42a7         clr.l    -(a7)                               
0400  3f3c07d2     move.w   #2002, -(a7)                        
0404  42a7         clr.l    -(a7)                               
0406  2f3cffffffff move.l   #4294967295, -(a7)                  
040c  a97c         _GetNewDialog                                ; trap $a97c
040e  205f         movea.l  (a7)+, a0                           
0410  2d48fff4     move.l   a0, -12(a6)                         
0414  2f2efff4     move.l   -12(a6), -(a7)                      
0418  a873         _SetPort                                     ; trap $a873
041a  422efec6     clr.b    -314(a6)                            
041e  422eff02     clr.b    -254(a6)                            
0422  422eff3e     clr.b    -194(a6)                            
0426  422eff7a     clr.b    -134(a6)                            
042a  206efff8     movea.l  -8(a6), a0                          
042e  4a2804a9     tst.b    1193(a0)                            
0432  67000016     beq.w    $44a                                
0436  41eeff7a     lea.l    -134(a6), a0                        
043a  2008         move.l   a0, d0                              
043c  41fa05a7     lea.l    $9e5(pc), a0                        ; pc -> 09e5 "Battery charging. "
0440  2208         move.l   a0, d1                              
0442  4ead018a     jsr      $18a(a5)                            ; -> CODE1:5dda (jt 45)
0446  4efa0062     jmp      $4aa(pc)                            ; pc -> 04aa
044a  206efff8     movea.l  -8(a6), a0                          
044e  4aa80426     tst.l    1062(a0)                            
0452  6e000016     bgt.w    $46a                                
0456  41eeff7a     lea.l    -134(a6), a0                        
045a  2008         move.l   a0, d0                              
045c  41fa0484     lea.l    $8e2(pc), a0                        ; pc -> 08e2 "Battery dead. "
0460  2208         move.l   a0, d1                              
0462  4ead018a     jsr      $18a(a5)                            ; -> CODE1:5dda (jt 45)
0466  4efa0042     jmp      $4aa(pc)                            ; pc -> 04aa
046a  206efff8     movea.l  -8(a6), a0                          
046e  226efff8     movea.l  -8(a6), a1                          
0472  20280426     move.l   1062(a0), d0                        
0476  b0a9042e     cmp.l    1070(a1), d0                        
047a  6e000016     bgt.w    $492                                
047e  41eeff7a     lea.l    -134(a6), a0                        
0482  2008         move.l   a0, d0                              
0484  41fa04e0     lea.l    $966(pc), a0                        ; pc -> 0966 "Battery low. "
0488  2208         move.l   a0, d1                              
048a  4ead018a     jsr      $18a(a5)                            ; -> CODE1:5dda (jt 45)
048e  4efa001a     jmp      $4aa(pc)                            ; pc -> 04aa
0492  4a2debea     tst.b    -$1416(a5)                          
0496  67000012     beq.w    $4aa                                
049a  41eeff7a     lea.l    -134(a6), a0                        
049e  2008         move.l   a0, d0                              
04a0  41fa05ef     lea.l    $a91(pc), a0                        ; pc -> 0a91 "Battery damaged. "
04a4  2208         move.l   a0, d1                              
04a6  4ead018a     jsr      $18a(a5)                            ; -> CODE1:5dda (jt 45)
04aa  206efff8     movea.l  -8(a6), a0                          
04ae  4aa80446     tst.l    1094(a0)                            
04b2  6e000016     bgt.w    $4ca                                
04b6  41eeff3e     lea.l    -194(a6), a0                        
04ba  2008         move.l   a0, d0                              
04bc  41fa049b     lea.l    $959(pc), a0                        ; pc -> 0959 "Fuel empty. "
04c0  2208         move.l   a0, d1                              
04c2  4ead018a     jsr      $18a(a5)                            ; -> CODE1:5dda (jt 45)
04c6  4efa0042     jmp      $50a(pc)                            ; pc -> 050a
04ca  4a2debe9     tst.b    -$1417(a5)                          
04ce  67000016     beq.w    $4e6                                
04d2  41eeff3e     lea.l    -194(a6), a0                        
04d6  2008         move.l   a0, d0                              
04d8  41fa0417     lea.l    $8f1(pc), a0                        ; pc -> 08f1 "Fuel leaking. "
04dc  2208         move.l   a0, d1                              
04de  4ead018a     jsr      $18a(a5)                            ; -> CODE1:5dda (jt 45)
04e2  4efa0026     jmp      $50a(pc)                            ; pc -> 050a
04e6  206efff8     movea.l  -8(a6), a0                          
04ea  226efff8     movea.l  -8(a6), a1                          
04ee  20280446     move.l   1094(a0), d0                        
04f2  b0a9044e     cmp.l    1102(a1), d0                        
04f6  6e000012     bgt.w    $50a                                
04fa  41eeff3e     lea.l    -194(a6), a0                        
04fe  2008         move.l   a0, d0                              
0500  41fa0478     lea.l    $97a(pc), a0                        ; pc -> 097a "Fuel low. "
0504  2208         move.l   a0, d1                              
0506  4ead018a     jsr      $18a(a5)                            ; -> CODE1:5dda (jt 45)
050a  206efff8     movea.l  -8(a6), a0                          
050e  0ca800002710 cmpi.l   #10000, 1126(a0)                    
0516  6e000012     bgt.w    $52a                                
051a  41eeff02     lea.l    -254(a6), a0                        
051e  2008         move.l   a0, d0                              
0520  41fa04ff     lea.l    $a21(pc), a0                        ; pc -> 0a21 "O2 low."
0524  2208         move.l   a0, d1                              
0526  4ead018a     jsr      $18a(a5)                            ; -> CODE1:5dda (jt 45)
052a  41eeff7a     lea.l    -134(a6), a0                        
052e  2008         move.l   a0, d0                              
0530  41eeff3e     lea.l    -194(a6), a0                        
0534  2208         move.l   a0, d1                              
0536  4ead0062     jsr      $62(a5)                             ; -> CODE1:5e0e (jt 8)
053a  41eeff7a     lea.l    -134(a6), a0                        
053e  2008         move.l   a0, d0                              
0540  41eeff02     lea.l    -254(a6), a0                        
0544  2208         move.l   a0, d1                              
0546  4ead0062     jsr      $62(a5)                             ; -> CODE1:5e0e (jt 8)
054a  422eff02     clr.b    -254(a6)                            
054e  422eff3e     clr.b    -194(a6)                            
0552  4a2debed     tst.b    -$1413(a5)                          
0556  67000012     beq.w    $56a                                
055a  41eeff3e     lea.l    -194(a6), a0                        
055e  2008         move.l   a0, d0                              
0560  41fa0432     lea.l    $994(pc), a0                        ; pc -> 0994 "Dive planes damaged. "
0564  2208         move.l   a0, d1                              
0566  4ead018a     jsr      $18a(a5)                            ; -> CODE1:5dda (jt 45)
056a  4a2debec     tst.b    -$1414(a5)                          
056e  67000012     beq.w    $582                                
0572  41eeff02     lea.l    -254(a6), a0                        
0576  2008         move.l   a0, d0                              
0578  41fa04ce     lea.l    $a48(pc), a0                        ; pc -> 0a48 "Rudder damaged."
057c  2208         move.l   a0, d1                              
057e  4ead018a     jsr      $18a(a5)                            ; -> CODE1:5dda (jt 45)
0582  41eeff3e     lea.l    -194(a6), a0                        
0586  2008         move.l   a0, d0                              
0588  41eeff02     lea.l    -254(a6), a0                        
058c  2208         move.l   a0, d1                              
058e  4ead0062     jsr      $62(a5)                             ; -> CODE1:5e0e (jt 8)
0592  422eff02     clr.b    -254(a6)                            
0596  0cad00002328 cmpi.l   #9000, -$1442(a5)                   
059e  6f14         ble.b    $5b4                                
05a0  206efff8     movea.l  -8(a6), a0                          
05a4  0ca800007530 cmpi.l   #30000, 932(a0)                     
05ac  6c06         bge.b    $5b4                                
05ae  103c0001     move.b   #1, d0                              
05b2  6002         bra.b    $5b6                                
05b4  4200         clr.b    d0                                  
05b6  4a00         tst.b    d0                                  
05b8  670c         beq.b    $5c6                                
05ba  4aadec02     tst.l    -$13fe(a5)                          
05be  6606         bne.b    $5c6                                
05c0  103c0001     move.b   #1, d0                              
05c4  6002         bra.b    $5c8                                
05c6  4200         clr.b    d0                                  
05c8  4a00         tst.b    d0                                  
05ca  67000016     beq.w    $5e2                                
05ce  41eeff02     lea.l    -254(a6), a0                        
05d2  2008         move.l   a0, d0                              
05d4  41fa02f6     lea.l    $8cc(pc), a0                        ; pc -> 08cc "We've been detected. "
05d8  2208         move.l   a0, d1                              
05da  4ead018a     jsr      $18a(a5)                            ; -> CODE1:5dda (jt 45)
05de  4efa006a     jmp      $64a(pc)                            ; pc -> 064a
05e2  4aadebbe     tst.l    -$1442(a5)                          
05e6  6f14         ble.b    $5fc                                
05e8  206efff8     movea.l  -8(a6), a0                          
05ec  0ca800007530 cmpi.l   #30000, 932(a0)                     
05f4  6c06         bge.b    $5fc                                
05f6  103c0001     move.b   #1, d0                              
05fa  6002         bra.b    $5fe                                
05fc  4200         clr.b    d0                                  
05fe  4a00         tst.b    d0                                  
0600  670c         beq.b    $60e                                
0602  4aadec02     tst.l    -$13fe(a5)                          
0606  6606         bne.b    $60e                                
0608  103c0001     move.b   #1, d0                              
060c  6002         bra.b    $610                                
060e  4200         clr.b    d0                                  
0610  4a00         tst.b    d0                                  
0612  67000016     beq.w    $62a                                
0616  41eeff02     lea.l    -254(a6), a0                        
061a  2008         move.l   a0, d0                              
061c  41fa03ad     lea.l    $9cb(pc), a0                        ; pc -> 09cb "We might have lost them. "
0620  2208         move.l   a0, d1                              
0622  4ead018a     jsr      $18a(a5)                            ; -> CODE1:5dda (jt 45)
0626  4efa0022     jmp      $64a(pc)                            ; pc -> 064a
062a  206efff8     movea.l  -8(a6), a0                          
062e  0ca800007530 cmpi.l   #30000, 932(a0)                     
0636  6d000012     blt.w    $64a                                
063a  41eeff02     lea.l    -254(a6), a0                        
063e  2008         move.l   a0, d0                              
0640  41fa02d6     lea.l    $918(pc), a0                        ; pc -> 0918 "Extreme Pressure on outer hull."
0644  2208         move.l   a0, d1                              
0646  4ead018a     jsr      $18a(a5)                            ; -> CODE1:5dda (jt 45)
064a  4aadeb92     tst.l    -$146e(a5)                          
064e  6f10         ble.b    $660                                
0650  0cad00000014 cmpi.l   #20, -$146e(a5)                     
0658  6c06         bge.b    $660                                
065a  103c0001     move.b   #1, d0                              
065e  6002         bra.b    $662                                
0660  4200         clr.b    d0                                  
0662  4a00         tst.b    d0                                  
0664  67000016     beq.w    $67c                                
0668  41eefec6     lea.l    -314(a6), a0                        
066c  2008         move.l   a0, d0                              
066e  41fa02d4     lea.l    $944(pc), a0                        ; pc -> 0944 "Sub lightly damaged."
0672  2208         move.l   a0, d1                              
0674  4ead018a     jsr      $18a(a5)                            ; -> CODE1:5dda (jt 45)
0678  4efa008a     jmp      $704(pc)                            ; pc -> 0704
067c  0cad00000013 cmpi.l   #19, -$146e(a5)                     
0684  6f10         ble.b    $696                                
0686  0cad0000001e cmpi.l   #30, -$146e(a5)                     
068e  6c06         bge.b    $696                                
0690  103c0001     move.b   #1, d0                              
0694  6002         bra.b    $698                                
0696  4200         clr.b    d0                                  
0698  4a00         tst.b    d0                                  
069a  67000016     beq.w    $6b2                                
069e  41eefec6     lea.l    -314(a6), a0                        
06a2  2008         move.l   a0, d0                              
06a4  41fa025a     lea.l    $900(pc), a0                        ; pc -> 0900 "Sub moderately damaged."
06a8  2208         move.l   a0, d1                              
06aa  4ead018a     jsr      $18a(a5)                            ; -> CODE1:5dda (jt 45)
06ae  4efa0054     jmp      $704(pc)                            ; pc -> 0704
06b2  0cad0000001d cmpi.l   #29, -$146e(a5)                     
06ba  6f10         ble.b    $6cc                                
06bc  0cad00000028 cmpi.l   #40, -$146e(a5)                     
06c4  6c06         bge.b    $6cc                                
06c6  103c0001     move.b   #1, d0                              
06ca  6002         bra.b    $6ce                                
06cc  4200         clr.b    d0                                  
06ce  4a00         tst.b    d0                                  
06d0  67000016     beq.w    $6e8                                
06d4  41eefec6     lea.l    -314(a6), a0                        
06d8  2008         move.l   a0, d0                              
06da  41fa034d     lea.l    $a29(pc), a0                        ; pc -> 0a29 "Sub heavily damaged."
06de  2208         move.l   a0, d1                              
06e0  4ead018a     jsr      $18a(a5)                            ; -> CODE1:5dda (jt 45)
06e4  4efa001e     jmp      $704(pc)                            ; pc -> 0704
06e8  0cad00000027 cmpi.l   #39, -$146e(a5)                     
06f0  6f000012     ble.w    $704                                
06f4  41eefec6     lea.l    -314(a6), a0                        
06f8  2008         move.l   a0, d0                              
06fa  41fa035c     lea.l    $a58(pc), a0                        ; pc -> 0a58 "Extreme damage to sub."
06fe  2208         move.l   a0, d1                              
0700  4ead018a     jsr      $18a(a5)                            ; -> CODE1:5dda (jt 45)
0704  4a2eff7a     tst.b    -134(a6)                            
0708  6604         bne.b    $70e                                
070a  4a2eff3e     tst.b    -194(a6)                            
070e  6604         bne.b    $714                                
0710  4a2eff02     tst.b    -254(a6)                            
0714  6604         bne.b    $71a                                
0716  4a2efec6     tst.b    -314(a6)                            
071a  66000012     bne.w    $72e                                
071e  41eeff7a     lea.l    -134(a6), a0                        
0722  2008         move.l   a0, d0                              
0724  41fa0384     lea.l    $aaa(pc), a0                        ; pc -> 0aaa "All secure Captain."
0728  2208         move.l   a0, d1                              
072a  4ead018a     jsr      $18a(a5)                            ; -> CODE1:5dda (jt 45)
072e  4a2eff7a     tst.b    -134(a6)                            
0732  6600003a     bne.w    $76e                                
0736  41eeff7a     lea.l    -134(a6), a0                        
073a  2008         move.l   a0, d0                              
073c  41eeff3e     lea.l    -194(a6), a0                        
0740  2208         move.l   a0, d1                              
0742  4ead018a     jsr      $18a(a5)                            ; -> CODE1:5dda (jt 45)
0746  41eeff3e     lea.l    -194(a6), a0                        
074a  2008         move.l   a0, d0                              
074c  41eeff02     lea.l    -254(a6), a0                        
0750  2208         move.l   a0, d1                              
0752  4ead018a     jsr      $18a(a5)                            ; -> CODE1:5dda (jt 45)
0756  41eeff02     lea.l    -254(a6), a0                        
075a  2008         move.l   a0, d0                              
075c  41eefec6     lea.l    -314(a6), a0                        
0760  2208         move.l   a0, d1                              
0762  4ead018a     jsr      $18a(a5)                            ; -> CODE1:5dda (jt 45)
0766  422efec6     clr.b    -314(a6)                            
076a  4efaffc2     jmp      $72e(pc)                            ; pc -> 072e
076e  41eefe8a     lea.l    -374(a6), a0                        
0772  2008         move.l   a0, d0                              
0774  41eeff3e     lea.l    -194(a6), a0                        
0778  2208         move.l   a0, d1                              
077a  4ead018a     jsr      $18a(a5)                            ; -> CODE1:5dda (jt 45)
077e  41eefe8a     lea.l    -374(a6), a0                        
0782  2008         move.l   a0, d0                              
0784  41eeff02     lea.l    -254(a6), a0                        
0788  2208         move.l   a0, d1                              
078a  4ead0062     jsr      $62(a5)                             ; -> CODE1:5e0e (jt 8)
078e  41eefe8a     lea.l    -374(a6), a0                        
0792  2008         move.l   a0, d0                              
0794  41eefec6     lea.l    -314(a6), a0                        
0798  2208         move.l   a0, d1                              
079a  4ead0062     jsr      $62(a5)                             ; -> CODE1:5e0e (jt 8)
079e  4a2efe8a     tst.b    -374(a6)                            
07a2  67000032     beq.w    $7d6                                
07a6  4a2eff3e     tst.b    -194(a6)                            
07aa  6600002a     bne.w    $7d6                                
07ae  41eeff3e     lea.l    -194(a6), a0                        
07b2  2008         move.l   a0, d0                              
07b4  41eeff02     lea.l    -254(a6), a0                        
07b8  2208         move.l   a0, d1                              
07ba  4ead018a     jsr      $18a(a5)                            ; -> CODE1:5dda (jt 45)
07be  41eeff02     lea.l    -254(a6), a0                        
07c2  2008         move.l   a0, d0                              
07c4  41eefec6     lea.l    -314(a6), a0                        
07c8  2208         move.l   a0, d1                              
07ca  4ead018a     jsr      $18a(a5)                            ; -> CODE1:5dda (jt 45)
07ce  422efec6     clr.b    -314(a6)                            
07d2  4efaffd2     jmp      $7a6(pc)                            ; pc -> 07a6
07d6  422efe8a     clr.b    -374(a6)                            
07da  41eefe8a     lea.l    -374(a6), a0                        
07de  2008         move.l   a0, d0                              
07e0  41eeff02     lea.l    -254(a6), a0                        
07e4  2208         move.l   a0, d1                              
07e6  4ead0062     jsr      $62(a5)                             ; -> CODE1:5e0e (jt 8)
07ea  41eefe8a     lea.l    -374(a6), a0                        
07ee  2008         move.l   a0, d0                              
07f0  41eefec6     lea.l    -314(a6), a0                        
07f4  2208         move.l   a0, d1                              
07f6  4ead0062     jsr      $62(a5)                             ; -> CODE1:5e0e (jt 8)
07fa  4a2efe8a     tst.b    -374(a6)                            
07fe  67000022     beq.w    $822                                
0802  4a2eff02     tst.b    -254(a6)                            
0806  6600001a     bne.w    $822                                
080a  41eeff02     lea.l    -254(a6), a0                        
080e  2008         move.l   a0, d0                              
0810  41eefec6     lea.l    -314(a6), a0                        
0814  2208         move.l   a0, d1                              
0816  4ead018a     jsr      $18a(a5)                            ; -> CODE1:5dda (jt 45)
081a  422efec6     clr.b    -314(a6)                            
081e  4efaffe2     jmp      $802(pc)                            ; pc -> 0802
0822  41eeff7a     lea.l    -134(a6), a0                        
0826  2008         move.l   a0, d0                              
0828  4ead00a2     jsr      $a2(a5)                             ; -> CODE1:01ee (jt 16)
082c  2f08         move.l   a0, -(a7)                           
082e  41eeff3e     lea.l    -194(a6), a0                        
0832  2008         move.l   a0, d0                              
0834  4ead00a2     jsr      $a2(a5)                             ; -> CODE1:01ee (jt 16)
0838  2f08         move.l   a0, -(a7)                           
083a  41eeff02     lea.l    -254(a6), a0                        
083e  2008         move.l   a0, d0                              
0840  4ead00a2     jsr      $a2(a5)                             ; -> CODE1:01ee (jt 16)
0844  2f08         move.l   a0, -(a7)                           
0846  41eefec6     lea.l    -314(a6), a0                        
084a  2008         move.l   a0, d0                              
084c  4ead00a2     jsr      $a2(a5)                             ; -> CODE1:01ee (jt 16)
0850  2f08         move.l   a0, -(a7)                           
0852  a98b         _ParamText                                   ; trap $a98b
0854  41eeff7a     lea.l    -134(a6), a0                        
0858  2008         move.l   a0, d0                              
085a  4ead0032     jsr      $32(a5)                             ; -> CODE1:020a (jt 2)
085e  41eeff3e     lea.l    -194(a6), a0                        
0862  2008         move.l   a0, d0                              
0864  4ead0032     jsr      $32(a5)                             ; -> CODE1:020a (jt 2)
0868  41eeff02     lea.l    -254(a6), a0                        
086c  2008         move.l   a0, d0                              
086e  4ead0032     jsr      $32(a5)                             ; -> CODE1:020a (jt 2)
0872  41eefec6     lea.l    -314(a6), a0                        
0876  2008         move.l   a0, d0                              
0878  4ead0032     jsr      $32(a5)                             ; -> CODE1:020a (jt 2)
087c  42a7         clr.l    -(a7)                               
087e  486efff2     pea.l    -14(a6)                             
0882  a991         _ModalDialog                                 ; trap $a991
0884  42a7         clr.l    -(a7)                               
0886  42a7         clr.l    -(a7)                               
0888  42a7         clr.l    -(a7)                               
088a  42a7         clr.l    -(a7)                               
088c  a98b         _ParamText                                   ; trap $a98b
088e  2f2efff4     move.l   -12(a6), -(a7)                      
0892  a983         _DisposDialog                                ; trap $a983
0894  4e5e         unlk     a6                                  
0896  588f         addq.l   #4, a7                              
0898  4e75         rts                                          
089a  206f626a6563 dc.b " object on the scope. Nearest object..." 
08c2  206b6e6f7473 dc.b " knots..."                             
08cc  576527766520 dc.b "We've been detected. "                 
08e2  426174746572 dc.b "Battery dead. "                        
08f1  4675656c206c dc.b "Fuel leaking. "                        
0900  537562206d6f dc.b "Sub moderately damaged."               
0918  45787472656d dc.b "Extreme Pressure on outer hull."       
0938  48656164696e dc.b "Heading is "                           
0944  537562206c69 dc.b "Sub lightly damaged."                  
0959  4675656c2065 dc.b "Fuel empty. "                          
0966  426174746572 dc.b "Battery low. "                         
0974  20a1         move.l   -(a1), (a0)                         
0976  2e2e2e00     move.l   11776(a6), d7                       
097a  4675656c206c not.w    $206c(a5, invalid.w)                
0980  6f77         ble.b    $9f9                                
0982  2e20         move.l   -(a0), d7                           
0984  00526164     ori.w    #24932, (a2)                        
0988  6172         bsr.b    $9fc                                
098a  2064         movea.l  -(a4), a0                           
098c  616d         bsr.b    $9fb                                
098e  6167         bsr.b    $9f7                                
0990  6564         bcs.b    $9f6                                
0992  2e00         move.l   d0, d7                              
0994  44697665     neg.w    30309(a1)                           
0998  20706c61     movea.l  $61(a0, d6.l), a0                   
099c  6e65         bgt.b    $a03                                
099e  7320         dc.w $7320                                   
09a0  6461         bcc.b    $a03                                
09a2  6d61         blt.b    $a05                                
09a4  6765         beq.b    $a0b                                
09a6  642e         bcc.b    $9d6                                
09a8  2000         move.l   d0, d0                              
09aa  4e6f         move     usp, a7                             
09ac  206f626a     movea.l  25194(a7), a0                       
09b0  6563         bcs.b    $a15                                
09b2  7473         moveq    #115, d2                            
09b4  206f6e20     movea.l  28192(a7), a0                       
09b8  7468         moveq    #104, d2                            
09ba  6520         bcs.b    $9dc                                
09bc  7363         dc.w $7363                                   
09be  6f70         ble.b    $a30                                
09c0  652e         bcs.b    $9f0                                
09c2  0020756e     ori.b    #110, -(a0)                         
09c6  6974         bvs.b    $a3c                                
09c8  732e         dc.w $732e                                   
09ca  00576520     ori.w    #25888, (a7)                        
09ce  6d69         blt.b    $a39                                
09d0  6768         beq.b    $a3a                                
09d2  7420         moveq    #32, d2                             
09d4  6861         bvc.b    $a37                                
09d6  7665         moveq    #101, d3                            
09d8  206c6f73     movea.l  28531(a4), a0                       
09dc  7420         moveq    #32, d2                             
09de  7468         moveq    #104, d2                            
09e0  656d         bcs.b    $a4f                                
09e2  2e20         move.l   -(a0), d7                           
09e4  00426174     ori.w    #24948, d2                          
09e8  7465         moveq    #101, d2                            
09ea  7279         moveq    #121, d1                            
09ec  2063         movea.l  -(a3), a0                           
09ee  6861         bvc.b    $a51                                
09f0  7267         moveq    #103, d1                            
09f2  696e         bvs.b    $a62                                
09f4  672e         beq.b    $a24                                
09f6  2000         move.l   d0, d0                              
09f8  206f626a     movea.l  25194(a7), a0                       

; ---- CODE8:09fc ----
09fc  6563         bcs.b    $a61                                
09fe  7473         moveq    #115, d2                            
0a00  206f6e20     movea.l  28192(a7), a0                       
0a04  7468         moveq    #104, d2                            
0a06  6520         bcs.b    $a28                                
0a08  7363         dc.w $7363                                   
0a0a  6f70         ble.b    $a7c                                
0a0c  652e         bcs.b    $a3c                                
0a0e  204e         movea.l  a6, a0                              
0a10  6561         bcs.b    $a73                                
0a12  7265         moveq    #101, d1                            
0a14  7374         dc.w $7374                                   
0a16  206f626a     movea.l  25194(a7), a0                       
0a1a  6563         bcs.b    $a7f                                
0a1c  742e         moveq    #46, d2                             
0a1e  2e2e004f     move.l   79(a6), d7                          
0a22  3220         move.w   -(a0), d1                           
0a24  6c6f         bge.b    $a95                                
0a26  772e         dc.w $772e                                   
0a28  00537562     ori.w    #30050, (a3)                        
0a2c  20686561     movea.l  25953(a0), a0                       
0a30  7669         moveq    #105, d3                            
0a32  6c79         bge.b    $aad                                
0a34  2064         movea.l  -(a4), a0                           
0a36  616d         bsr.b    $aa5                                
0a38  6167         bsr.b    $aa1                                
0a3a  6564         bcs.b    $aa0                                
0a3c  2e00         move.l   d0, d7                              
0a3e  537065656420 subq.w   #1, ([$6420, a0])                   
0a44  6973         bvs.b    $ab9                                
0a46  2000         move.l   d0, d0                              
0a48  52756464     addq.w   #1, $64(a5, d6.w)                   
0a4c  6572         bcs.b    $ac0                                
0a4e  2064         movea.l  -(a4), a0                           
0a50  616d         bsr.b    $abf                                
0a52  6167         bsr.b    $abb                                
0a54  6564         bcs.b    $aba                                
0a56  2e00         move.l   d0, d7                              
0a58  4578         dc.w $4578                                   
0a5a  7472         moveq    #114, d2                            
0a5c  656d         bcs.b    $acb                                
0a5e  6520         bcs.b    $a80                                
0a60  6461         bcc.b    $ac3                                
0a62  6d61         blt.b    $ac5                                
0a64  6765         beq.b    $acb                                
0a66  20746f207375 movea.l  $7375(a4, d6.l * 8), a0             
0a6c  622e         bhi.b    $a9c                                
0a6e  00537562     ori.w    #30050, (a3)                        
0a72  20746f206465 movea.l  $6465(a4, d6.l * 8), a0             
0a78  6570         bcs.b    $aea                                
0a7a  2066         movea.l  -(a6), a0                           
0a7c  6f72         ble.b    $af0                                
0a7e  207261646172 movea.l  $6172(a2, invalid.w), a0            
0a84  20746f206f70 movea.l  $6f70(a4, d6.l * 8), a0             
0a8a  6572         bcs.b    $afe                                
0a8c  6174         bsr.b    $b02                                
0a8e  652e         bcs.b    $abe                                
0a90  00426174     ori.w    #24948, d2                          
0a94  7465         moveq    #101, d2                            
0a96  7279         moveq    #121, d1                            
0a98  2064         movea.l  -(a4), a0                           
0a9a  616d         bsr.b    $b09                                
0a9c  6167         bsr.b    $b05                                
0a9e  6564         bcs.b    $b04                                
0aa0  2e20         move.l   -(a0), d7                           
0aa2  0052616e     ori.w    #24942, (a2)                        
0aa6  6765         beq.b    $b0d                                
0aa8  2000         move.l   d0, d0                              
0aaa  416c         dc.w $416c                                   
0aac  6c20         bge.b    $ace                                
0aae  7365         dc.w $7365                                   
0ab0  6375         bls.b    $b27                                
0ab2  7265         moveq    #101, d1                            
0ab4  2043         movea.l  d3, a0                              
0ab6  6170         bsr.b    $b28                                
0ab8  7461         moveq    #97, d2                             
0aba  696e         bvs.b    $b2a                                
0abc  2e00         move.l   d0, d7                              
