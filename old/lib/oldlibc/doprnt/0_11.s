/* doprnt 0_11: cut from /usr/games/wump of ZEUS 3.21 (08/81) by host/recon/libc.py cut; the same in arithmetic; doprnt 0_3 before `*` as the precision */
	.extern	__cnvt, __fegcvt, __flsbuf, __length
	.psec
	.code
__align::
	dec	r15,#8
	ld	%0000(r15),r5
	ld	r2,r7
	test	@r2
	jr	eq,L0014
	ld	r2,r7
	cp	@r2,#%0002
	jr	ne,L001e
L0014:
	ld	r2,r7
	inc	@r2,#1
	ld	r2,r6
	inc	@r2,#2
	jr	L0030
L001e:
	ld	r2,r7
	cp	@r2,#%0004
	jr	ne,L0030
	ld	r2,r7
	inc	@r2,#2
	ld	r2,r6
	ld	@r2,r5
	jr	L0054
L0030:
	ld	r2,r6
	ld	r2,@r2
	ld	r3,@r2
	ld	%0006(r15),r3
	ld	r2,r6
	ld	r2,@r2
	ld	r3,r6
	ld	r3,@r3
	ld	r0,%0002(r2)
	ld	@r3,r0
	ld	r2,r6
	ld	r2,@r2
	ld	r3,%0006(r15)
	ld	%0002(r2),r3
L0054:
	inc	r15,#8
	ret
__doprnt::
	sub	r15,#%0068
	ldm	%0060(r15),r11,#4
	ldm	%0002(r15),r3,#4
	ld	r14,r7
	ld	%000A(r15),r6
	call	__length
	ld	r12,r2
	jr	L0094
L0076:
	ld	r2,%0002(r15)
	dec	%0002(r2),#1
	ld	r2,%0002(r2)
	cp	r2,#%0000
	jp	ge,L03ee
L008a:
	ld	r7,r13
	ld	r6,%0002(r15)
	call	__flsbuf
L0094:
	ld	r2,r12
	dec	r12,#1
	test	r2
	jp	eq,L04ea
	ld	r2,r14
	inc	r14,#1
	ldb	rl2,@r2
	subb	rh2,rh2
	ld	r13,r2
	cp	r2,#%0025
	jr	ne,L0076
	test	r12
	jp	eq,L04ea
	dec	r12,#1
	ldk	r2,#0
	ldb	rl2,@r14
	ld	r13,r2
	inc	r14,#1
	clr	%000E(r15)
	clr	%000C(r15)
	ldb	%005D(r15),#%20
	clr	%0058(r15)
	cp	r2,#%002D
	jr	ne,L00ec
	inc	%0058(r15),#1
	ld	r2,r12
	dec	r12,#1
	test	r2
	jp	eq,L04ea
	ldk	r2,#0
	ldb	rl2,@r14
	ld	r13,r2
	inc	r14,#1
L00ec:
	cp	r13,#%0061
	jr	ge,L019e
	cp	r13,#%002A
	jr	ne,L011c
	ld	r2,%000A(r15)
	ld	r3,@r2
	ld	%000C(r15),r3
	inc	%000A(r15),#2
	inc	%0004(r15),#1
	cp	%0004(r15),#%0005
	jr	ne,L013c
	ld	r2,%0006(r15)
	ld	%000A(r15),r2
	jr	L013c
L011c:
	cp	r13,#%0030
	jr	ne,L0128
	ldb	%005D(r15),#%30
L0128:
	lda	r5,%000C(r15)
	inc	r12,#1
	ld	r6,r12
	dec	r14,#1
	ld	r7,r14
	calr	__atoip
	ld	r11,r2
	add	r14,r2
	sub	r12,r2
L013c:
	test	r12
	jp	eq,L04ea
	cpb	@r14,#%2E
	jr	ne,L018e
	inc	r14,#1
	dec	r12,#1
	test	r12
	jp	eq,L04ea
	cpb	@r14,#%2A
	jr	ne,L017e
	ld	r2,%000A(r15)
	ld	r3,@r2
	ld	%000E(r15),r3
	inc	%000A(r15),#2
	ldk	r11,#1
	inc	%0004(r15),#1
	cp	%0004(r15),#%0005
	jr	ne,L018a
	ld	r2,%0006(r15)
	ld	%000A(r15),r2
	jr	L018a
L017e:
	lda	r5,%000E(r15)
	ld	r6,r12
	ld	r7,r14
	calr	__atoip
	ld	r11,r2
L018a:
	sub	r12,r11
	add	r14,r11
L018e:
	test	r12
	jp	eq,L04ea
	dec	r12,#1
	ldk	r2,#0
	ldb	rl2,@r14
	ld	r13,r2
	inc	r14,#1
L019e:
	ld	%005E(r15),r13
	ld	r2,r13
	ld	r3,#D0000
	ld	r4,#%000E
	cpir	r2,@r3,r4,eq
	jp	ne,L03da
	ld	r2,%001A(r3)
	jp	@r2
L01ba:
	ld	%0010(r15),#%0008
	jr	L01d0
L01c2:
	ld	%0010(r15),#%0010
	jr	L01d0
L01ca:
	ld	%0010(r15),#%000A
L01d0:
	ld	r2,%000A(r15)
	ld	r2,@r2
	ld	r1,r2
	exts	rr0
	ldl	%0012(r15),rr0
	inc	%000A(r15),#2
	clr	%0012(r15)
	inc	%0004(r15),#1
	cp	%0004(r15),#%0005
	jp	eq,L0322
	jp	L032a
L01f8:
	test	r12
	jr	eq,L02c4
	dec	r12,#1
	ld	r2,r14
	inc	r14,#1
	ldb	rl2,@r2
	subb	rh2,rh2
	ld	r13,r2
	cp	r2,#%006F
	jr	ne,L025e
L020e:
	ld	%0010(r15),#%0008
	jr	L022c
L0216:
	ld	%0010(r15),#%0010
	jr	L022c
L021e:
	ld	%0010(r15),#%FFF6
	jr	L022c
L0226:
	ld	%0010(r15),#%000A
L022c:
	cp	%0004(r15),#%0005
	jr	ge,L0242
	lda	r7,%0004(r15)
	lda	r6,%000A(r15)
	ld	r5,%0006(r15)
	calr	__align
L0242:
	ld	r2,%000A(r15)
	ldl	rr0,@r2
	ldl	%0012(r15),rr0
	inc	%000A(r15),#4
	inc	%0004(r15),#2
	cp	%0004(r15),#%0005
	jr	eq,L0322
	jr	L032a
L025e:
	cp	r13,#%0078
	jr	eq,L0216
	cp	r13,#%0064
	jr	eq,L021e
	cp	r13,#%0075
	jr	eq,L0226
	ld	r2,%0002(r15)
	dec	%0002(r2),#1
	ld	r2,%0002(r2)
	cp	r2,#%0000
	jr	lt,L0296
	ld	r2,%0002(r15)
	inc	@r2,#1
	ld	r2,@r2
	dec	r2,#1
	ldb	@r2,#%6C
	ldb	rl2,#%6C
	extsb	r2
	jr	L02a2
L0296:
	ld	r7,#%006C
	ld	r6,%0002(r15)
	call	__flsbuf
L02a2:
	ld	r2,%0002(r15)
	dec	%0002(r2),#1
	ld	r2,%0002(r2)
	cp	r2,#%0000
	jr	lt,L02f2
	ld	r2,r13
	ld	r3,%0002(r15)
	inc	@r3,#1
	ld	r3,@r3
	dec	r3,#1
	ldb	@r3,rl2
	extsb	r2
L02c4:
	test	%000E(r15)
	jr	eq,L02dc
	cp	%005E(r15),#%0073
	jr	ne,L02dc
	cp	r11,%000E(r15)
	jr	le,L02dc
	ld	r11,%000E(r15)
L02dc:
	cp	r11,%000C(r15)
	jp	ge,L0402
	ld	r2,%000C(r15)
	sub	r2,r11
	ld	%005A(r15),r2
	jp	L0406
L02f2:
	ld	r7,r13
	ld	r6,%0002(r15)
	call	__flsbuf
	jr	L02c4
L02fe:
	ld	%0010(r15),#%FFF6
	ld	r2,%000A(r15)
	ld	r2,@r2
	ld	r1,r2
	exts	rr0
	ldl	%0012(r15),rr0
	inc	%000A(r15),#2
	inc	%0004(r15),#1
	cp	%0004(r15),#%0005
	jr	ne,L032a
L0322:
	ld	r2,%0006(r15)
	ld	%000A(r15),r2
L032a:
	lda	r2,%0018(r15)
	ld	%0016(r15),r2
	ld	r7,r2
	ld	r6,%0010(r15)
	ldl	rr4,%0012(r15)
	call	__cnvt
L0340:
	ld	r11,r2
	jr	L02c4
L0344:
	ldb	%005D(r15),#%20
	ld	r2,%000A(r15)
	ld	r3,@r2
	ld	%0016(r15),r3
	inc	%000A(r15),#2
	ld	r7,r3
	call	__length
	ld	r11,r2
	inc	%0004(r15),#1
	cp	%0004(r15),#%0005
	jr	ne,L02c4
L036c:
	ld	r2,%0006(r15)
	ld	%000A(r15),r2
	jr	L02c4
L0376:
	ldb	%005D(r15),#%20
	ldk	r11,#1
	ld	r2,%000A(r15)
	ld	%0016(r15),r2
	inc	%000A(r15),#2
	inc	%0016(r15),#1
	inc	%0004(r15),#1
	cp	%0004(r15),#%0005
	jr	eq,L036c
	jr	L02c4
L039c:
	cp	%0004(r15),#%0005
	jr	ge,L03ac
	ld	r2,%0006(r15)
	ld	%000A(r15),r2
L03ac:
	ld	@r15,r13
	lda	r2,%0018(r15)
	ld	r3,%000A(r15)
	.word	%0F34,%8003
	.word	%8F00,%8403
	ld	r3,%000E(r15)
	call	__fegcvt
	ld	%0016(r15),r2
	inc	%000A(r15),#8
	inc	%0004(r15),#5
	ld	r7,r2
	call	__length
	jr	L0340
L03da:
	ld	r2,%0002(r15)
	dec	%0002(r2),#1
	ld	r2,%0002(r2)
	cp	r2,#%0000
	jp	lt,L008a
L03ee:
	ld	r2,r13
	ld	r3,%0002(r15)
	inc	@r3,#1
	ld	r3,@r3
	dec	r3,#1
	ldb	@r3,rl2
	extsb	r2
	jp	L0094
L0402:
	clr	%005A(r15)
L0406:
	test	%0058(r15)
	jr	eq,L0444
	jr	L0494
L040e:
	ld	r2,%0002(r15)
	inc	@r2,#1
	ld	r2,@r2
	dec	r2,#1
	ldb	rl3,%005D(r15)
	ldb	@r2,rl3
	extsb	r3
	jr	L0444
L0422:
	ld	r2,%0002(r15)
	dec	%0002(r2),#1
	ld	r2,%0002(r2)
	cp	r2,#%0000
	jr	ge,L040e
	ldb	rl7,%005D(r15)
	extsb	r7
	ld	r6,%0002(r15)
	call	__flsbuf
	ld	r3,r2
L0444:
	ld	r2,%005A(r15)
	dec	%005A(r15),#1
	test	r2
	jr	ne,L0422
	jr	L0494
L0452:
	ld	r2,%0016(r15)
	inc	%0016(r15),#1
	ld	r3,%0002(r15)
	inc	@r3,#1
	ld	r3,@r3
	dec	r3,#1
	ldb	rl0,@r2
	ldb	@r3,rl0
	extsb	r0
	jr	L0494
L046c:
	ld	r2,%0002(r15)
	dec	%0002(r2),#1
	ld	r2,%0002(r2)
	cp	r2,#%0000
	jr	ge,L0452
	ld	r7,%0016(r15)
	inc	%0016(r15),#1
	ldb	rl7,@r7
	extsb	r7
	ld	r6,%0002(r15)
	call	__flsbuf
	ld	r0,r2
L0494:
	ld	r2,r11
	dec	r11,#1
	test	r2
	jr	ne,L046c
	test	%0058(r15)
	jr	ne,L04b8
	jp	L0094
L04a6:
	ld	r2,%0002(r15)
	inc	@r2,#1
	ld	r2,@r2
	dec	r2,#1
	ldb	rl3,%005D(r15)
	ldb	@r2,rl3
	extsb	r3
L04b8:
	ld	r2,%005A(r15)
	dec	%005A(r15),#1
	test	r2
	jp	eq,L0094
	ld	r2,%0002(r15)
	dec	%0002(r2),#1
	ld	r2,%0002(r2)
	cp	r2,#%0000
	jr	ge,L04a6
	ldb	rl7,%005D(r15)
	extsb	r7
	ld	r6,%0002(r15)
	call	__flsbuf
	ld	r3,r2
	jr	L04b8
L04ea:
	ldm	r11,%0060(r15),#4
	add	r15,#%0068
	ret
__atoip::
	dec	r15,#14
	ldm	%0000(r15),r5,#2
	ld	r1,r7
	clr	%0004(r15)
	ld	r4,r6
	test	r6
	jr	eq,L051c
	cpb	@r1,#%2D
	jr	ne,L051c
	dec	%0002(r15),#1
	inc	r1,#1
	ld	%0004(r15),#%0001
L051c:
	ldk	r5,#0
	jr	L054c
L0520:
	ld	r2,r1
	inc	r1,#1
	ldb	rl3,@r2
	ldb	%0007(r15),rl3
	cpb	rl3,#%30
	jr	lt,L0550
	cpb	rl3,#%39
	jr	gt,L0550
	ld	r3,r5
	mult	rr2,#%000A
	ldb	rl2,%0007(r15)
	extsb	r2
	sub	r2,#%0030
	add	r3,r2
	ld	r5,r3
	dec	r4,#1
L054c:
	test	r4
	jr	ne,L0520
L0550:
	test	%0004(r15)
	jr	eq,L055c
	ld	r2,r5
	neg	r2
	jr	L055e
L055c:
	ld	r2,r5
L055e:
	ld	r3,%0000(r15)
	ld	@r3,r2
	ld	r2,%0002(r15)
	sub	r2,r4
	inc	r15,#14
	ret
	.psec
	.data
D0000:
	.byte	%00,%44,%00,%4f,%00,%55,%00,%58
	.byte	%00,%63,%00,%64,%00,%65,%00,%66
	.byte	%00,%67,%00,%6c,%00,%6f,%00,%73
	.byte	%00,%75,%00,%78
	.addr	L021e
	.addr	L020e
	.addr	L0226
	.addr	L0216
	.addr	L0376
	.addr	L02fe
	.addr	L039c
	.addr	L039c
	.addr	L039c
	.addr	L01f8
	.addr	L01ba
	.addr	L0344
	.addr	L01ca
	.addr	L01c2
