! netasm.s: the few functions of the network in assembler, PLZ/ASM.
  Arguments: the first in rr6 (r7 when it is an int), then downwards; result in r2. r0 to r7 are free. !

netasm_s module

$segmented

constant
	sp	:= r15

! struct mbuf !
	M_NEXT	:= 0			! long: the next one !
	M_OFF	:= 4			! int: where the data begin, from the mbuf itself !
	M_LEN	:= 6			! int: how many !

external
	_bcopy	procedure
	_bzero	procedure

global

! nspl(): splnet(). Nothing changes, as the input of the network never interrupts a system call; the state for splx() !

_nspl procedure
  entry
	ldctl	r2, fcw
	ret
end _nspl

! nbcopy(from, to, n), nbzero(p, n): those of the kernel go wrong when n is 0 !

_nbcopy procedure
  entry
	test	r3
	ret	z
	jp	_bcopy
end _nbcopy

_nbzero procedure
  entry
	test	r5
	ret	z
	jp	_bzero
end _nbzero

! locc(c, len, cp): the characters from the first c on; 0 when there is none !

_locc procedure
  entry
	clr	r2
	test	r6
	ret	z
	cpirb	rl7, @rr4, r6, z
	ret	nz
	ld	r2, r6
	inc	r2, #1
	ret
end _locc

! in_cksum(m, len): the checksum of len bytes in a list of mbufs.

  The sum is taken in the order the bytes have in memory. Where this order is not that of the packet (an mbuf of odd length
  before, or data at an odd address), the sum so far is turned by one byte: a sum of 16 bits with the carry added allows it.

  r2	the sum			rh0	1: r2 is turned
  r3	bytes still to do	rl0	1: an odd number of bytes is done
  r1	bytes of this mbuf	r6 to r13	16 bytes at once
  rr4	the data		on the stack	the mbuf !

_in_cksum procedure
  entry
	dec	sp, #12
	ldm	@rr14, r8, #6
	pushl	@rr14, rr6
	ld	r3, r5
	clr	r2
	clr	r0
	do
		test	r3
		if z then exit fi
		ldl	rr6, @rr14
		testl	rr6
		if z then exit fi

		ld	r1, rr6(#M_LEN)		! the length of the mbuf, not more than is left !
		cp	r1, r3
		if ugt then
			ld	r1, r3
		fi
		test	r1
		if nz then
			sub	r3, r1
			ld	r5, rr6(#M_OFF)
			add	r5, r7
			ld	r4, r6

			ldb	rl6, rl5		! must the sum be turned? !
			andb	rl6, #1
			xorb	rl6, rl0
			cpb	rl6, rh0
			if nz then
				exb	rh2, rl2
				ldb	rh0, rl6
			fi
			xorb	rl0, rl1
			andb	rl0, #1

			bit	r5, #0			! an odd address: one byte alone !
			if nz then
				clrb	rh6
				ldb	rl6, @rr4
				inc	r5, #1
				dec	r1, #1
				add	r2, r6
				if c then
					inc	r2, #1
				fi
			fi

			push	@rr14, r1		! 16 bytes at once !
			srl	r1, #4
			if nz then
				resflg	c
$1:
				ldm	r6, @rr4, #8	! neither ldm nor inc nor djnz changes the carry !
				adc	r2, r6
				adc	r2, r7
				adc	r2, r8
				adc	r2, r9
				adc	r2, r10
				adc	r2, r11
				adc	r2, r12
				adc	r2, r13
				inc	r5, #16
				djnz	r1, $1
				ld	r6, #0
				adc	r2, r6
				adc	r2, r6
			fi
			pop	r1, @rr14

			and	r1, #%000F		! the words left !
			ld	r7, r1
			srl	r7, #1
			if nz then
				resflg	c
$2:
				ld	r6, @rr4
				adc	r2, r6
				inc	r5, #2
				djnz	r7, $2
				ld	r6, #0
				adc	r2, r6
				adc	r2, r6
			fi

			bit	r1, #0			! the last byte alone !
			if nz then
				ldb	rh6, @rr4
				clrb	rl6
				add	r2, r6
				if c then
					inc	r2, #1
				fi
			fi
		fi

		ldl	rr6, @rr14			! M_NEXT !
		ldl	rr6, @rr6
		ldl	@rr14, rr6
	od

	testb	rh0
	if nz then
		exb	rh2, rl2
	fi
	com	r2
	popl	rr6, @rr14
	ldm	r8, @rr14, #6
	inc	sp, #12
	ret
end _in_cksum

end netasm_s
