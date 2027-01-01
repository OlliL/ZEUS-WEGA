! open.s of the small library of the test cases !
mopen module
$segmented
  external
    cerror procedure
  global
    _open procedure
      entry
	ldl	rr0,rr6
	ld	r2,r5
	ld	r3,r4
	sc	#5
	ld	r2,r4
	ret	nc
	jp	cerror
    end _open
end mopen
