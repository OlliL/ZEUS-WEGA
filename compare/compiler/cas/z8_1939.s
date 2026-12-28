.seg
.psec
abs1 := 5
	.globl ext, g1
	.extern ext2
L1:
	jpr	Fh24
	.psec	L2-L1,(^B(16*1f) ^X ((ext>>%8000) ^X -3))
// c
	.blkb	4084
b2 := {[-1<<1.5]^>{{0xff%017}%.}}
Fh30:
	set	[{16 ^X .} and '\n' ^X ext+2]-ext(r12),#[1b mod !0xff],fr8,<<{{[abs1/100000] mod [^Bext<<'a']}-[017<<^F1.5/'a']}>>%8000
	jpr	Hh43
Fh33:
Hh28:
x2 .psec
a1 := 0xff
L1 = 'a'
	callr	ext
1:
	cpib	fr15(#[4+^Bext]),(1b-'\n'),^P{1.5-^B4}(rl4),#"ab"
	.blkb	4094
	jr	L2+2
	.block	40000
Hh31:
	.blkb	300
	.stabn	
