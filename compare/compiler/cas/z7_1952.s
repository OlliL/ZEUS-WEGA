L1:
	.extern ,a2



abs1 := 5
	.globl ext, g1
	.extern ext2
L1:
	addb	rr3,017(r0),@%(2)101(rh3)
	cpsdrb	{0*%ff>>"ab"^[1*'a']},rl3(rl14)
L1::
	cpdb	
	cpib	flags,<<{-1/.}>>[!"ab">>L1^L1--L1]
	.extern	(-3 mod 1.5)

	divl	f7,lt,#abs1
	sdl	nc,ov
	.dsect	~ext,#[[abs1*^Bext]/(L2*^F1.5) and (%(2)101&^Bext)],[1b ^X {(%ff<<L2-L1)&017>>~ext}],r2
a1 := ([L2-L1&^Bext&("ab"%L2)]^[^Pext+2^<"ab"])
	tsetb	^S1f(rh3),|0xff|^B~ext|,nsp,r5
	jpr	eq,	L2

	rrdb	rl5(rq16),0xff
	ldd	.(r7),r5,r14
b2 := ext+2^<(!L2^>{"ab">>0})
undef2:
\
	tset	
L1 := L2-L1+(-1+-3)
L2:

