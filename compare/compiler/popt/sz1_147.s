	.seg

	sp		:= rr14;
	fp		:= r15;

	.psec data
	.data

.comm	4,	_gpf;
	.psec modul_b
	.bss
_si:
	.=.+2
	.data
	.psec modul_b
	.bss
_sa:
	.=.+16
	.data
	.psec modul_b
	.bss
_sl:
	.=.+4
	.data
	.psec modul_b
	.bss
    .even
_sc:
	.=.+12
    .even
	.data
	.psec modul_b
	.bss
    .even
_su:
	.=.+2
    .even
	.data
	.psec modul_b
	.bss
_sd:
	.=.+8
	.data
	.psec modul_b
	.bss
_st1:
	.=.+4
	.data
	.psec modul_b
	.bss
_sta:
	.=.+20
	.data
    .even
_v613::
	.byte	%61
	.byte	0
	.word	%1
	.byte	%62
	.byte	0
	.word	%2
	.byte	%3
	.byte	0
	.word	0
    .even
    .even
_v9434::
	.addr	L47
	.addr	L48
	.long	%0
	.addr	_gs
	.addr	_gs+3
	.addr	_gs+2
L47:
	.byte	%6f,%6e,%65,%0
L48:
	.byte	%74,%77,%6f,%0
    .even
    .even
_v9696:
	.word	4352
	.word	-16384
    .even
    .even
L52:
	.word	%3
    .even
L53: 
	.word	%3ff0
	.word	%0
	.word	%0
	.word	%0
/*~~t0:*/
	.psec
	.code
	_t0::
	{

	jpr	L10000
L10001:
	ld	r12,_stkseg+~L2+36(fp)
	ldl	rr8,_stkseg+~L2+28(fp)
	ldl	rr10,_stkseg+~L2+22(fp)
	ld	r13,r7
/* 054a*/
	ld	r2,rr8(#8)
/* 019 */
	sra	r2,#7
/* 087 */
	and	r2,#511
/* 028 */
	ldb	rl3,_stkseg+~L2+27(fp)
	extsb	r3
/* 085a*/
	sub	r2,r3
/* 087 */
	and	r2,#1
/* 034 */
/* 006b*/
	ldb	|_stkseg+~L1+17|(fp),rl2
/* 101 */
	dec	_stkseg+~L2+50(fp),#2
/* 054a*/
	ldl	rr2,_stkseg+~L2+48(fp)
/* 054a*/
	ld	r4,@rr2
/* 019 */
	sra	r4,#9
/* 087 */
	and	r4,#30
/* 090 */
	ld	r5,_stkseg+~L2+38(fp)
	mult	rr4,#30
/* 039 */
/* 054a*/
	ldl	rr6,_gsa+2(r5)
/* 034 */
/* 032 */
	subb	rh7,rh7
/* 087 */
	and	r7,#128
/* 112 */
	and	r12,r7
/* 049 - threw opltype away */
/* 054b*/
	fldd	f0,_stkseg+~L2+10(fp)
/* 114b*/
	faddd	f0,L53
/* 006c*/
	fldd	_stkseg+~L2+10(fp),f0
L54:
L55:
L56:
/* 037 */
	ldk	r2,#0
	ld	r3,r13
	jpr	L51
L51:
L10002:
	ldm	r8,_stkseg+412(fp),#6
	fldd	f7,_stkseg+424(fp)
	add	fp,#~L2
	ret
L10000:
	sub	fp,#~L2
	ldm	_stkseg+412(fp),r8,#6
	fldd	_stkseg+424(fp),f7
	jpr	L10001

	.extern	__fltuse
	~L1 := 0
	~L2 := 432

	}	/* _t0 */

	.psec data
	.data

	.psec modul_b
	.bss
    .even
L59:
	.=.+2
    .even
	.data
/*~~t1:*/
	.psec
	.code
	_t1::
	{

	jpr	L10003
L10004:
	fldd	f7,_stkseg+~L2+10(fp)
	ldl	rr10,_stkseg+~L2+6(fp)
	ld	r13,_stkseg+~L2+4(fp)
/* 054a*/
	ldl	rr0,rr2
/* 054a*/
	ldl	rr6,rr0
/* 119a*/
	call	@rr6
/* 006b*/
	ld	|_stkseg+~L1+22|(fp),r2
L60:
L61:
L62:
L58:
L10005:
	ldm	r8,_stkseg+432(fp),#6
	fldd	f7,_stkseg+444(fp)
	add	fp,#~L2
	ret
L10003:
	sub	fp,#~L2
	ldm	_stkseg+432(fp),r8,#6
	fldd	_stkseg+444(fp),f7
	ldm	|_stkseg+~L1+0|(fp),r2,#6
	jpr	L10004

	~L1 := 0
	~L2 := 452

	}	/* _t1 */

	.psec data
	.data

