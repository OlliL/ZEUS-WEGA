! kill.s of the small library of the test cases !
mkill module
$segmented
  external
    cerror procedure
  global
    _kill procedure
      entry
	ld	r0,r7
	ld	r1,r6
	sc	#37
	ld	r2,r4
	ret	nc
	jp	cerror
    end _kill
end mkill
