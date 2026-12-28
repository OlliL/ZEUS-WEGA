	.seg
	.psec
	.code
_f::
	ld r1,|_g|
	ld r1,|_d|
	calr _f
	.word ^S _d
	.word ^O _d
	.word ^S _f
	ldl rr2,#_d
	lda rr2,_d(r1)
	ldr r1,_f
	ret
_g::
	ret
	.data
_d::
	.long _f
	.long _d
	.addr _b
	.bss
_b::
	.blkb 4
