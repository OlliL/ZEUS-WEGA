! as cuts __outchar to 8 characters: dm.h gives the C members the short name !
segio module

$segmented

  global
    __inline procedure
      entry
	ld	r1,r3
	ldl	rr2,rr4
	ld	r6,#0
	call	@rr6
	ld	r2,r1
	inc	r2,#1
	ret
  end __inline
    __outcha procedure
      entry
	ld	r0,r6
	ld	r6,#0
	call	@rr6
	cp	r7,#%B76
	ret	nz
	cpb	rl0,#%0A
	ret	nz
	ldb	rl0,#%0D
	call	@rr6
	ret
  end __outcha
    __inchar procedure
      entry
	ld	r6,#0
	call	@rr6
	ld	r2,r0
	ret
  end __inchar
end segio
