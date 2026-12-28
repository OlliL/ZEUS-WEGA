! signal.s of the small library of the test cases !
msignal module
  external
    cerror procedure
  internal
    hand array [20 word]
  global
    _signal procedure
      entry
	ld	r3,r7
	add	r3,r3
	ld	r2,hand(r3)
	ld	hand(r3),r6
	ld	r0,r7
	ld	r1,r6
	cp	r6,#1
	jr	ule,setit
	lda	r1,tramp(r3)
setit:	sc	#48
	ld	r2,r4
	ret	nc
	jp	cerror
tramp:
	calr	caught
	calr	caught
	calr	caught
	calr	caught
	calr	caught
	calr	caught
	calr	caught
	calr	caught
	calr	caught
	calr	caught
	calr	caught
	calr	caught
	calr	caught
	calr	caught
	calr	caught
	calr	caught
	calr	caught
	calr	caught
	calr	caught
	calr	caught
caught:	sub	r15,#30
	ldm	@r15,r0,#15
	ld	r7,30(r15)
	sub	r7,#tramp+2
	ld	r2,hand(r7)
	srl	r7,#1
	call	@r2
	ldm	r0,@r15,#15
	add	r15,#32
	sc	#0
    end _signal
end msignal
