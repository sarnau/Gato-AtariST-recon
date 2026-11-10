
; ---- CODE6:0000 ----
0000  42a7         clr.l    -(a7)                               
0002  4e56ffea     link.w   a6, #65514                          
0006  48ee0003fff4 movem.l  d0-d1, -12(a6)                      
000c  422effea     clr.b    -22(a6)                             
0010  202efff8     move.l   -8(a6), d0                          
0014  41eefff2     lea.l    -14(a6), a0                         
0018  2208         move.l   a0, d1                              
001a  4ead007a     jsr      $7a(a5)                             ; -> CODE1:2ed8 (jt 11)
001e  42a7         clr.l    -(a7)                               
0020  3f3c1388     move.w   #5000, -(a7)                        
0024  42a7         clr.l    -(a7)                               
0026  2f3cffffffff move.l   #4294967295, -(a7)                  
002c  a97c         _GetNewDialog                                ; trap $a97c
002e  205f         movea.l  (a7)+, a0                           
0030  2d48ffee     move.l   a0, -18(a6)                         
0034  41eefff2     lea.l    -14(a6), a0                         
0038  2008         move.l   a0, d0                              
003a  4ead00a2     jsr      $a2(a5)                             ; -> CODE1:01ee (jt 16)
003e  2f08         move.l   a0, -(a7)                           
0040  42a7         clr.l    -(a7)                               
0042  42a7         clr.l    -(a7)                               
0044  42a7         clr.l    -(a7)                               
0046  a98b         _ParamText                                   ; trap $a98b
0048  41eefff2     lea.l    -14(a6), a0                         
004c  2008         move.l   a0, d0                              
004e  4ead0032     jsr      $32(a5)                             ; -> CODE1:020a (jt 2)
0052  42a7         clr.l    -(a7)                               
0054  486effec     pea.l    -20(a6)                             
0058  a991         _ModalDialog                                 ; trap $a991
005a  302effec     move.w   -20(a6), d0                         
005e  4efa002c     jmp      $8c(pc)                             ; pc -> 008c
0062  202efff4     move.l   -12(a6), d0                         
0066  222efff8     move.l   -8(a6), d1                          
006a  4eba01f0     jsr      $25c(pc)                            ; pc -> 025c
006e  1d7c00ffffea move.b   #255, -22(a6)                       
0074  4efa0028     jmp      $9e(pc)                             ; pc -> 009e
0078  4efa0024     jmp      $9e(pc)                             ; pc -> 009e
007c  202efff4     move.l   -12(a6), d0                         
0080  222efff8     move.l   -8(a6), d1                          
0084  4eba00fa     jsr      $180(pc)                            ; pc -> 0180
0088  4efa0014     jmp      $9e(pc)                             ; pc -> 009e
008c  0c400001     cmpi.w   #1, d0                              
0090  67d0         beq.b    $62                                 
0092  0c400002     cmpi.w   #2, d0                              
0096  67e0         beq.b    $78                                 
0098  0c400003     cmpi.w   #3, d0                              
009c  67de         beq.b    $7c                                 
009e  2f2effee     move.l   -18(a6), -(a7)                      
00a2  a983         _DisposDialog                                ; trap $a983
00a4  102effea     move.b   -22(a6), d0                         
00a8  4e5e         unlk     a6                                  
00aa  588f         addq.l   #4, a7                              
00ac  4e75         rts                                          

; ---- CODE6:00ae ----
00ae  42a7         clr.l    -(a7)                               
00b0  4e56fff6     link.w   a6, #65526                          
00b4  42a7         clr.l    -(a7)                               
00b6  3f3c138b     move.w   #5003, -(a7)                        
00ba  42a7         clr.l    -(a7)                               
00bc  2f3cffffffff move.l   #4294967295, -(a7)                  
00c2  a97c         _GetNewDialog                                ; trap $a97c
00c4  205f         movea.l  (a7)+, a0                           
00c6  2d48fff8     move.l   a0, -8(a6)                          
00ca  42a7         clr.l    -(a7)                               
00cc  486efff6     pea.l    -10(a6)                             
00d0  a991         _ModalDialog                                 ; trap $a991
00d2  302efff6     move.w   -10(a6), d0                         
00d6  4efa001a     jmp      $f2(pc)                             ; pc -> 00f2
00da  2f2efff8     move.l   -8(a6), -(a7)                       
00de  a983         _DisposDialog                                ; trap $a983
00e0  4eba044c     jsr      $52e(pc)                            ; pc -> 052e
00e4  4efa0018     jmp      $fe(pc)                             ; pc -> 00fe
00e8  2f2efff8     move.l   -8(a6), -(a7)                       
00ec  a983         _DisposDialog                                ; trap $a983
00ee  4efa000e     jmp      $fe(pc)                             ; pc -> 00fe
00f2  0c400001     cmpi.w   #1, d0                              
00f6  67e2         beq.b    $da                                 
00f8  0c400002     cmpi.w   #2, d0                              
00fc  67ea         beq.b    $e8                                 
00fe  4e5e         unlk     a6                                  
0100  588f         addq.l   #4, a7                              
0102  4e75         rts                                          

; ---- CODE6:0104 ----
0104  42a7         clr.l    -(a7)                               
0106  4e56fff0     link.w   a6, #65520                          
010a  2d40fff8     move.l   d0, -8(a6)                          
010e  422efff0     clr.b    -16(a6)                             
0112  42a7         clr.l    -(a7)                               
0114  3f3c1389     move.w   #5001, -(a7)                        
0118  42a7         clr.l    -(a7)                               
011a  2f3cffffffff move.l   #4294967295, -(a7)                  
0120  a97c         _GetNewDialog                                ; trap $a97c
0122  205f         movea.l  (a7)+, a0                           
0124  2d48fff4     move.l   a0, -12(a6)                         
0128  42a7         clr.l    -(a7)                               
012a  486efff2     pea.l    -14(a6)                             
012e  a991         _ModalDialog                                 ; trap $a991
0130  302efff2     move.w   -14(a6), d0                         
0134  4efa0034     jmp      $16a(pc)                            ; pc -> 016a
0138  203c00800000 move.l   #8388608, d0                        
013e  a14d         _PurgeMem                                    ; trap $a14d
0140  203c00800000 move.l   #8388608, d0                        
0146  a04c         _CompactMem                                  ; trap $a04c
0148  202efff8     move.l   -8(a6), d0                          
014c  4281         clr.l    d1                                  
014e  4eba010c     jsr      $25c(pc)                            ; pc -> 025c
0152  1d7c00fffff0 move.b   #255, -16(a6)                       
0158  2f2dea10     move.l   -$15f0(a5), -(a7)                   
015c  3f3c0004     move.w   #4, -(a7)                           
0160  a93a         _DisableItem                                 ; trap $a93a
0162  4efa000c     jmp      $170(pc)                            ; pc -> 0170
0166  4efa0008     jmp      $170(pc)                            ; pc -> 0170
016a  0c400001     cmpi.w   #1, d0                              
016e  67c8         beq.b    $138                                
0170  2f2efff4     move.l   -12(a6), -(a7)                      
0174  a983         _DisposDialog                                ; trap $a983
0176  102efff0     move.b   -16(a6), d0                         
017a  4e5e         unlk     a6                                  
017c  588f         addq.l   #4, a7                              
017e  4e75         rts                                          

; ---- CODE6:0180 ----
0180  42a7         clr.l    -(a7)                               
0182  4e56ffee     link.w   a6, #65518                          
0186  48ee0003fff4 movem.l  d0-d1, -12(a6)                      
018c  41fa03e8     lea.l    $576(pc), a0                        ; pc -> 0576 "Game "
0190  2d48ffee     move.l   a0, -18(a6)                         
0194  102efffb     move.b   -5(a6), d0                          
0198  06000030     addi.b   #48, d0                             
019c  206effee     movea.l  -18(a6), a0                         
01a0  11400004     move.b   d0, 4(a0)                           
01a4  202effee     move.l   -18(a6), d0                         
01a8  4281         clr.l    d1                                  
01aa  41eefff2     lea.l    -14(a6), a0                         
01ae  2408         move.l   a0, d2                              
01b0  4ead0192     jsr      $192(a5)                            ; -> CODE1:5e70 (jt 46)
01b4  302efff2     move.w   -14(a6), d0                         
01b8  48c0         ext.l    d0                                  
01ba  223c00000e4a move.l   #3658, d1                           
01c0  242efff4     move.l   -12(a6), d2                         
01c4  4ead00aa     jsr      $aa(a5)                             ; -> CODE1:5ee0 (jt 17)
01c8  302efff2     move.w   -14(a6), d0                         
01cc  48c0         ext.l    d0                                  
01ce  223c00000034 move.l   #52, d1                             
01d4  41edebba     lea.l    -$1446(a5), a0                      
01d8  2408         move.l   a0, d2                              
01da  4ead00aa     jsr      $aa(a5)                             ; -> CODE1:5ee0 (jt 17)
01de  302efff2     move.w   -14(a6), d0                         
01e2  48c0         ext.l    d0                                  
01e4  223c00000028 move.l   #40, d1                             
01ea  41edeb92     lea.l    -$146e(a5), a0                      
01ee  2408         move.l   a0, d2                              
01f0  4ead00aa     jsr      $aa(a5)                             ; -> CODE1:5ee0 (jt 17)
01f4  302efff2     move.w   -14(a6), d0                         
01f8  48c0         ext.l    d0                                  
01fa  223c0000000b move.l   #11, d1                             
0200  41edfddd     lea.l    -$223(a5), a0                       
0204  2408         move.l   a0, d2                              
0206  4ead00aa     jsr      $aa(a5)                             ; -> CODE1:5ee0 (jt 17)
020a  302efff2     move.w   -14(a6), d0                         
020e  48c0         ext.l    d0                                  
0210  223c00000012 move.l   #18, d1                             
0216  41edec16     lea.l    -$13ea(a5), a0                      
021a  2408         move.l   a0, d2                              
021c  4ead00aa     jsr      $aa(a5)                             ; -> CODE1:5ee0 (jt 17)
0220  302efff2     move.w   -14(a6), d0                         
0224  48c0         ext.l    d0                                  
0226  223c000000b2 move.l   #178, d1                            
022c  41edfe4a     lea.l    -$1b6(a5), a0                       
0230  2408         move.l   a0, d2                              
0232  4ead00aa     jsr      $aa(a5)                             ; -> CODE1:5ee0 (jt 17)
0236  302efff2     move.w   -14(a6), d0                         
023a  48c0         ext.l    d0                                  
023c  223c0000001a move.l   #26, d1                             
0242  41edebee     lea.l    -$1412(a5), a0                      
0246  2408         move.l   a0, d2                              
0248  4ead00aa     jsr      $aa(a5)                             ; -> CODE1:5ee0 (jt 17)
024c  302efff2     move.w   -14(a6), d0                         
0250  48c0         ext.l    d0                                  
0252  4ead01ba     jsr      $1ba(a5)                            ; -> CODE1:5f08 (jt 51)
0256  4e5e         unlk     a6                                  
0258  588f         addq.l   #4, a7                              
025a  4e75         rts                                          

; ---- CODE6:025c ----
025c  42a7         clr.l    -(a7)                               
025e  4e56ffe6     link.w   a6, #65510                          
0262  48ee0003fff4 movem.l  d0-d1, -12(a6)                      
0268  42aeffe6     clr.l    -26(a6)                             
026c  defcfffc     adda.w   #65532, a7                          
0270  41fa0304     lea.l    $576(pc), a0                        ; pc -> 0576 "Game "
0274  2d48ffee     move.l   a0, -18(a6)                         
0278  102efffb     move.b   -5(a6), d0                          
027c  06000030     addi.b   #48, d0                             
0280  206effee     movea.l  -18(a6), a0                         
0284  11400004     move.b   d0, 4(a0)                           
0288  202effee     move.l   -18(a6), d0                         
028c  4281         clr.l    d1                                  
028e  41eefff2     lea.l    -14(a6), a0                         
0292  2408         move.l   a0, d2                              
0294  4ead0192     jsr      $192(a5)                            ; -> CODE1:5e70 (jt 46)
0298  302efff2     move.w   -14(a6), d0                         
029c  48c0         ext.l    d0                                  
029e  223c00000e4a move.l   #3658, d1                           
02a4  242efff4     move.l   -12(a6), d2                         
02a8  4ead005a     jsr      $5a(a5)                             ; -> CODE1:5eb4 (jt 7)
02ac  302efff2     move.w   -14(a6), d0                         
02b0  48c0         ext.l    d0                                  
02b2  223c00000034 move.l   #52, d1                             
02b8  41edebba     lea.l    -$1446(a5), a0                      
02bc  2408         move.l   a0, d2                              
02be  4ead005a     jsr      $5a(a5)                             ; -> CODE1:5eb4 (jt 7)
02c2  302efff2     move.w   -14(a6), d0                         
02c6  48c0         ext.l    d0                                  
02c8  223c00000028 move.l   #40, d1                             
02ce  41edeb92     lea.l    -$146e(a5), a0                      
02d2  2408         move.l   a0, d2                              
02d4  4ead005a     jsr      $5a(a5)                             ; -> CODE1:5eb4 (jt 7)
02d8  302efff2     move.w   -14(a6), d0                         
02dc  48c0         ext.l    d0                                  
02de  223c0000000b move.l   #11, d1                             
02e4  41edfddd     lea.l    -$223(a5), a0                       
02e8  2408         move.l   a0, d2                              
02ea  4ead005a     jsr      $5a(a5)                             ; -> CODE1:5eb4 (jt 7)
02ee  302efff2     move.w   -14(a6), d0                         
02f2  48c0         ext.l    d0                                  
02f4  223c00000012 move.l   #18, d1                             
02fa  41edec16     lea.l    -$13ea(a5), a0                      
02fe  2408         move.l   a0, d2                              
0300  4ead005a     jsr      $5a(a5)                             ; -> CODE1:5eb4 (jt 7)
0304  302efff2     move.w   -14(a6), d0                         
0308  48c0         ext.l    d0                                  
030a  223c000000b2 move.l   #178, d1                            
0310  41edfe4a     lea.l    -$1b6(a5), a0                       
0314  2408         move.l   a0, d2                              
0316  4ead005a     jsr      $5a(a5)                             ; -> CODE1:5eb4 (jt 7)
031a  302efff2     move.w   -14(a6), d0                         
031e  48c0         ext.l    d0                                  
0320  223c0000001a move.l   #26, d1                             
0326  41edebee     lea.l    -$1412(a5), a0                      
032a  2408         move.l   a0, d2                              
032c  4ead005a     jsr      $5a(a5)                             ; -> CODE1:5eb4 (jt 7)
0330  302efff2     move.w   -14(a6), d0                         
0334  48c0         ext.l    d0                                  
0336  4ead01ba     jsr      $1ba(a5)                            ; -> CODE1:5f08 (jt 51)
033a  422dfde9     clr.b    -$217(a5)                           
033e  206efff4     movea.l  -12(a6), a0                         
0342  4a2805bd     tst.b    1469(a0)                            
0346  6606         bne.b    $34e                                
0348  4aaefff8     tst.l    -8(a6)                              
034c  6606         bne.b    $354                                
034e  103c0001     move.b   #1, d0                              
0352  6002         bra.b    $356                                
0354  4200         clr.b    d0                                  
0356  4a00         tst.b    d0                                  
0358  67000010     beq.w    $36a                                
035c  2f2dea18     move.l   -$15e8(a5), -(a7)                   
0360  3f3c0002     move.w   #2, -(a7)                           
0364  a93a         _DisableItem                                 ; trap $a93a
0366  4efa000c     jmp      $374(pc)                            ; pc -> 0374
036a  2f2dea18     move.l   -$15e8(a5), -(a7)                   
036e  3f3c0002     move.w   #2, -(a7)                           
0372  a939         _EnableItem                                  ; trap $a939
0374  0cad00003840 cmpi.l   #14400, -$1442(a5)                  
037c  6d00003a     blt.w    $3b8                                
0380  2f2dea14     move.l   -$15ec(a5), -(a7)                   
0384  3f3c0001     move.w   #1, -(a7)                           
0388  a93a         _DisableItem                                 ; trap $a93a
038a  2f2dea1c     move.l   -$15e4(a5), -(a7)                   
038e  3f3c0001     move.w   #1, -(a7)                           
0392  4227         clr.b    -(a7)                               
0394  a945         _CheckItem                                   ; trap $a945
0396  2f2dea1c     move.l   -$15e4(a5), -(a7)                   
039a  3f3c0001     move.w   #1, -(a7)                           
039e  a93a         _DisableItem                                 ; trap $a93a
03a0  2f2dea18     move.l   -$15e8(a5), -(a7)                   
03a4  3f3c0001     move.w   #1, -(a7)                           
03a8  a93a         _DisableItem                                 ; trap $a93a
03aa  2f2dea18     move.l   -$15e8(a5), -(a7)                   
03ae  3f3c000f     move.w   #15, -(a7)                          
03b2  a93a         _DisableItem                                 ; trap $a93a
03b4  4efa0052     jmp      $408(pc)                            ; pc -> 0408
03b8  2f2dea14     move.l   -$15ec(a5), -(a7)                   
03bc  3f3c0001     move.w   #1, -(a7)                           
03c0  a939         _EnableItem                                  ; trap $a939
03c2  2f2dea1c     move.l   -$15e4(a5), -(a7)                   
03c6  3f3c0001     move.w   #1, -(a7)                           
03ca  a939         _EnableItem                                  ; trap $a939
03cc  2f2dea18     move.l   -$15e8(a5), -(a7)                   
03d0  3f3c0001     move.w   #1, -(a7)                           
03d4  a939         _EnableItem                                  ; trap $a939
03d6  2f2dea18     move.l   -$15e8(a5), -(a7)                   
03da  3f3c000f     move.w   #15, -(a7)                          
03de  a939         _EnableItem                                  ; trap $a939
03e0  0c2d000aebdb cmpi.b   #10, -$1425(a5)                     
03e6  66000014     bne.w    $3fc                                
03ea  2f2dea1c     move.l   -$15e4(a5), -(a7)                   
03ee  3f3c0001     move.w   #1, -(a7)                           
03f2  1f3c00ff     move.b   #255, -(a7)                         
03f6  a945         _CheckItem                                   ; trap $a945
03f8  4efa000e     jmp      $408(pc)                            ; pc -> 0408
03fc  2f2dea1c     move.l   -$15e4(a5), -(a7)                   
0400  3f3c0001     move.w   #1, -(a7)                           
0404  4227         clr.b    -(a7)                               
0406  a945         _CheckItem                                   ; trap $a945
0408  4a2debd8     tst.b    -$1428(a5)                          
040c  6700001a     beq.w    $428                                
0410  2f2dea14     move.l   -$15ec(a5), -(a7)                   
0414  3f3c0004     move.w   #4, -(a7)                           
0418  a93a         _DisableItem                                 ; trap $a93a
041a  2f2dea14     move.l   -$15ec(a5), -(a7)                   
041e  3f3c0005     move.w   #5, -(a7)                           
0422  a939         _EnableItem                                  ; trap $a939
0424  4efa0016     jmp      $43c(pc)                            ; pc -> 043c
0428  2f2dea14     move.l   -$15ec(a5), -(a7)                   
042c  3f3c0005     move.w   #5, -(a7)                           
0430  a93a         _DisableItem                                 ; trap $a93a
0432  2f2dea14     move.l   -$15ec(a5), -(a7)                   
0436  3f3c0004     move.w   #4, -(a7)                           
043a  a939         _EnableItem                                  ; trap $a939
043c  2f2dea14     move.l   -$15ec(a5), -(a7)                   
0440  3f3c0002     move.w   #2, -(a7)                           
0444  1f2debd7     move.b   -$1429(a5), -(a7)                   
0448  a945         _CheckItem                                   ; trap $a945
044a  4a2debd9     tst.b    -$1427(a5)                          
044e  6700001a     beq.w    $46a                                
0452  2f2dea0c     move.l   -$15f4(a5), -(a7)                   
0456  3f3c0001     move.w   #1, -(a7)                           
045a  a93a         _DisableItem                                 ; trap $a93a
045c  2f2dea0c     move.l   -$15f4(a5), -(a7)                   
0460  3f3c0002     move.w   #2, -(a7)                           
0464  a939         _EnableItem                                  ; trap $a939
0466  4efa0016     jmp      $47e(pc)                            ; pc -> 047e
046a  2f2dea0c     move.l   -$15f4(a5), -(a7)                   
046e  3f3c0002     move.w   #2, -(a7)                           
0472  a93a         _DisableItem                                 ; trap $a93a
0474  2f2dea0c     move.l   -$15f4(a5), -(a7)                   
0478  3f3c0001     move.w   #1, -(a7)                           
047c  a939         _EnableItem                                  ; trap $a939
047e  42aeffea     clr.l    -22(a6)                             
0482  0cae00000059 cmpi.l   #89, -22(a6)                        
048a  6c000034     bge.w    $4c0                                
048e  4efa0010     jmp      $4a0(pc)                            ; pc -> 04a0
0492  52aeffea     addq.l   #1, -22(a6)                         
0496  202effea     move.l   -22(a6), d0                         
049a  5380         subq.l   #1, d0                              
049c  4efaffe4     jmp      $482(pc)                            ; pc -> 0482
04a0  41edfe4a     lea.l    -$1b6(a5), a0                       
04a4  202effea     move.l   -22(a6), d0                         
04a8  e388         lsl.l    #1, d0                              
04aa  d1c0         adda.l   d0, a0                              
04ac  4a50         tst.w    (a0)                                
04ae  6f00000c     ble.w    $4bc                                
04b2  52aeffe6     addq.l   #1, -26(a6)                         
04b6  202effe6     move.l   -26(a6), d0                         
04ba  5380         subq.l   #1, d0                              
04bc  4efaffd4     jmp      $492(pc)                            ; pc -> 0492
04c0  0cae0000004f cmpi.l   #79, -26(a6)                        
04c8  6f000016     ble.w    $4e0                                
04cc  2f2dea18     move.l   -$15e8(a5), -(a7)                   
04d0  3f3c0001     move.w   #1, -(a7)                           
04d4  a93a         _DisableItem                                 ; trap $a93a
04d6  2f2dea18     move.l   -$15e8(a5), -(a7)                   
04da  3f3c000f     move.w   #15, -(a7)                          
04de  a93a         _DisableItem                                 ; trap $a93a
04e0  206efff4     movea.l  -12(a6), a0                         
04e4  0c28000e05c1 cmpi.b   #14, 1473(a0)                       
04ea  6f000010     ble.w    $4fc                                
04ee  2f2dea10     move.l   -$15f0(a5), -(a7)                   
04f2  3f3c0004     move.w   #4, -(a7)                           
04f6  a939         _EnableItem                                  ; trap $a939
04f8  4efa000c     jmp      $506(pc)                            ; pc -> 0506
04fc  2f2dea10     move.l   -$15f0(a5), -(a7)                   
0500  3f3c0004     move.w   #4, -(a7)                           
0504  a93a         _DisableItem                                 ; trap $a93a
0506  0c2d00ffebe8 cmpi.b   #255, -$1418(a5)                    
050c  66000010     bne.w    $51e                                
0510  2f2dea1c     move.l   -$15e4(a5), -(a7)                   
0514  3f3c0005     move.w   #5, -(a7)                           
0518  a93a         _DisableItem                                 ; trap $a93a
051a  4efa000c     jmp      $528(pc)                            ; pc -> 0528
051e  2f2dea1c     move.l   -$15e4(a5), -(a7)                   
0522  3f3c0005     move.w   #5, -(a7)                           
0526  a939         _EnableItem                                  ; trap $a939
0528  4e5e         unlk     a6                                  
052a  588f         addq.l   #4, a7                              
052c  4e75         rts                                          

; ---- CODE6:052e ----
052e  7018         moveq    #24, d0                             
0530  4267         clr.w    -(a7)                               
0532  51c8fffc     dbra     d0, $530                            
0536  204f         movea.l  a7, a0                              
0538  317cfffb0018 move.w   #65531, 24(a0)                      
053e  317c00010016 move.w   #1, 22(a0)                          
0544  317c0007001a move.w   #7, 26(a0)                          
054a  a017         _Eject                                       ; trap $a017
054c  defc0032     adda.w   #50, a7                             
0550  7018         moveq    #24, d0                             
0552  4267         clr.w    -(a7)                               
0554  51c8fffc     dbra     d0, $552                            
0558  204f         movea.l  a7, a0                              
055a  317cfffb0018 move.w   #65531, 24(a0)                      
0560  317c00020016 move.w   #2, 22(a0)                          
0566  317c0007001a move.w   #7, 26(a0)                          
056c  a017         _Eject                                       ; trap $a017
056e  defc0032     adda.w   #50, a7                             
0572  4e70         reset                                        
0574  4e75         rts                                          
0576  47616d652000 dc.b "Game "                                 
