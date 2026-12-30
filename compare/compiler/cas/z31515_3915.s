
x1 .csec
abs1 := 5
	.globl ext, g1
	.extern ext2
L1:
	.list	L2-L1,|1|,~100000,<<["ab">>(^B1f>>%ff)]>>(%(2)101+~ext)
2:	nop
	callr ext
~f { 
	jpr |lab|
	jp	<<0xff>>-^C017&"ab",fr7(#^S100000),r7(#~[0xff^<.]>>{^O1b and (%(2)101-16)}),nc
	bitb	refresh,^S-3^<%ff(rl2)
	sdal	@[65536*%ff](fr10)
