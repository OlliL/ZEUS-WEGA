! sigtram.s: the signals of BSD, nonsegmented (sigtrseg.s: segmented) !

sigtram module

  external
    _sigcall	procedure
    _sigrest	procedure

  global
! where a signal comes in: one entry for each, 2 bytes; the stack then: the old mask (long), the frame of sc #0 !
    _sigtram procedure
      entry
L4:
	calr	L5
	calr	L5
	calr	L5
	calr	L5
	calr	L5
	calr	L5
	calr	L5
	calr	L5
	calr	L5
	calr	L5
	calr	L5
	calr	L5
	calr	L5
	calr	L5
	calr	L5
	calr	L5
	calr	L5
	calr	L5
	calr	L5
	calr	L5
	calr	L5
	calr	L5
	calr	L5
	calr	L5
	calr	L5
	calr	L5
	calr	L5
	calr	L5
	calr	L5
	calr	L5
	calr	L5
	calr	L5
L5:
	sub	r15,#30
	ldm	@r15,r0,#15
	ld	r7,30(r15)
	sub	r7,#L4
	srl	r7,#1
	call	_sigcall
	lda	r7,32(r15)
	call	_sigrest
	ldm	r0,@r15,#15
	add	r15,#36
	sc	#0
    end _sigtram

end sigtram
