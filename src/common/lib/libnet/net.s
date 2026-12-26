! net.s: what C cannot do, nonsegmented (netseg.s: segmented): the system calls of the network, ioctl, bcopy, bzero !

net module

  external
    cerror	procedure

  global
! netcall(number, arguments): number 128 to 153, r0 the address of the arguments !
    _netcall procedure
      entry
	ld	r0,r6
	sub	r7,#128
	sla	r7,#2
	lda	r3,L1(r7)
	jp	@r3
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

! ioctl of libc !
    _oioctl procedure
      entry
	ld	r0,r7
	ld	r1,r6
	ld	r2,r5
	xor	r4,r4
	sc	#54
	ld	r2,r4
	ret	nc
	jp	cerror
    end _oioctl

! bcopy(from, to, n): the areas may overlap !
    _bcopy procedure
      entry
	test	r5
	ret	z
	cp	r7,r6
	jr	ult,L6
	ldirb	@r6,@r7,r5
	ret
L6:
	add	r7,r5
	dec	r7,#1
	add	r6,r5
	dec	r6,#1
	lddrb	@r6,@r7,r5
	ret
    end _bcopy

! bzero(p, n) !
    _bzero procedure
      entry
	test	r6
	ret	z
	clrb	@r7
	dec	r6,#1
	ret	z
	ld	r5,r7
	inc	r5,#1
	ldirb	@r5,@r7,r6
	ret
    end _bzero
end net
