! syscon.s of ZEUS 3.21 (increment 210; written from syscon.o of its libc.a and slibc.a): the system call 67 !

syscon module

$segmented

  external
    cerror	procedure

  global
    _syscon procedure
      entry
	ldl	rr0,rr6
	xor	r4,r4
	sc	#67
	ld	r2,r4
	ret	nc
	jp	cerror
    end _syscon
end syscon
