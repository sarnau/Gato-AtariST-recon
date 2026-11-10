
; ---- CODE1:0000 ----
0000  42a7         clr.l    -(a7)                               
0002  4e56ffe0     link.w   a6, #65504                          
0006  6126         bsr.b    $2e                                 
0008  200d         move.l   a5, d0                              
000a  5980         subq.l   #4, d0                              
000c  2f00         move.l   d0, -(a7)                           
000e  044000ca     subi.w   #202, d0                            
0012  2b40fefc     move.l   d0, -$104(a5)                       
0016  a86e         _InitGraf                                    ; trap $a86e
0018  a8fe         _InitFonts                                   ; trap $a8fe
001a  a912         _InitWindows                                 ; trap $a912
001c  4eba00f4     jsr      $112(pc)                            ; pc -> 0112
0020  4a80         tst.l    d0                                  
0022  6604         bne.b    $28                                 
0024  4eba0518     jsr      $53e(pc)                            ; pc -> 053e
0028  a9f4         _ExitToShell                                 ; trap $a9f4
002a  00000000     ori.b    #0, d0                              

; ---- CODE1:002e ----
002e  42a7         clr.l    -(a7)                               
0030  2f3c434f4445 move.l   #1129268293, -(a7)                  
0036  3f3c00ff     move.w   #255, -(a7)                         
003a  a9a0         _GetResource                                 ; trap $a9a0
003c  201f         move.l   (a7)+, d0                           
003e  670000d0     beq.w    $110                                
0042  2f00         move.l   d0, -(a7)                           
0044  42a7         clr.l    -(a7)                               
0046  2f3c434f4445 move.l   #1129268293, -(a7)                  
004c  3f3c0001     move.w   #1, -(a7)                           
0050  a9a0         _GetResource                                 ; trap $a9a0
0052  41faffd6     lea.l    $2a(pc), a0                         ; pc -> 002a
0056  225f         movea.l  (a7)+, a1                           
0058  2011         move.l   (a1), d0                            
005a  028000ffffff andi.l   #16777215, d0                       
0060  5880         addq.l   #4, d0                              
0062  2080         move.l   d0, (a0)                            
0064  205f         movea.l  (a7)+, a0                           
0066  2848         movea.l  a0, a4                              
0068  a025         _GetHandleSize                               ; trap $a025
006a  2800         move.l   d0, d4                              
006c  5d84         subq.l   #6, d4                              
006e  a029         _HLock                                       ; trap $a029
0070  2050         movea.l  (a0), a0                            
0072  3218         move.w   (a0)+, d1                           
0074  0241007f     andi.w   #127, d1                            
0078  3418         move.w   (a0)+, d2                           
007a  3618         move.w   (a0)+, d3                           
007c  48c2         ext.l    d2                                  
007e  48c3         ext.l    d3                                  
0080  264d         movea.l  a5, a3                              
0082  97c2         suba.l   d2, a3                              
0084  97c3         suba.l   d3, a3                              
0086  244d         movea.l  a5, a2                              
0088  3e01         move.w   d1, d7                              
008a  0241000e     andi.w   #14, d1                             
008e  67000010     beq.w    $a0                                 
0092  2003         move.l   d3, d0                              
0094  a11e         _NewPtr                                      ; trap $a11e
0096  6666         bne.b    $fe                                 
0098  2648         movea.l  a0, a3                              
009a  2448         movea.l  a0, a2                              
009c  d5c2         adda.l   d2, a2                              
009e  d5c3         adda.l   d3, a2                              
00a0  3003         move.w   d3, d0                              
00a2  e248         lsr.w    #1, d0                              
00a4  5340         subq.w   #1, d0                              
00a6  6b06         bmi.b    $ae                                 
00a8  425b         clr.w    (a3)+                               
00aa  4efafff8     jmp      $a4(pc)                             ; pc -> 00a4
00ae  2054         movea.l  (a4), a0                            
00b0  5c48         addq.w   #6, a0                              
00b2  5184         subq.l   #8, d4                              
00b4  6b48         bmi.b    $fe                                 
00b6  2018         move.l   (a0)+, d0                           
00b8  2218         move.l   (a0)+, d1                           
00ba  3a00         move.w   d0, d5                              
00bc  4840         swap     d0                                  
00be  e048         lsr.w    #8, d0                              
00c0  3c00         move.w   d0, d6                              
00c2  e408         lsr.b    #2, d0                              
00c4  6700000e     beq.w    $d4                                 
00c8  5300         subq.b   #1, d0                              
00ca  672a         beq.b    $f6                                 
00cc  227aff5c     movea.l  $2a(pc), a1                         ; pc -> 002a
00d0  d3c1         adda.l   d1, a1                              
00d2  2209         move.l   a1, d1                              
00d4  02460003     andi.w   #3, d6                              
00d8  6714         beq.b    $ee                                 
00da  5346         subq.w   #1, d6                              
00dc  6708         beq.b    $e6                                 
00de  25815000     move.l   d1, (a2, d5.w)                      
00e2  4efaffce     jmp      $b2(pc)                             ; pc -> 00b2
00e6  35815000     move.w   d1, (a2, d5.w)                      
00ea  4efaffc6     jmp      $b2(pc)                             ; pc -> 00b2
00ee  15815000     move.b   d1, (a2, d5.w)                      
00f2  4efaffbe     jmp      $b2(pc)                             ; pc -> 00b2
00f6  43f21000     lea.l    (a2, d1.w), a1                      
00fa  4efaffd6     jmp      $d2(pc)                             ; pc -> 00d2
00fe  2f0a         move.l   a2, -(a7)                           
0100  204c         movea.l  a4, a0                              
0102  a02a         _HUnlock                                     ; trap $a02a
0104  2f0c         move.l   a4, -(a7)                           
0106  a9a3         _ReleaseResource                             ; trap $a9a3
0108  245f         movea.l  (a7)+, a2                           
010a  224a         movea.l  a2, a1                              
010c  264a         movea.l  a2, a3                              
010e  284a         movea.l  a2, a4                              
0110  4e75         rts                                          

; ---- CODE1:0112 ----
0112  225f         movea.l  (a7)+, a1                           
0114  2d4ffffc     move.l   a7, -4(a6)                          
0118  2d490004     move.l   a1, 4(a6)                           
011c  4280         clr.l    d0                                  
011e  2040         movea.l  d0, a0                              
0120  4ed1         jmp      (a1)                                
0122  4e5e286e00   dc.b "N^(n"                                  
0127  04           dc.b $04                                     
0128  b9fc00000000 cmpa.l   #0, a4                              
012e  67f2         beq.b    $122                                
0130  2e6efffc     movea.l  -4(a6), a7                          
0134  2040         movea.l  d0, a0                              
0136  4ed4         jmp      (a4)                                

; ---- CODE1:0138 ----
0138  4a80         tst.l    d0                                  
013a  6b08         bmi.b    $144                                
013c  4a81         tst.l    d1                                  
013e  6b000010     bmi.w    $150                                
0142  600a         bra.b    $14e                                
0144  4a81         tst.l    d1                                  
0146  6c000010     bge.w    $158                                
014a  4480         neg.l    d0                                  
014c  4481         neg.l    d1                                  
014e  600e         bra.b    $15e                                
0150  4481         neg.l    d1                                  
0152  610a         bsr.b    $15e                                
0154  4481         neg.l    d1                                  
0156  4e75         rts                                          
0158  4480         neg.l    d0                                  
015a  4efafff6     jmp      $152(pc)                            ; pc -> 0152

; ---- CODE1:015e ----
015e  2e01         move.l   d1, d7                              
0160  4847         swap     d7                                  
0162  cec0         mulu.w   d0, d7                              
0164  3f07         move.w   d7, -(a7)                           
0166  2e00         move.l   d0, d7                              
0168  4847         swap     d7                                  
016a  cec1         mulu.w   d1, d7                              
016c  c2c0         mulu.w   d0, d1                              
016e  de5f         add.w    (a7)+, d7                           
0170  4847         swap     d7                                  
0172  4247         clr.w    d7                                  
0174  d287         add.l    d7, d1                              
0176  4e75         rts                                          

; ---- CODE1:0178 ----
0178  4a80         tst.l    d0                                  
017a  6b08         bmi.b    $184                                
017c  4a81         tst.l    d1                                  
017e  6b000010     bmi.w    $190                                
0182  600a         bra.b    $18e                                
0184  4a81         tst.l    d1                                  
0186  6c000012     bge.w    $19a                                
018a  4480         neg.l    d0                                  
018c  4481         neg.l    d1                                  
018e  6010         bra.b    $1a0                                
0190  4481         neg.l    d1                                  
0192  610c         bsr.b    $1a0                                
0194  4480         neg.l    d0                                  
0196  4481         neg.l    d1                                  
0198  4e75         rts                                          
019a  4480         neg.l    d0                                  
019c  4efafff4     jmp      $192(pc)                            ; pc -> 0192

; ---- CODE1:01a0 ----
01a0  4a80         tst.l    d0                                  
01a2  673a         beq.b    $1de                                
01a4  4247         clr.w    d7                                  
01a6  b280         cmp.l    d0, d1                              
01a8  650e         bcs.b    $1b8                                
01aa  5247         addq.w   #1, d7                              
01ac  4a80         tst.l    d0                                  
01ae  6b00000e     bmi.w    $1be                                
01b2  e388         lsl.l    #1, d0                              
01b4  4efafff0     jmp      $1a6(pc)                            ; pc -> 01a6
01b8  4a47         tst.w    d7                                  
01ba  672c         beq.b    $1e8                                
01bc  e288         lsr.l    #1, d0                              
01be  2f02         move.l   d2, -(a7)                           
01c0  2401         move.l   d1, d2                              
01c2  4281         clr.l    d1                                  
01c4  e389         lsl.l    #1, d1                              
01c6  b480         cmp.l    d0, d2                              
01c8  6504         bcs.b    $1ce                                
01ca  9480         sub.l    d0, d2                              
01cc  5241         addq.w   #1, d1                              
01ce  5347         subq.w   #1, d7                              
01d0  6f06         ble.b    $1d8                                
01d2  e288         lsr.l    #1, d0                              
01d4  4efaffee     jmp      $1c4(pc)                            ; pc -> 01c4
01d8  2002         move.l   d2, d0                              
01da  241f         move.l   (a7)+, d2                           
01dc  4e75         rts                                          
01de  223c7fffffff move.l   #2147483647, d1                     
01e4  4280         clr.l    d0                                  
01e6  4e75         rts                                          
01e8  2001         move.l   d1, d0                              
01ea  4281         clr.l    d1                                  
01ec  4e75         rts                                          

; ---- CODE1:01ee ----
01ee  2040         movea.l  d0, a0                              
01f0  4a18         tst.b    (a0)+                               
01f2  66fc         bne.b    $1f0                                
01f4  2248         movea.l  a0, a1                              
01f6  5348         subq.w   #1, a0                              
01f8  9088         sub.l    a0, d0                              
01fa  6c0a         bge.b    $206                                
01fc  4440         neg.w    d0                                  
01fe  3200         move.w   d0, d1                              
0200  1320         move.b   -(a0), -(a1)                        
0202  5341         subq.w   #1, d1                              
0204  6efa         bgt.b    $200                                
0206  1080         move.b   d0, (a0)                            
0208  4e75         rts                                          

; ---- CODE1:020a ----
020a  2040         movea.l  d0, a0                              
020c  2240         movea.l  d0, a1                              
020e  4281         clr.l    d1                                  
0210  1218         move.b   (a0)+, d1                           
0212  670a         beq.b    $21e                                
0214  5341         subq.w   #1, d1                              
0216  12d8         move.b   (a0)+, (a1)+                        
0218  51c9fffc     dbra     d1, $216                            
021c  4211         clr.b    (a1)                                
021e  2040         movea.l  d0, a0                              
0220  4e75         rts                                          

; ---- CODE1:0222 ----
0222  4a01         tst.b    d1                                  
0224  6704         beq.b    $22a                                
0226  00420400     ori.w    #1024, d2                           
022a  41fa0006     lea.l    $232(pc), a0                        ; pc -> 0232
022e  3082         move.w   d2, (a0)                            
0230  2040         movea.l  d0, a0                              
0232  00004e75     ori.b    #117, d0                            
0236  00000000     ori.b    #0, d0                              
023a  00050000     ori.b    #0, d5                              
023e  00000000     ori.b    #0, d0                              
0242  00000000     ori.b    #0, d0                              
0246  00000000     ori.b    #0, d0                              
024a  00000000     ori.b    #0, d0                              
024e  fffc         dc.w     $fffc                               
0250  00020000     ori.b    #0, d2                              
0254  00000000     ori.b    #0, d0                              
0258  00000000     ori.b    #0, d0                              
025c  00000000     ori.b    #0, d0                              
0260  00000000     ori.b    #0, d0                              
0264  00000000     ori.b    #0, d0                              
0268  4e75         rts                                          

; ---- CODE1:026a ----
026a  42a7         clr.l    -(a7)                               
026c  4e56ffec     link.w   a6, #65516                          
0270  48ee0003fff4 movem.l  d0-d1, -12(a6)                      
0276  4a2debd7     tst.b    -$1429(a5)                          
027a  67000054     beq.w    $2d0                                
027e  41faffb6     lea.l    $236(pc), a0                        ; pc -> 0236
0282  2d48fff0     move.l   a0, -16(a6)                         
0286  206efff0     movea.l  -16(a6), a0                         
028a  4a680010     tst.w    16(a0)                              
028e  67000006     beq.w    $296                                
0292  4efafff2     jmp      $286(pc)                            ; pc -> 0286
0296  2d6efff4ffec move.l   -12(a6), -20(a6)                    
029c  206effec     movea.l  -20(a6), a0                         
02a0  226efff0     movea.l  -16(a6), a1                         
02a4  5488         addq.l   #2, a0                              
02a6  23480020     move.l   a0, 32(a1)                          
02aa  206effec     movea.l  -20(a6), a0                         
02ae  3010         move.w   (a0), d0                            
02b0  02800000ffff andi.l   #65535, d0                          
02b6  206efff0     movea.l  -16(a6), a0                         
02ba  21400024     move.l   d0, 36(a0)                          
02be  202efff0     move.l   -16(a6), d0                         
02c2  222efff8     move.l   -8(a6), d1                          
02c6  243c0000a003 move.l   #40963, d2                          
02cc  4ebaff54     jsr      $222(pc)                            ; pc -> 0222
02d0  4e5e         unlk     a6                                  
02d2  588f         addq.l   #4, a7                              
02d4  4e75         rts                                          
02d6  000e         dc.w $000e                                   
02d8  ffff         dc.w     $ffff                               
02da  0317         btst.l   d1, (a7)                            
02dc  00550002     ori.w    #2, (a5)                            
02e0  00000000     ori.b    #0, d0                              
02e4  00004e75     ori.b    #117, d0                            
02e8  0014ffff     ori.b    #255, (a4)                          
02ec  01d0         bset.b   d0, (a0)                            
02ee  00330006018c ori.b    #6, (d0.w)                          
02f4  003300060000 ori.b    #6, (a3, d0.w)                      
02fa  00000000     ori.b    #0, d0                              
02fe  4e75         rts                                          

; ---- CODE1:0300 ----
0300  42a7         clr.l    -(a7)                               
0302  4e56fff4     link.w   a6, #65524                          
0306  486efff4     pea.l    -12(a6)                             
030a  4267         clr.w    -(a7)                               
030c  4267         clr.w    -(a7)                               
030e  3f3c0200     move.w   #512, -(a7)                         
0312  3f3c00c8     move.w   #200, -(a7)                         
0316  a8a7         _SetRect                                     ; trap $a8a7
0318  2f2deb82     move.l   -$147e(a5), -(a7)                   
031c  a873         _SetPort                                     ; trap $a873
031e  486efff4     pea.l    -12(a6)                             
0322  a8a4         _InverRect                                   ; trap $a8a4
0324  4e5e         unlk     a6                                  
0326  588f         addq.l   #4, a7                              
0328  4e75         rts                                          
032a  0106         btst.l   d0, d6                              
032c  00000000     ori.b    #0, d0                              
0330  037307fc6e13 bchg.b   d1, $6e130601(invalid.w)            
0338  2e0a         move.l   a2, d7                              
033a  5dba         dc.w $5dba                                   
033c  0c12b2c5     cmpi.b   #197, (a2)                          
0340  c4fc1215     mulu.w   #4629, d2                           
0344  c422         and.b    -(a2), d2                           
0346  111a         move.b   (a2)+, -(a0)                        
0348  15f2         dc.w $15f2                                   
034a  6386         bls.b    $2d2                                
034c  b12abaea     eor.b    d0, -17686(a2)                      
0350  bab91ee842e4 cmp.l    $1ee842e4.l, d5                     
0356  aad8         dc.w $aad8                                   ; trap $aad8
0358  e123         asl.b    d0, d3                              
035a  27dc         dc.w $27dc                                   
035c  a7b3         dc.w $a7b3                                   ; trap $a7b3
035e  66d2         bne.b    $332                                
0360  49ea4938     lea.l    18744(a2), a4                       
0364  29802fe42cce move.l   d0, $2cce(invalid.w)                
036a  39df         dc.w $39df                                   
036c  d9a92f35     add.l    d4, 12085(a1)                       
0370  a0c6         dc.w $a0c6                                   ; trap $a0c6
0372  66cb         bne.b    $33f                                
0374  2fcb         dc.w $2fcb                                   
0376  a2cb         dc.w $a2cb                                   ; trap $a2cb
0378  697a         bvs.b    $3f4                                
037a  3746cec3     move.w   d6, -12605(a3)                      
037e  5dbf         dc.w $5dbf                                   
0380  3f9f91c33e4e move.w   (a7)+, ([], $3e4ec047)              
0388  3db69678479d move.w   $78(a6, a1.w), ([], d4.w * 8)       
038e  9654         sub.w    (a4), d3                            
0390  87af84ab     or.l     d3, -31573(a7)                      
0394  4393         chk.w    (a3), d1                            
0396  b8764dabb45a cmp.w    ([$b45a, d4.l * 4], $4c576c9c), d4  
03a0  8ca5         or.l     -(a5), d6                           
03a2  8c76b089     or.w     -$77(a6, a3.w), d6                  
03a6  a677         dc.w $a677                                   ; trap $a677
03a8  65a1         bcs.b    $34b                                
03aa  549b         addq.l   #2, (a3)+                           
03ac  59a5         subq.l   #4, -(a5)                           
03ae  8685         or.l     d5, d3                              
03b0  a24b         _SetGrowZone                                 ; trap $a24b
03b2  729d         moveq    #157, d1                            
03b4  5a64         addq.w   #5, -(a4)                           
03b6  7887         moveq    #135, d4                            
03b8  69a0         bvs.b    $35a                                
03ba  5990         subq.l   #4, (a0)                            
03bc  9f6b7499     sub.w    d7, 29849(a3)                       
03c0  7550         dc.w $7550                                   
03c2  9e686f70     sub.w    28528(a0), d7                       
03c6  a86f         _OpenPort                                    ; trap $a86f
03c8  6663         bne.b    $42d                                
03ca  6f70         ble.b    $43c                                
03cc  9a70706a     sub.w    $6a(a0, d7.w), d5                   
03d0  978b         subx.l   -(a3), -(a3)                        
03d2  6c96         bge.b    $36a                                
03d4  637c         bls.b    $452                                
03d6  6977         bvs.b    $44f                                
03d8  9591         sub.l    d2, (a1)                            
03da  936a7581     sub.w    d1, 30081(a2)                       
03de  70a1         moveq    #161, d0                            
03e0  6980         bvs.b    $362                                
03e2  6f73         ble.b    $457                                
03e4  9385         subx.l   d5, d1                              
03e6  9f6c748d     sub.w    d7, 29837(a4)                       
03ea  7578         dc.w $7578                                   
03ec  7b7e         dc.w $7b7e                                   
03ee  7380         dc.w $7380                                   
03f0  918b         subx.l   -(a3), -(a0)                        
03f2  8d6e8a96     or.w     d6, -30058(a6)                      
03f6  7878         moveq    #120, d4                            
03f8  7b8b         dc.w $7b8b                                   
03fa  7794         dc.w $7794                                   
03fc  7f89         dc.w $7f89                                   
03fe  887a888d     or.w     $ffff8c8d(pc), d4                   ; pc -> ffff8c8d
0402  7881         moveq    #129, d4                            
0404  7f8c         dc.w $7f8c                                   
0406  8a787878     or.w     $7878.w, d5                         
040a  868e         dc.w $868e                                   
040c  7e79         moveq    #121, d7                            
040e  908b         sub.l    a3, d0                              
0410  877783748785 or.w     d3, $87857d84(a7, invalid.w)        
0418  8278857b     or.w     $857b.w, d1                         
041c  8582         dc.w     $8582                               
041e  83787f86     or.w     d1, $7f86.w                         
0422  847e         dc.w $847e                                   
0424  8085         or.l     d5, d0                              
0426  858d         dc.w     $858d                               
0428  8790         or.l     d3, (a0)                            
042a  8784         dc.w     $8784                               
042c  877d         dc.w $877d                                   
042e  8287         or.l     d7, d1                              
0430  7a83         moveq    #131, d5                            
0432  4e75         rts                                          
0434  0106         btst.l   d0, d6                              
0436  00000000     ori.b    #0, d0                              
043a  0ce4         dc.w $0ce4                                   
043c  8044         or.w     d4, d0                              
043e  0374080c     bchg.b   d1, $c(a4, d0.l)                    
0442  c10e         abcd.b   -(a6), -(a0)                        
0444  103a8748     move.b   $ffff8b8e(pc), d0                   ; pc -> ffff8b8e
0448  777e         dc.w $777e                                   
044a  6782         beq.b    $3ce                                
044c  5718         subq.b   #3, (a0)+                           
044e  cd50         and.w    d6, (a0)                            
0450  7d40         dc.w $7d40                                   
0452  6dc8         blt.b    $41c                                
0454  176a4f23af26 move.b   20259(a2), -20698(a3)               
045a  d782         addx.l   d2, d3                              
045c  8d3c         dc.w $8d3c                                   
045e  f1b4         dc.w     $f1b4                               
0460  8f86         dc.w     $8f86                               
0462  f13c         dc.w     $f13c                               
0464  6b88         bmi.b    $3ee                                
0466  7b3e         dc.w $7b3e                                   
0468  9b6a4f9c     sub.w    d5, 20380(a2)                       
046c  694e         bvs.b    $4bc                                
046e  bd6ae142     eor.w    d6, -7870(a2)                       
0472  d982         addx.l   d2, d4                              
0474  8d5a         or.w     d6, (a2)+                           
0476  d146         addx.w   d6, d0                              
0478  7798         dc.w $7798                                   
047a  21c69db8     move.l   d6, $9db8.w                         
047e  9de2         suba.l   -(a2), a6                           
0480  7531         dc.w $7531                                   
0482  2ce1         move.l   -(a1), (a6)+                        
0484  5762         subq.w   #3, -(a2)                           
0486  df30bd5acf7e add.b    d7, ([a0], $cf7e)                   
048c  dd7e         dc.w $dd7e                                   
048e  897c         dc.w $897c                                   
0490  a5b6         dc.w $a5b6                                   ; trap $a5b6
0492  7950         dc.w $7950                                   
0494  5574da3e     subq.w   #2, $3e(a4, a5.l)                   
0498  e07a         ror.w    d0, d2                              
049a  6983         bvs.b    $41f                                
049c  bf70a1b6dac0 eor.w    d7, ([$dac08791], a2.w, $8071)      
04a6  ab52         dc.w $ab52                                   ; trap $ab52
04a8  7d58         dc.w $7d58                                   
04aa  a18a         dc.w $a18a                                   ; trap $a18a
04ac  9bb88fce     sub.l    d5, $8fce.w                         
04b0  b1a0         eor.l    d0, -(a0)                           
04b2  5b9d         subq.l   #5, (a5)+                           
04b4  bfca         cmpa.l   a2, a7                              
04b6  c873c7a4c6b8 and.w    $c6b8(a4.w * 8), d4                 
04bc  cd64         and.w    d6, -(a4)                           
04be  805a         or.w     (a2)+, d0                           
04c0  9d4a         subx.w   -(a2), -(a6)                        
04c2  425c         clr.w    (a4)+                               
04c4  c97280a7     and.w    d4, -$59(a2, a0.w)                  
04c8  c96cc079     and.w    d4, -16263(a4)                      
04cc  a543         _SetFilType                                  ; trap $a543
04ce  44c2         move.w   d2, ccr                             
04d0  4578         dc.w $4578                                   
04d2  bc90         cmp.l    (a0), d6                            
04d4  4956         dc.w $4956                                   
04d6  936e7980     sub.w    d1, 31104(a6)                       
04da  4d85         chk.w    d5, d6                              
04dc  87abb79e     or.l     d3, -18530(a3)                      
04e0  5198         subq.l   #8, (a0)+                           
04e2  5e84         addq.l   #7, d4                              
04e4  a772         dc.w $a772                                   ; trap $a772
04e6  539a         subq.l   #1, (a2)+                           
04e8  b7a8b194     eor.l    d3, -20076(a0)                      
04ec  9494         sub.l    (a4), d2                            
04ee  9493         sub.l    (a3), d2                            
04f0  b56ea1a5     eor.w    d2, -24155(a6)                      
04f4  ab5b         dc.w $ab5b                                   ; trap $ab5b
04f6  5c59         addq.w   #6, (a1)+                           
04f8  5e66         addq.w   #7, -(a6)                           
04fa  5f72a960aa73 subq.w   #7, $aa73(a2, invalid.w)            
0500  a567         dc.w $a567                                   ; trap $a567
0502  7465         moveq    #101, d2                            
0504  6775         beq.b    $57b                                
0506  a36d         dc.w $a36d                                   ; trap $a36d
0508  766a         moveq    #106, d3                            
050a  9f76a077     sub.w    d7, $77(a6, a2.w)                   
050e  9978997b     sub.w    d4, $997b.w                         
0512  7d97         dc.w $7d97                                   
0514  7294         moveq    #148, d1                            
0516  9290         sub.l    (a0), d1                            
0518  92769089     sub.w    -$77(a6, a1.w), d1                  
051c  8c8c         dc.w $8c8c                                   
051e  8f797d917889 or.w     d7, $7d917889.l                     
0524  7e92         moveq    #146, d7                            
0526  7f8b         dc.w $7f8b                                   
0528  7290         moveq    #144, d1                            
052a  928c         sub.l    a4, d1                              
052c  7e7b         moveq    #123, d7                            
052e  8183         dc.w     $8183                               
0530  7185         dc.w $7185                                   
0532  8e86         or.l     d6, d7                              
0534  7286         moveq    #134, d1                            
0536  867984838874 or.w     $84838874.l, d3                     
053c  4e75         rts                                          

; ---- CODE1:053e ----
053e  42a7         clr.l    -(a7)                               
0540  4e56f1a6     link.w   a6, #61862                          
0544  207c00000160 movea.l  #352, a0                            
054a  2b48fdac     move.l   a0, -$254(a5)                       
054e  2d7c000000ff move.l   #255, -3670(a6)                     
0556  a852         _HideCursor                                  ; trap $a852
0558  06ad00000028 addi.l   #40, -$254(a5)                      
0560  4ead01ea     jsr      $1ea(a5)                            ; -> CODE2:02ca (jt 57)
0564  2d40f1ae     move.l   d0, -3666(a6)                       
0568  4a80         tst.l    d0                                  
056a  66000006     bne.w    $572                                
056e  42aef1aa     clr.l    -3670(a6)                           
0572  4ead01ea     jsr      $1ea(a5)                            ; -> CODE2:02ca (jt 57)
0576  2f00         move.l   d0, -(a7)                           
0578  a9f1         _UnloadSeg                                   ; trap $a9f1
057a  4ead02ba     jsr      $2ba(a5)                            ; -> CODE3:0474 (jt 83)
057e  202ef1aa     move.l   -3670(a6), d0                       
0582  4ead02e2     jsr      $2e2(a5)                            ; -> CODE3:00e6 (jt 88)
0586  a850         _InitCursor                                  ; trap $a850
0588  202ef1aa     move.l   -3670(a6), d0                       
058c  4ead0262     jsr      $262(a5)                            ; -> CODE3:0000 (jt 72)
0590  203c0000ffff move.l   #65535, d0                          
0596  a032         _FlushEvents                                 ; trap $a032
0598  4ead0242     jsr      $242(a5)                            ; -> CODE3:0bda (jt 68)
059c  486d02ba     pea.l    $2ba(a5)                            
05a0  a9f1         _UnloadSeg                                   ; trap $a9f1
05a2  41eef1b2     lea.l    -3662(a6), a0                       
05a6  2008         move.l   a0, d0                              
05a8  4281         clr.l    d1                                  
05aa  4ead0372     jsr      $372(a5)                            ; -> CODE6:025c (jt 106)
05ae  486d0372     pea.l    $372(a5)                            
05b2  a9f1         _UnloadSeg                                   ; trap $a9f1
05b4  41eef1b2     lea.l    -3662(a6), a0                       
05b8  2008         move.l   a0, d0                              
05ba  4ead03ea     jsr      $3ea(a5)                            ; -> CODE10:035e (jt 121)
05be  486d03ea     pea.l    $3ea(a5)                            
05c2  a9f1         _UnloadSeg                                   ; trap $a9f1
05c4  a937         _DrawMenuBar                                 ; trap $a937
05c6  4ead01ea     jsr      $1ea(a5)                            ; -> CODE2:02ca (jt 57)
05ca  2d40f1ae     move.l   d0, -3666(a6)                       
05ce  4aaef1ae     tst.l    -3666(a6)                           
05d2  6700000a     beq.w    $5de                                
05d6  2b7c000000ff move.l   #255, -$258(a5)                     
05de  4eba5a2a     jsr      $600a(pc)                           ; pc -> 600a
05e2  4a80         tst.l    d0                                  
05e4  6700001c     beq.w    $602                                
05e8  2f2dea14     move.l   -$15ec(a5), -(a7)                   
05ec  3f3c0002     move.w   #2, -(a7)                           
05f0  a93a         _DisableItem                                 ; trap $a93a
05f2  422debd7     clr.b    -$1429(a5)                          
05f6  2f2dea14     move.l   -$15ec(a5), -(a7)                   
05fa  3f3c0002     move.w   #2, -(a7)                           
05fe  4227         clr.b    -(a7)                               
0600  a945         _CheckItem                                   ; trap $a945
0602  2d7c00000001 move.l   #1, -3666(a6)                       
060a  0cae00000015 cmpi.l   #21, -3666(a6)                      
0612  6c000022     bge.w    $636                                
0616  4efa0010     jmp      $628(pc)                            ; pc -> 0628
061a  52aef1ae     addq.l   #1, -3666(a6)                       
061e  202ef1ae     move.l   -3666(a6), d0                       
0622  5380         subq.l   #1, d0                              
0624  4efaffe4     jmp      $60a(pc)                            ; pc -> 060a
0628  41edfdc8     lea.l    -$238(a5), a0                       
062c  d1eef1ae     adda.l   -3666(a6), a0                       
0630  4210         clr.b    (a0)                                
0632  4efaffe6     jmp      $61a(pc)                            ; pc -> 061a
0636  42aef1ae     clr.l    -3666(a6)                           
063a  0cae0000000c cmpi.l   #12, -3666(a6)                      
0642  6c00002e     bge.w    $672                                
0646  4efa0010     jmp      $658(pc)                            ; pc -> 0658
064a  52aef1ae     addq.l   #1, -3666(a6)                       
064e  202ef1ae     move.l   -3666(a6), d0                       
0652  5380         subq.l   #1, d0                              
0654  4efaffe4     jmp      $63a(pc)                            ; pc -> 063a
0658  41edeb40     lea.l    -$14c0(a5), a0                      
065c  202ef1ae     move.l   -3666(a6), d0                       
0660  e588         lsl.l    #2, d0                              
0662  d1c0         adda.l   d0, a0                              
0664  43edfdc8     lea.l    -$238(a5), a1                       
0668  d3d0         adda.l   (a0), a1                            
066a  12bc00ff     move.b   #255, (a1)                          
066e  4efaffda     jmp      $64a(pc)                            ; pc -> 064a
0672  42aef1ae     clr.l    -3666(a6)                           
0676  0cae0000000c cmpi.l   #12, -3666(a6)                      
067e  6c000050     bge.w    $6d0                                
0682  4efa0010     jmp      $694(pc)                            ; pc -> 0694
0686  52aef1ae     addq.l   #1, -3666(a6)                       
068a  202ef1ae     move.l   -3666(a6), d0                       
068e  5380         subq.l   #1, d0                              
0690  4efaffe4     jmp      $676(pc)                            ; pc -> 0676
0694  41edfdea     lea.l    -$216(a5), a0                       
0698  222ef1ae     move.l   -3666(a6), d1                       
069c  e789         lsl.l    #3, d1                              
069e  d1c1         adda.l   d1, a0                              
06a0  43edea90     lea.l    -$1570(a5), a1                      
06a4  202ef1ae     move.l   -3666(a6), d0                       
06a8  e788         lsl.l    #3, d0                              
06aa  d3c0         adda.l   d0, a1                              
06ac  2009         move.l   a1, d0                              
06ae  2208         move.l   a0, d1                              
06b0  4eba4afe     jsr      $51b0(pc)                           ; pc -> 51b0
06b4  41edfdea     lea.l    -$216(a5), a0                       
06b8  202ef1ae     move.l   -3666(a6), d0                       
06bc  e788         lsl.l    #3, d0                              
06be  d1c0         adda.l   d0, a0                              
06c0  2f08         move.l   a0, -(a7)                           
06c2  3f3cffda     move.w   #65498, -(a7)                       
06c6  3f3cffda     move.w   #65498, -(a7)                       
06ca  a8a9         _InsetRect                                   ; trap $a8a9
06cc  4efaffb8     jmp      $686(pc)                            ; pc -> 0686
06d0  41edec28     lea.l    -$13d8(a5), a0                      
06d4  2b48ec08     move.l   a0, -$13f8(a5)                      
06d8  3b7c0040ec0c move.w   #64, -$13f4(a5)                     
06de  207c0007fc00 movea.l  #523264, a0                         
06e4  2d48f1a6     move.l   a0, -3674(a6)                       
06e8  486dec0e     pea.l    -$13f2(a5)                          
06ec  4267         clr.w    -(a7)                               
06ee  4267         clr.w    -(a7)                               
06f0  3f3c01ff     move.w   #511, -(a7)                         
06f4  3f3c0045     move.w   #69, -(a7)                          
06f8  a8a7         _SetRect                                     ; trap $a8a7
06fa  06ae00000100 addi.l   #256, -3674(a6)                     
0702  2d7c000000ff move.l   #255, -3666(a6)                     
070a  52aef1a6     addq.l   #1, -3674(a6)                       
070e  206ef1a6     movea.l  -3674(a6), a0                       
0712  0c2800feffff cmpi.b   #254, -1(a0)                        
0718  67000028     beq.w    $742                                
071c  52aef1a6     addq.l   #1, -3674(a6)                       
0720  206ef1a6     movea.l  -3674(a6), a0                       
0724  0c1000fd     cmpi.b   #253, (a0)                          
0728  67000018     beq.w    $742                                
072c  54aef1a6     addq.l   #2, -3674(a6)                       
0730  206ef1a6     movea.l  -3674(a6), a0                       
0734  0c1000fc     cmpi.b   #252, (a0)                          
0738  67000008     beq.w    $742                                
073c  2b6ef1aefda8 move.l   -3666(a6), -$258(a5)                
0742  41eef1b2     lea.l    -3662(a6), a0                       
0746  2008         move.l   a0, d0                              
0748  4ead0412     jsr      $412(a5)                            ; -> CODE12:0236 (jt 126)
074c  486d0412     pea.l    $412(a5)                            
0750  a9f1         _UnloadSeg                                   ; trap $a9f1
0752  41eef382     lea.l    -3198(a6), a0                       
0756  2008         move.l   a0, d0                              
0758  4eba150e     jsr      $1c68(pc)                           ; pc -> 1c68
075c  41eef2a4     lea.l    -3420(a6), a0                       
0760  2008         move.l   a0, d0                              
0762  4eba2de8     jsr      $354c(pc)                           ; pc -> 354c
0766  41eef1b2     lea.l    -3662(a6), a0                       
076a  2008         move.l   a0, d0                              
076c  4eba2046     jsr      $27b4(pc)                           ; pc -> 27b4
0770  4e5e         unlk     a6                                  
0772  588f         addq.l   #4, a7                              
0774  4e75         rts                                          

; ---- CODE1:0776 ----
0776  42a7         clr.l    -(a7)                               
0778  4e56fff4     link.w   a6, #65524                          
077c  2d40fff8     move.l   d0, -8(a6)                          
0780  4a2debd9     tst.b    -$1427(a5)                          
0784  66000104     bne.w    $88a                                
0788  42aefff4     clr.l    -12(a6)                             
078c  206efff8     movea.l  -8(a6), a0                          
0790  102805c2     move.b   1474(a0), d0                        
0794  4880         ext.w    d0                                  
0796  48c0         ext.l    d0                                  
0798  b0aefff4     cmp.l    -12(a6), d0                         
079c  6d000098     blt.w    $836                                
07a0  4efa0010     jmp      $7b2(pc)                            ; pc -> 07b2
07a4  52aefff4     addq.l   #1, -12(a6)                         
07a8  202efff4     move.l   -12(a6), d0                         
07ac  5380         subq.l   #1, d0                              
07ae  4efaffdc     jmp      $78c(pc)                            ; pc -> 078c
07b2  202efff8     move.l   -8(a6), d0                          
07b6  4eba1e38     jsr      $25f0(pc)                           ; pc -> 25f0
07ba  202efff8     move.l   -8(a6), d0                          
07be  4eba00d0     jsr      $890(pc)                            ; pc -> 0890
07c2  206efff8     movea.l  -8(a6), a0                          
07c6  202efff4     move.l   -12(a6), d0                         
07ca  223c000000f2 move.l   #242, d1                            
07d0  4ebaf966     jsr      $138(pc)                            ; pc -> 0138
07d4  d1c1         adda.l   d1, a0                              
07d6  4a2805e7     tst.b    1511(a0)                            
07da  6f000056     ble.w    $832                                
07de  206efff8     movea.l  -8(a6), a0                          
07e2  202efff4     move.l   -12(a6), d0                         
07e6  223c000000f2 move.l   #242, d1                            
07ec  4ebaf94a     jsr      $138(pc)                            ; pc -> 0138
07f0  d1c1         adda.l   d1, a0                              
07f2  d1fc000005c8 adda.l   #1480, a0                           
07f8  2008         move.l   a0, d0                              
07fa  222efff8     move.l   -8(a6), d1                          
07fe  4eba3082     jsr      $3882(pc)                           ; pc -> 3882
0802  206efff8     movea.l  -8(a6), a0                          
0806  d1fc000000f2 adda.l   #242, a0                            
080c  226efff8     movea.l  -8(a6), a1                          
0810  202efff4     move.l   -12(a6), d0                         
0814  223c000000f2 move.l   #242, d1                            
081a  4ebaf91c     jsr      $138(pc)                            ; pc -> 0138
081e  d3c1         adda.l   d1, a1                              
0820  d3fc000005c8 adda.l   #1480, a1                           
0826  2009         move.l   a1, d0                              
0828  2208         move.l   a0, d1                              
082a  242efff8     move.l   -8(a6), d2                          
082e  4eba39c2     jsr      $41f2(pc)                           ; pc -> 41f2
0832  4efaff70     jmp      $7a4(pc)                            ; pc -> 07a4
0836  202efff8     move.l   -8(a6), d0                          
083a  4eba497e     jsr      $51ba(pc)                           ; pc -> 51ba
083e  4a2debda     tst.b    -$1426(a5)                          
0842  6610         bne.b    $854                                
0844  0cad00003840 cmpi.l   #14400, -$1442(a5)                  
084c  6c06         bge.b    $854                                
084e  103c0001     move.b   #1, d0                              
0852  6002         bra.b    $856                                
0854  4200         clr.b    d0                                  
0856  4a00         tst.b    d0                                  
0858  67000030     beq.w    $88a                                
085c  1b7c00ffebda move.b   #255, -$1426(a5)                    
0862  2f2dea1c     move.l   -$15e4(a5), -(a7)                   
0866  3f3c0001     move.w   #1, -(a7)                           
086a  a939         _EnableItem                                  ; trap $a939
086c  2f2dea14     move.l   -$15ec(a5), -(a7)                   
0870  3f3c0001     move.w   #1, -(a7)                           
0874  a939         _EnableItem                                  ; trap $a939
0876  2f2dea18     move.l   -$15e8(a5), -(a7)                   
087a  3f3c0001     move.w   #1, -(a7)                           
087e  a939         _EnableItem                                  ; trap $a939
0880  2f2dea18     move.l   -$15e8(a5), -(a7)                   
0884  3f3c000f     move.w   #15, -(a7)                          
0888  a939         _EnableItem                                  ; trap $a939
088a  4e5e         unlk     a6                                  
088c  588f         addq.l   #4, a7                              
088e  4e75         rts                                          

; ---- CODE1:0890 ----
0890  42a7         clr.l    -(a7)                               
0892  4e56ffdc     link.w   a6, #65500                          
0896  2d40fff8     move.l   d0, -8(a6)                          
089a  206efff8     movea.l  -8(a6), a0                          
089e  d1fc000000f2 adda.l   #242, a0                            
08a4  2d48ffe8     move.l   a0, -24(a6)                         
08a8  42a7         clr.l    -(a7)                               
08aa  a975         _TickCount                                   ; trap $a975
08ac  201f         move.l   (a7)+, d0                           
08ae  2d40fff4     move.l   d0, -12(a6)                         
08b2  202efff4     move.l   -12(a6), d0                         
08b6  90adfdb8     sub.l    -$248(a5), d0                       
08ba  2b40fdbc     move.l   d0, -$244(a5)                       
08be  2b40fdb4     move.l   d0, -$24c(a5)                       
08c2  0cad00000014 cmpi.l   #20, -$244(a5)                      
08ca  6f08         ble.b    $8d4                                
08cc  203c00000014 move.l   #20, d0                             
08d2  6004         bra.b    $8d8                                
08d4  202dfdbc     move.l   -$244(a5), d0                       
08d8  2b40fdbc     move.l   d0, -$244(a5)                       
08dc  0cad00000014 cmpi.l   #20, -$24c(a5)                      
08e4  6f0c         ble.b    $8f2                                
08e6  102debdb     move.b   -$1425(a5), d0                      
08ea  4880         ext.w    d0                                  
08ec  c1fc0014     muls.w   #20, d0                             
08f0  6012         bra.b    $904                                
08f2  102debdb     move.b   -$1425(a5), d0                      
08f6  4880         ext.w    d0                                  
08f8  48c0         ext.l    d0                                  
08fa  222dfdb4     move.l   -$24c(a5), d1                       
08fe  4ebaf838     jsr      $138(pc)                            ; pc -> 0138
0902  2001         move.l   d1, d0                              
0904  2b40fdb4     move.l   d0, -$24c(a5)                       
0908  2b6efff4fdb8 move.l   -12(a6), -$248(a5)                  
090e  202effe8     move.l   -24(a6), d0                         
0912  4eba01a0     jsr      $ab4(pc)                            ; pc -> 0ab4
0916  202efff8     move.l   -8(a6), d0                          
091a  4eba0392     jsr      $cae(pc)                            ; pc -> 0cae
091e  202effe8     move.l   -24(a6), d0                         
0922  4eba0638     jsr      $f5c(pc)                            ; pc -> 0f5c
0926  202effe8     move.l   -24(a6), d0                         
092a  4eba0a00     jsr      $132c(pc)                           ; pc -> 132c
092e  202effe8     move.l   -24(a6), d0                         
0932  4eba069c     jsr      $fd0(pc)                            ; pc -> 0fd0
0936  202effe8     move.l   -24(a6), d0                         
093a  4eba0832     jsr      $116e(pc)                           ; pc -> 116e
093e  202efff8     move.l   -8(a6), d0                          
0942  4eba179a     jsr      $20de(pc)                           ; pc -> 20de
0946  206efff8     movea.l  -8(a6), a0                          
094a  d1fc000001d0 adda.l   #464, a0                            
0950  2008         move.l   a0, d0                              
0952  4eba0c54     jsr      $15a8(pc)                           ; pc -> 15a8
0956  206efff8     movea.l  -8(a6), a0                          
095a  d1fc000000f2 adda.l   #242, a0                            
0960  226efff8     movea.l  -8(a6), a1                          
0964  d3fc000004bc adda.l   #1212, a1                           
096a  246efff8     movea.l  -8(a6), a2                          
096e  d5fc000000f2 adda.l   #242, a2                            
0974  200a         move.l   a2, d0                              
0976  2209         move.l   a1, d1                              
0978  2408         move.l   a0, d2                              
097a  4eba0da2     jsr      $171e(pc)                           ; pc -> 171e
097e  202effe8     move.l   -24(a6), d0                         
0982  4eba21b6     jsr      $2b3a(pc)                           ; pc -> 2b3a
0986  206efff8     movea.l  -8(a6), a0                          
098a  0ca800000bb8 cmpi.l   #3000, 932(a0)                      
0992  6c00011a     bge.w    $aae                                
0996  2d7c00000001 move.l   #1, -20(a6)                         
099e  202effec     move.l   -20(a6), d0                         
09a2  b0adeb9a     cmp.l    -$1466(a5), d0                      
09a6  6e000106     bgt.w    $aae                                
09aa  4efa0010     jmp      $9bc(pc)                            ; pc -> 09bc
09ae  52aeffec     addq.l   #1, -20(a6)                         
09b2  202effec     move.l   -20(a6), d0                         
09b6  5380         subq.l   #1, d0                              
09b8  4efaffe4     jmp      $99e(pc)                            ; pc -> 099e
09bc  206efff8     movea.l  -8(a6), a0                          
09c0  202effec     move.l   -20(a6), d0                         
09c4  223c0000000c move.l   #12, d1                             
09ca  4ebaf76c     jsr      $138(pc)                            ; pc -> 0138
09ce  d1c1         adda.l   d1, a0                              
09d0  4aa8013c     tst.l    316(a0)                             
09d4  6e0000d4     bgt.w    $aaa                                
09d8  486effe0     pea.l    -32(a6)                             
09dc  206efff8     movea.l  -8(a6), a0                          
09e0  202effec     move.l   -20(a6), d0                         
09e4  223c0000000c move.l   #12, d1                             
09ea  4ebaf74c     jsr      $138(pc)                            ; pc -> 0138
09ee  d1c1         adda.l   d1, a0                              
09f0  20280140     move.l   320(a0), d0                         
09f4  04800000005b subi.l   #91, d0                             
09fa  3f00         move.w   d0, -(a7)                           
09fc  206efff8     movea.l  -8(a6), a0                          
0a00  202effec     move.l   -20(a6), d0                         
0a04  223c0000000c move.l   #12, d1                             
0a0a  4ebaf72c     jsr      $138(pc)                            ; pc -> 0138
0a0e  d1c1         adda.l   d1, a0                              
0a10  20280144     move.l   324(a0), d0                         
0a14  04800000005b subi.l   #91, d0                             
0a1a  3f00         move.w   d0, -(a7)                           
0a1c  206efff8     movea.l  -8(a6), a0                          
0a20  202effec     move.l   -20(a6), d0                         
0a24  223c0000000c move.l   #12, d1                             
0a2a  4ebaf70c     jsr      $138(pc)                            ; pc -> 0138
0a2e  d1c1         adda.l   d1, a0                              
0a30  20280140     move.l   320(a0), d0                         
0a34  06800000005b addi.l   #91, d0                             
0a3a  3f00         move.w   d0, -(a7)                           
0a3c  206efff8     movea.l  -8(a6), a0                          
0a40  202effec     move.l   -20(a6), d0                         
0a44  223c0000000c move.l   #12, d1                             
0a4a  4ebaf6ec     jsr      $138(pc)                            ; pc -> 0138
0a4e  d1c1         adda.l   d1, a0                              
0a50  20280144     move.l   324(a0), d0                         
0a54  06800000005b addi.l   #91, d0                             
0a5a  3f00         move.w   d0, -(a7)                           
0a5c  a8a7         _SetRect                                     ; trap $a8a7
0a5e  486effdc     pea.l    -36(a6)                             
0a62  206efff8     movea.l  -8(a6), a0                          
0a66  3f280482     move.w   1154(a0), -(a7)                     
0a6a  206efff8     movea.l  -8(a6), a0                          
0a6e  3f280484     move.w   1156(a0), -(a7)                     
0a72  a880         _SetPt                                       ; trap $a880
0a74  4227         clr.b    -(a7)                               
0a76  2f2effdc     move.l   -36(a6), -(a7)                      
0a7a  486effe0     pea.l    -32(a6)                             
0a7e  a8ad         _PtInRect                                    ; trap $a8ad
0a80  101f         move.b   (a7)+, d0                           
0a82  4a00         tst.b    d0                                  
0a84  67000024     beq.w    $aaa                                
0a88  206efff8     movea.l  -8(a6), a0                          
0a8c  d1fc000000f2 adda.l   #242, a0                            
0a92  2008         move.l   a0, d0                              
0a94  222effec     move.l   -20(a6), d1                         
0a98  4eba513a     jsr      $5bd4(pc)                           ; pc -> 5bd4
0a9c  41fa565d     lea.l    $60fb(pc), a0                       ; pc -> 60fb "Oh, so that's where you left that mine!"
0aa0  2008         move.l   a0, d0                              
0aa2  4eba52b4     jsr      $5d58(pc)                           ; pc -> 5d58
0aa6  422debdf     clr.b    -$1421(a5)                          
0aaa  4efaff02     jmp      $9ae(pc)                            ; pc -> 09ae
0aae  4e5e         unlk     a6                                  
0ab0  588f         addq.l   #4, a7                              
0ab2  4e75         rts                                          

; ---- CODE1:0ab4 ----
0ab4  42a7         clr.l    -(a7)                               
0ab6  4e56ffe4     link.w   a6, #65508                          
0aba  2d40fff8     move.l   d0, -8(a6)                          
0abe  206efff8     movea.l  -8(a6), a0                          
0ac2  4aa802d8     tst.l    728(a0)                             
0ac6  6c12         bge.b    $ada                                
0ac8  206efff8     movea.l  -8(a6), a0                          
0acc  0c2800ff00df cmpi.b   #255, 223(a0)                       
0ad2  6606         bne.b    $ada                                
0ad4  103c0001     move.b   #1, d0                              
0ad8  6002         bra.b    $adc                                
0ada  4200         clr.b    d0                                  
0adc  4a00         tst.b    d0                                  
0ade  6620         bne.b    $b00                                
0ae0  226efff8     movea.l  -8(a6), a1                          
0ae4  4aa902d8     tst.l    728(a1)                             
0ae8  6f12         ble.b    $afc                                
0aea  226efff8     movea.l  -8(a6), a1                          
0aee  0c2900ff00de cmpi.b   #255, 222(a1)                       
0af4  6606         bne.b    $afc                                
0af6  103c0001     move.b   #1, d0                              
0afa  6002         bra.b    $afe                                
0afc  4200         clr.b    d0                                  
0afe  4a00         tst.b    d0                                  
0b00  6706         beq.b    $b08                                
0b02  103c000a     move.b   #10, d0                             
0b06  6002         bra.b    $b0a                                
0b08  4200         clr.b    d0                                  
0b0a  4880         ext.w    d0                                  
0b0c  48c0         ext.l    d0                                  
0b0e  2d40fff4     move.l   d0, -12(a6)                         
0b12  206efff8     movea.l  -8(a6), a0                          
0b16  4a2803b4     tst.b    948(a0)                             
0b1a  6606         bne.b    $b22                                
0b1c  103c0032     move.b   #50, d0                             
0b20  6002         bra.b    $b24                                
0b22  4200         clr.b    d0                                  
0b24  4880         ext.w    d0                                  
0b26  48c0         ext.l    d0                                  
0b28  2d40fff0     move.l   d0, -16(a6)                         
0b2c  206efff8     movea.l  -8(a6), a0                          
0b30  4a28031c     tst.b    796(a0)                             
0b34  6714         beq.b    $b4a                                
0b36  206efff8     movea.l  -8(a6), a0                          
0b3a  0ca800000578 cmpi.l   #1400, 690(a0)                      
0b42  6f06         ble.b    $b4a                                
0b44  103c0001     move.b   #1, d0                              
0b48  6002         bra.b    $b4c                                
0b4a  4200         clr.b    d0                                  
0b4c  4a00         tst.b    d0                                  
0b4e  6706         beq.b    $b56                                
0b50  103c0005     move.b   #5, d0                              
0b54  6002         bra.b    $b58                                
0b56  4200         clr.b    d0                                  
0b58  4880         ext.w    d0                                  
0b5a  48c0         ext.l    d0                                  
0b5c  2d40ffe8     move.l   d0, -24(a6)                         
0b60  42aeffec     clr.l    -20(a6)                             
0b64  206efff8     movea.l  -8(a6), a0                          
0b68  4aa80354     tst.l    852(a0)                             
0b6c  6f12         ble.b    $b80                                
0b6e  206efff8     movea.l  -8(a6), a0                          
0b72  0c28000203b4 cmpi.b   #2, 948(a0)                         
0b78  6606         bne.b    $b80                                
0b7a  103c0001     move.b   #1, d0                              
0b7e  6002         bra.b    $b82                                
0b80  4200         clr.b    d0                                  
0b82  4a00         tst.b    d0                                  
0b84  661e         bne.b    $ba4                                
0b86  226efff8     movea.l  -8(a6), a1                          
0b8a  4aa90334     tst.l    820(a1)                             
0b8e  6f10         ble.b    $ba0                                
0b90  226efff8     movea.l  -8(a6), a1                          
0b94  4a2903b4     tst.b    948(a1)                             
0b98  6606         bne.b    $ba0                                
0b9a  103c0001     move.b   #1, d0                              
0b9e  6002         bra.b    $ba2                                
0ba0  4200         clr.b    d0                                  
0ba2  4a00         tst.b    d0                                  
0ba4  6700003a     beq.w    $be0                                
0ba8  206efff8     movea.l  -8(a6), a0                          
0bac  1028031e     move.b   798(a0), d0                         
0bb0  4880         ext.w    d0                                  
0bb2  c1fc01ef     muls.w   #495, d0                            
0bb6  223c00000064 move.l   #100, d1                            
0bbc  92aefff4     sub.l    -12(a6), d1                         
0bc0  92aefff0     sub.l    -16(a6), d1                         
0bc4  92aeffe8     sub.l    -24(a6), d1                         
0bc8  4ebaf56e     jsr      $138(pc)                            ; pc -> 0138
0bcc  2001         move.l   d1, d0                              
0bce  223c00000064 move.l   #100, d1                            
0bd4  c141         exg.l    d0, d1                              
0bd6  4ebaf5a0     jsr      $178(pc)                            ; pc -> 0178
0bda  2001         move.l   d1, d0                              
0bdc  2d40ffec     move.l   d0, -20(a6)                         
0be0  486effe4     pea.l    -28(a6)                             
0be4  206efff8     movea.l  -8(a6), a0                          
0be8  203c0000038d move.l   #909, d0                            
0bee  22280384     move.l   900(a0), d1                         
0bf2  4ebaf584     jsr      $178(pc)                            ; pc -> 0178
0bf6  068100000012 addi.l   #18, d1                             
0bfc  3f01         move.w   d1, -(a7)                           
0bfe  206efff8     movea.l  -8(a6), a0                          
0c02  203c0000038d move.l   #909, d0                            
0c08  22280388     move.l   904(a0), d1                         
0c0c  4ebaf56a     jsr      $178(pc)                            ; pc -> 0178
0c10  3f01         move.w   d1, -(a7)                           
0c12  a880         _SetPt                                       ; trap $a880
0c14  422debde     clr.b    -$1422(a5)                          
0c18  4227         clr.b    -(a7)                               
0c1a  2f2effe4     move.l   -28(a6), -(a7)                      
0c1e  2f2deaf0     move.l   -$1510(a5), -(a7)                   
0c22  a8e8         _PtInRgn                                     ; trap $a8e8
0c24  101f         move.b   (a7)+, d0                           
0c26  4a00         tst.b    d0                                  
0c28  6700002a     beq.w    $c54                                
0c2c  202effec     move.l   -20(a6), d0                         
0c30  e480         asr.l    #2, d0                              
0c32  2d40ffec     move.l   d0, -20(a6)                         
0c36  1b7c00ffebde move.b   #255, -$1422(a5)                    
0c3c  4227         clr.b    -(a7)                               
0c3e  2f2effe4     move.l   -28(a6), -(a7)                      
0c42  2f2deaf8     move.l   -$1508(a5), -(a7)                   
0c46  a8e8         _PtInRgn                                     ; trap $a8e8
0c48  101f         move.b   (a7)+, d0                           
0c4a  4a00         tst.b    d0                                  
0c4c  67000006     beq.w    $c54                                
0c50  422debdf     clr.b    -$1421(a5)                          
0c54  206efff8     movea.l  -8(a6), a0                          
0c58  202effec     move.l   -20(a6), d0                         
0c5c  b0a802d8     cmp.l    728(a0), d0                         
0c60  6f00001a     ble.w    $c7c                                
0c64  202dfdb4     move.l   -$24c(a5), d0                       
0c68  122dfddd     move.b   -$223(a5), d1                       
0c6c  4881         ext.w    d1                                  
0c6e  48c1         ext.l    d1                                  
0c70  4ebaf4c6     jsr      $138(pc)                            ; pc -> 0138
0c74  206efff8     movea.l  -8(a6), a0                          
0c78  d3a802d8     add.l    d1, 728(a0)                         
0c7c  206efff8     movea.l  -8(a6), a0                          
0c80  202effec     move.l   -20(a6), d0                         
0c84  b0a802d8     cmp.l    728(a0), d0                         
0c88  6c00001e     bge.w    $ca8                                
0c8c  102dfddd     move.b   -$223(a5), d0                       
0c90  5200         addq.b   #1, d0                              
0c92  222dfdb4     move.l   -$24c(a5), d1                       
0c96  4880         ext.w    d0                                  
0c98  48c0         ext.l    d0                                  
0c9a  4ebaf49c     jsr      $138(pc)                            ; pc -> 0138
0c9e  2001         move.l   d1, d0                              
0ca0  206efff8     movea.l  -8(a6), a0                          
0ca4  91a802d8     sub.l    d0, 728(a0)                         
0ca8  4e5e         unlk     a6                                  
0caa  588f         addq.l   #4, a7                              
0cac  4e75         rts                                          

; ---- CODE1:0cae ----
0cae  42a7         clr.l    -(a7)                               
0cb0  4e56ffdc     link.w   a6, #65500                          
0cb4  2d40fff8     move.l   d0, -8(a6)                          
0cb8  206efff8     movea.l  -8(a6), a0                          
0cbc  d1fc000000f2 adda.l   #242, a0                            
0cc2  2d48ffe0     move.l   a0, -32(a6)                         
0cc6  206effe0     movea.l  -32(a6), a0                         
0cca  203c00000023 move.l   #35, d0                             
0cd0  222802d8     move.l   728(a0), d1                         
0cd4  4ebaf462     jsr      $138(pc)                            ; pc -> 0138
0cd8  202dfdb4     move.l   -$24c(a5), d0                       
0cdc  4ebaf45a     jsr      $138(pc)                            ; pc -> 0138
0ce0  203c00002710 move.l   #10000, d0                          
0ce6  4ebaf490     jsr      $178(pc)                            ; pc -> 0178
0cea  2d41fff4     move.l   d1, -12(a6)                         
0cee  206effe0     movea.l  -32(a6), a0                         
0cf2  2d680384fff0 move.l   900(a0), -16(a6)                    
0cf8  206effe0     movea.l  -32(a6), a0                         
0cfc  2d680388ffec move.l   904(a0), -20(a6)                    
0d02  206effe0     movea.l  -32(a6), a0                         
0d06  203c00000064 move.l   #100, d0                            
0d0c  222802fe     move.l   766(a0), d1                         
0d10  4ebaf466     jsr      $178(pc)                            ; pc -> 0178
0d14  2001         move.l   d1, d0                              
0d16  4eba1308     jsr      $2020(pc)                           ; pc -> 2020
0d1a  222efff4     move.l   -12(a6), d1                         
0d1e  48c0         ext.l    d0                                  
0d20  4ebaf416     jsr      $138(pc)                            ; pc -> 0138
0d24  2001         move.l   d1, d0                              
0d26  223c00002710 move.l   #10000, d1                          
0d2c  c141         exg.l    d0, d1                              
0d2e  4ebaf448     jsr      $178(pc)                            ; pc -> 0178
0d32  2001         move.l   d1, d0                              
0d34  2d40ffe8     move.l   d0, -24(a6)                         
0d38  206effe0     movea.l  -32(a6), a0                         
0d3c  203c00000064 move.l   #100, d0                            
0d42  222802fe     move.l   766(a0), d1                         
0d46  4ebaf430     jsr      $178(pc)                            ; pc -> 0178
0d4a  06810000005a addi.l   #90, d1                             
0d50  2001         move.l   d1, d0                              
0d52  4eba12cc     jsr      $2020(pc)                           ; pc -> 2020
0d56  222efff4     move.l   -12(a6), d1                         
0d5a  48c0         ext.l    d0                                  
0d5c  4ebaf3da     jsr      $138(pc)                            ; pc -> 0138
0d60  2001         move.l   d1, d0                              
0d62  4480         neg.l    d0                                  
0d64  223c00002710 move.l   #10000, d1                          
0d6a  c141         exg.l    d0, d1                              
0d6c  4ebaf40a     jsr      $178(pc)                            ; pc -> 0178
0d70  2001         move.l   d1, d0                              
0d72  2d40ffe4     move.l   d0, -28(a6)                         
0d76  206effe0     movea.l  -32(a6), a0                         
0d7a  202effe8     move.l   -24(a6), d0                         
0d7e  d0a80384     add.l    900(a0), d0                         
0d82  4a80         tst.l    d0                                  
0d84  6f1a         ble.b    $da0                                
0d86  206effe0     movea.l  -32(a6), a0                         
0d8a  202effe8     move.l   -24(a6), d0                         
0d8e  d0a80384     add.l    900(a0), d0                         
0d92  0c800003d090 cmpi.l   #250000, d0                         
0d98  6c06         bge.b    $da0                                
0d9a  123c0001     move.b   #1, d1                              
0d9e  6002         bra.b    $da2                                
0da0  4201         clr.b    d1                                  
0da2  4a01         tst.b    d1                                  
0da4  6716         beq.b    $dbc                                
0da6  206effe0     movea.l  -32(a6), a0                         
0daa  222effe4     move.l   -28(a6), d1                         
0dae  d2a80388     add.l    904(a0), d1                         
0db2  4a81         tst.l    d1                                  
0db4  6f06         ble.b    $dbc                                
0db6  123c0001     move.b   #1, d1                              
0dba  6002         bra.b    $dbe                                
0dbc  4201         clr.b    d1                                  
0dbe  4a01         tst.b    d1                                  
0dc0  671a         beq.b    $ddc                                
0dc2  206effe0     movea.l  -32(a6), a0                         
0dc6  222effe4     move.l   -28(a6), d1                         
0dca  d2a80388     add.l    904(a0), d1                         
0dce  0c8100030d40 cmpi.l   #200000, d1                         
0dd4  6c06         bge.b    $ddc                                
0dd6  143c0001     move.b   #1, d2                              
0dda  6002         bra.b    $dde                                
0ddc  4202         clr.b    d2                                  
0dde  4a02         tst.b    d2                                  
0de0  67000174     beq.w    $f56                                
0de4  206effe0     movea.l  -32(a6), a0                         
0de8  202effe8     move.l   -24(a6), d0                         
0dec  d1a80384     add.l    d0, 900(a0)                         
0df0  206effe0     movea.l  -32(a6), a0                         
0df4  202effe4     move.l   -28(a6), d0                         
0df8  d1a80388     add.l    d0, 904(a0)                         
0dfc  206effe0     movea.l  -32(a6), a0                         
0e00  203c0000000a move.l   #10, d0                             
0e06  22280384     move.l   900(a0), d1                         
0e0a  4ebaf36c     jsr      $178(pc)                            ; pc -> 0178
0e0e  206effe0     movea.l  -32(a6), a0                         
0e12  31410390     move.w   d1, 912(a0)                         
0e16  206effe0     movea.l  -32(a6), a0                         
0e1a  203c0000000a move.l   #10, d0                             
0e20  22280388     move.l   904(a0), d1                         
0e24  4ebaf352     jsr      $178(pc)                            ; pc -> 0178
0e28  206effe0     movea.l  -32(a6), a0                         
0e2c  31410392     move.w   d1, 914(a0)                         
0e30  4a2deb70     tst.b    -$1490(a5)                          
0e34  67000056     beq.w    $e8c                                
0e38  2f2deb86     move.l   -$147a(a5), -(a7)                   
0e3c  a873         _SetPort                                     ; trap $a873
0e3e  3f3c0009     move.w   #9, -(a7)                           
0e42  a89c         _PenMode                                     ; trap $a89c
0e44  206effe0     movea.l  -32(a6), a0                         
0e48  223c0000038d move.l   #909, d1                            
0e4e  20280388     move.l   904(a0), d0                         
0e52  c141         exg.l    d0, d1                              
0e54  4ebaf322     jsr      $178(pc)                            ; pc -> 0178
0e58  2001         move.l   d1, d0                              
0e5a  206effe0     movea.l  -32(a6), a0                         
0e5e  223c0000038d move.l   #909, d1                            
0e64  24280384     move.l   900(a0), d2                         
0e68  c540         exg.l    d2, d0                              
0e6a  c141         exg.l    d0, d1                              
0e6c  4ebaf30a     jsr      $178(pc)                            ; pc -> 0178
0e70  2001         move.l   d1, d0                              
0e72  c540         exg.l    d2, d0                              
0e74  068200000012 addi.l   #18, d2                             
0e7a  c142         exg.l    d0, d2                              
0e7c  2202         move.l   d2, d1                              
0e7e  4eba37ac     jsr      $462c(pc)                           ; pc -> 462c
0e82  3f3c000a     move.w   #10, -(a7)                          
0e86  a89c         _PenMode                                     ; trap $a89c
0e88  4efa00cc     jmp      $f56(pc)                            ; pc -> 0f56
0e8c  2f2deb76     move.l   -$148a(a5), -(a7)                   
0e90  a873         _SetPort                                     ; trap $a873
0e92  203c0000c350 move.l   #50000, d0                          
0e98  222efff0     move.l   -16(a6), d1                         
0e9c  4ebaf2da     jsr      $178(pc)                            ; pc -> 0178
0ea0  206effe0     movea.l  -32(a6), a0                         
0ea4  203c0000c350 move.l   #50000, d0                          
0eaa  24280384     move.l   900(a0), d2                         
0eae  c541         exg.l    d2, d1                              
0eb0  4ebaf2c6     jsr      $178(pc)                            ; pc -> 0178
0eb4  c541         exg.l    d2, d1                              
0eb6  b481         cmp.l    d1, d2                              
0eb8  6626         bne.b    $ee0                                
0eba  203c0000c350 move.l   #50000, d0                          
0ec0  222effec     move.l   -20(a6), d1                         
0ec4  4ebaf2b2     jsr      $178(pc)                            ; pc -> 0178
0ec8  206effe0     movea.l  -32(a6), a0                         
0ecc  203c0000c350 move.l   #50000, d0                          
0ed2  24280388     move.l   904(a0), d2                         
0ed6  c541         exg.l    d2, d1                              
0ed8  4ebaf29e     jsr      $178(pc)                            ; pc -> 0178
0edc  c541         exg.l    d2, d1                              
0ede  b481         cmp.l    d1, d2                              
0ee0  67000014     beq.w    $ef6                                
0ee4  202deb76     move.l   -$148a(a5), d0                      
0ee8  222efff8     move.l   -8(a6), d1                          
0eec  4ead03f2     jsr      $3f2(a5)                            ; -> CODE10:0414 (jt 122)
0ef0  486d03f2     pea.l    $3f2(a5)                            
0ef4  a9f1         _UnloadSeg                                   ; trap $a9f1
0ef6  3f3c0009     move.w   #9, -(a7)                           
0efa  a89c         _PenMode                                     ; trap $a89c
0efc  206effe0     movea.l  -32(a6), a0                         
0f00  223c0000c350 move.l   #50000, d1                          
0f06  20280388     move.l   904(a0), d0                         
0f0a  c141         exg.l    d0, d1                              
0f0c  4ebaf26a     jsr      $178(pc)                            ; pc -> 0178
0f10  223c000001c7 move.l   #455, d1                            
0f16  c141         exg.l    d0, d1                              
0f18  4ebaf25e     jsr      $178(pc)                            ; pc -> 0178
0f1c  2001         move.l   d1, d0                              
0f1e  206effe0     movea.l  -32(a6), a0                         
0f22  223c0000c350 move.l   #50000, d1                          
0f28  24280384     move.l   900(a0), d2                         
0f2c  c540         exg.l    d2, d0                              
0f2e  c141         exg.l    d0, d1                              
0f30  4ebaf246     jsr      $178(pc)                            ; pc -> 0178
0f34  c540         exg.l    d2, d0                              
0f36  223c000001c7 move.l   #455, d1                            
0f3c  c540         exg.l    d2, d0                              
0f3e  c141         exg.l    d0, d1                              
0f40  4ebaf236     jsr      $178(pc)                            ; pc -> 0178
0f44  2001         move.l   d1, d0                              
0f46  c540         exg.l    d2, d0                              
0f48  c142         exg.l    d0, d2                              
0f4a  2202         move.l   d2, d1                              
0f4c  4eba36de     jsr      $462c(pc)                           ; pc -> 462c
0f50  3f3c000a     move.w   #10, -(a7)                          
0f54  a89c         _PenMode                                     ; trap $a89c
0f56  4e5e         unlk     a6                                  
0f58  588f         addq.l   #4, a7                              
0f5a  4e75         rts                                          

; ---- CODE1:0f5c ----
0f5c  42a7         clr.l    -(a7)                               
0f5e  4e56fff8     link.w   a6, #65528                          
0f62  2d40fff8     move.l   d0, -8(a6)                          
0f66  206efff8     movea.l  -8(a6), a0                          
0f6a  102dfdde     move.b   -$222(a5), d0                       
0f6e  4880         ext.w    d0                                  
0f70  c1fc000a     muls.w   #10, d0                             
0f74  5a80         addq.l   #5, d0                              
0f76  12280321     move.b   801(a0), d1                         
0f7a  4881         ext.w    d1                                  
0f7c  48c1         ext.l    d1                                  
0f7e  4ebaf1b8     jsr      $138(pc)                            ; pc -> 0138
0f82  206efff8     movea.l  -8(a6), a0                          
0f86  202802d8     move.l   728(a0), d0                         
0f8a  4ebaf1ac     jsr      $138(pc)                            ; pc -> 0138
0f8e  202dfdb4     move.l   -$24c(a5), d0                       
0f92  4ebaf1a4     jsr      $138(pc)                            ; pc -> 0138
0f96  203c00002710 move.l   #10000, d0                          
0f9c  4ebaf1da     jsr      $178(pc)                            ; pc -> 0178
0fa0  206efff8     movea.l  -8(a6), a0                          
0fa4  d3a802fe     add.l    d1, 766(a0)                         
0fa8  206efff8     movea.l  -8(a6), a0                          
0fac  202802fe     move.l   766(a0), d0                         
0fb0  068000008ca0 addi.l   #36000, d0                          
0fb6  223c00008ca0 move.l   #36000, d1                          
0fbc  c141         exg.l    d0, d1                              
0fbe  4ebaf1b8     jsr      $178(pc)                            ; pc -> 0178
0fc2  206efff8     movea.l  -8(a6), a0                          
0fc6  214002fe     move.l   d0, 766(a0)                         
0fca  4e5e         unlk     a6                                  
0fcc  588f         addq.l   #4, a7                              
0fce  4e75         rts                                          

; ---- CODE1:0fd0 ----
0fd0  42a7         clr.l    -(a7)                               
0fd2  4e56fff8     link.w   a6, #65528                          
0fd6  2d40fff8     move.l   d0, -8(a6)                          
0fda  206efff8     movea.l  -8(a6), a0                          
0fde  0ca800000834 cmpi.l   #2100, 690(a0)                      
0fe6  6f08         ble.b    $ff0                                
0fe8  226efff8     movea.l  -8(a6), a1                          
0fec  4aa90374     tst.l    884(a1)                             
0ff0  6f000034     ble.w    $1026                               
0ff4  102dfde2     move.b   -$21e(a5), d0                       
0ff8  4880         ext.w    d0                                  
0ffa  48c0         ext.l    d0                                  
0ffc  222dfdb4     move.l   -$24c(a5), d1                       
1000  4ebaf136     jsr      $138(pc)                            ; pc -> 0138
1004  206efff8     movea.l  -8(a6), a0                          
1008  93a80374     sub.l    d1, 884(a0)                         
100c  206efff8     movea.l  -8(a6), a0                          
1010  4aa80374     tst.l    884(a0)                             
1014  6c000010     bge.w    $1026                               
1018  422debdf     clr.b    -$1421(a5)                          
101c  41fa5149     lea.l    $6167(pc), a0                       ; pc -> 6167 "Sorry, you and your crew have expired due to the lack of oxygen!"
1020  2008         move.l   a0, d0                              
1022  4eba4d34     jsr      $5d58(pc)                           ; pc -> 5d58
1026  206efff8     movea.l  -8(a6), a0                          
102a  0ca800000834 cmpi.l   #2100, 690(a0)                      
1032  6e0c         bgt.b    $1040                               
1034  226efff8     movea.l  -8(a6), a1                          
1038  0ca9000186a0 cmpi.l   #100000, 884(a1)                    
1040  6e00001c     bgt.w    $105e                               
1044  102dfde2     move.b   -$21e(a5), d0                       
1048  5c00         addq.b   #6, d0                              
104a  4880         ext.w    d0                                  
104c  48c0         ext.l    d0                                  
104e  222dfdb4     move.l   -$24c(a5), d1                       
1052  4ebaf0e4     jsr      $138(pc)                            ; pc -> 0138
1056  206efff8     movea.l  -8(a6), a0                          
105a  d3a80374     add.l    d1, 884(a0)                         
105e  4e5e         unlk     a6                                  
1060  588f         addq.l   #4, a7                              
1062  4e75         rts                                          

; ---- CODE1:1064 ----
1064  42a7         clr.l    -(a7)                               
1066  4e56fff0     link.w   a6, #65520                          
106a  2d40fff8     move.l   d0, -8(a6)                          
106e  206efff8     movea.l  -8(a6), a0                          
1072  203c00000b29 move.l   #2857, d0                           
1078  22280004     move.l   4(a0), d1                           
107c  4ebaf0fa     jsr      $178(pc)                            ; pc -> 0178
1080  206efff8     movea.l  -8(a6), a0                          
1084  203c00000b29 move.l   #2857, d0                           
108a  2410         move.l   (a0), d2                            
108c  c541         exg.l    d2, d1                              
108e  4ebaf0e8     jsr      $178(pc)                            ; pc -> 0178
1092  c541         exg.l    d2, d1                              
1094  b481         cmp.l    d1, d2                              
1096  67000038     beq.w    $10d0                               
109a  486efff0     pea.l    -16(a6)                             
109e  3f3c01e6     move.w   #486, -(a7)                         
10a2  3f3c000f     move.w   #15, -(a7)                          
10a6  3f3c01ee     move.w   #494, -(a7)                         
10aa  3f3c003d     move.w   #61, -(a7)                          
10ae  a8a7         _SetRect                                     ; trap $a8a7
10b0  2f2deb82     move.l   -$147e(a5), -(a7)                   
10b4  a873         _SetPort                                     ; trap $a873
10b6  486efff0     pea.l    -16(a6)                             
10ba  a8a3         _EraseRect                                   ; trap $a8a3
10bc  202efff8     move.l   -8(a6), d0                          
10c0  4eba0014     jsr      $10d6(pc)                           ; pc -> 10d6
10c4  206efff8     movea.l  -8(a6), a0                          
10c8  226efff8     movea.l  -8(a6), a1                          
10cc  23500004     move.l   (a0), 4(a1)                         
10d0  4e5e         unlk     a6                                  
10d2  588f         addq.l   #4, a7                              
10d4  4e75         rts                                          

; ---- CODE1:10d6 ----
10d6  42a7         clr.l    -(a7)                               
10d8  4e56ffec     link.w   a6, #65516                          
10dc  2d40fff8     move.l   d0, -8(a6)                          
10e0  2f2deb82     move.l   -$147e(a5), -(a7)                   
10e4  a873         _SetPort                                     ; trap $a873
10e6  206efff8     movea.l  -8(a6), a0                          
10ea  203c000186a0 move.l   #100000, d0                         
10f0  9090         sub.l    (a0), d0                            
10f2  223c00000b29 move.l   #2857, d1                           
10f8  c141         exg.l    d0, d1                              
10fa  4ebaf07c     jsr      $178(pc)                            ; pc -> 0178
10fe  2001         move.l   d1, d0                              
1100  068000000015 addi.l   #21, d0                             
1106  2d40fff4     move.l   d0, -12(a6)                         
110a  486effec     pea.l    -20(a6)                             
110e  3f3c01e9     move.w   #489, -(a7)                         
1112  202efff4     move.l   -12(a6), d0                         
1116  5b80         subq.l   #5, d0                              
1118  3f00         move.w   d0, -(a7)                           
111a  3f3c01ef     move.w   #495, -(a7)                         
111e  202efff4     move.l   -12(a6), d0                         
1122  5c80         addq.l   #6, d0                              
1124  3f00         move.w   d0, -(a7)                           
1126  a8a7         _SetRect                                     ; trap $a8a7
1128  42a7         clr.l    -(a7)                               
112a  3f3c005f     move.w   #95, -(a7)                          
112e  a9bc         _GetPicture                                  ; trap $a9bc
1130  205f         movea.l  (a7)+, a0                           
1132  2f08         move.l   a0, -(a7)                           
1134  486effec     pea.l    -20(a6)                             
1138  a8f6         _DrawPicture                                 ; trap $a8f6
113a  206efff8     movea.l  -8(a6), a0                          
113e  0c9000002710 cmpi.l   #10000, (a0)                        
1144  6e000014     bgt.w    $115a                               
1148  206efff8     movea.l  -8(a6), a0                          
114c  5088         addq.l   #8, a0                              
114e  2f08         move.l   a0, -(a7)                           
1150  486deb20     pea.l    -$14e0(a5)                          
1154  a8bb         _FillOval                                    ; trap $a8bb
1156  4efa0010     jmp      $1168(pc)                           ; pc -> 1168
115a  206efff8     movea.l  -8(a6), a0                          
115e  5088         addq.l   #8, a0                              
1160  2f08         move.l   a0, -(a7)                           
1162  486deb30     pea.l    -$14d0(a5)                          
1166  a8bb         _FillOval                                    ; trap $a8bb
1168  4e5e         unlk     a6                                  
116a  588f         addq.l   #4, a7                              
116c  4e75         rts                                          

; ---- CODE1:116e ----
116e  42a7         clr.l    -(a7)                               
1170  4e56fff0     link.w   a6, #65520                          
1174  2d40fff8     move.l   d0, -8(a6)                          
1178  4a2debe9     tst.b    -$1417(a5)                          
117c  6710         beq.b    $118e                               
117e  206efff8     movea.l  -8(a6), a0                          
1182  4aa80354     tst.l    852(a0)                             
1186  6f06         ble.b    $118e                               
1188  103c0001     move.b   #1, d0                              
118c  6002         bra.b    $1190                               
118e  4200         clr.b    d0                                  
1190  4a00         tst.b    d0                                  
1192  6700001a     beq.w    $11ae                               
1196  202dfdb4     move.l   -$24c(a5), d0                       
119a  122dfde1     move.b   -$21f(a5), d1                       
119e  4881         ext.w    d1                                  
11a0  48c1         ext.l    d1                                  
11a2  4ebaef94     jsr      $138(pc)                            ; pc -> 0138
11a6  206efff8     movea.l  -8(a6), a0                          
11aa  93a80354     sub.l    d1, 852(a0)                         
11ae  206efff8     movea.l  -8(a6), a0                          
11b2  102803b4     move.b   948(a0), d0                         
11b6  4efa0158     jmp      $1310(pc)                           ; pc -> 1310
11ba  206efff8     movea.l  -8(a6), a0                          
11be  4aa80354     tst.l    852(a0)                             
11c2  6f0000c4     ble.w    $1288                               
11c6  206efff8     movea.l  -8(a6), a0                          
11ca  1028031e     move.b   798(a0), d0                         
11ce  4880         ext.w    d0                                  
11d0  48c0         ext.l    d0                                  
11d2  4eba195e     jsr      $2b32(pc)                           ; pc -> 2b32
11d6  122dfde1     move.b   -$21f(a5), d1                       
11da  4881         ext.w    d1                                  
11dc  48c1         ext.l    d1                                  
11de  d081         add.l    d1, d0                              
11e0  5380         subq.l   #1, d0                              
11e2  222dfdb4     move.l   -$24c(a5), d1                       
11e6  4ebaef50     jsr      $138(pc)                            ; pc -> 0138
11ea  e281         asr.l    #1, d1                              
11ec  206efff8     movea.l  -8(a6), a0                          
11f0  93a80354     sub.l    d1, 852(a0)                         
11f4  206efff8     movea.l  -8(a6), a0                          
11f8  4aa80354     tst.l    852(a0)                             
11fc  6e000020     bgt.w    $121e                               
1200  206efff8     movea.l  -8(a6), a0                          
1204  117c000103b4 move.b   #1, 948(a0)                         
120a  206efff8     movea.l  -8(a6), a0                          
120e  d1fc00000394 adda.l   #916, a0                            
1214  2008         move.l   a0, d0                              
1216  4eba0d2a     jsr      $1f42(pc)                           ; pc -> 1f42
121a  4efa006c     jmp      $1288(pc)                           ; pc -> 1288
121e  4a2debea     tst.b    -$1416(a5)                          
1222  6614         bne.b    $1238                               
1224  206efff8     movea.l  -8(a6), a0                          
1228  0ca8000f4240 cmpi.l   #1000000, 820(a0)                   
1230  6c06         bge.b    $1238                               
1232  103c0001     move.b   #1, d0                              
1236  6002         bra.b    $123a                               
1238  4200         clr.b    d0                                  
123a  4a00         tst.b    d0                                  
123c  6700004a     beq.w    $1288                               
1240  102dfde0     move.b   -$220(a5), d0                       
1244  5200         addq.b   #1, d0                              
1246  4880         ext.w    d0                                  
1248  c1fc0014     muls.w   #20, d0                             
124c  222dfdb4     move.l   -$24c(a5), d1                       
1250  4ebaeee6     jsr      $138(pc)                            ; pc -> 0138
1254  2001         move.l   d1, d0                              
1256  206efff8     movea.l  -8(a6), a0                          
125a  d1a80334     add.l    d0, 820(a0)                         
125e  206efff8     movea.l  -8(a6), a0                          
1262  0ca8000f4240 cmpi.l   #1000000, 820(a0)                   
126a  6d00001c     blt.w    $1288                               
126e  206efff8     movea.l  -8(a6), a0                          
1272  117c000103b6 move.b   #1, 950(a0)                         
1278  206efff8     movea.l  -8(a6), a0                          
127c  d1fc000003b6 adda.l   #950, a0                            
1282  2008         move.l   a0, d0                              
1284  4eba0c46     jsr      $1ecc(pc)                           ; pc -> 1ecc
1288  4efa009c     jmp      $1326(pc)                           ; pc -> 1326
128c  4a2debea     tst.b    -$1416(a5)                          
1290  6610         bne.b    $12a2                               
1292  206efff8     movea.l  -8(a6), a0                          
1296  4aa80334     tst.l    820(a0)                             
129a  6f06         ble.b    $12a2                               
129c  103c0001     move.b   #1, d0                              
12a0  6002         bra.b    $12a4                               
12a2  4200         clr.b    d0                                  
12a4  4a00         tst.b    d0                                  
12a6  6700005c     beq.w    $1304                               
12aa  206efff8     movea.l  -8(a6), a0                          
12ae  1028031e     move.b   798(a0), d0                         
12b2  5200         addq.b   #1, d0                              
12b4  4880         ext.w    d0                                  
12b6  48c0         ext.l    d0                                  
12b8  4eba1878     jsr      $2b32(pc)                           ; pc -> 2b32
12bc  122dfde0     move.b   -$220(a5), d1                       
12c0  5601         addq.b   #3, d1                              
12c2  242dfdb4     move.l   -$24c(a5), d2                       
12c6  4881         ext.w    d1                                  
12c8  48c1         ext.l    d1                                  
12ca  c540         exg.l    d2, d0                              
12cc  4ebaee6a     jsr      $138(pc)                            ; pc -> 0138
12d0  2002         move.l   d2, d0                              
12d2  4ebaee64     jsr      $138(pc)                            ; pc -> 0138
12d6  206efff8     movea.l  -8(a6), a0                          
12da  93a80334     sub.l    d1, 820(a0)                         
12de  206efff8     movea.l  -8(a6), a0                          
12e2  4aa80334     tst.l    820(a0)                             
12e6  6e00001c     bgt.w    $1304                               
12ea  206efff8     movea.l  -8(a6), a0                          
12ee  117c000103b4 move.b   #1, 948(a0)                         
12f4  206efff8     movea.l  -8(a6), a0                          
12f8  d1fc00000394 adda.l   #916, a0                            
12fe  2008         move.l   a0, d0                              
1300  4eba0c40     jsr      $1f42(pc)                           ; pc -> 1f42
1304  4efa0020     jmp      $1326(pc)                           ; pc -> 1326
1308  4efa001c     jmp      $1326(pc)                           ; pc -> 1326
130c  4efa0018     jmp      $1326(pc)                           ; pc -> 1326
1310  0c000002     cmpi.b   #2, d0                              
1314  6700fea4     beq.w    $11ba                               
1318  0c000000     cmpi.b   #0, d0                              
131c  6700ff6e     beq.w    $128c                               
1320  0c000001     cmpi.b   #1, d0                              
1324  67e2         beq.b    $1308                               
1326  4e5e         unlk     a6                                  
1328  588f         addq.l   #4, a7                              
132a  4e75         rts                                          

; ---- CODE1:132c ----
132c  42a7         clr.l    -(a7)                               
132e  4e56fff8     link.w   a6, #65528                          
1332  2d40fff8     move.l   d0, -8(a6)                          
1336  0c2d00ffebde cmpi.b   #255, -$1422(a5)                    
133c  660a         bne.b    $1348                               
133e  206efff8     movea.l  -8(a6), a0                          
1342  0c2800010320 cmpi.b   #1, 800(a0)                         
1348  6600001a     bne.w    $1364                               
134c  206efff8     movea.l  -8(a6), a0                          
1350  4a280320     tst.b    800(a0)                             
1354  206efff8     movea.l  -8(a6), a0                          
1358  d1fc00000320 adda.l   #800, a0                            
135e  2008         move.l   a0, d0                              
1360  4eba1e06     jsr      $3168(pc)                           ; pc -> 3168
1364  206efff8     movea.l  -8(a6), a0                          
1368  202dfdb4     move.l   -$24c(a5), d0                       
136c  12280320     move.b   800(a0), d1                         
1370  4881         ext.w    d1                                  
1372  48c1         ext.l    d1                                  
1374  4ebaedc2     jsr      $138(pc)                            ; pc -> 0138
1378  102dfddf     move.b   -$221(a5), d0                       
137c  5200         addq.b   #1, d0                              
137e  4880         ext.w    d0                                  
1380  48c0         ext.l    d0                                  
1382  4ebaedb4     jsr      $138(pc)                            ; pc -> 0138
1386  206efff8     movea.l  -8(a6), a0                          
138a  d3a802b2     add.l    d1, 690(a0)                         
138e  206efff8     movea.l  -8(a6), a0                          
1392  10280320     move.b   800(a0), d0                         
1396  4efa0194     jmp      $152c(pc)                           ; pc -> 152c
139a  206efff8     movea.l  -8(a6), a0                          
139e  0ca8000005dc cmpi.l   #1500, 690(a0)                      
13a6  6f0c         ble.b    $13b4                               
13a8  4a2deb70     tst.b    -$1490(a5)                          
13ac  6606         bne.b    $13b4                               
13ae  103c0001     move.b   #1, d0                              
13b2  6002         bra.b    $13b6                               
13b4  4200         clr.b    d0                                  
13b6  4a00         tst.b    d0                                  
13b8  670c         beq.b    $13c6                               
13ba  4a2deb71     tst.b    -$148f(a5)                          
13be  6606         bne.b    $13c6                               
13c0  103c0001     move.b   #1, d0                              
13c4  6002         bra.b    $13c8                               
13c6  4200         clr.b    d0                                  
13c8  4a00         tst.b    d0                                  
13ca  6700000e     beq.w    $13da                               
13ce  2f2deb7e     move.l   -$1482(a5), -(a7)                   
13d2  a91f         _SelectWindow                                ; trap $a91f
13d4  1b7c00ffeb71 move.b   #255, -$148f(a5)                    
13da  206efff8     movea.l  -8(a6), a0                          
13de  102dfde4     move.b   -$21c(a5), d0                       
13e2  4880         ext.w    d0                                  
13e4  c1fc03e8     muls.w   #1000, d0                           
13e8  b0a802b2     cmp.l    690(a0), d0                         
13ec  6c12         bge.b    $1400                               
13ee  206efff8     movea.l  -8(a6), a0                          
13f2  0c28000203b4 cmpi.b   #2, 948(a0)                         
13f8  6606         bne.b    $1400                               
13fa  103c0001     move.b   #1, d0                              
13fe  6002         bra.b    $1402                               
1400  4200         clr.b    d0                                  
1402  4a00         tst.b    d0                                  
1404  67000036     beq.w    $143c                               
1408  206efff8     movea.l  -8(a6), a0                          
140c  117c000103b4 move.b   #1, 948(a0)                         
1412  206efff8     movea.l  -8(a6), a0                          
1416  d1fc00000394 adda.l   #916, a0                            
141c  2008         move.l   a0, d0                              
141e  4eba0b22     jsr      $1f42(pc)                           ; pc -> 1f42
1422  206efff8     movea.l  -8(a6), a0                          
1426  117c000103b6 move.b   #1, 950(a0)                         
142c  206efff8     movea.l  -8(a6), a0                          
1430  d1fc000003b6 adda.l   #950, a0                            
1436  2008         move.l   a0, d0                              
1438  4eba0a92     jsr      $1ecc(pc)                           ; pc -> 1ecc
143c  206efff8     movea.l  -8(a6), a0                          
1440  202802b2     move.l   690(a0), d0                         
1444  048000001194 subi.l   #4500, d0                           
144a  223c00000045 move.l   #69, d1                             
1450  4ebaece6     jsr      $138(pc)                            ; pc -> 0138
1454  2001         move.l   d1, d0                              
1456  223c000001f4 move.l   #500, d1                            
145c  c141         exg.l    d0, d1                              
145e  4ebaed18     jsr      $178(pc)                            ; pc -> 0178
1462  2001         move.l   d1, d0                              
1464  223c00000045 move.l   #69, d1                             
146a  9280         sub.l    d0, d1                              
146c  2b41ebd2     move.l   d1, -$142e(a5)                      
1470  0cad00000045 cmpi.l   #69, -$142e(a5)                     
1478  6f00000a     ble.w    $1484                               
147c  2b7c00000045 move.l   #69, -$142e(a5)                     
1484  206efff8     movea.l  -8(a6), a0                          
1488  0ca800001388 cmpi.l   #5000, 690(a0)                      
1490  6f000006     ble.w    $1498                               
1494  42adebd2     clr.l    -$142e(a5)                          
1498  4efa00a8     jmp      $1542(pc)                           ; pc -> 1542
149c  206efff8     movea.l  -8(a6), a0                          
14a0  4aa802b2     tst.l    690(a0)                             
14a4  6c00001a     bge.w    $14c0                               
14a8  206efff8     movea.l  -8(a6), a0                          
14ac  42280320     clr.b    800(a0)                             
14b0  206efff8     movea.l  -8(a6), a0                          
14b4  d1fc00000320 adda.l   #800, a0                            
14ba  2008         move.l   a0, d0                              
14bc  4eba1caa     jsr      $3168(pc)                           ; pc -> 3168
14c0  206efff8     movea.l  -8(a6), a0                          
14c4  202802b2     move.l   690(a0), d0                         
14c8  048000001194 subi.l   #4500, d0                           
14ce  223c00000045 move.l   #69, d1                             
14d4  4ebaec62     jsr      $138(pc)                            ; pc -> 0138
14d8  2001         move.l   d1, d0                              
14da  223c000001f4 move.l   #500, d1                            
14e0  c141         exg.l    d0, d1                              
14e2  4ebaec94     jsr      $178(pc)                            ; pc -> 0178
14e6  2001         move.l   d1, d0                              
14e8  223c00000045 move.l   #69, d1                             
14ee  9280         sub.l    d0, d1                              
14f0  2b41ebd2     move.l   d1, -$142e(a5)                      
14f4  0cad00000045 cmpi.l   #69, -$142e(a5)                     
14fc  6f00000a     ble.w    $1508                               
1500  2b7c00000045 move.l   #69, -$142e(a5)                     
1508  206efff8     movea.l  -8(a6), a0                          
150c  0ca800001194 cmpi.l   #4500, 690(a0)                      
1514  6c00000a     bge.w    $1520                               
1518  2b7c00000045 move.l   #69, -$142e(a5)                     
1520  4efa0020     jmp      $1542(pc)                           ; pc -> 1542
1524  4efa001c     jmp      $1542(pc)                           ; pc -> 1542
1528  4efa0018     jmp      $1542(pc)                           ; pc -> 1542
152c  0c000001     cmpi.b   #1, d0                              
1530  6700fe68     beq.w    $139a                               
1534  0c00ffff     cmpi.b   #255, d0                            
1538  6700ff62     beq.w    $149c                               
153c  0c000000     cmpi.b   #0, d0                              
1540  67e2         beq.b    $1524                               
1542  206efff8     movea.l  -8(a6), a0                          
1546  0ca800007530 cmpi.l   #30000, 690(a0)                     
154e  6f00004e     ble.w    $159e                               
1552  102dfde6     move.b   -$21a(a5), d0                       
1556  4880         ext.w    d0                                  
1558  c1fc00b4     muls.w   #180, d0                            
155c  b0adeb96     cmp.l    -$146a(a5), d0                      
1560  6f00000e     ble.w    $1570                               
1564  202dfdb4     move.l   -$24c(a5), d0                       
1568  d1adeb96     add.l    d0, -$146a(a5)                      
156c  4efa002c     jmp      $159a(pc)                           ; pc -> 159a
1570  4267         clr.w    -(a7)                               
1572  a861         _Random                                      ; trap $a861
1574  301f         move.w   (a7)+, d0                           
1576  c1fc000e     muls.w   #14, d0                             
157a  4eba15b6     jsr      $2b32(pc)                           ; pc -> 2b32
157e  223c00008001 move.l   #32769, d1                          
1584  c141         exg.l    d0, d1                              
1586  4ebaebf0     jsr      $178(pc)                            ; pc -> 0178
158a  2001         move.l   d1, d0                              
158c  2200         move.l   d0, d1                              
158e  202efff8     move.l   -8(a6), d0                          
1592  4eba30d4     jsr      $4668(pc)                           ; pc -> 4668
1596  42adeb96     clr.l    -$146a(a5)                          
159a  4efa0006     jmp      $15a2(pc)                           ; pc -> 15a2
159e  42adeb96     clr.l    -$146a(a5)                          
15a2  4e5e         unlk     a6                                  
15a4  588f         addq.l   #4, a7                              
15a6  4e75         rts                                          

; ---- CODE1:15a8 ----
15a8  42a7         clr.l    -(a7)                               
15aa  4e56ffec     link.w   a6, #65516                          
15ae  2d40fff8     move.l   d0, -8(a6)                          
15b2  2d7c00000001 move.l   #1, -12(a6)                         
15ba  0cae0000000b cmpi.l   #11, -12(a6)                        
15c2  6c000154     bge.w    $1718                               
15c6  4efa0010     jmp      $15d8(pc)                           ; pc -> 15d8
15ca  52aefff4     addq.l   #1, -12(a6)                         
15ce  202efff4     move.l   -12(a6), d0                         
15d2  5380         subq.l   #1, d0                              
15d4  4efaffe4     jmp      $15ba(pc)                           ; pc -> 15ba
15d8  206efff8     movea.l  -8(a6), a0                          
15dc  202efff4     move.l   -12(a6), d0                         
15e0  223c00000026 move.l   #38, d1                             
15e6  4ebaeb50     jsr      $138(pc)                            ; pc -> 0138
15ea  d1c1         adda.l   d1, a0                              
15ec  4aa80014     tst.l    20(a0)                              
15f0  6f000122     ble.w    $1714                               
15f4  206efff8     movea.l  -8(a6), a0                          
15f8  202efff4     move.l   -12(a6), d0                         
15fc  223c00000026 move.l   #38, d1                             
1602  4ebaeb34     jsr      $138(pc)                            ; pc -> 0138
1606  d1c1         adda.l   d1, a0                              
1608  5c88         addq.l   #6, a0                              
160a  2d48ffec     move.l   a0, -20(a6)                         
160e  206effec     movea.l  -20(a6), a0                         
1612  202dfdb4     move.l   -$24c(a5), d0                       
1616  91a8000e     sub.l    d0, 14(a0)                          
161a  206effec     movea.l  -20(a6), a0                         
161e  4a280001     tst.b    1(a0)                               
1622  660000c4     bne.w    $16e8                               
1626  203c0000000e move.l   #14, d0                             
162c  222dfdb4     move.l   -$24c(a5), d1                       
1630  4ebaeb06     jsr      $138(pc)                            ; pc -> 0138
1634  2d41fff0     move.l   d1, -16(a6)                         
1638  206effec     movea.l  -20(a6), a0                         
163c  203c00000064 move.l   #100, d0                            
1642  2228000a     move.l   10(a0), d1                          
1646  4ebaeb30     jsr      $178(pc)                            ; pc -> 0178
164a  2001         move.l   d1, d0                              
164c  4eba09d2     jsr      $2020(pc)                           ; pc -> 2020
1650  222efff0     move.l   -16(a6), d1                         
1654  48c0         ext.l    d0                                  
1656  4ebaeae0     jsr      $138(pc)                            ; pc -> 0138
165a  2001         move.l   d1, d0                              
165c  223c00002710 move.l   #10000, d1                          
1662  c141         exg.l    d0, d1                              
1664  4ebaeb12     jsr      $178(pc)                            ; pc -> 0178
1668  2001         move.l   d1, d0                              
166a  206effec     movea.l  -20(a6), a0                         
166e  d1a80012     add.l    d0, 18(a0)                          
1672  206effec     movea.l  -20(a6), a0                         
1676  203c00000064 move.l   #100, d0                            
167c  2228000a     move.l   10(a0), d1                          
1680  4ebaeaf6     jsr      $178(pc)                            ; pc -> 0178
1684  06810000005a addi.l   #90, d1                             
168a  2001         move.l   d1, d0                              
168c  4eba0992     jsr      $2020(pc)                           ; pc -> 2020
1690  222efff0     move.l   -16(a6), d1                         
1694  48c0         ext.l    d0                                  
1696  4ebaeaa0     jsr      $138(pc)                            ; pc -> 0138
169a  2001         move.l   d1, d0                              
169c  4480         neg.l    d0                                  
169e  223c00002710 move.l   #10000, d1                          
16a4  c141         exg.l    d0, d1                              
16a6  4ebaead0     jsr      $178(pc)                            ; pc -> 0178
16aa  2001         move.l   d1, d0                              
16ac  206effec     movea.l  -20(a6), a0                         
16b0  d1a80016     add.l    d0, 22(a0)                          
16b4  206effec     movea.l  -20(a6), a0                         
16b8  203c0000000a move.l   #10, d0                             
16be  22280012     move.l   18(a0), d1                          
16c2  4ebaeab4     jsr      $178(pc)                            ; pc -> 0178
16c6  206effec     movea.l  -20(a6), a0                         
16ca  31410002     move.w   d1, 2(a0)                           
16ce  206effec     movea.l  -20(a6), a0                         
16d2  203c0000000a move.l   #10, d0                             
16d8  22280016     move.l   22(a0), d1                          
16dc  4ebaea9a     jsr      $178(pc)                            ; pc -> 0178
16e0  206effec     movea.l  -20(a6), a0                         
16e4  31410004     move.w   d1, 4(a0)                           
16e8  206effec     movea.l  -20(a6), a0                         
16ec  4aa8000e     tst.l    14(a0)                              
16f0  6e000022     bgt.w    $1714                               
16f4  206effec     movea.l  -20(a6), a0                         
16f8  4210         clr.b    (a0)                                
16fa  206effec     movea.l  -20(a6), a0                         
16fe  42280001     clr.b    1(a0)                               
1702  2f2deb82     move.l   -$147e(a5), -(a7)                   
1706  a873         _SetPort                                     ; trap $a873
1708  202efff8     move.l   -8(a6), d0                          
170c  222efff4     move.l   -12(a6), d1                         
1710  4eba1d52     jsr      $3464(pc)                           ; pc -> 3464
1714  4efafeb4     jmp      $15ca(pc)                           ; pc -> 15ca
1718  4e5e         unlk     a6                                  
171a  588f         addq.l   #4, a7                              
171c  4e75         rts                                          

; ---- CODE1:171e ----
171e  42a7         clr.l    -(a7)                               
1720  4e56ffec     link.w   a6, #65516                          
1724  48ee0007fff0 movem.l  d0-d2, -16(a6)                      
172a  2d7c00000001 move.l   #1, -20(a6)                         
1732  202effec     move.l   -20(a6), d0                         
1736  b0adeb9a     cmp.l    -$1466(a5), d0                      
173a  6e000342     bgt.w    $1a7e                               
173e  4efa0010     jmp      $1750(pc)                           ; pc -> 1750
1742  52aeffec     addq.l   #1, -20(a6)                         
1746  202effec     move.l   -20(a6), d0                         
174a  5380         subq.l   #1, d0                              
174c  4efaffe4     jmp      $1732(pc)                           ; pc -> 1732
1750  206efff0     movea.l  -16(a6), a0                         
1754  202effec     move.l   -20(a6), d0                         
1758  223c0000000c move.l   #12, d1                             
175e  4ebae9d8     jsr      $138(pc)                            ; pc -> 0138
1762  d1c1         adda.l   d1, a0                              
1764  4aa8004a     tst.l    74(a0)                              
1768  6e0002d4     bgt.w    $1a3e                               
176c  206efff4     movea.l  -12(a6), a0                         
1770  0c2800030102 cmpi.b   #3, 258(a0)                         
1776  6624         bne.b    $179c                               
1778  226efff0     movea.l  -16(a6), a1                         
177c  202effec     move.l   -20(a6), d0                         
1780  223c0000000c move.l   #12, d1                             
1786  4ebae9b0     jsr      $138(pc)                            ; pc -> 0138
178a  d3c1         adda.l   d1, a1                              
178c  0ca9ffff8300 cmpi.l   #4294935296, 74(a1)                 
1794  6706         beq.b    $179c                               
1796  103c0001     move.b   #1, d0                              
179a  6002         bra.b    $179e                               
179c  4200         clr.b    d0                                  
179e  4a00         tst.b    d0                                  
17a0  670c         beq.b    $17ae                               
17a2  4a2dec06     tst.b    -$13fa(a5)                          
17a6  6606         bne.b    $17ae                               
17a8  103c0001     move.b   #1, d0                              
17ac  6002         bra.b    $17b0                               
17ae  4200         clr.b    d0                                  
17b0  4a00         tst.b    d0                                  
17b2  670000fe     beq.w    $18b2                               
17b6  206efff0     movea.l  -16(a6), a0                         
17ba  202effec     move.l   -20(a6), d0                         
17be  223c0000000c move.l   #12, d1                             
17c4  4ebae972     jsr      $138(pc)                            ; pc -> 0138
17c8  d1c1         adda.l   d1, a0                              
17ca  217cffff8300 move.l   #4294935296, 74(a0)                 
17d2  206efff0     movea.l  -16(a6), a0                         
17d6  202effec     move.l   -20(a6), d0                         
17da  223c0000000c move.l   #12, d1                             
17e0  4ebae956     jsr      $138(pc)                            ; pc -> 0138
17e4  d1c1         adda.l   d1, a0                              
17e6  203c00001388 move.l   #5000, d0                           
17ec  22280052     move.l   82(a0), d1                          
17f0  4ebae986     jsr      $178(pc)                            ; pc -> 0178
17f4  203c00000003 move.l   #3, d0                              
17fa  9081         sub.l    d1, d0                              
17fc  223c00000005 move.l   #5, d1                              
1802  4ebae934     jsr      $138(pc)                            ; pc -> 0138
1806  2001         move.l   d1, d0                              
1808  206efff0     movea.l  -16(a6), a0                         
180c  222effec     move.l   -20(a6), d1                         
1810  243c0000000c move.l   #12, d2                             
1816  c540         exg.l    d2, d0                              
1818  4ebae91e     jsr      $138(pc)                            ; pc -> 0138
181c  2002         move.l   d2, d0                              
181e  d1c1         adda.l   d1, a0                              
1820  223c00001388 move.l   #5000, d1                           
1826  2428004e     move.l   78(a0), d2                          
182a  c540         exg.l    d2, d0                              
182c  c141         exg.l    d0, d1                              
182e  4ebae948     jsr      $178(pc)                            ; pc -> 0178
1832  2001         move.l   d1, d0                              
1834  c540         exg.l    d2, d0                              
1836  5282         addq.l   #1, d2                              
1838  d082         add.l    d2, d0                              
183a  206efff4     movea.l  -12(a6), a0                         
183e  12280104     move.b   260(a0), d1                         
1842  4881         ext.w    d1                                  
1844  48c1         ext.l    d1                                  
1846  b280         cmp.l    d0, d1                              
1848  66000068     bne.w    $18b2                               
184c  52adebfe     addq.l   #1, -$1402(a5)                      
1850  202debfe     move.l   -$1402(a5), d0                      
1854  5380         subq.l   #1, d0                              
1856  206efff4     movea.l  -12(a6), a0                         
185a  10280100     move.b   256(a0), d0                         
185e  4880         ext.w    d0                                  
1860  48c0         ext.l    d0                                  
1862  b0adebfe     cmp.l    -$1402(a5), d0                      
1866  6632         bne.b    $189a                               
1868  206efff4     movea.l  -12(a6), a0                         
186c  0c28000f0105 cmpi.b   #15, 261(a0)                        
1872  6d14         blt.b    $1888                               
1874  226efff4     movea.l  -12(a6), a1                         
1878  10290105     move.b   261(a1), d0                         
187c  4880         ext.w    d0                                  
187e  c1fc0e10     muls.w   #3600, d0                           
1882  b0adebee     cmp.l    -$1412(a5), d0                      
1886  6f06         ble.b    $188e                               
1888  103c0001     move.b   #1, d0                              
188c  6002         bra.b    $1890                               
188e  4200         clr.b    d0                                  
1890  4a00         tst.b    d0                                  
1892  6706         beq.b    $189a                               
1894  103c0001     move.b   #1, d0                              
1898  6002         bra.b    $189c                               
189a  4200         clr.b    d0                                  
189c  4a00         tst.b    d0                                  
189e  67000012     beq.w    $18b2                               
18a2  1b7c00ffec06 move.b   #255, -$13fa(a5)                    
18a8  41fa4776     lea.l    $6020(pc), a0                       ; pc -> 6020 "Mines laid successfully.  Return to allied area to complete your mission."
18ac  2008         move.l   a0, d0                              
18ae  4eba44a8     jsr      $5d58(pc)                           ; pc -> 5d58
18b2  0c2d0003ebdc cmpi.b   #3, -$1424(a5)                      
18b8  6c0c         bge.b    $18c6                               
18ba  4a2deb70     tst.b    -$1490(a5)                          
18be  6706         beq.b    $18c6                               
18c0  103c0001     move.b   #1, d0                              
18c4  6002         bra.b    $18c8                               
18c6  4200         clr.b    d0                                  
18c8  4a00         tst.b    d0                                  
18ca  67000076     beq.w    $1942                               
18ce  2f2deb86     move.l   -$147a(a5), -(a7)                   
18d2  a873         _SetPort                                     ; trap $a873
18d4  3f3c0002     move.w   #2, -(a7)                           
18d8  3f3c0002     move.w   #2, -(a7)                           
18dc  a89b         _PenSize                                     ; trap $a89b
18de  206efff0     movea.l  -16(a6), a0                         
18e2  222effec     move.l   -20(a6), d1                         
18e6  203c0000000c move.l   #12, d0                             
18ec  4ebae84a     jsr      $138(pc)                            ; pc -> 0138
18f0  d1c1         adda.l   d1, a0                              
18f2  203c0000005b move.l   #91, d0                             
18f8  22280052     move.l   82(a0), d1                          
18fc  4ebae87a     jsr      $178(pc)                            ; pc -> 0178
1900  206efff0     movea.l  -16(a6), a0                         
1904  202effec     move.l   -20(a6), d0                         
1908  243c0000000c move.l   #12, d2                             
190e  c541         exg.l    d2, d1                              
1910  4ebae826     jsr      $138(pc)                            ; pc -> 0138
1914  2001         move.l   d1, d0                              
1916  2202         move.l   d2, d1                              
1918  d1c0         adda.l   d0, a0                              
191a  203c0000005b move.l   #91, d0                             
1920  2428004e     move.l   78(a0), d2                          
1924  c541         exg.l    d2, d1                              
1926  4ebae850     jsr      $178(pc)                            ; pc -> 0178
192a  c541         exg.l    d2, d1                              
192c  068200000012 addi.l   #18, d2                             
1932  2002         move.l   d2, d0                              
1934  4eba2cf6     jsr      $462c(pc)                           ; pc -> 462c
1938  3f3c0001     move.w   #1, -(a7)                           
193c  3f3c0001     move.w   #1, -(a7)                           
1940  a89b         _PenSize                                     ; trap $a89b
1942  0c2d0006ebdc cmpi.b   #6, -$1424(a5)                      
1948  6c0c         bge.b    $1956                               
194a  4a2deb70     tst.b    -$1490(a5)                          
194e  6606         bne.b    $1956                               
1950  103c0001     move.b   #1, d0                              
1954  6002         bra.b    $1958                               
1956  4200         clr.b    d0                                  
1958  4a00         tst.b    d0                                  
195a  670000de     beq.w    $1a3a                               
195e  206efff0     movea.l  -16(a6), a0                         
1962  202effec     move.l   -20(a6), d0                         
1966  223c0000000c move.l   #12, d1                             
196c  4ebae7ca     jsr      $138(pc)                            ; pc -> 0138
1970  d1c1         adda.l   d1, a0                              
1972  203c00001388 move.l   #5000, d0                           
1978  2228004e     move.l   78(a0), d1                          
197c  4ebae7fa     jsr      $178(pc)                            ; pc -> 0178
1980  206efff8     movea.l  -8(a6), a0                          
1984  30280390     move.w   912(a0), d0                         
1988  48c0         ext.l    d0                                  
198a  81fc1388     divs.w   #5000, d0                           
198e  48c0         ext.l    d0                                  
1990  b081         cmp.l    d1, d0                              
1992  6634         bne.b    $19c8                               
1994  206efff0     movea.l  -16(a6), a0                         
1998  202effec     move.l   -20(a6), d0                         
199c  223c0000000c move.l   #12, d1                             
19a2  4ebae794     jsr      $138(pc)                            ; pc -> 0138
19a6  d1c1         adda.l   d1, a0                              
19a8  203c00001388 move.l   #5000, d0                           
19ae  22280052     move.l   82(a0), d1                          
19b2  4ebae7c4     jsr      $178(pc)                            ; pc -> 0178
19b6  206efff8     movea.l  -8(a6), a0                          
19ba  30280392     move.w   914(a0), d0                         
19be  48c0         ext.l    d0                                  
19c0  81fc1388     divs.w   #5000, d0                           
19c4  48c0         ext.l    d0                                  
19c6  b081         cmp.l    d1, d0                              
19c8  66000070     bne.w    $1a3a                               
19cc  2f2deb76     move.l   -$148a(a5), -(a7)                   
19d0  a873         _SetPort                                     ; trap $a873
19d2  3f3c0002     move.w   #2, -(a7)                           
19d6  3f3c0002     move.w   #2, -(a7)                           
19da  a89b         _PenSize                                     ; trap $a89b
19dc  206efff0     movea.l  -16(a6), a0                         
19e0  222effec     move.l   -20(a6), d1                         
19e4  203c0000000c move.l   #12, d0                             
19ea  4ebae74c     jsr      $138(pc)                            ; pc -> 0138
19ee  d1c1         adda.l   d1, a0                              
19f0  203c0000002d move.l   #45, d0                             
19f6  22280052     move.l   82(a0), d1                          
19fa  4ebae77c     jsr      $178(pc)                            ; pc -> 0178
19fe  206efff0     movea.l  -16(a6), a0                         
1a02  202effec     move.l   -20(a6), d0                         
1a06  243c0000000c move.l   #12, d2                             
1a0c  c541         exg.l    d2, d1                              
1a0e  4ebae728     jsr      $138(pc)                            ; pc -> 0138
1a12  2001         move.l   d1, d0                              
1a14  2202         move.l   d2, d1                              
1a16  d1c0         adda.l   d0, a0                              
1a18  203c0000002d move.l   #45, d0                             
1a1e  2428004e     move.l   78(a0), d2                          
1a22  c541         exg.l    d2, d1                              
1a24  4ebae752     jsr      $178(pc)                            ; pc -> 0178
1a28  c541         exg.l    d2, d1                              
1a2a  2002         move.l   d2, d0                              
1a2c  4eba2bfe     jsr      $462c(pc)                           ; pc -> 462c
1a30  3f3c0001     move.w   #1, -(a7)                           
1a34  3f3c0001     move.w   #1, -(a7)                           
1a38  a89b         _PenSize                                     ; trap $a89b
1a3a  4efa003e     jmp      $1a7a(pc)                           ; pc -> 1a7a
1a3e  206efff0     movea.l  -16(a6), a0                         
1a42  202effec     move.l   -20(a6), d0                         
1a46  223c0000000c move.l   #12, d1                             
1a4c  4ebae6ea     jsr      $138(pc)                            ; pc -> 0138
1a50  d1c1         adda.l   d1, a0                              
1a52  0ca8ffff8300 cmpi.l   #4294935296, 74(a0)                 
1a5a  6700001e     beq.w    $1a7a                               
1a5e  206efff0     movea.l  -16(a6), a0                         
1a62  202effec     move.l   -20(a6), d0                         
1a66  223c0000000c move.l   #12, d1                             
1a6c  4ebae6ca     jsr      $138(pc)                            ; pc -> 0138
1a70  d1c1         adda.l   d1, a0                              
1a72  202dfdb0     move.l   -$250(a5), d0                       
1a76  91a8004a     sub.l    d0, 74(a0)                          
1a7a  4efafcc6     jmp      $1742(pc)                           ; pc -> 1742
1a7e  4e5e         unlk     a6                                  
1a80  588f         addq.l   #4, a7                              
1a82  4e75         rts                                          

; ---- CODE1:1a84 ----
1a84  42a7         clr.l    -(a7)                               
1a86  4e56ffe8     link.w   a6, #65512                          
1a8a  48ee0007fff0 movem.l  d0-d2, -16(a6)                      
1a90  41fa462f     lea.l    $60c1(pc), a0                       ; pc -> 60c1 "Untitled"
1a94  2d48ffe8     move.l   a0, -24(a6)                         
1a98  42a7         clr.l    -(a7)                               
1a9a  42a7         clr.l    -(a7)                               
1a9c  2f2efff0     move.l   -16(a6), -(a7)                      
1aa0  202effe8     move.l   -24(a6), d0                         
1aa4  4ebae748     jsr      $1ee(pc)                            ; pc -> 01ee
1aa8  2f08         move.l   a0, -(a7)                           
1aaa  1f3c00ff     move.b   #255, -(a7)                         
1aae  3f2efffa     move.w   -6(a6), -(a7)                       
1ab2  2f3cffffffff move.l   #4294967295, -(a7)                  
1ab8  4227         clr.b    -(a7)                               
1aba  2f2efff4     move.l   -12(a6), -(a7)                      
1abe  a913         _NewWindow                                   ; trap $a913
1ac0  205f         movea.l  (a7)+, a0                           
1ac2  2d48ffec     move.l   a0, -20(a6)                         
1ac6  202effe8     move.l   -24(a6), d0                         
1aca  4ebae73e     jsr      $20a(pc)                            ; pc -> 020a
1ace  2f2effec     move.l   -20(a6), -(a7)                      
1ad2  a873         _SetPort                                     ; trap $a873
1ad4  3f3c0009     move.w   #9, -(a7)                           
1ad8  a889         _TextMode                                    ; trap $a889
1ada  3f3c000a     move.w   #10, -(a7)                          
1ade  a89c         _PenMode                                     ; trap $a89c
1ae0  3f3c0009     move.w   #9, -(a7)                           
1ae4  a88a         _TextSize                                    ; trap $a88a
1ae6  206effec     movea.l  -20(a6), a0                         
1aea  4e5e         unlk     a6                                  
1aec  588f         addq.l   #4, a7                              
1aee  4e75         rts                                          

; ---- CODE1:1af0 ----
1af0  42a7         clr.l    -(a7)                               
1af2  4e56fff4     link.w   a6, #65524                          
1af6  2d40fff8     move.l   d0, -8(a6)                          
1afa  206efff8     movea.l  -8(a6), a0                          
1afe  203c00000168 move.l   #360, d0                            
1b04  2210         move.l   (a0), d1                            
1b06  4ebae630     jsr      $138(pc)                            ; pc -> 0138
1b0a  206efff8     movea.l  -8(a6), a0                          
1b0e  20280008     move.l   8(a0), d0                           
1b12  4ebae664     jsr      $178(pc)                            ; pc -> 0178
1b16  06810000010e addi.l   #270, d1                            
1b1c  2d41fff4     move.l   d1, -12(a6)                         
1b20  2f2deb82     move.l   -$147e(a5), -(a7)                   
1b24  a873         _SetPort                                     ; trap $a873
1b26  206efff8     movea.l  -8(a6), a0                          
1b2a  226efff8     movea.l  -8(a6), a1                          
1b2e  32290014     move.w   20(a1), d1                          
1b32  48c1         ext.l    d1                                  
1b34  226efff8     movea.l  -8(a6), a1                          
1b38  30290016     move.w   22(a1), d0                          
1b3c  48c0         ext.l    d0                                  
1b3e  2428000c     move.l   12(a0), d2                          
1b42  262efff4     move.l   -12(a6), d3                         
1b46  4eba046c     jsr      $1fb4(pc)                           ; pc -> 1fb4
1b4a  4e5e         unlk     a6                                  
1b4c  588f         addq.l   #4, a7                              
1b4e  4e75         rts                                          

; ---- CODE1:1b50 ----
1b50  42a7         clr.l    -(a7)                               
1b52  4e56fff4     link.w   a6, #65524                          
1b56  486efff4     pea.l    -12(a6)                             
1b5a  4267         clr.w    -(a7)                               
1b5c  4267         clr.w    -(a7)                               
1b5e  3f3c0200     move.w   #512, -(a7)                         
1b62  3f3c0156     move.w   #342, -(a7)                         
1b66  a8a7         _SetRect                                     ; trap $a8a7
1b68  486efff4     pea.l    -12(a6)                             
1b6c  a8a3         _EraseRect                                   ; trap $a8a3
1b6e  4e5e         unlk     a6                                  
1b70  588f         addq.l   #4, a7                              
1b72  4e75         rts                                          

; ---- CODE1:1b74 ----
1b74  42a7         clr.l    -(a7)                               
1b76  4e56fff0     link.w   a6, #65520                          
1b7a  48ee0003fff4 movem.l  d0-d1, -12(a6)                      
1b80  206efff4     movea.l  -12(a6), a0                         
1b84  102efffb     move.b   -5(a6), d0                          
1b88  024000ff     andi.w   #255, d0                            
1b8c  02800000ffff andi.l   #65535, d0                          
1b92  223c00000026 move.l   #38, d1                             
1b98  4ebae5c4     jsr      $15e(pc)                            ; pc -> 015e
1b9c  d1c1         adda.l   d1, a0                              
1b9e  d1fc000000e4 adda.l   #228, a0                            
1ba4  2d48fff0     move.l   a0, -16(a6)                         
1ba8  206efff0     movea.l  -16(a6), a0                         
1bac  10bc00ff     move.b   #255, (a0)                          
1bb0  206efff0     movea.l  -16(a6), a0                         
1bb4  d1fc0000001a adda.l   #26, a0                             
1bba  2f08         move.l   a0, -(a7)                           
1bbc  486deb20     pea.l    -$14e0(a5)                          
1bc0  a8a5         _FillRect                                    ; trap $a8a5
1bc2  206efff4     movea.l  -12(a6), a0                         
1bc6  226efff0     movea.l  -16(a6), a1                         
1bca  236803840012 move.l   900(a0), 18(a1)                     
1bd0  206efff4     movea.l  -12(a6), a0                         
1bd4  226efff0     movea.l  -16(a6), a1                         
1bd8  236803880016 move.l   904(a0), 22(a1)                     
1bde  206efff4     movea.l  -12(a6), a0                         
1be2  226efff0     movea.l  -16(a6), a1                         
1be6  336803900002 move.w   912(a0), 2(a1)                      
1bec  206efff4     movea.l  -12(a6), a0                         
1bf0  226efff0     movea.l  -16(a6), a1                         
1bf4  336803920004 move.w   914(a0), 4(a1)                      
1bfa  0c2e0007fffb cmpi.b   #7, -5(a6)                          
1c00  6c000014     bge.w    $1c16                               
1c04  206efff4     movea.l  -12(a6), a0                         
1c08  226efff0     movea.l  -16(a6), a1                         
1c0c  236802fe000a move.l   766(a0), 10(a1)                     
1c12  4efa0024     jmp      $1c38(pc)                           ; pc -> 1c38
1c16  206efff4     movea.l  -12(a6), a0                         
1c1a  202802fe     move.l   766(a0), d0                         
1c1e  068000004650 addi.l   #18000, d0                          
1c24  223c00008ca0 move.l   #36000, d1                          
1c2a  c141         exg.l    d0, d1                              
1c2c  4ebae54a     jsr      $178(pc)                            ; pc -> 0178
1c30  206efff0     movea.l  -16(a6), a0                         
1c34  2140000a     move.l   d0, 10(a0)                          
1c38  102dfde3     move.b   -$21d(a5), d0                       
1c3c  4880         ext.w    d0                                  
1c3e  c1fc0546     muls.w   #1350, d0                           
1c42  206efff0     movea.l  -16(a6), a0                         
1c46  2140000e     move.l   d0, 14(a0)                          
1c4a  206efff4     movea.l  -12(a6), a0                         
1c4e  53a800e0     subq.l   #1, 224(a0)                         
1c52  206efff4     movea.l  -12(a6), a0                         
1c56  d1fc000000de adda.l   #222, a0                            
1c5c  2008         move.l   a0, d0                              
1c5e  4eba0008     jsr      $1c68(pc)                           ; pc -> 1c68
1c62  4e5e         unlk     a6                                  
1c64  588f         addq.l   #4, a7                              
1c66  4e75         rts                                          

; ---- CODE1:1c68 ----
1c68  42a7         clr.l    -(a7)                               
1c6a  4e56fff2     link.w   a6, #65522                          
1c6e  2d40fff8     move.l   d0, -8(a6)                          
1c72  2f2deb82     move.l   -$147e(a5), -(a7)                   
1c76  a873         _SetPort                                     ; trap $a873
1c78  206efff8     movea.l  -8(a6), a0                          
1c7c  d1fc000001bc adda.l   #444, a0                            
1c82  2f08         move.l   a0, -(a7)                           
1c84  a8a3         _EraseRect                                   ; trap $a8a3
1c86  206efff8     movea.l  -8(a6), a0                          
1c8a  3f2801aa     move.w   426(a0), -(a7)                      
1c8e  206efff8     movea.l  -8(a6), a0                          
1c92  3f2801a8     move.w   424(a0), -(a7)                      
1c96  a893         _MoveTo                                      ; trap $a893
1c98  206efff8     movea.l  -8(a6), a0                          
1c9c  20280002     move.l   2(a0), d0                           
1ca0  41eefff2     lea.l    -14(a6), a0                         
1ca4  2208         move.l   a0, d1                              
1ca6  4eba1230     jsr      $2ed8(pc)                           ; pc -> 2ed8
1caa  3f3c000c     move.w   #12, -(a7)                          
1cae  a88a         _TextSize                                    ; trap $a88a
1cb0  41eefff2     lea.l    -14(a6), a0                         
1cb4  2008         move.l   a0, d0                              
1cb6  4eba299a     jsr      $4652(pc)                           ; pc -> 4652
1cba  3f3c0009     move.w   #9, -(a7)                           
1cbe  a88a         _TextSize                                    ; trap $a88a
1cc0  4e5e         unlk     a6                                  
1cc2  588f         addq.l   #4, a7                              
1cc4  4e75         rts                                          

; ---- CODE1:1cc6 ----
1cc6  42a7         clr.l    -(a7)                               
1cc8  4e56ffec     link.w   a6, #65516                          
1ccc  2d40fff8     move.l   d0, -8(a6)                          
1cd0  2f2deb82     move.l   -$147e(a5), -(a7)                   
1cd4  a873         _SetPort                                     ; trap $a873
1cd6  486effec     pea.l    -20(a6)                             
1cda  3f3c01b9     move.w   #441, -(a7)                         
1cde  3f3c0011     move.w   #17, -(a7)                          
1ce2  3f3c01d2     move.w   #466, -(a7)                         
1ce6  3f3c002a     move.w   #42, -(a7)                          
1cea  a8a7         _SetRect                                     ; trap $a8a7
1cec  42a7         clr.l    -(a7)                               
1cee  206efff8     movea.l  -8(a6), a0                          
1cf2  10280009     move.b   9(a0), d0                           
1cf6  06000060     addi.b   #96, d0                             
1cfa  4880         ext.w    d0                                  
1cfc  3f00         move.w   d0, -(a7)                           
1cfe  a9bc         _GetPicture                                  ; trap $a9bc
1d00  205f         movea.l  (a7)+, a0                           
1d02  2f08         move.l   a0, -(a7)                           
1d04  486effec     pea.l    -20(a6)                             
1d08  a8f6         _DrawPicture                                 ; trap $a8f6
1d0a  4e5e         unlk     a6                                  
1d0c  588f         addq.l   #4, a7                              
1d0e  4e75         rts                                          

; ---- CODE1:1d10 ----
1d10  42a7         clr.l    -(a7)                               
1d12  4e56ffee     link.w   a6, #65518                          
1d16  2d40fff8     move.l   d0, -8(a6)                          
1d1a  2f2deb82     move.l   -$147e(a5), -(a7)                   
1d1e  a873         _SetPort                                     ; trap $a873
1d20  2d7c00000001 move.l   #1, -12(a6)                         
1d28  0cae0000000b cmpi.l   #11, -12(a6)                        
1d30  6c00010c     bge.w    $1e3e                               
1d34  4efa0010     jmp      $1d46(pc)                           ; pc -> 1d46
1d38  52aefff4     addq.l   #1, -12(a6)                         
1d3c  202efff4     move.l   -12(a6), d0                         
1d40  5380         subq.l   #1, d0                              
1d42  4efaffe4     jmp      $1d28(pc)                           ; pc -> 1d28
1d46  206efff8     movea.l  -8(a6), a0                          
1d4a  202efff4     move.l   -12(a6), d0                         
1d4e  223c00000026 move.l   #38, d1                             
1d54  4ebae3e2     jsr      $138(pc)                            ; pc -> 0138
1d58  d1c1         adda.l   d1, a0                              
1d5a  4aa80014     tst.l    20(a0)                              
1d5e  6f000028     ble.w    $1d88                               
1d62  206efff8     movea.l  -8(a6), a0                          
1d66  202efff4     move.l   -12(a6), d0                         
1d6a  223c00000026 move.l   #38, d1                             
1d70  4ebae3c6     jsr      $138(pc)                            ; pc -> 0138
1d74  d1c1         adda.l   d1, a0                              
1d76  d1fc00000020 adda.l   #32, a0                             
1d7c  2f08         move.l   a0, -(a7)                           
1d7e  486deb20     pea.l    -$14e0(a5)                          
1d82  a8a5         _FillRect                                    ; trap $a8a5
1d84  4efa00b4     jmp      $1e3a(pc)                           ; pc -> 1e3a
1d88  206efff8     movea.l  -8(a6), a0                          
1d8c  202efff4     move.l   -12(a6), d0                         
1d90  223c00000026 move.l   #38, d1                             
1d96  4ebae3a0     jsr      $138(pc)                            ; pc -> 0138
1d9a  d1c1         adda.l   d1, a0                              
1d9c  3f28002a     move.w   42(a0), -(a7)                       
1da0  206efff8     movea.l  -8(a6), a0                          
1da4  202efff4     move.l   -12(a6), d0                         
1da8  223c00000026 move.l   #38, d1                             
1dae  4ebae388     jsr      $138(pc)                            ; pc -> 0138
1db2  d1c1         adda.l   d1, a0                              
1db4  3f280028     move.w   40(a0), -(a7)                       
1db8  a893         _MoveTo                                      ; trap $a893
1dba  206efff8     movea.l  -8(a6), a0                          
1dbe  202efff4     move.l   -12(a6), d0                         
1dc2  223c00000026 move.l   #38, d1                             
1dc8  4ebae36e     jsr      $138(pc)                            ; pc -> 0138
1dcc  d1c1         adda.l   d1, a0                              
1dce  4a280007     tst.b    7(a0)                               
1dd2  6700004e     beq.w    $1e22                               
1dd6  0cae0000000a cmpi.l   #10, -12(a6)                        
1dde  66000038     bne.w    $1e18                               
1de2  206efff8     movea.l  -8(a6), a0                          
1de6  202efff4     move.l   -12(a6), d0                         
1dea  223c00000026 move.l   #38, d1                             
1df0  4ebae346     jsr      $138(pc)                            ; pc -> 0138
1df4  d1c1         adda.l   d1, a0                              
1df6  3028002a     move.w   42(a0), d0                          
1dfa  5840         addq.w   #4, d0                              
1dfc  3f00         move.w   d0, -(a7)                           
1dfe  206efff8     movea.l  -8(a6), a0                          
1e02  202efff4     move.l   -12(a6), d0                         
1e06  223c00000026 move.l   #38, d1                             
1e0c  4ebae32a     jsr      $138(pc)                            ; pc -> 0138
1e10  d1c1         adda.l   d1, a0                              
1e12  3f280028     move.w   40(a0), -(a7)                       
1e16  a893         _MoveTo                                      ; trap $a893
1e18  3f3c004d     move.w   #77, -(a7)                          
1e1c  a883         _DrawChar                                    ; trap $a883
1e1e  4efa001a     jmp      $1e3a(pc)                           ; pc -> 1e3a
1e22  202efff4     move.l   -12(a6), d0                         
1e26  41eeffee     lea.l    -18(a6), a0                         
1e2a  2208         move.l   a0, d1                              
1e2c  4eba10aa     jsr      $2ed8(pc)                           ; pc -> 2ed8
1e30  41eeffee     lea.l    -18(a6), a0                         
1e34  2008         move.l   a0, d0                              
1e36  4eba281a     jsr      $4652(pc)                           ; pc -> 4652
1e3a  4efafefc     jmp      $1d38(pc)                           ; pc -> 1d38
1e3e  206efff8     movea.l  -8(a6), a0                          
1e42  4a10         tst.b    (a0)                                
1e44  67000014     beq.w    $1e5a                               
1e48  206efff8     movea.l  -8(a6), a0                          
1e4c  d1fc000001ac adda.l   #428, a0                            
1e52  2f08         move.l   a0, -(a7)                           
1e54  486deb20     pea.l    -$14e0(a5)                          
1e58  a8bb         _FillOval                                    ; trap $a8bb
1e5a  206efff8     movea.l  -8(a6), a0                          
1e5e  4a280001     tst.b    1(a0)                               
1e62  67000014     beq.w    $1e78                               
1e66  206efff8     movea.l  -8(a6), a0                          
1e6a  d1fc000001b4 adda.l   #436, a0                            
1e70  2f08         move.l   a0, -(a7)                           
1e72  486deb20     pea.l    -$14e0(a5)                          
1e76  a8bb         _FillOval                                    ; trap $a8bb
1e78  202efff8     move.l   -8(a6), d0                          
1e7c  4ebafdea     jsr      $1c68(pc)                           ; pc -> 1c68
1e80  4e5e         unlk     a6                                  
1e82  588f         addq.l   #4, a7                              
1e84  4e75         rts                                          

; ---- CODE1:1e86 ----
1e86  42a7         clr.l    -(a7)                               
1e88  4e56fff4     link.w   a6, #65524                          
1e8c  2d40fff8     move.l   d0, -8(a6)                          
1e90  2f2deb82     move.l   -$147e(a5), -(a7)                   
1e94  a873         _SetPort                                     ; trap $a873
1e96  206efff8     movea.l  -8(a6), a0                          
1e9a  0c2800ff0008 cmpi.b   #255, 8(a0)                         
1ea0  6606         bne.b    $1ea8                               
1ea2  103c005e     move.b   #94, d0                             
1ea6  6004         bra.b    $1eac                               
1ea8  103c005d     move.b   #93, d0                             
1eac  4880         ext.w    d0                                  
1eae  48c0         ext.l    d0                                  
1eb0  2d40fff4     move.l   d0, -12(a6)                         
1eb4  42a7         clr.l    -(a7)                               
1eb6  3f2efff6     move.w   -10(a6), -(a7)                      
1eba  a9bc         _GetPicture                                  ; trap $a9bc
1ebc  205f         movea.l  (a7)+, a0                           
1ebe  2f08         move.l   a0, -(a7)                           
1ec0  2f2efff8     move.l   -8(a6), -(a7)                       
1ec4  a8f6         _DrawPicture                                 ; trap $a8f6
1ec6  4e5e         unlk     a6                                  
1ec8  588f         addq.l   #4, a7                              
1eca  4e75         rts                                          

; ---- CODE1:1ecc ----
1ecc  42a7         clr.l    -(a7)                               
1ece  4e56fff8     link.w   a6, #65528                          
1ed2  2d40fff8     move.l   d0, -8(a6)                          
1ed6  2f2deb82     move.l   -$147e(a5), -(a7)                   
1eda  a873         _SetPort                                     ; trap $a873
1edc  206efff8     movea.l  -8(a6), a0                          
1ee0  1010         move.b   (a0), d0                            
1ee2  4efa004c     jmp      $1f30(pc)                           ; pc -> 1f30
1ee6  206efff8     movea.l  -8(a6), a0                          
1eea  4a280001     tst.b    1(a0)                               
1eee  66000016     bne.w    $1f06                               
1ef2  206efff8     movea.l  -8(a6), a0                          
1ef6  5488         addq.l   #2, a0                              
1ef8  2f08         move.l   a0, -(a7)                           
1efa  a8a4         _InverRect                                   ; trap $a8a4
1efc  206efff8     movea.l  -8(a6), a0                          
1f00  117c00ff0001 move.b   #255, 1(a0)                         
1f06  4efa0034     jmp      $1f3c(pc)                           ; pc -> 1f3c
1f0a  206efff8     movea.l  -8(a6), a0                          
1f0e  4a280001     tst.b    1(a0)                               
1f12  67000014     beq.w    $1f28                               
1f16  206efff8     movea.l  -8(a6), a0                          
1f1a  5488         addq.l   #2, a0                              
1f1c  2f08         move.l   a0, -(a7)                           
1f1e  a8a4         _InverRect                                   ; trap $a8a4
1f20  206efff8     movea.l  -8(a6), a0                          
1f24  42280001     clr.b    1(a0)                               
1f28  4efa0012     jmp      $1f3c(pc)                           ; pc -> 1f3c
1f2c  4efa000e     jmp      $1f3c(pc)                           ; pc -> 1f3c
1f30  0c0000ff     cmpi.b   #255, d0                            
1f34  67b0         beq.b    $1ee6                               
1f36  0c000001     cmpi.b   #1, d0                              
1f3a  67ce         beq.b    $1f0a                               
1f3c  4e5e         unlk     a6                                  
1f3e  588f         addq.l   #4, a7                              
1f40  4e75         rts                                          

; ---- CODE1:1f42 ----
1f42  42a7         clr.l    -(a7)                               
1f44  4e56fff4     link.w   a6, #65524                          
1f48  2d40fff8     move.l   d0, -8(a6)                          
1f4c  2f2deb82     move.l   -$147e(a5), -(a7)                   
1f50  a873         _SetPort                                     ; trap $a873
1f52  42aefff4     clr.l    -12(a6)                             
1f56  0cae00000003 cmpi.l   #3, -12(a6)                         
1f5e  6c00002c     bge.w    $1f8c                               
1f62  4efa0010     jmp      $1f74(pc)                           ; pc -> 1f74
1f66  52aefff4     addq.l   #1, -12(a6)                         
1f6a  202efff4     move.l   -12(a6), d0                         
1f6e  5380         subq.l   #1, d0                              
1f70  4efaffe4     jmp      $1f56(pc)                           ; pc -> 1f56
1f74  206efff8     movea.l  -8(a6), a0                          
1f78  202efff4     move.l   -12(a6), d0                         
1f7c  e788         lsl.l    #3, d0                              
1f7e  d1c0         adda.l   d0, a0                              
1f80  2f08         move.l   a0, -(a7)                           
1f82  486deb30     pea.l    -$14d0(a5)                          
1f86  a8bb         _FillOval                                    ; trap $a8bb
1f88  4efaffdc     jmp      $1f66(pc)                           ; pc -> 1f66
1f8c  206efff8     movea.l  -8(a6), a0                          
1f90  10280020     move.b   32(a0), d0                          
1f94  024000ff     andi.w   #255, d0                            
1f98  206efff8     movea.l  -8(a6), a0                          
1f9c  02800000ffff andi.l   #65535, d0                          
1fa2  e788         lsl.l    #3, d0                              
1fa4  d1c0         adda.l   d0, a0                              
1fa6  2f08         move.l   a0, -(a7)                           
1fa8  486deb20     pea.l    -$14e0(a5)                          
1fac  a8bb         _FillOval                                    ; trap $a8bb
1fae  4e5e         unlk     a6                                  
1fb0  588f         addq.l   #4, a7                              
1fb2  4e75         rts                                          

; ---- CODE1:1fb4 ----
1fb4  42a7         clr.l    -(a7)                               
1fb6  4e56ffec     link.w   a6, #65516                          
1fba  48ee000fffec movem.l  d0-d3, -20(a6)                      
1fc0  3f2effee     move.w   -18(a6), -(a7)                      
1fc4  3f2efff2     move.w   -14(a6), -(a7)                      
1fc8  a893         _MoveTo                                      ; trap $a893
1fca  202efff8     move.l   -8(a6), d0                          
1fce  06800000005a addi.l   #90, d0                             
1fd4  4eba004a     jsr      $2020(pc)                           ; pc -> 2020
1fd8  48c0         ext.l    d0                                  
1fda  222efff4     move.l   -12(a6), d1                         
1fde  4ebae158     jsr      $138(pc)                            ; pc -> 0138
1fe2  203c00002710 move.l   #10000, d0                          
1fe8  4ebae18e     jsr      $178(pc)                            ; pc -> 0178
1fec  202effec     move.l   -20(a6), d0                         
1ff0  d081         add.l    d1, d0                              
1ff2  3f00         move.w   d0, -(a7)                           
1ff4  202efff8     move.l   -8(a6), d0                          
1ff8  4eba0026     jsr      $2020(pc)                           ; pc -> 2020
1ffc  48c0         ext.l    d0                                  
1ffe  222efff4     move.l   -12(a6), d1                         
2002  4ebae134     jsr      $138(pc)                            ; pc -> 0138
2006  203c00002710 move.l   #10000, d0                          
200c  4ebae16a     jsr      $178(pc)                            ; pc -> 0178
2010  202efff0     move.l   -16(a6), d0                         
2014  d081         add.l    d1, d0                              
2016  3f00         move.w   d0, -(a7)                           
2018  a891         _LineTo                                      ; trap $a891
201a  4e5e         unlk     a6                                  
201c  588f         addq.l   #4, a7                              
201e  4e75         rts                                          

; ---- CODE1:2020 ----
2020  42a7         clr.l    -(a7)                               
2022  4e56fff0     link.w   a6, #65520                          
2026  2d40fff8     move.l   d0, -8(a6)                          
202a  41fa3f28     lea.l    $5f54(pc), a0                       ; pc -> 5f54
202e  2d48fff0     move.l   a0, -16(a6)                         
2032  302efffa     move.w   -6(a6), d0                          
2036  06400168     addi.w   #360, d0                            
203a  48c0         ext.l    d0                                  
203c  81fc0168     divs.w   #360, d0                            
2040  4840         swap     d0                                  
2042  3d40fff6     move.w   d0, -10(a6)                         
2046  302efff6     move.w   -10(a6), d0                         
204a  48c0         ext.l    d0                                  
204c  81fc005a     divs.w   #90, d0                             
2050  4efa006a     jmp      $20bc(pc)                           ; pc -> 20bc
2054  206efff0     movea.l  -16(a6), a0                         
2058  302efff6     move.w   -10(a6), d0                         
205c  e348         lsl.w    #1, d0                              
205e  d0c0         adda.w   d0, a0                              
2060  3d50fff4     move.w   (a0), -12(a6)                       
2064  4efa006e     jmp      $20d4(pc)                           ; pc -> 20d4
2068  303c00b4     move.w   #180, d0                            
206c  906efff6     sub.w    -10(a6), d0                         
2070  206efff0     movea.l  -16(a6), a0                         
2074  e348         lsl.w    #1, d0                              
2076  d0c0         adda.w   d0, a0                              
2078  3d50fff4     move.w   (a0), -12(a6)                       
207c  4efa0056     jmp      $20d4(pc)                           ; pc -> 20d4
2080  302efff6     move.w   -10(a6), d0                         
2084  044000b4     subi.w   #180, d0                            
2088  206efff0     movea.l  -16(a6), a0                         
208c  e348         lsl.w    #1, d0                              
208e  d0c0         adda.w   d0, a0                              
2090  3010         move.w   (a0), d0                            
2092  4440         neg.w    d0                                  
2094  3d40fff4     move.w   d0, -12(a6)                         
2098  4efa003a     jmp      $20d4(pc)                           ; pc -> 20d4
209c  303c0168     move.w   #360, d0                            
20a0  906efff6     sub.w    -10(a6), d0                         
20a4  206efff0     movea.l  -16(a6), a0                         
20a8  e348         lsl.w    #1, d0                              
20aa  d0c0         adda.w   d0, a0                              
20ac  3010         move.w   (a0), d0                            
20ae  4440         neg.w    d0                                  
20b0  3d40fff4     move.w   d0, -12(a6)                         
20b4  4efa001e     jmp      $20d4(pc)                           ; pc -> 20d4
20b8  4efa001a     jmp      $20d4(pc)                           ; pc -> 20d4
20bc  0c400000     cmpi.w   #0, d0                              
20c0  6792         beq.b    $2054                               
20c2  0c400001     cmpi.w   #1, d0                              
20c6  67a0         beq.b    $2068                               
20c8  0c400002     cmpi.w   #2, d0                              
20cc  67b2         beq.b    $2080                               
20ce  0c400003     cmpi.w   #3, d0                              
20d2  67c8         beq.b    $209c                               
20d4  302efff4     move.w   -12(a6), d0                         
20d8  4e5e         unlk     a6                                  
20da  588f         addq.l   #4, a7                              
20dc  4e75         rts                                          

; ---- CODE1:20de ----
20de  42a7         clr.l    -(a7)                               
20e0  4e56fff0     link.w   a6, #65520                          
20e4  2d40fff8     move.l   d0, -8(a6)                          
20e8  42a7         clr.l    -(a7)                               
20ea  a975         _TickCount                                   ; trap $a975
20ec  201f         move.l   (a7)+, d0                           
20ee  2b40fdc0     move.l   d0, -$240(a5)                       
20f2  202dfdc0     move.l   -$240(a5), d0                       
20f6  90adfdc4     sub.l    -$23c(a5), d0                       
20fa  2b40fdbc     move.l   d0, -$244(a5)                       
20fe  2b40fdbc     move.l   d0, -$244(a5)                       
2102  0cad00000014 cmpi.l   #20, -$244(a5)                      
210a  6f08         ble.b    $2114                               
210c  203c00000014 move.l   #20, d0                             
2112  6004         bra.b    $2118                               
2114  202dfdbc     move.l   -$244(a5), d0                       
2118  2b40fdbc     move.l   d0, -$244(a5)                       
211c  2b6dfdc0fdc4 move.l   -$240(a5), -$23c(a5)                
2122  4a2debe2     tst.b    -$141e(a5)                          
2126  66000184     bne.w    $22ac                               
212a  2f2deb72     move.l   -$148e(a5), -(a7)                   
212e  a873         _SetPort                                     ; trap $a873
2130  206efff8     movea.l  -8(a6), a0                          
2134  d1fc0000041c adda.l   #1052, a0                           
213a  2d48fff4     move.l   a0, -12(a6)                         
213e  206efff8     movea.l  -8(a6), a0                          
2142  0ca8000011f8 cmpi.l   #4600, 932(a0)                      
214a  6f12         ble.b    $215e                               
214c  226efff4     movea.l  -12(a6), a1                         
2150  0c2900ff0008 cmpi.b   #255, 8(a1)                         
2156  6606         bne.b    $215e                               
2158  103c0001     move.b   #1, d0                              
215c  6002         bra.b    $2160                               
215e  4200         clr.b    d0                                  
2160  4a00         tst.b    d0                                  
2162  67000012     beq.w    $2176                               
2166  202efff8     move.l   -8(a6), d0                          
216a  4eba0146     jsr      $22b2(pc)                           ; pc -> 22b2
216e  206efff4     movea.l  -12(a6), a0                         
2172  42280008     clr.b    8(a0)                               
2176  206efff8     movea.l  -8(a6), a0                          
217a  0ca8000011f8 cmpi.l   #4600, 932(a0)                      
2182  6c10         bge.b    $2194                               
2184  226efff4     movea.l  -12(a6), a1                         
2188  4a290008     tst.b    8(a1)                               
218c  6606         bne.b    $2194                               
218e  103c0001     move.b   #1, d0                              
2192  6002         bra.b    $2196                               
2194  4200         clr.b    d0                                  
2196  4a00         tst.b    d0                                  
2198  67000014     beq.w    $21ae                               
219c  206efff4     movea.l  -12(a6), a0                         
21a0  117c00ff0008 move.b   #255, 8(a0)                         
21a6  202efff8     move.l   -8(a6), d0                          
21aa  4eba0106     jsr      $22b2(pc)                           ; pc -> 22b2
21ae  206efff4     movea.l  -12(a6), a0                         
21b2  0c2800ff0008 cmpi.b   #255, 8(a0)                         
21b8  660000f2     bne.w    $22ac                               
21bc  202dfdbc     move.l   -$244(a5), d0                       
21c0  206efff4     movea.l  -12(a6), a0                         
21c4  d190         add.l    d0, (a0)                            
21c6  206efff4     movea.l  -12(a6), a0                         
21ca  203c00000168 move.l   #360, d0                            
21d0  2210         move.l   (a0), d1                            
21d2  4ebadfa4     jsr      $178(pc)                            ; pc -> 0178
21d6  2200         move.l   d0, d1                              
21d8  206efff4     movea.l  -12(a6), a0                         
21dc  2081         move.l   d1, (a0)                            
21de  206efff4     movea.l  -12(a6), a0                         
21e2  226efff4     movea.l  -12(a6), a1                         
21e6  2010         move.l   (a0), d0                            
21e8  b0a90004     cmp.l    4(a1), d0                           
21ec  670000be     beq.w    $22ac                               
21f0  206efff4     movea.l  -12(a6), a0                         
21f4  203c00000035 move.l   #53, d0                             
21fa  223c00000037 move.l   #55, d1                             
2200  243c00000027 move.l   #39, d2                             
2206  2610         move.l   (a0), d3                            
2208  4ebafdaa     jsr      $1fb4(pc)                           ; pc -> 1fb4
220c  206efff4     movea.l  -12(a6), a0                         
2210  203c00000035 move.l   #53, d0                             
2216  223c00000037 move.l   #55, d1                             
221c  243c00000027 move.l   #39, d2                             
2222  26280004     move.l   4(a0), d3                           
2226  4ebafd8c     jsr      $1fb4(pc)                           ; pc -> 1fb4
222a  42aefff0     clr.l    -16(a6)                             
222e  206efff8     movea.l  -8(a6), a0                          
2232  102805c2     move.b   1474(a0), d0                        
2236  4880         ext.w    d0                                  
2238  48c0         ext.l    d0                                  
223a  b0aefff0     cmp.l    -16(a6), d0                         
223e  6d000060     blt.w    $22a0                               
2242  4efa0010     jmp      $2254(pc)                           ; pc -> 2254
2246  52aefff0     addq.l   #1, -16(a6)                         
224a  202efff0     move.l   -16(a6), d0                         
224e  5380         subq.l   #1, d0                              
2250  4efaffdc     jmp      $222e(pc)                           ; pc -> 222e
2254  206efff8     movea.l  -8(a6), a0                          
2258  202efff0     move.l   -16(a6), d0                         
225c  223c000000f2 move.l   #242, d1                            
2262  4ebaded4     jsr      $138(pc)                            ; pc -> 0138
2266  d1c1         adda.l   d1, a0                              
2268  4a2805e7     tst.b    1511(a0)                            
226c  6f00002e     ble.w    $229c                               
2270  206efff8     movea.l  -8(a6), a0                          
2274  d1fc000000f2 adda.l   #242, a0                            
227a  226efff8     movea.l  -8(a6), a1                          
227e  202efff0     move.l   -16(a6), d0                         
2282  223c000000f2 move.l   #242, d1                            
2288  4ebadeae     jsr      $138(pc)                            ; pc -> 0138
228c  d3c1         adda.l   d1, a1                              
228e  d3fc000005c8 adda.l   #1480, a1                           
2294  2009         move.l   a1, d0                              
2296  2208         move.l   a0, d1                              
2298  4eba0152     jsr      $23ec(pc)                           ; pc -> 23ec
229c  4efaffa8     jmp      $2246(pc)                           ; pc -> 2246
22a0  206efff4     movea.l  -12(a6), a0                         
22a4  226efff4     movea.l  -12(a6), a1                         
22a8  23500004     move.l   (a0), 4(a1)                         
22ac  4e5e         unlk     a6                                  
22ae  588f         addq.l   #4, a7                              
22b0  4e75         rts                                          

; ---- CODE1:22b2 ----
22b2  42a7         clr.l    -(a7)                               
22b4  4e56fff0     link.w   a6, #65520                          
22b8  2d40fff8     move.l   d0, -8(a6)                          
22bc  206efff8     movea.l  -8(a6), a0                          
22c0  d1fc000000f2 adda.l   #242, a0                            
22c6  2d48fff4     move.l   a0, -12(a6)                         
22ca  206efff4     movea.l  -12(a6), a0                         
22ce  0c2800ff0332 cmpi.b   #255, 818(a0)                       
22d4  6604         bne.b    $22da                               
22d6  4a2debe2     tst.b    -$141e(a5)                          
22da  660000c2     bne.w    $239e                               
22de  206efff4     movea.l  -12(a6), a0                         
22e2  203c00000035 move.l   #53, d0                             
22e8  223c00000037 move.l   #55, d1                             
22ee  243c00000027 move.l   #39, d2                             
22f4  2628032e     move.l   814(a0), d3                         
22f8  4ebafcba     jsr      $1fb4(pc)                           ; pc -> 1fb4
22fc  42aefff0     clr.l    -16(a6)                             
2300  206efff8     movea.l  -8(a6), a0                          
2304  102805c2     move.b   1474(a0), d0                        
2308  4880         ext.w    d0                                  
230a  48c0         ext.l    d0                                  
230c  b0aefff0     cmp.l    -16(a6), d0                         
2310  6d00008c     blt.w    $239e                               
2314  4efa0010     jmp      $2326(pc)                           ; pc -> 2326
2318  52aefff0     addq.l   #1, -16(a6)                         
231c  202efff0     move.l   -16(a6), d0                         
2320  5380         subq.l   #1, d0                              
2322  4efaffdc     jmp      $2300(pc)                           ; pc -> 2300
2326  206efff8     movea.l  -8(a6), a0                          
232a  202efff0     move.l   -16(a6), d0                         
232e  223c000000f2 move.l   #242, d1                            
2334  4ebade02     jsr      $138(pc)                            ; pc -> 0138
2338  d1c1         adda.l   d1, a0                              
233a  4a6806ae     tst.w    1710(a0)                            
233e  6f18         ble.b    $2358                               
2340  206efff8     movea.l  -8(a6), a0                          
2344  202efff0     move.l   -16(a6), d0                         
2348  223c000000f2 move.l   #242, d1                            
234e  4ebadde8     jsr      $138(pc)                            ; pc -> 0138
2352  d1c1         adda.l   d1, a0                              
2354  4a2805e7     tst.b    1511(a0)                            
2358  6f000040     ble.w    $239a                               
235c  206efff8     movea.l  -8(a6), a0                          
2360  222efff0     move.l   -16(a6), d1                         
2364  203c000000f2 move.l   #242, d0                            
236a  4ebaddcc     jsr      $138(pc)                            ; pc -> 0138
236e  d1c1         adda.l   d1, a0                              
2370  302806ac     move.w   1708(a0), d0                        
2374  48c0         ext.l    d0                                  
2376  206efff8     movea.l  -8(a6), a0                          
237a  222efff0     move.l   -16(a6), d1                         
237e  243c000000f2 move.l   #242, d2                            
2384  c540         exg.l    d2, d0                              
2386  4ebaddb0     jsr      $138(pc)                            ; pc -> 0138
238a  2002         move.l   d2, d0                              
238c  d1c1         adda.l   d1, a0                              
238e  322806aa     move.w   1706(a0), d1                        
2392  48c1         ext.l    d1                                  
2394  c141         exg.l    d0, d1                              
2396  4eba2294     jsr      $462c(pc)                           ; pc -> 462c
239a  4efaff7c     jmp      $2318(pc)                           ; pc -> 2318
239e  4a2debe4     tst.b    -$141c(a5)                          
23a2  66000012     bne.w    $23b6                               
23a6  206efff4     movea.l  -12(a6), a0                         
23aa  d1fc000002a2 adda.l   #674, a0                            
23b0  2008         move.l   a0, d0                              
23b2  4eba09ce     jsr      $2d82(pc)                           ; pc -> 2d82
23b6  4a2debe3     tst.b    -$141d(a5)                          
23ba  66000012     bne.w    $23ce                               
23be  206efff4     movea.l  -12(a6), a0                         
23c2  d1fc000002c8 adda.l   #712, a0                            
23c8  2008         move.l   a0, d0                              
23ca  4eba09b6     jsr      $2d82(pc)                           ; pc -> 2d82
23ce  4a2debe5     tst.b    -$141b(a5)                          
23d2  66000012     bne.w    $23e6                               
23d6  206efff4     movea.l  -12(a6), a0                         
23da  d1fc000002ee adda.l   #750, a0                            
23e0  2008         move.l   a0, d0                              
23e2  4eba099e     jsr      $2d82(pc)                           ; pc -> 2d82
23e6  4e5e         unlk     a6                                  
23e8  588f         addq.l   #4, a7                              
23ea  4e75         rts                                          

; ---- CODE1:23ec ----
23ec  42a7         clr.l    -(a7)                               
23ee  4e56ffea     link.w   a6, #65514                          
23f2  48ee0003fff4 movem.l  d0-d1, -12(a6)                      
23f8  206efff4     movea.l  -12(a6), a0                         
23fc  4a6800e6     tst.w    230(a0)                             
2400  6f000032     ble.w    $2434                               
2404  206efff4     movea.l  -12(a6), a0                         
2408  302dfdbe     move.w   -$242(a5), d0                       
240c  916800e6     sub.w    d0, 230(a0)                         
2410  206efff4     movea.l  -12(a6), a0                         
2414  4a6800e6     tst.w    230(a0)                             
2418  6e00001a     bgt.w    $2434                               
241c  206efff4     movea.l  -12(a6), a0                         
2420  322800e4     move.w   228(a0), d1                         
2424  48c1         ext.l    d1                                  
2426  206efff4     movea.l  -12(a6), a0                         
242a  302800e2     move.w   226(a0), d0                         
242e  48c0         ext.l    d0                                  
2430  4eba21fa     jsr      $462c(pc)                           ; pc -> 462c
2434  206efff4     movea.l  -12(a6), a0                         
2438  362800e0     move.w   224(a0), d3                         
243c  48c3         ext.l    d3                                  
243e  206efff4     movea.l  -12(a6), a0                         
2442  342800de     move.w   222(a0), d2                         
2446  48c2         ext.l    d2                                  
2448  206efff8     movea.l  -8(a6), a0                          
244c  32280392     move.w   914(a0), d1                         
2450  48c1         ext.l    d1                                  
2452  206efff8     movea.l  -8(a6), a0                          
2456  30280390     move.w   912(a0), d0                         
245a  48c0         ext.l    d0                                  
245c  4eba0cce     jsr      $312c(pc)                           ; pc -> 312c
2460  2d40fff0     move.l   d0, -16(a6)                         
2464  0cae00000dac cmpi.l   #3500, -16(a6)                      
246c  6c00017c     bge.w    $25ea                               
2470  206efff4     movea.l  -12(a6), a0                         
2474  362800e0     move.w   224(a0), d3                         
2478  48c3         ext.l    d3                                  
247a  206efff4     movea.l  -12(a6), a0                         
247e  342800de     move.w   222(a0), d2                         
2482  48c2         ext.l    d2                                  
2484  206efff8     movea.l  -8(a6), a0                          
2488  32280392     move.w   914(a0), d1                         
248c  48c1         ext.l    d1                                  
248e  206efff8     movea.l  -8(a6), a0                          
2492  30280390     move.w   912(a0), d0                         
2496  48c0         ext.l    d0                                  
2498  4eba1cbe     jsr      $4158(pc)                           ; pc -> 4158
249c  3d40ffee     move.w   d0, -18(a6)                         
24a0  206efff8     movea.l  -8(a6), a0                          
24a4  203c00000064 move.l   #100, d0                            
24aa  222802fe     move.l   766(a0), d1                         
24ae  4ebadcc8     jsr      $178(pc)                            ; pc -> 0178
24b2  302effee     move.w   -18(a6), d0                         
24b6  48c0         ext.l    d0                                  
24b8  9081         sub.l    d1, d0                              
24ba  068000000168 addi.l   #360, d0                            
24c0  223c00000168 move.l   #360, d1                            
24c6  c141         exg.l    d0, d1                              
24c8  4ebadcae     jsr      $178(pc)                            ; pc -> 0178
24cc  3d40ffec     move.w   d0, -20(a6)                         
24d0  206efff8     movea.l  -8(a6), a0                          
24d4  226efff8     movea.l  -8(a6), a1                          
24d8  2028032e     move.l   814(a0), d0                         
24dc  b0a9032a     cmp.l    810(a1), d0                         
24e0  6f000018     ble.w    $24fa                               
24e4  206efff8     movea.l  -8(a6), a0                          
24e8  2028032e     move.l   814(a0), d0                         
24ec  048000000168 subi.l   #360, d0                            
24f2  3d40ffea     move.w   d0, -22(a6)                         
24f6  4efa000c     jmp      $2504(pc)                           ; pc -> 2504
24fa  206efff8     movea.l  -8(a6), a0                          
24fe  3d680330ffea move.w   816(a0), -22(a6)                    
2504  302effec     move.w   -20(a6), d0                         
2508  0640010e     addi.w   #270, d0                            
250c  48c0         ext.l    d0                                  
250e  81fc0168     divs.w   #360, d0                            
2512  4840         swap     d0                                  
2514  3d40ffec     move.w   d0, -20(a6)                         
2518  206efff8     movea.l  -8(a6), a0                          
251c  302effec     move.w   -20(a6), d0                         
2520  48c0         ext.l    d0                                  
2522  b0a8032a     cmp.l    810(a0), d0                         
2526  6e10         bgt.b    $2538                               
2528  302effec     move.w   -20(a6), d0                         
252c  b06effea     cmp.w    -22(a6), d0                         
2530  6f06         ble.b    $2538                               
2532  103c0001     move.b   #1, d0                              
2536  6002         bra.b    $253a                               
2538  4200         clr.b    d0                                  
253a  4a00         tst.b    d0                                  
253c  6710         beq.b    $254e                               
253e  206efff4     movea.l  -12(a6), a0                         
2542  4a6800e6     tst.w    230(a0)                             
2546  6e06         bgt.b    $254e                               
2548  103c0001     move.b   #1, d0                              
254c  6002         bra.b    $2550                               
254e  4200         clr.b    d0                                  
2550  4a00         tst.b    d0                                  
2552  67000096     beq.w    $25ea                               
2556  302effec     move.w   -20(a6), d0                         
255a  0640005a     addi.w   #90, d0                             
255e  48c0         ext.l    d0                                  
2560  4ebafabe     jsr      $2020(pc)                           ; pc -> 2020
2564  48c0         ext.l    d0                                  
2566  222efff0     move.l   -16(a6), d1                         
256a  4ebadbcc     jsr      $138(pc)                            ; pc -> 0138
256e  203c000dbba0 move.l   #900000, d0                         
2574  4ebadc02     jsr      $178(pc)                            ; pc -> 0178
2578  068100000035 addi.l   #53, d1                             
257e  206efff4     movea.l  -12(a6), a0                         
2582  314100e2     move.w   d1, 226(a0)                         
2586  302effec     move.w   -20(a6), d0                         
258a  064000b4     addi.w   #180, d0                            
258e  48c0         ext.l    d0                                  
2590  4ebafa8e     jsr      $2020(pc)                           ; pc -> 2020
2594  4440         neg.w    d0                                  
2596  48c0         ext.l    d0                                  
2598  222efff0     move.l   -16(a6), d1                         
259c  4ebadb9a     jsr      $138(pc)                            ; pc -> 0138
25a0  203c000dbba0 move.l   #900000, d0                         
25a6  4ebadbd0     jsr      $178(pc)                            ; pc -> 0178
25aa  068100000037 addi.l   #55, d1                             
25b0  206efff4     movea.l  -12(a6), a0                         
25b4  314100e4     move.w   d1, 228(a0)                         
25b8  206efff4     movea.l  -12(a6), a0                         
25bc  317c006e00e6 move.w   #110, 230(a0)                       
25c2  206efff4     movea.l  -12(a6), a0                         
25c6  322800e4     move.w   228(a0), d1                         
25ca  48c1         ext.l    d1                                  
25cc  206efff4     movea.l  -12(a6), a0                         
25d0  302800e2     move.w   226(a0), d0                         
25d4  48c0         ext.l    d0                                  
25d6  4eba2054     jsr      $462c(pc)                           ; pc -> 462c
25da  41fadcfa     lea.l    $2d6(pc), a0                        ; pc -> 02d6
25de  2008         move.l   a0, d0                              
25e0  223c00000001 move.l   #1, d1                              
25e6  4ebadc82     jsr      $26a(pc)                            ; pc -> 026a
25ea  4e5e         unlk     a6                                  
25ec  588f         addq.l   #4, a7                              
25ee  4e75         rts                                          

; ---- CODE1:25f0 ----
25f0  42a7         clr.l    -(a7)                               
25f2  4e56ffd8     link.w   a6, #65496                          
25f6  2d40fff8     move.l   d0, -8(a6)                          
25fa  4227         clr.b    -(a7)                               
25fc  3f3cffff     move.w   #65535, -(a7)                       
2600  486effdc     pea.l    -36(a6)                             
2604  a970         _GetNextEvent                                ; trap $a970
2606  101f         move.b   (a7)+, d0                           
2608  4a00         tst.b    d0                                  
260a  671c         beq.b    $2628                               
260c  4aadfda8     tst.l    -$258(a5)                           
2610  670c         beq.b    $261e                               
2612  206dfdac     movea.l  -$254(a5), a0                       
2616  0c90000014a3 cmpi.l   #5283, (a0)                         
261c  6c06         bge.b    $2624                               
261e  103c0001     move.b   #1, d0                              
2622  6002         bra.b    $2626                               
2624  4200         clr.b    d0                                  
2626  4a00         tst.b    d0                                  
2628  67000184     beq.w    $27ae                               
262c  302effdc     move.w   -36(a6), d0                         
2630  4efa015c     jmp      $278e(pc)                           ; pc -> 278e
2634  1d6effe1fff6 move.b   -31(a6), -10(a6)                    
263a  302effea     move.w   -22(a6), d0                         
263e  02400100     andi.w   #256, d0                            
2642  4a40         tst.w    d0                                  
2644  67000022     beq.w    $2668                               
2648  42a7         clr.l    -(a7)                               
264a  102efff6     move.b   -10(a6), d0                         
264e  4880         ext.w    d0                                  
2650  3f00         move.w   d0, -(a7)                           
2652  a93e         _MenuKey                                     ; trap $a93e
2654  201f         move.l   (a7)+, d0                           
2656  222efff8     move.l   -8(a6), d1                          
265a  4ead0382     jsr      $382(a5)                            ; -> CODE7:0032 (jt 108)
265e  486d0382     pea.l    $382(a5)                            
2662  a9f1         _UnloadSeg                                   ; trap $a9f1
2664  4efa0026     jmp      $268c(pc)                           ; pc -> 268c
2668  4a2debd9     tst.b    -$1427(a5)                          
266c  6600001e     bne.w    $268c                               
2670  2f2deb82     move.l   -$147e(a5), -(a7)                   
2674  a873         _SetPort                                     ; trap $a873
2676  122efff6     move.b   -10(a6), d1                         
267a  4881         ext.w    d1                                  
267c  48c1         ext.l    d1                                  
267e  202efff8     move.l   -8(a6), d0                          
2682  4ead045a     jsr      $45a(a5)                            ; -> CODE15:0000 (jt 135)
2686  486d045a     pea.l    $45a(a5)                            
268a  a9f1         _UnloadSeg                                   ; trap $a9f1
268c  4efa0120     jmp      $27ae(pc)                           ; pc -> 27ae
2690  4267         clr.w    -(a7)                               
2692  2f2effe6     move.l   -26(a6), -(a7)                      
2696  486effec     pea.l    -20(a6)                             
269a  a92c         _FindWindow                                  ; trap $a92c
269c  301f         move.w   (a7)+, d0                           
269e  3d40fff4     move.w   d0, -12(a6)                         
26a2  302efff4     move.w   -12(a6), d0                         
26a6  4efa0054     jmp      $26fc(pc)                           ; pc -> 26fc
26aa  42a7         clr.l    -(a7)                               
26ac  2f2effe6     move.l   -26(a6), -(a7)                      
26b0  a93d         _MenuSelect                                  ; trap $a93d
26b2  201f         move.l   (a7)+, d0                           
26b4  222efff8     move.l   -8(a6), d1                          
26b8  4ead0382     jsr      $382(a5)                            ; -> CODE7:0032 (jt 108)
26bc  486d0382     pea.l    $382(a5)                            
26c0  a9f1         _UnloadSeg                                   ; trap $a9f1
26c2  4efa004a     jmp      $270e(pc)                           ; pc -> 270e
26c6  486effdc     pea.l    -36(a6)                             
26ca  2f2effec     move.l   -20(a6), -(a7)                      
26ce  a9b3         _SystemClick                                 ; trap $a9b3
26d0  4efa003c     jmp      $270e(pc)                           ; pc -> 270e
26d4  4a2debd9     tst.b    -$1427(a5)                          
26d8  6600001a     bne.w    $26f4                               
26dc  2f2effec     move.l   -20(a6), -(a7)                      
26e0  a873         _SetPort                                     ; trap $a873
26e2  202effec     move.l   -20(a6), d0                         
26e6  222efff8     move.l   -8(a6), d1                          
26ea  41eeffdc     lea.l    -36(a6), a0                         
26ee  2408         move.l   a0, d2                              
26f0  4ead043a     jsr      $43a(a5)                            ; -> CODE13:0000 (jt 131)
26f4  4efa0018     jmp      $270e(pc)                           ; pc -> 270e
26f8  4efa0014     jmp      $270e(pc)                           ; pc -> 270e
26fc  0c400001     cmpi.w   #1, d0                              
2700  67a8         beq.b    $26aa                               
2702  0c400002     cmpi.w   #2, d0                              
2706  67be         beq.b    $26c6                               
2708  0c400003     cmpi.w   #3, d0                              
270c  67c6         beq.b    $26d4                               
270e  4efa009e     jmp      $27ae(pc)                           ; pc -> 27ae
2712  defcfffc     adda.w   #65532, a7                          
2716  2d6effdeffd4 move.l   -34(a6), -44(a6)                    
271c  206effd4     movea.l  -44(a6), a0                         
2720  b1edeb72     cmpa.l   -$148e(a5), a0                      
2724  67000024     beq.w    $274a                               
2728  2f2effd4     move.l   -44(a6), -(a7)                      
272c  a922         _BeginUpdate                                 ; trap $a922
272e  202effd4     move.l   -44(a6), d0                         
2732  222efff8     move.l   -8(a6), d1                          
2736  4ead03f2     jsr      $3f2(a5)                            ; -> CODE10:0414 (jt 122)
273a  486d03f2     pea.l    $3f2(a5)                            
273e  a9f1         _UnloadSeg                                   ; trap $a9f1
2740  2f2effd4     move.l   -44(a6), -(a7)                      
2744  a923         _EndUpdate                                   ; trap $a923
2746  4efa0020     jmp      $2768(pc)                           ; pc -> 2768
274a  202effd4     move.l   -44(a6), d0                         
274e  222efff8     move.l   -8(a6), d1                          
2752  4ead03f2     jsr      $3f2(a5)                            ; -> CODE10:0414 (jt 122)
2756  486d03f2     pea.l    $3f2(a5)                            
275a  a9f1         _UnloadSeg                                   ; trap $a9f1
275c  2f2effd4     move.l   -44(a6), -(a7)                      
2760  a922         _BeginUpdate                                 ; trap $a922
2762  2f2effd4     move.l   -44(a6), -(a7)                      
2766  a923         _EndUpdate                                   ; trap $a923
2768  a01c         _FreeMem                                     ; trap $a01c
276a  0c8000002710 cmpi.l   #10000, d0                          
2770  6c000012     bge.w    $2784                               
2774  203c00800000 move.l   #8388608, d0                        
277a  a14d         _PurgeMem                                    ; trap $a14d
277c  203c00800000 move.l   #8388608, d0                        
2782  a04c         _CompactMem                                  ; trap $a04c
2784  584f         addq.w   #4, a7                              
2786  4efa0026     jmp      $27ae(pc)                           ; pc -> 27ae
278a  4efa0022     jmp      $27ae(pc)                           ; pc -> 27ae
278e  0c400005     cmpi.w   #5, d0                              
2792  6700fea0     beq.w    $2634                               
2796  0c400003     cmpi.w   #3, d0                              
279a  6700fe98     beq.w    $2634                               
279e  0c400001     cmpi.w   #1, d0                              
27a2  6700feec     beq.w    $2690                               
27a6  0c400006     cmpi.w   #6, d0                              
27aa  6700ff66     beq.w    $2712                               
27ae  4e5e         unlk     a6                                  
27b0  588f         addq.l   #4, a7                              
27b2  4e75         rts                                          

; ---- CODE1:27b4 ----
27b4  42a7         clr.l    -(a7)                               
27b6  4e56ffec     link.w   a6, #65516                          
27ba  2d40fff8     move.l   d0, -8(a6)                          
27be  42a7         clr.l    -(a7)                               
27c0  a975         _TickCount                                   ; trap $a975
27c2  201f         move.l   (a7)+, d0                           
27c4  2b40fdb8     move.l   d0, -$248(a5)                       
27c8  2d40fff0     move.l   d0, -16(a6)                         
27cc  defcfffa     adda.w   #65530, a7                          
27d0  0c2d0003ebdf cmpi.b   #3, -$1421(a5)                      
27d6  660002b6     bne.w    $2a8e                               
27da  42a7         clr.l    -(a7)                               
27dc  a975         _TickCount                                   ; trap $a975
27de  201f         move.l   (a7)+, d0                           
27e0  2d40fff4     move.l   d0, -12(a6)                         
27e4  202efff4     move.l   -12(a6), d0                         
27e8  90aefff0     sub.l    -16(a6), d0                         
27ec  2b40fdb0     move.l   d0, -$250(a5)                       
27f0  0cad00000014 cmpi.l   #20, -$250(a5)                      
27f8  6f0c         ble.b    $2806                               
27fa  102debdb     move.b   -$1425(a5), d0                      
27fe  4880         ext.w    d0                                  
2800  c1fc0014     muls.w   #20, d0                             
2804  6012         bra.b    $2818                               
2806  102debdb     move.b   -$1425(a5), d0                      
280a  4880         ext.w    d0                                  
280c  48c0         ext.l    d0                                  
280e  222dfdb0     move.l   -$250(a5), d1                       
2812  4ebad924     jsr      $138(pc)                            ; pc -> 0138
2816  2001         move.l   d1, d0                              
2818  2b40fdb0     move.l   d0, -$250(a5)                       
281c  2d6efff4fff0 move.l   -12(a6), -16(a6)                    
2822  202dfdb0     move.l   -$250(a5), d0                       
2826  91adebba     sub.l    d0, -$1446(a5)                      
282a  202dfdb0     move.l   -$250(a5), d0                       
282e  91adebc2     sub.l    d0, -$143e(a5)                      
2832  202dfdb0     move.l   -$250(a5), d0                       
2836  91adebbe     sub.l    d0, -$1442(a5)                      
283a  206efff8     movea.l  -8(a6), a0                          
283e  0c28000e05c1 cmpi.b   #14, 1473(a0)                       
2844  6f10         ble.b    $2856                               
2846  226efff8     movea.l  -8(a6), a1                          
284a  4a2905bd     tst.b    1469(a1)                            
284e  6606         bne.b    $2856                               
2850  103c0001     move.b   #1, d0                              
2854  6002         bra.b    $2858                               
2856  4200         clr.b    d0                                  
2858  4a00         tst.b    d0                                  
285a  670c         beq.b    $2868                               
285c  4a2debd9     tst.b    -$1427(a5)                          
2860  6606         bne.b    $2868                               
2862  103c0001     move.b   #1, d0                              
2866  6002         bra.b    $286a                               
2868  4200         clr.b    d0                                  
286a  4a00         tst.b    d0                                  
286c  6700005a     beq.w    $28c8                               
2870  2d6debeeffec move.l   -$1412(a5), -20(a6)                 
2876  202dfdb0     move.l   -$250(a5), d0                       
287a  d1adebee     add.l    d0, -$1412(a5)                      
287e  206efff8     movea.l  -8(a6), a0                          
2882  102805c1     move.b   1473(a0), d0                        
2886  4880         ext.w    d0                                  
2888  c1fc0e10     muls.w   #3600, d0                           
288c  b0aeffec     cmp.l    -20(a6), d0                         
2890  6d1a         blt.b    $28ac                               
2892  206efff8     movea.l  -8(a6), a0                          
2896  102805c1     move.b   1473(a0), d0                        
289a  4880         ext.w    d0                                  
289c  c1fc0e10     muls.w   #3600, d0                           
28a0  b0adebee     cmp.l    -$1412(a5), d0                      
28a4  6c06         bge.b    $28ac                               
28a6  103c0001     move.b   #1, d0                              
28aa  6002         bra.b    $28ae                               
28ac  4200         clr.b    d0                                  
28ae  4a00         tst.b    d0                                  
28b0  67000016     beq.w    $28c8                               
28b4  41fa37b4     lea.l    $606a(pc), a0                       ; pc -> 606a "Your time to complete this mission has expired.  If you wish, radio for a new mission."
28b8  2008         move.l   a0, d0                              
28ba  4eba349c     jsr      $5d58(pc)                           ; pc -> 5d58
28be  2f2dea10     move.l   -$15f0(a5), -(a7)                   
28c2  3f3c0004     move.w   #4, -(a7)                           
28c6  a93a         _DisableItem                                 ; trap $a93a
28c8  206efff8     movea.l  -8(a6), a0                          
28cc  30280484     move.w   1156(a0), d0                        
28d0  48c0         ext.l    d0                                  
28d2  81fc1388     divs.w   #5000, d0                           
28d6  323c0003     move.w   #3, d1                              
28da  9240         sub.w    d0, d1                              
28dc  c3fc0005     muls.w   #5, d1                              
28e0  206efff8     movea.l  -8(a6), a0                          
28e4  30280482     move.w   1154(a0), d0                        
28e8  48c0         ext.l    d0                                  
28ea  81fc1388     divs.w   #5000, d0                           
28ee  5240         addq.w   #1, d0                              
28f0  48c0         ext.l    d0                                  
28f2  d280         add.l    d0, d1                              
28f4  206efff8     movea.l  -8(a6), a0                          
28f8  102805c0     move.b   1472(a0), d0                        
28fc  4880         ext.w    d0                                  
28fe  48c0         ext.l    d0                                  
2900  b081         cmp.l    d1, d0                              
2902  660a         bne.b    $290e                               
2904  206efff8     movea.l  -8(a6), a0                          
2908  0c28000205be cmpi.b   #2, 1470(a0)                        
290e  660000aa     bne.w    $29ba                               
2912  206efff8     movea.l  -8(a6), a0                          
2916  0ca8000005dc cmpi.l   #1500, 932(a0)                      
291e  6c0c         bge.b    $292c                               
2920  4a2dec06     tst.b    -$13fa(a5)                          
2924  6606         bne.b    $292c                               
2926  103c0001     move.b   #1, d0                              
292a  6002         bra.b    $292e                               
292c  4200         clr.b    d0                                  
292e  4a00         tst.b    d0                                  
2930  67000088     beq.w    $29ba                               
2934  206efff8     movea.l  -8(a6), a0                          
2938  0c28000f05c1 cmpi.b   #15, 1473(a0)                       
293e  6d14         blt.b    $2954                               
2940  226efff8     movea.l  -8(a6), a1                          
2944  102905c1     move.b   1473(a1), d0                        
2948  4880         ext.w    d0                                  
294a  c1fc0e10     muls.w   #3600, d0                           
294e  b0adebee     cmp.l    -$1412(a5), d0                      
2952  6f06         ble.b    $295a                               
2954  103c0001     move.b   #1, d0                              
2958  6002         bra.b    $295c                               
295a  4200         clr.b    d0                                  
295c  4a00         tst.b    d0                                  
295e  6700005a     beq.w    $29ba                               
2962  486effe6     pea.l    -26(a6)                             
2966  206efff8     movea.l  -8(a6), a0                          
296a  203c0000038d move.l   #909, d0                            
2970  22280476     move.l   1142(a0), d1                        
2974  4ebad802     jsr      $178(pc)                            ; pc -> 0178
2978  068100000012 addi.l   #18, d1                             
297e  3f01         move.w   d1, -(a7)                           
2980  206efff8     movea.l  -8(a6), a0                          
2984  203c0000038d move.l   #909, d0                            
298a  2228047a     move.l   1146(a0), d1                        
298e  4ebad7e8     jsr      $178(pc)                            ; pc -> 0178
2992  3f01         move.w   d1, -(a7)                           
2994  a880         _SetPt                                       ; trap $a880
2996  4227         clr.b    -(a7)                               
2998  2f2effe6     move.l   -26(a6), -(a7)                      
299c  2f2deaf0     move.l   -$1510(a5), -(a7)                   
29a0  a8e8         _PtInRgn                                     ; trap $a8e8
29a2  101f         move.b   (a7)+, d0                           
29a4  4a00         tst.b    d0                                  
29a6  67000012     beq.w    $29ba                               
29aa  1b7c00ffec06 move.b   #255, -$13fa(a5)                    
29b0  41fa3771     lea.l    $6123(pc), a0                       ; pc -> 6123 "Rescue successful.  Return to allied area to complete your mission."
29b4  2008         move.l   a0, d0                              
29b6  4eba33a0     jsr      $5d58(pc)                           ; pc -> 5d58
29ba  a9b4         _SystemTask                                  ; trap $a9b4
29bc  4a2dec06     tst.b    -$13fa(a5)                          
29c0  6710         beq.b    $29d2                               
29c2  206efff8     movea.l  -8(a6), a0                          
29c6  4a2805bd     tst.b    1469(a0)                            
29ca  6606         bne.b    $29d2                               
29cc  103c0001     move.b   #1, d0                              
29d0  6002         bra.b    $29d4                               
29d2  4200         clr.b    d0                                  
29d4  4a00         tst.b    d0                                  
29d6  670000a2     beq.w    $2a7a                               
29da  206efff8     movea.l  -8(a6), a0                          
29de  30280484     move.w   1156(a0), d0                        
29e2  48c0         ext.l    d0                                  
29e4  81fc1388     divs.w   #5000, d0                           
29e8  323c0003     move.w   #3, d1                              
29ec  9240         sub.w    d0, d1                              
29ee  c3fc0005     muls.w   #5, d1                              
29f2  206efff8     movea.l  -8(a6), a0                          
29f6  30280482     move.w   1154(a0), d0                        
29fa  48c0         ext.l    d0                                  
29fc  81fc1388     divs.w   #5000, d0                           
2a00  5240         addq.w   #1, d0                              
2a02  48c0         ext.l    d0                                  
2a04  d280         add.l    d0, d1                              
2a06  2d41ffec     move.l   d1, -20(a6)                         
2a0a  0cae00000001 cmpi.l   #1, -20(a6)                         
2a12  6708         beq.b    $2a1c                               
2a14  0cae00000002 cmpi.l   #2, -20(a6)                         
2a1c  6708         beq.b    $2a26                               
2a1e  0cae00000006 cmpi.l   #6, -20(a6)                         
2a26  6708         beq.b    $2a30                               
2a28  0cae00000007 cmpi.l   #7, -20(a6)                         
2a30  6632         bne.b    $2a64                               
2a32  206efff8     movea.l  -8(a6), a0                          
2a36  102805c1     move.b   1473(a0), d0                        
2a3a  4880         ext.w    d0                                  
2a3c  c1fc0e10     muls.w   #3600, d0                           
2a40  b0adebee     cmp.l    -$1412(a5), d0                      
2a44  6e0c         bgt.b    $2a52                               
2a46  206efff8     movea.l  -8(a6), a0                          
2a4a  0c28000f05c1 cmpi.b   #15, 1473(a0)                       
2a50  6c06         bge.b    $2a58                               
2a52  103c0001     move.b   #1, d0                              
2a56  6002         bra.b    $2a5a                               
2a58  4200         clr.b    d0                                  
2a5a  4a00         tst.b    d0                                  
2a5c  6706         beq.b    $2a64                               
2a5e  103c0001     move.b   #1, d0                              
2a62  6002         bra.b    $2a66                               
2a64  4200         clr.b    d0                                  
2a66  4a00         tst.b    d0                                  
2a68  67000010     beq.w    $2a7a                               
2a6c  202efff8     move.l   -8(a6), d0                          
2a70  4ead03e2     jsr      $3e2(a5)                            ; -> CODE9:193e (jt 120)
2a74  486d03e2     pea.l    $3e2(a5)                            
2a78  a9f1         _UnloadSeg                                   ; trap $a9f1
2a7a  202efff8     move.l   -8(a6), d0                          
2a7e  4ebafb70     jsr      $25f0(pc)                           ; pc -> 25f0
2a82  202efff8     move.l   -8(a6), d0                          
2a86  4ebadcee     jsr      $776(pc)                            ; pc -> 0776
2a8a  4efafd44     jmp      $27d0(pc)                           ; pc -> 27d0
2a8e  102debdf     move.b   -$1421(a5), d0                      
2a92  4efa0084     jmp      $2b18(pc)                           ; pc -> 2b18
2a96  4efa0090     jmp      $2b28(pc)                           ; pc -> 2b28
2a9a  202efff8     move.l   -8(a6), d0                          
2a9e  4ead044a     jsr      $44a(a5)                            ; -> CODE14:0000 (jt 133)
2aa2  486d044a     pea.l    $44a(a5)                            
2aa6  a9f1         _UnloadSeg                                   ; trap $a9f1
2aa8  202efff8     move.l   -8(a6), d0                          
2aac  4ead0362     jsr      $362(a5)                            ; -> CODE6:0104 (jt 104)
2ab0  1d40ffea     move.b   d0, -22(a6)                         
2ab4  486d0362     pea.l    $362(a5)                            
2ab8  a9f1         _UnloadSeg                                   ; trap $a9f1
2aba  4a2effea     tst.b    -22(a6)                             
2abe  6700004c     beq.w    $2b0c                               
2ac2  1b7c0003ebdf move.b   #3, -$1421(a5)                      
2ac8  202efff8     move.l   -8(a6), d0                          
2acc  4ead03ea     jsr      $3ea(a5)                            ; -> CODE10:035e (jt 121)
2ad0  486d03ea     pea.l    $3ea(a5)                            
2ad4  a9f1         _UnloadSeg                                   ; trap $a9f1
2ad6  42adeb92     clr.l    -$146e(a5)                          
2ada  202efff8     move.l   -8(a6), d0                          
2ade  4ead0412     jsr      $412(a5)                            ; -> CODE12:0236 (jt 126)
2ae2  486d0412     pea.l    $412(a5)                            
2ae6  a9f1         _UnloadSeg                                   ; trap $a9f1
2ae8  206efff8     movea.l  -8(a6), a0                          
2aec  d1fc000001d0 adda.l   #464, a0                            
2af2  2008         move.l   a0, d0                              
2af4  4ebaf172     jsr      $1c68(pc)                           ; pc -> 1c68
2af8  206efff8     movea.l  -8(a6), a0                          
2afc  d1fc000000f2 adda.l   #242, a0                            
2b02  2008         move.l   a0, d0                              
2b04  4eba0a46     jsr      $354c(pc)                           ; pc -> 354c
2b08  4efa0006     jmp      $2b10(pc)                           ; pc -> 2b10
2b0c  4ead035a     jsr      $35a(a5)                            ; -> CODE6:052e (jt 103)
2b10  4efa0016     jmp      $2b28(pc)                           ; pc -> 2b28
2b14  4efa0012     jmp      $2b28(pc)                           ; pc -> 2b28
2b18  0c000001     cmpi.b   #1, d0                              
2b1c  6700ff78     beq.w    $2a96                               
2b20  0c000000     cmpi.b   #0, d0                              
2b24  6700ff74     beq.w    $2a9a                               
2b28  4efafca6     jmp      $27d0(pc)                           ; pc -> 27d0
2b2c  4e5e         unlk     a6                                  
2b2e  588f         addq.l   #4, a7                              
2b30  4e75         rts                                          

; ---- CODE1:2b32 ----
2b32  4a80         tst.l    d0                                  
2b34  6c02         bge.b    $2b38                               
2b36  4480         neg.l    d0                                  
2b38  4e75         rts                                          

; ---- CODE1:2b3a ----
2b3a  42a7         clr.l    -(a7)                               
2b3c  4e56fff8     link.w   a6, #65528                          
2b40  2d40fff8     move.l   d0, -8(a6)                          
2b44  4a2debe4     tst.b    -$141c(a5)                          
2b48  66000022     bne.w    $2b6c                               
2b4c  206efff8     movea.l  -8(a6), a0                          
2b50  d1fc000002a2 adda.l   #674, a0                            
2b56  2008         move.l   a0, d0                              
2b58  4eba0100     jsr      $2c5a(pc)                           ; pc -> 2c5a
2b5c  206efff8     movea.l  -8(a6), a0                          
2b60  d1fc000002a2 adda.l   #674, a0                            
2b66  2008         move.l   a0, d0                              
2b68  4eba0088     jsr      $2bf2(pc)                           ; pc -> 2bf2
2b6c  4a2debe3     tst.b    -$141d(a5)                          
2b70  66000022     bne.w    $2b94                               
2b74  206efff8     movea.l  -8(a6), a0                          
2b78  d1fc000002c8 adda.l   #712, a0                            
2b7e  2008         move.l   a0, d0                              
2b80  4eba00d8     jsr      $2c5a(pc)                           ; pc -> 2c5a
2b84  206efff8     movea.l  -8(a6), a0                          
2b88  d1fc000002c8 adda.l   #712, a0                            
2b8e  2008         move.l   a0, d0                              
2b90  4eba0060     jsr      $2bf2(pc)                           ; pc -> 2bf2
2b94  4a2debe5     tst.b    -$141b(a5)                          
2b98  66000022     bne.w    $2bbc                               
2b9c  206efff8     movea.l  -8(a6), a0                          
2ba0  d1fc000002ee adda.l   #750, a0                            
2ba6  2008         move.l   a0, d0                              
2ba8  4eba00b0     jsr      $2c5a(pc)                           ; pc -> 2c5a
2bac  206efff8     movea.l  -8(a6), a0                          
2bb0  d1fc000002ee adda.l   #750, a0                            
2bb6  2008         move.l   a0, d0                              
2bb8  4eba0038     jsr      $2bf2(pc)                           ; pc -> 2bf2
2bbc  206efff8     movea.l  -8(a6), a0                          
2bc0  d1fc00000334 adda.l   #820, a0                            
2bc6  2008         move.l   a0, d0                              
2bc8  4eba0154     jsr      $2d1e(pc)                           ; pc -> 2d1e
2bcc  206efff8     movea.l  -8(a6), a0                          
2bd0  d1fc00000354 adda.l   #852, a0                            
2bd6  2008         move.l   a0, d0                              
2bd8  4eba0144     jsr      $2d1e(pc)                           ; pc -> 2d1e
2bdc  206efff8     movea.l  -8(a6), a0                          
2be0  d1fc00000374 adda.l   #884, a0                            
2be6  2008         move.l   a0, d0                              
2be8  4ebae47a     jsr      $1064(pc)                           ; pc -> 1064
2bec  4e5e         unlk     a6                                  
2bee  588f         addq.l   #4, a7                              
2bf0  4e75         rts                                          

; ---- CODE1:2bf2 ----
2bf2  42a7         clr.l    -(a7)                               
2bf4  4e56fff8     link.w   a6, #65528                          
2bf8  2d40fff8     move.l   d0, -8(a6)                          
2bfc  206efff8     movea.l  -8(a6), a0                          
2c00  203c00000064 move.l   #100, d0                            
2c06  22280010     move.l   16(a0), d1                          
2c0a  4ebad56c     jsr      $178(pc)                            ; pc -> 0178
2c0e  206efff8     movea.l  -8(a6), a0                          
2c12  203c00000064 move.l   #100, d0                            
2c18  24280004     move.l   4(a0), d2                           
2c1c  c541         exg.l    d2, d1                              
2c1e  4ebad558     jsr      $178(pc)                            ; pc -> 0178
2c22  c541         exg.l    d2, d1                              
2c24  b481         cmp.l    d1, d2                              
2c26  6700002c     beq.w    $2c54                               
2c2a  2f2deb72     move.l   -$148e(a5), -(a7)                   
2c2e  a873         _SetPort                                     ; trap $a873
2c30  206efff8     movea.l  -8(a6), a0                          
2c34  d1fc0000001c adda.l   #28, a0                             
2c3a  2f08         move.l   a0, -(a7)                           
2c3c  a8a3         _EraseRect                                   ; trap $a8a3
2c3e  202efff8     move.l   -8(a6), d0                          
2c42  4eba013e     jsr      $2d82(pc)                           ; pc -> 2d82
2c46  206efff8     movea.l  -8(a6), a0                          
2c4a  226efff8     movea.l  -8(a6), a1                          
2c4e  236800100004 move.l   16(a0), 4(a1)                       
2c54  4e5e         unlk     a6                                  
2c56  588f         addq.l   #4, a7                              
2c58  4e75         rts                                          

; ---- CODE1:2c5a ----
2c5a  42a7         clr.l    -(a7)                               
2c5c  4e56fff0     link.w   a6, #65520                          
2c60  2d40fff8     move.l   d0, -8(a6)                          
2c64  206efff8     movea.l  -8(a6), a0                          
2c68  203c00000168 move.l   #360, d0                            
2c6e  2210         move.l   (a0), d1                            
2c70  4ebad4c6     jsr      $138(pc)                            ; pc -> 0138
2c74  206efff8     movea.l  -8(a6), a0                          
2c78  20280008     move.l   8(a0), d0                           
2c7c  4ebad4fa     jsr      $178(pc)                            ; pc -> 0178
2c80  06810000010e addi.l   #270, d1                            
2c86  2d41fff4     move.l   d1, -12(a6)                         
2c8a  206efff8     movea.l  -8(a6), a0                          
2c8e  203c00000168 move.l   #360, d0                            
2c94  22280010     move.l   16(a0), d1                          
2c98  4ebad49e     jsr      $138(pc)                            ; pc -> 0138
2c9c  206efff8     movea.l  -8(a6), a0                          
2ca0  20280008     move.l   8(a0), d0                           
2ca4  4ebad4d2     jsr      $178(pc)                            ; pc -> 0178
2ca8  06810000010e addi.l   #270, d1                            
2cae  2d41fff0     move.l   d1, -16(a6)                         
2cb2  202efff4     move.l   -12(a6), d0                         
2cb6  b0aefff0     cmp.l    -16(a6), d0                         
2cba  6700005c     beq.w    $2d18                               
2cbe  2f2deb82     move.l   -$147e(a5), -(a7)                   
2cc2  a873         _SetPort                                     ; trap $a873
2cc4  206efff8     movea.l  -8(a6), a0                          
2cc8  226efff8     movea.l  -8(a6), a1                          
2ccc  32290014     move.w   20(a1), d1                          
2cd0  48c1         ext.l    d1                                  
2cd2  226efff8     movea.l  -8(a6), a1                          
2cd6  30290016     move.w   22(a1), d0                          
2cda  48c0         ext.l    d0                                  
2cdc  2428000c     move.l   12(a0), d2                          
2ce0  262efff0     move.l   -16(a6), d3                         
2ce4  4ebaf2ce     jsr      $1fb4(pc)                           ; pc -> 1fb4
2ce8  206efff8     movea.l  -8(a6), a0                          
2cec  226efff8     movea.l  -8(a6), a1                          
2cf0  32290014     move.w   20(a1), d1                          
2cf4  48c1         ext.l    d1                                  
2cf6  226efff8     movea.l  -8(a6), a1                          
2cfa  30290016     move.w   22(a1), d0                          
2cfe  48c0         ext.l    d0                                  
2d00  2428000c     move.l   12(a0), d2                          
2d04  262efff4     move.l   -12(a6), d3                         
2d08  4ebaf2aa     jsr      $1fb4(pc)                           ; pc -> 1fb4
2d0c  206efff8     movea.l  -8(a6), a0                          
2d10  226efff8     movea.l  -8(a6), a1                          
2d14  22a80010     move.l   16(a0), (a1)                        
2d18  4e5e         unlk     a6                                  
2d1a  588f         addq.l   #4, a7                              
2d1c  4e75         rts                                          

; ---- CODE1:2d1e ----
2d1e  42a7         clr.l    -(a7)                               
2d20  4e56fff8     link.w   a6, #65528                          
2d24  2d40fff8     move.l   d0, -8(a6)                          
2d28  206efff8     movea.l  -8(a6), a0                          
2d2c  203c000003e8 move.l   #1000, d0                           
2d32  2210         move.l   (a0), d1                            
2d34  4ebad442     jsr      $178(pc)                            ; pc -> 0178
2d38  206efff8     movea.l  -8(a6), a0                          
2d3c  203c000003e8 move.l   #1000, d0                           
2d42  24280004     move.l   4(a0), d2                           
2d46  c541         exg.l    d2, d1                              
2d48  4ebad42e     jsr      $178(pc)                            ; pc -> 0178
2d4c  c541         exg.l    d2, d1                              
2d4e  b481         cmp.l    d1, d2                              
2d50  6700002a     beq.w    $2d7c                               
2d54  2f2deb82     move.l   -$147e(a5), -(a7)                   
2d58  a873         _SetPort                                     ; trap $a873
2d5a  206efff8     movea.l  -8(a6), a0                          
2d5e  d1fc0000000c adda.l   #12, a0                             
2d64  2f08         move.l   a0, -(a7)                           
2d66  a8a3         _EraseRect                                   ; trap $a8a3
2d68  202efff8     move.l   -8(a6), d0                          
2d6c  4eba0064     jsr      $2dd2(pc)                           ; pc -> 2dd2
2d70  206efff8     movea.l  -8(a6), a0                          
2d74  226efff8     movea.l  -8(a6), a1                          
2d78  23500004     move.l   (a0), 4(a1)                         
2d7c  4e5e         unlk     a6                                  
2d7e  588f         addq.l   #4, a7                              
2d80  4e75         rts                                          

; ---- CODE1:2d82 ----
2d82  42a7         clr.l    -(a7)                               
2d84  4e56ffee     link.w   a6, #65518                          
2d88  2d40fff8     move.l   d0, -8(a6)                          
2d8c  2f2deb72     move.l   -$148e(a5), -(a7)                   
2d90  a873         _SetPort                                     ; trap $a873
2d92  206efff8     movea.l  -8(a6), a0                          
2d96  3f28001a     move.w   26(a0), -(a7)                       
2d9a  206efff8     movea.l  -8(a6), a0                          
2d9e  3f280018     move.w   24(a0), -(a7)                       
2da2  a893         _MoveTo                                      ; trap $a893
2da4  206efff8     movea.l  -8(a6), a0                          
2da8  203c00000064 move.l   #100, d0                            
2dae  22280010     move.l   16(a0), d1                          
2db2  4ebad3c4     jsr      $178(pc)                            ; pc -> 0178
2db6  2001         move.l   d1, d0                              
2db8  41eeffee     lea.l    -18(a6), a0                         
2dbc  2208         move.l   a0, d1                              
2dbe  4eba0118     jsr      $2ed8(pc)                           ; pc -> 2ed8
2dc2  41eeffee     lea.l    -18(a6), a0                         
2dc6  2008         move.l   a0, d0                              
2dc8  4eba1888     jsr      $4652(pc)                           ; pc -> 4652
2dcc  4e5e         unlk     a6                                  
2dce  588f         addq.l   #4, a7                              
2dd0  4e75         rts                                          

; ---- CODE1:2dd2 ----
2dd2  42a7         clr.l    -(a7)                               
2dd4  4e56ffee     link.w   a6, #65518                          
2dd8  2d40fff8     move.l   d0, -8(a6)                          
2ddc  2f2deb82     move.l   -$147e(a5), -(a7)                   
2de0  a873         _SetPort                                     ; trap $a873
2de2  206efff8     movea.l  -8(a6), a0                          
2de6  3f28001e     move.w   30(a0), -(a7)                       
2dea  206efff8     movea.l  -8(a6), a0                          
2dee  3f28001c     move.w   28(a0), -(a7)                       
2df2  a893         _MoveTo                                      ; trap $a893
2df4  206efff8     movea.l  -8(a6), a0                          
2df8  203c000003e8 move.l   #1000, d0                           
2dfe  2210         move.l   (a0), d1                            
2e00  4ebad376     jsr      $178(pc)                            ; pc -> 0178
2e04  2001         move.l   d1, d0                              
2e06  41eeffee     lea.l    -18(a6), a0                         
2e0a  2208         move.l   a0, d1                              
2e0c  4eba00ca     jsr      $2ed8(pc)                           ; pc -> 2ed8
2e10  41eeffee     lea.l    -18(a6), a0                         
2e14  2008         move.l   a0, d0                              
2e16  4eba183a     jsr      $4652(pc)                           ; pc -> 4652
2e1a  206efff8     movea.l  -8(a6), a0                          
2e1e  226efff8     movea.l  -8(a6), a1                          
2e22  2010         move.l   (a0), d0                            
2e24  b0a90008     cmp.l    8(a1), d0                           
2e28  6c000018     bge.w    $2e42                               
2e2c  206efff8     movea.l  -8(a6), a0                          
2e30  d1fc00000014 adda.l   #20, a0                             
2e36  2f08         move.l   a0, -(a7)                           
2e38  486deb20     pea.l    -$14e0(a5)                          
2e3c  a8bb         _FillOval                                    ; trap $a8bb
2e3e  4efa0014     jmp      $2e54(pc)                           ; pc -> 2e54
2e42  206efff8     movea.l  -8(a6), a0                          
2e46  d1fc00000014 adda.l   #20, a0                             
2e4c  2f08         move.l   a0, -(a7)                           
2e4e  486deb30     pea.l    -$14d0(a5)                          
2e52  a8bb         _FillOval                                    ; trap $a8bb
2e54  4e5e         unlk     a6                                  
2e56  588f         addq.l   #4, a7                              
2e58  4e75         rts                                          

; ---- CODE1:2e5a ----
2e5a  42a7         clr.l    -(a7)                               
2e5c  4e56ffec     link.w   a6, #65516                          
2e60  2d40fff8     move.l   d0, -8(a6)                          
2e64  42aefff0     clr.l    -16(a6)                             
2e68  202efff8     move.l   -8(a6), d0                          
2e6c  4eba2f38     jsr      $5da6(pc)                           ; pc -> 5da6
2e70  5380         subq.l   #1, d0                              
2e72  2d40ffec     move.l   d0, -20(a6)                         
2e76  202efff0     move.l   -16(a6), d0                         
2e7a  b0aeffec     cmp.l    -20(a6), d0                         
2e7e  6c000052     bge.w    $2ed2                               
2e82  4efa001a     jmp      $2e9e(pc)                           ; pc -> 2e9e
2e86  52aefff0     addq.l   #1, -16(a6)                         
2e8a  202efff0     move.l   -16(a6), d0                         
2e8e  5380         subq.l   #1, d0                              
2e90  53aeffec     subq.l   #1, -20(a6)                         
2e94  202effec     move.l   -20(a6), d0                         
2e98  5280         addq.l   #1, d0                              
2e9a  4efaffda     jmp      $2e76(pc)                           ; pc -> 2e76
2e9e  206efff8     movea.l  -8(a6), a0                          
2ea2  d1eefff0     adda.l   -16(a6), a0                         
2ea6  1010         move.b   (a0), d0                            
2ea8  4880         ext.w    d0                                  
2eaa  48c0         ext.l    d0                                  
2eac  2d40fff4     move.l   d0, -12(a6)                         
2eb0  206efff8     movea.l  -8(a6), a0                          
2eb4  d1eeffec     adda.l   -20(a6), a0                         
2eb8  226efff8     movea.l  -8(a6), a1                          
2ebc  d3eefff0     adda.l   -16(a6), a1                         
2ec0  1290         move.b   (a0), (a1)                          
2ec2  206efff8     movea.l  -8(a6), a0                          
2ec6  d1eeffec     adda.l   -20(a6), a0                         
2eca  10aefff7     move.b   -9(a6), (a0)                        
2ece  4efaffb6     jmp      $2e86(pc)                           ; pc -> 2e86
2ed2  4e5e         unlk     a6                                  
2ed4  588f         addq.l   #4, a7                              
2ed6  4e75         rts                                          

; ---- CODE1:2ed8 ----
2ed8  42a7         clr.l    -(a7)                               
2eda  4e56ffec     link.w   a6, #65516                          
2ede  48ee0003fff4 movem.l  d0-d1, -12(a6)                      
2ee4  2d6efff4ffec move.l   -12(a6), -20(a6)                    
2eea  4aaefff4     tst.l    -12(a6)                             
2eee  6c00000c     bge.w    $2efc                               
2ef2  202efff4     move.l   -12(a6), d0                         
2ef6  4480         neg.l    d0                                  
2ef8  2d40fff4     move.l   d0, -12(a6)                         
2efc  42aefff0     clr.l    -16(a6)                             
2f00  203c0000000a move.l   #10, d0                             
2f06  222efff4     move.l   -12(a6), d1                         
2f0a  4ebad26c     jsr      $178(pc)                            ; pc -> 0178
2f0e  2200         move.l   d0, d1                              
2f10  068100000030 addi.l   #48, d1                             
2f16  52aefff0     addq.l   #1, -16(a6)                         
2f1a  202efff0     move.l   -16(a6), d0                         
2f1e  5380         subq.l   #1, d0                              
2f20  206efff8     movea.l  -8(a6), a0                          
2f24  d1c0         adda.l   d0, a0                              
2f26  1081         move.b   d1, (a0)                            
2f28  203c0000000a move.l   #10, d0                             
2f2e  222efff4     move.l   -12(a6), d1                         
2f32  4ebad244     jsr      $178(pc)                            ; pc -> 0178
2f36  2d41fff4     move.l   d1, -12(a6)                         
2f3a  4a81         tst.l    d1                                  
2f3c  6ec2         bgt.b    $2f00                               
2f3e  4aaeffec     tst.l    -20(a6)                             
2f42  6c000016     bge.w    $2f5a                               
2f46  52aefff0     addq.l   #1, -16(a6)                         
2f4a  202efff0     move.l   -16(a6), d0                         
2f4e  5380         subq.l   #1, d0                              
2f50  206efff8     movea.l  -8(a6), a0                          
2f54  d1c0         adda.l   d0, a0                              
2f56  10bc002d     move.b   #45, (a0)                           
2f5a  206efff8     movea.l  -8(a6), a0                          
2f5e  d1eefff0     adda.l   -16(a6), a0                         
2f62  4210         clr.b    (a0)                                
2f64  202efff8     move.l   -8(a6), d0                          
2f68  4ebafef0     jsr      $2e5a(pc)                           ; pc -> 2e5a
2f6c  4e5e         unlk     a6                                  
2f6e  588f         addq.l   #4, a7                              
2f70  4e75         rts                                          

; ---- CODE1:2f72 ----
2f72  42a7         clr.l    -(a7)                               
2f74  4e56ffec     link.w   a6, #65516                          
2f78  2d40fff8     move.l   d0, -8(a6)                          
2f7c  206efff8     movea.l  -8(a6), a0                          
2f80  d1fc000000f2 adda.l   #242, a0                            
2f86  2d48fff4     move.l   a0, -12(a6)                         
2f8a  2f2deb7e     move.l   -$1482(a5), -(a7)                   
2f8e  a873         _SetPort                                     ; trap $a873
2f90  206efff4     movea.l  -12(a6), a0                         
2f94  4a28031c     tst.b    796(a0)                             
2f98  670c         beq.b    $2fa6                               
2f9a  4a2debe0     tst.b    -$1420(a5)                          
2f9e  6606         bne.b    $2fa6                               
2fa0  103c0001     move.b   #1, d0                              
2fa4  6002         bra.b    $2fa8                               
2fa6  4200         clr.b    d0                                  
2fa8  4a00         tst.b    d0                                  
2faa  67000040     beq.w    $2fec                               
2fae  486effec     pea.l    -20(a6)                             
2fb2  4267         clr.w    -(a7)                               
2fb4  4267         clr.w    -(a7)                               
2fb6  3f3c01fc     move.w   #508, -(a7)                         
2fba  3f2debd4     move.w   -$142c(a5), -(a7)                   
2fbe  a8a7         _SetRect                                     ; trap $a8a7
2fc0  4a2debd8     tst.b    -$1428(a5)                          
2fc4  67000010     beq.w    $2fd6                               
2fc8  486effec     pea.l    -20(a6)                             
2fcc  486deb30     pea.l    -$14d0(a5)                          
2fd0  a8a5         _FillRect                                    ; trap $a8a5
2fd2  4efa000c     jmp      $2fe0(pc)                           ; pc -> 2fe0
2fd6  486effec     pea.l    -20(a6)                             
2fda  486deb20     pea.l    -$14e0(a5)                          
2fde  a8a5         _FillRect                                    ; trap $a8a5
2fe0  4eba0320     jsr      $3302(pc)                           ; pc -> 3302
2fe4  4eba2cc6     jsr      $5cac(pc)                           ; pc -> 5cac
2fe8  4efa001e     jmp      $3008(pc)                           ; pc -> 3008
2fec  486effec     pea.l    -20(a6)                             
2ff0  4267         clr.w    -(a7)                               
2ff2  4267         clr.w    -(a7)                               
2ff4  3f3c01fc     move.w   #508, -(a7)                         
2ff8  3f3c006e     move.w   #110, -(a7)                         
2ffc  a8a7         _SetRect                                     ; trap $a8a7
2ffe  486effec     pea.l    -20(a6)                             
3002  486deb28     pea.l    -$14d8(a5)                          
3006  a8a5         _FillRect                                    ; trap $a8a5
3008  4e5e         unlk     a6                                  
300a  588f         addq.l   #4, a7                              
300c  4e75         rts                                          

; ---- CODE1:300e ----
300e  42a7         clr.l    -(a7)                               
3010  4e56fff8     link.w   a6, #65528                          
3014  2d40fff8     move.l   d0, -8(a6)                          
3018  2f2deb82     move.l   -$147e(a5), -(a7)                   
301c  a873         _SetPort                                     ; trap $a873
301e  206efff8     movea.l  -8(a6), a0                          
3022  d1fc00000320 adda.l   #800, a0                            
3028  2008         move.l   a0, d0                              
302a  4eba013c     jsr      $3168(pc)                           ; pc -> 3168
302e  4a2debe4     tst.b    -$141c(a5)                          
3032  66000012     bne.w    $3046                               
3036  206efff8     movea.l  -8(a6), a0                          
303a  d1fc000002a2 adda.l   #674, a0                            
3040  2008         move.l   a0, d0                              
3042  4ebaeaac     jsr      $1af0(pc)                           ; pc -> 1af0
3046  4a2debe3     tst.b    -$141d(a5)                          
304a  66000012     bne.w    $305e                               
304e  206efff8     movea.l  -8(a6), a0                          
3052  d1fc000002c8 adda.l   #712, a0                            
3058  2008         move.l   a0, d0                              
305a  4ebaea94     jsr      $1af0(pc)                           ; pc -> 1af0
305e  4a2debe5     tst.b    -$141b(a5)                          
3062  66000012     bne.w    $3076                               
3066  206efff8     movea.l  -8(a6), a0                          
306a  d1fc000002ee adda.l   #750, a0                            
3070  2008         move.l   a0, d0                              
3072  4ebaea7c     jsr      $1af0(pc)                           ; pc -> 1af0
3076  206efff8     movea.l  -8(a6), a0                          
307a  d1fc00000334 adda.l   #820, a0                            
3080  2008         move.l   a0, d0                              
3082  4ebafd4e     jsr      $2dd2(pc)                           ; pc -> 2dd2
3086  206efff8     movea.l  -8(a6), a0                          
308a  d1fc00000354 adda.l   #852, a0                            
3090  2008         move.l   a0, d0                              
3092  4ebafd3e     jsr      $2dd2(pc)                           ; pc -> 2dd2
3096  206efff8     movea.l  -8(a6), a0                          
309a  d1fc00000394 adda.l   #916, a0                            
30a0  2008         move.l   a0, d0                              
30a2  4ebaee9e     jsr      $1f42(pc)                           ; pc -> 1f42
30a6  206efff8     movea.l  -8(a6), a0                          
30aa  d1fc0000031e adda.l   #798, a0                            
30b0  2008         move.l   a0, d0                              
30b2  4eba01f8     jsr      $32ac(pc)                           ; pc -> 32ac
30b6  206efff8     movea.l  -8(a6), a0                          
30ba  422803b7     clr.b    951(a0)                             
30be  206efff8     movea.l  -8(a6), a0                          
30c2  d1fc000003b6 adda.l   #950, a0                            
30c8  2008         move.l   a0, d0                              
30ca  4ebaee00     jsr      $1ecc(pc)                           ; pc -> 1ecc
30ce  206efff8     movea.l  -8(a6), a0                          
30d2  422803c1     clr.b    961(a0)                             
30d6  206efff8     movea.l  -8(a6), a0                          
30da  d1fc000003c0 adda.l   #960, a0                            
30e0  2008         move.l   a0, d0                              
30e2  4ebaede8     jsr      $1ecc(pc)                           ; pc -> 1ecc
30e6  206efff8     movea.l  -8(a6), a0                          
30ea  d1fc00000314 adda.l   #788, a0                            
30f0  2008         move.l   a0, d0                              
30f2  4ebaed92     jsr      $1e86(pc)                           ; pc -> 1e86
30f6  206efff8     movea.l  -8(a6), a0                          
30fa  d1fc00000314 adda.l   #788, a0                            
3100  2008         move.l   a0, d0                              
3102  4ebaebc2     jsr      $1cc6(pc)                           ; pc -> 1cc6
3106  206efff8     movea.l  -8(a6), a0                          
310a  d1fc000000de adda.l   #222, a0                            
3110  2008         move.l   a0, d0                              
3112  4ebaebfc     jsr      $1d10(pc)                           ; pc -> 1d10
3116  206efff8     movea.l  -8(a6), a0                          
311a  d1fc00000374 adda.l   #884, a0                            
3120  2008         move.l   a0, d0                              
3122  4ebadfb2     jsr      $10d6(pc)                           ; pc -> 10d6
3126  4e5e         unlk     a6                                  
3128  588f         addq.l   #4, a7                              
312a  4e75         rts                                          

; ---- CODE1:312c ----
312c  42a7         clr.l    -(a7)                               
312e  4e56ffec     link.w   a6, #65516                          
3132  48ee000fffec movem.l  d0-d3, -20(a6)                      
3138  302efff6     move.w   -10(a6), d0                         
313c  906effee     sub.w    -18(a6), d0                         
3140  322efff6     move.w   -10(a6), d1                         
3144  926effee     sub.w    -18(a6), d1                         
3148  c1c1         muls.w   d1, d0                              
314a  322efffa     move.w   -6(a6), d1                          
314e  926efff2     sub.w    -14(a6), d1                         
3152  342efffa     move.w   -6(a6), d2                          
3156  946efff2     sub.w    -14(a6), d2                         
315a  c3c2         muls.w   d2, d1                              
315c  d081         add.l    d1, d0                              
315e  4eba104a     jsr      $41aa(pc)                           ; pc -> 41aa
3162  4e5e         unlk     a6                                  
3164  588f         addq.l   #4, a7                              
3166  4e75         rts                                          

; ---- CODE1:3168 ----
3168  42a7         clr.l    -(a7)                               
316a  4e56fff8     link.w   a6, #65528                          
316e  2d40fff8     move.l   d0, -8(a6)                          
3172  2f2deb82     move.l   -$147e(a5), -(a7)                   
3176  a873         _SetPort                                     ; trap $a873
3178  206efff8     movea.l  -8(a6), a0                          
317c  1010         move.b   (a0), d0                            
317e  4efa004e     jmp      $31ce(pc)                           ; pc -> 31ce
3182  2f2deb08     move.l   -$14f8(a5), -(a7)                   
3186  486deb20     pea.l    -$14e0(a5)                          
318a  a8d6         _FillRgn                                     ; trap $a8d6
318c  2f2deb0c     move.l   -$14f4(a5), -(a7)                   
3190  486deb30     pea.l    -$14d0(a5)                          
3194  a8d6         _FillRgn                                     ; trap $a8d6
3196  4efa0048     jmp      $31e0(pc)                           ; pc -> 31e0
319a  2f2deb0c     move.l   -$14f4(a5), -(a7)                   
319e  486deb20     pea.l    -$14e0(a5)                          
31a2  a8d6         _FillRgn                                     ; trap $a8d6
31a4  2f2deb08     move.l   -$14f8(a5), -(a7)                   
31a8  486deb30     pea.l    -$14d0(a5)                          
31ac  a8d6         _FillRgn                                     ; trap $a8d6
31ae  4efa0030     jmp      $31e0(pc)                           ; pc -> 31e0
31b2  2f2deb0c     move.l   -$14f4(a5), -(a7)                   
31b6  486deb30     pea.l    -$14d0(a5)                          
31ba  a8d6         _FillRgn                                     ; trap $a8d6
31bc  2f2deb08     move.l   -$14f8(a5), -(a7)                   
31c0  486deb30     pea.l    -$14d0(a5)                          
31c4  a8d6         _FillRgn                                     ; trap $a8d6
31c6  4efa0018     jmp      $31e0(pc)                           ; pc -> 31e0
31ca  4efa0014     jmp      $31e0(pc)                           ; pc -> 31e0
31ce  0c00ffff     cmpi.b   #255, d0                            
31d2  67ae         beq.b    $3182                               
31d4  0c000001     cmpi.b   #1, d0                              
31d8  67c0         beq.b    $319a                               
31da  0c000000     cmpi.b   #0, d0                              
31de  67d2         beq.b    $31b2                               
31e0  206efff8     movea.l  -8(a6), a0                          
31e4  10280001     move.b   1(a0), d0                           
31e8  4efa004e     jmp      $3238(pc)                           ; pc -> 3238
31ec  2f2deb00     move.l   -$1500(a5), -(a7)                   
31f0  486deb20     pea.l    -$14e0(a5)                          
31f4  a8d6         _FillRgn                                     ; trap $a8d6
31f6  2f2deb04     move.l   -$14fc(a5), -(a7)                   
31fa  486deb30     pea.l    -$14d0(a5)                          
31fe  a8d6         _FillRgn                                     ; trap $a8d6
3200  4efa0048     jmp      $324a(pc)                           ; pc -> 324a
3204  2f2deb04     move.l   -$14fc(a5), -(a7)                   
3208  486deb20     pea.l    -$14e0(a5)                          
320c  a8d6         _FillRgn                                     ; trap $a8d6
320e  2f2deb00     move.l   -$1500(a5), -(a7)                   
3212  486deb30     pea.l    -$14d0(a5)                          
3216  a8d6         _FillRgn                                     ; trap $a8d6
3218  4efa0030     jmp      $324a(pc)                           ; pc -> 324a
321c  2f2deb04     move.l   -$14fc(a5), -(a7)                   
3220  486deb30     pea.l    -$14d0(a5)                          
3224  a8d6         _FillRgn                                     ; trap $a8d6
3226  2f2deb00     move.l   -$1500(a5), -(a7)                   
322a  486deb30     pea.l    -$14d0(a5)                          
322e  a8d6         _FillRgn                                     ; trap $a8d6
3230  4efa0018     jmp      $324a(pc)                           ; pc -> 324a
3234  4efa0014     jmp      $324a(pc)                           ; pc -> 324a
3238  0c00ffff     cmpi.b   #255, d0                            
323c  67ae         beq.b    $31ec                               
323e  0c000001     cmpi.b   #1, d0                              
3242  67c0         beq.b    $3204                               
3244  0c000000     cmpi.b   #0, d0                              
3248  67d2         beq.b    $321c                               
324a  206efff8     movea.l  -8(a6), a0                          
324e  4a10         tst.b    (a0)                                
3250  6608         bne.b    $325a                               
3252  206efff8     movea.l  -8(a6), a0                          
3256  4a280001     tst.b    1(a0)                               
325a  6600003c     bne.w    $3298                               
325e  2f2deb00     move.l   -$1500(a5), -(a7)                   
3262  486deb30     pea.l    -$14d0(a5)                          
3266  a8d6         _FillRgn                                     ; trap $a8d6
3268  2f2deb04     move.l   -$14fc(a5), -(a7)                   
326c  486deb30     pea.l    -$14d0(a5)                          
3270  a8d6         _FillRgn                                     ; trap $a8d6
3272  2f2deb08     move.l   -$14f8(a5), -(a7)                   
3276  486deb30     pea.l    -$14d0(a5)                          
327a  a8d6         _FillRgn                                     ; trap $a8d6
327c  2f2deb0c     move.l   -$14f4(a5), -(a7)                   
3280  486deb30     pea.l    -$14d0(a5)                          
3284  a8d6         _FillRgn                                     ; trap $a8d6
3286  206efff8     movea.l  -8(a6), a0                          
328a  5488         addq.l   #2, a0                              
328c  2f08         move.l   a0, -(a7)                           
328e  486deb20     pea.l    -$14e0(a5)                          
3292  a8bb         _FillOval                                    ; trap $a8bb
3294  4efa0010     jmp      $32a6(pc)                           ; pc -> 32a6
3298  206efff8     movea.l  -8(a6), a0                          
329c  5488         addq.l   #2, a0                              
329e  2f08         move.l   a0, -(a7)                           
32a0  486deb30     pea.l    -$14d0(a5)                          
32a4  a8bb         _FillOval                                    ; trap $a8bb
32a6  4e5e         unlk     a6                                  
32a8  588f         addq.l   #4, a7                              
32aa  4e75         rts                                          

; ---- CODE1:32ac ----
32ac  42a7         clr.l    -(a7)                               
32ae  4e56ffec     link.w   a6, #65516                          
32b2  2d40fff8     move.l   d0, -8(a6)                          
32b6  206efff8     movea.l  -8(a6), a0                          
32ba  103c0004     move.b   #4, d0                              
32be  9010         sub.b    (a0), d0                            
32c0  4880         ext.w    d0                                  
32c2  c1fc0009     muls.w   #9, d0                              
32c6  068000000016 addi.l   #22, d0                             
32cc  2d40fff4     move.l   d0, -12(a6)                         
32d0  486effec     pea.l    -20(a6)                             
32d4  3f3c0160     move.w   #352, -(a7)                         
32d8  3f2efff6     move.w   -10(a6), -(a7)                      
32dc  3f3c0171     move.w   #369, -(a7)                         
32e0  202efff4     move.l   -12(a6), d0                         
32e4  5e80         addq.l   #7, d0                              
32e6  3f00         move.w   d0, -(a7)                           
32e8  a8a7         _SetRect                                     ; trap $a8a7
32ea  42a7         clr.l    -(a7)                               
32ec  3f3c005b     move.w   #91, -(a7)                          
32f0  a9bc         _GetPicture                                  ; trap $a9bc
32f2  205f         movea.l  (a7)+, a0                           
32f4  2f08         move.l   a0, -(a7)                           
32f6  486effec     pea.l    -20(a6)                             
32fa  a8f6         _DrawPicture                                 ; trap $a8f6
32fc  4e5e         unlk     a6                                  
32fe  588f         addq.l   #4, a7                              
3300  4e75         rts                                          

; ---- CODE1:3302 ----
3302  42a7         clr.l    -(a7)                               
3304  4e56fff4     link.w   a6, #65524                          
3308  2f2deb7e     move.l   -$1482(a5), -(a7)                   
330c  a873         _SetPort                                     ; trap $a873
330e  486efff4     pea.l    -12(a6)                             
3312  4267         clr.w    -(a7)                               
3314  3f2debd4     move.w   -$142c(a5), -(a7)                   
3318  3f3c01fe     move.w   #510, -(a7)                         
331c  3f3c006e     move.w   #110, -(a7)                         
3320  a8a7         _SetRect                                     ; trap $a8a7
3322  486efff4     pea.l    -12(a6)                             
3326  486deb28     pea.l    -$14d8(a5)                          
332a  a8a5         _FillRect                                    ; trap $a8a5
332c  4e5e         unlk     a6                                  
332e  588f         addq.l   #4, a7                              
3330  4e75         rts                                          

; ---- CODE1:3332 ----
3332  42a7         clr.l    -(a7)                               
3334  4e56ffe8     link.w   a6, #65512                          
3338  48ee001fffe8 movem.l  d0-d4, -24(a6)                      
333e  206effe8     movea.l  -24(a6), a0                         
3342  217c00000bb8 move.l   #3000, 14(a0)                       
334a  206effe8     movea.l  -24(a6), a0                         
334e  10bc00ff     move.b   #255, (a0)                          
3352  206effec     movea.l  -20(a6), a0                         
3356  52280001     addq.b   #1, 1(a0)                           
335a  206effec     movea.l  -20(a6), a0                         
335e  0c28000b0001 cmpi.b   #11, 1(a0)                          
3364  6600000c     bne.w    $3372                               
3368  206effec     movea.l  -20(a6), a0                         
336c  117c00010001 move.b   #1, 1(a0)                           
3372  206effec     movea.l  -20(a6), a0                         
3376  10280001     move.b   1(a0), d0                           
337a  4880         ext.w    d0                                  
337c  48c0         ext.l    d0                                  
337e  b0adeb9a     cmp.l    -$1466(a5), d0                      
3382  6f000012     ble.w    $3396                               
3386  206effec     movea.l  -20(a6), a0                         
338a  10280001     move.b   1(a0), d0                           
338e  4880         ext.w    d0                                  
3390  48c0         ext.l    d0                                  
3392  2b40eb9a     move.l   d0, -$1466(a5)                      
3396  206effe8     movea.l  -24(a6), a0                         
339a  203c00000e10 move.l   #3600, d0                           
33a0  22280006     move.l   6(a0), d1                           
33a4  4ebacd92     jsr      $138(pc)                            ; pc -> 0138
33a8  206effec     movea.l  -20(a6), a0                         
33ac  226effec     movea.l  -20(a6), a1                         
33b0  10290001     move.b   1(a1), d0                           
33b4  024000ff     andi.w   #255, d0                            
33b8  02800000ffff andi.l   #65535, d0                          
33be  243c0000000c move.l   #12, d2                             
33c4  c541         exg.l    d2, d1                              
33c6  4ebacd96     jsr      $15e(pc)                            ; pc -> 015e
33ca  2001         move.l   d1, d0                              
33cc  2202         move.l   d2, d1                              
33ce  d1c0         adda.l   d0, a0                              
33d0  2141004a     move.l   d1, 74(a0)                          
33d4  206effec     movea.l  -20(a6), a0                         
33d8  226effec     movea.l  -20(a6), a1                         
33dc  10290001     move.b   1(a1), d0                           
33e0  024000ff     andi.w   #255, d0                            
33e4  02800000ffff andi.l   #65535, d0                          
33ea  223c0000000c move.l   #12, d1                             
33f0  4ebacd6c     jsr      $15e(pc)                            ; pc -> 015e
33f4  d1c1         adda.l   d1, a0                              
33f6  216efff0004e move.l   -16(a6), 78(a0)                     
33fc  206effec     movea.l  -20(a6), a0                         
3400  226effec     movea.l  -20(a6), a1                         
3404  10290001     move.b   1(a1), d0                           
3408  024000ff     andi.w   #255, d0                            
340c  02800000ffff andi.l   #65535, d0                          
3412  223c0000000c move.l   #12, d1                             
3418  4ebacd44     jsr      $15e(pc)                            ; pc -> 015e
341c  d1c1         adda.l   d1, a0                              
341e  216efff40052 move.l   -12(a6), 82(a0)                     
3424  206effe8     movea.l  -24(a6), a0                         
3428  d1fc0000001a adda.l   #26, a0                             
342e  2f08         move.l   a0, -(a7)                           
3430  486deb20     pea.l    -$14e0(a5)                          
3434  a8a5         _FillRect                                    ; trap $a8a5
3436  206effec     movea.l  -20(a6), a0                         
343a  202800da     move.l   218(a0), d0                         
343e  b0aefff8     cmp.l    -8(a6), d0                          
3442  6600001a     bne.w    $345e                               
3446  2f2deb8e     move.l   -$1472(a5), -(a7)                   
344a  a873         _SetPort                                     ; trap $a873
344c  206effec     movea.l  -20(a6), a0                         
3450  d1fc0000002a adda.l   #42, a0                             
3456  2f08         move.l   a0, -(a7)                           
3458  486deb30     pea.l    -$14d0(a5)                          
345c  a8bb         _FillOval                                    ; trap $a8bb
345e  4e5e         unlk     a6                                  
3460  588f         addq.l   #4, a7                              
3462  4e75         rts                                          

; ---- CODE1:3464 ----
3464  42a7         clr.l    -(a7)                               
3466  4e56ffe6     link.w   a6, #65510                          
346a  48ee0003fff4 movem.l  d0-d1, -12(a6)                      
3470  2f2deb82     move.l   -$147e(a5), -(a7)                   
3474  a873         _SetPort                                     ; trap $a873
3476  206efff4     movea.l  -12(a6), a0                         
347a  202efff8     move.l   -8(a6), d0                          
347e  223c00000026 move.l   #38, d1                             
3484  4ebaccb2     jsr      $138(pc)                            ; pc -> 0138
3488  d1c1         adda.l   d1, a0                              
348a  d1fc00000020 adda.l   #32, a0                             
3490  2f08         move.l   a0, -(a7)                           
3492  a8a3         _EraseRect                                   ; trap $a8a3
3494  206efff4     movea.l  -12(a6), a0                         
3498  202efff8     move.l   -8(a6), d0                          
349c  223c00000026 move.l   #38, d1                             
34a2  4ebacc94     jsr      $138(pc)                            ; pc -> 0138
34a6  d1c1         adda.l   d1, a0                              
34a8  3f28002a     move.w   42(a0), -(a7)                       
34ac  206efff4     movea.l  -12(a6), a0                         
34b0  202efff8     move.l   -8(a6), d0                          
34b4  223c00000026 move.l   #38, d1                             
34ba  4ebacc7c     jsr      $138(pc)                            ; pc -> 0138
34be  d1c1         adda.l   d1, a0                              
34c0  3f280028     move.w   40(a0), -(a7)                       
34c4  a893         _MoveTo                                      ; trap $a893
34c6  206efff4     movea.l  -12(a6), a0                         
34ca  202efff8     move.l   -8(a6), d0                          
34ce  223c00000026 move.l   #38, d1                             
34d4  4ebacc62     jsr      $138(pc)                            ; pc -> 0138
34d8  d1c1         adda.l   d1, a0                              
34da  4a280007     tst.b    7(a0)                               
34de  6700004e     beq.w    $352e                               
34e2  0cae0000000a cmpi.l   #10, -8(a6)                         
34ea  66000038     bne.w    $3524                               
34ee  206efff4     movea.l  -12(a6), a0                         
34f2  202efff8     move.l   -8(a6), d0                          
34f6  223c00000026 move.l   #38, d1                             
34fc  4ebacc3a     jsr      $138(pc)                            ; pc -> 0138
3500  d1c1         adda.l   d1, a0                              
3502  3028002a     move.w   42(a0), d0                          
3506  5840         addq.w   #4, d0                              
3508  3f00         move.w   d0, -(a7)                           
350a  206efff4     movea.l  -12(a6), a0                         
350e  202efff8     move.l   -8(a6), d0                          
3512  223c00000026 move.l   #38, d1                             
3518  4ebacc1e     jsr      $138(pc)                            ; pc -> 0138
351c  d1c1         adda.l   d1, a0                              
351e  3f280028     move.w   40(a0), -(a7)                       
3522  a893         _MoveTo                                      ; trap $a893
3524  3f3c004d     move.w   #77, -(a7)                          
3528  a883         _DrawChar                                    ; trap $a883
352a  4efa001a     jmp      $3546(pc)                           ; pc -> 3546
352e  202efff8     move.l   -8(a6), d0                          
3532  41eeffea     lea.l    -22(a6), a0                         
3536  2208         move.l   a0, d1                              
3538  4ebaf99e     jsr      $2ed8(pc)                           ; pc -> 2ed8
353c  41eeffea     lea.l    -22(a6), a0                         
3540  2008         move.l   a0, d0                              
3542  4eba110e     jsr      $4652(pc)                           ; pc -> 4652
3546  4e5e         unlk     a6                                  
3548  588f         addq.l   #4, a7                              
354a  4e75         rts                                          

; ---- CODE1:354c ----
354c  42a7         clr.l    -(a7)                               
354e  4e56ffee     link.w   a6, #65518                          
3552  2d40fff8     move.l   d0, -8(a6)                          
3556  2f2deb8e     move.l   -$1472(a5), -(a7)                   
355a  a873         _SetPort                                     ; trap $a873
355c  206efff8     movea.l  -8(a6), a0                          
3560  d1fc00000042 adda.l   #66, a0                             
3566  2f08         move.l   a0, -(a7)                           
3568  a8a3         _EraseRect                                   ; trap $a8a3
356a  206efff8     movea.l  -8(a6), a0                          
356e  3f2800d0     move.w   208(a0), -(a7)                      
3572  206efff8     movea.l  -8(a6), a0                          
3576  3f2800ce     move.w   206(a0), -(a7)                      
357a  a893         _MoveTo                                      ; trap $a893
357c  206efff8     movea.l  -8(a6), a0                          
3580  1010         move.b   (a0), d0                            
3582  4880         ext.w    d0                                  
3584  48c0         ext.l    d0                                  
3586  41eeffee     lea.l    -18(a6), a0                         
358a  2208         move.l   a0, d1                              
358c  4ebaf94a     jsr      $2ed8(pc)                           ; pc -> 2ed8
3590  41eeffee     lea.l    -18(a6), a0                         
3594  2008         move.l   a0, d0                              
3596  4eba10ba     jsr      $4652(pc)                           ; pc -> 4652
359a  4e5e         unlk     a6                                  
359c  588f         addq.l   #4, a7                              
359e  4e75         rts                                          

; ---- CODE1:35a0 ----
35a0  42a7         clr.l    -(a7)                               
35a2  4e56ffee     link.w   a6, #65518                          
35a6  2d40fff8     move.l   d0, -8(a6)                          
35aa  2f2deb8e     move.l   -$1472(a5), -(a7)                   
35ae  a873         _SetPort                                     ; trap $a873
35b0  206efff8     movea.l  -8(a6), a0                          
35b4  226efff8     movea.l  -8(a6), a1                          
35b8  202900da     move.l   218(a1), d0                         
35bc  223c00000026 move.l   #38, d1                             
35c2  4ebacb74     jsr      $138(pc)                            ; pc -> 0138
35c6  d1c1         adda.l   d1, a0                              
35c8  4a2800e5     tst.b    229(a0)                             
35cc  6724         beq.b    $35f2                               
35ce  206efff8     movea.l  -8(a6), a0                          
35d2  226efff8     movea.l  -8(a6), a1                          
35d6  202900da     move.l   218(a1), d0                         
35da  223c00000026 move.l   #38, d1                             
35e0  4ebacb56     jsr      $138(pc)                            ; pc -> 0138
35e4  d1c1         adda.l   d1, a0                              
35e6  4a2800e4     tst.b    228(a0)                             
35ea  6606         bne.b    $35f2                               
35ec  103c0001     move.b   #1, d0                              
35f0  6002         bra.b    $35f4                               
35f2  4200         clr.b    d0                                  
35f4  4a00         tst.b    d0                                  
35f6  67000018     beq.w    $3610                               
35fa  206efff8     movea.l  -8(a6), a0                          
35fe  d1fc0000002a adda.l   #42, a0                             
3604  2f08         move.l   a0, -(a7)                           
3606  486deb20     pea.l    -$14e0(a5)                          
360a  a8bb         _FillOval                                    ; trap $a8bb
360c  4efa0014     jmp      $3622(pc)                           ; pc -> 3622
3610  206efff8     movea.l  -8(a6), a0                          
3614  d1fc0000002a adda.l   #42, a0                             
361a  2f08         move.l   a0, -(a7)                           
361c  486deb30     pea.l    -$14d0(a5)                          
3620  a8bb         _FillOval                                    ; trap $a8bb
3622  202efff8     move.l   -8(a6), d0                          
3626  4ebaff24     jsr      $354c(pc)                           ; pc -> 354c
362a  206efff8     movea.l  -8(a6), a0                          
362e  226efff8     movea.l  -8(a6), a1                          
3632  242900da     move.l   218(a1), d2                         
3636  203c00000026 move.l   #38, d0                             
363c  c541         exg.l    d2, d1                              
363e  4ebacaf8     jsr      $138(pc)                            ; pc -> 0138
3642  c541         exg.l    d2, d1                              
3644  d1c2         adda.l   d2, a0                              
3646  226efff8     movea.l  -8(a6), a1                          
364a  d3fc000000d2 adda.l   #210, a1                            
3650  246efff8     movea.l  -8(a6), a2                          
3654  d5fc0000003a adda.l   #58, a2                             
365a  200a         move.l   a2, d0                              
365c  2209         move.l   a1, d1                              
365e  242800ea     move.l   234(a0), d2                         
3662  4eba002c     jsr      $3690(pc)                           ; pc -> 3690
3666  206efff8     movea.l  -8(a6), a0                          
366a  226efff8     movea.l  -8(a6), a1                          
366e  d3fc000000d6 adda.l   #214, a1                            
3674  246efff8     movea.l  -8(a6), a2                          
3678  d5fc00000032 adda.l   #50, a2                             
367e  200a         move.l   a2, d0                              
3680  2209         move.l   a1, d1                              
3682  242800da     move.l   218(a0), d2                         
3686  4eba0008     jsr      $3690(pc)                           ; pc -> 3690
368a  4e5e         unlk     a6                                  
368c  588f         addq.l   #4, a7                              
368e  4e75         rts                                          

; ---- CODE1:3690 ----
3690  42a7         clr.l    -(a7)                               
3692  4e56ffe6     link.w   a6, #65510                          
3696  48ee0007fff0 movem.l  d0-d2, -16(a6)                      
369c  2f2efff0     move.l   -16(a6), -(a7)                      
36a0  a8a3         _EraseRect                                   ; trap $a8a3
36a2  202efff8     move.l   -8(a6), d0                          
36a6  41eeffe6     lea.l    -26(a6), a0                         
36aa  2208         move.l   a0, d1                              
36ac  4ebaf82a     jsr      $2ed8(pc)                           ; pc -> 2ed8
36b0  206efff4     movea.l  -12(a6), a0                         
36b4  3f280002     move.w   2(a0), -(a7)                        
36b8  206efff4     movea.l  -12(a6), a0                         
36bc  3f10         move.w   (a0), -(a7)                         
36be  a893         _MoveTo                                      ; trap $a893
36c0  41eeffe6     lea.l    -26(a6), a0                         
36c4  2008         move.l   a0, d0                              
36c6  4eba0f8a     jsr      $4652(pc)                           ; pc -> 4652
36ca  4e5e         unlk     a6                                  
36cc  588f         addq.l   #4, a7                              
36ce  4e75         rts                                          

; ---- CODE1:36d0 ----
36d0  42a7         clr.l    -(a7)                               
36d2  4e56fff8     link.w   a6, #65528                          
36d6  2d40fff8     move.l   d0, -8(a6)                          
36da  2f2deb86     move.l   -$147a(a5), -(a7)                   
36de  a873         _SetPort                                     ; trap $a873
36e0  206efff8     movea.l  -8(a6), a0                          
36e4  226efff8     movea.l  -8(a6), a1                          
36e8  2368002600ca move.l   38(a0), 202(a1)                     
36ee  206efff8     movea.l  -8(a6), a0                          
36f2  226efff8     movea.l  -8(a6), a1                          
36f6  2368007a00ce move.l   122(a0), 206(a1)                    
36fc  206efff8     movea.l  -8(a6), a0                          
3700  10bc0002     move.b   #2, (a0)                            
3704  206efff8     movea.l  -8(a6), a0                          
3708  117c00ff00e9 move.b   #255, 233(a0)                       
370e  206efff8     movea.l  -8(a6), a0                          
3712  426800e6     clr.w    230(a0)                             
3716  206efff8     movea.l  -8(a6), a0                          
371a  117c002d001f move.b   #45, 31(a0)                         
3720  206efff8     movea.l  -8(a6), a0                          
3724  263c0000000a move.l   #10, d3                             
372a  2028007e     move.l   126(a0), d0                         
372e  c741         exg.l    d3, d1                              
3730  c141         exg.l    d0, d1                              
3732  4ebaca44     jsr      $178(pc)                            ; pc -> 0178
3736  2001         move.l   d1, d0                              
3738  2203         move.l   d3, d1                              
373a  206efff8     movea.l  -8(a6), a0                          
373e  243c0000000a move.l   #10, d2                             
3744  2228002a     move.l   42(a0), d1                          
3748  c540         exg.l    d2, d0                              
374a  4ebaca2c     jsr      $178(pc)                            ; pc -> 0178
374e  2002         move.l   d2, d0                              
3750  206efff8     movea.l  -8(a6), a0                          
3754  243c0000000a move.l   #10, d2                             
375a  2628007a     move.l   122(a0), d3                         
375e  c540         exg.l    d2, d0                              
3760  c741         exg.l    d3, d1                              
3762  4ebaca14     jsr      $178(pc)                            ; pc -> 0178
3766  c741         exg.l    d3, d1                              
3768  c540         exg.l    d2, d0                              
376a  206efff8     movea.l  -8(a6), a0                          
376e  243c0000000a move.l   #10, d2                             
3774  28280026     move.l   38(a0), d4                          
3778  c540         exg.l    d2, d0                              
377a  c941         exg.l    d4, d1                              
377c  4ebac9fa     jsr      $178(pc)                            ; pc -> 0178
3780  c941         exg.l    d4, d1                              
3782  c540         exg.l    d2, d0                              
3784  c144         exg.l    d0, d4                              
3786  c343         exg.l    d1, d3                              
3788  2403         move.l   d3, d2                              
378a  2604         move.l   d4, d3                              
378c  4eba09ca     jsr      $4158(pc)                           ; pc -> 4158
3790  c1fc0064     muls.w   #100, d0                            
3794  206efff8     movea.l  -8(a6), a0                          
3798  214000da     move.l   d0, 218(a0)                         
379c  206efff8     movea.l  -8(a6), a0                          
37a0  102800e8     move.b   232(a0), d0                         
37a4  4efa00b4     jmp      $385a(pc)                           ; pc -> 385a
37a8  206efff8     movea.l  -8(a6), a0                          
37ac  217c00000023 move.l   #35, 238(a0)                        
37b4  206efff8     movea.l  -8(a6), a0                          
37b8  117c00ff00e9 move.b   #255, 233(a0)                       
37be  206efff8     movea.l  -8(a6), a0                          
37c2  117c002d001f move.b   #45, 31(a0)                         
37c8  4efa00b2     jmp      $387c(pc)                           ; pc -> 387c
37cc  206efff8     movea.l  -8(a6), a0                          
37d0  217c0000001e move.l   #30, 238(a0)                        
37d8  206efff8     movea.l  -8(a6), a0                          
37dc  117c00ff00e9 move.b   #255, 233(a0)                       
37e2  206efff8     movea.l  -8(a6), a0                          
37e6  117c0025001f move.b   #37, 31(a0)                         
37ec  4efa008e     jmp      $387c(pc)                           ; pc -> 387c
37f0  206efff8     movea.l  -8(a6), a0                          
37f4  217c00000014 move.l   #20, 238(a0)                        
37fc  206efff8     movea.l  -8(a6), a0                          
3800  422800e9     clr.b    233(a0)                             
3804  206efff8     movea.l  -8(a6), a0                          
3808  117c0029001f move.b   #41, 31(a0)                         
380e  4efa006c     jmp      $387c(pc)                           ; pc -> 387c
3812  206efff8     movea.l  -8(a6), a0                          
3816  217c00000014 move.l   #20, 238(a0)                        
381e  206efff8     movea.l  -8(a6), a0                          
3822  422800e9     clr.b    233(a0)                             
3826  206efff8     movea.l  -8(a6), a0                          
382a  117c0027001f move.b   #39, 31(a0)                         
3830  4efa004a     jmp      $387c(pc)                           ; pc -> 387c
3834  206efff8     movea.l  -8(a6), a0                          
3838  217c00000014 move.l   #20, 238(a0)                        
3840  206efff8     movea.l  -8(a6), a0                          
3844  422800e9     clr.b    233(a0)                             
3848  206efff8     movea.l  -8(a6), a0                          
384c  117c002b001f move.b   #43, 31(a0)                         
3852  4efa0028     jmp      $387c(pc)                           ; pc -> 387c
3856  4efa0024     jmp      $387c(pc)                           ; pc -> 387c
385a  0c000001     cmpi.b   #1, d0                              
385e  6700ff48     beq.w    $37a8                               
3862  0c000000     cmpi.b   #0, d0                              
3866  6700ff64     beq.w    $37cc                               
386a  0c000003     cmpi.b   #3, d0                              
386e  6780         beq.b    $37f0                               
3870  0c000004     cmpi.b   #4, d0                              
3874  679c         beq.b    $3812                               
3876  0c000002     cmpi.b   #2, d0                              
387a  67b8         beq.b    $3834                               
387c  4e5e         unlk     a6                                  
387e  588f         addq.l   #4, a7                              
3880  4e75         rts                                          

; ---- CODE1:3882 ----
3882  42a7         clr.l    -(a7)                               
3884  4e56ffa8     link.w   a6, #65448                          
3888  48ee0003fff4 movem.l  d0-d1, -12(a6)                      
388e  562dec17     addq.b   #3, -$13e9(a5)                      
3892  206efff4     movea.l  -12(a6), a0                         
3896  50a800ee     addq.l   #8, 238(a0)                         
389a  206efff8     movea.l  -8(a6), a0                          
389e  d1fc000000f2 adda.l   #242, a0                            
38a4  2d48ffa8     move.l   a0, -88(a6)                         
38a8  206efff4     movea.l  -12(a6), a0                         
38ac  226efff4     movea.l  -12(a6), a1                         
38b0  1011         move.b   (a1), d0                            
38b2  024000ff     andi.w   #255, d0                            
38b6  02800000ffff andi.l   #65535, d0                          
38bc  e588         lsl.l    #2, d0                              
38be  d1c0         adda.l   d0, a0                              
38c0  203c0000000a move.l   #10, d0                             
38c6  22280022     move.l   34(a0), d1                          
38ca  4ebac8ac     jsr      $178(pc)                            ; pc -> 0178
38ce  3d41ffc6     move.w   d1, -58(a6)                         
38d2  206efff4     movea.l  -12(a6), a0                         
38d6  226efff4     movea.l  -12(a6), a1                         
38da  1011         move.b   (a1), d0                            
38dc  024000ff     andi.w   #255, d0                            
38e0  02800000ffff andi.l   #65535, d0                          
38e6  e588         lsl.l    #2, d0                              
38e8  d1c0         adda.l   d0, a0                              
38ea  203c0000000a move.l   #10, d0                             
38f0  22280076     move.l   118(a0), d1                         
38f4  4ebac882     jsr      $178(pc)                            ; pc -> 0178
38f8  3d41ffc4     move.w   d1, -60(a6)                         
38fc  206dfdac     movea.l  -$254(a5), a0                       
3900  0c90000013a1 cmpi.l   #5025, (a0)                         
3906  6f10         ble.b    $3918                               
3908  0cad000000ff cmpi.l   #255, -$258(a5)                     
3910  6606         bne.b    $3918                               
3912  103c0001     move.b   #1, d0                              
3916  6002         bra.b    $391a                               
3918  4200         clr.b    d0                                  
391a  4a00         tst.b    d0                                  
391c  6700000c     beq.w    $392a                               
3920  206efff8     movea.l  -8(a6), a0                          
3924  117c008405c2 move.b   #132, 1474(a0)                      
392a  102dec17     move.b   -$13e9(a5), d0                      
392e  d02debdc     add.b    -$1424(a5), d0                      
3932  4880         ext.w    d0                                  
3934  c1fc0dac     muls.w   #3500, d0                           
3938  068000001388 addi.l   #5000, d0                           
393e  222dfdb0     move.l   -$250(a5), d1                       
3942  4ebac7f4     jsr      $138(pc)                            ; pc -> 0138
3946  2001         move.l   d1, d0                              
3948  223c00002710 move.l   #10000, d1                          
394e  c141         exg.l    d0, d1                              
3950  4ebac826     jsr      $178(pc)                            ; pc -> 0178
3954  2001         move.l   d1, d0                              
3956  3d40ffbe     move.w   d0, -66(a6)                         
395a  206efff4     movea.l  -12(a6), a0                         
395e  0c28000500e8 cmpi.b   #5, 232(a0)                         
3964  6606         bne.b    $396c                               
3966  226efff4     movea.l  -12(a6), a1                         
396a  4a11         tst.b    (a1)                                
396c  66000006     bne.w    $3974                               
3970  e3eeffbe     lsl.w    -66(a6)                             
3974  486effb4     pea.l    -76(a6)                             
3978  206efff4     movea.l  -12(a6), a0                         
397c  203c0000038d move.l   #909, d0                            
3982  222800ca     move.l   202(a0), d1                         
3986  4ebac7f0     jsr      $178(pc)                            ; pc -> 0178
398a  068100000012 addi.l   #18, d1                             
3990  3f01         move.w   d1, -(a7)                           
3992  206efff4     movea.l  -12(a6), a0                         
3996  203c0000038d move.l   #909, d0                            
399c  222800ce     move.l   206(a0), d1                         
39a0  4ebac7d6     jsr      $178(pc)                            ; pc -> 0178
39a4  3f01         move.w   d1, -(a7)                           
39a6  a880         _SetPt                                       ; trap $a880
39a8  4227         clr.b    -(a7)                               
39aa  2f2effb4     move.l   -76(a6), -(a7)                      
39ae  2f2deaf4     move.l   -$150c(a5), -(a7)                   
39b2  a8e8         _PtInRgn                                     ; trap $a8e8
39b4  101f         move.b   (a7)+, d0                           
39b6  4a00         tst.b    d0                                  
39b8  670000fa     beq.w    $3ab4                               
39bc  206efff4     movea.l  -12(a6), a0                         
39c0  302800e0     move.w   224(a0), d0                         
39c4  48c0         ext.l    d0                                  
39c6  81fc1388     divs.w   #5000, d0                           
39ca  323c0003     move.w   #3, d1                              
39ce  9240         sub.w    d0, d1                              
39d0  c3fc0005     muls.w   #5, d1                              
39d4  206efff4     movea.l  -12(a6), a0                         
39d8  302800de     move.w   222(a0), d0                         
39dc  48c0         ext.l    d0                                  
39de  81fc1388     divs.w   #5000, d0                           
39e2  5240         addq.w   #1, d0                              
39e4  48c0         ext.l    d0                                  
39e6  d280         add.l    d0, d1                              
39e8  2d41ffdc     move.l   d1, -36(a6)                         
39ec  42aeffd8     clr.l    -40(a6)                             
39f0  0cae0000000c cmpi.l   #12, -40(a6)                        
39f8  6c0000b6     bge.w    $3ab0                               
39fc  4efa0010     jmp      $3a0e(pc)                           ; pc -> 3a0e
3a00  52aeffd8     addq.l   #1, -40(a6)                         
3a04  202effd8     move.l   -40(a6), d0                         
3a08  5380         subq.l   #1, d0                              
3a0a  4efaffe4     jmp      $39f0(pc)                           ; pc -> 39f0
3a0e  41edeb40     lea.l    -$14c0(a5), a0                      
3a12  202effd8     move.l   -40(a6), d0                         
3a16  e588         lsl.l    #2, d0                              
3a18  d1c0         adda.l   d0, a0                              
3a1a  2010         move.l   (a0), d0                            
3a1c  b0aeffdc     cmp.l    -36(a6), d0                         
3a20  6600008a     bne.w    $3aac                               
3a24  41edea90     lea.l    -$1570(a5), a0                      
3a28  202effd8     move.l   -40(a6), d0                         
3a2c  e788         lsl.l    #3, d0                              
3a2e  d1c0         adda.l   d0, a0                              
3a30  43edea90     lea.l    -$1570(a5), a1                      
3a34  202effd8     move.l   -40(a6), d0                         
3a38  e788         lsl.l    #3, d0                              
3a3a  d3c0         adda.l   d0, a1                              
3a3c  30280006     move.w   6(a0), d0                           
3a40  d0690002     add.w    2(a1), d0                           
3a44  04400026     subi.w   #38, d0                             
3a48  c1fc002e     muls.w   #46, d0                             
3a4c  3d40ffba     move.w   d0, -70(a6)                         
3a50  41edea90     lea.l    -$1570(a5), a0                      
3a54  202effd8     move.l   -40(a6), d0                         
3a58  e788         lsl.l    #3, d0                              
3a5a  d1c0         adda.l   d0, a0                              
3a5c  43edea90     lea.l    -$1570(a5), a1                      
3a60  202effd8     move.l   -40(a6), d0                         
3a64  e788         lsl.l    #3, d0                              
3a66  d3c0         adda.l   d0, a1                              
3a68  30280004     move.w   4(a0), d0                           
3a6c  d051         add.w    (a1), d0                            
3a6e  c1fc002e     muls.w   #46, d0                             
3a72  3d40ffb8     move.w   d0, -72(a6)                         
3a76  362effb8     move.w   -72(a6), d3                         
3a7a  48c3         ext.l    d3                                  
3a7c  342effba     move.w   -70(a6), d2                         
3a80  48c2         ext.l    d2                                  
3a82  206efff4     movea.l  -12(a6), a0                         
3a86  322800e0     move.w   224(a0), d1                         
3a8a  48c1         ext.l    d1                                  
3a8c  206efff4     movea.l  -12(a6), a0                         
3a90  302800de     move.w   222(a0), d0                         
3a94  48c0         ext.l    d0                                  
3a96  4eba06c0     jsr      $4158(pc)                           ; pc -> 4158
3a9a  064000b4     addi.w   #180, d0                            
3a9e  48c0         ext.l    d0                                  
3aa0  81fc0168     divs.w   #360, d0                            
3aa4  4840         swap     d0                                  
3aa6  48c0         ext.l    d0                                  
3aa8  2d40fff0     move.l   d0, -16(a6)                         
3aac  4efaff52     jmp      $3a00(pc)                           ; pc -> 3a00
3ab0  4efa039a     jmp      $3e4c(pc)                           ; pc -> 3e4c " <"
3ab4  4aadebbe     tst.l    -$1442(a5)                          
3ab8  6f12         ble.b    $3acc                               
3aba  206efff4     movea.l  -12(a6), a0                         
3abe  0c28000500e8 cmpi.b   #5, 232(a0)                         
3ac4  6706         beq.b    $3acc                               
3ac6  103c0001     move.b   #1, d0                              
3aca  6002         bra.b    $3ace                               
3acc  4200         clr.b    d0                                  
3ace  4a00         tst.b    d0                                  
3ad0  67000350     beq.w    $3e22                               
3ad4  206efff4     movea.l  -12(a6), a0                         
3ad8  102800e8     move.b   232(a0), d0                         
3adc  024000ff     andi.w   #255, d0                            
3ae0  41edec1d     lea.l    -$13e3(a5), a0                      
3ae4  02800000ffff andi.l   #65535, d0                          
3aea  d1c0         adda.l   d0, a0                              
3aec  4a10         tst.b    (a0)                                
3aee  67000254     beq.w    $3d44                               
3af2  206efff4     movea.l  -12(a6), a0                         
3af6  322800e0     move.w   224(a0), d1                         
3afa  48c1         ext.l    d1                                  
3afc  206efff4     movea.l  -12(a6), a0                         
3b00  302800de     move.w   222(a0), d0                         
3b04  48c0         ext.l    d0                                  
3b06  242debc6     move.l   -$143a(a5), d2                      
3b0a  262debca     move.l   -$1436(a5), d3                      
3b0e  4eba0648     jsr      $4158(pc)                           ; pc -> 4158
3b12  48c0         ext.l    d0                                  
3b14  2d40fff0     move.l   d0, -16(a6)                         
3b18  206efff4     movea.l  -12(a6), a0                         
3b1c  102debdc     move.b   -$1424(a5), d0                      
3b20  4880         ext.w    d0                                  
3b22  48c0         ext.l    d0                                  
3b24  222800ee     move.l   238(a0), d1                         
3b28  d280         add.l    d0, d1                              
3b2a  203c00000dac move.l   #3500, d0                           
3b30  4ebac606     jsr      $138(pc)                            ; pc -> 0138
3b34  068100001388 addi.l   #5000, d1                           
3b3a  202dfdb0     move.l   -$250(a5), d0                       
3b3e  4ebac5f8     jsr      $138(pc)                            ; pc -> 0138
3b42  203c00002710 move.l   #10000, d0                          
3b48  4ebac62e     jsr      $178(pc)                            ; pc -> 0178
3b4c  3d41ffbe     move.w   d1, -66(a6)                         
3b50  206efff4     movea.l  -12(a6), a0                         
3b54  322800e0     move.w   224(a0), d1                         
3b58  48c1         ext.l    d1                                  
3b5a  206efff4     movea.l  -12(a6), a0                         
3b5e  302800de     move.w   222(a0), d0                         
3b62  48c0         ext.l    d0                                  
3b64  242debc6     move.l   -$143a(a5), d2                      
3b68  262debca     move.l   -$1436(a5), d3                      
3b6c  4ebaf5be     jsr      $312c(pc)                           ; pc -> 312c
3b70  2d40ffd4     move.l   d0, -44(a6)                         
3b74  122debdc     move.b   -$1424(a5), d1                      
3b78  4881         ext.w    d1                                  
3b7a  c3fc00fa     muls.w   #250, d1                            
3b7e  0681000001f4 addi.l   #500, d1                            
3b84  b280         cmp.l    d0, d1                              
3b86  6f0c         ble.b    $3b94                               
3b88  4aadebc2     tst.l    -$143e(a5)                          
3b8c  6e06         bgt.b    $3b94                               
3b8e  103c0001     move.b   #1, d0                              
3b92  6002         bra.b    $3b96                               
3b94  4200         clr.b    d0                                  
3b96  4a00         tst.b    d0                                  
3b98  670001a6     beq.w    $3d40                               
3b9c  2b7c0000003c move.l   #60, -$143e(a5)                     
3ba4  206efff4     movea.l  -12(a6), a0                         
3ba8  362800e0     move.w   224(a0), d3                         
3bac  48c3         ext.l    d3                                  
3bae  206efff4     movea.l  -12(a6), a0                         
3bb2  342800de     move.w   222(a0), d2                         
3bb6  48c2         ext.l    d2                                  
3bb8  206effa8     movea.l  -88(a6), a0                         
3bbc  32280392     move.w   914(a0), d1                         
3bc0  48c1         ext.l    d1                                  
3bc2  206effa8     movea.l  -88(a6), a0                         
3bc6  30280390     move.w   912(a0), d0                         
3bca  48c0         ext.l    d0                                  
3bcc  4ebaf55e     jsr      $312c(pc)                           ; pc -> 312c
3bd0  2d40ffd0     move.l   d0, -48(a6)                         
3bd4  0cae00000064 cmpi.l   #100, -44(a6)                       
3bdc  6f14         ble.b    $3bf2                               
3bde  206effa8     movea.l  -88(a6), a0                         
3be2  0ca800000bb8 cmpi.l   #3000, 690(a0)                      
3bea  6c06         bge.b    $3bf2                               
3bec  103c0001     move.b   #1, d0                              
3bf0  6002         bra.b    $3bf4                               
3bf2  4200         clr.b    d0                                  
3bf4  4a00         tst.b    d0                                  
3bf6  6700007a     beq.w    $3c72                               
3bfa  42a7         clr.l    -(a7)                               
3bfc  a975         _TickCount                                   ; trap $a975
3bfe  201f         move.l   (a7)+, d0                           
3c00  223c00000003 move.l   #3, d1                              
3c06  c141         exg.l    d0, d1                              
3c08  4ebac56e     jsr      $178(pc)                            ; pc -> 0178
3c0c  4a80         tst.l    d0                                  
3c0e  661c         bne.b    $3c2c                               
3c10  102debdc     move.b   -$1424(a5), d0                      
3c14  4880         ext.w    d0                                  
3c16  c1fc00fa     muls.w   #250, d0                            
3c1a  0680000001f4 addi.l   #500, d0                            
3c20  b0aeffd0     cmp.l    -48(a6), d0                         
3c24  6f06         ble.b    $3c2c                               
3c26  103c0001     move.b   #1, d0                              
3c2a  6002         bra.b    $3c2e                               
3c2c  4200         clr.b    d0                                  
3c2e  4a00         tst.b    d0                                  
3c30  670c         beq.b    $3c3e                               
3c32  4a2debdc     tst.b    -$1424(a5)                          
3c36  6f06         ble.b    $3c3e                               
3c38  103c0001     move.b   #1, d0                              
3c3c  6002         bra.b    $3c40                               
3c3e  4200         clr.b    d0                                  
3c40  4a00         tst.b    d0                                  
3c42  6700002e     beq.w    $3c72                               
3c46  41fac7ec     lea.l    $434(pc), a0                        ; pc -> 0434
3c4a  2008         move.l   a0, d0                              
3c4c  223c00000001 move.l   #1, d1                              
3c52  4ebac616     jsr      $26a(pc)                            ; pc -> 026a
3c56  42a7         clr.l    -(a7)                               
3c58  a975         _TickCount                                   ; trap $a975
3c5a  201f         move.l   (a7)+, d0                           
3c5c  223c0000000c move.l   #12, d1                             
3c62  c141         exg.l    d0, d1                              
3c64  4ebac512     jsr      $178(pc)                            ; pc -> 0178
3c68  2200         move.l   d0, d1                              
3c6a  202effa8     move.l   -88(a6), d0                         
3c6e  4eba09f8     jsr      $4668(pc)                           ; pc -> 4668
3c72  0cae00000064 cmpi.l   #100, -44(a6)                       
3c7a  6c14         bge.b    $3c90                               
3c7c  206effa8     movea.l  -88(a6), a0                         
3c80  0ca8000009c4 cmpi.l   #2500, 690(a0)                      
3c88  6f06         ble.b    $3c90                               
3c8a  103c0001     move.b   #1, d0                              
3c8e  6002         bra.b    $3c92                               
3c90  4200         clr.b    d0                                  
3c92  4a00         tst.b    d0                                  
3c94  670000aa     beq.w    $3d40                               
3c98  206effa8     movea.l  -88(a6), a0                         
3c9c  202debce     move.l   -$1432(a5), d0                      
3ca0  90a802b2     sub.l    690(a0), d0                         
3ca4  223c0000000a move.l   #10, d1                             
3caa  c141         exg.l    d0, d1                              
3cac  4ebac4ca     jsr      $178(pc)                            ; pc -> 0178
3cb0  2001         move.l   d1, d0                              
3cb2  4ebaee7e     jsr      $2b32(pc)                           ; pc -> 2b32
3cb6  2600         move.l   d0, d3                              
3cb8  4280         clr.l    d0                                  
3cba  4281         clr.l    d1                                  
3cbc  242effd0     move.l   -48(a6), d2                         
3cc0  4ebaf46a     jsr      $312c(pc)                           ; pc -> 312c
3cc4  223c0000000a move.l   #10, d1                             
3cca  c141         exg.l    d0, d1                              
3ccc  4ebac4aa     jsr      $178(pc)                            ; pc -> 0178
3cd0  2001         move.l   d1, d0                              
3cd2  2d40ffcc     move.l   d0, -52(a6)                         
3cd6  0cae0000012c cmpi.l   #300, -52(a6)                       
3cde  6c000060     bge.w    $3d40                               
3ce2  41fac646     lea.l    $32a(pc), a0                        ; pc -> 032a
3ce6  2008         move.l   a0, d0                              
3ce8  223c00000001 move.l   #1, d1                              
3cee  4ebac57a     jsr      $26a(pc)                            ; pc -> 026a
3cf2  0cae0000000e cmpi.l   #14, -52(a6)                        
3cfa  6c000044     bge.w    $3d40                               
3cfe  4ebac600     jsr      $300(pc)                            ; pc -> 0300
3d02  4267         clr.w    -(a7)                               
3d04  a861         _Random                                      ; trap $a861
3d06  301f         move.w   (a7)+, d0                           
3d08  223c0000000e move.l   #14, d1                             
3d0e  92aeffcc     sub.l    -52(a6), d1                         
3d12  48c0         ext.l    d0                                  
3d14  4ebac422     jsr      $138(pc)                            ; pc -> 0138
3d18  2001         move.l   d1, d0                              
3d1a  4ebaee16     jsr      $2b32(pc)                           ; pc -> 2b32
3d1e  223c00008001 move.l   #32769, d1                          
3d24  c141         exg.l    d0, d1                              
3d26  4ebac450     jsr      $178(pc)                            ; pc -> 0178
3d2a  2001         move.l   d1, d0                              
3d2c  2d40ffd8     move.l   d0, -40(a6)                         
3d30  4ebac5ce     jsr      $300(pc)                            ; pc -> 0300
3d34  202effa8     move.l   -88(a6), d0                         
3d38  222effd8     move.l   -40(a6), d1                         
3d3c  4eba092a     jsr      $4668(pc)                           ; pc -> 4668
3d40  4efa00dc     jmp      $3e1e(pc)                           ; pc -> 3e1e
3d44  206effa8     movea.l  -88(a6), a0                         
3d48  36280392     move.w   914(a0), d3                         
3d4c  48c3         ext.l    d3                                  
3d4e  206effa8     movea.l  -88(a6), a0                         
3d52  34280390     move.w   912(a0), d2                         
3d56  48c2         ext.l    d2                                  
3d58  206efff4     movea.l  -12(a6), a0                         
3d5c  322800e0     move.w   224(a0), d1                         
3d60  48c1         ext.l    d1                                  
3d62  206efff4     movea.l  -12(a6), a0                         
3d66  302800de     move.w   222(a0), d0                         
3d6a  48c0         ext.l    d0                                  
3d6c  4ebaf3be     jsr      $312c(pc)                           ; pc -> 312c
3d70  0c8000001388 cmpi.l   #5000, d0                           
3d76  6c00007c     bge.w    $3df4                               
3d7a  206effa8     movea.l  -88(a6), a0                         
3d7e  36280392     move.w   914(a0), d3                         
3d82  48c3         ext.l    d3                                  
3d84  206effa8     movea.l  -88(a6), a0                         
3d88  34280390     move.w   912(a0), d2                         
3d8c  48c2         ext.l    d2                                  
3d8e  206efff4     movea.l  -12(a6), a0                         
3d92  322800e0     move.w   224(a0), d1                         
3d96  48c1         ext.l    d1                                  
3d98  206efff4     movea.l  -12(a6), a0                         
3d9c  302800de     move.w   222(a0), d0                         
3da0  48c0         ext.l    d0                                  
3da2  4eba03b4     jsr      $4158(pc)                           ; pc -> 4158
3da6  064000b4     addi.w   #180, d0                            
3daa  48c0         ext.l    d0                                  
3dac  81fc0168     divs.w   #360, d0                            
3db0  4840         swap     d0                                  
3db2  48c0         ext.l    d0                                  
3db4  2d40fff0     move.l   d0, -16(a6)                         
3db8  206efff4     movea.l  -12(a6), a0                         
3dbc  102debdc     move.b   -$1424(a5), d0                      
3dc0  4880         ext.w    d0                                  
3dc2  48c0         ext.l    d0                                  
3dc4  222800ee     move.l   238(a0), d1                         
3dc8  d280         add.l    d0, d1                              
3dca  203c00000dac move.l   #3500, d0                           
3dd0  4ebac366     jsr      $138(pc)                            ; pc -> 0138
3dd4  068100001388 addi.l   #5000, d1                           
3dda  202dfdb0     move.l   -$250(a5), d0                       
3dde  4ebac358     jsr      $138(pc)                            ; pc -> 0138
3de2  203c00002710 move.l   #10000, d0                          
3de8  4ebac38e     jsr      $178(pc)                            ; pc -> 0178
3dec  3d41ffbe     move.w   d1, -66(a6)                         
3df0  4efa002c     jmp      $3e1e(pc)                           ; pc -> 3e1e
3df4  362effc4     move.w   -60(a6), d3                         
3df8  48c3         ext.l    d3                                  
3dfa  342effc6     move.w   -58(a6), d2                         
3dfe  48c2         ext.l    d2                                  
3e00  206efff4     movea.l  -12(a6), a0                         
3e04  322800e0     move.w   224(a0), d1                         
3e08  48c1         ext.l    d1                                  
3e0a  206efff4     movea.l  -12(a6), a0                         
3e0e  302800de     move.w   222(a0), d0                         
3e12  48c0         ext.l    d0                                  
3e14  4eba0342     jsr      $4158(pc)                           ; pc -> 4158
3e18  48c0         ext.l    d0                                  
3e1a  2d40fff0     move.l   d0, -16(a6)                         
3e1e  4efa002c     jmp      $3e4c(pc)                           ; pc -> 3e4c " <"
3e22  362effc4     move.w   -60(a6), d3                         
3e26  48c3         ext.l    d3                                  
3e28  342effc6     move.w   -58(a6), d2                         
3e2c  48c2         ext.l    d2                                  
3e2e  206efff4     movea.l  -12(a6), a0                         
3e32  322800e0     move.w   224(a0), d1                         
3e36  48c1         ext.l    d1                                  
3e38  206efff4     movea.l  -12(a6), a0                         
3e3c  302800de     move.w   222(a0), d0                         
3e40  48c0         ext.l    d0                                  
3e42  4eba0314     jsr      $4158(pc)                           ; pc -> 4158
3e46  48c0         ext.l    d0                                  
3e48  2d40fff0     move.l   d0, -16(a6)                         
3e4c  203c00000064 move.l   #100, d0                            
3e52  222efff0     move.l   -16(a6), d1                         
3e56  4ebac2e0     jsr      $138(pc)                            ; pc -> 0138
3e5a  206efff4     movea.l  -12(a6), a0                         
3e5e  92a800da     sub.l    218(a0), d1                         
3e62  068100008ca0 addi.l   #36000, d1                          
3e68  203c00008ca0 move.l   #36000, d0                          
3e6e  4ebac308     jsr      $178(pc)                            ; pc -> 0178
3e72  2200         move.l   d0, d1                              
3e74  2d41ffe0     move.l   d1, -32(a6)                         
3e78  4aaeffe0     tst.l    -32(a6)                             
3e7c  6700004a     beq.w    $3ec8                               
3e80  0cae00004650 cmpi.l   #18000, -32(a6)                     
3e88  6c000022     bge.w    $3eac                               
3e8c  202dfdb0     move.l   -$250(a5), d0                       
3e90  e388         lsl.l    #1, d0                              
3e92  122dec17     move.b   -$13e9(a5), d1                      
3e96  4881         ext.w    d1                                  
3e98  48c1         ext.l    d1                                  
3e9a  4ebac29c     jsr      $138(pc)                            ; pc -> 0138
3e9e  2001         move.l   d1, d0                              
3ea0  206efff4     movea.l  -12(a6), a0                         
3ea4  d1a800da     add.l    d0, 218(a0)                         
3ea8  4efa001e     jmp      $3ec8(pc)                           ; pc -> 3ec8
3eac  202dfdb0     move.l   -$250(a5), d0                       
3eb0  e388         lsl.l    #1, d0                              
3eb2  122dec17     move.b   -$13e9(a5), d1                      
3eb6  4881         ext.w    d1                                  
3eb8  48c1         ext.l    d1                                  
3eba  4ebac27c     jsr      $138(pc)                            ; pc -> 0138
3ebe  2001         move.l   d1, d0                              
3ec0  206efff4     movea.l  -12(a6), a0                         
3ec4  91a800da     sub.l    d0, 218(a0)                         
3ec8  206efff4     movea.l  -12(a6), a0                         
3ecc  202800da     move.l   218(a0), d0                         
3ed0  068000008ca0 addi.l   #36000, d0                          
3ed6  223c00008ca0 move.l   #36000, d1                          
3edc  c141         exg.l    d0, d1                              
3ede  4ebac298     jsr      $178(pc)                            ; pc -> 0178
3ee2  206efff4     movea.l  -12(a6), a0                         
3ee6  214000da     move.l   d0, 218(a0)                         
3eea  206efff4     movea.l  -12(a6), a0                         
3eee  203c00000064 move.l   #100, d0                            
3ef4  222800da     move.l   218(a0), d1                         
3ef8  4ebac27e     jsr      $178(pc)                            ; pc -> 0178
3efc  2001         move.l   d1, d0                              
3efe  4ebae120     jsr      $2020(pc)                           ; pc -> 2020
3f02  c1eeffbe     muls.w   -66(a6), d0                         
3f06  223c00002710 move.l   #10000, d1                          
3f0c  c141         exg.l    d0, d1                              
3f0e  4ebac268     jsr      $178(pc)                            ; pc -> 0178
3f12  2001         move.l   d1, d0                              
3f14  206efff4     movea.l  -12(a6), a0                         
3f18  d1a800ca     add.l    d0, 202(a0)                         
3f1c  206efff4     movea.l  -12(a6), a0                         
3f20  203c00000064 move.l   #100, d0                            
3f26  222800da     move.l   218(a0), d1                         
3f2a  4ebac24c     jsr      $178(pc)                            ; pc -> 0178
3f2e  06810000005a addi.l   #90, d1                             
3f34  2001         move.l   d1, d0                              
3f36  4ebae0e8     jsr      $2020(pc)                           ; pc -> 2020
3f3a  c1eeffbe     muls.w   -66(a6), d0                         
3f3e  4480         neg.l    d0                                  
3f40  223c00002710 move.l   #10000, d1                          
3f46  c141         exg.l    d0, d1                              
3f48  4ebac22e     jsr      $178(pc)                            ; pc -> 0178
3f4c  2001         move.l   d1, d0                              
3f4e  206efff4     movea.l  -12(a6), a0                         
3f52  d1a800ce     add.l    d0, 206(a0)                         
3f56  206efff4     movea.l  -12(a6), a0                         
3f5a  203c0000000a move.l   #10, d0                             
3f60  222800ca     move.l   202(a0), d1                         
3f64  4ebac212     jsr      $178(pc)                            ; pc -> 0178
3f68  206efff4     movea.l  -12(a6), a0                         
3f6c  314100de     move.w   d1, 222(a0)                         
3f70  206efff4     movea.l  -12(a6), a0                         
3f74  203c0000000a move.l   #10, d0                             
3f7a  222800ce     move.l   206(a0), d1                         
3f7e  4ebac1f8     jsr      $178(pc)                            ; pc -> 0178
3f82  206efff4     movea.l  -12(a6), a0                         
3f86  314100e0     move.w   d1, 224(a0)                         
3f8a  4a2deb70     tst.b    -$1490(a5)                          
3f8e  67000078     beq.w    $4008                               
3f92  0c2d0003ebdc cmpi.b   #3, -$1424(a5)                      
3f98  6d0c         blt.b    $3fa6                               
3f9a  206efff4     movea.l  -12(a6), a0                         
3f9e  0c28000500e8 cmpi.b   #5, 232(a0)                         
3fa4  6606         bne.b    $3fac                               
3fa6  103c0001     move.b   #1, d0                              
3faa  6002         bra.b    $3fae                               
3fac  4200         clr.b    d0                                  
3fae  4a00         tst.b    d0                                  
3fb0  67000052     beq.w    $4004                               
3fb4  2f2deb86     move.l   -$147a(a5), -(a7)                   
3fb8  a873         _SetPort                                     ; trap $a873
3fba  3f3c0009     move.w   #9, -(a7)                           
3fbe  a89c         _PenMode                                     ; trap $a89c
3fc0  206efff4     movea.l  -12(a6), a0                         
3fc4  223c0000038d move.l   #909, d1                            
3fca  202800ce     move.l   206(a0), d0                         
3fce  c141         exg.l    d0, d1                              
3fd0  4ebac1a6     jsr      $178(pc)                            ; pc -> 0178
3fd4  2001         move.l   d1, d0                              
3fd6  206efff4     movea.l  -12(a6), a0                         
3fda  223c0000038d move.l   #909, d1                            
3fe0  242800ca     move.l   202(a0), d2                         
3fe4  c540         exg.l    d2, d0                              
3fe6  c141         exg.l    d0, d1                              
3fe8  4ebac18e     jsr      $178(pc)                            ; pc -> 0178
3fec  2001         move.l   d1, d0                              
3fee  c540         exg.l    d2, d0                              
3ff0  068200000012 addi.l   #18, d2                             
3ff6  c142         exg.l    d0, d2                              
3ff8  2202         move.l   d2, d1                              
3ffa  4eba0630     jsr      $462c(pc)                           ; pc -> 462c
3ffe  3f3c000a     move.w   #10, -(a7)                          
4002  a89c         _PenMode                                     ; trap $a89c
4004  4efa00b8     jmp      $40be(pc)                           ; pc -> 40be
4008  0c2d0006ebdc cmpi.b   #6, -$1424(a5)                      
400e  6d0c         blt.b    $401c                               
4010  206efff4     movea.l  -12(a6), a0                         
4014  0c28000500e8 cmpi.b   #5, 232(a0)                         
401a  6606         bne.b    $4022                               
401c  103c0001     move.b   #1, d0                              
4020  6002         bra.b    $4024                               
4022  4200         clr.b    d0                                  
4024  4a00         tst.b    d0                                  
4026  67000096     beq.w    $40be                               
402a  2f2deb76     move.l   -$148a(a5), -(a7)                   
402e  a873         _SetPort                                     ; trap $a873
4030  206effa8     movea.l  -88(a6), a0                         
4034  203c0000c350 move.l   #50000, d0                          
403a  22280384     move.l   900(a0), d1                         
403e  4ebac138     jsr      $178(pc)                            ; pc -> 0178
4042  2d41ffe8     move.l   d1, -24(a6)                         
4046  206effa8     movea.l  -88(a6), a0                         
404a  203c0000c350 move.l   #50000, d0                          
4050  22280388     move.l   904(a0), d1                         
4054  4ebac122     jsr      $178(pc)                            ; pc -> 0178
4058  2d41ffe4     move.l   d1, -28(a6)                         
405c  3f3c0009     move.w   #9, -(a7)                           
4060  a89c         _PenMode                                     ; trap $a89c
4062  206efff4     movea.l  -12(a6), a0                         
4066  223c0000c350 move.l   #50000, d1                          
406c  202effe4     move.l   -28(a6), d0                         
4070  4ebac0c6     jsr      $138(pc)                            ; pc -> 0138
4074  2001         move.l   d1, d0                              
4076  222800ce     move.l   206(a0), d1                         
407a  9280         sub.l    d0, d1                              
407c  203c000001c7 move.l   #455, d0                            
4082  4ebac0f4     jsr      $178(pc)                            ; pc -> 0178
4086  206efff4     movea.l  -12(a6), a0                         
408a  203c0000c350 move.l   #50000, d0                          
4090  242effe8     move.l   -24(a6), d2                         
4094  c541         exg.l    d2, d1                              
4096  4ebac0a0     jsr      $138(pc)                            ; pc -> 0138
409a  c541         exg.l    d2, d1                              
409c  202800ca     move.l   202(a0), d0                         
40a0  9082         sub.l    d2, d0                              
40a2  243c000001c7 move.l   #455, d2                            
40a8  c541         exg.l    d2, d1                              
40aa  c141         exg.l    d0, d1                              
40ac  4ebac0ca     jsr      $178(pc)                            ; pc -> 0178
40b0  2001         move.l   d1, d0                              
40b2  2202         move.l   d2, d1                              
40b4  4eba0576     jsr      $462c(pc)                           ; pc -> 462c
40b8  3f3c000a     move.w   #10, -(a7)                          
40bc  a89c         _PenMode                                     ; trap $a89c
40be  486effac     pea.l    -84(a6)                             
40c2  302effc6     move.w   -58(a6), d0                         
40c6  044000c8     subi.w   #200, d0                            
40ca  3f00         move.w   d0, -(a7)                           
40cc  302effc4     move.w   -60(a6), d0                         
40d0  044000c8     subi.w   #200, d0                            
40d4  3f00         move.w   d0, -(a7)                           
40d6  302effc6     move.w   -58(a6), d0                         
40da  064000c8     addi.w   #200, d0                            
40de  3f00         move.w   d0, -(a7)                           
40e0  302effc4     move.w   -60(a6), d0                         
40e4  064000c8     addi.w   #200, d0                            
40e8  3f00         move.w   d0, -(a7)                           
40ea  a8a7         _SetRect                                     ; trap $a8a7
40ec  486effb4     pea.l    -76(a6)                             
40f0  206efff4     movea.l  -12(a6), a0                         
40f4  3f2800de     move.w   222(a0), -(a7)                      
40f8  206efff4     movea.l  -12(a6), a0                         
40fc  3f2800e0     move.w   224(a0), -(a7)                      
4100  a880         _SetPt                                       ; trap $a880
4102  4227         clr.b    -(a7)                               
4104  2f2effb4     move.l   -76(a6), -(a7)                      
4108  486effac     pea.l    -84(a6)                             
410c  a8ad         _PtInRect                                    ; trap $a8ad
410e  101f         move.b   (a7)+, d0                           
4110  4a00         tst.b    d0                                  
4112  67000026     beq.w    $413a                               
4116  206efff4     movea.l  -12(a6), a0                         
411a  5210         addq.b   #1, (a0)                            
411c  206efff4     movea.l  -12(a6), a0                         
4120  226efff4     movea.l  -12(a6), a1                         
4124  1010         move.b   (a0), d0                            
4126  b0290020     cmp.b    32(a1), d0                          
412a  6f00000e     ble.w    $413a                               
412e  206efff4     movea.l  -12(a6), a0                         
4132  226efff4     movea.l  -12(a6), a1                         
4136  12a80021     move.b   33(a0), (a1)                        
413a  202efff4     move.l   -12(a6), d0                         
413e  222efff8     move.l   -8(a6), d1                          
4142  4eba0a1e     jsr      $4b62(pc)                           ; pc -> 4b62
4146  572dec17     subq.b   #3, -$13e9(a5)                      
414a  206efff4     movea.l  -12(a6), a0                         
414e  51a800ee     subq.l   #8, 238(a0)                         
4152  4e5e         unlk     a6                                  
4154  588f         addq.l   #4, a7                              
4156  4e75         rts                                          

; ---- CODE1:4158 ----
4158  42a7         clr.l    -(a7)                               
415a  4e56ffe4     link.w   a6, #65508                          
415e  48ee000fffec movem.l  d0-d3, -20(a6)                      
4164  302efff6     move.w   -10(a6), d0                         
4168  906effee     sub.w    -18(a6), d0                         
416c  3d40ffea     move.w   d0, -22(a6)                         
4170  4267         clr.w    -(a7)                               
4172  42a7         clr.l    -(a7)                               
4174  3f2effea     move.w   -22(a6), -(a7)                      
4178  302efffa     move.w   -6(a6), d0                          
417c  906efff2     sub.w    -14(a6), d0                         
4180  3f00         move.w   d0, -(a7)                           
4182  a869         _FixRatio                                    ; trap $a869
4184  201f         move.l   (a7)+, d0                           
4186  2f00         move.l   d0, -(a7)                           
4188  a8c4         _AngleFromSlope                              ; trap $a8c4
418a  301f         move.w   (a7)+, d0                           
418c  3d40ffe8     move.w   d0, -24(a6)                         
4190  4a6effea     tst.w    -22(a6)                             
4194  6e0a         bgt.b    $41a0                               
4196  302effe8     move.w   -24(a6), d0                         
419a  064000b4     addi.w   #180, d0                            
419e  6004         bra.b    $41a4                               
41a0  302effe8     move.w   -24(a6), d0                         
41a4  4e5e         unlk     a6                                  
41a6  588f         addq.l   #4, a7                              
41a8  4e75         rts                                          

; ---- CODE1:41aa ----
41aa  48e77800     movem.l  d1-d4, -(a7)                        
41ae  223c00000000 move.l   #0, d1                              
41b4  2400         move.l   d0, d2                              
41b6  0c8200007fff cmpi.l   #32767, d2                          
41bc  6f06         ble.b    $41c4                               
41be  243c00007fff move.l   #32767, d2                          
41c4  2601         move.l   d1, d3                              
41c6  d682         add.l    d2, d3                              
41c8  e28b         lsr.l    #1, d3                              
41ca  2803         move.l   d3, d4                              
41cc  c9c4         muls.w   d4, d4                              
41ce  b084         cmp.l    d4, d0                              
41d0  6c06         bge.b    $41d8                               
41d2  2403         move.l   d3, d2                              
41d4  5382         subq.l   #1, d2                              
41d6  60ec         bra.b    $41c4                               
41d8  2803         move.l   d3, d4                              
41da  5284         addq.l   #1, d4                              
41dc  c9c4         muls.w   d4, d4                              
41de  b084         cmp.l    d4, d0                              
41e0  6d08         blt.b    $41ea                               
41e2  2203         move.l   d3, d1                              
41e4  5281         addq.l   #1, d1                              
41e6  4efaffdc     jmp      $41c4(pc)                           ; pc -> 41c4
41ea  2003         move.l   d3, d0                              
41ec  4cdf001e     movem.l  (a7)+, d1-d4                        
41f0  4e75         rts                                          

; ---- CODE1:41f2 ----
41f2  42a7         clr.l    -(a7)                               
41f4  4e56ffcc     link.w   a6, #65484                          
41f8  48ee0007fff0 movem.l  d0-d2, -16(a6)                      
41fe  206efff0     movea.l  -16(a6), a0                         
4202  0c28000500e8 cmpi.b   #5, 232(a0)                         
4208  6700041c     beq.w    $4626                               
420c  206efff0     movea.l  -16(a6), a0                         
4210  362800e0     move.w   224(a0), d3                         
4214  48c3         ext.l    d3                                  
4216  206efff0     movea.l  -16(a6), a0                         
421a  342800de     move.w   222(a0), d2                         
421e  48c2         ext.l    d2                                  
4220  206efff8     movea.l  -8(a6), a0                          
4224  322806a8     move.w   1704(a0), d1                        
4228  48c1         ext.l    d1                                  
422a  206efff8     movea.l  -8(a6), a0                          
422e  302806a6     move.w   1702(a0), d0                        
4232  48c0         ext.l    d0                                  
4234  4ebaeef6     jsr      $312c(pc)                           ; pc -> 312c
4238  2d40ffcc     move.l   d0, -52(a6)                         
423c  0cae000007d0 cmpi.l   #2000, -52(a6)                      
4244  6c10         bge.b    $4256                               
4246  206efff8     movea.l  -8(a6), a0                          
424a  4a2805e7     tst.b    1511(a0)                            
424e  6f06         ble.b    $4256                               
4250  103c0001     move.b   #1, d0                              
4254  6002         bra.b    $4258                               
4256  4200         clr.b    d0                                  
4258  4a00         tst.b    d0                                  
425a  67000072     beq.w    $42ce                               
425e  206efff8     movea.l  -8(a6), a0                          
4262  302806a6     move.w   1702(a0), d0                        
4266  48c0         ext.l    d0                                  
4268  2b40ebc6     move.l   d0, -$143a(a5)                      
426c  206efff8     movea.l  -8(a6), a0                          
4270  302806a8     move.w   1704(a0), d0                        
4274  48c0         ext.l    d0                                  
4276  2b40ebca     move.l   d0, -$1436(a5)                      
427a  2b7c00004650 move.l   #18000, -$1442(a5)                  
4282  2b7c00000001 move.l   #1, -$13fe(a5)                      
428a  42adebce     clr.l    -$1432(a5)                          
428e  0cae000000c8 cmpi.l   #200, -52(a6)                       
4296  6c000032     bge.w    $42ca                               
429a  206efff8     movea.l  -8(a6), a0                          
429e  422805e7     clr.b    1511(a0)                            
42a2  2f2dea1c     move.l   -$15e4(a5), -(a7)                   
42a6  3f3c0005     move.w   #5, -(a7)                           
42aa  a93a         _DisableItem                                 ; trap $a93a
42ac  42adec02     clr.l    -$13fe(a5)                          
42b0  42adebbe     clr.l    -$1442(a5)                          
42b4  41fa1e14     lea.l    $60ca(pc), a0                       ; pc -> 60ca "MAYDAY... MAYDAY... SUBTENDER UNDER HEAVY ATTACK"
42b8  2008         move.l   a0, d0                              
42ba  223c000000ff move.l   #255, d1                            
42c0  4ead03b2     jsr      $3b2(a5)                            ; -> CODE9:0346 (jt 114)
42c4  486d03b2     pea.l    $3b2(a5)                            
42c8  a9f1         _UnloadSeg                                   ; trap $a9f1
42ca  4efa035a     jmp      $4626(pc)                           ; pc -> 4626
42ce  206efff0     movea.l  -16(a6), a0                         
42d2  362800e0     move.w   224(a0), d3                         
42d6  48c3         ext.l    d3                                  
42d8  206efff0     movea.l  -16(a6), a0                         
42dc  342800de     move.w   222(a0), d2                         
42e0  48c2         ext.l    d2                                  
42e2  206efff4     movea.l  -12(a6), a0                         
42e6  32280392     move.w   914(a0), d1                         
42ea  48c1         ext.l    d1                                  
42ec  206efff4     movea.l  -12(a6), a0                         
42f0  30280390     move.w   912(a0), d0                         
42f4  48c0         ext.l    d0                                  
42f6  4ebaee34     jsr      $312c(pc)                           ; pc -> 312c
42fa  2d40ffcc     move.l   d0, -52(a6)                         
42fe  206efff4     movea.l  -12(a6), a0                         
4302  263c0000000a move.l   #10, d3                             
4308  202802b2     move.l   690(a0), d0                         
430c  c741         exg.l    d3, d1                              
430e  c141         exg.l    d0, d1                              
4310  4ebabe66     jsr      $178(pc)                            ; pc -> 0178
4314  2001         move.l   d1, d0                              
4316  2203         move.l   d3, d1                              
4318  2f00         move.l   d0, -(a7)                           
431a  4280         clr.l    d0                                  
431c  4281         clr.l    d1                                  
431e  242effcc     move.l   -52(a6), d2                         
4322  261f         move.l   (a7)+, d3                           
4324  4ebaee06     jsr      $312c(pc)                           ; pc -> 312c
4328  2d40ffd0     move.l   d0, -48(a6)                         
432c  0cae00001194 cmpi.l   #4500, -48(a6)                      
4334  6e0002f0     bgt.w    $4626                               
4338  206efff4     movea.l  -12(a6), a0                         
433c  102803b4     move.b   948(a0), d0                         
4340  4efa0026     jmp      $4368(pc)                           ; pc -> 4368
4344  2d7c00000002 move.l   #2, -28(a6)                         
434c  4efa002c     jmp      $437a(pc)                           ; pc -> 437a
4350  2d7c00000001 move.l   #1, -28(a6)                         
4358  4efa0020     jmp      $437a(pc)                           ; pc -> 437a
435c  42aeffe4     clr.l    -28(a6)                             
4360  4efa0018     jmp      $437a(pc)                           ; pc -> 437a
4364  4efa0014     jmp      $437a(pc)                           ; pc -> 437a
4368  0c000002     cmpi.b   #2, d0                              
436c  67d6         beq.b    $4344                               
436e  0c000000     cmpi.b   #0, d0                              
4372  67dc         beq.b    $4350                               
4374  0c000001     cmpi.b   #1, d0                              
4378  67e2         beq.b    $435c                               
437a  206efff4     movea.l  -12(a6), a0                         
437e  1028031e     move.b   798(a0), d0                         
4382  4880         ext.w    d0                                  
4384  48c0         ext.l    d0                                  
4386  4ebae7aa     jsr      $2b32(pc)                           ; pc -> 2b32
438a  222effe4     move.l   -28(a6), d1                         
438e  4ebabda8     jsr      $138(pc)                            ; pc -> 0138
4392  2001         move.l   d1, d0                              
4394  223c0000003e move.l   #62, d1                             
439a  4ebabd9c     jsr      $138(pc)                            ; pc -> 0138
439e  2001         move.l   d1, d0                              
43a0  2d40ffe0     move.l   d0, -32(a6)                         
43a4  4267         clr.w    -(a7)                               
43a6  a861         _Random                                      ; trap $a861
43a8  301f         move.w   (a7)+, d0                           
43aa  06408000     addi.w   #32768, d0                          
43ae  48c0         ext.l    d0                                  
43b0  81fc0065     divs.w   #101, d0                            
43b4  4840         swap     d0                                  
43b6  48c0         ext.l    d0                                  
43b8  2d40ffdc     move.l   d0, -36(a6)                         
43bc  102debdc     move.b   -$1424(a5), d0                      
43c0  4880         ext.w    d0                                  
43c2  c1fc0014     muls.w   #20, d0                             
43c6  d0aeffe0     add.l    -32(a6), d0                         
43ca  d0aeffdc     add.l    -36(a6), d0                         
43ce  223c00001194 move.l   #4500, d1                           
43d4  4ebabd62     jsr      $138(pc)                            ; pc -> 0138
43d8  2001         move.l   d1, d0                              
43da  222effd0     move.l   -48(a6), d1                         
43de  c141         exg.l    d0, d1                              
43e0  4ebabd96     jsr      $178(pc)                            ; pc -> 0178
43e4  2001         move.l   d1, d0                              
43e6  2d40ffd4     move.l   d0, -44(a6)                         
43ea  0cae0000030c cmpi.l   #780, -44(a6)                       
43f2  6d0000a4     blt.w    $4498                               
43f6  0c2d00ffebda cmpi.b   #255, -$1426(a5)                    
43fc  66000044     bne.w    $4442                               
4400  2f2dea14     move.l   -$15ec(a5), -(a7)                   
4404  3f3c0001     move.w   #1, -(a7)                           
4408  a93a         _DisableItem                                 ; trap $a93a
440a  1b7c0001ebdb move.b   #1, -$1425(a5)                      
4410  422debd6     clr.b    -$142a(a5)                          
4414  2f2dea1c     move.l   -$15e4(a5), -(a7)                   
4418  3f3c0001     move.w   #1, -(a7)                           
441c  4227         clr.b    -(a7)                               
441e  a945         _CheckItem                                   ; trap $a945
4420  2f2dea1c     move.l   -$15e4(a5), -(a7)                   
4424  3f3c0001     move.w   #1, -(a7)                           
4428  a93a         _DisableItem                                 ; trap $a93a
442a  2f2dea18     move.l   -$15e8(a5), -(a7)                   
442e  3f3c0001     move.w   #1, -(a7)                           
4432  a93a         _DisableItem                                 ; trap $a93a
4434  2f2dea18     move.l   -$15e8(a5), -(a7)                   
4438  3f3c000f     move.w   #15, -(a7)                          
443c  a93a         _DisableItem                                 ; trap $a93a
443e  422debda     clr.b    -$1426(a5)                          
4442  2b7c00004650 move.l   #18000, -$1442(a5)                  
444a  206efff4     movea.l  -12(a6), a0                         
444e  30280390     move.w   912(a0), d0                         
4452  48c0         ext.l    d0                                  
4454  2b40ebc6     move.l   d0, -$143a(a5)                      
4458  206efff4     movea.l  -12(a6), a0                         
445c  30280392     move.w   914(a0), d0                         
4460  48c0         ext.l    d0                                  
4462  2b40ebca     move.l   d0, -$1436(a5)                      
4466  42adec02     clr.l    -$13fe(a5)                          
446a  206efff4     movea.l  -12(a6), a0                         
446e  2b6802b2ebce move.l   690(a0), -$1432(a5)                 
4474  4aadebba     tst.l    -$1446(a5)                          
4478  6e00001a     bgt.w    $4494                               
447c  41fabe6a     lea.l    $2e8(pc), a0                        ; pc -> 02e8
4480  2008         move.l   a0, d0                              
4482  223c00000001 move.l   #1, d1                              
4488  4ebabde0     jsr      $26a(pc)                            ; pc -> 026a
448c  2b7c000000f0 move.l   #240, -$1446(a5)                    
4494  4efa0190     jmp      $4626(pc)                           ; pc -> 4626
4498  0cae000009c4 cmpi.l   #2500, -52(a6)                      
44a0  6e14         bgt.b    $44b6                               
44a2  206efff4     movea.l  -12(a6), a0                         
44a6  0ca800001194 cmpi.l   #4500, 690(a0)                      
44ae  6c06         bge.b    $44b6                               
44b0  103c0001     move.b   #1, d0                              
44b4  6002         bra.b    $44b8                               
44b6  4200         clr.b    d0                                  
44b8  4a00         tst.b    d0                                  
44ba  6700016a     beq.w    $4626                               
44be  42aeffd8     clr.l    -40(a6)                             
44c2  206efff4     movea.l  -12(a6), a0                         
44c6  0ca8000007d0 cmpi.l   #2000, 690(a0)                      
44ce  6f14         ble.b    $44e4                               
44d0  226efff4     movea.l  -12(a6), a1                         
44d4  0ca900001388 cmpi.l   #5000, 690(a1)                      
44dc  6e06         bgt.b    $44e4                               
44de  103c0001     move.b   #1, d0                              
44e2  6002         bra.b    $44e6                               
44e4  4200         clr.b    d0                                  
44e6  4a00         tst.b    d0                                  
44e8  6708         beq.b    $44f2                               
44ea  246efff4     movea.l  -12(a6), a2                         
44ee  4a2a031c     tst.b    796(a2)                             
44f2  6700000a     beq.w    $44fe                               
44f6  2d7c000000c8 move.l   #200, -40(a6)                       
44fe  206efff4     movea.l  -12(a6), a0                         
4502  0ca8000007d0 cmpi.l   #2000, 690(a0)                      
450a  6e000028     bgt.w    $4534                               
450e  206efff4     movea.l  -12(a6), a0                         
4512  203c000007d0 move.l   #2000, d0                           
4518  90a802b2     sub.l    690(a0), d0                         
451c  223c00000007 move.l   #7, d1                              
4522  c141         exg.l    d0, d1                              
4524  4ebabc52     jsr      $178(pc)                            ; pc -> 0178
4528  2001         move.l   d1, d0                              
452a  0680000000c8 addi.l   #200, d0                            
4530  2d40ffd8     move.l   d0, -40(a6)                         
4534  206efff4     movea.l  -12(a6), a0                         
4538  203c0000001c move.l   #28, d0                             
453e  222802d8     move.l   728(a0), d1                         
4542  4ebabc34     jsr      $178(pc)                            ; pc -> 0178
4546  2d41ffe8     move.l   d1, -24(a6)                         
454a  4267         clr.w    -(a7)                               
454c  a861         _Random                                      ; trap $a861
454e  301f         move.w   (a7)+, d0                           
4550  06408000     addi.w   #32768, d0                          
4554  48c0         ext.l    d0                                  
4556  81fc0097     divs.w   #151, d0                            
455a  4840         swap     d0                                  
455c  48c0         ext.l    d0                                  
455e  2d40ffdc     move.l   d0, -36(a6)                         
4562  102debdc     move.b   -$1424(a5), d0                      
4566  4880         ext.w    d0                                  
4568  c1fc0014     muls.w   #20, d0                             
456c  d0aeffd8     add.l    -40(a6), d0                         
4570  d0aeffe8     add.l    -24(a6), d0                         
4574  d0aeffdc     add.l    -36(a6), d0                         
4578  223c000009c4 move.l   #2500, d1                           
457e  4ebabbb8     jsr      $138(pc)                            ; pc -> 0138
4582  2001         move.l   d1, d0                              
4584  222effcc     move.l   -52(a6), d1                         
4588  c141         exg.l    d0, d1                              
458a  4ebabbec     jsr      $178(pc)                            ; pc -> 0178
458e  2001         move.l   d1, d0                              
4590  2d40ffd4     move.l   d0, -44(a6)                         
4594  4a2debd8     tst.b    -$1428(a5)                          
4598  6600000c     bne.w    $45a6                               
459c  202effd4     move.l   -44(a6), d0                         
45a0  e280         asr.l    #1, d0                              
45a2  2d40ffd4     move.l   d0, -44(a6)                         
45a6  0cae00000384 cmpi.l   #900, -44(a6)                       
45ae  6d000076     blt.w    $4626                               
45b2  2b7c00004650 move.l   #18000, -$1442(a5)                  
45ba  206efff4     movea.l  -12(a6), a0                         
45be  30280390     move.w   912(a0), d0                         
45c2  48c0         ext.l    d0                                  
45c4  2b40ebc6     move.l   d0, -$143a(a5)                      
45c8  206efff4     movea.l  -12(a6), a0                         
45cc  30280392     move.w   914(a0), d0                         
45d0  48c0         ext.l    d0                                  
45d2  2b40ebca     move.l   d0, -$1436(a5)                      
45d6  42adec02     clr.l    -$13fe(a5)                          
45da  206efff4     movea.l  -12(a6), a0                         
45de  2b6802b2ebce move.l   690(a0), -$1432(a5)                 
45e4  2f2dea14     move.l   -$15ec(a5), -(a7)                   
45e8  3f3c0001     move.w   #1, -(a7)                           
45ec  a93a         _DisableItem                                 ; trap $a93a
45ee  1b7c0001ebdb move.b   #1, -$1425(a5)                      
45f4  422debd6     clr.b    -$142a(a5)                          
45f8  2f2dea1c     move.l   -$15e4(a5), -(a7)                   
45fc  3f3c0001     move.w   #1, -(a7)                           
4600  4227         clr.b    -(a7)                               
4602  a945         _CheckItem                                   ; trap $a945
4604  2f2dea1c     move.l   -$15e4(a5), -(a7)                   
4608  3f3c0001     move.w   #1, -(a7)                           
460c  a93a         _DisableItem                                 ; trap $a93a
460e  2f2dea18     move.l   -$15e8(a5), -(a7)                   
4612  3f3c0001     move.w   #1, -(a7)                           
4616  a93a         _DisableItem                                 ; trap $a93a
4618  2f2dea18     move.l   -$15e8(a5), -(a7)                   
461c  3f3c000f     move.w   #15, -(a7)                          
4620  a93a         _DisableItem                                 ; trap $a93a
4622  422debda     clr.b    -$1426(a5)                          
4626  4e5e         unlk     a6                                  
4628  588f         addq.l   #4, a7                              
462a  4e75         rts                                          

; ---- CODE1:462c ----
462c  42a7         clr.l    -(a7)                               
462e  4e56fff4     link.w   a6, #65524                          
4632  48ee0003fff4 movem.l  d0-d1, -12(a6)                      
4638  3f2efff6     move.w   -10(a6), -(a7)                      
463c  3f2efffa     move.w   -6(a6), -(a7)                       
4640  a893         _MoveTo                                      ; trap $a893
4642  3f2efff6     move.w   -10(a6), -(a7)                      
4646  3f2efffa     move.w   -6(a6), -(a7)                       
464a  a891         _LineTo                                      ; trap $a891
464c  4e5e         unlk     a6                                  
464e  588f         addq.l   #4, a7                              
4650  4e75         rts                                          

; ---- CODE1:4652 ----
4652  48e78008     movem.l  d0/a4, -(a7)                        
4656  2840         movea.l  d0, a4                              
4658  101c         move.b   (a4)+, d0                           
465a  6706         beq.b    $4662                               
465c  3f00         move.w   d0, -(a7)                           
465e  a883         _DrawChar                                    ; trap $a883
4660  60f6         bra.b    $4658                               
4662  4cdf1001     movem.l  (a7)+, d0/a4                        
4666  4e75         rts                                          

; ---- CODE1:4668 ----
4668  42a7         clr.l    -(a7)                               
466a  4e56fff0     link.w   a6, #65520                          
466e  48ee0003fff4 movem.l  d0-d1, -12(a6)                      
4674  41edebe0     lea.l    -$1420(a5), a0                      
4678  d1eefff8     adda.l   -8(a6), a0                          
467c  4a10         tst.b    (a0)                                
467e  66000194     bne.w    $4814                               
4682  41fa0b1a     lea.l    $519e(pc), a0                       ; pc -> 519e
4686  2008         move.l   a0, d0                              
4688  223c00000001 move.l   #1, d1                              
468e  4ebabbda     jsr      $26a(pc)                            ; pc -> 026a
4692  41edebe0     lea.l    -$1420(a5), a0                      
4696  d1eefff8     adda.l   -8(a6), a0                          
469a  10bc00ff     move.b   #255, (a0)                          
469e  202efff8     move.l   -8(a6), d0                          
46a2  5280         addq.l   #1, d0                              
46a4  d1adeb92     add.l    d0, -$146e(a5)                      
46a8  0cad00000032 cmpi.l   #50, -$146e(a5)                     
46b0  6f000006     ble.w    $46b8                               
46b4  422debdf     clr.b    -$1421(a5)                          
46b8  202efff8     move.l   -8(a6), d0                          
46bc  4efa00be     jmp      $477c(pc)                           ; pc -> 477c
46c0  206efff4     movea.l  -12(a6), a0                         
46c4  4228031c     clr.b    796(a0)                             
46c8  2f2deb7e     move.l   -$1482(a5), -(a7)                   
46cc  a873         _SetPort                                     ; trap $a873
46ce  486dea20     pea.l    -$15e0(a5)                          
46d2  486deb28     pea.l    -$14d8(a5)                          
46d6  a8a5         _FillRect                                    ; trap $a8a5
46d8  4efa012e     jmp      $4808(pc)                           ; pc -> 4808
46dc  4efa012a     jmp      $4808(pc)                           ; pc -> 4808
46e0  4efa0126     jmp      $4808(pc)                           ; pc -> 4808
46e4  4efa0122     jmp      $4808(pc)                           ; pc -> 4808
46e8  4efa011e     jmp      $4808(pc)                           ; pc -> 4808
46ec  4efa011a     jmp      $4808(pc)                           ; pc -> 4808
46f0  206efff4     movea.l  -12(a6), a0                         
46f4  422800df     clr.b    223(a0)                             
46f8  4efa010e     jmp      $4808(pc)                           ; pc -> 4808
46fc  4efa010a     jmp      $4808(pc)                           ; pc -> 4808
4700  4efa0106     jmp      $4808(pc)                           ; pc -> 4808
4704  206efff4     movea.l  -12(a6), a0                         
4708  422800de     clr.b    222(a0)                             
470c  4efa00fa     jmp      $4808(pc)                           ; pc -> 4808
4710  2f2dea1c     move.l   -$15e4(a5), -(a7)                   
4714  3f3c0005     move.w   #5, -(a7)                           
4718  a93a         _DisableItem                                 ; trap $a93a
471a  4efa00ec     jmp      $4808(pc)                           ; pc -> 4808
471e  4efa00e8     jmp      $4808(pc)                           ; pc -> 4808
4722  206efff4     movea.l  -12(a6), a0                         
4726  4a2803b4     tst.b    948(a0)                             
472a  6600001c     bne.w    $4748                               
472e  206efff4     movea.l  -12(a6), a0                         
4732  117c000103b4 move.b   #1, 948(a0)                         
4738  206efff4     movea.l  -12(a6), a0                         
473c  d1fc00000394 adda.l   #916, a0                            
4742  2008         move.l   a0, d0                              
4744  4ebad7fc     jsr      $1f42(pc)                           ; pc -> 1f42
4748  4efa00be     jmp      $4808(pc)                           ; pc -> 4808
474c  206efff4     movea.l  -12(a6), a0                         
4750  0c28000203b4 cmpi.b   #2, 948(a0)                         
4756  6600001c     bne.w    $4774                               
475a  206efff4     movea.l  -12(a6), a0                         
475e  117c000103b4 move.b   #1, 948(a0)                         
4764  206efff4     movea.l  -12(a6), a0                         
4768  d1fc00000394 adda.l   #916, a0                            
476e  2008         move.l   a0, d0                              
4770  4ebad7d0     jsr      $1f42(pc)                           ; pc -> 1f42
4774  4efa0092     jmp      $4808(pc)                           ; pc -> 4808
4778  4efa008e     jmp      $4808(pc)                           ; pc -> 4808
477c  0c8000000000 cmpi.l   #0, d0                              
4782  6700ff3c     beq.w    $46c0                               
4786  0c8000000001 cmpi.l   #1, d0                              
478c  6700ff4e     beq.w    $46dc                               
4790  0c8000000002 cmpi.l   #2, d0                              
4796  6700ff48     beq.w    $46e0                               
479a  0c8000000003 cmpi.l   #3, d0                              
47a0  6700ff42     beq.w    $46e4                               
47a4  0c8000000004 cmpi.l   #4, d0                              
47aa  6700ff3c     beq.w    $46e8                               
47ae  0c8000000005 cmpi.l   #5, d0                              
47b4  6700ff36     beq.w    $46ec                               
47b8  0c8000000006 cmpi.l   #6, d0                              
47be  6700ff30     beq.w    $46f0                               
47c2  0c800000000d cmpi.l   #13, d0                             
47c8  6700ff32     beq.w    $46fc                               
47cc  0c800000000c cmpi.l   #12, d0                             
47d2  6700ff2c     beq.w    $4700                               
47d6  0c8000000007 cmpi.l   #7, d0                              
47dc  6700ff26     beq.w    $4704                               
47e0  0c8000000008 cmpi.l   #8, d0                              
47e6  6700ff28     beq.w    $4710                               
47ea  0c8000000009 cmpi.l   #9, d0                              
47f0  6700ff2c     beq.w    $471e                               
47f4  0c800000000a cmpi.l   #10, d0                             
47fa  6700ff26     beq.w    $4722                               
47fe  0c800000000b cmpi.l   #11, d0                             
4804  6700ff46     beq.w    $474c                               
4808  202efff4     move.l   -12(a6), d0                         
480c  222efff8     move.l   -8(a6), d1                          
4810  4eba0008     jsr      $481a(pc)                           ; pc -> 481a
4814  4e5e         unlk     a6                                  
4816  588f         addq.l   #4, a7                              
4818  4e75         rts                                          

; ---- CODE1:481a ----
481a  42a7         clr.l    -(a7)                               
481c  4e56ffe2     link.w   a6, #65506                          
4820  48ee0003fff4 movem.l  d0-d1, -12(a6)                      
4826  422effe2     clr.b    -30(a6)                             
482a  202efff8     move.l   -8(a6), d0                          
482e  4efa0200     jmp      $4a30(pc)                           ; pc -> 4a30
4832  486effec     pea.l    -20(a6)                             
4836  3f3c0011     move.w   #17, -(a7)                          
483a  3f3c003f     move.w   #63, -(a7)                          
483e  3f3c0017     move.w   #23, -(a7)                          
4842  3f3c0045     move.w   #69, -(a7)                          
4846  a8a7         _SetRect                                     ; trap $a8a7
4848  4efa0272     jmp      $4abc(pc)                           ; pc -> 4abc
484c  486effec     pea.l    -20(a6)                             
4850  3f3c0011     move.w   #17, -(a7)                          
4854  3f3c0057     move.w   #87, -(a7)                          
4858  3f3c0017     move.w   #23, -(a7)                          
485c  3f3c005d     move.w   #93, -(a7)                          
4860  a8a7         _SetRect                                     ; trap $a8a7
4862  4efa0258     jmp      $4abc(pc)                           ; pc -> 4abc
4866  486effec     pea.l    -20(a6)                             
486a  3f3c0073     move.w   #115, -(a7)                         
486e  3f3c003f     move.w   #63, -(a7)                          
4872  3f3c0079     move.w   #121, -(a7)                         
4876  3f3c0045     move.w   #69, -(a7)                          
487a  a8a7         _SetRect                                     ; trap $a8a7
487c  4efa023e     jmp      $4abc(pc)                           ; pc -> 4abc
4880  486effec     pea.l    -20(a6)                             
4884  3f3c0011     move.w   #17, -(a7)                          
4888  3f3c0033     move.w   #51, -(a7)                          
488c  3f3c0017     move.w   #23, -(a7)                          
4890  3f3c0039     move.w   #57, -(a7)                          
4894  a8a7         _SetRect                                     ; trap $a8a7
4896  4a2debe3     tst.b    -$141d(a5)                          
489a  67000030     beq.w    $48cc                               
489e  486effe4     pea.l    -28(a6)                             
48a2  3f3c0054     move.w   #84, -(a7)                          
48a6  3f3c0010     move.w   #16, -(a7)                          
48aa  3f3c0094     move.w   #148, -(a7)                         
48ae  3f3c0050     move.w   #80, -(a7)                          
48b2  a8a7         _SetRect                                     ; trap $a8a7
48b4  2f2deb82     move.l   -$147e(a5), -(a7)                   
48b8  a873         _SetPort                                     ; trap $a873
48ba  42a7         clr.l    -(a7)                               
48bc  3f3c0457     move.w   #1111, -(a7)                        
48c0  a9bc         _GetPicture                                  ; trap $a9bc
48c2  205f         movea.l  (a7)+, a0                           
48c4  2f08         move.l   a0, -(a7)                           
48c6  486effe4     pea.l    -28(a6)                             
48ca  a8f6         _DrawPicture                                 ; trap $a8f6
48cc  4efa01ee     jmp      $4abc(pc)                           ; pc -> 4abc
48d0  486effec     pea.l    -20(a6)                             
48d4  3f3c0011     move.w   #17, -(a7)                          
48d8  3f3c0033     move.w   #51, -(a7)                          
48dc  3f3c0017     move.w   #23, -(a7)                          
48e0  3f3c0039     move.w   #57, -(a7)                          
48e4  a8a7         _SetRect                                     ; trap $a8a7
48e6  4a2debe4     tst.b    -$141c(a5)                          
48ea  67000030     beq.w    $491c                               
48ee  486effe4     pea.l    -28(a6)                             
48f2  3f3c000b     move.w   #11, -(a7)                          
48f6  3f3c0010     move.w   #16, -(a7)                          
48fa  3f3c004b     move.w   #75, -(a7)                          
48fe  3f3c0050     move.w   #80, -(a7)                          
4902  a8a7         _SetRect                                     ; trap $a8a7
4904  2f2deb82     move.l   -$147e(a5), -(a7)                   
4908  a873         _SetPort                                     ; trap $a873
490a  42a7         clr.l    -(a7)                               
490c  3f3c0457     move.w   #1111, -(a7)                        
4910  a9bc         _GetPicture                                  ; trap $a9bc
4912  205f         movea.l  (a7)+, a0                           
4914  2f08         move.l   a0, -(a7)                           
4916  486effe4     pea.l    -28(a6)                             
491a  a8f6         _DrawPicture                                 ; trap $a8f6
491c  4efa019e     jmp      $4abc(pc)                           ; pc -> 4abc
4920  486effec     pea.l    -20(a6)                             
4924  3f3c0011     move.w   #17, -(a7)                          
4928  3f3c0033     move.w   #51, -(a7)                          
492c  3f3c0017     move.w   #23, -(a7)                          
4930  3f3c0039     move.w   #57, -(a7)                          
4934  a8a7         _SetRect                                     ; trap $a8a7
4936  4a2debe5     tst.b    -$141b(a5)                          
493a  67000030     beq.w    $496c                               
493e  486effe4     pea.l    -28(a6)                             
4942  3f3c009d     move.w   #157, -(a7)                         
4946  3f3c0010     move.w   #16, -(a7)                          
494a  3f3c00dd     move.w   #221, -(a7)                         
494e  3f3c0050     move.w   #80, -(a7)                          
4952  a8a7         _SetRect                                     ; trap $a8a7
4954  2f2deb82     move.l   -$147e(a5), -(a7)                   
4958  a873         _SetPort                                     ; trap $a873
495a  42a7         clr.l    -(a7)                               
495c  3f3c0457     move.w   #1111, -(a7)                        
4960  a9bc         _GetPicture                                  ; trap $a9bc
4962  205f         movea.l  (a7)+, a0                           
4964  2f08         move.l   a0, -(a7)                           
4966  486effe4     pea.l    -28(a6)                             
496a  a8f6         _DrawPicture                                 ; trap $a8f6
496c  4efa014e     jmp      $4abc(pc)                           ; pc -> 4abc
4970  1d7c00ffffe2 move.b   #255, -30(a6)                       
4976  486effec     pea.l    -20(a6)                             
497a  3f3c0011     move.w   #17, -(a7)                          
497e  3f3c0033     move.w   #51, -(a7)                          
4982  3f3c0017     move.w   #23, -(a7)                          
4986  3f3c0039     move.w   #57, -(a7)                          
498a  a8a7         _SetRect                                     ; trap $a8a7
498c  4efa012e     jmp      $4abc(pc)                           ; pc -> 4abc
4990  486effec     pea.l    -20(a6)                             
4994  3f3c0073     move.w   #115, -(a7)                         
4998  3f3c0063     move.w   #99, -(a7)                          
499c  3f3c0079     move.w   #121, -(a7)                         
49a0  3f3c0069     move.w   #105, -(a7)                         
49a4  a8a7         _SetRect                                     ; trap $a8a7
49a6  4efa0114     jmp      $4abc(pc)                           ; pc -> 4abc
49aa  486effec     pea.l    -20(a6)                             
49ae  3f3c0011     move.w   #17, -(a7)                          
49b2  3f3c0063     move.w   #99, -(a7)                          
49b6  3f3c0017     move.w   #23, -(a7)                          
49ba  3f3c0069     move.w   #105, -(a7)                         
49be  a8a7         _SetRect                                     ; trap $a8a7
49c0  4efa00fa     jmp      $4abc(pc)                           ; pc -> 4abc
49c4  486effec     pea.l    -20(a6)                             
49c8  3f3c0073     move.w   #115, -(a7)                         
49cc  3f3c0057     move.w   #87, -(a7)                          
49d0  3f3c0079     move.w   #121, -(a7)                         
49d4  3f3c005d     move.w   #93, -(a7)                          
49d8  a8a7         _SetRect                                     ; trap $a8a7
49da  4efa00e0     jmp      $4abc(pc)                           ; pc -> 4abc
49de  486effec     pea.l    -20(a6)                             
49e2  3f3c0011     move.w   #17, -(a7)                          
49e6  3f3c004b     move.w   #75, -(a7)                          
49ea  3f3c0017     move.w   #23, -(a7)                          
49ee  3f3c0051     move.w   #81, -(a7)                          
49f2  a8a7         _SetRect                                     ; trap $a8a7
49f4  4efa00c6     jmp      $4abc(pc)                           ; pc -> 4abc
49f8  486effec     pea.l    -20(a6)                             
49fc  3f3c0073     move.w   #115, -(a7)                         
4a00  3f3c004b     move.w   #75, -(a7)                          
4a04  3f3c0079     move.w   #121, -(a7)                         
4a08  3f3c0051     move.w   #81, -(a7)                          
4a0c  a8a7         _SetRect                                     ; trap $a8a7
4a0e  4efa00ac     jmp      $4abc(pc)                           ; pc -> 4abc
4a12  486effec     pea.l    -20(a6)                             
4a16  3f3c0073     move.w   #115, -(a7)                         
4a1a  3f3c0033     move.w   #51, -(a7)                          
4a1e  3f3c0079     move.w   #121, -(a7)                         
4a22  3f3c0039     move.w   #57, -(a7)                          
4a26  a8a7         _SetRect                                     ; trap $a8a7
4a28  4efa0092     jmp      $4abc(pc)                           ; pc -> 4abc
4a2c  4efa008e     jmp      $4abc(pc)                           ; pc -> 4abc
4a30  0c8000000000 cmpi.l   #0, d0                              
4a36  6700fdfa     beq.w    $4832                               
4a3a  0c8000000001 cmpi.l   #1, d0                              
4a40  6700fe0a     beq.w    $484c                               
4a44  0c8000000002 cmpi.l   #2, d0                              
4a4a  6700fe1a     beq.w    $4866                               
4a4e  0c8000000003 cmpi.l   #3, d0                              
4a54  6700fe2a     beq.w    $4880                               
4a58  0c8000000004 cmpi.l   #4, d0                              
4a5e  6700fe70     beq.w    $48d0                               
4a62  0c8000000005 cmpi.l   #5, d0                              
4a68  6700feb6     beq.w    $4920                               
4a6c  0c800000000d cmpi.l   #13, d0                             
4a72  6700fefc     beq.w    $4970                               
4a76  0c800000000c cmpi.l   #12, d0                             
4a7c  6700fef2     beq.w    $4970                               
4a80  0c8000000006 cmpi.l   #6, d0                              
4a86  6700ff08     beq.w    $4990                               
4a8a  0c8000000007 cmpi.l   #7, d0                              
4a90  6700ff18     beq.w    $49aa                               
4a94  0c8000000008 cmpi.l   #8, d0                              
4a9a  6700ff28     beq.w    $49c4                               
4a9e  0c8000000009 cmpi.l   #9, d0                              
4aa4  6700ff38     beq.w    $49de                               
4aa8  0c800000000a cmpi.l   #10, d0                             
4aae  6700ff48     beq.w    $49f8                               
4ab2  0c800000000b cmpi.l   #11, d0                             
4ab8  6700ff58     beq.w    $4a12                               
4abc  0cae00000003 cmpi.l   #3, -8(a6)                          
4ac4  6708         beq.b    $4ace                               
4ac6  0cae00000005 cmpi.l   #5, -8(a6)                          
4ace  6708         beq.b    $4ad8                               
4ad0  0cae00000004 cmpi.l   #4, -8(a6)                          
4ad8  6708         beq.b    $4ae2                               
4ada  0cae0000000d cmpi.l   #13, -8(a6)                         
4ae2  6708         beq.b    $4aec                               
4ae4  0cae0000000c cmpi.l   #12, -8(a6)                         
4aec  57c0         seq.b    d0                                  
4aee  1d40ffe2     move.b   d0, -30(a6)                         
4af2  2f2deb7a     move.l   -$1486(a5), -(a7)                   
4af6  a873         _SetPort                                     ; trap $a873
4af8  41edebe0     lea.l    -$1420(a5), a0                      
4afc  d1eefff8     adda.l   -8(a6), a0                          
4b00  4a10         tst.b    (a0)                                
4b02  6622         bne.b    $4b26                               
4b04  4a2effe2     tst.b    -30(a6)                             
4b08  671c         beq.b    $4b26                               
4b0a  4a2debe3     tst.b    -$141d(a5)                          
4b0e  6604         bne.b    $4b14                               
4b10  4a2debe5     tst.b    -$141b(a5)                          
4b14  6604         bne.b    $4b1a                               
4b16  4a2debe4     tst.b    -$141c(a5)                          
4b1a  6604         bne.b    $4b20                               
4b1c  4a2debed     tst.b    -$1413(a5)                          
4b20  6604         bne.b    $4b26                               
4b22  4a2debec     tst.b    -$1414(a5)                          
4b26  6700002a     beq.w    $4b52                               
4b2a  486effec     pea.l    -20(a6)                             
4b2e  486deb20     pea.l    -$14e0(a5)                          
4b32  a8bb         _FillOval                                    ; trap $a8bb
4b34  206efff4     movea.l  -12(a6), a0                         
4b38  117c00ff03c0 move.b   #255, 960(a0)                       
4b3e  206efff4     movea.l  -12(a6), a0                         
4b42  d1fc000003c0 adda.l   #960, a0                            
4b48  2008         move.l   a0, d0                              
4b4a  4ebad380     jsr      $1ecc(pc)                           ; pc -> 1ecc
4b4e  4efa000c     jmp      $4b5c(pc)                           ; pc -> 4b5c
4b52  486effec     pea.l    -20(a6)                             
4b56  486deb30     pea.l    -$14d0(a5)                          
4b5a  a8bb         _FillOval                                    ; trap $a8bb
4b5c  4e5e         unlk     a6                                  
4b5e  588f         addq.l   #4, a7                              
4b60  4e75         rts                                          

; ---- CODE1:4b62 ----
4b62  42a7         clr.l    -(a7)                               
4b64  4e56ffce     link.w   a6, #65486                          
4b68  48ee0003fff4 movem.l  d0-d1, -12(a6)                      
4b6e  206efff8     movea.l  -8(a6), a0                          
4b72  d1fc000000f2 adda.l   #242, a0                            
4b78  2d48ffdc     move.l   a0, -36(a6)                         
4b7c  206efff4     movea.l  -12(a6), a0                         
4b80  362800e0     move.w   224(a0), d3                         
4b84  48c3         ext.l    d3                                  
4b86  206efff4     movea.l  -12(a6), a0                         
4b8a  342800de     move.w   222(a0), d2                         
4b8e  48c2         ext.l    d2                                  
4b90  206effdc     movea.l  -36(a6), a0                         
4b94  32280392     move.w   914(a0), d1                         
4b98  48c1         ext.l    d1                                  
4b9a  206effdc     movea.l  -36(a6), a0                         
4b9e  30280390     move.w   912(a0), d0                         
4ba2  48c0         ext.l    d0                                  
4ba4  4ebae586     jsr      $312c(pc)                           ; pc -> 312c
4ba8  2d40fff0     move.l   d0, -16(a6)                         
4bac  206efff4     movea.l  -12(a6), a0                         
4bb0  226effdc     movea.l  -36(a6), a1                         
4bb4  202800da     move.l   218(a0), d0                         
4bb8  b0a902fe     cmp.l    766(a1), d0                         
4bbc  6f00002c     ble.w    $4bea                               
4bc0  206effdc     movea.l  -36(a6), a0                         
4bc4  226efff4     movea.l  -12(a6), a1                         
4bc8  202802fe     move.l   766(a0), d0                         
4bcc  90a900da     sub.l    218(a1), d0                         
4bd0  068000000168 addi.l   #360, d0                            
4bd6  223c00000168 move.l   #360, d1                            
4bdc  c141         exg.l    d0, d1                              
4bde  4ebab598     jsr      $178(pc)                            ; pc -> 0178
4be2  3d40ffe2     move.w   d0, -30(a6)                         
4be6  4efa0028     jmp      $4c10(pc)                           ; pc -> 4c10
4bea  206efff4     movea.l  -12(a6), a0                         
4bee  202800da     move.l   218(a0), d0                         
4bf2  068000000168 addi.l   #360, d0                            
4bf8  206effdc     movea.l  -36(a6), a0                         
4bfc  90a802fe     sub.l    766(a0), d0                         
4c00  223c00000168 move.l   #360, d1                            
4c06  c141         exg.l    d0, d1                              
4c08  4ebab56e     jsr      $178(pc)                            ; pc -> 0178
4c0c  3d40ffe2     move.w   d0, -30(a6)                         
4c10  0cae000003e8 cmpi.l   #1000, -16(a6)                      
4c18  6c12         bge.b    $4c2c                               
4c1a  206efff4     movea.l  -12(a6), a0                         
4c1e  0c28000500e8 cmpi.b   #5, 232(a0)                         
4c24  6606         bne.b    $4c2c                               
4c26  103c0001     move.b   #1, d0                              
4c2a  6002         bra.b    $4c2e                               
4c2c  4200         clr.b    d0                                  
4c2e  4a00         tst.b    d0                                  
4c30  670e         beq.b    $4c40                               
4c32  0c6e0032ffe2 cmpi.w   #50, -30(a6)                        
4c38  6e06         bgt.b    $4c40                               
4c3a  103c0001     move.b   #1, d0                              
4c3e  6002         bra.b    $4c42                               
4c40  4200         clr.b    d0                                  
4c42  4a00         tst.b    d0                                  
4c44  6714         beq.b    $4c5a                               
4c46  226effdc     movea.l  -36(a6), a1                         
4c4a  0ca9000007d0 cmpi.l   #2000, 690(a1)                      
4c52  6e06         bgt.b    $4c5a                               
4c54  103c0001     move.b   #1, d0                              
4c58  6002         bra.b    $4c5c                               
4c5a  4200         clr.b    d0                                  
4c5c  4a00         tst.b    d0                                  
4c5e  670c         beq.b    $4c6c                               
4c60  4a2debdd     tst.b    -$1423(a5)                          
4c64  6606         bne.b    $4c6c                               
4c66  103c0001     move.b   #1, d0                              
4c6a  6002         bra.b    $4c6e                               
4c6c  4200         clr.b    d0                                  
4c6e  4a00         tst.b    d0                                  
4c70  67000026     beq.w    $4c98                               
4c74  203c00800000 move.l   #8388608, d0                        
4c7a  a14d         _PurgeMem                                    ; trap $a14d
4c7c  203c00800000 move.l   #8388608, d0                        
4c82  a04c         _CompactMem                                  ; trap $a04c
4c84  202efff8     move.l   -8(a6), d0                          
4c88  4ead040a     jsr      $40a(a5)                            ; -> CODE12:0000 (jt 125)
4c8c  486d040a     pea.l    $40a(a5)                            
4c90  a9f1         _UnloadSeg                                   ; trap $a9f1
4c92  1b7c00ffebdd move.b   #255, -$1423(a5)                    
4c98  0cae000003e8 cmpi.l   #1000, -16(a6)                      
4ca0  6d12         blt.b    $4cb4                               
4ca2  206efff4     movea.l  -12(a6), a0                         
4ca6  0c28000500e8 cmpi.b   #5, 232(a0)                         
4cac  6606         bne.b    $4cb4                               
4cae  103c0001     move.b   #1, d0                              
4cb2  6002         bra.b    $4cb6                               
4cb4  4200         clr.b    d0                                  
4cb6  4a00         tst.b    d0                                  
4cb8  67000006     beq.w    $4cc0                               
4cbc  422debdd     clr.b    -$1423(a5)                          
4cc0  0cae00000019 cmpi.l   #25, -16(a6)                        
4cc8  6c000068     bge.w    $4d32                               
4ccc  206effdc     movea.l  -36(a6), a0                         
4cd0  0ca8000011f8 cmpi.l   #4600, 690(a0)                      
4cd8  6c000014     bge.w    $4cee                               
4cdc  422debdf     clr.b    -$1421(a5)                          
4ce0  41fa14c6     lea.l    $61a8(pc), a0                       ; pc -> 61a8 "Running into ships can be hazardous to your health!"
4ce4  2008         move.l   a0, d0                              
4ce6  4eba1070     jsr      $5d58(pc)                           ; pc -> 5d58
4cea  4efa0046     jmp      $4d32(pc)                           ; pc -> 4d32
4cee  206effdc     movea.l  -36(a6), a0                         
4cf2  0ca8000017d4 cmpi.l   #6100, 690(a0)                      
4cfa  6c000036     bge.w    $4d32                               
4cfe  206effdc     movea.l  -36(a6), a0                         
4d02  0ca8000011f8 cmpi.l   #4600, 690(a0)                      
4d0a  6c000010     bge.w    $4d1c                               
4d0e  202effdc     move.l   -36(a6), d0                         
4d12  223c00000002 move.l   #2, d1                              
4d18  4ebaf94e     jsr      $4668(pc)                           ; pc -> 4668
4d1c  206effdc     movea.l  -36(a6), a0                         
4d20  4a28031c     tst.b    796(a0)                             
4d24  6700000c     beq.w    $4d32                               
4d28  202effdc     move.l   -36(a6), d0                         
4d2c  4281         clr.l    d1                                  
4d2e  4ebaf938     jsr      $4668(pc)                           ; pc -> 4668
4d32  422dfde8     clr.b    -$218(a5)                           
4d36  2d7c00000001 move.l   #1, -20(a6)                         
4d3e  0cae0000000b cmpi.l   #11, -20(a6)                        
4d46  6c0002ce     bge.w    $5016                               
4d4a  4efa0010     jmp      $4d5c(pc)                           ; pc -> 4d5c
4d4e  52aeffec     addq.l   #1, -20(a6)                         
4d52  202effec     move.l   -20(a6), d0                         
4d56  5380         subq.l   #1, d0                              
4d58  4efaffe4     jmp      $4d3e(pc)                           ; pc -> 4d3e
4d5c  486effd0     pea.l    -48(a6)                             
4d60  206effdc     movea.l  -36(a6), a0                         
4d64  202effec     move.l   -20(a6), d0                         
4d68  223c00000026 move.l   #38, d1                             
4d6e  4ebab3c8     jsr      $138(pc)                            ; pc -> 0138
4d72  d1c1         adda.l   d1, a0                              
4d74  302800e6     move.w   230(a0), d0                         
4d78  48c0         ext.l    d0                                  
4d7a  81fc005b     divs.w   #91, d0                             
4d7e  04400012     subi.w   #18, d0                             
4d82  3f00         move.w   d0, -(a7)                           
4d84  206effdc     movea.l  -36(a6), a0                         
4d88  202effec     move.l   -20(a6), d0                         
4d8c  223c00000026 move.l   #38, d1                             
4d92  4ebab3a4     jsr      $138(pc)                            ; pc -> 0138
4d96  d1c1         adda.l   d1, a0                              
4d98  302800e8     move.w   232(a0), d0                         
4d9c  48c0         ext.l    d0                                  
4d9e  81fc005b     divs.w   #91, d0                             
4da2  3f00         move.w   d0, -(a7)                           
4da4  a880         _SetPt                                       ; trap $a880
4da6  4227         clr.b    -(a7)                               
4da8  2f2effd0     move.l   -48(a6), -(a7)                      
4dac  2f2deaf8     move.l   -$1508(a5), -(a7)                   
4db0  a8e8         _PtInRgn                                     ; trap $a8e8
4db2  101f         move.b   (a7)+, d0                           
4db4  4a00         tst.b    d0                                  
4db6  6700001a     beq.w    $4dd2                               
4dba  206effdc     movea.l  -36(a6), a0                         
4dbe  202effec     move.l   -20(a6), d0                         
4dc2  223c00000026 move.l   #38, d1                             
4dc8  4ebab36e     jsr      $138(pc)                            ; pc -> 0138
4dcc  d1c1         adda.l   d1, a0                              
4dce  422800e4     clr.b    228(a0)                             
4dd2  206effdc     movea.l  -36(a6), a0                         
4dd6  202effec     move.l   -20(a6), d0                         
4dda  223c00000026 move.l   #38, d1                             
4de0  4ebab356     jsr      $138(pc)                            ; pc -> 0138
4de4  d1c1         adda.l   d1, a0                              
4de6  4a2800e4     tst.b    228(a0)                             
4dea  67000226     beq.w    $5012                               
4dee  206efff8     movea.l  -8(a6), a0                          
4df2  202effec     move.l   -20(a6), d0                         
4df6  223c000000f2 move.l   #242, d1                            
4dfc  4ebab33a     jsr      $138(pc)                            ; pc -> 0138
4e00  d1c1         adda.l   d1, a0                              
4e02  226efff8     movea.l  -8(a6), a1                          
4e06  202806a2     move.l   1698(a0), d0                        
4e0a  90a903f0     sub.l    1008(a1), d0                        
4e0e  206efff8     movea.l  -8(a6), a0                          
4e12  1228040f     move.b   1039(a0), d1                        
4e16  4881         ext.w    d1                                  
4e18  c3fc2328     muls.w   #9000, d1                           
4e1c  9081         sub.l    d1, d0                              
4e1e  068000011f1c addi.l   #73500, d0                          
4e24  223c00008ca0 move.l   #36000, d1                          
4e2a  c141         exg.l    d0, d1                              
4e2c  4ebab34a     jsr      $178(pc)                            ; pc -> 0178
4e30  223c00000bb8 move.l   #3000, d1                           
4e36  c141         exg.l    d0, d1                              
4e38  4ebab33e     jsr      $178(pc)                            ; pc -> 0178
4e3c  2001         move.l   d1, d0                              
4e3e  1d40ffce     move.b   d0, -50(a6)                         
4e42  102effce     move.b   -50(a6), d0                         
4e46  4efa003e     jmp      $4e86(pc)                           ; pc -> 4e86
4e4a  2d7c00000032 move.l   #50, -28(a6)                        
4e52  4efa007e     jmp      $4ed2(pc)                           ; pc -> 4ed2
4e56  2d7c00000064 move.l   #100, -28(a6)                       
4e5e  4efa0072     jmp      $4ed2(pc)                           ; pc -> 4ed2
4e62  2d7c00000096 move.l   #150, -28(a6)                       
4e6a  4efa0066     jmp      $4ed2(pc)                           ; pc -> 4ed2
4e6e  2d7c000000c8 move.l   #200, -28(a6)                       
4e76  4efa005a     jmp      $4ed2(pc)                           ; pc -> 4ed2
4e7a  2d7c00000032 move.l   #50, -28(a6)                        
4e82  4efa004e     jmp      $4ed2(pc)                           ; pc -> 4ed2
4e86  0c000000     cmpi.b   #0, d0                              
4e8a  67be         beq.b    $4e4a                               
4e8c  0c000006     cmpi.b   #6, d0                              
4e90  67b8         beq.b    $4e4a                               
4e92  0c000001     cmpi.b   #1, d0                              
4e96  67be         beq.b    $4e56                               
4e98  0c000007     cmpi.b   #7, d0                              
4e9c  67b8         beq.b    $4e56                               
4e9e  0c000005     cmpi.b   #5, d0                              
4ea2  67b2         beq.b    $4e56                               
4ea4  0c00000b     cmpi.b   #11, d0                             
4ea8  67ac         beq.b    $4e56                               
4eaa  0c000002     cmpi.b   #2, d0                              
4eae  67b2         beq.b    $4e62                               
4eb0  0c000004     cmpi.b   #4, d0                              
4eb4  67ac         beq.b    $4e62                               
4eb6  0c000008     cmpi.b   #8, d0                              
4eba  67a6         beq.b    $4e62                               
4ebc  0c00000a     cmpi.b   #10, d0                             
4ec0  67a0         beq.b    $4e62                               
4ec2  0c000003     cmpi.b   #3, d0                              
4ec6  67a6         beq.b    $4e6e                               
4ec8  0c000009     cmpi.b   #9, d0                              
4ecc  67a0         beq.b    $4e6e                               
4ece  4efaffaa     jmp      $4e7a(pc)                           ; pc -> 4e7a "-|"
4ed2  206effdc     movea.l  -36(a6), a0                         
4ed6  262effec     move.l   -20(a6), d3                         
4eda  203c00000026 move.l   #38, d0                             
4ee0  c741         exg.l    d3, d1                              
4ee2  4ebab254     jsr      $138(pc)                            ; pc -> 0138
4ee6  c741         exg.l    d3, d1                              
4ee8  d1c3         adda.l   d3, a0                              
4eea  302800e8     move.w   232(a0), d0                         
4eee  48c0         ext.l    d0                                  
4ef0  206effdc     movea.l  -36(a6), a0                         
4ef4  242effec     move.l   -20(a6), d2                         
4ef8  223c00000026 move.l   #38, d1                             
4efe  c540         exg.l    d2, d0                              
4f00  4ebab236     jsr      $138(pc)                            ; pc -> 0138
4f04  2002         move.l   d2, d0                              
4f06  d1c1         adda.l   d1, a0                              
4f08  322800e6     move.w   230(a0), d1                         
4f0c  48c1         ext.l    d1                                  
4f0e  206efff4     movea.l  -12(a6), a0                         
4f12  342800e0     move.w   224(a0), d2                         
4f16  48c2         ext.l    d2                                  
4f18  206efff4     movea.l  -12(a6), a0                         
4f1c  362800de     move.w   222(a0), d3                         
4f20  48c3         ext.l    d3                                  
4f22  c143         exg.l    d0, d3                              
4f24  c342         exg.l    d1, d2                              
4f26  4ebae204     jsr      $312c(pc)                           ; pc -> 312c
4f2a  2d40fff0     move.l   d0, -16(a6)                         
4f2e  b0aeffe4     cmp.l    -28(a6), d0                         
4f32  6c0000de     bge.w    $5012                               
4f36  206effdc     movea.l  -36(a6), a0                         
4f3a  202effec     move.l   -20(a6), d0                         
4f3e  223c00000026 move.l   #38, d1                             
4f44  4ebab1f2     jsr      $138(pc)                            ; pc -> 0138
4f48  d1c1         adda.l   d1, a0                              
4f4a  422800e4     clr.b    228(a0)                             
4f4e  0cae00000032 cmpi.l   #50, -16(a6)                        
4f56  6f00000a     ble.w    $4f62                               
4f5a  2d7c00000032 move.l   #50, -16(a6)                        
4f62  203c00000033 move.l   #51, d0                             
4f68  90aefff0     sub.l    -16(a6), d0                         
4f6c  123c0009     move.b   #9, d1                              
4f70  922debdc     sub.b    -$1424(a5), d1                      
4f74  206efff4     movea.l  -12(a6), a0                         
4f78  142800e8     move.b   232(a0), d2                         
4f7c  024200ff     andi.w   #255, d2                            
4f80  41edec22     lea.l    -$13de(a5), a0                      
4f84  02820000ffff andi.l   #65535, d2                          
4f8a  d1c2         adda.l   d2, a0                              
4f8c  143c0007     move.b   #7, d2                              
4f90  9410         sub.b    (a0), d2                            
4f92  4881         ext.w    d1                                  
4f94  4882         ext.w    d2                                  
4f96  c3c2         muls.w   d2, d1                              
4f98  d081         add.l    d1, d0                              
4f9a  206efff4     movea.l  -12(a6), a0                         
4f9e  9128001f     sub.b    d0, 31(a0)                          
4fa2  206efff4     movea.l  -12(a6), a0                         
4fa6  4a28001f     tst.b    31(a0)                              
4faa  6e0c         bgt.b    $4fb8                               
4fac  4a2dfde8     tst.b    -$218(a5)                           
4fb0  6606         bne.b    $4fb8                               
4fb2  103c0001     move.b   #1, d0                              
4fb6  6002         bra.b    $4fba                               
4fb8  4200         clr.b    d0                                  
4fba  4a00         tst.b    d0                                  
4fbc  6700002c     beq.w    $4fea                               
4fc0  1b7c00fffde8 move.b   #255, -$218(a5)                     
4fc6  206efff8     movea.l  -8(a6), a0                          
4fca  d1fc000004bc adda.l   #1212, a0                           
4fd0  202efff4     move.l   -12(a6), d0                         
4fd4  2208         move.l   a0, d1                              
4fd6  242efff8     move.l   -8(a6), d2                          
4fda  263c000000ff move.l   #255, d3                            
4fe0  4ead0452     jsr      $452(a5)                            ; -> CODE14:03e6 (jt 134)
4fe4  486d0452     pea.l    $452(a5)                            
4fe8  a9f1         _UnloadSeg                                   ; trap $a9f1
4fea  4a2dfde8     tst.b    -$218(a5)                           
4fee  66000022     bne.w    $5012                               
4ff2  206efff8     movea.l  -8(a6), a0                          
4ff6  d1fc000004bc adda.l   #1212, a0                           
4ffc  202efff4     move.l   -12(a6), d0                         
5000  2208         move.l   a0, d1                              
5002  242efff8     move.l   -8(a6), d2                          
5006  4283         clr.l    d3                                  
5008  4ead0452     jsr      $452(a5)                            ; -> CODE14:03e6 (jt 134)
500c  486d0452     pea.l    $452(a5)                            
5010  a9f1         _UnloadSeg                                   ; trap $a9f1
5012  4efafd3a     jmp      $4d4e(pc)                           ; pc -> 4d4e
5016  422dfde8     clr.b    -$218(a5)                           
501a  2d7c00000001 move.l   #1, -20(a6)                         
5022  202effec     move.l   -20(a6), d0                         
5026  b0adeb9a     cmp.l    -$1466(a5), d0                      
502a  6e000132     bgt.w    $515e                               
502e  4efa0010     jmp      $5040(pc)                           ; pc -> 5040
5032  52aeffec     addq.l   #1, -20(a6)                         
5036  202effec     move.l   -20(a6), d0                         
503a  5380         subq.l   #1, d0                              
503c  4efaffe4     jmp      $5022(pc)                           ; pc -> 5022
5040  206efff8     movea.l  -8(a6), a0                          
5044  202effec     move.l   -20(a6), d0                         
5048  223c0000000c move.l   #12, d1                             
504e  4ebab0e8     jsr      $138(pc)                            ; pc -> 0138
5052  d1c1         adda.l   d1, a0                              
5054  4aa8013c     tst.l    316(a0)                             
5058  6e000100     bgt.w    $515a                               
505c  486effd4     pea.l    -44(a6)                             
5060  206efff8     movea.l  -8(a6), a0                          
5064  202effec     move.l   -20(a6), d0                         
5068  223c0000000c move.l   #12, d1                             
506e  4ebab0c8     jsr      $138(pc)                            ; pc -> 0138
5072  d1c1         adda.l   d1, a0                              
5074  20280140     move.l   320(a0), d0                         
5078  04800000005b subi.l   #91, d0                             
507e  3f00         move.w   d0, -(a7)                           
5080  206efff8     movea.l  -8(a6), a0                          
5084  202effec     move.l   -20(a6), d0                         
5088  223c0000000c move.l   #12, d1                             
508e  4ebab0a8     jsr      $138(pc)                            ; pc -> 0138
5092  d1c1         adda.l   d1, a0                              
5094  20280144     move.l   324(a0), d0                         
5098  04800000005b subi.l   #91, d0                             
509e  3f00         move.w   d0, -(a7)                           
50a0  206efff8     movea.l  -8(a6), a0                          
50a4  202effec     move.l   -20(a6), d0                         
50a8  223c0000000c move.l   #12, d1                             
50ae  4ebab088     jsr      $138(pc)                            ; pc -> 0138
50b2  d1c1         adda.l   d1, a0                              
50b4  20280140     move.l   320(a0), d0                         
50b8  06800000005b addi.l   #91, d0                             
50be  3f00         move.w   d0, -(a7)                           
50c0  206efff8     movea.l  -8(a6), a0                          
50c4  202effec     move.l   -20(a6), d0                         
50c8  223c0000000c move.l   #12, d1                             
50ce  4ebab068     jsr      $138(pc)                            ; pc -> 0138
50d2  d1c1         adda.l   d1, a0                              
50d4  20280144     move.l   324(a0), d0                         
50d8  06800000005b addi.l   #91, d0                             
50de  3f00         move.w   d0, -(a7)                           
50e0  a8a7         _SetRect                                     ; trap $a8a7
50e2  486effd0     pea.l    -48(a6)                             
50e6  206efff4     movea.l  -12(a6), a0                         
50ea  3f2800de     move.w   222(a0), -(a7)                      
50ee  206efff4     movea.l  -12(a6), a0                         
50f2  3f2800e0     move.w   224(a0), -(a7)                      
50f6  a880         _SetPt                                       ; trap $a880
50f8  4227         clr.b    -(a7)                               
50fa  2f2effd0     move.l   -48(a6), -(a7)                      
50fe  486effd4     pea.l    -44(a6)                             
5102  a8ad         _PtInRect                                    ; trap $a8ad
5104  101f         move.b   (a7)+, d0                           
5106  4a00         tst.b    d0                                  
5108  67000050     beq.w    $515a                               
510c  206efff4     movea.l  -12(a6), a0                         
5110  4228001f     clr.b    31(a0)                              
5114  206efff8     movea.l  -8(a6), a0                          
5118  d1fc000000f2 adda.l   #242, a0                            
511e  2008         move.l   a0, d0                              
5120  222effec     move.l   -20(a6), d1                         
5124  4eba0aae     jsr      $5bd4(pc)                           ; pc -> 5bd4
5128  4a2dfde8     tst.b    -$218(a5)                           
512c  6600002c     bne.w    $515a                               
5130  1b7c00fffde8 move.b   #255, -$218(a5)                     
5136  206efff8     movea.l  -8(a6), a0                          
513a  d1fc000004bc adda.l   #1212, a0                           
5140  202efff4     move.l   -12(a6), d0                         
5144  2208         move.l   a0, d1                              
5146  242efff8     move.l   -8(a6), d2                          
514a  263c000000ff move.l   #255, d3                            
5150  4ead0452     jsr      $452(a5)                            ; -> CODE14:03e6 (jt 134)
5154  486d0452     pea.l    $452(a5)                            
5158  a9f1         _UnloadSeg                                   ; trap $a9f1
515a  4efafed6     jmp      $5032(pc)                           ; pc -> 5032
515e  4e5e         unlk     a6                                  
5160  588f         addq.l   #4, a7                              
5162  4e75         rts                                          

; ---- CODE1:5164 ----
5164  42a7         clr.l    -(a7)                               
5166  4e56fff4     link.w   a6, #65524                          
516a  2d40fff8     move.l   d0, -8(a6)                          
516e  42a7         clr.l    -(a7)                               
5170  a975         _TickCount                                   ; trap $a975
5172  201f         move.l   (a7)+, d0                           
5174  2d40fff4     move.l   d0, -12(a6)                         
5178  202efff8     move.l   -8(a6), d0                          
517c  e880         asr.l    #4, d0                              
517e  2d40fff8     move.l   d0, -8(a6)                          
5182  42a7         clr.l    -(a7)                               
5184  a975         _TickCount                                   ; trap $a975
5186  201f         move.l   (a7)+, d0                           
5188  90aefff8     sub.l    -8(a6), d0                          
518c  b0aefff4     cmp.l    -12(a6), d0                         
5190  6c000006     bge.w    $5198                               
5194  4efaffec     jmp      $5182(pc)                           ; pc -> 5182
5198  4e5e         unlk     a6                                  
519a  588f         addq.l   #4, a7                              
519c  4e75         rts                                          
519e  000e         dc.w $000e                                   
51a0  ffff         dc.w     $ffff                               
51a2  116300dd     move.b   -(a3), 221(a0)                      
51a6  00030000     ori.b    #0, d3                              
51aa  00000000     ori.b    #0, d0                              
51ae  4e75         rts                                          

; ---- CODE1:51b0 ----
51b0  2040         movea.l  d0, a0                              
51b2  2241         movea.l  d1, a1                              
51b4  22d8         move.l   (a0)+, (a1)+                        
51b6  2290         move.l   (a0), (a1)                          
51b8  4e75         rts                                          

; ---- CODE1:51ba ----
51ba  42a7         clr.l    -(a7)                               
51bc  4e56ff6c     link.w   a6, #65388                          
51c0  2d40fff8     move.l   d0, -8(a6)                          
51c4  42aeff6c     clr.l    -148(a6)                            
51c8  defcffce     adda.w   #65486, a7                          
51cc  4a2deb70     tst.b    -$1490(a5)                          
51d0  660009fc     bne.w    $5bce                               
51d4  4a2deb71     tst.b    -$148f(a5)                          
51d8  6700000c     beq.w    $51e6                               
51dc  2d6deb7eff3a move.l   -$1482(a5), -198(a6)                
51e2  4efa0008     jmp      $51ec(pc)                           ; pc -> 51ec
51e6  2d6deb8aff3a move.l   -$1476(a5), -198(a6)                
51ec  206efff8     movea.l  -8(a6), a0                          
51f0  4a28040e     tst.b    1038(a0)                            
51f4  6714         beq.b    $520a                               
51f6  206efff8     movea.l  -8(a6), a0                          
51fa  0ca8000013ec cmpi.l   #5100, 932(a0)                      
5202  6e06         bgt.b    $520a                               
5204  103c0001     move.b   #1, d0                              
5208  6002         bra.b    $520c                               
520a  4200         clr.b    d0                                  
520c  4a00         tst.b    d0                                  
520e  670c         beq.b    $521c                               
5210  4a2debe0     tst.b    -$1420(a5)                          
5214  6606         bne.b    $521c                               
5216  103c0001     move.b   #1, d0                              
521a  6002         bra.b    $521e                               
521c  4200         clr.b    d0                                  
521e  4a00         tst.b    d0                                  
5220  6606         bne.b    $5228                               
5222  4a2deb71     tst.b    -$148f(a5)                          
5226  6606         bne.b    $522e                               
5228  103c0001     move.b   #1, d0                              
522c  6002         bra.b    $5230                               
522e  4200         clr.b    d0                                  
5230  4a00         tst.b    d0                                  
5232  6700099a     beq.w    $5bce                               
5236  42aefff0     clr.l    -16(a6)                             
523a  206efff8     movea.l  -8(a6), a0                          
523e  102805c2     move.b   1474(a0), d0                        
5242  4880         ext.w    d0                                  
5244  48c0         ext.l    d0                                  
5246  b0aefff0     cmp.l    -16(a6), d0                         
524a  6d00025a     blt.w    $54a6                               
524e  4efa0010     jmp      $5260(pc)                           ; pc -> 5260
5252  52aefff0     addq.l   #1, -16(a6)                         
5256  202efff0     move.l   -16(a6), d0                         
525a  5380         subq.l   #1, d0                              
525c  4efaffdc     jmp      $523a(pc)                           ; pc -> 523a
5260  206efff8     movea.l  -8(a6), a0                          
5264  202efff0     move.l   -16(a6), d0                         
5268  223c000000f2 move.l   #242, d1                            
526e  4ebaaec8     jsr      $138(pc)                            ; pc -> 0138
5272  d1c1         adda.l   d1, a0                              
5274  4a2805e7     tst.b    1511(a0)                            
5278  6f000228     ble.w    $54a2                               
527c  206efff8     movea.l  -8(a6), a0                          
5280  262efff0     move.l   -16(a6), d3                         
5284  203c000000f2 move.l   #242, d0                            
528a  c741         exg.l    d3, d1                              
528c  4ebaaeaa     jsr      $138(pc)                            ; pc -> 0138
5290  c741         exg.l    d3, d1                              
5292  d1c3         adda.l   d3, a0                              
5294  302806a8     move.w   1704(a0), d0                        
5298  48c0         ext.l    d0                                  
529a  206efff8     movea.l  -8(a6), a0                          
529e  242efff0     move.l   -16(a6), d2                         
52a2  223c000000f2 move.l   #242, d1                            
52a8  c540         exg.l    d2, d0                              
52aa  4ebaae8c     jsr      $138(pc)                            ; pc -> 0138
52ae  2002         move.l   d2, d0                              
52b0  d1c1         adda.l   d1, a0                              
52b2  322806a6     move.w   1702(a0), d1                        
52b6  48c1         ext.l    d1                                  
52b8  206efff8     movea.l  -8(a6), a0                          
52bc  34280484     move.w   1156(a0), d2                        
52c0  48c2         ext.l    d2                                  
52c2  206efff8     movea.l  -8(a6), a0                          
52c6  36280482     move.w   1154(a0), d3                        
52ca  48c3         ext.l    d3                                  
52cc  c143         exg.l    d0, d3                              
52ce  c342         exg.l    d1, d2                              
52d0  4ebade5a     jsr      $312c(pc)                           ; pc -> 312c
52d4  2d40fff4     move.l   d0, -12(a6)                         
52d8  0cae00000c4e cmpi.l   #3150, -12(a6)                      
52e0  6c0001c0     bge.w    $54a2                               
52e4  206efff8     movea.l  -8(a6), a0                          
52e8  262efff0     move.l   -16(a6), d3                         
52ec  203c000000f2 move.l   #242, d0                            
52f2  c741         exg.l    d3, d1                              
52f4  4ebaae42     jsr      $138(pc)                            ; pc -> 0138
52f8  c741         exg.l    d3, d1                              
52fa  d1c3         adda.l   d3, a0                              
52fc  302806a8     move.w   1704(a0), d0                        
5300  48c0         ext.l    d0                                  
5302  206efff8     movea.l  -8(a6), a0                          
5306  242efff0     move.l   -16(a6), d2                         
530a  223c000000f2 move.l   #242, d1                            
5310  c540         exg.l    d2, d0                              
5312  4ebaae24     jsr      $138(pc)                            ; pc -> 0138
5316  2002         move.l   d2, d0                              
5318  d1c1         adda.l   d1, a0                              
531a  322806a6     move.w   1702(a0), d1                        
531e  48c1         ext.l    d1                                  
5320  206efff8     movea.l  -8(a6), a0                          
5324  34280484     move.w   1156(a0), d2                        
5328  48c2         ext.l    d2                                  
532a  206efff8     movea.l  -8(a6), a0                          
532e  36280482     move.w   1154(a0), d3                        
5332  48c3         ext.l    d3                                  
5334  c143         exg.l    d0, d3                              
5336  c342         exg.l    d1, d2                              
5338  4ebaee1e     jsr      $4158(pc)                           ; pc -> 4158
533c  48c0         ext.l    d0                                  
533e  2d40ff64     move.l   d0, -156(a6)                        
5342  206efff8     movea.l  -8(a6), a0                          
5346  203c00000064 move.l   #100, d0                            
534c  222803f0     move.l   1008(a0), d1                        
5350  4ebaae26     jsr      $178(pc)                            ; pc -> 0178
5354  203c00000168 move.l   #360, d0                            
535a  9081         sub.l    d1, d0                              
535c  206efff8     movea.l  -8(a6), a0                          
5360  1228040f     move.b   1039(a0), d1                        
5364  4881         ext.w    d1                                  
5366  c3fc005a     muls.w   #90, d1                             
536a  9081         sub.l    d1, d0                              
536c  d0aeff64     add.l    -156(a6), d0                        
5370  068000000168 addi.l   #360, d0                            
5376  223c00000168 move.l   #360, d1                            
537c  c141         exg.l    d0, d1                              
537e  4ebaadf8     jsr      $178(pc)                            ; pc -> 0178
5382  2d40ff60     move.l   d0, -160(a6)                        
5386  0cae0000010e cmpi.l   #270, -160(a6)                      
538e  6f10         ble.b    $53a0                               
5390  0cae00000167 cmpi.l   #359, -160(a6)                      
5398  6e06         bgt.b    $53a0                               
539a  103c0001     move.b   #1, d0                              
539e  6002         bra.b    $53a2                               
53a0  4200         clr.b    d0                                  
53a2  4a00         tst.b    d0                                  
53a4  661a         bne.b    $53c0                               
53a6  4aaeff60     tst.l    -160(a6)                            
53aa  6d10         blt.b    $53bc                               
53ac  0cae0000005a cmpi.l   #90, -160(a6)                       
53b4  6c06         bge.b    $53bc                               
53b6  103c0001     move.b   #1, d0                              
53ba  6002         bra.b    $53be                               
53bc  4200         clr.b    d0                                  
53be  4a00         tst.b    d0                                  
53c0  670000e0     beq.w    $54a2                               
53c4  41eeffc0     lea.l    -64(a6), a0                         
53c8  202eff6c     move.l   -148(a6), d0                        
53cc  e588         lsl.l    #2, d0                              
53ce  d1c0         adda.l   d0, a0                              
53d0  20aefff4     move.l   -12(a6), (a0)                       
53d4  206efff8     movea.l  -8(a6), a0                          
53d8  202efff0     move.l   -16(a6), d0                         
53dc  223c000000f2 move.l   #242, d1                            
53e2  4ebaad54     jsr      $138(pc)                            ; pc -> 0138
53e6  d1c1         adda.l   d1, a0                              
53e8  102806b0     move.b   1712(a0), d0                        
53ec  4880         ext.w    d0                                  
53ee  c1fc0064     muls.w   #100, d0                            
53f2  0680000007d0 addi.l   #2000, d0                           
53f8  206efff8     movea.l  -8(a6), a0                          
53fc  222efff0     move.l   -16(a6), d1                         
5400  243c000000f2 move.l   #242, d2                            
5406  c540         exg.l    d2, d0                              
5408  4ebaad2e     jsr      $138(pc)                            ; pc -> 0138
540c  2002         move.l   d2, d0                              
540e  d1c1         adda.l   d1, a0                              
5410  226efff8     movea.l  -8(a6), a1                          
5414  222806a2     move.l   1698(a0), d1                        
5418  92a903f0     sub.l    1008(a1), d1                        
541c  206efff8     movea.l  -8(a6), a0                          
5420  1428040f     move.b   1039(a0), d2                        
5424  4882         ext.w    d2                                  
5426  c5fc2328     muls.w   #9000, d2                           
542a  9282         sub.l    d2, d1                              
542c  068100011f1c addi.l   #73500, d1                          
5432  243c00008ca0 move.l   #36000, d2                          
5438  c540         exg.l    d2, d0                              
543a  4ebaad3c     jsr      $178(pc)                            ; pc -> 0178
543e  2200         move.l   d0, d1                              
5440  2002         move.l   d2, d0                              
5442  243c00000bb8 move.l   #3000, d2                           
5448  c540         exg.l    d2, d0                              
544a  4ebaad2c     jsr      $178(pc)                            ; pc -> 0178
544e  2002         move.l   d2, d0                              
5450  d081         add.l    d1, d0                              
5452  41eeff70     lea.l    -144(a6), a0                        
5456  222eff6c     move.l   -148(a6), d1                        
545a  e589         lsl.l    #2, d1                              
545c  d1c1         adda.l   d1, a0                              
545e  2080         move.l   d0, (a0)                            
5460  202eff60     move.l   -160(a6), d0                        
5464  06800000002d addi.l   #45, d0                             
546a  223c00000168 move.l   #360, d1                            
5470  c141         exg.l    d0, d1                              
5472  4ebaad04     jsr      $178(pc)                            ; pc -> 0178
5476  223c00000220 move.l   #544, d1                            
547c  4ebaacba     jsr      $138(pc)                            ; pc -> 0138
5480  2001         move.l   d1, d0                              
5482  223c00000064 move.l   #100, d1                            
5488  c141         exg.l    d0, d1                              
548a  4ebaacec     jsr      $178(pc)                            ; pc -> 0178
548e  2001         move.l   d1, d0                              
5490  41eeff98     lea.l    -104(a6), a0                        
5494  222eff6c     move.l   -148(a6), d1                        
5498  e589         lsl.l    #2, d1                              
549a  d1c1         adda.l   d1, a0                              
549c  2080         move.l   d0, (a0)                            
549e  52aeff6c     addq.l   #1, -148(a6)                        
54a2  4efafdae     jmp      $5252(pc)                           ; pc -> 5252
54a6  486eff3e     pea.l    -194(a6)                            
54aa  206efff8     movea.l  -8(a6), a0                          
54ae  30280482     move.w   1154(a0), d0                        
54b2  48c0         ext.l    d0                                  
54b4  81fc005b     divs.w   #91, d0                             
54b8  06400012     addi.w   #18, d0                             
54bc  3f00         move.w   d0, -(a7)                           
54be  206efff8     movea.l  -8(a6), a0                          
54c2  30280484     move.w   1156(a0), d0                        
54c6  48c0         ext.l    d0                                  
54c8  81fc005b     divs.w   #91, d0                             
54cc  3f00         move.w   d0, -(a7)                           
54ce  a880         _SetPt                                       ; trap $a880
54d0  42aefff0     clr.l    -16(a6)                             
54d4  0cae0000000c cmpi.l   #12, -16(a6)                        
54dc  6c0001dc     bge.w    $56ba                               
54e0  4efa0010     jmp      $54f2(pc)                           ; pc -> 54f2
54e4  52aefff0     addq.l   #1, -16(a6)                         
54e8  202efff0     move.l   -16(a6), d0                         
54ec  5380         subq.l   #1, d0                              
54ee  4efaffe4     jmp      $54d4(pc)                           ; pc -> 54d4
54f2  4227         clr.b    -(a7)                               
54f4  2f2eff3e     move.l   -194(a6), -(a7)                     
54f8  41edfdea     lea.l    -$216(a5), a0                       
54fc  202efff0     move.l   -16(a6), d0                         
5500  e788         lsl.l    #3, d0                              
5502  d1c0         adda.l   d0, a0                              
5504  2f08         move.l   a0, -(a7)                           
5506  a8ad         _PtInRect                                    ; trap $a8ad
5508  101f         move.b   (a7)+, d0                           
550a  4a00         tst.b    d0                                  
550c  670001a8     beq.w    $56b6                               
5510  41edea90     lea.l    -$1570(a5), a0                      
5514  202efff0     move.l   -16(a6), d0                         
5518  e788         lsl.l    #3, d0                              
551a  d1c0         adda.l   d0, a0                              
551c  43edea90     lea.l    -$1570(a5), a1                      
5520  202efff0     move.l   -16(a6), d0                         
5524  e788         lsl.l    #3, d0                              
5526  d3c0         adda.l   d0, a1                              
5528  30280002     move.w   2(a0), d0                           
552c  d0690006     add.w    6(a1), d0                           
5530  04400026     subi.w   #38, d0                             
5534  c1fc002e     muls.w   #46, d0                             
5538  3d40ff5e     move.w   d0, -162(a6)                        
553c  41edea90     lea.l    -$1570(a5), a0                      
5540  202efff0     move.l   -16(a6), d0                         
5544  e788         lsl.l    #3, d0                              
5546  d1c0         adda.l   d0, a0                              
5548  43edea90     lea.l    -$1570(a5), a1                      
554c  202efff0     move.l   -16(a6), d0                         
5550  e788         lsl.l    #3, d0                              
5552  d3c0         adda.l   d0, a1                              
5554  3010         move.w   (a0), d0                            
5556  d0690004     add.w    4(a1), d0                           
555a  c1fc002e     muls.w   #46, d0                             
555e  3d40ff5c     move.w   d0, -164(a6)                        
5562  362eff5c     move.w   -164(a6), d3                        
5566  48c3         ext.l    d3                                  
5568  342eff5e     move.w   -162(a6), d2                        
556c  48c2         ext.l    d2                                  
556e  206efff8     movea.l  -8(a6), a0                          
5572  32280484     move.w   1156(a0), d1                        
5576  48c1         ext.l    d1                                  
5578  206efff8     movea.l  -8(a6), a0                          
557c  30280482     move.w   1154(a0), d0                        
5580  48c0         ext.l    d0                                  
5582  4ebadba8     jsr      $312c(pc)                           ; pc -> 312c
5586  2d40fff4     move.l   d0, -12(a6)                         
558a  0cae00000dac cmpi.l   #3500, -12(a6)                      
5592  6c000122     bge.w    $56b6                               
5596  362eff5c     move.w   -164(a6), d3                        
559a  48c3         ext.l    d3                                  
559c  342eff5e     move.w   -162(a6), d2                        
55a0  48c2         ext.l    d2                                  
55a2  206efff8     movea.l  -8(a6), a0                          
55a6  32280484     move.w   1156(a0), d1                        
55aa  48c1         ext.l    d1                                  
55ac  206efff8     movea.l  -8(a6), a0                          
55b0  30280482     move.w   1154(a0), d0                        
55b4  48c0         ext.l    d0                                  
55b6  4ebaeba0     jsr      $4158(pc)                           ; pc -> 4158
55ba  48c0         ext.l    d0                                  
55bc  2d40ff64     move.l   d0, -156(a6)                        
55c0  206efff8     movea.l  -8(a6), a0                          
55c4  203c00000064 move.l   #100, d0                            
55ca  222803f0     move.l   1008(a0), d1                        
55ce  4ebaaba8     jsr      $178(pc)                            ; pc -> 0178
55d2  203c00000168 move.l   #360, d0                            
55d8  9081         sub.l    d1, d0                              
55da  206efff8     movea.l  -8(a6), a0                          
55de  1228040f     move.b   1039(a0), d1                        
55e2  4881         ext.w    d1                                  
55e4  c3fc005a     muls.w   #90, d1                             
55e8  9081         sub.l    d1, d0                              
55ea  d0aeff64     add.l    -156(a6), d0                        
55ee  068000000168 addi.l   #360, d0                            
55f4  223c00000168 move.l   #360, d1                            
55fa  c141         exg.l    d0, d1                              
55fc  4ebaab7a     jsr      $178(pc)                            ; pc -> 0178
5600  2d40ff60     move.l   d0, -160(a6)                        
5604  0cae0000010e cmpi.l   #270, -160(a6)                      
560c  6f10         ble.b    $561e                               
560e  0cae00000167 cmpi.l   #359, -160(a6)                      
5616  6e06         bgt.b    $561e                               
5618  103c0001     move.b   #1, d0                              
561c  6002         bra.b    $5620                               
561e  4200         clr.b    d0                                  
5620  4a00         tst.b    d0                                  
5622  661a         bne.b    $563e                               
5624  4aaeff60     tst.l    -160(a6)                            
5628  6d10         blt.b    $563a                               
562a  0cae0000005a cmpi.l   #90, -160(a6)                       
5632  6c06         bge.b    $563a                               
5634  103c0001     move.b   #1, d0                              
5638  6002         bra.b    $563c                               
563a  4200         clr.b    d0                                  
563c  4a00         tst.b    d0                                  
563e  67000076     beq.w    $56b6                               
5642  41eeffc0     lea.l    -64(a6), a0                         
5646  202eff6c     move.l   -148(a6), d0                        
564a  e588         lsl.l    #2, d0                              
564c  d1c0         adda.l   d0, a0                              
564e  20aefff4     move.l   -12(a6), (a0)                       
5652  41edeb40     lea.l    -$14c0(a5), a0                      
5656  202efff0     move.l   -16(a6), d0                         
565a  e588         lsl.l    #2, d0                              
565c  d1c0         adda.l   d0, a0                              
565e  2010         move.l   (a0), d0                            
5660  0680000001f4 addi.l   #500, d0                            
5666  41eeff70     lea.l    -144(a6), a0                        
566a  222eff6c     move.l   -148(a6), d1                        
566e  e589         lsl.l    #2, d1                              
5670  d1c1         adda.l   d1, a0                              
5672  2080         move.l   d0, (a0)                            
5674  202eff60     move.l   -160(a6), d0                        
5678  06800000002d addi.l   #45, d0                             
567e  223c00000168 move.l   #360, d1                            
5684  c141         exg.l    d0, d1                              
5686  4ebaaaf0     jsr      $178(pc)                            ; pc -> 0178
568a  223c00000220 move.l   #544, d1                            
5690  4ebaaaa6     jsr      $138(pc)                            ; pc -> 0138
5694  2001         move.l   d1, d0                              
5696  223c00000064 move.l   #100, d1                            
569c  c141         exg.l    d0, d1                              
569e  4ebaaad8     jsr      $178(pc)                            ; pc -> 0178
56a2  2001         move.l   d1, d0                              
56a4  41eeff98     lea.l    -104(a6), a0                        
56a8  222eff6c     move.l   -148(a6), d1                        
56ac  e589         lsl.l    #2, d1                              
56ae  d1c1         adda.l   d1, a0                              
56b0  2080         move.l   d0, (a0)                            
56b2  52aeff6c     addq.l   #1, -148(a6)                        
56b6  4efafe2c     jmp      $54e4(pc)                           ; pc -> 54e4
56ba  4aaeff6c     tst.l    -148(a6)                            
56be  67000416     beq.w    $5ad6                               
56c2  a01c         _FreeMem                                     ; trap $a01c
56c4  0c8000001f40 cmpi.l   #8000, d0                           
56ca  6c000012     bge.w    $56de                               
56ce  203c00800000 move.l   #8388608, d0                        
56d4  a14d         _PurgeMem                                    ; trap $a14d
56d6  203c00800000 move.l   #8388608, d0                        
56dc  a04c         _CompactMem                                  ; trap $a04c
56de  2f2eff3a     move.l   -198(a6), -(a7)                     
56e2  a873         _SetPort                                     ; trap $a873
56e4  206eff3a     movea.l  -198(a6), a0                        
56e8  5488         addq.l   #2, a0                              
56ea  43eeff42     lea.l    -190(a6), a1                        
56ee  203c0000000e move.l   #14, d0                             
56f4  a02e         _BlockMove                                   ; trap $a02e
56f6  486dec08     pea.l    -$13f8(a5)                          
56fa  a875         _SetPortBits                                 ; trap $a875
56fc  4a2deb71     tst.b    -$148f(a5)                          
5700  67000018     beq.w    $571a                               
5704  486eff50     pea.l    -176(a6)                            
5708  4267         clr.w    -(a7)                               
570a  4267         clr.w    -(a7)                               
570c  3f3c01fc     move.w   #508, -(a7)                         
5710  3f2debd4     move.w   -$142c(a5), -(a7)                   
5714  a8a7         _SetRect                                     ; trap $a8a7
5716  4efa0014     jmp      $572c(pc)                           ; pc -> 572c
571a  486eff50     pea.l    -176(a6)                            
571e  4267         clr.w    -(a7)                               
5720  4267         clr.w    -(a7)                               
5722  3f3c01fc     move.w   #508, -(a7)                         
5726  3f3c0045     move.w   #69, -(a7)                          
572a  a8a7         _SetRect                                     ; trap $a8a7
572c  4a2debd8     tst.b    -$1428(a5)                          
5730  67000010     beq.w    $5742                               
5734  486eff50     pea.l    -176(a6)                            
5738  486deb30     pea.l    -$14d0(a5)                          
573c  a8a5         _FillRect                                    ; trap $a8a5
573e  4efa000c     jmp      $574c(pc)                           ; pc -> 574c
5742  486eff50     pea.l    -176(a6)                            
5746  486deb20     pea.l    -$14e0(a5)                          
574a  a8a5         _FillRect                                    ; trap $a8a5
574c  202eff6c     move.l   -148(a6), d0                        
5750  e280         asr.l    #1, d0                              
5752  2d40ffe8     move.l   d0, -24(a6)                         
5756  4aaeffe8     tst.l    -24(a6)                             
575a  6f000102     ble.w    $585e                               
575e  4efa0010     jmp      $5770(pc)                           ; pc -> 5770
5762  202effe8     move.l   -24(a6), d0                         
5766  e280         asr.l    #1, d0                              
5768  2d40ffe8     move.l   d0, -24(a6)                         
576c  4efaffe8     jmp      $5756(pc)                           ; pc -> 5756
5770  2d6effe8fff0 move.l   -24(a6), -16(a6)                    
5776  202efff0     move.l   -16(a6), d0                         
577a  b0aeff6c     cmp.l    -148(a6), d0                        
577e  6c0000da     bge.w    $585a                               
5782  4efa0010     jmp      $5794(pc)                           ; pc -> 5794
5786  52aefff0     addq.l   #1, -16(a6)                         
578a  202efff0     move.l   -16(a6), d0                         
578e  5380         subq.l   #1, d0                              
5790  4efaffe4     jmp      $5776(pc)                           ; pc -> 5776
5794  202efff0     move.l   -16(a6), d0                         
5798  90aeffe8     sub.l    -24(a6), d0                         
579c  2d40ffec     move.l   d0, -20(a6)                         
57a0  4aaeffec     tst.l    -20(a6)                             
57a4  6d28         blt.b    $57ce                               
57a6  41eeffc0     lea.l    -64(a6), a0                         
57aa  202effec     move.l   -20(a6), d0                         
57ae  e588         lsl.l    #2, d0                              
57b0  d1c0         adda.l   d0, a0                              
57b2  202effec     move.l   -20(a6), d0                         
57b6  d0aeffe8     add.l    -24(a6), d0                         
57ba  43eeffc0     lea.l    -64(a6), a1                         
57be  e588         lsl.l    #2, d0                              
57c0  d3c0         adda.l   d0, a1                              
57c2  2010         move.l   (a0), d0                            
57c4  b091         cmp.l    (a1), d0                            
57c6  6f06         ble.b    $57ce                               
57c8  103c0001     move.b   #1, d0                              
57cc  6002         bra.b    $57d0                               
57ce  4200         clr.b    d0                                  
57d0  4a00         tst.b    d0                                  
57d2  67000082     beq.w    $5856                               
57d6  4efa000e     jmp      $57e6(pc)                           ; pc -> 57e6
57da  202effe8     move.l   -24(a6), d0                         
57de  91aeffec     sub.l    d0, -20(a6)                         
57e2  4efaffbc     jmp      $57a0(pc)                           ; pc -> 57a0
57e6  222effec     move.l   -20(a6), d1                         
57ea  d2aeffe8     add.l    -24(a6), d1                         
57ee  41eeffc0     lea.l    -64(a6), a0                         
57f2  e589         lsl.l    #2, d1                              
57f4  d1c1         adda.l   d1, a0                              
57f6  43eeffc0     lea.l    -64(a6), a1                         
57fa  202effec     move.l   -20(a6), d0                         
57fe  e588         lsl.l    #2, d0                              
5800  d3c0         adda.l   d0, a1                              
5802  2009         move.l   a1, d0                              
5804  2208         move.l   a0, d1                              
5806  4eba0740     jsr      $5f48(pc)                           ; pc -> 5f48
580a  222effec     move.l   -20(a6), d1                         
580e  d2aeffe8     add.l    -24(a6), d1                         
5812  41eeff70     lea.l    -144(a6), a0                        
5816  e589         lsl.l    #2, d1                              
5818  d1c1         adda.l   d1, a0                              
581a  43eeff70     lea.l    -144(a6), a1                        
581e  202effec     move.l   -20(a6), d0                         
5822  e588         lsl.l    #2, d0                              
5824  d3c0         adda.l   d0, a1                              
5826  2009         move.l   a1, d0                              
5828  2208         move.l   a0, d1                              
582a  4eba071c     jsr      $5f48(pc)                           ; pc -> 5f48
582e  222effec     move.l   -20(a6), d1                         
5832  d2aeffe8     add.l    -24(a6), d1                         
5836  41eeff98     lea.l    -104(a6), a0                        
583a  e589         lsl.l    #2, d1                              
583c  d1c1         adda.l   d1, a0                              
583e  43eeff98     lea.l    -104(a6), a1                        
5842  202effec     move.l   -20(a6), d0                         
5846  e588         lsl.l    #2, d0                              
5848  d3c0         adda.l   d0, a1                              
584a  2009         move.l   a1, d0                              
584c  2208         move.l   a0, d1                              
584e  4eba06f8     jsr      $5f48(pc)                           ; pc -> 5f48
5852  4efaff86     jmp      $57da(pc)                           ; pc -> 57da
5856  4efaff2e     jmp      $5786(pc)                           ; pc -> 5786
585a  4efaff06     jmp      $5762(pc)                           ; pc -> 5762
585e  202eff6c     move.l   -148(a6), d0                        
5862  5380         subq.l   #1, d0                              
5864  2d40fff0     move.l   d0, -16(a6)                         
5868  4aaefff0     tst.l    -16(a6)                             
586c  6d000214     blt.w    $5a82                               
5870  4efa0010     jmp      $5882(pc)                           ; pc -> 5882
5874  53aefff0     subq.l   #1, -16(a6)                         
5878  202efff0     move.l   -16(a6), d0                         
587c  5280         addq.l   #1, d0                              
587e  4efaffe8     jmp      $5868(pc)                           ; pc -> 5868
5882  42a7         clr.l    -(a7)                               
5884  41eeff70     lea.l    -144(a6), a0                        
5888  202efff0     move.l   -16(a6), d0                         
588c  e588         lsl.l    #2, d0                              
588e  d1c0         adda.l   d0, a0                              
5890  3f280002     move.w   2(a0), -(a7)                        
5894  a9bc         _GetPicture                                  ; trap $a9bc
5896  205f         movea.l  (a7)+, a0                           
5898  2d48ff58     move.l   a0, -168(a6)                        
589c  206eff58     movea.l  -168(a6), a0                        
58a0  2250         movea.l  (a0), a1                            
58a2  5489         addq.l   #2, a1                              
58a4  2009         move.l   a1, d0                              
58a6  41eeff50     lea.l    -176(a6), a0                        
58aa  2208         move.l   a0, d1                              
58ac  4ebaf902     jsr      $51b0(pc)                           ; pc -> 51b0
58b0  41eeff70     lea.l    -144(a6), a0                        
58b4  202efff0     move.l   -16(a6), d0                         
58b8  e588         lsl.l    #2, d0                              
58ba  d1c0         adda.l   d0, a0                              
58bc  0c9000000258 cmpi.l   #600, (a0)                          
58c2  6c00000a     bge.w    $58ce                               
58c6  e3eeff56     lsl.w    -170(a6)                            
58ca  e3eeff54     lsl.w    -172(a6)                            
58ce  486eff50     pea.l    -176(a6)                            
58d2  41eeffc0     lea.l    -64(a6), a0                         
58d6  202efff0     move.l   -16(a6), d0                         
58da  e588         lsl.l    #2, d0                              
58dc  d1c0         adda.l   d0, a0                              
58de  2010         move.l   (a0), d0                            
58e0  048000000627 subi.l   #1575, d0                           
58e6  322eff56     move.w   -170(a6), d1                        
58ea  926eff52     sub.w    -174(a6), d1                        
58ee  48c1         ext.l    d1                                  
58f0  4ebaa846     jsr      $138(pc)                            ; pc -> 0138
58f4  2001         move.l   d1, d0                              
58f6  223c00000c4e move.l   #3150, d1                           
58fc  c141         exg.l    d0, d1                              
58fe  4ebaa878     jsr      $178(pc)                            ; pc -> 0178
5902  2001         move.l   d1, d0                              
5904  3f00         move.w   d0, -(a7)                           
5906  41eeffc0     lea.l    -64(a6), a0                         
590a  202efff0     move.l   -16(a6), d0                         
590e  e588         lsl.l    #2, d0                              
5910  d1c0         adda.l   d0, a0                              
5912  2010         move.l   (a0), d0                            
5914  048000000627 subi.l   #1575, d0                           
591a  322eff54     move.w   -172(a6), d1                        
591e  926eff50     sub.w    -176(a6), d1                        
5922  48c1         ext.l    d1                                  
5924  4ebaa812     jsr      $138(pc)                            ; pc -> 0138
5928  2001         move.l   d1, d0                              
592a  223c00000c4e move.l   #3150, d1                           
5930  c141         exg.l    d0, d1                              
5932  4ebaa844     jsr      $178(pc)                            ; pc -> 0178
5936  2001         move.l   d1, d0                              
5938  3f00         move.w   d0, -(a7)                           
593a  a8a9         _InsetRect                                   ; trap $a8a9
593c  41eeff70     lea.l    -144(a6), a0                        
5940  202efff0     move.l   -16(a6), d0                         
5944  e588         lsl.l    #2, d0                              
5946  d1c0         adda.l   d0, a0                              
5948  0c9000000258 cmpi.l   #600, (a0)                          
594e  6c00007a     bge.w    $59ca                               
5952  486eff50     pea.l    -176(a6)                            
5956  41eeff98     lea.l    -104(a6), a0                        
595a  202efff0     move.l   -16(a6), d0                         
595e  e588         lsl.l    #2, d0                              
5960  d1c0         adda.l   d0, a0                              
5962  302eff56     move.w   -170(a6), d0                        
5966  0440000f     subi.w   #15, d0                             
596a  d06eff52     add.w    -174(a6), d0                        
596e  0440000f     subi.w   #15, d0                             
5972  e240         asr.w    #1, d0                              
5974  48c0         ext.l    d0                                  
5976  2210         move.l   (a0), d1                            
5978  9280         sub.l    d0, d1                              
597a  3f01         move.w   d1, -(a7)                           
597c  302eff54     move.w   -172(a6), d0                        
5980  48c0         ext.l    d0                                  
5982  222debd2     move.l   -$142e(a5), d1                      
5986  9280         sub.l    d0, d1                              
5988  41eeffc0     lea.l    -64(a6), a0                         
598c  202efff0     move.l   -16(a6), d0                         
5990  e588         lsl.l    #2, d0                              
5992  d1c0         adda.l   d0, a0                              
5994  203c00000c4e move.l   #3150, d0                           
599a  9090         sub.l    (a0), d0                            
599c  243c0000000f move.l   #15, d2                             
59a2  c541         exg.l    d2, d1                              
59a4  4ebaa792     jsr      $138(pc)                            ; pc -> 0138
59a8  2001         move.l   d1, d0                              
59aa  2202         move.l   d2, d1                              
59ac  243c00000c4e move.l   #3150, d2                           
59b2  c541         exg.l    d2, d1                              
59b4  c141         exg.l    d0, d1                              
59b6  4ebaa7c0     jsr      $178(pc)                            ; pc -> 0178
59ba  2001         move.l   d1, d0                              
59bc  2202         move.l   d2, d1                              
59be  5480         addq.l   #2, d0                              
59c0  d280         add.l    d0, d1                              
59c2  3f01         move.w   d1, -(a7)                           
59c4  a8a8         _OffsetRect                                  ; trap $a8a8
59c6  4efa0072     jmp      $5a3a(pc)                           ; pc -> 5a3a
59ca  486eff50     pea.l    -176(a6)                            
59ce  41eeff98     lea.l    -104(a6), a0                        
59d2  202efff0     move.l   -16(a6), d0                         
59d6  e588         lsl.l    #2, d0                              
59d8  d1c0         adda.l   d0, a0                              
59da  302eff56     move.w   -170(a6), d0                        
59de  5f40         subq.w   #7, d0                              
59e0  d06eff52     add.w    -174(a6), d0                        
59e4  5f40         subq.w   #7, d0                              
59e6  e240         asr.w    #1, d0                              
59e8  48c0         ext.l    d0                                  
59ea  2210         move.l   (a0), d1                            
59ec  9280         sub.l    d0, d1                              
59ee  3f01         move.w   d1, -(a7)                           
59f0  302eff54     move.w   -172(a6), d0                        
59f4  48c0         ext.l    d0                                  
59f6  222debd2     move.l   -$142e(a5), d1                      
59fa  9280         sub.l    d0, d1                              
59fc  41eeffc0     lea.l    -64(a6), a0                         
5a00  202efff0     move.l   -16(a6), d0                         
5a04  e588         lsl.l    #2, d0                              
5a06  d1c0         adda.l   d0, a0                              
5a08  203c00000c4e move.l   #3150, d0                           
5a0e  9090         sub.l    (a0), d0                            
5a10  243c00000007 move.l   #7, d2                              
5a16  c541         exg.l    d2, d1                              
5a18  4ebaa71e     jsr      $138(pc)                            ; pc -> 0138
5a1c  2001         move.l   d1, d0                              
5a1e  2202         move.l   d2, d1                              
5a20  243c00000c4e move.l   #3150, d2                           
5a26  c541         exg.l    d2, d1                              
5a28  c141         exg.l    d0, d1                              
5a2a  4ebaa74c     jsr      $178(pc)                            ; pc -> 0178
5a2e  2001         move.l   d1, d0                              
5a30  2202         move.l   d2, d1                              
5a32  5480         addq.l   #2, d0                              
5a34  d280         add.l    d0, d1                              
5a36  3f01         move.w   d1, -(a7)                           
5a38  a8a8         _OffsetRect                                  ; trap $a8a8
5a3a  4227         clr.b    -(a7)                               
5a3c  486eff50     pea.l    -176(a6)                            
5a40  2f2deafc     move.l   -$1504(a5), -(a7)                   
5a44  a8e9         _RectInRgn                                   ; trap $a8e9
5a46  101f         move.b   (a7)+, d0                           
5a48  4a00         tst.b    d0                                  
5a4a  6712         beq.b    $5a5e                               
5a4c  302eff50     move.w   -176(a6), d0                        
5a50  48c0         ext.l    d0                                  
5a52  b0adebd2     cmp.l    -$142e(a5), d0                      
5a56  6c06         bge.b    $5a5e                               
5a58  103c0001     move.b   #1, d0                              
5a5c  6002         bra.b    $5a60                               
5a5e  4200         clr.b    d0                                  
5a60  4a00         tst.b    d0                                  
5a62  6700000c     beq.w    $5a70                               
5a66  2f2eff58     move.l   -168(a6), -(a7)                     
5a6a  486eff50     pea.l    -176(a6)                            
5a6e  a8f6         _DrawPicture                                 ; trap $a8f6
5a70  202efff8     move.l   -8(a6), d0                          
5a74  4ebac668     jsr      $20de(pc)                           ; pc -> 20de
5a78  2f2eff3a     move.l   -198(a6), -(a7)                     
5a7c  a873         _SetPort                                     ; trap $a873
5a7e  4efafdf4     jmp      $5874(pc)                           ; pc -> 5874
5a82  4a2deb71     tst.b    -$148f(a5)                          
5a86  67000024     beq.w    $5aac                               
5a8a  486eff50     pea.l    -176(a6)                            
5a8e  4267         clr.w    -(a7)                               
5a90  3f2debd4     move.w   -$142c(a5), -(a7)                   
5a94  3f3c01fe     move.w   #510, -(a7)                         
5a98  3f3c0045     move.w   #69, -(a7)                          
5a9c  a8a7         _SetRect                                     ; trap $a8a7
5a9e  486eff50     pea.l    -176(a6)                            
5aa2  486deb28     pea.l    -$14d8(a5)                          
5aa6  a8a5         _FillRect                                    ; trap $a8a5
5aa8  4eba0202     jsr      $5cac(pc)                           ; pc -> 5cac
5aac  486eff42     pea.l    -190(a6)                            
5ab0  a875         _SetPortBits                                 ; trap $a875
5ab2  486dec08     pea.l    -$13f8(a5)                          
5ab6  206eff3a     movea.l  -198(a6), a0                        
5aba  5488         addq.l   #2, a0                              
5abc  2f08         move.l   a0, -(a7)                           
5abe  486dec0e     pea.l    -$13f2(a5)                          
5ac2  486dec0e     pea.l    -$13f2(a5)                          
5ac6  4267         clr.w    -(a7)                               
5ac8  42a7         clr.l    -(a7)                               
5aca  a8ec         _CopyBits                                    ; trap $a8ec
5acc  1b7c00fffde9 move.b   #255, -$217(a5)                     
5ad2  4efa00fa     jmp      $5bce(pc)                           ; pc -> 5bce
5ad6  206efff8     movea.l  -8(a6), a0                          
5ada  0ca800001194 cmpi.l   #4500, 932(a0)                      
5ae2  6d14         blt.b    $5af8                               
5ae4  226efff8     movea.l  -8(a6), a1                          
5ae8  0ca9000013ec cmpi.l   #5100, 932(a1)                      
5af0  6c06         bge.b    $5af8                               
5af2  103c0001     move.b   #1, d0                              
5af6  6002         bra.b    $5afa                               
5af8  4200         clr.b    d0                                  
5afa  4a00         tst.b    d0                                  
5afc  6708         beq.b    $5b06                               
5afe  246efff8     movea.l  -8(a6), a2                          
5b02  4a2a0412     tst.b    1042(a2)                            
5b06  67000060     beq.w    $5b68                               
5b0a  2f2deb7e     move.l   -$1482(a5), -(a7)                   
5b0e  a873         _SetPort                                     ; trap $a873
5b10  486eff50     pea.l    -176(a6)                            
5b14  4267         clr.w    -(a7)                               
5b16  3f2debd4     move.w   -$142c(a5), -(a7)                   
5b1a  3f3c01fe     move.w   #510, -(a7)                         
5b1e  3f3c0045     move.w   #69, -(a7)                          
5b22  a8a7         _SetRect                                     ; trap $a8a7
5b24  486eff50     pea.l    -176(a6)                            
5b28  486deb28     pea.l    -$14d8(a5)                          
5b2c  a8a5         _FillRect                                    ; trap $a8a5
5b2e  486eff50     pea.l    -176(a6)                            
5b32  4267         clr.w    -(a7)                               
5b34  4267         clr.w    -(a7)                               
5b36  3f3c01fe     move.w   #510, -(a7)                         
5b3a  3f2debd4     move.w   -$142c(a5), -(a7)                   
5b3e  a8a7         _SetRect                                     ; trap $a8a7
5b40  4a2debd8     tst.b    -$1428(a5)                          
5b44  67000010     beq.w    $5b56                               
5b48  486eff50     pea.l    -176(a6)                            
5b4c  486deb30     pea.l    -$14d0(a5)                          
5b50  a8a5         _FillRect                                    ; trap $a8a5
5b52  4efa000c     jmp      $5b60(pc)                           ; pc -> 5b60
5b56  486eff50     pea.l    -176(a6)                            
5b5a  486deb20     pea.l    -$14e0(a5)                          
5b5e  a8a5         _FillRect                                    ; trap $a8a5
5b60  4eba014a     jsr      $5cac(pc)                           ; pc -> 5cac
5b64  4efa0068     jmp      $5bce(pc)                           ; pc -> 5bce
5b68  4a2dfde9     tst.b    -$217(a5)                           
5b6c  67000060     beq.w    $5bce                               
5b70  2f2eff3a     move.l   -198(a6), -(a7)                     
5b74  a873         _SetPort                                     ; trap $a873
5b76  422dfde9     clr.b    -$217(a5)                           
5b7a  4a2deb71     tst.b    -$148f(a5)                          
5b7e  67000018     beq.w    $5b98                               
5b82  486eff50     pea.l    -176(a6)                            
5b86  4267         clr.w    -(a7)                               
5b88  4267         clr.w    -(a7)                               
5b8a  3f3c01fc     move.w   #508, -(a7)                         
5b8e  3f2debd4     move.w   -$142c(a5), -(a7)                   
5b92  a8a7         _SetRect                                     ; trap $a8a7
5b94  4efa0014     jmp      $5baa(pc)                           ; pc -> 5baa
5b98  486eff50     pea.l    -176(a6)                            
5b9c  4267         clr.w    -(a7)                               
5b9e  4267         clr.w    -(a7)                               
5ba0  3f3c01fc     move.w   #508, -(a7)                         
5ba4  3f3c0045     move.w   #69, -(a7)                          
5ba8  a8a7         _SetRect                                     ; trap $a8a7
5baa  4a2debd8     tst.b    -$1428(a5)                          
5bae  67000010     beq.w    $5bc0                               
5bb2  486eff50     pea.l    -176(a6)                            
5bb6  486deb30     pea.l    -$14d0(a5)                          
5bba  a8a5         _FillRect                                    ; trap $a8a5
5bbc  4efa000c     jmp      $5bca(pc)                           ; pc -> 5bca
5bc0  486eff50     pea.l    -176(a6)                            
5bc4  486deb20     pea.l    -$14e0(a5)                          
5bc8  a8a5         _FillRect                                    ; trap $a8a5
5bca  4eba00e0     jsr      $5cac(pc)                           ; pc -> 5cac
5bce  4e5e         unlk     a6                                  
5bd0  588f         addq.l   #4, a7                              
5bd2  4e75         rts                                          

; ---- CODE1:5bd4 ----
5bd4  42a7         clr.l    -(a7)                               
5bd6  4e56fff0     link.w   a6, #65520                          
5bda  48ee0003fff4 movem.l  d0-d1, -12(a6)                      
5be0  2d6efff8fff0 move.l   -8(a6), -16(a6)                     
5be6  202efff0     move.l   -16(a6), d0                         
5bea  b0adeb9a     cmp.l    -$1466(a5), d0                      
5bee  6c0000a8     bge.w    $5c98                               
5bf2  4efa0010     jmp      $5c04(pc)                           ; pc -> 5c04
5bf6  52aefff0     addq.l   #1, -16(a6)                         
5bfa  202efff0     move.l   -16(a6), d0                         
5bfe  5380         subq.l   #1, d0                              
5c00  4efaffe4     jmp      $5be6(pc)                           ; pc -> 5be6
5c04  206efff4     movea.l  -12(a6), a0                         
5c08  202efff0     move.l   -16(a6), d0                         
5c0c  5280         addq.l   #1, d0                              
5c0e  223c0000000c move.l   #12, d1                             
5c14  4ebaa522     jsr      $138(pc)                            ; pc -> 0138
5c18  d1c1         adda.l   d1, a0                              
5c1a  226efff4     movea.l  -12(a6), a1                         
5c1e  202efff0     move.l   -16(a6), d0                         
5c22  223c0000000c move.l   #12, d1                             
5c28  4ebaa50e     jsr      $138(pc)                            ; pc -> 0138
5c2c  d3c1         adda.l   d1, a1                              
5c2e  2368004e004e move.l   78(a0), 78(a1)                      
5c34  206efff4     movea.l  -12(a6), a0                         
5c38  202efff0     move.l   -16(a6), d0                         
5c3c  5280         addq.l   #1, d0                              
5c3e  223c0000000c move.l   #12, d1                             
5c44  4ebaa4f2     jsr      $138(pc)                            ; pc -> 0138
5c48  d1c1         adda.l   d1, a0                              
5c4a  226efff4     movea.l  -12(a6), a1                         
5c4e  202efff0     move.l   -16(a6), d0                         
5c52  223c0000000c move.l   #12, d1                             
5c58  4ebaa4de     jsr      $138(pc)                            ; pc -> 0138
5c5c  d3c1         adda.l   d1, a1                              
5c5e  236800520052 move.l   82(a0), 82(a1)                      
5c64  206efff4     movea.l  -12(a6), a0                         
5c68  202efff0     move.l   -16(a6), d0                         
5c6c  5280         addq.l   #1, d0                              
5c6e  223c0000000c move.l   #12, d1                             
5c74  4ebaa4c2     jsr      $138(pc)                            ; pc -> 0138
5c78  d1c1         adda.l   d1, a0                              
5c7a  226efff4     movea.l  -12(a6), a1                         
5c7e  202efff0     move.l   -16(a6), d0                         
5c82  223c0000000c move.l   #12, d1                             
5c88  4ebaa4ae     jsr      $138(pc)                            ; pc -> 0138
5c8c  d3c1         adda.l   d1, a1                              
5c8e  2368004a004a move.l   74(a0), 74(a1)                      
5c94  4efaff60     jmp      $5bf6(pc)                           ; pc -> 5bf6
5c98  206efff4     movea.l  -12(a6), a0                         
5c9c  116deb9d0001 move.b   -$1463(a5), 1(a0)                   
5ca2  53adeb9a     subq.l   #1, -$1466(a5)                      
5ca6  4e5e         unlk     a6                                  
5ca8  588f         addq.l   #4, a7                              
5caa  4e75         rts                                          

; ---- CODE1:5cac ----
5cac  42a7         clr.l    -(a7)                               
5cae  4e56fffc     link.w   a6, #65532                          
5cb2  3f3c00d6     move.w   #214, -(a7)                         
5cb6  3f3c003d     move.w   #61, -(a7)                          
5cba  a893         _MoveTo                                      ; trap $a893
5cbc  3f3c00f5     move.w   #245, -(a7)                         
5cc0  3f3c003d     move.w   #61, -(a7)                          
5cc4  a891         _LineTo                                      ; trap $a891
5cc6  3f3c0103     move.w   #259, -(a7)                         
5cca  3f3c003d     move.w   #61, -(a7)                          
5cce  a893         _MoveTo                                      ; trap $a893
5cd0  3f3c0122     move.w   #290, -(a7)                         
5cd4  3f3c003d     move.w   #61, -(a7)                          
5cd8  a891         _LineTo                                      ; trap $a891
5cda  3f3c00fc     move.w   #252, -(a7)                         
5cde  3f3c0035     move.w   #53, -(a7)                          
5ce2  a893         _MoveTo                                      ; trap $a893
5ce4  3f3c00fc     move.w   #252, -(a7)                         
5ce8  3f3c0026     move.w   #38, -(a7)                          
5cec  a891         _LineTo                                      ; trap $a891
5cee  3f3c00f6     move.w   #246, -(a7)                         
5cf2  3f3c002e     move.w   #46, -(a7)                          
5cf6  a893         _MoveTo                                      ; trap $a893
5cf8  3f3c0102     move.w   #258, -(a7)                         
5cfc  3f3c002e     move.w   #46, -(a7)                          
5d00  a891         _LineTo                                      ; trap $a891
5d02  3f3c00ea     move.w   #234, -(a7)                         
5d06  3f3c0038     move.w   #56, -(a7)                          
5d0a  a893         _MoveTo                                      ; trap $a893
5d0c  3f3c00ea     move.w   #234, -(a7)                         
5d10  3f3c0042     move.w   #66, -(a7)                          
5d14  a891         _LineTo                                      ; trap $a891
5d16  3f3c010d     move.w   #269, -(a7)                         
5d1a  3f3c0042     move.w   #66, -(a7)                          
5d1e  a893         _MoveTo                                      ; trap $a893
5d20  3f3c010d     move.w   #269, -(a7)                         
5d24  3f3c0038     move.w   #56, -(a7)                          
5d28  a891         _LineTo                                      ; trap $a891
5d2a  3f3c00e0     move.w   #224, -(a7)                         
5d2e  3f3c003a     move.w   #58, -(a7)                          
5d32  a893         _MoveTo                                      ; trap $a893
5d34  3f3c00e0     move.w   #224, -(a7)                         
5d38  3f3c0040     move.w   #64, -(a7)                          
5d3c  a891         _LineTo                                      ; trap $a891
5d3e  3f3c0117     move.w   #279, -(a7)                         
5d42  3f3c003a     move.w   #58, -(a7)                          
5d46  a893         _MoveTo                                      ; trap $a893
5d48  3f3c0117     move.w   #279, -(a7)                         
5d4c  3f3c0040     move.w   #64, -(a7)                          
5d50  a891         _LineTo                                      ; trap $a891
5d52  4e5e         unlk     a6                                  
5d54  588f         addq.l   #4, a7                              
5d56  4e75         rts                                          

; ---- CODE1:5d58 ----
5d58  42a7         clr.l    -(a7)                               
5d5a  4e56fef2     link.w   a6, #65266                          
5d5e  2d40fff8     move.l   d0, -8(a6)                          
5d62  42a7         clr.l    -(a7)                               
5d64  3f3c1b58     move.w   #7000, -(a7)                        
5d68  42a7         clr.l    -(a7)                               
5d6a  2f3cffffffff move.l   #4294967295, -(a7)                  
5d70  a97c         _GetNewDialog                                ; trap $a97c
5d72  205f         movea.l  (a7)+, a0                           
5d74  2d48fff4     move.l   a0, -12(a6)                         
5d78  202efff8     move.l   -8(a6), d0                          
5d7c  4ebaa470     jsr      $1ee(pc)                            ; pc -> 01ee
5d80  2f08         move.l   a0, -(a7)                           
5d82  42a7         clr.l    -(a7)                               
5d84  42a7         clr.l    -(a7)                               
5d86  42a7         clr.l    -(a7)                               
5d88  a98b         _ParamText                                   ; trap $a98b
5d8a  202efff8     move.l   -8(a6), d0                          
5d8e  4ebaa47a     jsr      $20a(pc)                            ; pc -> 020a
5d92  42a7         clr.l    -(a7)                               
5d94  486efff2     pea.l    -14(a6)                             
5d98  a991         _ModalDialog                                 ; trap $a991
5d9a  2f2efff4     move.l   -12(a6), -(a7)                      
5d9e  a983         _DisposDialog                                ; trap $a983
5da0  4e5e         unlk     a6                                  
5da2  588f         addq.l   #4, a7                              
5da4  4e75         rts                                          

; ---- CODE1:5da6 ----
5da6  42a7         clr.l    -(a7)                               
5da8  4e56fff4     link.w   a6, #65524                          
5dac  2d40fff8     move.l   d0, -8(a6)                          
5db0  42aefff4     clr.l    -12(a6)                             
5db4  52aefff4     addq.l   #1, -12(a6)                         
5db8  202efff4     move.l   -12(a6), d0                         
5dbc  5380         subq.l   #1, d0                              
5dbe  206efff8     movea.l  -8(a6), a0                          
5dc2  d1c0         adda.l   d0, a0                              
5dc4  4a10         tst.b    (a0)                                
5dc6  67000006     beq.w    $5dce                               
5dca  4efaffe8     jmp      $5db4(pc)                           ; pc -> 5db4
5dce  202efff4     move.l   -12(a6), d0                         
5dd2  5380         subq.l   #1, d0                              
5dd4  4e5e         unlk     a6                                  
5dd6  588f         addq.l   #4, a7                              
5dd8  4e75         rts                                          

; ---- CODE1:5dda ----
5dda  42a7         clr.l    -(a7)                               
5ddc  4e56fff4     link.w   a6, #65524                          
5de0  48ee0003fff4 movem.l  d0-d1, -12(a6)                      
5de6  52aefff8     addq.l   #1, -8(a6)                          
5dea  206efff8     movea.l  -8(a6), a0                          
5dee  52aefff4     addq.l   #1, -12(a6)                         
5df2  226efff4     movea.l  -12(a6), a1                         
5df6  1368ffffffff move.b   -1(a0), -1(a1)                      
5dfc  4a28ffff     tst.b    -1(a0)                              
5e00  67000006     beq.w    $5e08                               
5e04  4efaffe0     jmp      $5de6(pc)                           ; pc -> 5de6
5e08  4e5e         unlk     a6                                  
5e0a  588f         addq.l   #4, a7                              
5e0c  4e75         rts                                          

; ---- CODE1:5e0e ----
5e0e  42a7         clr.l    -(a7)                               
5e10  4e56ffec     link.w   a6, #65516                          
5e14  48ee0003fff4 movem.l  d0-d1, -12(a6)                      
5e1a  42aeffec     clr.l    -20(a6)                             
5e1e  42aefff0     clr.l    -16(a6)                             
5e22  206efff4     movea.l  -12(a6), a0                         
5e26  d1eefff0     adda.l   -16(a6), a0                         
5e2a  4a10         tst.b    (a0)                                
5e2c  67000010     beq.w    $5e3e                               
5e30  52aefff0     addq.l   #1, -16(a6)                         
5e34  202efff0     move.l   -16(a6), d0                         
5e38  5380         subq.l   #1, d0                              
5e3a  4efaffe6     jmp      $5e22(pc)                           ; pc -> 5e22
5e3e  52aeffec     addq.l   #1, -20(a6)                         
5e42  202effec     move.l   -20(a6), d0                         
5e46  5380         subq.l   #1, d0                              
5e48  206efff8     movea.l  -8(a6), a0                          
5e4c  d1c0         adda.l   d0, a0                              
5e4e  52aefff0     addq.l   #1, -16(a6)                         
5e52  202efff0     move.l   -16(a6), d0                         
5e56  5380         subq.l   #1, d0                              
5e58  226efff4     movea.l  -12(a6), a1                         
5e5c  d3c0         adda.l   d0, a1                              
5e5e  1290         move.b   (a0), (a1)                          
5e60  4a10         tst.b    (a0)                                
5e62  67000006     beq.w    $5e6a                               
5e66  4efaffd6     jmp      $5e3e(pc)                           ; pc -> 5e3e
5e6a  4e5e         unlk     a6                                  
5e6c  588f         addq.l   #4, a7                              
5e6e  4e75         rts                                          

; ---- CODE1:5e70 ----
5e70  48e71810     movem.l  d3-d4/a3, -(a7)                     
5e74  2642         movea.l  d2, a3                              
5e76  2601         move.l   d1, d3                              
5e78  720f         moveq    #15, d1                             
5e7a  4267         clr.w    -(a7)                               
5e7c  51c9fffc     dbra     d1, $5e7a                           
5e80  4ebaa36c     jsr      $1ee(pc)                            ; pc -> 01ee
5e84  2f480012     move.l   a0, 18(a7)                          
5e88  3f430016     move.w   d3, 22(a7)                          
5e8c  1f7c0003001b move.b   #3, 27(a7)                          
5e92  204f         movea.l  a7, a0                              
5e94  a000         _Open                                        ; trap $a000
5e96  38280010     move.w   16(a0), d4                          
5e9a  36a80018     move.w   24(a0), (a3)                        
5e9e  202f0012     move.l   18(a7), d0                          
5ea2  4ebaa366     jsr      $20a(pc)                            ; pc -> 020a
5ea6  3004         move.w   d4, d0                              
5ea8  dffc00000020 adda.l   #32, a7                             
5eae  4cdf0818     movem.l  (a7)+, d3-d4/a3                     
5eb2  4e75         rts                                          

; ---- CODE1:5eb4 ----
5eb4  48e70008     movem.l  a4, -(a7)                           
5eb8  7618         moveq    #24, d3                             
5eba  4267         clr.w    -(a7)                               
5ebc  51cbfffc     dbra     d3, $5eba                           
5ec0  3f400018     move.w   d0, 24(a7)                          
5ec4  2f410024     move.l   d1, 36(a7)                          
5ec8  2f420020     move.l   d2, 32(a7)                          
5ecc  204f         movea.l  a7, a0                              
5ece  a002         _Read                                        ; trap $a002
5ed0  30280010     move.w   16(a0), d0                          
5ed4  dffc00000032 adda.l   #50, a7                             
5eda  4cdf1000     movem.l  (a7)+, a4                           
5ede  4e75         rts                                          

; ---- CODE1:5ee0 ----
5ee0  48e70008     movem.l  a4, -(a7)                           
5ee4  7618         moveq    #24, d3                             
5ee6  4267         clr.w    -(a7)                               
5ee8  51cbfffc     dbra     d3, $5ee6                           
5eec  3f400018     move.w   d0, 24(a7)                          
5ef0  2f410024     move.l   d1, 36(a7)                          
5ef4  2f420020     move.l   d2, 32(a7)                          
5ef8  204f         movea.l  a7, a0                              
5efa  a003         _Write                                       ; trap $a003
5efc  dffc00000032 adda.l   #50, a7                             
5f02  4cdf1000     movem.l  (a7)+, a4                           
5f06  4e75         rts                                          

; ---- CODE1:5f08 ----
5f08  760c         moveq    #12, d3                             
5f0a  4267         clr.w    -(a7)                               
5f0c  51cbfffc     dbra     d3, $5f0a                           
5f10  3f400018     move.w   d0, 24(a7)                          
5f14  204f         movea.l  a7, a0                              
5f16  a001         _Close                                       ; trap $a001
5f18  dffc0000001a adda.l   #26, a7                             
5f1e  4e75         rts                                          

; ---- CODE1:5f20 ----
5f20  2f03         move.l   d3, -(a7)                           
5f22  7618         moveq    #24, d3                             
5f24  4267         clr.w    -(a7)                               
5f26  51cbfffc     dbra     d3, $5f24                           
5f2a  3f400018     move.w   d0, 24(a7)                          
5f2e  3f41002c     move.w   d1, 44(a7)                          
5f32  2f42002e     move.l   d2, 46(a7)                          
5f36  204f         movea.l  a7, a0                              
5f38  a044         _SetFPos                                     ; trap $a044
5f3a  30280010     move.w   16(a0), d0                          
5f3e  dffc00000032 adda.l   #50, a7                             
5f44  261f         move.l   (a7)+, d3                           
5f46  4e75         rts                                          

; ---- CODE1:5f48 ----
5f48  2040         movea.l  d0, a0                              
5f4a  2241         movea.l  d1, a1                              
5f4c  2010         move.l   (a0), d0                            
5f4e  2091         move.l   (a1), (a0)                          
5f50  2280         move.l   d0, (a1)                            
5f52  4e75         rts                                          
5f54  000000ae     ori.b    #174, d0                            
5f58  015c         bchg.b   d0, (a4)+                           
5f5a  020b         dc.w $020b                                   
5f5c  02b903670415 andi.l   #57082901, $4c2056f.l               
5f66  061c06c8     addi.b   #200, (a4)+                         
5f6a  0774081f     bchg.b   d3, $1f(a4, d0.l)                   
5f6e  08c9         dc.w $08c9                                   
5f70  09730a1c     bchg.b   d4, $1c(a3, d0.l)                   
5f74  0ac4         dc.w $0ac4                                   
5f76  0b6b0c12     bchg.b   d5, 3090(a3)                        
5f7a  0cb70d5c0dff cmpi.l   #224136703, -$5e(a7, d0.l)          
5f82  0f43         bchg.b   d7, d3                              
5f84  0fe3         bset.b   d7, -(a3)                           
5f86  1082         move.b   d2, (a0)                            
5f88  111f         move.b   (a7)+, -(a0)                        
5f8a  11bb125612f0 move.b   $5fe2(pc, d1.w), -$10(a0, d1.w)     ; pc -> 5fe2
5f90  1387141e     move.b   d7, $1e(a1, d1.w)                   
5f94  14b31546     move.b   ([a3]), (a2)                        
5f98  15d7         dc.w $15d7                                   
5f9a  1667         dc.w $1667                                   
5f9c  16f51782180c move.b   ([, d1.w * 8], $180c), (a3)+        
5fa2  1895         move.b   (a5), (a4)                          
5fa4  191b         move.b   (a3)+, -(a4)                        
5fa6  19a01a23     move.b   -(a0), $23(a4, d1.l)                
5faa  1aa3         move.b   -(a3), (a5)                         
5fac  1b22         move.b   -(a2), -(a5)                        
5fae  1b9f1c19     move.b   (a7)+, $19(a5, d1.l)                
5fb2  1c91         move.b   (a1), (a6)                          
5fb4  1d07         move.b   d7, -(a6)                           
5fb6  1d7b1dec1e5b move.b   $1e5b(invalid.w), 7880(a6)          
5fbe  1f321f9a1fff move.b   ([, d1.l * 8], $1fff), -(a7)        
5fc4  2062         movea.l  -(a2), a0                           
5fc6  20c2         move.l   d2, (a0)+                           
5fc8  2120         move.l   -(a0), -(a0)                        
5fca  217b21d4222a move.l   (invalid.w), 8746(a0)               
5fd0  227d         dc.w $227d                                   
5fd2  22ce         move.l   a6, (a1)+                           
5fd4  231b         move.l   (a3)+, -(a1)                        
5fd6  236723af     move.l   -(a7), 9135(a1)                     
5fda  23f524372477 move.l   $37(a5, d2.w), $247724b4.l          
5fe2  24ef2526     move.l   9510(a7), (a2)+                     
5fe6  255b258c     move.l   (a3)+, 9612(a2)                     
5fea  25bb25e6260f move.l   ([$85fb]), $35(a2, d2.w)            
5ff2  2658         movea.l  (a0)+, a3                           
5ff4  26782694     movea.l  $2694.w, a3                         
5ff8  26ae26c5     move.l   9925(a6), (a3)                      
5ffc  26d9         move.l   (a1)+, (a3)+                        
5ffe  26e926f7     move.l   9975(a1), (a3)+                     
6002  2702         move.l   d2, -(a3)                           
6004  2709         move.l   a1, -(a3)                           
6006  270e         move.l   a6, -(a3)                           
6008  2710         move.l   (a0), -(a3)                         

; ---- CODE1:600a ----
600a  103900400009 move.b   $400009.l, d0                       
6010  6b000006     bmi.w    $6018                               
6014  4280         clr.l    d0                                  
6016  6006         bra.b    $601e                               
6018  203cffffffff move.l   #4294967295, d0                     
601e  4e75         rts                                          
6020  4d696e657320 dc.b "Mines laid successfully.  Return to allied area to complete your mission." 
606a  596f75722074 dc.b "Your time to complete this mission has expired.  If you wish, radio for a new mission." 
60c1  556e7469746c dc.b "Untitled"                              
60ca  4d4159444159 dc.b "MAYDAY... MAYDAY... SUBTENDER UNDER HEAVY ATTACK" 
60fb  4f682c20736f dc.b "Oh, so that's where you left that mine!" 
6123  526573637565 dc.b "Rescue successful.  Return to allied area to complete your mission." 
6167  536f7272792c dc.b "Sorry, you and your crew have expired due to the lack of oxygen!" 
61a8  52756e6e696e dc.b "Running into ships can be hazardous to your health!" 
