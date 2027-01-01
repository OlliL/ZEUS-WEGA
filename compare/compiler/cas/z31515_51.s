.seg
.code
abs1 := 5
	.globl ext, g1
	.extern ext2
L1:
	addl	("ab"*^S L1),ge
	jpr	eq,	1f
loc:
	comflg	#^O(^Bext&3)<<^O1.5
