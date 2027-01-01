// crt0.s: the start-up of the programs of Zilog written in PLZ (as, plzcg, plzsys): main returns into _exit itself, no __callex
	.extern	_exit, _main
	.comm	2, _environ
	.psec
	.code
start::
	ld	r7,@r15
	lda	r6,%0002(r15)
	ld	r2,@r6
	clr	%FFFE(r2)
	ld	r5,r6
	subl	rr0,rr0
	cpir	r0,@r5,r1,eq
	cp	r5,r2
	jr	c,L2
	dec	r5,#2
L2:
	ld	_environ,r5
	call	_main
	ld	r7,r2
	call	_exit
	sc	#%01
	.psec
	.data
	.word	%0000
