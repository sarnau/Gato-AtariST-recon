
; ---- CODE15:0000 ----
0000  42a7         clr.l    -(a7)                               
0002  4e56fff0     link.w   a6, #65520                          
0006  48ee0003fff4 movem.l  d0-d1, -12(a6)                      
000c  102efffb     move.b   -5(a6), d0                          
0010  4efa05d0     jmp      $5e2(pc)                            ; pc -> 05e2
0014  486efff0     pea.l    -16(a6)                             
0018  3f3c010b     move.w   #267, -(a7)                         
001c  3f3c002f     move.w   #47, -(a7)                          
0020  a880         _SetPt                                       ; trap $a880
0022  206efff4     movea.l  -12(a6), a0                         
0026  d1fc000000f2 adda.l   #242, a0                            
002c  2008         move.l   a0, d0                              
002e  41eefff0     lea.l    -16(a6), a0                         
0032  2208         move.l   a0, d1                              
0034  4ead0422     jsr      $422(a5)                            ; -> CODE13:0234 (jt 128)
0038  4efa0738     jmp      $772(pc)                            ; pc -> 0772
003c  486efff0     pea.l    -16(a6)                             
0040  3f3c0124     move.w   #292, -(a7)                         
0044  3f3c002f     move.w   #47, -(a7)                          
0048  a880         _SetPt                                       ; trap $a880
004a  206efff4     movea.l  -12(a6), a0                         
004e  d1fc000000f2 adda.l   #242, a0                            
0054  2008         move.l   a0, d0                              
0056  41eefff0     lea.l    -16(a6), a0                         
005a  2208         move.l   a0, d1                              
005c  4ead0422     jsr      $422(a5)                            ; -> CODE13:0234 (jt 128)
0060  4efa0710     jmp      $772(pc)                            ; pc -> 0772
0064  486efff0     pea.l    -16(a6)                             
0068  3f3c010b     move.w   #267, -(a7)                         
006c  3f3c0039     move.w   #57, -(a7)                          
0070  a880         _SetPt                                       ; trap $a880
0072  206efff4     movea.l  -12(a6), a0                         
0076  d1fc000000f2 adda.l   #242, a0                            
007c  2008         move.l   a0, d0                              
007e  41eefff0     lea.l    -16(a6), a0                         
0082  2208         move.l   a0, d1                              
0084  4ead0422     jsr      $422(a5)                            ; -> CODE13:0234 (jt 128)
0088  4efa06e8     jmp      $772(pc)                            ; pc -> 0772
008c  486efff0     pea.l    -16(a6)                             
0090  3f3c0124     move.w   #292, -(a7)                         
0094  3f3c0039     move.w   #57, -(a7)                          
0098  a880         _SetPt                                       ; trap $a880
009a  206efff4     movea.l  -12(a6), a0                         
009e  d1fc000000f2 adda.l   #242, a0                            
00a4  2008         move.l   a0, d0                              
00a6  41eefff0     lea.l    -16(a6), a0                         
00aa  2208         move.l   a0, d1                              
00ac  4ead0422     jsr      $422(a5)                            ; -> CODE13:0234 (jt 128)
00b0  4efa06c0     jmp      $772(pc)                            ; pc -> 0772
00b4  486efff0     pea.l    -16(a6)                             
00b8  3f3c010b     move.w   #267, -(a7)                         
00bc  3f3c0045     move.w   #69, -(a7)                          
00c0  a880         _SetPt                                       ; trap $a880
00c2  206efff4     movea.l  -12(a6), a0                         
00c6  d1fc000000f2 adda.l   #242, a0                            
00cc  2008         move.l   a0, d0                              
00ce  41eefff0     lea.l    -16(a6), a0                         
00d2  2208         move.l   a0, d1                              
00d4  4ead0422     jsr      $422(a5)                            ; -> CODE13:0234 (jt 128)
00d8  4efa0698     jmp      $772(pc)                            ; pc -> 0772
00dc  486efff0     pea.l    -16(a6)                             
00e0  3f3c0124     move.w   #292, -(a7)                         
00e4  3f3c0045     move.w   #69, -(a7)                          
00e8  a880         _SetPt                                       ; trap $a880
00ea  206efff4     movea.l  -12(a6), a0                         
00ee  d1fc000000f2 adda.l   #242, a0                            
00f4  2008         move.l   a0, d0                              
00f6  41eefff0     lea.l    -16(a6), a0                         
00fa  2208         move.l   a0, d1                              
00fc  4ead0422     jsr      $422(a5)                            ; -> CODE13:0234 (jt 128)
0100  4efa0670     jmp      $772(pc)                            ; pc -> 0772
0104  486efff0     pea.l    -16(a6)                             
0108  3f3c013d     move.w   #317, -(a7)                         
010c  3f3c0045     move.w   #69, -(a7)                          
0110  a880         _SetPt                                       ; trap $a880
0112  206efff4     movea.l  -12(a6), a0                         
0116  d1fc000000f2 adda.l   #242, a0                            
011c  2008         move.l   a0, d0                              
011e  41eefff0     lea.l    -16(a6), a0                         
0122  2208         move.l   a0, d1                              
0124  4ead0422     jsr      $422(a5)                            ; -> CODE13:0234 (jt 128)
0128  4efa0648     jmp      $772(pc)                            ; pc -> 0772
012c  486efff0     pea.l    -16(a6)                             
0130  3f3c010b     move.w   #267, -(a7)                         
0134  3f3c004f     move.w   #79, -(a7)                          
0138  a880         _SetPt                                       ; trap $a880
013a  206efff4     movea.l  -12(a6), a0                         
013e  d1fc000000f2 adda.l   #242, a0                            
0144  2008         move.l   a0, d0                              
0146  41eefff0     lea.l    -16(a6), a0                         
014a  2208         move.l   a0, d1                              
014c  4ead0422     jsr      $422(a5)                            ; -> CODE13:0234 (jt 128)
0150  4efa0620     jmp      $772(pc)                            ; pc -> 0772
0154  486efff0     pea.l    -16(a6)                             
0158  3f3c0124     move.w   #292, -(a7)                         
015c  3f3c004f     move.w   #79, -(a7)                          
0160  a880         _SetPt                                       ; trap $a880
0162  206efff4     movea.l  -12(a6), a0                         
0166  d1fc000000f2 adda.l   #242, a0                            
016c  2008         move.l   a0, d0                              
016e  41eefff0     lea.l    -16(a6), a0                         
0172  2208         move.l   a0, d1                              
0174  4ead0422     jsr      $422(a5)                            ; -> CODE13:0234 (jt 128)
0178  4efa05f8     jmp      $772(pc)                            ; pc -> 0772
017c  486efff0     pea.l    -16(a6)                             
0180  3f3c013e     move.w   #318, -(a7)                         
0184  3f3c004f     move.w   #79, -(a7)                          
0188  a880         _SetPt                                       ; trap $a880
018a  206efff4     movea.l  -12(a6), a0                         
018e  d1fc000000f2 adda.l   #242, a0                            
0194  2008         move.l   a0, d0                              
0196  41eefff0     lea.l    -16(a6), a0                         
019a  2208         move.l   a0, d1                              
019c  4ead0422     jsr      $422(a5)                            ; -> CODE13:0234 (jt 128)
01a0  4efa05d0     jmp      $772(pc)                            ; pc -> 0772
01a4  486efff0     pea.l    -16(a6)                             
01a8  3f3c00f4     move.w   #244, -(a7)                         
01ac  3f3c0034     move.w   #52, -(a7)                          
01b0  a880         _SetPt                                       ; trap $a880
01b2  206efff4     movea.l  -12(a6), a0                         
01b6  d1fc000000f2 adda.l   #242, a0                            
01bc  2008         move.l   a0, d0                              
01be  41eefff0     lea.l    -16(a6), a0                         
01c2  2208         move.l   a0, d1                              
01c4  4ead0422     jsr      $422(a5)                            ; -> CODE13:0234 (jt 128)
01c8  4efa05a8     jmp      $772(pc)                            ; pc -> 0772
01cc  486efff0     pea.l    -16(a6)                             
01d0  3f3c00f4     move.w   #244, -(a7)                         
01d4  3f3c004a     move.w   #74, -(a7)                          
01d8  a880         _SetPt                                       ; trap $a880
01da  206efff4     movea.l  -12(a6), a0                         
01de  d1fc000000f2 adda.l   #242, a0                            
01e4  2008         move.l   a0, d0                              
01e6  41eefff0     lea.l    -16(a6), a0                         
01ea  2208         move.l   a0, d1                              
01ec  4ead0422     jsr      $422(a5)                            ; -> CODE13:0234 (jt 128)
01f0  4efa0580     jmp      $772(pc)                            ; pc -> 0772
01f4  486efff0     pea.l    -16(a6)                             
01f8  3f3c01c5     move.w   #453, -(a7)                         
01fc  3f3c0016     move.w   #22, -(a7)                          
0200  a880         _SetPt                                       ; trap $a880
0202  202efff4     move.l   -12(a6), d0                         
0206  41eefff0     lea.l    -16(a6), a0                         
020a  2208         move.l   a0, d1                              
020c  4ead041a     jsr      $41a(a5)                            ; -> CODE13:049c (jt 127)
0210  4efa0560     jmp      $772(pc)                            ; pc -> 0772
0214  486efff0     pea.l    -16(a6)                             
0218  3f3c01be     move.w   #446, -(a7)                         
021c  3f3c001d     move.w   #29, -(a7)                          
0220  a880         _SetPt                                       ; trap $a880
0222  202efff4     move.l   -12(a6), d0                         
0226  41eefff0     lea.l    -16(a6), a0                         
022a  2208         move.l   a0, d1                              
022c  4ead041a     jsr      $41a(a5)                            ; -> CODE13:049c (jt 127)
0230  4efa0540     jmp      $772(pc)                            ; pc -> 0772
0234  486efff0     pea.l    -16(a6)                             
0238  3f3c01db     move.w   #475, -(a7)                         
023c  3f3c001e     move.w   #30, -(a7)                          
0240  a880         _SetPt                                       ; trap $a880
0242  202efff4     move.l   -12(a6), d0                         
0246  41eefff0     lea.l    -16(a6), a0                         
024a  2208         move.l   a0, d1                              
024c  4ead041a     jsr      $41a(a5)                            ; -> CODE13:049c (jt 127)
0250  4efa0520     jmp      $772(pc)                            ; pc -> 0772
0254  486efff0     pea.l    -16(a6)                             
0258  3f3c01cc     move.w   #460, -(a7)                         
025c  3f3c001d     move.w   #29, -(a7)                          
0260  a880         _SetPt                                       ; trap $a880
0262  202efff4     move.l   -12(a6), d0                         
0266  41eefff0     lea.l    -16(a6), a0                         
026a  2208         move.l   a0, d1                              
026c  4ead041a     jsr      $41a(a5)                            ; -> CODE13:049c (jt 127)
0270  4efa0500     jmp      $772(pc)                            ; pc -> 0772
0274  486efff0     pea.l    -16(a6)                             
0278  3f3c01c5     move.w   #453, -(a7)                         
027c  3f3c0025     move.w   #37, -(a7)                          
0280  a880         _SetPt                                       ; trap $a880
0282  202efff4     move.l   -12(a6), d0                         
0286  41eefff0     lea.l    -16(a6), a0                         
028a  2208         move.l   a0, d1                              
028c  4ead041a     jsr      $41a(a5)                            ; -> CODE13:049c (jt 127)
0290  4efa04e0     jmp      $772(pc)                            ; pc -> 0772
0294  486efff0     pea.l    -16(a6)                             
0298  3f3c0194     move.w   #404, -(a7)                         
029c  3f3c001c     move.w   #28, -(a7)                          
02a0  a880         _SetPt                                       ; trap $a880
02a2  206efff4     movea.l  -12(a6), a0                         
02a6  d1fc000000f2 adda.l   #242, a0                            
02ac  2008         move.l   a0, d0                              
02ae  41eefff0     lea.l    -16(a6), a0                         
02b2  2208         move.l   a0, d1                              
02b4  4ead0442     jsr      $442(a5)                            ; -> CODE13:0960 (jt 132)
02b8  4efa04b8     jmp      $772(pc)                            ; pc -> 0772
02bc  486efff0     pea.l    -16(a6)                             
02c0  3f3c017f     move.w   #383, -(a7)                         
02c4  3f3c0031     move.w   #49, -(a7)                          
02c8  a880         _SetPt                                       ; trap $a880
02ca  206efff4     movea.l  -12(a6), a0                         
02ce  d1fc000000f2 adda.l   #242, a0                            
02d4  2008         move.l   a0, d0                              
02d6  41eefff0     lea.l    -16(a6), a0                         
02da  2208         move.l   a0, d1                              
02dc  4ead0442     jsr      $442(a5)                            ; -> CODE13:0960 (jt 132)
02e0  4efa0490     jmp      $772(pc)                            ; pc -> 0772
02e4  486efff0     pea.l    -16(a6)                             
02e8  3f3c0194     move.w   #404, -(a7)                         
02ec  3f3c0030     move.w   #48, -(a7)                          
02f0  a880         _SetPt                                       ; trap $a880
02f2  206efff4     movea.l  -12(a6), a0                         
02f6  d1fc000000f2 adda.l   #242, a0                            
02fc  2008         move.l   a0, d0                              
02fe  41eefff0     lea.l    -16(a6), a0                         
0302  2208         move.l   a0, d1                              
0304  4ead0442     jsr      $442(a5)                            ; -> CODE13:0960 (jt 132)
0308  4efa0468     jmp      $772(pc)                            ; pc -> 0772
030c  486efff0     pea.l    -16(a6)                             
0310  3f3c01aa     move.w   #426, -(a7)                         
0314  3f3c0031     move.w   #49, -(a7)                          
0318  a880         _SetPt                                       ; trap $a880
031a  206efff4     movea.l  -12(a6), a0                         
031e  d1fc000000f2 adda.l   #242, a0                            
0324  2008         move.l   a0, d0                              
0326  41eefff0     lea.l    -16(a6), a0                         
032a  2208         move.l   a0, d1                              
032c  4ead0442     jsr      $442(a5)                            ; -> CODE13:0960 (jt 132)
0330  4efa0440     jmp      $772(pc)                            ; pc -> 0772
0334  486efff0     pea.l    -16(a6)                             
0338  3f3c0194     move.w   #404, -(a7)                         
033c  3f3c0045     move.w   #69, -(a7)                          
0340  a880         _SetPt                                       ; trap $a880
0342  206efff4     movea.l  -12(a6), a0                         
0346  d1fc000000f2 adda.l   #242, a0                            
034c  2008         move.l   a0, d0                              
034e  41eefff0     lea.l    -16(a6), a0                         
0352  2208         move.l   a0, d1                              
0354  4ead0442     jsr      $442(a5)                            ; -> CODE13:0960 (jt 132)
0358  4efa0418     jmp      $772(pc)                            ; pc -> 0772
035c  486efff0     pea.l    -16(a6)                             
0360  3f3c0168     move.w   #360, -(a7)                         
0364  3f3c0046     move.w   #70, -(a7)                          
0368  a880         _SetPt                                       ; trap $a880
036a  206efff4     movea.l  -12(a6), a0                         
036e  d1fc00000410 adda.l   #1040, a0                           
0374  2008         move.l   a0, d0                              
0376  41eefff0     lea.l    -16(a6), a0                         
037a  2208         move.l   a0, d1                              
037c  4ead0432     jsr      $432(a5)                            ; -> CODE13:0ace (jt 130)
0380  4efa03f0     jmp      $772(pc)                            ; pc -> 0772
0384  486efff0     pea.l    -16(a6)                             
0388  3f3c0168     move.w   #360, -(a7)                         
038c  3f3c003d     move.w   #61, -(a7)                          
0390  a880         _SetPt                                       ; trap $a880
0392  206efff4     movea.l  -12(a6), a0                         
0396  d1fc00000410 adda.l   #1040, a0                           
039c  2008         move.l   a0, d0                              
039e  41eefff0     lea.l    -16(a6), a0                         
03a2  2208         move.l   a0, d1                              
03a4  4ead0432     jsr      $432(a5)                            ; -> CODE13:0ace (jt 130)
03a8  4efa03c8     jmp      $772(pc)                            ; pc -> 0772
03ac  486efff0     pea.l    -16(a6)                             
03b0  3f3c0168     move.w   #360, -(a7)                         
03b4  3f3c0034     move.w   #52, -(a7)                          
03b8  a880         _SetPt                                       ; trap $a880
03ba  206efff4     movea.l  -12(a6), a0                         
03be  d1fc00000410 adda.l   #1040, a0                           
03c4  2008         move.l   a0, d0                              
03c6  41eefff0     lea.l    -16(a6), a0                         
03ca  2208         move.l   a0, d1                              
03cc  4ead0432     jsr      $432(a5)                            ; -> CODE13:0ace (jt 130)
03d0  4efa03a0     jmp      $772(pc)                            ; pc -> 0772
03d4  486efff0     pea.l    -16(a6)                             
03d8  3f3c0168     move.w   #360, -(a7)                         
03dc  3f3c002b     move.w   #43, -(a7)                          
03e0  a880         _SetPt                                       ; trap $a880
03e2  206efff4     movea.l  -12(a6), a0                         
03e6  d1fc00000410 adda.l   #1040, a0                           
03ec  2008         move.l   a0, d0                              
03ee  41eefff0     lea.l    -16(a6), a0                         
03f2  2208         move.l   a0, d1                              
03f4  4ead0432     jsr      $432(a5)                            ; -> CODE13:0ace (jt 130)
03f8  4efa0378     jmp      $772(pc)                            ; pc -> 0772
03fc  486efff0     pea.l    -16(a6)                             
0400  3f3c0168     move.w   #360, -(a7)                         
0404  3f3c0022     move.w   #34, -(a7)                          
0408  a880         _SetPt                                       ; trap $a880
040a  206efff4     movea.l  -12(a6), a0                         
040e  d1fc00000410 adda.l   #1040, a0                           
0414  2008         move.l   a0, d0                              
0416  41eefff0     lea.l    -16(a6), a0                         
041a  2208         move.l   a0, d1                              
041c  4ead0432     jsr      $432(a5)                            ; -> CODE13:0ace (jt 130)
0420  4efa0350     jmp      $772(pc)                            ; pc -> 0772
0424  486efff0     pea.l    -16(a6)                             
0428  3f3c0168     move.w   #360, -(a7)                         
042c  3f3c0019     move.w   #25, -(a7)                          
0430  a880         _SetPt                                       ; trap $a880
0432  206efff4     movea.l  -12(a6), a0                         
0436  d1fc00000410 adda.l   #1040, a0                           
043c  2008         move.l   a0, d0                              
043e  41eefff0     lea.l    -16(a6), a0                         
0442  2208         move.l   a0, d1                              
0444  4ead0432     jsr      $432(a5)                            ; -> CODE13:0ace (jt 130)
0448  4efa0328     jmp      $772(pc)                            ; pc -> 0772
044c  486efff0     pea.l    -16(a6)                             
0450  3f3c01cc     move.w   #460, -(a7)                         
0454  3f3c0035     move.w   #53, -(a7)                          
0458  a880         _SetPt                                       ; trap $a880
045a  206efff4     movea.l  -12(a6), a0                         
045e  d1fc000000f2 adda.l   #242, a0                            
0464  2008         move.l   a0, d0                              
0466  41eefff0     lea.l    -16(a6), a0                         
046a  2208         move.l   a0, d1                              
046c  4ead042a     jsr      $42a(a5)                            ; -> CODE13:05b4 (jt 129)
0470  4efa0300     jmp      $772(pc)                            ; pc -> 0772
0474  486efff0     pea.l    -16(a6)                             
0478  3f3c01cc     move.w   #460, -(a7)                         
047c  3f3c0041     move.w   #65, -(a7)                          
0480  a880         _SetPt                                       ; trap $a880
0482  206efff4     movea.l  -12(a6), a0                         
0486  d1fc000000f2 adda.l   #242, a0                            
048c  2008         move.l   a0, d0                              
048e  41eefff0     lea.l    -16(a6), a0                         
0492  2208         move.l   a0, d1                              
0494  4ead042a     jsr      $42a(a5)                            ; -> CODE13:05b4 (jt 129)
0498  4efa02d8     jmp      $772(pc)                            ; pc -> 0772
049c  486efff0     pea.l    -16(a6)                             
04a0  3f3c01cc     move.w   #460, -(a7)                         
04a4  3f3c004d     move.w   #77, -(a7)                          
04a8  a880         _SetPt                                       ; trap $a880
04aa  206efff4     movea.l  -12(a6), a0                         
04ae  d1fc000000f2 adda.l   #242, a0                            
04b4  2008         move.l   a0, d0                              
04b6  41eefff0     lea.l    -16(a6), a0                         
04ba  2208         move.l   a0, d1                              
04bc  4ead042a     jsr      $42a(a5)                            ; -> CODE13:05b4 (jt 129)
04c0  4efa02b0     jmp      $772(pc)                            ; pc -> 0772
04c4  2f2deb76     move.l   -$148a(a5), -(a7)                   
04c8  a91f         _SelectWindow                                ; trap $a91f
04ca  2f2deb7a     move.l   -$1486(a5), -(a7)                   
04ce  a91f         _SelectWindow                                ; trap $a91f
04d0  2f2deb7e     move.l   -$1482(a5), -(a7)                   
04d4  a91f         _SelectWindow                                ; trap $a91f
04d6  1b7c00ffeb71 move.b   #255, -$148f(a5)                    
04dc  422deb70     clr.b    -$1490(a5)                          
04e0  4efa0290     jmp      $772(pc)                            ; pc -> 0772
04e4  2f2deb86     move.l   -$147a(a5), -(a7)                   
04e8  a91f         _SelectWindow                                ; trap $a91f
04ea  2f2deb8e     move.l   -$1472(a5), -(a7)                   
04ee  a91f         _SelectWindow                                ; trap $a91f
04f0  422deb71     clr.b    -$148f(a5)                          
04f4  1b7c00ffeb70 move.b   #255, -$1490(a5)                    
04fa  4efa0276     jmp      $772(pc)                            ; pc -> 0772
04fe  206efff4     movea.l  -12(a6), a0                         
0502  0ca8000005dc cmpi.l   #1500, 932(a0)                      
050a  6c00001c     bge.w    $528                                
050e  2f2deb76     move.l   -$148a(a5), -(a7)                   
0512  a91f         _SelectWindow                                ; trap $a91f
0514  2f2deb7a     move.l   -$1486(a5), -(a7)                   
0518  a91f         _SelectWindow                                ; trap $a91f
051a  2f2deb8a     move.l   -$1476(a5), -(a7)                   
051e  a91f         _SelectWindow                                ; trap $a91f
0520  422deb71     clr.b    -$148f(a5)                          
0524  422deb70     clr.b    -$1490(a5)                          
0528  4efa0248     jmp      $772(pc)                            ; pc -> 0772
052c  206efff4     movea.l  -12(a6), a0                         
0530  226efff4     movea.l  -12(a6), a1                         
0534  20290476     move.l   1142(a1), d0                        
0538  2228047a     move.l   1146(a0), d1                        
053c  4eba023a     jsr      $778(pc)                            ; pc -> 0778
0540  4efa0230     jmp      $772(pc)                            ; pc -> 0772
0544  206efff4     movea.l  -12(a6), a0                         
0548  203c0000c350 move.l   #50000, d0                          
054e  22280692     move.l   1682(a0), d1                        
0552  4ead01d2     jsr      $1d2(a5)                            ; -> CODE1:0178 (jt 54)
0556  206efff4     movea.l  -12(a6), a0                         
055a  203c0000c350 move.l   #50000, d0                          
0560  24280476     move.l   1142(a0), d2                        
0564  c541         exg.l    d2, d1                              
0566  4ead01d2     jsr      $1d2(a5)                            ; -> CODE1:0178 (jt 54)
056a  c541         exg.l    d2, d1                              
056c  b481         cmp.l    d1, d2                              
056e  662a         bne.b    $59a                                
0570  206efff4     movea.l  -12(a6), a0                         
0574  203c0000c350 move.l   #50000, d0                          
057a  22280696     move.l   1686(a0), d1                        
057e  4ead01d2     jsr      $1d2(a5)                            ; -> CODE1:0178 (jt 54)
0582  206efff4     movea.l  -12(a6), a0                         
0586  203c0000c350 move.l   #50000, d0                          
058c  2428047a     move.l   1146(a0), d2                        
0590  c541         exg.l    d2, d1                              
0592  4ead01d2     jsr      $1d2(a5)                            ; -> CODE1:0178 (jt 54)
0596  c541         exg.l    d2, d1                              
0598  b481         cmp.l    d1, d2                              
059a  6706         beq.b    $5a2                                
059c  4a2deb70     tst.b    -$1490(a5)                          
05a0  6706         beq.b    $5a8                                
05a2  103c0001     move.b   #1, d0                              
05a6  6002         bra.b    $5aa                                
05a8  4200         clr.b    d0                                  
05aa  4a00         tst.b    d0                                  
05ac  6700002c     beq.w    $5da                                
05b0  206efff4     movea.l  -12(a6), a0                         
05b4  4a2805e7     tst.b    1511(a0)                            
05b8  6f00001a     ble.w    $5d4                                
05bc  206efff4     movea.l  -12(a6), a0                         
05c0  226efff4     movea.l  -12(a6), a1                         
05c4  20290692     move.l   1682(a1), d0                        
05c8  22280696     move.l   1686(a0), d1                        
05cc  4eba01aa     jsr      $778(pc)                            ; pc -> 0778
05d0  4efa0008     jmp      $5da(pc)                            ; pc -> 05da
05d4  3f3c0003     move.w   #3, -(a7)                           
05d8  a9c8         _SysBeep                                     ; trap $a9c8
05da  4efa0196     jmp      $772(pc)                            ; pc -> 0772
05de  4efa0192     jmp      $772(pc)                            ; pc -> 0772
05e2  0c000037     cmpi.b   #55, d0                             
05e6  6700fa2c     beq.w    $14                                 
05ea  0c000038     cmpi.b   #56, d0                             
05ee  6700fa4c     beq.w    $3c                                 
05f2  0c000039     cmpi.b   #57, d0                             
05f6  6700fa6c     beq.w    $64                                 
05fa  0c000030     cmpi.b   #48, d0                             
05fe  6700fa8c     beq.w    $8c                                 
0602  0c000031     cmpi.b   #49, d0                             
0606  6700faac     beq.w    $b4                                 
060a  0c000032     cmpi.b   #50, d0                             
060e  6700facc     beq.w    $dc                                 
0612  0c000033     cmpi.b   #51, d0                             
0616  6700faec     beq.w    $104                                
061a  0c000034     cmpi.b   #52, d0                             
061e  6700fb0c     beq.w    $12c                                
0622  0c000035     cmpi.b   #53, d0                             
0626  6700fb2c     beq.w    $154                                
062a  0c000036     cmpi.b   #54, d0                             
062e  6700fb4c     beq.w    $17c                                
0632  0c00002d     cmpi.b   #45, d0                             
0636  6700fb6c     beq.w    $1a4                                
063a  0c000060     cmpi.b   #96, d0                             
063e  6700fb8c     beq.w    $1cc                                
0642  0c000049     cmpi.b   #73, d0                             
0646  6700fbac     beq.w    $1f4                                
064a  0c00004a     cmpi.b   #74, d0                             
064e  6700fbc4     beq.w    $214                                
0652  0c00004b     cmpi.b   #75, d0                             
0656  6700fbdc     beq.w    $234                                
065a  0c00004c     cmpi.b   #76, d0                             
065e  6700fbf4     beq.w    $254                                
0662  0c00003c     cmpi.b   #60, d0                             
0666  6700fc0c     beq.w    $274                                
066a  0c000069     cmpi.b   #105, d0                            
066e  6700fc24     beq.w    $294                                
0672  0c00006a     cmpi.b   #106, d0                            
0676  6700fc44     beq.w    $2bc                                
067a  0c00006b     cmpi.b   #107, d0                            
067e  6700fc64     beq.w    $2e4                                
0682  0c00006c     cmpi.b   #108, d0                            
0686  6700fc84     beq.w    $30c                                
068a  0c00002c     cmpi.b   #44, d0                             
068e  6700fca4     beq.w    $334                                
0692  0c000071     cmpi.b   #113, d0                            
0696  6700fcc4     beq.w    $35c                                
069a  0c000051     cmpi.b   #81, d0                             
069e  6700fcbc     beq.w    $35c                                
06a2  0c000077     cmpi.b   #119, d0                            
06a6  6700fcdc     beq.w    $384                                
06aa  0c000057     cmpi.b   #87, d0                             
06ae  6700fcd4     beq.w    $384                                
06b2  0c000065     cmpi.b   #101, d0                            
06b6  6700fcf4     beq.w    $3ac                                
06ba  0c000045     cmpi.b   #69, d0                             
06be  6700fcec     beq.w    $3ac                                
06c2  0c000072     cmpi.b   #114, d0                            
06c6  6700fd0c     beq.w    $3d4                                
06ca  0c000052     cmpi.b   #82, d0                             
06ce  6700fd04     beq.w    $3d4                                
06d2  0c000074     cmpi.b   #116, d0                            
06d6  6700fd24     beq.w    $3fc                                
06da  0c000054     cmpi.b   #84, d0                             
06de  6700fd1c     beq.w    $3fc                                
06e2  0c000079     cmpi.b   #121, d0                            
06e6  6700fd3c     beq.w    $424                                
06ea  0c000059     cmpi.b   #89, d0                             
06ee  6700fd34     beq.w    $424                                
06f2  0c000062     cmpi.b   #98, d0                             
06f6  6700fd54     beq.w    $44c                                
06fa  0c000042     cmpi.b   #66, d0                             
06fe  6700fd4c     beq.w    $44c                                
0702  0c00006f     cmpi.b   #111, d0                            
0706  6700fd6c     beq.w    $474                                
070a  0c00004f     cmpi.b   #79, d0                             
070e  6700fd64     beq.w    $474                                
0712  0c000064     cmpi.b   #100, d0                            
0716  6700fd84     beq.w    $49c                                
071a  0c000044     cmpi.b   #68, d0                             
071e  6700fd7c     beq.w    $49c                                
0722  0c000050     cmpi.b   #80, d0                             
0726  6700fd9c     beq.w    $4c4                                
072a  0c000070     cmpi.b   #112, d0                            
072e  6700fd94     beq.w    $4c4                                
0732  0c00004d     cmpi.b   #77, d0                             
0736  6700fdac     beq.w    $4e4                                
073a  0c00006d     cmpi.b   #109, d0                            
073e  6700fda4     beq.w    $4e4                                
0742  0c000043     cmpi.b   #67, d0                             
0746  6700fdb6     beq.w    $4fe                                
074a  0c000063     cmpi.b   #99, d0                             
074e  6700fdae     beq.w    $4fe                                
0752  0c000047     cmpi.b   #71, d0                             
0756  6700fdd4     beq.w    $52c                                
075a  0c000067     cmpi.b   #103, d0                            
075e  6700fdcc     beq.w    $52c                                
0762  0c000053     cmpi.b   #83, d0                             
0766  6700fddc     beq.w    $544                                
076a  0c000073     cmpi.b   #115, d0                            
076e  6700fdd4     beq.w    $544                                
0772  4e5e         unlk     a6                                  
0774  588f         addq.l   #4, a7                              
0776  4e75         rts                                          

; ---- CODE15:0778 ----
0778  42a7         clr.l    -(a7)                               
077a  4e56ffe4     link.w   a6, #65508                          
077e  48ee0003fff4 movem.l  d0-d1, -12(a6)                      
0784  4a2deb70     tst.b    -$1490(a5)                          
0788  67000036     beq.w    $7c0                                
078c  2f2deb86     move.l   -$147a(a5), -(a7)                   
0790  a873         _SetPort                                     ; trap $a873
0792  203c0000038d move.l   #909, d0                            
0798  222efff4     move.l   -12(a6), d1                         
079c  4ead01d2     jsr      $1d2(a5)                            ; -> CODE1:0178 (jt 54)
07a0  068100000012 addi.l   #18, d1                             
07a6  3d41ffe6     move.w   d1, -26(a6)                         
07aa  203c0000038d move.l   #909, d0                            
07b0  222efff8     move.l   -8(a6), d1                          
07b4  4ead01d2     jsr      $1d2(a5)                            ; -> CODE1:0178 (jt 54)
07b8  3d41ffe4     move.w   d1, -28(a6)                         
07bc  4efa0044     jmp      $802(pc)                            ; pc -> 0802 "?<"
07c0  2f2deb76     move.l   -$148a(a5), -(a7)                   
07c4  a873         _SetPort                                     ; trap $a873
07c6  203c0000c350 move.l   #50000, d0                          
07cc  222efff4     move.l   -12(a6), d1                         
07d0  4ead01c2     jsr      $1c2(a5)                            ; -> CODE1:0178 (jt 52)
07d4  2200         move.l   d0, d1                              
07d6  203c000001c7 move.l   #455, d0                            
07dc  4ead01d2     jsr      $1d2(a5)                            ; -> CODE1:0178 (jt 54)
07e0  3d41ffe6     move.w   d1, -26(a6)                         
07e4  203c0000c350 move.l   #50000, d0                          
07ea  222efff8     move.l   -8(a6), d1                          
07ee  4ead01c2     jsr      $1c2(a5)                            ; -> CODE1:0178 (jt 52)
07f2  2200         move.l   d0, d1                              
07f4  203c000001c7 move.l   #455, d0                            
07fa  4ead01d2     jsr      $1d2(a5)                            ; -> CODE1:0178 (jt 54)
07fe  3d41ffe4     move.w   d1, -28(a6)                         
0802  3f3c000a     move.w   #10, -(a7)                          
0806  a89c         _PenMode                                     ; trap $a89c
0808  2d7c00000002 move.l   #2, -24(a6)                         
0810  0cae0000000c cmpi.l   #12, -24(a6)                        
0818  6c00004e     bge.w    $868                                
081c  4efa000a     jmp      $828(pc)                            ; pc -> 0828
0820  54aeffe8     addq.l   #2, -24(a6)                         
0824  4efaffea     jmp      $810(pc)                            ; pc -> 0810
0828  486effec     pea.l    -20(a6)                             
082c  302effe6     move.w   -26(a6), d0                         
0830  48c0         ext.l    d0                                  
0832  90aeffe8     sub.l    -24(a6), d0                         
0836  3f00         move.w   d0, -(a7)                           
0838  302effe4     move.w   -28(a6), d0                         
083c  48c0         ext.l    d0                                  
083e  90aeffe8     sub.l    -24(a6), d0                         
0842  3f00         move.w   d0, -(a7)                           
0844  302effe6     move.w   -26(a6), d0                         
0848  48c0         ext.l    d0                                  
084a  d0aeffe8     add.l    -24(a6), d0                         
084e  3f00         move.w   d0, -(a7)                           
0850  302effe4     move.w   -28(a6), d0                         
0854  48c0         ext.l    d0                                  
0856  d0aeffe8     add.l    -24(a6), d0                         
085a  3f00         move.w   d0, -(a7)                           
085c  a8a7         _SetRect                                     ; trap $a8a7
085e  486effec     pea.l    -20(a6)                             
0862  a8b7         _FrameOval                                   ; trap $a8b7
0864  4efaffba     jmp      $820(pc)                            ; pc -> 0820
0868  2d7c0000000a move.l   #10, -24(a6)                        
0870  4aaeffe8     tst.l    -24(a6)                             
0874  6f00004e     ble.w    $8c4                                
0878  4efa000a     jmp      $884(pc)                            ; pc -> 0884
087c  55aeffe8     subq.l   #2, -24(a6)                         
0880  4efaffee     jmp      $870(pc)                            ; pc -> 0870
0884  486effec     pea.l    -20(a6)                             
0888  302effe6     move.w   -26(a6), d0                         
088c  48c0         ext.l    d0                                  
088e  90aeffe8     sub.l    -24(a6), d0                         
0892  3f00         move.w   d0, -(a7)                           
0894  302effe4     move.w   -28(a6), d0                         
0898  48c0         ext.l    d0                                  
089a  90aeffe8     sub.l    -24(a6), d0                         
089e  3f00         move.w   d0, -(a7)                           
08a0  302effe6     move.w   -26(a6), d0                         
08a4  48c0         ext.l    d0                                  
08a6  d0aeffe8     add.l    -24(a6), d0                         
08aa  3f00         move.w   d0, -(a7)                           
08ac  302effe4     move.w   -28(a6), d0                         
08b0  48c0         ext.l    d0                                  
08b2  d0aeffe8     add.l    -24(a6), d0                         
08b6  3f00         move.w   d0, -(a7)                           
08b8  a8a7         _SetRect                                     ; trap $a8a7
08ba  486effec     pea.l    -20(a6)                             
08be  a8b7         _FrameOval                                   ; trap $a8b7
08c0  4efaffba     jmp      $87c(pc)                            ; pc -> 087c
08c4  3f3c0008     move.w   #8, -(a7)                           
08c8  a89c         _PenMode                                     ; trap $a89c
08ca  4e5e         unlk     a6                                  
08cc  588f         addq.l   #4, a7                              
08ce  4e75         rts                                          
