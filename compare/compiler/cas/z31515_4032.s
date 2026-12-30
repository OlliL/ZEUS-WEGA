.nonseg

abs1 := 5
	.globl ext, g1
	.extern ext2
L1:
~~y:
	fabs	f3,|-1|,@r16,-3(f2)
	.comm	0xff,@^B(^P%(2)101^<~^S L1)(rr7)
	ldm r1,lab,#k
	addl	L1(rh0)
d1:	.word 2
	.psec	loc
	sdll	<<^S L1>>(%ff%[{ext and -3} and abs1])
a1 := [%ff^1f]
	or	L2*['\n'^16],r4,^C(!.*L2)(r2)
	soutb	|[{%ff mod .<<{1b%0xff}} and ext]|
	ldm r1,lab,#k
k := 5
*/
	sdab	r8,|^O%8000|
ext = 0xff
	ret	|loc|
	subl	|16|
	sdal	fr14(f6),r6,|[^F1.5 mod {^F1.5|65536&L2-L1|65536}]|
	ldm r1,lab,#k
