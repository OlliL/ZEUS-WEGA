! crt0.s of the small library of the test cases !
mcrt0 module
$segmented
  external
    _environ long
    __callex procedure
    _main procedure
  internal
    foo word
  global
    start procedure
      entry
	ld	r7,@rr14
	ldl	rr4,rr14
	inc	r5,#2
	ld	r1,r7
	inc	r1,#1
	sla	r1,#2
	ldl	rr2,rr4
	add	r3,r1
	ldl	_environ,rr2
	call	_main
	ld	r7,r2
	push	@rr14,r7
	call	__callex
	pop	r0,@rr14
	sc	#1
    end start
end mcrt0
