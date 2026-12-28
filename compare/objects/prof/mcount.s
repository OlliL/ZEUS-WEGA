! mcount.s: called at the start of every function compiled with -p; the word on the stack is the address of the function's own word,
  which gets the address of its counter { address, long number } at the first call !
mmcount module
  external
    _pnext word
  global
    mcount procedure
      entry
	ld	r1,%0002(r15)
	ld	r0,@r1
	test	r0
	jr	nz,known
	ld	r1,_pnext
	test	r1
	ret	z
	inc	_pnext,#6
	ld	r0,@r15
	ld	@r1,r0
	inc	r1,#2
	ld	r0,r1
	ld	r1,%0002(r15)
	ld	@r1,r0
known:	ld	r1,r0
	inc	%0002(r1),#1
	ret	nz
	inc	@r1,#1
	ret
    end mcount
    _profil procedure
      entry
	ld	r0,r7
	ld	r1,r6
	ld	r2,r5
	ld	r3,r4
	sc	#44
	ret
    end _profil
    _creat procedure
      entry
	ld	r0,r7
	ld	r1,r6
	sc	#8
	ld	r2,r4
	ret
    end _creat
end mmcount
