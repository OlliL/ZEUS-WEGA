// mch.s: the machine dependent routines of the ZEUS 3.21 kernel (usr/sys/conf/mch.o), increment 250: start, the MMUs, the memory
// of the user, the switch of the processes, input and output. Written from the object.

.seg

_u	::= <<62>>%F400;

// the memory management units (special I/O): code, data, stack; the command is the high byte of the port
CODE_MMU	:= %FC;
DATA_MMU	:= %FA;
STACK_MMU	:= %F6;

.data

.byte	"@[$]mch.s	Rev : 4.14	06/14/84 19:05:50%00"
.even
_serial::	.word	0
_hpcpu::	.byte	0
_cache::	.byte	0
_numterms::	.word	0
_manboot::	.word	0
_kclicks::	.word	0
_fpp::	.word	0
__fltuse::	.word	0
_nofault::	.long	0
_fpstate::	.long	0
_mmut::	.word	CODE_MMU
_mmud::	.word	DATA_MMU
_mmus::	.word	STACK_MMU
mmuinit:	.word	0, 0, 0, 0
pstat:	.word	0, %1800, %3F00, 0
pstatfp:	.word	0, %3800, %3F00, 0

.extern _psap_i

.code

// the entry of the kernel, from the boot program: r7 serial number (its low bits: a hard page and a cache CPU), r5 terminals,
// r4 manual boot, r3 size of the kernel in clicks, r2 floating point processor. Makes the segment of _u and the stack
start::
.extern _stkseg
.extern _psa
.extern _main
	ld	_serial,r7
	ld	_numterms,r5
	ld	_manboot,r4
	ld	_fpp,r2
	bit	r7,#0
	jr	eq,L1
	incb	_hpcpu,#1
	bit	r7,#1
	jr	eq,L1
	incb	_cache,#1
L1:
	call	_psap_i
	test	r2
	jr	eq,L2
	ldctl	r0,fcw
	set	r0,#13
	ldctl	fcw,r0
L2:
	add	r3,#%000C
	ld	_kclicks,r3
	ld	r0,r3
	sub	r0,#%0100
	ldb	rh1,#%F3
	ldb	rl1,#%22
	lda	rr4,mmuinit
	ldl	@rr4,rr0
	ld	r6,#^S_stkseg
	ldb	rl6,rh6
	xorb	rh6,rh6
	ld	r7,#CODE_MMU
	calr	_loadsd
	ldl	rr14,#_stkseg+%FFFE
	ldb	rl0,#%D3
	soutb	STACK_MMU,rl0
	lda	rr2,_u
L3:
	clr	@rr2
	inc	r3,#2
	jr	ne,L3
	lda	rr0,_psa
	ldctl	psapseg,r0
	ldctl	psapoff,r1
	call	_main
	test	_fpp
	jr	ne,L4
	lda	rr2,pstat
	ldps	@rr2
L4:
	lda	rr2,pstatfp
	ldps	@rr2

// loadsd(mmu, seg, &sd): load a segment descriptor; it is made invalid first
_loadsd::
	ldctl	r1,fcw
	andb	rl6,#%3F
	ldl	rr2,@rr4
	di	vi
	ldb	@rr4,#%00
	xorb	rh7,rh7
	or	r7,#%2000
	soutib	@r7,@rr4,r5
	xorb	rh7,rh7
	or	r7,#%0100
	ldb	@rr4,rl6
	soutib	@r7,@rr4,r5
	ldl	@rr4,rr2
	xorb	rh7,rh7
	or	r7,#%0B00
	ldk	r0,#4
	sotirb	@r7,@rr4,r0
	ldctl	fcw,r1
	ret

// getsd(mmu, seg, &sd): read a segment descriptor
_getsd::
	ldctl	r1,fcw
	andb	rl6,#%3F
	xorb	rh7,rh7
	or	r7,#%0100
	lda	rr2,mmuinit
	di	vi
	ldb	@rr2,rl6
	soutib	@r7,@rr2,r0
	xorb	rh7,rh7
	or	r7,#%0B00
	ldk	r0,#4
	sinirb	@rr4,@r7,r0
	ldctl	fcw,r1
	ret

// invsdrs(): set the CPU inhibit flags of the data and stack MMU
_invsdrs::
	ldctl	r1,fcw
	di	vi
	soutb	DATA_MMU+%1500,rh0
	soutb	STACK_MMU+%1500,rh0
	ldctl	fcw,r1
	ret

// addupc(pc, &u.u_prof, ticks): count a tick of the profile
_addupc::
	pushl	@rr14,rr8
	pushl	@rr14,rr10
	push	@rr14,r12
	ldl	rr8,rr4
	ld	r12,r3
	ld	r0,rr8(#%0006)
	sub	r7,r0
	resflg	c
	rrc	r7,#1
	ld	r1,rr8(#%0008)
	resflg	c
	rrc	r1,#1
	mult	rr0,r7
	sral	rr0,#14
	inc	r1,#1
	res	r1,#0
	ld	r2,rr8(#%0004)
	cp	r1,r2
	jr	nc,L6
	ld	r7,rr8(#%0002)
	add	r7,r1
	ld	r6,@rr4
	ldl	rr10,rr6
	ldl	rr4,rr14
	dec	r15,#2
	calr	_fuword
	pop	r5,@rr14
	test	r2
	jr	ne,L5
	add	r5,r12
	ldl	rr6,rr10
	calr	_suword
	test	r2
	jr	eq,L6
L5:
	sub	r0,r0
	ld	rr8(#%0008),r0
L6:
	pop	r12,@rr14
	popl	rr10,@rr14
	popl	rr8,@rr14
	ret

// nsseg(sp): the segment of a nonsegmented address: %7F00 stack, %3F00 data (the break register decides)
_nsseg::
	inb	rl2,%FFD1
	cpb	rh7,rl2
	jr	ugt,L7
	ld	r2,#%3F00
	ret
L7:
	ld	r2,#%7F00
	ret

// mapustk(): map the stack segment of the user to segment %3B of the kernel
_mapustk::
	ldctl	r1,fcw
	ldb	rh6,#%3F
	soutb	STACK_MMU+%0100,rh6
	ld	r4,#STACK_MMU+%0B00
	ldk	r0,#4
	lda	rr2,mmuinit
	di	vi
	sinirb	@rr2,@r4,r0
	dec	r3,#1
	ldb	rl0,@rr2
	andb	rl0,#%24
	ldb	@rr2,rl0
	dec	r3,#3
	ld	r6,#%3B00
	soutb	CODE_MMU+%0100,rh6
	ld	r4,#CODE_MMU+%0B00
	ldk	r0,#4
	sotirb	@r4,@rr2,r0
	ldctl	fcw,r1
	ret

// physaddr(addr): the physical address of a logical one
_physaddr::
	ldctl	r1,fcw
	andb	rh6,#%3F
	lda	rr2,mmuinit
	ld	r4,#CODE_MMU+%0800
	ldk	r0,#2
	di	vi
	soutb	CODE_MMU+%0100,rh6
	sinirb	@rr2,@r4,r0
	ld	r3,rr2(#%FFFE)
	sub	r2,r2
	slal	rr2,#8
	sub	r6,r6
	addl	rr2,rr6
	ldctl	fcw,r1
	ret

// resmmu(): reset the violations of the MMUs; there is no ret: it runs into Cbupc, whose value nobody takes
_resmmu::
	soutb	CODE_MMU+%1100,rl0
	soutb	DATA_MMU+%1100,rl0
	soutb	STACK_MMU+%1100,rl0

// Cbupc() ...: the program counter and its segment that the MMU caught, of the code, data and stack MMU
_Cbupc::
	sinb	rh2,CODE_MMU+%0700
	inb	rl2,%FFF9
	ret

_Cbupcseg::
	sinb	rh2,CODE_MMU+%0600
	andb	rh2,#%3F
	xorb	rl2,rl2
	ret

_Dbupc::
	sinb	rh2,DATA_MMU+%0700
	inb	rl2,%FFF9
	ret

_Dbupcseg::
	sinb	rh2,DATA_MMU+%0600
	andb	rh2,#%3F
	xorb	rl2,rl2
	ret

_Sbupc::
	sinb	rh2,STACK_MMU+%0700
	inb	rl2,%FFF9
	ret

_Sbupcseg::
	sinb	rh2,STACK_MMU+%0600
	andb	rh2,#%3F
	xorb	rl2,rl2
	ret

// pwwarn1(), 2, 3: was the trap the write warning (code, data, stack MMU), and nothing else
_pwwarn1::
	sinb	rl0,CODE_MMU+%0200
	jr	warn

_pwwarn2::
	sinb	rl0,DATA_MMU+%0200
	jr	warn

_pwwarn3::
	sinb	rl0,STACK_MMU+%0200
warn:
	ldk	r2,#0
	bitb	rl0,#5
	ret	eq
	andb	rl0,#%DF
	tcc	eq,r2
	ret

// getdbcs(), getsbcs(): the bus cycle status of the data and of the stack MMU
_getdbcs::
	sinb	rl2,DATA_MMU+%0500
	ret

_getsbcs::
	sinb	rl2,STACK_MMU+%0500
	ret

// fpbyte(paddr, &c), fkbyte(addr, &c), spbyte(paddr, c), skbyte(addr, c): a byte of physical or kernel memory;
// all of these give -1 after a fault (_nofault holds the address to go on at)
_fpbyte::
	pushl	@rr14,rr4
	ldctl	r1,fcw
	ldb	rh4,rl6
	ldb	rl4,#%00
	lda	rr2,mmuinit
	di	vi
	ld	@rr2,r4
	ldk	r0,#2
	ld	r6,#%3C00
	ld	r4,#CODE_MMU+%0800
	soutb	CODE_MMU+%0100,rh6
	sotirb	@r4,@rr2,r0
	popl	rr4,@rr14
	jr	fbyte

_fkbyte::
	ldctl	r1,fcw
	di	vi
fbyte:
	lda	rr2,fault
	ex	r2,_nofault
	ex	r3,_nofault+2
	ldib	@rr4,@rr6,r0
	jp	nofault

_spbyte::
	ldctl	r1,fcw
	ldb	rh0,rl6
	ldb	rl0,#%00
	lda	rr2,mmuinit
	di	vi
	ld	@rr2,r0
	ldk	r0,#2
	ld	r6,#%3C00
	ld	r4,#CODE_MMU+%0800
	soutb	CODE_MMU+%0100,rh6
	sotirb	@r4,@rr2,r0
	jr	sbyte

_skbyte::
	ldctl	r1,fcw
	di	vi
sbyte:
	lda	rr2,fault
	ex	r2,_nofault
	ex	r3,_nofault+2
	ldb	@rr6,rl5
	jp	nofault

// fubyte(addr, &c) and the others: a byte or word of the user, data or stack; fui, sui: of the code of a nonsegmented program
_fubyte::
	pushl	@rr14,rr4
	ldctl	r1,fcw
	andb	rh6,#%7F
	cpb	rh6,#%40
	jr	ge,L8
	ld	r4,#DATA_MMU+%0100
	jr	L9
L8:
	ld	r4,#STACK_MMU+%0100
	andb	rh6,#%3F
L9:
	lda	rr2,mmuinit
	di	vi
	ldb	@rr2,rh6
	soutib	@r4,@rr2,r0
	xorb	rh4,rh4
	or	r4,#%0B00
	ldk	r0,#4
	sinirb	@rr2,@r4,r0
	dec	r3,#1
	ldb	rl0,@rr2
	andb	rl0,#%24
	ldb	@rr2,rl0
	dec	r3,#3
	ld	r6,#%3B00
	soutb	CODE_MMU+%0100,rh6
	ld	r4,#CODE_MMU+%0B00
	ldk	r0,#4
	sotirb	@r4,@rr2,r0
	popl	rr4,@rr14
	jr	fbyte

_fuibyte::
	ldctl	r1,fcw
	ld	r6,#%3F00
	di	vi
	jr	fbyte

_fuword::
	pushl	@rr14,rr4
	ldctl	r1,fcw
	andb	rh6,#%7F
	cpb	rh6,#%40
	jr	ge,L10
	ld	r4,#DATA_MMU+%0100
	jr	L11
L10:
	ld	r4,#STACK_MMU+%0100
	andb	rh6,#%3F
L11:
	lda	rr2,mmuinit
	di	vi
	ldb	@rr2,rh6
	soutib	@r4,@rr2,r0
	xorb	rh4,rh4
	or	r4,#%0B00
	ldk	r0,#4
	sinirb	@rr2,@r4,r0
	dec	r3,#1
	ldb	rl0,@rr2
	andb	rl0,#%24
	ldb	@rr2,rl0
	dec	r3,#3
	ld	r6,#%3B00
	soutb	CODE_MMU+%0100,rh6
	ld	r4,#CODE_MMU+%0B00
	ldk	r0,#4
	sotirb	@r4,@rr2,r0
	popl	rr4,@rr14
fword:
	lda	rr2,fault
	ex	r2,_nofault
	ex	r3,_nofault+2
	ldi	@rr4,@rr6,r0
	jr	nofault

_fuiword::
	ldctl	r1,fcw
	ld	r6,#%3F00
	di	vi
	jr	fword

_subyte::
	ldctl	r1,fcw
	andb	rh6,#%7F
	cpb	rh6,#%40
	jr	ge,L12
	ld	r4,#DATA_MMU+%0100
	jr	L13
L12:
	ld	r4,#STACK_MMU+%0100
	andb	rh6,#%3F
L13:
	lda	rr2,mmuinit
	di	vi
	ldb	@rr2,rh6
	soutib	@r4,@rr2,r0
	xorb	rh4,rh4
	or	r4,#%0B00
	ldk	r0,#4
	sinirb	@rr2,@r4,r0
	dec	r3,#1
	ldb	rl0,@rr2
	andb	rl0,#%24
	ldb	@rr2,rl0
	dec	r3,#3
	ld	r6,#%3B00
	soutb	CODE_MMU+%0100,rh6
	ld	r4,#CODE_MMU+%0B00
	ldk	r0,#4
	sotirb	@r4,@rr2,r0
	jp	sbyte

_suibyte::
	ldctl	r1,fcw
	ldb	rl5,rl6
	ld	r6,#%3F00
	di	vi
	jp	sbyte

_suword::
	ldctl	r1,fcw
	andb	rh6,#%7F
	cpb	rh6,#%40
	jr	ge,L14
	ld	r4,#DATA_MMU+%0100
	jr	L15
L14:
	ld	r4,#STACK_MMU+%0100
	andb	rh6,#%3F
L15:
	lda	rr2,mmuinit
	di	vi
	ldb	@rr2,rh6
	soutib	@r4,@rr2,r0
	xorb	rh4,rh4
	or	r4,#%0B00
	ldk	r0,#4
	sinirb	@rr2,@r4,r0
	dec	r3,#1
	ldb	rl0,@rr2
	andb	rl0,#%24
	ldb	@rr2,rl0
	dec	r3,#3
	ld	r6,#%3B00
	soutb	CODE_MMU+%0100,rh6
	ld	r4,#CODE_MMU+%0B00
	ldk	r0,#4
	sotirb	@r4,@rr2,r0
sword:
	lda	rr2,fault
	ex	r2,_nofault
	ex	r3,_nofault+2
	ld	@rr6,r5
	jr	nofault

_suiword::
	ldctl	r1,fcw
	ld	r5,r6
	ld	r6,#%3F00
	di	vi
	jr	sword
// a fault, and the way out without one
fault:
	ldl	_nofault,rr2
	ld	r2,#%FFFF
	ldctl	fcw,r1
	ret
nofault:
	ldl	_nofault,rr2
	xor	r2,r2
	ldctl	fcw,r1
	ret

// copyin(from, to, n), copyout(from, to, n); copyiin, copyiout: of the code of a nonsegmented program
_copyin::
	ldctl	r1,fcw
	pushl	@rr14,rr4
	push	@rr14,r3
	andb	rh6,#%7F
	cpb	rh6,#%40
	jr	ge,L16
	ld	r4,#DATA_MMU+%0100
	jr	L17
L16:
	ld	r4,#STACK_MMU+%0100
	andb	rh6,#%3F
L17:
	lda	rr2,mmuinit
	di	vi
	ldb	@rr2,rh6
	soutib	@r4,@rr2,r0
	xorb	rh4,rh4
	or	r4,#%0B00
	ldk	r0,#4
	sinirb	@rr2,@r4,r0
	dec	r3,#1
	ldb	rl0,@rr2
	andb	rl0,#%24
	ldb	@rr2,rl0
	dec	r3,#3
	ld	r6,#%3B00
	soutb	CODE_MMU+%0100,rh6
	ld	r4,#CODE_MMU+%0B00
	ldk	r0,#4
	sotirb	@r4,@rr2,r0
	pop	r3,@rr14
	popl	rr4,@rr14
	jr	copy

_copyiin::
	ldctl	r1,fcw
	ld	r6,#%3F00
	di	vi
	jr	copy

_copyout::
	ldctl	r1,fcw
	pushl	@rr14,rr6
	push	@rr14,r3
	andb	rh4,#%7F
	cpb	rh4,#%40
	jr	ge,L18
	ld	r6,#DATA_MMU+%0100
	jr	L19
L18:
	ld	r6,#STACK_MMU+%0100
	andb	rh4,#%3F
L19:
	lda	rr2,mmuinit
	di	vi
	ldb	@rr2,rh4
	soutib	@r6,@rr2,r0
	xorb	rh6,rh6
	or	r6,#%0B00
	ldk	r0,#4
	sinirb	@rr2,@r6,r0
	dec	r3,#1
	ldb	rl0,@rr2
	andb	rl0,#%24
	ldb	@rr2,rl0
	dec	r3,#3
	ld	r4,#%3B00
	soutb	CODE_MMU+%0100,rh4
	ld	r6,#CODE_MMU+%0B00
	ldk	r0,#4
	sotirb	@r6,@rr2,r0
	pop	r3,@rr14
	popl	rr6,@rr14
	jr	copy

_copyiout::
	ldctl	r1,fcw
	ld	r3,r4
	ld	r4,#%3F00
	di	vi
	jr	copy
copy:
	ld	r2,r1
	lda	rr0,cpfault
	ex	r0,_nofault
	ex	r1,_nofault+2
	bit	r7,#0
	jr	eq,L20
	bit	r5,#0
	jr	eq,L20
	ldib	@rr4,@rr6,r3
	jr	eq,L22
L20:
	bit	r7,#0
	jr	ne,L21
	bit	r5,#0
	jr	ne,L21
	bit	r3,#0
	jr	ne,L21
	resflg	c
	rrc	r3,#1
	ldir	@rr4,@rr6,r3
	jp	L22
L21:
	ldirb	@rr4,@rr6,r3
L22:
	ldl	_nofault,rr0
	ldctl	fcw,r2
	xor	r2,r2
	ret
cpfault:
	ldl	_nofault,rr0
	ldctl	fcw,r2
	ld	r2,#%FFFF
	ret

// bcopy(from, to, n); becopy: even addresses only
_bcopy::
	ld	r2,r3
	bit	r5,#0
	jr	eq,L23
	bit	r7,#0
	jr	eq,L26
	ldib	@rr4,@rr6,r2
	jp	L24
L23:
	bit	r7,#0
	jr	ne,L26
L24:
	resflg	c
	rrc	r2,#1
	jr	eq,L25
	ldir	@rr4,@rr6,r2
L25:
	ret	nc
	ldib	@rr4,@rr6,r0
	ret
L26:
	ldirb	@rr4,@rr6,r2
	ret

_becopy::
	resflg	c
	rrc	r3,#1
	ldir	@rr4,@rr6,r3
	ret

// bzero(p, n)
_bzero::
	clrb	@rr6
	dec	r5,#1
	ret	eq
	ldl	rr2,rr6
	inc	r7,#1
	ldirb	@rr6,@rr2,r5
	ret

// idle(): wait for an interrupt; clock() knows by _waitloc that the system was idle
_idle::
	ldctl	r1,fcw
	ei	vi,nvi
	halt

_waitloc::
	ldctl	fcw,r1
	ret

// save(&u.u_rsav): the registers and the return address; 0
_save::
	popl	rr4,@rr14
	ldm	@rr6,r8,#8
	ldl	rr6(#%0010),rr4
	xor	r2,r2
	jp	@rr4

// resume(p->p_addr, &u.u_rsav): save the floating point registers, map the _u of the other process, go on there with 1
_resume::
	test	_fpp
	jr	eq,L27
	ldl	rr2,_fpstate
	.word	%0F2C,%8039	// EPU
	add	r3,#%0014
	.word	%0F2C,%8239	// EPU
	add	r3,#%0014
	.word	%0F2C,%8439	// EPU
	add	r3,#%0014
	.word	%0F2C,%8639	// EPU
	add	r3,#%0014
	.word	%8F40,%C001	// EPU
	ldl	@rr2,rr0
	inc	r3,#4
	.word	%8F50,%C001	// EPU
	ldl	@rr2,rr0
L27:
	ldctl	r6,fcw
	add	r7,#%FF0C
	ld	r0,#^S_stkseg
	lda	rr2,mmuinit
	di	vi
	ld	@rr2,r7
	soutb	CODE_MMU+%0100,rh0
	ld	r1,#CODE_MMU+%0800
	ldk	r0,#2
	sotirb	@r1,@rr2,r0
	ldm	r8,@rr4,#8
	ldctl	fcw,r6
	ldl	rr6,rr4(#%0010)
	test	_fpp
	jr	eq,L28
	ldl	rr2,_fpstate
	.word	%0F24,%8039	// EPU
	add	r3,#%0014
	.word	%0F24,%8239	// EPU
	add	r3,#%0014
	.word	%0F24,%8439	// EPU
	add	r3,#%0014
	.word	%0F24,%8639	// EPU
	add	r3,#%0014
	ldl	rr0,@rr2
	.word	%8F48,%C001	// EPU
	inc	r3,#4
	ldl	rr0,@rr2
	.word	%8F58,%C001	// EPU
L28:
	ldk	r2,#1
	jp	@rr6

// fsetregs(): load the floating point registers from _fpstate
_fsetregs::
	test	_fpp
	jr	eq,L29
	ldl	rr2,_fpstate
	.word	%0F24,%8039	// EPU
	add	r3,#%0014
	.word	%0F24,%8239	// EPU
	add	r3,#%0014
	.word	%0F24,%8439	// EPU
	add	r3,#%0014
	.word	%0F24,%8639	// EPU
L29:
	ret

// ffppsyscon(), sfppsyscon(): read and write the system configuration register of the floating point processor
_ffppsyscon::
	.word	%8F00,%C201	// EPU
	ret

_sfppsyscon::
	.word	%8F08,%C601	// EPU
	ret

// evi(), dvi(), rvi(s): allow, forbid the vectored interrupts, set the old state again
_evi::
	ldctl	r2,fcw
	ei	vi

_eviloc::
	ret

_dvi::
	ldctl	r2,fcw
	di	vi
	ret

_rvi::
	ldctl	fcw,r7
	ret

// copyseg(from, to), clearseg(click): a click (256 bytes) of physical memory, by the segments %3C and %3D
_copyseg::
	ldctl	r0,fcw
	ld	r1,#CODE_MMU+%0800
	lda	rr4,mmuinit
	di	vi
	ld	@rr4,r7
	ld	r2,#%3C00
	ldk	r3,#2
	soutb	CODE_MMU+%0100,rh2
	sotirb	@r1,@rr4,r3
	ld	@rr4,r6
	ld	r6,#%3D00
	ldk	r7,#2
	soutb	CODE_MMU+%0100,rh6
	sotirb	@r1,@rr4,r7
	ld	r1,#%0080
	ldir	@rr6,@rr2,r1
	ldctl	fcw,r0
	ret

_clearseg::
	ldctl	r0,fcw
	ld	r1,#CODE_MMU+%0800
	lda	rr4,mmuinit
	di	vi
	ld	@rr4,r7
	ld	r2,#%3C00
	ldk	r3,#2
	soutb	CODE_MMU+%0100,rh2
	sotirb	@r1,@rr4,r3
	ld	r4,#%3C00
	ldk	r5,#2
	clr	@rr2
	ld	r1,#%007F
	ldir	@rr4,@rr2,r1
	ldctl	fcw,r0
	ret

// reti0(), reti1(): end an interrupt for the Z80 chips (ED 4D on their bus)
_reti0::
	ld	r7,#%FFE1
	ld	r6,#%ED4D
	outb	@r7,rh6
	outb	@r7,rl6
	ret

_reti1::
	ld	r7,#%FFE0
	ld	r6,#%ED4D
	outb	@r7,rh6
	outb	@r7,rl6
	ret

// the input and output instructions
_otirb::
	otirb	@r7,@rr4,r3
	ret

_outb::
	outb	@r7,rl6
	ret

_inb::
	inb	rl2,@r7
	xorb	rh2,rh2
	ret

_out::
	out	@r7,r6
	ret

_in::
	in	r2,@r7
	ret

_sinir::
	sinir	@rr4,@r7,r3
	ret

_sinirb::
	sinirb	@rr4,@r7,r3
	ret

_sotir::
	sotir	@r7,@rr4,r3
	ret

_sotirb::
	sotirb	@r7,@rr4,r3
	ret

// ltol3(to, from, n), l3tol(to, from, n): block numbers of three bytes and longs
_ltol3::
	inc	r5,#1
	ldk	r2,#3
	ldirb	@rr6,@rr4,r2
	djnz	r3,_ltol3
	ret

_l3tol::
	clrb	@rr6
	inc	r7,#1
	ldk	r2,#3
	ldirb	@rr6,@rr4,r2
	djnz	r3,_l3tol
	ret

// printf(fmt, ...): printfv(fmt, &args) with the arguments brought to the stack
_printf::
.extern _printfv
	ex	r2,_stkseg+2(r15)
	ex	r3,@rr14
	ex	r2,r3
	push	@rr14,r4
	push	@rr14,r5
	ldl	rr4,rr14
	pushl	@rr14,rr2
	call	_printfv
	ldl	rr2,@rr14
	inc	r15,#12
	jp	@rr2

// prsp(): print the stack pointer in hexadecimal
_prsp::
.extern _printn
	ldl	rr6,rr14
	ld	r5,#%0010
	call	_printn
	ret

// handler(): the address in rr8
_handler::
	ldl	rr2,rr8
	ret

// sc(): a system call of the kernel
_sc::
	sc	#%01
	ret

// dskparm(...): cylinder, head and sector of a block
_dskparm::
	dec	r15,#12
	ldm	|_stkseg|(r15),r8,#6
	test	r4
	jr	ne,L30
	div	rr4,r7
	ld	@rr2,r5
	ld	r9,r4
	xor	r8,r8
	jp	L31
L30:
	ld	r13,r7
	xor	r12,r12
	ldl	rr10,rr4
	subl	rr8,rr8
	divl	rq8,rr12
	ld	@rr2,r11
L31:
	div	rr8,r6
	ldl	rr2,|_stkseg+20|(r15)
	ld	@rr2,r8
	ldl	rr2,|_stkseg+16|(r15)
	ld	@rr2,r9
	ldm	r8,|_stkseg|(r15),#6
	inc	r15,#12
	ret
