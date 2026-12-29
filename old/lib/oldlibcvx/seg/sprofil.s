! @[$] sprofil.s	1.1  08/17/83 15:23:42 - 87wega3.2 !
! ZEUS 3.21 (increment 210): r7 in place of r8 and r9; WEGA 3.1's in old/lib/libc !

sprofil module

$segmented

  external
    _stkseg	procedure
    cerror	procedure

  global
    _sprofil procedure
      entry
	ld	r0,r7
	ld	r7,r2
	ld	r1,r4
	ld	r2,r5
	ld	r4,r7
	ld	r5,|_stkseg+4|(r15)
	sc	#%34
	ld	r2,r4
	jp	c,cerror
	ret
    end _sprofil
end sprofil
