! as cuts __outchar to 8 characters, the C members ask for the whole name (issue #605) !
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
