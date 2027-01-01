/* swrite: the system call 66 (only of the kernel of ZEUS), a swrite of which another process is told:
   swrite(pfd, token, n, fd, buffer, count) also writes the n bytes of token to the pipe pfd. */
	.seg
	.extern	_stkseg
	.extern	cerror
	.psec
	.code
_swrite::
	ld	r0,r7
	ld	r1,r4
	ld	r4,r2
	ld	r2,r5
	ldl	rr6,|_stkseg+4|(r15)
	ld	r5,r6
	ld	r6,r7
	ld	r7,|_stkseg+8|(r15)
	sc	#%42
	ld	r2,r4
	ret	nc
	jp	cerror
