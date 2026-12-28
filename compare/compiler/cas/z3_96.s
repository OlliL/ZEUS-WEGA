
x1 .csec
abs1 := 5
	.globl ext, g1
	.extern ext2
L1:
	jpr	1f
	.block	100
a1 := L2-L1
b0:	.blkb 2
	jr	L2

*/
l2:	nop
ext == L2-L1
	.if {%ff and {017|.*0}}
l2:	nop
	.bss	-^C.,fr4(#+{"ab"%L2-L1}*abs1),f1,L1
	.align	[0 mod abs1 and 017-^P[L2-L1*017]]
	srlb	
	callr	nspseg,r4,|L2-L1|,1
#1
\
	cpsdb	
	ldb	^S{[L2-L1+ext+2] ^X ext*"ab"}
	rl	r6(r5),@0(fr0)
	.list	1f,L2-L1,%ff,rr1(rq12)
	cpl	0(fr10),65536(fr1)
