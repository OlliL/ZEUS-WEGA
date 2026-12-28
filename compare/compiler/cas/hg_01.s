abs1 := 5
	.code
L1:
	ld r1,L1(r2)
	ld r1,r2(#5)
	ld r1,rr2(#5)
	ld r1,r2(r3)
	ld r1,rr2(r3)
	ld r1,#5
