! pcrt0.s: the start-up code of a program with a profile !
mpcrt0 module
  external
    _environ word
    _main procedure
    _exit procedure
    _pstart procedure
  internal
    foo word
  global
    __pbase procedure
      entry
	nop
    end __pbase
    start procedure
      entry
	ld	r7,@r15
	lda	r6,%0002(r15)
	ld	r5,r7
	inc	r5,#1
	add	r5,r5
	add	r5,r6
	ld	_environ,r5
	push	@r15,r7
	push	@r15,r6
	call	_pstart
	pop	r6,@r15
	pop	r7,@r15
	call	_main
	ld	r7,r2
	call	_exit
    end start
end mpcrt0
