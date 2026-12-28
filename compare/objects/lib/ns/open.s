! open.s of the small library of the test cases !
mopen module
  external
    cerror procedure
  global
    _open procedure
      entry
	ld	r0,r7
	ld	r1,r6
	ld	r2,r5
	sc	#5
	ld	r2,r4
	ret	nc
	jp	cerror
    end _open
end mopen
