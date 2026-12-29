/* atof 0_1: cut from /usr/games/wump of ZEUS 3.21 (08/81) by host/recon/libc.py cut; ../libc/nonseg/gen/atof.s with the operations between two EPU
   registers as the assembler of 1981 wrote them (%40A4, %8104, %41B4); the same in arithmetic */
	.psec
	.code
_atofs::
	calr	L0010
	.word	%8F00,%8601
	ret
_atof::
	calr	L0010
	.word	%8F00,%8403
	ret
L0010:
	dec	r15,#12
	ldm	@r15,r8,#6
	ldl	rr12,rr6
	subl	rr0,rr0
	ldl	rr2,rr0
	ldl	rr4,rr2
	ldl	rr6,rr4
	ldl	rr8,rr6
	ldb	rh2,#%13
	dec	r13,#1
L0026:
	inc	r13,#1
	ldb	rl0,@r13
	cpb	rl0,#%20
	jr	eq,L0026
	cpb	rl0,#%09
	jr	eq,L0026
	ld	r1,#%0013
L003a:
	ldb	rl0,@r13
	inc	r13,#1
	lda	r11,D0031
	ld	r8,#%0012
	cpdrb	rl0,@r11,r8,eq
	ldb	rl1,r11(r1)
	ld	r11,D0000(r1)
	jp	@r11
L0054:
	ldk	r8,#3
	lda	r11,D00b0
	cpsirb	@r13,@r11,r8,ne
	jr	eq,L0082
L0060:
	ldb	rl0,@r13
	inc	r13,#1
	orb	rl0,rl0
	jr	eq,L0082
	cpb	rl0,#%29
	jr	eq,L0082
	rldb	rh6,rl6
	rldb	rl6,rh7
	rldb	rh7,rl7
	bitb	rl0,#6
	jr	eq,L007a
	incb	rl0,#9
L007a:
	andb	rl0,#%0F
	orb	rl7,rl0
	jr	L0060
L0082:
	testl	rr6
	jr	ne,L0088
	set	r6,#6
L0088:
	or	r6,#%7F80
L008c:
	or	r6,r3
	.word	%8F08,%8601
	jr	L0168
L0094:
	ldb	rl1,#%49
	jr	L003a
L0098:
	setb	rh3,#7
L009a:
	ldb	rl1,#%25
	jr	L003a
L009e:
	ldb	rl1,#%25
L00a0:
	ldb	rl0,@r13
	cpb	rl0,#%30
	jr	ne,L003a
	inc	r13,#1
	jr	L00a0
L00ac:
	ldb	rl1,#%37
	decb	rh2,#1
	jr	ge,L00e2
	incb	rl2,#1
	jr	L003a
L00b6:
	ldb	rl1,#%5B
	jr	L003a
L00ba:
	ldb	rl1,#%6D
	jr	L003a
L00be:
	decb	rl2,#1
	ldb	rl1,#%49
	jr	L003a
L00c4:
	ldb	rl1,#%5B
	decb	rh2,#1
	jr	lt,L003a
	decb	rl2,#1
	jr	L00e2
L00ce:
	setb	rh3,#6
L00d0:
	ldb	rl1,#%7F
	jr	L003a
L00d4:
	mult	rr8,#%000A
	and	r0,#%000F
	add	r9,r0
	ldb	rl1,#%7F
	jr	L003a
L00e2:
	calr	L00ec
	andb	rl0,#%0F
	orb	rl7,rl0
	jr	L003a
L00ec:
	rldb	rh3,rl3
	rldb	rl3,rh4
	rldb	rh4,rl4
	rldb	rl4,rh5
	rldb	rh5,rl5
	rldb	rl5,rh6
	rldb	rh6,rl6
	rldb	rl6,rh7
	rldb	rh7,rl7
	ret
L0100:
	rrdb	rh7,rl7
	rrdb	rl6,rh7
	rrdb	rh6,rl6
	rrdb	rl5,rh6
	rrdb	rh5,rl5
	rrdb	rl4,rh5
	rrdb	rh4,rl4
	rrdb	rl3,rh4
	rrdb	rh3,rl3
	ret
L0114:
	bitb	rh3,#6
	resb	rh3,#6
	jr	eq,L011c
	neg	r9
L011c:
	extsb	r2
	add	r9,r2
	jr	eq,L013e
	jr	mi,L0132
L0124:
	ldb	rl0,#%0F
	andb	rl0,rh3
	jr	ne,L013e
	calr	L00ec
	dec	r9,#1
	jr	ne,L0124
	jr	L013e
L0132:
	ldb	rl0,#%0F
	andb	rl0,rl7
	jr	ne,L013e
	calr	L0100
	inc	r9,#1
	jr	ne,L0132
L013e:
	dec	r15,#10
	ldm	@r15,r3,#5
	ld	r7,r9
	bit	r7,#15
	jr	eq,L014c
	neg	r7
L014c:
	call	__pow10
	.word	%0FF4,%8114
	inc	r15,#10
	bit	r9,#15
	jr	eq,L0164
	.word	%8E14,%40A4
	.word	%8E04,%8104
	jr	L0168
L0164:
	.word	%8E04,%41B4
L0168:
	ldm	r8,@r15,#6
	inc	r15,#12
	ret
	.psec
	.data
D0000:
	.addr	L008c
	.addr	L0054
	.addr	L0088
	.addr	L0094
	.addr	L0098
	.addr	L009a
	.addr	L009e
	.addr	L00ac
	.addr	L00b6
	.addr	L00ba
	.addr	L00be
	.addr	L00c4
	.addr	L00ce
	.addr	L00d0
	.addr	L00d4
	.addr	L0114
	.byte	%00,%4e,%49,%65,%45,%2e,%2b,%2d
	.byte	%39,%38,%37,%36,%35,%34,%33,%32
	.byte	%31
D0031:
	.byte	%30,%00,%02,%04,%00,%00,%06,%0a
	.byte	%08,%0e,%0e,%0e,%0e,%0e,%0e,%0e
	.byte	%0e,%0e,%0c,%00,%02,%04,%00,%00
	.byte	%06,%00,%00,%0e,%0e,%0e,%0e,%0e
	.byte	%0e,%0e,%0e,%0e,%0c,%1e,%1e,%1e
	.byte	%12,%12,%10,%1e,%1e,%0e,%0e,%0e
	.byte	%0e,%0e,%0e,%0e,%0e,%0e,%0e,%1e
	.byte	%1e,%1e,%1e,%1e,%1e,%1e,%1e,%16
	.byte	%16,%16,%16,%16,%16,%16,%16,%16
	.byte	%14,%1e,%1e,%1e,%12,%12,%1e,%1e
	.byte	%1e,%16,%16,%16,%16,%16,%16,%16
	.byte	%16,%16,%16,%1e,%1e,%1e,%1e,%1e
	.byte	%1e,%1a,%18,%1c,%1c,%1c,%1c,%1c
	.byte	%1c,%1c,%1c,%1c,%1c,%1e,%1e,%1e
	.byte	%1e,%1e,%1e,%1e,%1e,%1c,%1c,%1c
	.byte	%1c,%1c,%1c,%1c,%1c,%1c,%1c
D00b0:
	.byte	%41,%4e,%28,%00
