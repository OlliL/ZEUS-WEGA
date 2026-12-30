
.psec
abs1 := 5
	.globl ext, g1
	.extern ext
	.extern ext
	.extern ext2
L1:
	testl	@r3,r0(#+((017 mod abs1)^>^S L1 mod ~ext))
	dbjnz	rq7
	.double	^O1f,'\n',fcw,(((0xff|^F1.5)^16)*^OL2-L1)
	test	rl8,r6(#1b),("ab" and -3),{{[017<<abs1]%-3} mod 100000}(r3)
d0:	.word 1
	.extern ext
	.byte 2(^S lab)
	nop

	.comm	4,ext,~ext,#[~ext^L2]
	sdl	#'\n',#L2,vi,rq3(r8)
b1:	.blkb 2
*/
	.double	^O1f,'\n',fcw,(((0xff|^F1.5)^16)*^OL2-L1)
	.line	abs1,(loc&L2-L1),^P(("ab">>L2-L1)%1f),(%ff/^S L1)
	resflg	
	resflg	
	nop
	nop

	.file	[1b<<{4^"ab"}]<<%8000,[[+%8000 ^X (65536^<'a')] and ^C(%ff&loc)],le,^O~ext^>0>>1b>>[(4>>4)*~65536]
b2 := [[^F1.5*65536+0xff]>>65536]
#1
{
	.byte 2(^S lab)
	.page	{[[L1+4]+{16 and loc}]>>^O+0}
	jpr	nz,	L2
L2:
L1 := 65536
	.long	^S~ext
ext := ({017/1b^<('\n'&loc)}/[ext^%ff mod L2])

