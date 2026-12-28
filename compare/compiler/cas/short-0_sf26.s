.seg
lab:	.word 1
	.extern ext
	.word 2(^O lab)
	nop
