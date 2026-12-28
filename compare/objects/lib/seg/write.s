! write.s of the small library of the test cases !
mwrite module
$segmented
  external
    cerror procedure
  global
    _write procedure
      entry
	ld	r0,r7
	ld	r1,r4
	ld	r2,r5
	sc	#4
	ld	r2,r4
	ret	nc
	jp	cerror
    end _write
end mwrite
