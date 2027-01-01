t MODULE
$SEGMENTED
GLOBAL
tproc PROCEDURE
ENTRY
	callr xproc
	jpr xproc
	call xproc
	jp xproc
	jp nz,xproc
	ld r5,xdat
	ld r5,xdat+4
	ld r5,xarr+18
	ld xdat,r5
	ldb rl5,xb
	ldl rr6,xl
	lda rr4,xarr
	lda rr4,xarr+2
	ld r5,xarr(r3)
	ld r5,xarr+6(r3)
	ld xarr(r3),r5
	inc xdat,#2
	clr xdat
	push @r15,xdat
	ld r5,#xdat
	ld r5,#xarr+4
	ldl rr6,#xproc
	ret
END tproc
END t
