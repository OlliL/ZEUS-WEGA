

abs1 := 5
	.globl ext, g1
	.extern ext2
L1:
L1 := ((%8000^<^C"ab")<<017)
~f { 
	.data
	.block	.
	fabs	psap,fr4(rh15),|^S(ext+2*{ext+2^>017})|
	rrcb	<<L2-L1>>100000,vi
	.stabn	%8000^<-L2 ^X '\n',-3
	.byte "a%0Ab\n\033\x"
