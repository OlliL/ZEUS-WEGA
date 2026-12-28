	comb	rr12(rh4),rl15(#{^S0 ^X {^F1.5&(loc<<100000)}}),rl8
/* callr at the edge of calr (+4098) with two entries in its span: a jpr with a target that is too far (it grows) and a jpr with a target right
 * behind it (it stays short). Together they would push the callr over the edge, the growth of one alone does not (-6 ... +6 bytes).
 */
	.blkb	4086
	callr	Zh23
	jpr	Fh24
Hh25:
	.blkb	4084
Zh23:
	.blkb	300
Fh24:
	callr	Zh26
	jpr	Fh27
	jpr	Hh28
	.blkb	4090
Zh32:
Zh26:
	.blkb	300
Fh27:
	callr	Zh256
	jpr	Fh30
	jpr	Hh31
	.blkb	4088
Zh29:
	.blkb	300
	.blkb	300
Fh30:
Fh33:
	resb	Fh33
	.blkb	300
Hh34:
Hh28:
	.code
	.blkb	300
	resb	Zh32
	ldr	r1,	L2
loc:
	callr	Zh35
	jpr	Fh36
	jpr	Hh37
Hh37:
	.blkb	4092
Zh35:
	.blkb	300
Fh36:
	callr	Zh38
	jpr	Fh39
	jpr	Hh40
Hh40:
	.blkb	rh6,r14
Zh38:
	jpr	Hh34
Fh39:
	callr	Zh41
	jpr	Fh42
	jpr	Hh43
Hh8:
	.blkb	4096
Zh41:
	.blkb	300
Fh42:



