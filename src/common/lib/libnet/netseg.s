! netseg.s: net.s for segmented programs !

net module

$segmented

  external
    cerror	procedure

  global
    _netcall procedure
      entry
	ldl	rr0,rr4
	sub	r7,#128
	sla	r7,#2
	lda	rr2,L1(r7)
	jp	@rr2
L1:
	sc	#128
	jr	L3
	sc	#129
	jr	L3
	sc	#130
	jr	L3
	sc	#131
	jr	L3
	sc	#132
	jr	L3
	sc	#133
	jr	L3
	sc	#134
	jr	L3
	sc	#135
	jr	L3
	sc	#136
	jr	L3
	sc	#137
	jr	L3
	sc	#138
	jr	L3
	sc	#139
	jr	L3
	sc	#140
	jr	L3
	sc	#141
	jr	L3
	sc	#142
	jr	L3
	sc	#143
	jr	L3
	sc	#144
	jr	L3
	sc	#145
	jr	L3
	sc	#146
	jr	L3
	sc	#147
	jr	L3
	sc	#148
	jr	L3
	sc	#149
	jr	L3
	sc	#150
	jr	L3
	sc	#151
	jr	L3
	sc	#152
	jr	L3
	sc	#153
	jr	L3
L3:
	ld	r2,r4
	ret	nc
	jp	cerror
    end _netcall

    _oioctl procedure
      entry
	ld	r0,r7
	ld	r1,r6
	ldl	rr2,rr4
	ldl	rr4,#%00000000
	sc	#54
	ld	r2,r4
	ret	nc
	jp	cerror
    end _oioctl

    _bcopy procedure
      entry
	test	r3
	ret	z
	cp	r7,r5
	jr	ult,L6
	ldirb	@rr4,@rr6,r3
	ret
L6:
	add	r7,r3
	dec	r7,#1
	add	r5,r3
	dec	r5,#1
	lddrb	@rr4,@rr6,r3
	ret
    end _bcopy

    _bzero procedure
      entry
	test	r5
	ret	z
	clrb	@rr6
	dec	r5,#1
	ret	z
	ldl	rr2,rr6
	inc	r3,#1
	ldirb	@rr2,@rr6,r5
	ret
    end _bzero

! setpgrp(): the one of slibc passes 0, which only reads the process group (issue #475) !
    _setpgrp procedure
      entry
	ld	r0,#1
	sc	#39
	ld	r2,r4
	ret
    end _setpgrp
end net
