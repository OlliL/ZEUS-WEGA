lab:	.word 1
	.extern ext
	.byte 2(^S lab)
	nop
