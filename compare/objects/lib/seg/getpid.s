! getpid.s of the small library of the test cases !
mgetpid module
$segmented
  global
    _getpid procedure
      entry
	sc	#20
	ld	r2,r4
	ret
    end _getpid
end mgetpid
