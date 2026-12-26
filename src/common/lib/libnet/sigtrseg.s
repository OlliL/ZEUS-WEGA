! sigtrseg.s: sigtram.s for segmented programs !

sigtram module

$segmented

  external
    _sigcall	procedure
    _sigrest	procedure

  global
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
	ldm	@rr14,r0,#15
	ld	r7,rr14(#32)
	ldl	rr4,#L4
	sub	r7,r5
	srl	r7,#1
	call	_sigcall
	ldl	rr6,rr14
	add	r7,#34
	call	_sigrest
	ldm	r0,@rr14,#15
	add	r15,#38
	sc	#0
    end _sigtram

end sigtram
