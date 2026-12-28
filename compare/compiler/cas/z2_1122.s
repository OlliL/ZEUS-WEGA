	{
~a:	nop
	jr ~a
lab:	nop
	.word 1 2
	.line x
	jpr +
	callr
	ld r1,
	ld r1,+
	ld r1,5(
	ld r1,5(x
	ld r1,5(r2
	ld r1,5(r2,
	ld r0,r256(
	ld r1,r2(5)
	ld r1,r2(#+)
	ld r1,r2(#5
	ld r1,r2(r3
	ld r1,rr2(
	ld r1,rr2(#
	ld r1,rr2(#5
	ld r1,rr2(r65535
	ld r1,#
	ld r1,#+
	ld r1,@
	ld r1,@
	ld r1,@5
	ld r1,@r0
	.extern
	.extern 5
	.extern a,
	.extern a,5
	.comm 5
	.comm 5
	.comm 5,
	.comm 5,x1,
	.comm 5,x1,6
	.blkb +
	.blkw +
	.blkl +
	.blkb lab
	.blkw lab
	.blkl lab
	nop

