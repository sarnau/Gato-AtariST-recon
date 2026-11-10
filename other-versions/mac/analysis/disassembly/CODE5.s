
; ---- CODE5:0000 ----
0000  42a7         clr.l    -(a7)                               
0002  4e56ffe6     link.w   a6, #65510                          
0006  42aeffe6     clr.l    -26(a6)                             
000a  0cae0000000b cmpi.l   #11, -26(a6)                        
0012  6c00002a     bge.w    $3e                                 
0016  4efa0010     jmp      $28(pc)                             ; pc -> 0028
001a  52aeffe6     addq.l   #1, -26(a6)                         
001e  202effe6     move.l   -26(a6), d0                         
0022  5380         subq.l   #1, d0                              
0024  4efaffe4     jmp      $a(pc)                              ; pc -> 000a
0028  41edfddd     lea.l    -$223(a5), a0                       
002c  d1eeffe6     adda.l   -26(a6), a0                         
0030  43eeffea     lea.l    -22(a6), a1                         
0034  d3eeffe6     adda.l   -26(a6), a1                         
0038  1290         move.b   (a0), (a1)                          
003a  4efaffde     jmp      $1a(pc)                             ; pc -> 001a
003e  42a7         clr.l    -(a7)                               
0040  3f3c13f6     move.w   #5110, -(a7)                        
0044  42a7         clr.l    -(a7)                               
0046  2f3cffffffff move.l   #4294967295, -(a7)                  
004c  a97c         _GetNewDialog                                ; trap $a97c
004e  205f         movea.l  (a7)+, a0                           
0050  2d48fff8     move.l   a0, -8(a6)                          
0054  42aeffe6     clr.l    -26(a6)                             
0058  0cae0000000b cmpi.l   #11, -26(a6)                        
0060  6c000042     bge.w    $a4                                 
0064  4efa0010     jmp      $76(pc)                             ; pc -> 0076
0068  52aeffe6     addq.l   #1, -26(a6)                         
006c  202effe6     move.l   -26(a6), d0                         
0070  5380         subq.l   #1, d0                              
0072  4efaffe4     jmp      $58(pc)                             ; pc -> 0058
0076  222effe6     move.l   -26(a6), d1                         
007a  2001         move.l   d1, d0                              
007c  e389         lsl.l    #1, d1                              
007e  d280         add.l    d0, d1                              
0080  41edfddd     lea.l    -$223(a5), a0                       
0084  d1eeffe6     adda.l   -26(a6), a0                         
0088  1010         move.b   (a0), d0                            
008a  4880         ext.w    d0                                  
008c  48c0         ext.l    d0                                  
008e  d280         add.l    d0, d1                              
0090  5481         addq.l   #2, d1                              
0092  202efff8     move.l   -8(a6), d0                          
0096  243c000000ff move.l   #255, d2                            
009c  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
00a0  4efaffc6     jmp      $68(pc)                             ; pc -> 0068
00a4  42a7         clr.l    -(a7)                               
00a6  486efff6     pea.l    -10(a6)                             
00aa  a991         _ModalDialog                                 ; trap $a991
00ac  302efff6     move.w   -10(a6), d0                         
00b0  48c0         ext.l    d0                                  
00b2  81fc0003     divs.w   #3, d0                              
00b6  4efa0112     jmp      $1ca(pc)                            ; pc -> 01ca
00ba  302efff6     move.w   -10(a6), d0                         
00be  48c0         ext.l    d0                                  
00c0  81fc0003     divs.w   #3, d0                              
00c4  4840         swap     d0                                  
00c6  4efa0060     jmp      $128(pc)                            ; pc -> 0128
00ca  42aeffe6     clr.l    -26(a6)                             
00ce  0cae0000000b cmpi.l   #11, -26(a6)                        
00d6  6c00002a     bge.w    $102                                
00da  4efa0010     jmp      $ec(pc)                             ; pc -> 00ec
00de  52aeffe6     addq.l   #1, -26(a6)                         
00e2  202effe6     move.l   -26(a6), d0                         
00e6  5380         subq.l   #1, d0                              
00e8  4efaffe4     jmp      $ce(pc)                             ; pc -> 00ce
00ec  41eeffea     lea.l    -22(a6), a0                         
00f0  d1eeffe6     adda.l   -26(a6), a0                         
00f4  43edfddd     lea.l    -$223(a5), a1                       
00f8  d3eeffe6     adda.l   -26(a6), a1                         
00fc  1290         move.b   (a0), (a1)                          
00fe  4efaffde     jmp      $de(pc)                             ; pc -> 00de
0102  2f2efff8     move.l   -8(a6), -(a7)                       
0106  a983         _DisposDialog                                ; trap $a983
0108  103c0001     move.b   #1, d0                              
010c  4e5e         unlk     a6                                  
010e  588f         addq.l   #4, a7                              
0110  4e75         rts                                          
0112  2f2efff8     move.l   -8(a6), -(a7)                       
0116  a983         _DisposDialog                                ; trap $a983
0118  4200         clr.b    d0                                  
011a  4e5e         unlk     a6                                  
011c  588f         addq.l   #4, a7                              
011e  4e75         rts                                          
0120  4efa0012     jmp      $134(pc)                            ; pc -> 0134
0124  4efa000e     jmp      $134(pc)                            ; pc -> 0134
0128  0c400001     cmpi.w   #1, d0                              
012c  679c         beq.b    $ca                                 
012e  0c400002     cmpi.w   #2, d0                              
0132  67de         beq.b    $112                                
0134  4efa00a0     jmp      $1d6(pc)                            ; pc -> 01d6
0138  322efff6     move.w   -10(a6), d1                         
013c  48c1         ext.l    d1                                  
013e  83fc0003     divs.w   #3, d1                              
0142  2001         move.l   d1, d0                              
0144  e349         lsl.w    #1, d1                              
0146  d240         add.w    d0, d1                              
0148  48c1         ext.l    d1                                  
014a  202efff8     move.l   -8(a6), d0                          
014e  4282         clr.l    d2                                  
0150  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
0154  322efff6     move.w   -10(a6), d1                         
0158  48c1         ext.l    d1                                  
015a  83fc0003     divs.w   #3, d1                              
015e  2001         move.l   d1, d0                              
0160  e349         lsl.w    #1, d1                              
0162  d240         add.w    d0, d1                              
0164  5241         addq.w   #1, d1                              
0166  48c1         ext.l    d1                                  
0168  202efff8     move.l   -8(a6), d0                          
016c  4282         clr.l    d2                                  
016e  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
0172  322efff6     move.w   -10(a6), d1                         
0176  48c1         ext.l    d1                                  
0178  83fc0003     divs.w   #3, d1                              
017c  2001         move.l   d1, d0                              
017e  e349         lsl.w    #1, d1                              
0180  d240         add.w    d0, d1                              
0182  5441         addq.w   #2, d1                              
0184  48c1         ext.l    d1                                  
0186  202efff8     move.l   -8(a6), d0                          
018a  4282         clr.l    d2                                  
018c  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
0190  322efff6     move.w   -10(a6), d1                         
0194  48c1         ext.l    d1                                  
0196  202efff8     move.l   -8(a6), d0                          
019a  243c000000ff move.l   #255, d2                            
01a0  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
01a4  302efff6     move.w   -10(a6), d0                         
01a8  48c0         ext.l    d0                                  
01aa  81fc0003     divs.w   #3, d0                              
01ae  4840         swap     d0                                  
01b0  5240         addq.w   #1, d0                              
01b2  322efff6     move.w   -10(a6), d1                         
01b6  48c1         ext.l    d1                                  
01b8  83fc0003     divs.w   #3, d1                              
01bc  5341         subq.w   #1, d1                              
01be  41eeffea     lea.l    -22(a6), a0                         
01c2  d0c1         adda.w   d1, a0                              
01c4  1080         move.b   d0, (a0)                            
01c6  4efa000e     jmp      $1d6(pc)                            ; pc -> 01d6
01ca  0c400000     cmpi.w   #0, d0                              
01ce  6700feea     beq.w    $ba                                 
01d2  4efaff64     jmp      $138(pc)                            ; pc -> 0138
01d6  4efafecc     jmp      $a4(pc)                             ; pc -> 00a4
01da  4e5e         unlk     a6                                  
01dc  588f         addq.l   #4, a7                              
01de  4e75         rts                                          

; ---- CODE5:01e0 ----
01e0  42a7         clr.l    -(a7)                               
01e2  4e56ffd8     link.w   a6, #65496                          
01e6  2d40fff8     move.l   d0, -8(a6)                          
01ea  42aeffd8     clr.l    -40(a6)                             
01ee  41edec16     lea.l    -$13ea(a5), a0                      
01f2  43eeffe0     lea.l    -32(a6), a1                         
01f6  203c00000012 move.l   #18, d0                             
01fc  a02e         _BlockMove                                   ; trap $a02e
01fe  42a7         clr.l    -(a7)                               
0200  3f3c145a     move.w   #5210, -(a7)                        
0204  42a7         clr.l    -(a7)                               
0206  2f3cffffffff move.l   #4294967295, -(a7)                  
020c  a97c         _GetNewDialog                                ; trap $a97c
020e  205f         movea.l  (a7)+, a0                           
0210  2d48fff4     move.l   a0, -12(a6)                         
0214  2f2efff4     move.l   -12(a6), -(a7)                      
0218  a873         _SetPort                                     ; trap $a873
021a  486deb28     pea.l    -$14d8(a5)                          
021e  a89d         _PenPat                                      ; trap $a89d
0220  3f3c000a     move.w   #10, -(a7)                          
0224  3f3c0056     move.w   #86, -(a7)                          
0228  a893         _MoveTo                                      ; trap $a893
022a  3f3c01a4     move.w   #420, -(a7)                         
022e  3f3c0056     move.w   #86, -(a7)                          
0232  a891         _LineTo                                      ; trap $a891
0234  486deb20     pea.l    -$14e0(a5)                          
0238  a89d         _PenPat                                      ; trap $a89d
023a  122effe1     move.b   -31(a6), d1                         
023e  e601         asr.b    #3, d1                              
0240  5e01         addq.b   #7, d1                              
0242  4881         ext.w    d1                                  
0244  48c1         ext.l    d1                                  
0246  202efff4     move.l   -12(a6), d0                         
024a  243c000000ff move.l   #255, d2                            
0250  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
0254  122effe0     move.b   -32(a6), d1                         
0258  0601000a     addi.b   #10, d1                             
025c  4881         ext.w    d1                                  
025e  48c1         ext.l    d1                                  
0260  202efff4     move.l   -12(a6), d0                         
0264  243c000000ff move.l   #255, d2                            
026a  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
026e  202efff4     move.l   -12(a6), d0                         
0272  223c00000003 move.l   #3, d1                              
0278  41eeffe0     lea.l    -32(a6), a0                         
027c  2408         move.l   a0, d2                              
027e  4eba0382     jsr      $602(pc)                            ; pc -> 0602
0282  42a7         clr.l    -(a7)                               
0284  486efff2     pea.l    -14(a6)                             
0288  a991         _ModalDialog                                 ; trap $a991
028a  302efff2     move.w   -14(a6), d0                         
028e  4efa02b0     jmp      $540(pc)                            ; pc -> 0540
0292  41eeffe0     lea.l    -32(a6), a0                         
0296  43edec16     lea.l    -$13ea(a5), a1                      
029a  203c00000012 move.l   #18, d0                             
02a0  a02e         _BlockMove                                   ; trap $a02e
02a2  2d7c00000001 move.l   #1, -36(a6)                         
02aa  206efff8     movea.l  -8(a6), a0                          
02ae  102805c2     move.b   1474(a0), d0                        
02b2  4880         ext.w    d0                                  
02b4  48c0         ext.l    d0                                  
02b6  b0aeffdc     cmp.l    -36(a6), d0                         
02ba  6d00005e     blt.w    $31a                                
02be  4efa0010     jmp      $2d0(pc)                            ; pc -> 02d0
02c2  52aeffdc     addq.l   #1, -36(a6)                         
02c6  202effdc     move.l   -36(a6), d0                         
02ca  5380         subq.l   #1, d0                              
02cc  4efaffdc     jmp      $2aa(pc)                            ; pc -> 02aa
02d0  206efff8     movea.l  -8(a6), a0                          
02d4  202effdc     move.l   -36(a6), d0                         
02d8  223c000000f2 move.l   #242, d1                            
02de  4ead00e2     jsr      $e2(a5)                             ; -> CODE1:0138 (jt 24)
02e2  d1c1         adda.l   d1, a0                              
02e4  102806b0     move.b   1712(a0), d0                        
02e8  024000ff     andi.w   #255, d0                            
02ec  41edec18     lea.l    -$13e8(a5), a0                      
02f0  02800000ffff andi.l   #65535, d0                          
02f6  d1c0         adda.l   d0, a0                              
02f8  226efff8     movea.l  -8(a6), a1                          
02fc  202effdc     move.l   -36(a6), d0                         
0300  223c000000f2 move.l   #242, d1                            
0306  4ead00e2     jsr      $e2(a5)                             ; -> CODE1:0138 (jt 24)
030a  d3c1         adda.l   d1, a1                              
030c  1010         move.b   (a0), d0                            
030e  4880         ext.w    d0                                  
0310  48c0         ext.l    d0                                  
0312  234006b6     move.l   d0, 1718(a1)                        
0316  4efaffaa     jmp      $2c2(pc)                            ; pc -> 02c2
031a  2f2efff4     move.l   -12(a6), -(a7)                      
031e  a983         _DisposDialog                                ; trap $a983
0320  103c0001     move.b   #1, d0                              
0324  4e5e         unlk     a6                                  
0326  588f         addq.l   #4, a7                              
0328  4e75         rts                                          
032a  2f2efff4     move.l   -12(a6), -(a7)                      
032e  a983         _DisposDialog                                ; trap $a983
0330  4200         clr.b    d0                                  
0332  4e5e         unlk     a6                                  
0334  588f         addq.l   #4, a7                              
0336  4e75         rts                                          
0338  302efff2     move.w   -14(a6), d0                         
033c  5740         subq.w   #3, d0                              
033e  48c0         ext.l    d0                                  
0340  2d40ffd8     move.l   d0, -40(a6)                         
0344  322efff2     move.w   -14(a6), d1                         
0348  48c1         ext.l    d1                                  
034a  202efff4     move.l   -12(a6), d0                         
034e  41eeffe0     lea.l    -32(a6), a0                         
0352  2408         move.l   a0, d2                              
0354  4eba02ac     jsr      $602(pc)                            ; pc -> 0602
0358  4efa029e     jmp      $5f8(pc)                            ; pc -> 05f8
035c  202efff4     move.l   -12(a6), d0                         
0360  223c00000008 move.l   #8, d1                              
0366  4282         clr.l    d2                                  
0368  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
036c  202efff4     move.l   -12(a6), d0                         
0370  223c00000009 move.l   #9, d1                              
0376  4282         clr.l    d2                                  
0378  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
037c  202efff4     move.l   -12(a6), d0                         
0380  223c0000000a move.l   #10, d1                             
0386  4282         clr.l    d2                                  
0388  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
038c  322efff2     move.w   -14(a6), d1                         
0390  48c1         ext.l    d1                                  
0392  202efff4     move.l   -12(a6), d0                         
0396  243c000000ff move.l   #255, d2                            
039c  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
03a0  302efff2     move.w   -14(a6), d0                         
03a4  5f40         subq.w   #7, d0                              
03a6  e748         lsl.w    #3, d0                              
03a8  1d40ffe1     move.b   d0, -31(a6)                         
03ac  4efa024a     jmp      $5f8(pc)                            ; pc -> 05f8
03b0  202efff4     move.l   -12(a6), d0                         
03b4  223c0000000b move.l   #11, d1                             
03ba  4282         clr.l    d2                                  
03bc  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
03c0  202efff4     move.l   -12(a6), d0                         
03c4  223c0000000c move.l   #12, d1                             
03ca  4282         clr.l    d2                                  
03cc  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
03d0  202efff4     move.l   -12(a6), d0                         
03d4  223c0000000d move.l   #13, d1                             
03da  4282         clr.l    d2                                  
03dc  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
03e0  322efff2     move.w   -14(a6), d1                         
03e4  48c1         ext.l    d1                                  
03e6  202efff4     move.l   -12(a6), d0                         
03ea  243c000000ff move.l   #255, d2                            
03f0  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
03f4  302efff2     move.w   -14(a6), d0                         
03f8  0440000a     subi.w   #10, d0                             
03fc  1d40ffe0     move.b   d0, -32(a6)                         
0400  4efa01f6     jmp      $5f8(pc)                            ; pc -> 05f8
0404  202efff4     move.l   -12(a6), d0                         
0408  223c0000000e move.l   #14, d1                             
040e  4282         clr.l    d2                                  
0410  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
0414  202efff4     move.l   -12(a6), d0                         
0418  223c0000000f move.l   #15, d1                             
041e  4282         clr.l    d2                                  
0420  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
0424  202efff4     move.l   -12(a6), d0                         
0428  223c00000010 move.l   #16, d1                             
042e  4282         clr.l    d2                                  
0430  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
0434  202efff4     move.l   -12(a6), d0                         
0438  223c00000011 move.l   #17, d1                             
043e  4282         clr.l    d2                                  
0440  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
0444  202efff4     move.l   -12(a6), d0                         
0448  223c00000012 move.l   #18, d1                             
044e  4282         clr.l    d2                                  
0450  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
0454  202efff4     move.l   -12(a6), d0                         
0458  223c00000013 move.l   #19, d1                             
045e  4282         clr.l    d2                                  
0460  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
0464  322efff2     move.w   -14(a6), d1                         
0468  48c1         ext.l    d1                                  
046a  202efff4     move.l   -12(a6), d0                         
046e  243c000000ff move.l   #255, d2                            
0474  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
0478  302efff2     move.w   -14(a6), d0                         
047c  0440000b     subi.w   #11, d0                             
0480  c1fc0005     muls.w   #5, d0                              
0484  41eeffe2     lea.l    -30(a6), a0                         
0488  d1eeffd8     adda.l   -40(a6), a0                         
048c  1080         move.b   d0, (a0)                            
048e  4efa0168     jmp      $5f8(pc)                            ; pc -> 05f8
0492  41eeffe7     lea.l    -25(a6), a0                         
0496  d1eeffd8     adda.l   -40(a6), a0                         
049a  4a10         tst.b    (a0)                                
049c  67000020     beq.w    $4be                                
04a0  41eeffe7     lea.l    -25(a6), a0                         
04a4  d1eeffd8     adda.l   -40(a6), a0                         
04a8  4210         clr.b    (a0)                                
04aa  202efff4     move.l   -12(a6), d0                         
04ae  223c00000014 move.l   #20, d1                             
04b4  4282         clr.l    d2                                  
04b6  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
04ba  4efa0022     jmp      $4de(pc)                            ; pc -> 04de
04be  41eeffe7     lea.l    -25(a6), a0                         
04c2  d1eeffd8     adda.l   -40(a6), a0                         
04c6  10bc00ff     move.b   #255, (a0)                          
04ca  202efff4     move.l   -12(a6), d0                         
04ce  223c00000014 move.l   #20, d1                             
04d4  243c000000ff move.l   #255, d2                            
04da  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
04de  4efa0118     jmp      $5f8(pc)                            ; pc -> 05f8
04e2  202efff4     move.l   -12(a6), d0                         
04e6  223c00000015 move.l   #21, d1                             
04ec  4282         clr.l    d2                                  
04ee  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
04f2  202efff4     move.l   -12(a6), d0                         
04f6  223c00000016 move.l   #22, d1                             
04fc  4282         clr.l    d2                                  
04fe  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
0502  202efff4     move.l   -12(a6), d0                         
0506  223c00000017 move.l   #23, d1                             
050c  4282         clr.l    d2                                  
050e  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
0512  322efff2     move.w   -14(a6), d1                         
0516  48c1         ext.l    d1                                  
0518  202efff4     move.l   -12(a6), d0                         
051c  243c000000ff move.l   #255, d2                            
0522  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
0526  302efff2     move.w   -14(a6), d0                         
052a  04400014     subi.w   #20, d0                             
052e  41eeffec     lea.l    -20(a6), a0                         
0532  d1eeffd8     adda.l   -40(a6), a0                         
0536  1080         move.b   d0, (a0)                            
0538  4efa00be     jmp      $5f8(pc)                            ; pc -> 05f8
053c  4efa00ba     jmp      $5f8(pc)                            ; pc -> 05f8
0540  0c400001     cmpi.w   #1, d0                              
0544  6700fd4c     beq.w    $292                                
0548  0c400002     cmpi.w   #2, d0                              
054c  6700fddc     beq.w    $32a                                
0550  0c400003     cmpi.w   #3, d0                              
0554  6700fde2     beq.w    $338                                
0558  0c400004     cmpi.w   #4, d0                              
055c  6700fdda     beq.w    $338                                
0560  0c400005     cmpi.w   #5, d0                              
0564  6700fdd2     beq.w    $338                                
0568  0c400006     cmpi.w   #6, d0                              
056c  6700fdca     beq.w    $338                                
0570  0c400007     cmpi.w   #7, d0                              
0574  6700fdc2     beq.w    $338                                
0578  0c400008     cmpi.w   #8, d0                              
057c  6700fdde     beq.w    $35c                                
0580  0c400009     cmpi.w   #9, d0                              
0584  6700fdd6     beq.w    $35c                                
0588  0c40000a     cmpi.w   #10, d0                             
058c  6700fdce     beq.w    $35c                                
0590  0c40000b     cmpi.w   #11, d0                             
0594  6700fe1a     beq.w    $3b0                                
0598  0c40000c     cmpi.w   #12, d0                             
059c  6700fe12     beq.w    $3b0                                
05a0  0c40000d     cmpi.w   #13, d0                             
05a4  6700fe0a     beq.w    $3b0                                
05a8  0c40000e     cmpi.w   #14, d0                             
05ac  6700fe56     beq.w    $404                                
05b0  0c40000f     cmpi.w   #15, d0                             
05b4  6700fe4e     beq.w    $404                                
05b8  0c400010     cmpi.w   #16, d0                             
05bc  6700fe46     beq.w    $404                                
05c0  0c400011     cmpi.w   #17, d0                             
05c4  6700fe3e     beq.w    $404                                
05c8  0c400012     cmpi.w   #18, d0                             
05cc  6700fe36     beq.w    $404                                
05d0  0c400013     cmpi.w   #19, d0                             
05d4  6700fe2e     beq.w    $404                                
05d8  0c400014     cmpi.w   #20, d0                             
05dc  6700feb4     beq.w    $492                                
05e0  0c400015     cmpi.w   #21, d0                             
05e4  6700fefc     beq.w    $4e2                                
05e8  0c400016     cmpi.w   #22, d0                             
05ec  6700fef4     beq.w    $4e2                                
05f0  0c400017     cmpi.w   #23, d0                             
05f4  6700feec     beq.w    $4e2                                
05f8  4efafc88     jmp      $282(pc)                            ; pc -> 0282
05fc  4e5e         unlk     a6                                  
05fe  588f         addq.l   #4, a7                              
0600  4e75         rts                                          

; ---- CODE5:0602 ----
0602  42a7         clr.l    -(a7)                               
0604  4e56ffee     link.w   a6, #65518                          
0608  48ee0007fff0 movem.l  d0-d2, -16(a6)                      
060e  3d7c0003ffee move.w   #3, -18(a6)                         
0614  0c6e0008ffee cmpi.w   #8, -18(a6)                         
061a  6c000028     bge.w    $644                                
061e  4efa0010     jmp      $630(pc)                            ; pc -> 0630
0622  526effee     addq.w   #1, -18(a6)                         
0626  302effee     move.w   -18(a6), d0                         
062a  5340         subq.w   #1, d0                              
062c  4efaffe6     jmp      $614(pc)                            ; pc -> 0614
0630  322effee     move.w   -18(a6), d1                         
0634  48c1         ext.l    d1                                  
0636  202efff0     move.l   -16(a6), d0                         
063a  4282         clr.l    d2                                  
063c  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
0640  4efaffe0     jmp      $622(pc)                            ; pc -> 0622
0644  3d7c000effee move.w   #14, -18(a6)                        
064a  0c6e0018ffee cmpi.w   #24, -18(a6)                        
0650  6c000028     bge.w    $67a                                
0654  4efa0010     jmp      $666(pc)                            ; pc -> 0666
0658  526effee     addq.w   #1, -18(a6)                         
065c  302effee     move.w   -18(a6), d0                         
0660  5340         subq.w   #1, d0                              
0662  4efaffe6     jmp      $64a(pc)                            ; pc -> 064a
0666  322effee     move.w   -18(a6), d1                         
066a  48c1         ext.l    d1                                  
066c  202efff0     move.l   -16(a6), d0                         
0670  4282         clr.l    d2                                  
0672  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
0676  4efaffe0     jmp      $658(pc)                            ; pc -> 0658
067a  322efff6     move.w   -10(a6), d1                         
067e  48c1         ext.l    d1                                  
0680  202efff0     move.l   -16(a6), d0                         
0684  243c000000ff move.l   #255, d2                            
068a  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
068e  206efff8     movea.l  -8(a6), a0                          
0692  322efff6     move.w   -10(a6), d1                         
0696  5741         subq.w   #3, d1                              
0698  d0c1         adda.w   d1, a0                              
069a  10280002     move.b   2(a0), d0                           
069e  4880         ext.w    d0                                  
06a0  48c0         ext.l    d0                                  
06a2  81fc0005     divs.w   #5, d0                              
06a6  0640000b     addi.w   #11, d0                             
06aa  48c0         ext.l    d0                                  
06ac  2f00         move.l   d0, -(a7)                           
06ae  202efff0     move.l   -16(a6), d0                         
06b2  221f         move.l   (a7)+, d1                           
06b4  243c000000ff move.l   #255, d2                            
06ba  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
06be  206efff8     movea.l  -8(a6), a0                          
06c2  302efff6     move.w   -10(a6), d0                         
06c6  5740         subq.w   #3, d0                              
06c8  d0c0         adda.w   d0, a0                              
06ca  4a280007     tst.b    7(a0)                               
06ce  6700001a     beq.w    $6ea                                
06d2  202efff0     move.l   -16(a6), d0                         
06d6  223c00000014 move.l   #20, d1                             
06dc  243c000000ff move.l   #255, d2                            
06e2  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
06e6  4efa0012     jmp      $6fa(pc)                            ; pc -> 06fa
06ea  202efff0     move.l   -16(a6), d0                         
06ee  223c00000014 move.l   #20, d1                             
06f4  4282         clr.l    d2                                  
06f6  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
06fa  206efff8     movea.l  -8(a6), a0                          
06fe  322efff6     move.w   -10(a6), d1                         
0702  5741         subq.w   #3, d1                              
0704  d0c1         adda.w   d1, a0                              
0706  1028000c     move.b   12(a0), d0                          
070a  06000014     addi.b   #20, d0                             
070e  4880         ext.w    d0                                  
0710  48c0         ext.l    d0                                  
0712  2f00         move.l   d0, -(a7)                           
0714  202efff0     move.l   -16(a6), d0                         
0718  221f         move.l   (a7)+, d1                           
071a  243c000000ff move.l   #255, d2                            
0720  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
0724  4e5e         unlk     a6                                  
0726  588f         addq.l   #4, a7                              
0728  4e75         rts                                          
