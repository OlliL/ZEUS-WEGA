! as cuts __outchar to 8 characters: dm.h gives the C members the short name !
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
