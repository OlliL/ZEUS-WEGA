	.code
_f::
	{
	jpr	L10000
L10001:
	ld	r5,_x
	pop	r4,@sp
	ld	_y,r4
	call	_f
	popl	rr2,@sp
L12:
	jpr	L10002
L10002:
	ret
L10000:
	jpr	L10001
	}
