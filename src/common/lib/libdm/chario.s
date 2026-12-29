! as cuts __outchar to 8 characters, the C members ask for the whole name (issue #605) !
chario module

  global
    __inline procedure
      entry
	ld	r1,r5
	ld	r2,r6
	call	@r7
	ld	r2,r1
	ret
  end __inline
    __outcha procedure
      entry
	ld	r0,r6
	call	@r7
	cp	r7,#%FC8
	ret	nz
	cpb	rl0,#%0A
	ret	nz
	ldb	rl0,#%0D
	call	@r7
	ret
  end __outcha
    __inchar procedure
      entry
	call	@r7
	ld	r2,r0
	ret
  end __inchar
end chario
