
; ---- CODE11:0000 ----
0000  42a7         clr.l    -(a7)                               
0002  4e56ffee     link.w   a6, #65518                          
0006  42aeffee     clr.l    -18(a6)                             
000a  defcfffc     adda.w   #65532, a7                          
000e  42aeffea     clr.l    -22(a6)                             
0012  defcfffc     adda.w   #65532, a7                          
0016  42aeffe6     clr.l    -26(a6)                             
001a  defcffc0     adda.w   #65472, a7                          
001e  41fa0515     lea.l    $535(pc), a0                        ; pc -> 0535 "Ship List"
0022  2008         move.l   a0, d0                              
0024  4281         clr.l    d1                                  
0026  41eeffe0     lea.l    -32(a6), a0                         
002a  2408         move.l   a0, d2                              
002c  4ead0192     jsr      $192(a5)                            ; -> CODE1:5e70 (jt 46)
0030  42a7         clr.l    -(a7)                               
0032  3f3c07d1     move.w   #2001, -(a7)                        
0036  42a7         clr.l    -(a7)                               
0038  2f3cffffffff move.l   #4294967295, -(a7)                  
003e  a97c         _GetNewDialog                                ; trap $a97c
0040  205f         movea.l  (a7)+, a0                           
0042  2d48fff8     move.l   a0, -8(a6)                          
0046  2f2efff8     move.l   -8(a6), -(a7)                       
004a  a873         _SetPort                                     ; trap $a873
004c  3f3c0002     move.w   #2, -(a7)                           
0050  a887         _TextFont                                    ; trap $a887
0052  3f3c000c     move.w   #12, -(a7)                          
0056  a88a         _TextSize                                    ; trap $a88a
0058  4eba025a     jsr      $2b4(pc)                            ; pc -> 02b4
005c  42aefff2     clr.l    -14(a6)                             
0060  0cae00000059 cmpi.l   #89, -14(a6)                        
0068  6c000034     bge.w    $9e                                 
006c  4efa0010     jmp      $7e(pc)                             ; pc -> 007e
0070  52aefff2     addq.l   #1, -14(a6)                         
0074  202efff2     move.l   -14(a6), d0                         
0078  5380         subq.l   #1, d0                              
007a  4efaffe4     jmp      $60(pc)                             ; pc -> 0060
007e  41edfe4a     lea.l    -$1b6(a5), a0                       
0082  202efff2     move.l   -14(a6), d0                         
0086  e388         lsl.l    #1, d0                              
0088  d1c0         adda.l   d0, a0                              
008a  4a50         tst.w    (a0)                                
008c  6f00000c     ble.w    $9a                                 
0090  52aeffe2     addq.l   #1, -30(a6)                         
0094  202effe2     move.l   -30(a6), d0                         
0098  5380         subq.l   #1, d0                              
009a  4efaffd4     jmp      $70(pc)                             ; pc -> 0070
009e  42aefff2     clr.l    -14(a6)                             
00a2  0cae00000059 cmpi.l   #89, -14(a6)                        
00aa  6c000192     bge.w    $23e                                
00ae  4efa0010     jmp      $c0(pc)                             ; pc -> 00c0
00b2  52aefff2     addq.l   #1, -14(a6)                         
00b6  202efff2     move.l   -14(a6), d0                         
00ba  5380         subq.l   #1, d0                              
00bc  4efaffe4     jmp      $a2(pc)                             ; pc -> 00a2
00c0  0cae0000000a cmpi.l   #10, -18(a6)                        
00c8  6612         bne.b    $dc                                 
00ca  202effe2     move.l   -30(a6), d0                         
00ce  5280         addq.l   #1, d0                              
00d0  b0aeffe6     cmp.l    -26(a6), d0                         
00d4  6f06         ble.b    $dc                                 
00d6  103c0001     move.b   #1, d0                              
00da  6002         bra.b    $de                                 
00dc  4200         clr.b    d0                                  
00de  4a00         tst.b    d0                                  
00e0  67000012     beq.w    $f4                                 
00e4  42a7         clr.l    -(a7)                               
00e6  486efff6     pea.l    -10(a6)                             
00ea  a991         _ModalDialog                                 ; trap $a991
00ec  42aeffee     clr.l    -18(a6)                             
00f0  4eba01c2     jsr      $2b4(pc)                            ; pc -> 02b4
00f4  41edfe4a     lea.l    -$1b6(a5), a0                       
00f8  202efff2     move.l   -14(a6), d0                         
00fc  e388         lsl.l    #1, d0                              
00fe  d1c0         adda.l   d0, a0                              
0100  4a50         tst.w    (a0)                                
0102  6f000136     ble.w    $23a                                
0106  52aeffee     addq.l   #1, -18(a6)                         
010a  202effee     move.l   -18(a6), d0                         
010e  5380         subq.l   #1, d0                              
0110  52aeffe6     addq.l   #1, -26(a6)                         
0114  202effe6     move.l   -26(a6), d0                         
0118  5380         subq.l   #1, d0                              
011a  243c00000026 move.l   #38, d2                             
0120  202efff2     move.l   -14(a6), d0                         
0124  c541         exg.l    d2, d1                              
0126  4ead00e2     jsr      $e2(a5)                             ; -> CODE1:0138 (jt 24)
012a  2001         move.l   d1, d0                              
012c  2202         move.l   d2, d1                              
012e  322effe0     move.w   -32(a6), d1                         
0132  48c1         ext.l    d1                                  
0134  c141         exg.l    d0, d1                              
0136  2f01         move.l   d1, -(a7)                           
0138  223c00000001 move.l   #1, d1                              
013e  241f         move.l   (a7)+, d2                           
0140  4ead0182     jsr      $182(a5)                            ; -> CODE1:5f20 (jt 44)
0144  302effe0     move.w   -32(a6), d0                         
0148  48c0         ext.l    d0                                  
014a  223c00000026 move.l   #38, d1                             
0150  41eeffba     lea.l    -70(a6), a0                         
0154  2408         move.l   a0, d2                              
0156  4ead005a     jsr      $5a(a5)                             ; -> CODE1:5eb4 (jt 7)
015a  3f3c000a     move.w   #10, -(a7)                          
015e  203c0000000e move.l   #14, d0                             
0164  222effee     move.l   -18(a6), d1                         
0168  4ead00e2     jsr      $e2(a5)                             ; -> CODE1:0138 (jt 24)
016c  068100000014 addi.l   #20, d1                             
0172  3f01         move.w   d1, -(a7)                           
0174  a893         _MoveTo                                      ; trap $a893
0176  41eeffc0     lea.l    -64(a6), a0                         
017a  2008         move.l   a0, d0                              
017c  4ead015a     jsr      $15a(a5)                            ; -> CODE1:4652 (jt 39)
0180  3f3c00c8     move.w   #200, -(a7)                         
0184  203c0000000e move.l   #14, d0                             
018a  222effee     move.l   -18(a6), d1                         
018e  4ead00e2     jsr      $e2(a5)                             ; -> CODE1:0138 (jt 24)
0192  068100000014 addi.l   #20, d1                             
0198  3f01         move.w   d1, -(a7)                           
019a  a893         _MoveTo                                      ; trap $a893
019c  202effba     move.l   -70(a6), d0                         
01a0  41eeffa6     lea.l    -90(a6), a0                         
01a4  2208         move.l   a0, d1                              
01a6  4ead007a     jsr      $7a(a5)                             ; -> CODE1:2ed8 (jt 11)
01aa  202effba     move.l   -70(a6), d0                         
01ae  d1aeffea     add.l    d0, -22(a6)                         
01b2  41eeffa6     lea.l    -90(a6), a0                         
01b6  2008         move.l   a0, d0                              
01b8  4ead015a     jsr      $15a(a5)                            ; -> CODE1:4652 (jt 39)
01bc  3f3c015e     move.w   #350, -(a7)                         
01c0  203c0000000e move.l   #14, d0                             
01c6  222effee     move.l   -18(a6), d1                         
01ca  4ead00e2     jsr      $e2(a5)                             ; -> CODE1:0138 (jt 24)
01ce  068100000014 addi.l   #20, d1                             
01d4  3f01         move.w   d1, -(a7)                           
01d6  a893         _MoveTo                                      ; trap $a893
01d8  41edfe4a     lea.l    -$1b6(a5), a0                       
01dc  202efff2     move.l   -14(a6), d0                         
01e0  e388         lsl.l    #1, d0                              
01e2  d1c0         adda.l   d0, a0                              
01e4  3010         move.w   (a0), d0                            
01e6  e040         asr.w    #8, d0                              
01e8  48c0         ext.l    d0                                  
01ea  41eeffa6     lea.l    -90(a6), a0                         
01ee  2208         move.l   a0, d1                              
01f0  4ead007a     jsr      $7a(a5)                             ; -> CODE1:2ed8 (jt 11)
01f4  41eeffa6     lea.l    -90(a6), a0                         
01f8  2008         move.l   a0, d0                              
01fa  4ead015a     jsr      $15a(a5)                            ; -> CODE1:4652 (jt 39)
01fe  41fa0333     lea.l    $533(pc), a0                        ; pc -> 0533 "-"
0202  2008         move.l   a0, d0                              
0204  4ead015a     jsr      $15a(a5)                            ; -> CODE1:4652 (jt 39)
0208  41edfe4a     lea.l    -$1b6(a5), a0                       
020c  202efff2     move.l   -14(a6), d0                         
0210  e388         lsl.l    #1, d0                              
0212  d1c0         adda.l   d0, a0                              
0214  3010         move.w   (a0), d0                            
0216  024000ff     andi.w   #255, d0                            
021a  48c0         ext.l    d0                                  
021c  41eeffa6     lea.l    -90(a6), a0                         
0220  2208         move.l   a0, d1                              
0222  4ead007a     jsr      $7a(a5)                             ; -> CODE1:2ed8 (jt 11)
0226  41eeffa6     lea.l    -90(a6), a0                         
022a  2008         move.l   a0, d0                              
022c  4ead015a     jsr      $15a(a5)                            ; -> CODE1:4652 (jt 39)
0230  41fa02e1     lea.l    $513(pc), a0                        ; pc -> 0513 "-1943"
0234  2008         move.l   a0, d0                              
0236  4ead015a     jsr      $15a(a5)                            ; -> CODE1:4652 (jt 39)
023a  4efafe76     jmp      $b2(pc)                             ; pc -> 00b2
023e  3f3c000a     move.w   #10, -(a7)                          
0242  3f3c00c8     move.w   #200, -(a7)                         
0246  a893         _MoveTo                                      ; trap $a893
0248  41fa02f5     lea.l    $53f(pc), a0                        ; pc -> 053f "Total tonnage sunk    "
024c  2008         move.l   a0, d0                              
024e  4ead015a     jsr      $15a(a5)                            ; -> CODE1:4652 (jt 39)
0252  202effea     move.l   -22(a6), d0                         
0256  41eeffa6     lea.l    -90(a6), a0                         
025a  2208         move.l   a0, d1                              
025c  4ead007a     jsr      $7a(a5)                             ; -> CODE1:2ed8 (jt 11)
0260  41eeffa6     lea.l    -90(a6), a0                         
0264  2008         move.l   a0, d0                              
0266  4ead015a     jsr      $15a(a5)                            ; -> CODE1:4652 (jt 39)
026a  3f3c012c     move.w   #300, -(a7)                         
026e  3f3c00c8     move.w   #200, -(a7)                         
0272  a893         _MoveTo                                      ; trap $a893
0274  41fa02a3     lea.l    $519(pc), a0                        ; pc -> 0519 "Total Ships    "
0278  2008         move.l   a0, d0                              
027a  4ead015a     jsr      $15a(a5)                            ; -> CODE1:4652 (jt 39)
027e  202effe6     move.l   -26(a6), d0                         
0282  41eeffa6     lea.l    -90(a6), a0                         
0286  2208         move.l   a0, d1                              
0288  4ead007a     jsr      $7a(a5)                             ; -> CODE1:2ed8 (jt 11)
028c  41eeffa6     lea.l    -90(a6), a0                         
0290  2008         move.l   a0, d0                              
0292  4ead015a     jsr      $15a(a5)                            ; -> CODE1:4652 (jt 39)
0296  42a7         clr.l    -(a7)                               
0298  486efff6     pea.l    -10(a6)                             
029c  a991         _ModalDialog                                 ; trap $a991
029e  2f2efff8     move.l   -8(a6), -(a7)                       
02a2  a983         _DisposDialog                                ; trap $a983
02a4  302effe0     move.w   -32(a6), d0                         
02a8  48c0         ext.l    d0                                  
02aa  4ead01ba     jsr      $1ba(a5)                            ; -> CODE1:5f08 (jt 51)
02ae  4e5e         unlk     a6                                  
02b0  588f         addq.l   #4, a7                              
02b2  4e75         rts                                          

; ---- CODE11:02b4 ----
02b4  42a7         clr.l    -(a7)                               
02b6  4e56fff4     link.w   a6, #65524                          
02ba  3f3c0008     move.w   #8, -(a7)                           
02be  a89c         _PenMode                                     ; trap $a89c
02c0  486deb28     pea.l    -$14d8(a5)                          
02c4  a89d         _PenPat                                      ; trap $a89d
02c6  486efff4     pea.l    -12(a6)                             
02ca  4267         clr.w    -(a7)                               
02cc  4267         clr.w    -(a7)                               
02ce  3f3c0200     move.w   #512, -(a7)                         
02d2  3f3c00d7     move.w   #215, -(a7)                         
02d6  a8a7         _SetRect                                     ; trap $a8a7
02d8  486efff4     pea.l    -12(a6)                             
02dc  a8a3         _EraseRect                                   ; trap $a8a3
02de  3f3c000a     move.w   #10, -(a7)                          
02e2  3f3c000c     move.w   #12, -(a7)                          
02e6  a893         _MoveTo                                      ; trap $a893
02e8  41fa0214     lea.l    $4fe(pc), a0                        ; pc -> 04fe "Ship Name"
02ec  2008         move.l   a0, d0                              
02ee  4ead015a     jsr      $15a(a5)                            ; -> CODE1:4652 (jt 39)
02f2  3f3c00c8     move.w   #200, -(a7)                         
02f6  3f3c000c     move.w   #12, -(a7)                          
02fa  a893         _MoveTo                                      ; trap $a893
02fc  41fa0258     lea.l    $556(pc), a0                        ; pc -> 0556 "Tonnage"
0300  2008         move.l   a0, d0                              
0302  4ead015a     jsr      $15a(a5)                            ; -> CODE1:4652 (jt 39)
0306  3f3c015e     move.w   #350, -(a7)                         
030a  3f3c000c     move.w   #12, -(a7)                          
030e  a893         _MoveTo                                      ; trap $a893
0310  41fa01ce     lea.l    $4e0(pc), a0                        ; pc -> 04e0 "Date Sunk"
0314  2008         move.l   a0, d0                              
0316  4ead015a     jsr      $15a(a5)                            ; -> CODE1:4652 (jt 39)
031a  4267         clr.w    -(a7)                               
031c  3f3c0010     move.w   #16, -(a7)                          
0320  a893         _MoveTo                                      ; trap $a893
0322  3f3c0200     move.w   #512, -(a7)                         
0326  3f3c0010     move.w   #16, -(a7)                          
032a  a891         _LineTo                                      ; trap $a891
032c  3f3c00b4     move.w   #180, -(a7)                         
0330  3f3c0010     move.w   #16, -(a7)                          
0334  a893         _MoveTo                                      ; trap $a893
0336  3f3c00b4     move.w   #180, -(a7)                         
033a  3f3c00b9     move.w   #185, -(a7)                         
033e  a891         _LineTo                                      ; trap $a891
0340  3f3c014a     move.w   #330, -(a7)                         
0344  3f3c0010     move.w   #16, -(a7)                          
0348  a893         _MoveTo                                      ; trap $a893
034a  3f3c014a     move.w   #330, -(a7)                         
034e  3f3c00b9     move.w   #185, -(a7)                         
0352  a891         _LineTo                                      ; trap $a891
0354  4267         clr.w    -(a7)                               
0356  3f3c00b9     move.w   #185, -(a7)                         
035a  a893         _MoveTo                                      ; trap $a893
035c  3f3c0200     move.w   #512, -(a7)                         
0360  3f3c00b9     move.w   #185, -(a7)                         
0364  a891         _LineTo                                      ; trap $a891
0366  486deb20     pea.l    -$14e0(a5)                          
036a  a89d         _PenPat                                      ; trap $a89d
036c  3f3c0008     move.w   #8, -(a7)                           
0370  a89c         _PenMode                                     ; trap $a89c
0372  4e5e         unlk     a6                                  
0374  588f         addq.l   #4, a7                              
0376  4e75         rts                                          

; ---- CODE11:0378 ----
0378  42a7         clr.l    -(a7)                               
037a  4e56f9da     link.w   a6, #63962                          
037e  2d40fff8     move.l   d0, -8(a6)                          
0382  42a7         clr.l    -(a7)                               
0384  3f3c1522     move.w   #5410, -(a7)                        
0388  42a7         clr.l    -(a7)                               
038a  2f3cffffffff move.l   #4294967295, -(a7)                  
0390  a97c         _GetNewDialog                                ; trap $a97c
0392  205f         movea.l  (a7)+, a0                           
0394  2d48fff4     move.l   a0, -12(a6)                         
0398  202debf2     move.l   -$140e(a5), d0                      
039c  41eefdda     lea.l    -550(a6), a0                        
03a0  2208         move.l   a0, d1                              
03a2  4ead007a     jsr      $7a(a5)                             ; -> CODE1:2ed8 (jt 11)
03a6  202debf6     move.l   -$140a(a5), d0                      
03aa  41eefcda     lea.l    -806(a6), a0                        
03ae  2208         move.l   a0, d1                              
03b0  4ead007a     jsr      $7a(a5)                             ; -> CODE1:2ed8 (jt 11)
03b4  202debfa     move.l   -$1406(a5), d0                      
03b8  41eefbda     lea.l    -1062(a6), a0                       
03bc  2208         move.l   a0, d1                              
03be  4ead007a     jsr      $7a(a5)                             ; -> CODE1:2ed8 (jt 11)
03c2  202debf2     move.l   -$140e(a5), d0                      
03c6  d0adebf6     add.l    -$140a(a5), d0                      
03ca  d0adebfa     add.l    -$1406(a5), d0                      
03ce  4a80         tst.l    d0                                  
03d0  6f000086     ble.w    $458                                
03d4  41eefada     lea.l    -1318(a6), a0                       
03d8  2008         move.l   a0, d0                              
03da  41fa010e     lea.l    $4ea(pc), a0                        ; pc -> 04ea "You have completed "
03de  2208         move.l   a0, d1                              
03e0  4ead018a     jsr      $18a(a5)                            ; -> CODE1:5dda (jt 45)
03e4  202debf2     move.l   -$140e(a5), d0                      
03e8  d0adebf6     add.l    -$140a(a5), d0                      
03ec  d0adebfa     add.l    -$1406(a5), d0                      
03f0  41eefeda     lea.l    -294(a6), a0                        
03f4  2208         move.l   a0, d1                              
03f6  4ead007a     jsr      $7a(a5)                             ; -> CODE1:2ed8 (jt 11)
03fa  41eefada     lea.l    -1318(a6), a0                       
03fe  2008         move.l   a0, d0                              
0400  41eefeda     lea.l    -294(a6), a0                        
0404  2208         move.l   a0, d1                              
0406  4ead0062     jsr      $62(a5)                             ; -> CODE1:5e0e (jt 8)
040a  202debf2     move.l   -$140e(a5), d0                      
040e  d0adebf6     add.l    -$140a(a5), d0                      
0412  d0adebfa     add.l    -$1406(a5), d0                      
0416  0c8000000001 cmpi.l   #1, d0                              
041c  6f000016     ble.w    $434                                
0420  41eef9da     lea.l    -1574(a6), a0                       
0424  2008         move.l   a0, d0                              
0426  41fa00e0     lea.l    $508(pc), a0                        ; pc -> 0508 " missions."
042a  2208         move.l   a0, d1                              
042c  4ead018a     jsr      $18a(a5)                            ; -> CODE1:5dda (jt 45)
0430  4efa0012     jmp      $444(pc)                            ; pc -> 0444
0434  41eef9da     lea.l    -1574(a6), a0                       
0438  2008         move.l   a0, d0                              
043a  41fa00ed     lea.l    $529(pc), a0                        ; pc -> 0529 " mission."
043e  2208         move.l   a0, d1                              
0440  4ead018a     jsr      $18a(a5)                            ; -> CODE1:5dda (jt 45)
0444  41eefada     lea.l    -1318(a6), a0                       
0448  2008         move.l   a0, d0                              
044a  41eef9da     lea.l    -1574(a6), a0                       
044e  2208         move.l   a0, d1                              
0450  4ead0062     jsr      $62(a5)                             ; -> CODE1:5e0e (jt 8)
0454  4efa0012     jmp      $468(pc)                            ; pc -> 0468
0458  41eefada     lea.l    -1318(a6), a0                       
045c  2008         move.l   a0, d0                              
045e  41fa00fe     lea.l    $55e(pc), a0                        ; pc -> 055e "No missions have been completed."
0462  2208         move.l   a0, d1                              
0464  4ead018a     jsr      $18a(a5)                            ; -> CODE1:5dda (jt 45)
0468  41eefdda     lea.l    -550(a6), a0                        
046c  2008         move.l   a0, d0                              
046e  4ead00a2     jsr      $a2(a5)                             ; -> CODE1:01ee (jt 16)
0472  2f08         move.l   a0, -(a7)                           
0474  41eefcda     lea.l    -806(a6), a0                        
0478  2008         move.l   a0, d0                              
047a  4ead00a2     jsr      $a2(a5)                             ; -> CODE1:01ee (jt 16)
047e  2f08         move.l   a0, -(a7)                           
0480  41eefbda     lea.l    -1062(a6), a0                       
0484  2008         move.l   a0, d0                              
0486  4ead00a2     jsr      $a2(a5)                             ; -> CODE1:01ee (jt 16)
048a  2f08         move.l   a0, -(a7)                           
048c  41eefada     lea.l    -1318(a6), a0                       
0490  2008         move.l   a0, d0                              
0492  4ead00a2     jsr      $a2(a5)                             ; -> CODE1:01ee (jt 16)
0496  2f08         move.l   a0, -(a7)                           
0498  a98b         _ParamText                                   ; trap $a98b
049a  41eefdda     lea.l    -550(a6), a0                        
049e  2008         move.l   a0, d0                              
04a0  4ead0032     jsr      $32(a5)                             ; -> CODE1:020a (jt 2)
04a4  41eefcda     lea.l    -806(a6), a0                        
04a8  2008         move.l   a0, d0                              
04aa  4ead0032     jsr      $32(a5)                             ; -> CODE1:020a (jt 2)
04ae  41eefbda     lea.l    -1062(a6), a0                       
04b2  2008         move.l   a0, d0                              
04b4  4ead0032     jsr      $32(a5)                             ; -> CODE1:020a (jt 2)
04b8  41eefada     lea.l    -1318(a6), a0                       
04bc  2008         move.l   a0, d0                              
04be  4ead0032     jsr      $32(a5)                             ; -> CODE1:020a (jt 2)
04c2  42a7         clr.l    -(a7)                               
04c4  486efff2     pea.l    -14(a6)                             
04c8  a991         _ModalDialog                                 ; trap $a991
04ca  42a7         clr.l    -(a7)                               
04cc  42a7         clr.l    -(a7)                               
04ce  42a7         clr.l    -(a7)                               
04d0  42a7         clr.l    -(a7)                               
04d2  a98b         _ParamText                                   ; trap $a98b
04d4  2f2efff4     move.l   -12(a6), -(a7)                      
04d8  a983         _DisposDialog                                ; trap $a983
04da  4e5e         unlk     a6                                  
04dc  588f         addq.l   #4, a7                              
04de  4e75         rts                                          
04e0  446174652053 dc.b "Date Sunk"                             
04ea  596f75206861 dc.b "You have completed "                   
04fe  53686970204e dc.b "Ship Name"                             
0508  206d69737369 dc.b " missions."                            
0513  2d3139343300 dc.b "-1943"                                 
0519  546f74616c20 dc.b "Total Ships    "                       
0529  206d69737369 dc.b " mission."                             
0533  2d00         dc.b "-"                                     
0535  53686970204c dc.b "Ship List"                             
053f  546f74616c20 dc.b "Total tonnage sunk    "                
0556  546f6e6e6167 dc.b "Tonnage"                               
055e  4e6f206d6973 dc.b "No missions have been completed."      
