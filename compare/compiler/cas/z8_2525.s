
x1 .csec
abs1 := 5
	.globl ext, g1
	.extern ext2
L1:
	testb	|[%(2)101^<1b]|,le,#^P^C^B0
	.input	1f
x2 .psec
	.equ	
	inb	@r2,{^O4^>[. mod 1.5]^~^S L1}(rh2),|~ext|,rq6
	outi	#-L2^<1b^>[./4],rh12
	.end	'a'
L2:	nop
	.comm	abs1,fr3,vi,((^O0 and "ab")<<1b)
	.blkb	
	.block	['a'^[ext+2+[4 mod '\n']]],loc,!ext,z

\
k := 5
	.csec	[([65536-loc]>>{ext*L2})*-^Bext]
	exb	1b(r5)
	.stabs	^P{(abs1^>L2)<<^Bext},abs1,#[["ab" ^X 1%L2]|!4^'a'],0
	ldps	rh6,rq4
	.word	
	.long	
