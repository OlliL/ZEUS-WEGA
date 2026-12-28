

abs1 := 5
	.globl ext, g1
	.extern ext2
L1:
	.byte	L2-L1,'\n'
1:
	jr	L2
L2:
