
; ---- CODE12:0000 ----
0000  42a7         clr.l    -(a7)                               
0002  4e56ffec     link.w   a6, #65516                          
0006  2d40fff8     move.l   d0, -8(a6)                          
000a  206efff8     movea.l  -8(a6), a0                          
000e  d1fc000000f2 adda.l   #242, a0                            
0014  2d48ffec     move.l   a0, -20(a6)                         
0018  2f2deb82     move.l   -$147e(a5), -(a7)                   
001c  a873         _SetPort                                     ; trap $a873
001e  206effec     movea.l  -20(a6), a0                         
0022  0ca80005f370 cmpi.l   #390000, 852(a0)                    
002a  6c00003c     bge.w    $68                                 
002e  206effec     movea.l  -20(a6), a0                         
0032  06a800002710 addi.l   #10000, 852(a0)                     
003a  41fa01e8     lea.l    $224(pc), a0                        ; pc -> 0224
003e  2008         move.l   a0, d0                              
0040  223c00000001 move.l   #1, d1                              
0046  4ead00ca     jsr      $ca(a5)                             ; -> CODE1:026a (jt 21)
004a  206effec     movea.l  -20(a6), a0                         
004e  d1fc00000354 adda.l   #852, a0                            
0054  2008         move.l   a0, d0                              
0056  4ead00c2     jsr      $c2(a5)                             ; -> CODE1:2d1e (jt 20)
005a  203c000001f4 move.l   #500, d0                            
0060  4ead01da     jsr      $1da(a5)                            ; -> CODE1:5164 (jt 55)
0064  4efaffb8     jmp      $1e(pc)                             ; pc -> 001e
0068  206effec     movea.l  -20(a6), a0                         
006c  217c00061a80 move.l   #400000, 852(a0)                    
0074  206effec     movea.l  -20(a6), a0                         
0078  d1fc00000354 adda.l   #852, a0                            
007e  2008         move.l   a0, d0                              
0080  4ead00c2     jsr      $c2(a5)                             ; -> CODE1:2d1e (jt 20)
0084  206effec     movea.l  -20(a6), a0                         
0088  0ca8000f1b30 cmpi.l   #990000, 820(a0)                    
0090  6c00003c     bge.w    $ce                                 
0094  206effec     movea.l  -20(a6), a0                         
0098  06a800002710 addi.l   #10000, 820(a0)                     
00a0  41fa0182     lea.l    $224(pc), a0                        ; pc -> 0224
00a4  2008         move.l   a0, d0                              
00a6  223c00000001 move.l   #1, d1                              
00ac  4ead00ca     jsr      $ca(a5)                             ; -> CODE1:026a (jt 21)
00b0  206effec     movea.l  -20(a6), a0                         
00b4  d1fc00000334 adda.l   #820, a0                            
00ba  2008         move.l   a0, d0                              
00bc  4ead00c2     jsr      $c2(a5)                             ; -> CODE1:2d1e (jt 20)
00c0  203c000000fa move.l   #250, d0                            
00c6  4ead01da     jsr      $1da(a5)                            ; -> CODE1:5164 (jt 55)
00ca  4efaffb8     jmp      $84(pc)                             ; pc -> 0084
00ce  206effec     movea.l  -20(a6), a0                         
00d2  217c000f4240 move.l   #1000000, 820(a0)                   
00da  206effec     movea.l  -20(a6), a0                         
00de  d1fc00000334 adda.l   #820, a0                            
00e4  2008         move.l   a0, d0                              
00e6  4ead00c2     jsr      $c2(a5)                             ; -> CODE1:2d1e (jt 20)
00ea  206effec     movea.l  -20(a6), a0                         
00ee  117c000103b6 move.b   #1, 950(a0)                         
00f4  206effec     movea.l  -20(a6), a0                         
00f8  d1fc000003b6 adda.l   #950, a0                            
00fe  2008         move.l   a0, d0                              
0100  4ead0102     jsr      $102(a5)                            ; -> CODE1:1ecc (jt 28)
0104  42aefff4     clr.l    -12(a6)                             
0108  0cae0000000e cmpi.l   #14, -12(a6)                        
0110  6c00002e     bge.w    $140                                
0114  4efa0010     jmp      $126(pc)                            ; pc -> 0126
0118  52aefff4     addq.l   #1, -12(a6)                         
011c  202efff4     move.l   -12(a6), d0                         
0120  5380         subq.l   #1, d0                              
0122  4efaffe4     jmp      $108(pc)                            ; pc -> 0108
0126  41edebe0     lea.l    -$1420(a5), a0                      
012a  d1eefff4     adda.l   -12(a6), a0                         
012e  4210         clr.b    (a0)                                
0130  202effec     move.l   -20(a6), d0                         
0134  222efff4     move.l   -12(a6), d1                         
0138  4ead00ba     jsr      $ba(a5)                             ; -> CODE1:481a (jt 19)
013c  4efaffda     jmp      $118(pc)                            ; pc -> 0118
0140  42adeb92     clr.l    -$146e(a5)                          
0144  206efff8     movea.l  -8(a6), a0                          
0148  2d6801d2fff4 move.l   466(a0), -12(a6)                    
014e  202efff8     move.l   -8(a6), d0                          
0152  4eba00e2     jsr      $236(pc)                            ; pc -> 0236
0156  206efff8     movea.l  -8(a6), a0                          
015a  2d6801d2fff0 move.l   466(a0), -16(a6)                    
0160  206efff8     movea.l  -8(a6), a0                          
0164  216efff401d2 move.l   -12(a6), 466(a0)                    
016a  206effec     movea.l  -20(a6), a0                         
016e  117c000103c0 move.b   #1, 960(a0)                         
0174  206efff8     movea.l  -8(a6), a0                          
0178  4a2805c8     tst.b    1480(a0)                            
017c  6600000c     bne.w    $18a                                
0180  206efff8     movea.l  -8(a6), a0                          
0184  117c000105c8 move.b   #1, 1480(a0)                        
018a  203c00800000 move.l   #8388608, d0                        
0190  a14d         _PurgeMem                                    ; trap $a14d
0192  203c00800000 move.l   #8388608, d0                        
0198  a04c         _CompactMem                                  ; trap $a04c
019a  202efff8     move.l   -8(a6), d0                          
019e  4ead03ea     jsr      $3ea(a5)                            ; -> CODE10:035e (jt 121)
01a2  486d03ea     pea.l    $3ea(a5)                            
01a6  a9f1         _UnloadSeg                                   ; trap $a9f1
01a8  2f2deb82     move.l   -$147e(a5), -(a7)                   
01ac  a873         _SetPort                                     ; trap $a873
01ae  206efff8     movea.l  -8(a6), a0                          
01b2  202801d2     move.l   466(a0), d0                         
01b6  b0aefff0     cmp.l    -16(a6), d0                         
01ba  6c00003e     bge.w    $1fa                                
01be  206efff8     movea.l  -8(a6), a0                          
01c2  52a801d2     addq.l   #1, 466(a0)                         
01c6  202801d2     move.l   466(a0), d0                         
01ca  5380         subq.l   #1, d0                              
01cc  41fa0056     lea.l    $224(pc), a0                        ; pc -> 0224
01d0  2008         move.l   a0, d0                              
01d2  223c00000001 move.l   #1, d1                              
01d8  4ead00ca     jsr      $ca(a5)                             ; -> CODE1:026a (jt 21)
01dc  206efff8     movea.l  -8(a6), a0                          
01e0  d1fc000001d0 adda.l   #464, a0                            
01e6  2008         move.l   a0, d0                              
01e8  4ead0042     jsr      $42(a5)                             ; -> CODE1:1c68 (jt 4)
01ec  203c0000015e move.l   #350, d0                            
01f2  4ead01da     jsr      $1da(a5)                            ; -> CODE1:5164 (jt 55)
01f6  4efaffb6     jmp      $1ae(pc)                            ; pc -> 01ae
01fa  206efff8     movea.l  -8(a6), a0                          
01fe  216efff001d2 move.l   -16(a6), 466(a0)                    
0204  206efff8     movea.l  -8(a6), a0                          
0208  d1fc000001d0 adda.l   #464, a0                            
020e  2008         move.l   a0, d0                              
0210  4ead0042     jsr      $42(a5)                             ; -> CODE1:1c68 (jt 4)
0214  2f2dea1c     move.l   -$15e4(a5), -(a7)                   
0218  3f3c0005     move.w   #5, -(a7)                           
021c  a939         _EnableItem                                  ; trap $a939
021e  4e5e         unlk     a6                                  
0220  588f         addq.l   #4, a7                              
0222  4e75         rts                                          
0224  000e         dc.w $000e                                   
0226  ffff         dc.w     $ffff                               
0228  056f0025     bchg.b   d2, 37(a7)                          
022c  00030000     ori.b    #0, d3                              
0230  00000000     ori.b    #0, d0                              
0234  4e75         rts                                          

; ---- CODE12:0236 ----
0236  42a7         clr.l    -(a7)                               
0238  4e56fff0     link.w   a6, #65520                          
023c  2d40fff8     move.l   d0, -8(a6)                          
0240  3d7c0004fff0 move.w   #4, -16(a6)                         
0246  42a7         clr.l    -(a7)                               
0248  3f3c1586     move.w   #5510, -(a7)                        
024c  42a7         clr.l    -(a7)                               
024e  2f3cffffffff move.l   #4294967295, -(a7)                  
0254  a97c         _GetNewDialog                                ; trap $a97c
0256  205f         movea.l  (a7)+, a0                           
0258  2d48fff4     move.l   a0, -12(a6)                         
025c  322efff0     move.w   -16(a6), d1                         
0260  48c1         ext.l    d1                                  
0262  202efff4     move.l   -12(a6), d0                         
0266  243c000000ff move.l   #255, d2                            
026c  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
0270  42a7         clr.l    -(a7)                               
0272  486efff2     pea.l    -14(a6)                             
0276  a991         _ModalDialog                                 ; trap $a991
0278  302efff2     move.w   -14(a6), d0                         
027c  4efa0084     jmp      $302(pc)                            ; pc -> 0302
0280  2f2efff4     move.l   -12(a6), -(a7)                      
0284  a983         _DisposDialog                                ; trap $a983
0286  302efff0     move.w   -16(a6), d0                         
028a  5940         subq.w   #4, d0                              
028c  e348         lsl.w    #1, d0                              
028e  206efff8     movea.l  -8(a6), a0                          
0292  114000f2     move.b   d0, 242(a0)                         
0296  303c0004     move.w   #4, d0                              
029a  906efff0     sub.w    -16(a6), d0                         
029e  06400018     addi.w   #24, d0                             
02a2  206efff8     movea.l  -8(a6), a0                          
02a6  48c0         ext.l    d0                                  
02a8  214001d2     move.l   d0, 466(a0)                         
02ac  103c0001     move.b   #1, d0                              
02b0  4e5e         unlk     a6                                  
02b2  588f         addq.l   #4, a7                              
02b4  4e75         rts                                          
02b6  2f2efff4     move.l   -12(a6), -(a7)                      
02ba  a983         _DisposDialog                                ; trap $a983
02bc  4200         clr.b    d0                                  
02be  4e5e         unlk     a6                                  
02c0  588f         addq.l   #4, a7                              
02c2  4e75         rts                                          
02c4  302efff0     move.w   -16(a6), d0                         
02c8  b06efff2     cmp.w    -14(a6), d0                         
02cc  6700002c     beq.w    $2fa                                
02d0  322efff0     move.w   -16(a6), d1                         
02d4  48c1         ext.l    d1                                  
02d6  202efff4     move.l   -12(a6), d0                         
02da  4282         clr.l    d2                                  
02dc  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
02e0  322efff2     move.w   -14(a6), d1                         
02e4  48c1         ext.l    d1                                  
02e6  202efff4     move.l   -12(a6), d0                         
02ea  243c000000ff move.l   #255, d2                            
02f0  4ead038a     jsr      $38a(a5)                            ; -> CODE7:0000 (jt 109)
02f4  3d6efff2fff0 move.w   -14(a6), -16(a6)                    
02fa  4efa0054     jmp      $350(pc)                            ; pc -> 0350
02fe  4efa0050     jmp      $350(pc)                            ; pc -> 0350
0302  0c400001     cmpi.w   #1, d0                              
0306  6700ff78     beq.w    $280                                
030a  0c400002     cmpi.w   #2, d0                              
030e  67a6         beq.b    $2b6                                
0310  0c400004     cmpi.w   #4, d0                              
0314  67ae         beq.b    $2c4                                
0316  0c400005     cmpi.w   #5, d0                              
031a  67a8         beq.b    $2c4                                
031c  0c400006     cmpi.w   #6, d0                              
0320  67a2         beq.b    $2c4                                
0322  0c400007     cmpi.w   #7, d0                              
0326  679c         beq.b    $2c4                                
0328  0c400008     cmpi.w   #8, d0                              
032c  6796         beq.b    $2c4                                
032e  0c400009     cmpi.w   #9, d0                              
0332  6790         beq.b    $2c4                                
0334  0c40000a     cmpi.w   #10, d0                             
0338  678a         beq.b    $2c4                                
033a  0c40000b     cmpi.w   #11, d0                             
033e  6784         beq.b    $2c4                                
0340  0c40000c     cmpi.w   #12, d0                             
0344  6700ff7e     beq.w    $2c4                                
0348  0c40000d     cmpi.w   #13, d0                             
034c  6700ff76     beq.w    $2c4                                
0350  4efaff1e     jmp      $270(pc)                            ; pc -> 0270
0354  4e5e         unlk     a6                                  
0356  588f         addq.l   #4, a7                              
0358  4e75         rts                                          
