abs1 := 5
	.code
L1:
	ld r1,^S(L1+2)
	ld r1,#^S L1
	ld r1,#^O L1
	ld r1,#^C 5
	ld r1,#1+2
	ld r1,#1-2
