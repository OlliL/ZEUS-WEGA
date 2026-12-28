	sp		:= r15;
	fp		:= r15;

	.data

    .even
_msg1::
	.addr	L11
L11:
	.byte	%66,%69,%72,%73,%74,%0
    .even
/*~~f1:*/
	.code
	_f1::
	{

	jpr	L10000
L10001:
/* 060 */
	ld	r2,_q
/* 050 */
	cp	r2,~L1(fp)
	jpr	eq,L10003
/* 023 */
L10003:
	ldk	r2,#0
	tcc	ne,r2
	jpr	L13
L13:
L10002:
	inc	fp,#~L2
	ret
L10000:
	dec	fp,#~L2
	jpr	L10001

	~L1 := 0
	~L2 := 4

	}	/* _f1 */

	.data

    .even
_msg2::
	.addr	L16
L16:
	.byte	%73,%65,%63,%6f,%6e,%64,%20,%73
	.byte	%74,%72,%69,%6e,%67,%0
    .even
/*~~f2:*/
	.code
	_f2::
	{

	jpr	L10004
L10005:
/* 091 */
	lda	r2,~L1+2(fp)
/* 007 */
	ld	~L1+6(fp),r2
/* 060 */
	ld	r3,~L1+6(fp)
/* 060 */
	ld	r2,~L1(fp)
/* 086 */
	add	r2,2(r3)
	jpr	L18
L18:
L10006:
	inc	fp,#~L2
	ret
L10004:
	dec	fp,#~L2
	jpr	L10005

	~L1 := 0
	~L2 := 10

	}	/* _f2 */

	.data

.comm	2,	_h1;
.comm	2,	_h2;
.comm	2,	_h3;
.comm	2,	_h4;
	.bss
L25:
	.=.+2
	.data
L26:
	.byte	%69,%6e,%6e,%65,%72,%0
    .even
/*~~f3:*/
	.code
	_f3::
	{

	jpr	L10007
L10008:
/* 007 */
	ld	~L1+2(fp),#L26
/* 060 */
	ld	r2,~L1(fp)
/* 060 */
	ld	r3,L25
/* 060 */
	ldb	rl6,@r3
/* 031 */
	extsb	r6
/* 088 */
	add	r6,@r2
/* rmove */
	ld	r2,r6
	jpr	L24
L24:
L10009:
	inc	fp,#~L2
	ret
L10007:
	dec	fp,#~L2
	ld	@fp,r7
	jpr	L10008

	~L1 := 0
	~L2 := 6

	}	/* _f3 */

	.data

    .even
_msg3::
	.addr	L28
L28:
	.byte	%74,%68,%69,%72,%64,%0
    .even
.comm	2,	_h5;
