
; ---- CODE2:0000 ----
0000  41fa0026     lea.l    $28(pc), a0                         ; pc -> 0028
0004  20b8029e     move.l   $29e.w, (a0)                        
0008  41fa001c     lea.l    $26(pc), a0                         ; pc -> 0026 "Nu"
000c  21c8029e     move.l   a0, $29e.w                          
0010  4eba001a     jsr      $2c(pc)                             ; pc -> 002c
0014  0c400022     cmpi.w   #34, d0                             
0018  66000004     bne.w    $1e                                 
001c  4240         clr.w    d0                                  
001e  41fa0008     lea.l    $28(pc), a0                         ; pc -> 0028
0022  21d0029e     move.l   (a0), $29e.w                        
0026  4e75         rts                                          
0028  00000000     ori.b    #0, d0                              

; ---- CODE2:002c ----
002c  48e77ffe     movem.l  d1-d7/a0-a6, -(a7)                  
0030  40e7         move.w   sr, -(a7)                           
0032  007c0300     ori.w    #768, sr                            
0036  4eba024a     jsr      $282(pc)                            ; pc -> 0282 "08"
003a  247c00320003 movea.l  #3276803, a2                        
0040  d5fc000e0006 adda.l   #917510, a2                         
0046  1412         move.b   (a2), d2                            
0048  6b0000f6     bmi.w    $140                                
004c  203c00000258 move.l   #600, d0                            
0052  a11e         _NewPtr                                      ; trap $a11e
0054  45fa015e     lea.l    $1b4(pc), a2                        ; pc -> 01b4
0058  2488         move.l   a0, (a2)                            
005a  67000110     beq.w    $16c                                
005e  4eba0222     jsr      $282(pc)                            ; pc -> 0282 "08"
0062  41fa0110     lea.l    $174(pc), a0                        ; pc -> 0174
0066  317cfffb0018 move.w   #65531, 24(a0)                      
006c  45fa0146     lea.l    $1b4(pc), a2                        ; pc -> 01b4
0070  21520020     move.l   (a2), 32(a0)                        
0074  217c00000200 move.l   #512, 36(a0)                        
007c  217c00062c00 move.l   #404480, 46(a0)                     
0084  317c0001002c move.w   #1, 44(a0)                          
008a  22780134     movea.l  $134.w, a1                          
008e  32290012     move.w   18(a1), d1                          
0092  31410016     move.w   d1, 22(a0)                          
0096  a002         _Read                                        ; trap $a002
0098  207a011a     movea.l  $1b4(pc), a0                        ; pc -> 01b4
009c  a01f         _DisposPtr                                   ; trap $a01f
009e  4eba01e2     jsr      $282(pc)                            ; pc -> 0282 "08"
00a2  4eba0196     jsr      $23a(pc)                            ; pc -> 023a
00a6  303c0000     move.w   #0, d0                              
00aa  4eba0112     jsr      $1be(pc)                            ; pc -> 01be
00ae  303c0004     move.w   #4, d0                              
00b2  4eba010a     jsr      $1be(pc)                            ; pc -> 01be
00b6  303c2490     move.w   #9360, d0                           
00ba  4eba013a     jsr      $1f6(pc)                            ; pc -> 01f6
00be  303c5b68     move.w   #23400, d0                          
00c2  4eba0132     jsr      $1f6(pc)                            ; pc -> 01f6
00c6  383c0320     move.w   #800, d4                            
00ca  3c3c1004     move.w   #4100, d6                           
00ce  3e3c1194     move.w   #4500, d7                           
00d2  dc44         add.w    d4, d6                              
00d4  de44         add.w    d4, d7                              
00d6  40e7         move.w   sr, -(a7)                           
00d8  007c0300     ori.w    #768, sr                            
00dc  303c0001     move.w   #1, d0                              
00e0  4eba00dc     jsr      $1be(pc)                            ; pc -> 01be
00e4  4eba00e6     jsr      $1cc(pc)                            ; pc -> 01cc "2<"
00e8  267c0003fa00 movea.l  #260608, a3                         
00ee  d7fc00040300 adda.l   #262912, a3                         
00f4  0c420190     cmpi.w   #400, d2                            
00f8  6b00006c     bmi.w    $166                                
00fc  b444         cmp.w    d4, d2                              
00fe  6a000066     bpl.w    $166                                
0102  16bc00fe     move.b   #254, (a3)                          
0106  d6fc0002     adda.w   #2, a3                              
010a  4eba00c0     jsr      $1cc(pc)                            ; pc -> 01cc "2<"
010e  b446         cmp.w    d6, d2                              
0110  6b000054     bmi.w    $166                                
0114  b447         cmp.w    d7, d2                              
0116  6a00004e     bpl.w    $166                                
011a  16bc00fd     move.b   #253, (a3)                          
011e  d6fc0002     adda.w   #2, a3                              
0122  4eba00a8     jsr      $1cc(pc)                            ; pc -> 01cc "2<"
0126  b446         cmp.w    d6, d2                              
0128  6b00003c     bmi.w    $166                                
012c  b447         cmp.w    d7, d2                              
012e  6a000036     bpl.w    $166                                
0132  16bc00fc     move.b   #252, (a3)                          
0136  d6fc0002     adda.w   #2, a3                              
013a  46df         move.w   (a7)+, sr                           
013c  4eba000e     jsr      $14c(pc)                            ; pc -> 014c "0<"
0140  303c0022     move.w   #34, d0                             
0144  46df         move.w   (a7)+, sr                           
0146  4cdf7ffe     movem.l  (a7)+, d1-d7/a0-a6                  
014a  4e75         rts                                          

; ---- CODE2:014c ----
014c  303c0001     move.w   #1, d0                              
0150  4eba006c     jsr      $1be(pc)                            ; pc -> 01be
0154  303c0004     move.w   #4, d0                              
0158  4eba0064     jsr      $1be(pc)                            ; pc -> 01be
015c  303c2490     move.w   #9360, d0                           
0160  4eba0094     jsr      $1f6(pc)                            ; pc -> 01f6
0164  4e75         rts                                          
0166  46df         move.w   (a7)+, sr                           
0168  4ebaffe2     jsr      $14c(pc)                            ; pc -> 014c "0<"
016c  303c000f     move.w   #15, d0                             
0170  4efaffd2     jmp      $144(pc)                            ; pc -> 0144
0174  00000000     ori.b    #0, d0                              
0178  00000000     ori.b    #0, d0                              
017c  00000000     ori.b    #0, d0                              
0180  00000000     ori.b    #0, d0                              
0184  00000000     ori.b    #0, d0                              
0188  00000000     ori.b    #0, d0                              
018c  00000000     ori.b    #0, d0                              
0190  00000000     ori.b    #0, d0                              
0194  00000000     ori.b    #0, d0                              
0198  00000000     ori.b    #0, d0                              
019c  00000000     ori.b    #0, d0                              
01a0  00000000     ori.b    #0, d0                              
01a4  00000000     ori.b    #0, d0                              
01a8  00000000     ori.b    #0, d0                              
01ac  00000000     ori.b    #0, d0                              
01b0  00000000     ori.b    #0, d0                              
01b4  00000000     ori.b    #0, d0                              

; ---- CODE2:01b8 ----
01b8  2f380252     move.l   $252.w, -(a7)                       
01bc  4e75         rts                                          

; ---- CODE2:01be ----
01be  4ebafff8     jsr      $1b8(pc)                            ; pc -> 01b8
01c2  4a280e00     tst.b    3584(a0)                            
01c6  4a280c00     tst.b    3072(a0)                            
01ca  4e75         rts                                          

; ---- CODE2:01cc ----
01cc  323c002a     move.w   #42, d1                             
01d0  004100a0     ori.w    #160, d1                            
01d4  4242         clr.w    d2                                  
01d6  287c00dff9ff movea.l  #14678527, a4                       
01dc  303c2edf     move.w   #11999, d0                          
01e0  4245         clr.w    d5                                  
01e2  1a14         move.b   (a4), d5                            
01e4  6afc         bpl.b    $1e2                                
01e6  ba01         cmp.b    d1, d5                              
01e8  6700000a     beq.w    $1f4                                
01ec  4245         clr.w    d5                                  
01ee  5242         addq.w   #1, d2                              
01f0  51c8fff0     dbra     d0, $1e2                            
01f4  4e75         rts                                          

; ---- CODE2:01f6 ----
01f6  48e76020     movem.l  d1-d2/a2, -(a7)                     
01fa  40e7         move.w   sr, -(a7)                           
01fc  247801d4     movea.l  $1d4.w, a2                          
0200  142a1c00     move.b   7168(a2), d2                        
0204  157c00201c00 move.b   #32, 7168(a2)                       
020a  027cf8ff     andi.w   #63743, sr                          
020e  15401000     move.b   d0, 4096(a2)                        
0212  e158         rol.w    #8, d0                              
0214  15401200     move.b   d0, 4608(a2)                        
0218  082a00051a00 btst.b   #5, 6656(a2)                        
021e  67f8         beq.b    $218                                
0220  157c00041000 move.b   #4, 4096(a2)                        
0226  422a1200     clr.b    4608(a2)                            
022a  00020080     ori.b    #128, d2                            
022e  15421c00     move.b   d2, 7168(a2)                        
0232  46df         move.w   (a7)+, sr                           
0234  4cdf0406     movem.l  (a7)+, d1-d2/a2                     
0238  4e75         rts                                          

; ---- CODE2:023a ----
023a  41fa0026     lea.l    $262(pc), a0                        ; pc -> 0262
023e  4250         clr.w    (a0)                                
0240  303c0001     move.w   #1, d0                              
0244  4ebaff78     jsr      $1be(pc)                            ; pc -> 01be
0248  4eba001a     jsr      $264(pc)                            ; pc -> 0264
024c  4a42         tst.w    d2                                  
024e  67000010     beq.w    $260                                
0252  41fa000e     lea.l    $262(pc), a0                        ; pc -> 0262
0256  5250         addq.w   #1, (a0)                            
0258  3410         move.w   (a0), d2                            
025a  0c420014     cmpi.w   #20, d2                             
025e  6be0         bmi.b    $240                                
0260  4e75         rts                                          
0262  00002c78     ori.b    #120, d0                            
0266  01d8         bset.b   d0, (a0)+                           
0268  5c8e         addq.l   #6, a6                              
026a  4bfa000c     lea.l    $278(pc), a5                        ; pc -> 0278
026e  45fa000c     lea.l    $27c(pc), a2                        ; pc -> 027c
0272  2f38022a     move.l   $22a.w, -(a7)                       
0276  4e75         rts                                          
0278  ffff         dc.w     $ffff                               
027a  ffff         dc.w     $ffff                               
027c  d5aa96de     add.l    d2, -26914(a2)                      
0280  aaff         dc.w $aaff                                   ; trap $aaff

; ---- CODE2:0282 ----
0282  30380008     move.w   $8.w, d0                            
0286  08000006     btst.b   #6, d0                              
028a  663c         bne.b    $2c8                                
028c  203c00008009 move.l   #32777, d0                          
0292  068000308001 addi.l   #3178497, d0                        
0298  207c0000002c movea.l  #44, a0                             
029e  2080         move.l   d0, (a0)                            
02a0  21400044     move.l   d0, 68(a0)                          
02a4  21400048     move.l   d0, 72(a0)                          
02a8  2140004c     move.l   d0, 76(a0)                          
02ac  21400050     move.l   d0, 80(a0)                          
02b0  21c0000c     move.l   d0, $c.w                            
02b4  21c00010     move.l   d0, $10.w                           
02b8  21c00014     move.l   d0, $14.w                           
02bc  21c00018     move.l   d0, $18.w                           
02c0  21c0001c     move.l   d0, $1c.w                           
02c4  21c00024     move.l   d0, $24.w                           
02c8  4e75         rts                                          

; ---- CODE2:02ca ----
02ca  42a7         clr.l    -(a7)                               
02cc  4e56fffa     link.w   a6, #65530                          
02d0  3d7c000cfffa move.w   #12, -6(a6)                         
02d6  4ebafd28     jsr      $0(pc)                              ; pc -> 0000
02da  3d40fffa     move.w   d0, -6(a6)                          
02de  4a6efffa     tst.w    -6(a6)                              
02e2  6700000e     beq.w    $2f2                                
02e6  302efffa     move.w   -6(a6), d0                          
02ea  0640000a     addi.w   #10, d0                             
02ee  3d40fffa     move.w   d0, -6(a6)                          
02f2  302efffa     move.w   -6(a6), d0                          
02f6  48c0         ext.l    d0                                  
02f8  4e5e         unlk     a6                                  
02fa  588f         addq.l   #4, a7                              
02fc  4e75         rts                                          
