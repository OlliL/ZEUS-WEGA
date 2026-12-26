// netasm.s: the few functions of the network in assembler.
// Arguments: the first in rr6 (r7 when it is an int), then downwards; result in r2. r0 to r7 are free.

.seg

.extern _bcopy, _bzero

// struct mbuf (m_next is at offset 0)
M_OFF	:= 4;	// int: where the data begin, from the mbuf itself
M_LEN	:= 6;	// int: how many

.code

// nspl(): splnet(). Nothing changes, as the input of the network never interrupts a system call; the state for splx()
_nspl::
	ldctl	r2,fcw
	ret

// nbcopy(from, to, n), nbzero(p, n): those of the kernel go wrong when n is 0
_nbcopy::
	test	r3
	ret	eq
	jp	_bcopy

_nbzero::
	test	r5
	ret	eq
	jp	_bzero

// locc(c, len, cp): the characters from the first c on; 0 when there is none
_locc::
	clr	r2
	test	r6
	ret	eq
	cpirb	rl7,@rr4,r6,eq
	ret	ne
	ld	r2,r6
	inc	r2,#1
	ret

// in_cksum(m, len): the checksum of len bytes in a list of mbufs.
//
// The sum is taken in the order the bytes have in memory. Where this order is not that of the packet (an mbuf of odd length
// before, or data at an odd address), the sum so far is turned by one byte: a sum of 16 bits with the carry added allows it.
//
// r2 sum, r3 bytes still to do, rr4 data, r1 bytes of this mbuf, rh0: r2 is turned, rl0: an odd number of bytes is done;
// r6 to r13 take 16 bytes at once; the mbuf is on the stack
_in_cksum::
	dec	r15,#12
	ldm	@rr14,r8,#6
	pushl	@rr14,rr6
	ld	r3,r5
	clr	r2
	clr	r0
ckmbuf:
	test	r3
	jp	eq,ckdone
	ldl	rr6,@rr14
	testl	rr6
	jp	eq,ckdone
	ld	r1,rr6(#M_LEN)
	cp	r1,r3
	jr	ule,ck1
	ld	r1,r3
ck1:
	test	r1
	jp	eq,cknext
	sub	r3,r1
	ld	r5,rr6(#M_OFF)
	add	r5,r7
	ld	r4,r6
	ldb	rl6,rl5			// must the sum be turned?
	andb	rl6,#1
	xorb	rl6,rl0
	cpb	rl6,rh0
	jr	eq,ck2
	exb	rh2,rl2
	ldb	rh0,rl6
ck2:
	xorb	rl0,rl1
	andb	rl0,#1
	bit	r5,#0
	jr	eq,ck3
	clrb	rh6			// an odd address: one byte alone
	ldb	rl6,@rr4
	inc	r5,#1
	dec	r1,#1
	add	r2,r6
	jr	nc,ck3
	inc	r2,#1
ck3:
	push	@rr14,r1
	srl	r1,#4
	jr	eq,ck5
	resflg	c
ck4:
	ldm	r6,@rr4,#8		// neither ldm nor inc nor djnz changes the carry
	adc	r2,r6
	adc	r2,r7
	adc	r2,r8
	adc	r2,r9
	adc	r2,r10
	adc	r2,r11
	adc	r2,r12
	adc	r2,r13
	inc	r5,#16
	djnz	r1,ck4
	ld	r6,#0
	adc	r2,r6
	adc	r2,r6
ck5:
	pop	r1,@rr14
	and	r1,#%000F
	ld	r7,r1
	srl	r7,#1
	jr	eq,ck7
	resflg	c
ck6:
	ld	r6,@rr4
	adc	r2,r6
	inc	r5,#2
	djnz	r7,ck6
	ld	r6,#0
	adc	r2,r6
	adc	r2,r6
ck7:
	bit	r1,#0
	jr	eq,cknext
	ldb	rh6,@rr4		// the last byte alone
	clrb	rl6
	add	r2,r6
	jr	nc,cknext
	inc	r2,#1
cknext:
	ldl	rr6,@rr14
	ldl	rr6,@rr6
	ldl	@rr14,rr6
	jp	ckmbuf
ckdone:
	testb	rh0
	jr	eq,ck8
	exb	rh2,rl2
ck8:
	com	r2
	popl	rr6,@rr14
	ldm	r8,@rr14,#6
	inc	r15,#12
	ret
