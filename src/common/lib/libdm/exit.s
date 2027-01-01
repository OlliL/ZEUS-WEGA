! as cuts __outchar to 8 characters: dm.h gives the C members the short name !
exitt module

  external
    __outcha procedure

  global
    _exit procedure
      entry
	ld	r6,#%7F
	ld	r7,#%78E
	call	__outcha
	ld	r1,#%EC
	jp	@r1
  end _exit
end exitt
