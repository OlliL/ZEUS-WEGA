	.seg
	.psec
	.code
_h::
	ld r1,|_far|
	ret
	.data
	.blkb 600
_far::
	.word 1
