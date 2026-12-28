! close.s of the small library of the test cases !
mclose module
$segmented
  external
    cerror procedure
  global
    _close procedure
      entry
	ld	r0,r7
	sc	#6
	ld	r2,r4
	ret	nc
	jp	cerror
    end _close
end mclose
