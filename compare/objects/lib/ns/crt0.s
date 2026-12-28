! crt0.s of the small library of the test cases !
mcrt0 module
  external
    _environ word
    __callex procedure
    _main procedure
  internal
    foo word
  global
    start procedure
      entry
	ld	r7,@r15
	lda	r6,%0002(r15)
	ld	r5,r7
	inc	r5,#1
	add	r5,r5
	add	r5,r6
	ld	_environ,r5
	call	_main
	ld	r7,r2
	push	@r15,r7
	call	__callex
	pop	r0,@r15
	sc	#1
    end start
end mcrt0
