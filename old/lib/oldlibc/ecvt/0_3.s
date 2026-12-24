/* ecvt 0_3: cut from /usr/games/wump of ZEUS 3.21 (08/81) by host/recon/libc.py cut; the same in arithmetic */
	.extern	__pow10
	.psec
	.code
_ecvt::
	.word	%8F38,%8403
	ld	r7,r3
	ld	r6,r2
	ld	r5,r15(#%0002)
	call	L0026
	ret
_fcvt::
	.word	%8F38,%8403
	ld	r7,r3
	neg	r7
	ld	r6,r2
	ld	r5,r15(#%0002)
	call	L0026
	ret
L0026:
	dec	r15,#12
	ldm	@r15,r8,#6
	ld	r3,r5
	ld	r5,r6
	clr	@r3
	clr	@r5
	.word	%8E30,%0030
	jr	pl,L003c
	set	@r3,#0
L003c:
	.word	%8E34,%8384
	jr	nov,L0096
	jr	ne,L0056
	lda	r3,D0000
	lda	r5,D0020
	ldk	r1,#4
	ldirb	@r3,@r5,r1
	jp	L01a0
L0056:
	lda	r3,D0000
	lda	r5,D0024
	ldk	r1,#4
	ldirb	@r3,@r5,r1
	.word	%8F30,%8401
	res	r4,#7
	ldk	r1,#6
L006c:
	subb	rh4,rh4
	rldb	rh4,rl4
	rldb	rl4,rh5
	rldb	rh5,rl5
	cpb	rh4,#%09
	jr	gt,L0080
	orb	rh4,#%30
	jr	L0084
L0080:
	addb	rh4,#%36
L0084:
	ldb	@r3,rh4
	inc	r3,#1
	djnz	r1,L006c
	ldb	@r3,#%29
	inc	r3,#1
	clrb	@r3
	jp	L01a0
L0096:
	jr	nc,L00a6
	jr	ne,L00a6
L009a:
	ld	r2,#%3000
	ld	D0000,r2
	jp	L01a0
L00a6:
	pushl	@r15,rr4
	sub	r15,#%0014
	.word	%0FFC,%8439
	.word	%8E44,%8304
	sub	r6,r6
	or	r7,r7
	jr	le,L00d4
	.word	%8F30,%8004
	sub	r0,#%3FFF
	bit	r1,#15
	jr	ne,L00c8
	sub	r1,r1
L00c8:
	add	r1,r1
	ldl	rr2,#%4D104D42
	multl	rq0,rr0
	ld	r6,r0
L00d4:
	ld	r5,r7
	or	r5,r5
	jr	gt,L00e0
	neg	r5
	ld	r4,r5
	jr	L00f4
L00e0:
	cp	r5,#%0013
	jr	le,L00ea
	ld	r5,#%0013
L00ea:
	sub	r5,r6
	dec	r5,#1
	ld	r4,r5
	jr	pl,L00f4
	neg	r4
L00f4:
	pushl	@r15,rr6
	push	@r15,r5
	ld	r7,r4
	call	__pow10
	.word	%8E14,%8404
	pop	r5,@r15
	bit	r5,#15
	jr	ne,L010e
	.word	%8E14,%40B4
	jr	L0112
L010e:
	.word	%8E14,%40A4
L0112:
	.word	%8E14,%81D4
	.word	%8E54,%8104
	popl	rr6,@r15
	or	r7,r7
	jr	le,L0140
	pushl	@r15,rr6
	call	__pow10
	popl	rr6,@r15
	.word	%8E50,%4010
	jr	c,L0140
	jr	eq,L0134
	inc	r6,#1
	jr	L00d4
L0134:
	inc	r6,#1
	ldl	rr0,#%41200000
	.word	%8F58,%40A1
L0140:
	.word	%8E04,%8504
	.word	%0FF4,%8439
	add	r15,#%0014
	.word	%8F00,%8014
	andb	rh0,#%0F
	lda	r11,D0000
	popl	rr8,@r15
	inc	r6,#1
	ld	@r9,r6
	or	r7,r7
	jr	gt,L0186
	.word	%8E00,%0030
	jr	nc,L016a
	jr	eq,L009a
L016a:
	sub	r6,r6
L016c:
	orb	rh0,rh0
	jr	ne,L0176
	calr	L01ae
	inc	r6,#1
	jr	L016c
L0176:
	sub	r6,#%0013
	sub	r7,r6
	ld	@r9,r7
	ld	r7,r6
	neg	r7
	sub	r6,r6
	jr	L018c
L0186:
	ld	r6,r7
	sub	r6,#%0013
L018c:
	orb	rh0,#%30
L0190:
	inc	r6,#1
	jr	le,L0198
	ldb	@r11,rh0
	inc	r11,#1
L0198:
	calr	L01ae
	cp	r6,r7
	jr	lt,L0190
	clrb	@r11
L01a0:
	lda	r3,D0000
	ld	r2,r3
	ldm	r8,@r15,#6
	inc	r15,#12
	ret
L01ae:
	rldb	rh0,rl0
	rldb	rl0,rh1
	rldb	rh1,rl1
	rldb	rl1,rh2
	rldb	rh2,rl2
	rldb	rl2,rh3
	rldb	rh3,rl3
	rldb	rl3,rh4
	rldb	rh4,rl4
	ret
	.psec
	.data
D0000:
	.byte	%00,%00,%00,%00,%00,%00,%00,%00
	.byte	%00,%00,%00,%00,%00,%00,%00,%00
	.byte	%00,%00,%00,%00,%00,%00,%00,%00
	.byte	%00,%00,%00,%00,%00,%00,%00,%00
D0020:
	.byte	%49,%4e,%46,%00
D0024:
	.byte	%4e,%41,%4e,%28,%30,%30,%30,%30
	.byte	%30,%00
