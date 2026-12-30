k := 5
k := 5
lab:	.word 1
l2:	nop
	.extern ext
	.data
b16:	.blkb 65535
b16:	.blkb 65535
d1:	.word 2
	.extern ext
	.bss
d0:	.word 1
d0:	.word 1

	djnz r1,lab
fwd:	nop
	nop


