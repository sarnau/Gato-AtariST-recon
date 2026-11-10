; GATO 1.3 Macintosh CODE resource 2.
;
; Hand-written 68000 copy-protection code reconstructed one-for-one from the
; original CODE 2 resource.  This is Motorola/vasm syntax for a plain binary
; section.  run_copy_protection_check is the jump-table-visible entry point at
; segment offset $02ca; all earlier routines are internal.
;
; Register ABI of the exported entry:
;   result: D0.l = 0 when accepted, 25 when the disk check fails.

        section code,code

BusErrVct               equ     $0008
AddrErrVct              equ     $000c
IllInstVct              equ     $0010
ZeroDivVct              equ     $0014
ChkVct                  equ     $0018
TrapVVct                equ     $001c
TraceVct                equ     $0024
Line1111                equ     $002c
AutoInt4                equ     $0070
AutoInt5                equ     $0074
AutoInt6                equ     $0078
AutoInt7                equ     $007c

SonyVars                equ     $0134
VIA                     equ     $01d4
SCCRd                   equ     $01d8
JRdAddr                 equ     $022a
JAdrDisk                equ     $0252
Key1Trans               equ     $029e

ROM_VERSION_BYTE        equ     $00400009
IWM_Q6L                 equ     $00dff9ff
SoundLow                equ     $0007fd00
SONY_CURRENT_DRIVE      equ     $0012
DEBUGGER_POISON_VECTOR  equ     $0031000a

; Temporarily replace the keyboard translator hook with an RTS while the disk
; check runs.  verify_original_disk returns $22 for acceptance and $0f for a
; failed allocation or measurement; $22 is mapped to the public success value.
copy_protection_entry:
        lea     saved_key1_trans(pc),a0
        move.l  Key1Trans.w,(a0)
        lea     key1_trans_rts(pc),a0
        move.l  a0,Key1Trans.w
        jsr     verify_original_disk(pc)
        cmpi.w  #$22,d0
        bne.w   .restore_key1_trans
        clr.w   d0
.restore_key1_trans:
        lea     saved_key1_trans(pc),a0
        move.l  (a0),Key1Trans.w
key1_trans_rts:
        rts
saved_key1_trans:
        dc.l    0

; Returns $22 when the check is accepted and $0f on failure.  The public
; wrapper adds ten to the failure value, yielding 25.
verify_original_disk:
        movem.l d1-d7/a0-a6,-(sp)
        move.w  sr,-(sp)
        ori.w   #$0300,sr
        jsr     disable_debugger(pc)

        ; Obfuscated addition from the original computes ROM_VERSION_BYTE.
        movea.l #$00320003,a2
        adda.l  #$000e0006,a2
        move.b  (a2),d2
        bmi.w   accepted_result

        move.l  #600,d0
        linea   $11e                     ; _NewPtr
        lea     sector_buffer(pc),a2
        move.l  a0,(a2)
        beq.w   protection_failed

        jsr     disable_debugger(pc)
        lea     read_parameter_block(pc),a0
        move.w  #-$0005,24(a0)         ; ioRefNum = .Sony driver
        lea     sector_buffer(pc),a2
        move.l  (a2),32(a0)            ; ioBuffer
        move.l  #512,36(a0)            ; ioReqCount
        move.l  #$00062c00,46(a0)      ; absolute disk offset
        move.w  #1,44(a0)              ; fsFromStart
        movea.l SonyVars.w,a1
        move.w  SONY_CURRENT_DRIVE(a1),d1
        move.w  d1,22(a0)              ; current drive number
        linea   $002                     ; _Read
        movea.l sector_buffer(pc),a0
        linea   $01f                     ; _DisposPtr

        jsr     disable_debugger(pc)
        jsr     seek_protection_track(pc)
        move.w  #0,d0
        jsr     drive_command(pc)
        move.w  #4,d0
        jsr     drive_command(pc)
        move.w  #9360,d0
        jsr     delay_via_ticks(pc)
        move.w  #23400,d0
        jsr     delay_via_ticks(pc)

        move.w  #800,d4
        move.w  #4100,d6
        move.w  #4500,d7
        add.w   d4,d6                   ; 4900
        add.w   d4,d7                   ; 5300
        move.w  sr,-(sp)
        ori.w   #$0300,sr
        move.w  #1,d0
        jsr     drive_command(pc)

        jsr     measure_bytes_to_sync(pc)
        ; The same obfuscated addition computes SoundLow.
        movea.l #$0003fa00,a3
        adda.l  #$00040300,a3
        cmpi.w  #400,d2
        bmi.w   bad_measurement
        cmp.w   d4,d2
        bpl.w   bad_measurement
        move.b  #$fe,(a3)
        adda.w  #2,a3

        jsr     measure_bytes_to_sync(pc)
        cmp.w   d6,d2
        bmi.w   bad_measurement
        cmp.w   d7,d2
        bpl.w   bad_measurement
        move.b  #$fd,(a3)
        adda.w  #2,a3

        jsr     measure_bytes_to_sync(pc)
        cmp.w   d6,d2
        bmi.w   bad_measurement
        cmp.w   d7,d2
        bpl.w   bad_measurement
        move.b  #$fc,(a3)
        adda.w  #2,a3

        move.w  (sp)+,sr
        jsr     finish_disk_access(pc)
accepted_result:
        move.w  #$22,d0
restore_outer_state:
        move.w  (sp)+,sr
        movem.l (sp)+,d1-d7/a0-a6
        rts

finish_disk_access:
        move.w  #1,d0
        jsr     drive_command(pc)
        move.w  #4,d0
        jsr     drive_command(pc)
        move.w  #9360,d0
        jsr     delay_via_ticks(pc)
        rts

bad_measurement:
        move.w  (sp)+,sr
        jsr     finish_disk_access(pc)
protection_failed:
        move.w  #$0f,d0
        jmp     restore_outer_state(pc)

; Macintosh File Manager parameter block, cleared in the original segment.
read_parameter_block:
        dcb.b   64,0
sector_buffer:
        dc.l    0

; Push the low-memory .Sony JAdrDisk hook behind our return address. D0.w is
; the disk-register selector. The hook returns A0=IWM, A1=SonyVars, A2=VIA,
; and D1=the current drive's private-state offset before returning here.
push_address_disk_entry:
        move.l  JAdrDisk.w,-(sp)
        rts

; D0.w is the drive command.  The two reads select the command through the
; .Sony driver's hardware dispatch table.
drive_command:
        jsr     push_address_disk_entry(pc)
        tst.b   $0e00(a0)
        tst.b   $0c00(a0)
        rts

; Count IWM bytes until the $aa sync byte or until 12000 reads have elapsed.
; Returns the byte count in D2.w.
measure_bytes_to_sync:
        move.w  #$002a,d1
        ori.w   #$00a0,d1              ; expected sync byte = $aa
        clr.w   d2
        movea.l #IWM_Q6L,a4
        move.w  #11999,d0
        clr.w   d5
.wait_for_byte:
        move.b  (a4),d5
        bpl.b   .wait_for_byte
        cmp.b   d1,d5
        beq.w   .measured
        clr.w   d5
        addq.w  #1,d2
        dbra    d0,.wait_for_byte
.measured:
        rts

; D0.w contains the VIA timer delay.
delay_via_ticks:
        movem.l d1-d2/a2,-(sp)
        move.w  sr,-(sp)
        movea.l VIA.w,a2
        move.b  $1c00(a2),d2
        move.b  #$20,$1c00(a2)
        andi.w  #$f8ff,sr
        move.b  d0,$1000(a2)
        rol.w   #8,d0
        move.b  d0,$1200(a2)
.wait_for_timer:
        btst.b  #5,$1a00(a2)
        beq.b   .wait_for_timer
        move.b  #4,$1000(a2)
        clr.b   $1200(a2)
        ori.b   #$80,d2
        move.b  d2,$1c00(a2)
        move.w  (sp)+,sr
        movem.l (sp)+,d1-d2/a2
        rts

; Step to track 78, attempting at most twenty address-header reads.
seek_protection_track:
        lea     seek_attempts(pc),a0
        clr.w   (a0)
.retry:
        move.w  #1,d0
        jsr     drive_command(pc)
        jsr     read_address_header(pc)
        tst.w   d2
        beq.w   .done
        lea     seek_attempts(pc),a0
        addq.w  #1,(a0)
        move.w  (a0),d2
        cmpi.w  #20,d2
        bmi.b   .retry
.done:
        rts
seek_attempts:
        dc.b    0,0                      ; mutable word counter

; Register setup expected by the low-memory Sony read-address routine.
; JRdAddr returns D0.w=error, D1.w=track/head, D2.w=sector, D3.w=format.
read_address_header:
        movea.l SCCRd.w,a6
        addq.l  #6,a6
        lea     address_mark(pc),a5
        lea     address_buffer(pc),a2
        move.l  JRdAddr.w,-(sp)
        rts
address_mark:
        dc.l    $ffffffff
address_buffer:
        dc.b    $d5,$aa,$96,$de,$aa,$ff

; Disable installed debugger/trace vectors when the bus-error vector does not
; point into ROM. The intentionally split constant forms
; DEBUGGER_POISON_VECTOR exactly as in the original. It is not a ROM routine:
; it is unmapped on 128K/512K Macs and uncontrolled RAM on expanded machines.
disable_debugger:
        move.w  BusErrVct.w,d0
        btst    #6,d0
        bne.b   .debugger_disabled
        move.l  #$00008009,d0
        addi.l  #$00308001,d0
        movea.l #Line1111,a0
        move.l  d0,(a0)
        move.l  d0,68(a0)
        move.l  d0,72(a0)
        move.l  d0,76(a0)
        move.l  d0,80(a0)
        move.l  d0,AddrErrVct.w
        move.l  d0,IllInstVct.w
        move.l  d0,ZeroDivVct.w
        move.l  d0,ChkVct.w
        move.l  d0,TrapVVct.w
        move.l  d0,TraceVct.w
.debugger_disabled:
        rts

; Consulair C-callable wrapper.  The initial cleared long is the hidden return
; slot used by the compiler's calling sequence.
        xdef    run_copy_protection_check
run_copy_protection_check:
        clr.l   -(sp)
        link    a6,#-6
        move.w  #12,-6(a6)
        jsr     copy_protection_entry(pc)
        move.w  d0,-6(a6)
        tst.w   -6(a6)
        beq.w   .public_result
        move.w  -6(a6),d0
        addi.w  #10,d0
        move.w  d0,-6(a6)
.public_result:
        move.w  -6(a6),d0
        ext.l   d0
        unlk    a6
        addq.l  #4,sp
        rts
