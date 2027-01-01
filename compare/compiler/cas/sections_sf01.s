.seg
	.psec one
x1:	.word x1
	.data
	.word 2
	.bss
xb:	.blkw 3
	.psec two
	.code
	.word x1, xb
	.psec one
	.word 3
	.psec two
	.data
	.byte 1
	nop
