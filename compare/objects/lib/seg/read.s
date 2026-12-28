! read.s of the small library of the test cases !
mread module
$segmented
  external
    cerror procedure
  global
    _read procedure
      entry
	ld	r0,r7
	ld	r1,r4
	ld	r2,r5
	sc	#3
	ld	r2,r4
	ret	nc
	jp	cerror
    end _read
end mread
