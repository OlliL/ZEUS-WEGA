abs1 := 5
	.code
L1:
	ld r1,^S , (L1+2)
	ld r1,^S( ) +2)
	ld r1,^S(+2)
	ld r1,^S( , L1+2)
	ld r1,^S(L1 ) 2)
	ld r1,^S(L12)
	ld r1,^S(L1 , +2)
	ld r1,^S(L1+ ) )
	ld r1,^S(L1+)
	ld r1,^S(L1+ , 2)
	ld r1,^S(L1+2 ) 
	ld r1,^S(L1+2
