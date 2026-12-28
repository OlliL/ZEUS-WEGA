.seg
k := 5
lab:	.word 1
l2:	nop
	.extern ext
	.data
d0:	.word 1
d1:	.word 2
	.bss
b0:	.blkb 2
b1:	.blkb 2
	.code
	djnz r1,lab
fwd:	nop
