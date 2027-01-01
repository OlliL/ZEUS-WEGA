.seg
lab:	.word 1
	.extern ext
	.addr |ext|, lab
	nop
