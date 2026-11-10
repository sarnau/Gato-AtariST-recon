;
; Citgo
;
; Bundle information
;
;
	.ALIGN	2
	RESOURCE	'ICN#'	128	'Citgo'
;
; Icon data
	dc.l	$0FFFFFE0,$30000018,$40000004,$40010004
	dc.l	$80028002,$80028002,$80044002,$80044002
	dc.l	$80092002,$800AA002,$80129002,$80145002
	dc.l	$80244802,$80292802,$804AA402,$80529402
	dc.l	$80945202,$80A44A02,$81292902,$81492502
	dc.l	$82529482,$8297D282,$84A00A42,$853FF942
	dc.l	$89000122,$8BFFFFA2,$90000012,$9FFFFFF2
	dc.l	$40000004,$40000004,$30000018,$0FFFFFE0
; Mask data
	dc.l	$0FFFFFE0,$3FFFFFF8,$7FFFFFFC,$7FFEFFFC
	dc.l	$FFFC7FFE,$FFFC7FFE,$FFF93FFE,$FFFABFFE
	dc.l	$FFF29FFE,$FFF45FFE,$FFE44FFE,$FFE92FFE
	dc.l	$FFCAA7FE,$FFD297FE,$FF9453FE,$FFA44BFE
	dc.l	$FF2929FE,$FF4AA5FE,$FE5294FE,$FE9452FE
	dc.l	$FCA54A7E,$FD28297E,$F94FE53E,$FA4004BE
	dc.l	$F2FFFE9E,$F400005E,$E7FFFFCE,$E000000E
	dc.l	$7FFFFFFC,$7FFFFFFC,$3FFFFFF8,$0FFFFFE0
;
	.align	2
	RESOURCE	'FREF'	128	'Citgo'
;
	dc.b	'APPL',0,0,0,0	;dummy file reference
;
;
	.align	2
	RESOURCE	'BNDL'	128	'Citgo'
;
	dc.l	'CIGO'		;signature
	dc.w	0		; rsrc id of signature string
	dc.w	1		;2 resource type follows:
	dc.l	'ICN#'		; icon list
	dc.w	0		;1 resource id follows:
	dc.w	0,128		;local id 0 == global id 128
	dc.l	'FREF'		; file reference mappings
	dc.w	0		;1 resource id follows:
	dc.w	0,128		;local id 0 == global id 128
;
	.ALIGN	2
	RESOURCE	'CIGO'	0	'Citgo'
;
string_format	2
	dc.b	'Citgo written in Mac C from Consulair'
string_format	0
;
;
	end
