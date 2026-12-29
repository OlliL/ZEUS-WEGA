! as cuts __outchar to 8 characters, the C members ask for the whole name (issue #605) !
sexit module

$segmented

  external
    __outcha procedure

  global
    _exit procedure
      entry
	ld	r6,#%7F
	ld	r7,#%F3C
	call	__outcha
	ld	r2,#0
	ld	r3,#%19A
	jp	@rr2
  end _exit
end sexit
