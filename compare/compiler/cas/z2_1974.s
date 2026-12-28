t1:	.word 1
	.data
	jpr	X3_151
	jpr	X3_151
	.blkb	2
d1:	.word t-1 - d-1

	.psec other
p4:	.word p256 - t0, -t1, +t-1, -ext
	.extern ext
	ldB RL1,#%(8)17 ; nop

	.extern ext
	.word d1 - t1, t1 + d1

