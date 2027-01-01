.seg
.psec
abs1 := 5
	.globl ext, g1
	.extern ext2
L1:
~~y:	nop
	mreq	{((loc^>^F1.5)-^F1.5>>0)/^P1.5+-1},fcw
	.float	abs1 ^X {+abs1 ^X !%(2)101},017,^S(-'\n'+{3+L2}),(^P{. ^X ext}%({ext+2 mod loc}%1))
#1
	.set	
	.stabs	loc,0xff
	push	|-1+%ff|,@r16
	.byte (3)-1f*%ff
