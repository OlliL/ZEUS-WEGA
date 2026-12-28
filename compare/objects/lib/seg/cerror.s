! cerror.s of the small library of the test cases !
mcerror module
$segmented
  global
    _errno word
    _deverr word
    cerror procedure
      entry
	ld	_errno,r2
	ld	_deverr,r5
	ldl	rr2,#%ffffffff
	ret
    end cerror
end mcerror
