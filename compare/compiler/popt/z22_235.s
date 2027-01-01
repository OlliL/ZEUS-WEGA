	sp		:= r15;
	fp		:= r15;

	.data

.comm	2,	_gpf;
	.bss
_si:
	.=.+2
	.data
	.bss
_sa:
	.=.+16
	.data
	.bss
_sl:
	.=.+4
	.data
	.bss
    .even
_sc:
	.=.+12
    .even
	.data
	.bss
    .even
_su:
	.=.+2
    .even
	.data
	.bss
_sd:
	.=.+8
	.data
	.bss
_st1:
	.=.+4
	.data
	.bss
_sta:
	.=.+20
	.data
    .even
L47:
/* 039 */
    .even
L54: 
	.word	%4202
	.word	%a05f
	.word	%2000
	.word	%0
/*~~t0:*/
	.code
	_t0::
	jpr

	jpr	L10000
L10001:
/* 060 */
	ld	r7,~L1+30(fp)
/* 120 */
	callr	_fc
/* 031 */
	extsb	r2
/* 077 */
	ld	r3,r14
    .even
.comm	2,	_h5;

	inc	r14,#1
/* 086 */
	add	r2,r3
	jpr	eq,L48
/* 060 */
	ld	r2,~L1+28(fp)
/* 016 */
	ld	r3,_su
	sla	r3,#7
	and	r3,#65408
	ld	r4,8(r2)
	and	r4,#-65409
	or	r4,r3
	ld	8(r2),r4
	jpr	L49
L48:
/* 060 */
	ld	r2,~L1+30(fp)
/* 050 */
	cp	r2,_gp
	jpr	uge,L50
/* 060 */
	ld	r2,~L1+30(fp)
	ret
L10000:
/* 108 */
	ld	r3,@r2
	sub	r3,_guu
	ld	@r2,r3
	jpr	L51
L50:
/* 060 */
	ld	r2,~L1+14(fp)
/* 024 */
	sla	r2,#1
/* 060 */
	ld	r3,_gss+8
/* 024 */
	sra	r3,#7
/* 089 */
	and	r3,#511
/* 060 */
	ld	r4,_su
/* 017 */
	neg	r256
/* 086 */
	sub	r3,r4
/* 090 */
	and	r3,_ga(r2)
/* 060 */
	ld	r2,~L1+30(fp)
/* 096 */
	ld	r5,@r2
	mult	rr4,r3
	ld	@r2,r5
/* 041 */
L51:
L49:
/* 060 */
	ld	r2,~L1(fp)
/* 060 */
	ld	r2,r13
/* 024 */
	sla	r2,#1
/* 091 */
	lda	r3,~L1+404(fp)
/* 086 */
	add	r3,r2
/* 060 */
	jpr	r2,#64
	lda	r2,~L1+2(fp)
/* 007 */
	ld	~L1+6(fp),r2
/* 086 */
	sub	r2,@r3
/* 099 */
	ld	r3,r13
	exts	rr2
	div	rr2,#65280
/* 084 */
	add	r2,#1073709056
/* 032 */
	ldb	rl3,_gc
	extsb	r3
/* 024 */
	sla	r3,#1
/* 060 */
	ld	r4,~L1+30(fp)
/* 086 */
	add	r4,r3
/* 060 */
	ld	r3,@r4
/* 026 */
	neg	r2
	sda	r3,r2
/* 007 */
	ld	@r4,r3
L52:
L53:
/* 060 */
	ld	r7,~L1+4(fp)
/* 060 */
	ld	r6,~L1+14(fp)
/* 120 */
	callr	_fp
/* 007 */
	ld	~L1+4(fp),r2
/* 093 */
	ld	r2,r11

	jpr	L10000
L10001:
	neg	r2
	add	r2,#128
/* 039 */
	ld	r5,r2
	exts	rr4
/* 043 */
	fldil	f0,rr4
/* 061 */
	fld	f1,f7
/* 087 */
	fdivd	f1,L54
/* 087 */
	fmul	f0,f1
/* 041 */
/* 059 */
	ldk	r3,#1
/* 060 */
	ld	r4,~L1+28(fp)
/* 060 */
	ld	r5,8(r4)
/* 024 */
	sra	r5,#7
/* 089 */
	and	r5,#511
/* 025 */
	neg	r3
	sdl	r5,r3
/* 015 */
	sla	r5,#7
	and	r5,#65408
	ld	r3,8(r4)
	and	r3,#-65409
	or	r3,r5
	ld	8(r4),r3
/* 007 */
	ld	~L1+30(fp),#_ga
L57:
/* 091 */
	lda	r2,~L1+44(fp)
/* 060 */
	ld	r3,r13
/* 024 */
	sla	r3,#1
/* 086 */
	add	r2,r3
/* 050 */
	cp	r2,~L1+30(fp)
	jpr	ule,L56
/* 060 */
	ld	r2,r11
/* 085 */
	dec	r2,#1
/* 024 */
	sla	r2,#2
	.word	%3
	ld	r5,r13
	exts	rr4
/* 050 */
	cpl	rr4,_gla(r2)
	jpr	eq,L58
/* 060 */
	ld	r2,~L1+14(fp)
/* 024 */
	sla	r2,#1
/* 091 */
	lda	r3,2(r10)
/* 094 */
	ld	r5,r3
	mult	rr4,#10
/* 041 */
/* 088 */
	add	r5,#_gm
/* 086 */
	add	r5,r2
/* 060 */
	ld	r2,@r5
/* 024 */
	sra	r2,#3
/* 060 */
	ld	r4,_gsa+84
/* 086 */
	sub	r4,r2
/* 060 */
	ld	r2,_gsp
/* 060 */
	ld	r5,26(r2)
/* 094 */
	ld	r7,_su
	mult	rr6,@r5
/* 041 */
/* 066 */
	cp	~L1+14(fp),#0
	jpr	ne,L10003
/* 023 */
	ldk	r5,#1
	jpr	L10004
L10003:
	ldk	r5,#0
L10004:
/* 089 */
	or	r7,r5
/* 037 */
/* 112 */
	orb	rl7,_gs(r4)
	ldb	_gs(r4),rl7
L58:
/* 060 */
	ld	r2,r10
/* 024 */
	sla	r2,#1
/* 060 */
	ld	r3,~L1+30(fp)
/* 108 */
	ld	r4,@r3
	add	r4,_ga(r2)
	ld	@r3,r4
/* 077 */
	inc	~L1+30(fp),#2
L55:
/* 055 - threw opltype away */
/* 077 */
	inc	~L1+30(fp),#2
	jpr	L57
L2:
L59:
/* 060 */
	ld	r2,~L1+4(fp)
	jpr	L46
L46:
L10002:
	.byte	%73,%65,%63,%6f,%6e,%64,%20,%73
	.byte	%74,%72,%69,%6e,%67,%0
    .even
/*~~f2:*/
	.code
	ldm	r10,432(fp),#5
	fldd	f7,442(fp)
	add	fp,#~L2
	ret
L10000:
	sub	fp,#~L2
	ldm	432(fp),r10,#5
	fldd	442(fp),f7
	ldl	@fp,rr6
	jpr	L10001

	.extern	__fltuse
	~L1 := 0
	~L2 := 450

	}	/* _t0 */

	.data


