// event.s: the entries of the traps and interrupts of the ZEUS 3.21 kernel (usr/sys/conf/event.icp.o and event.nicp.o), increment 250.
// The program status area with the interrupt vectors stands in the code, then an entry per trap or interrupt that puts the address
// of its routine on the stack, and the common way in and out. Written from the objects.
//
// Two objects from this source: the vectors named ICPSIO?INT are those of the SIOs of a second serial board; with an
// Intelligent Communication Processor (event.icp.o) they are its interrupts. The Makefile puts in ICPINT or SIO?INT.

.seg

// struct state on the system stack
S_NSPSEG	:= %1C;
S_NSPOFF	:= %1E;
S_FCW	:= %22;

.extern _hpcpu
.extern _psa
.extern event
.extern _cerrint
.extern _clokint
.extern _ctint
.extern _ct1int
.extern _ct3int
.extern _fppeint
.extern _icpint
.extern _lpr_int
.extern _mdint
.extern _mtint
.extern _nmint
.extern _nvint
.extern _privins
.extern _profint
.extern _segvio
.extern _sioeint
.extern _siorint
.extern _siosint
.extern _sioxint
.extern _smdint
.extern _spurint
.extern _stepint
.extern _syscall
.extern _unexint
.extern _unimins
.extern _usr1int
.extern _usr2int
.extern _usr3int
.extern _usr4int
.extern _usr5int
.extern _usr6int
.extern _zdint
.extern _stkseg
.extern _evntent
.extern _evntret

.data

// cas takes %00 in a string as the three characters, not as a NUL: they are in the object
.byte	"@[$]event.s	Rev : 4.8	06/14/84 13:20:44%00"

.code

// the program status area
_psa::
	.word	0, 0, 0, 0			// reserved
	.word	0, %E000
	.long	UNIMINS
	.word	0, %E000
	.long	PRIVINS
	.word	0, %E000
	.long	SYSCALL
	.word	0, %E000
	.long	SEGVIO
	.word	0, %E000
	.long	NMINT
	.word	0, %E000
	.long	NVINT
	.word	0, %E000
	.long	UNEXINT, UNEXINT, UNEXINT, UNEXINT	// vector 00
	.long	UNEXINT, UNEXINT, UNEXINT, UNEXINT
	.long	UNEXINT, UNEXINT, UNEXINT, UNEXINT	// vector 10
	.long	UNEXINT, UNEXINT, UNEXINT, UNEXINT
	.long	SIOXINT, SIOEINT, SIORINT, SIOSINT	// vector 20
	.long	SIOXINT, SIOEINT, SIORINT, SIOSINT
	.long	SIOXINT, SIOEINT, SIORINT, SIOSINT	// vector 30
	.long	SIOXINT, SIOEINT, SIORINT, SIOSINT
	.long	SIOXINT, SIOEINT, SIORINT, SIOSINT	// vector 40
	.long	SIOXINT, SIOEINT, SIORINT, SIOSINT
	.long	SIOXINT, SIOEINT, SIORINT, SIOSINT	// vector 50
	.long	SIOXINT, SIOEINT, SIORINT, SIOSINT
	.long	SIOXINT, SIOEINT, SIORINT, SIOSINT	// vector 60
	.long	SIOXINT, SIOEINT, SIORINT, SIOSINT
	.long	SIOXINT, SIOEINT, SIORINT, SIOSINT	// vector 70
	.long	SIOXINT, SIOEINT, SIORINT, SIOSINT
	.long	SIOXINT, SIOEINT, SIORINT, SIOSINT	// vector 80
	.long	SIOXINT, SIOEINT, SIORINT, SIOSINT
	.long	SIOXINT, SIOEINT, SIORINT, SIOSINT	// vector 90
	.long	SIOXINT, SIOEINT, SIORINT, SIOSINT
	.long	ICPSIOXINT, ICPSIOEINT, ICPSIORINT, ICPSIOSINT	// vector a0
	.long	ICPSIOXINT, ICPSIOEINT, ICPSIORINT, ICPSIOSINT
	.long	ICPSIOXINT, ICPSIOEINT, ICPSIORINT, ICPSIOSINT	// vector b0
	.long	ICPSIOXINT, ICPSIOEINT, ICPSIORINT, ICPSIOSINT
	.long	ICPSIOXINT, ICPSIOEINT, ICPSIORINT, ICPSIOSINT	// vector c0
	.long	ICPSIOXINT, ICPSIOEINT, ICPSIORINT, ICPSIOSINT
	.long	ICPSIOXINT, ICPSIOEINT, ICPSIORINT, ICPSIOSINT	// vector d0
	.long	ICPSIOXINT, ICPSIOEINT, ICPSIORINT, ICPSIOSINT
	.long	ZDINT, MDINT, CTINT, LPRINT	// vector e0
	.long	LPRINT, SMDINT, MTINT, LPRINT
	.long	USR1INT, USR2INT, USR3INT, USR4INT	// vector f0
	.long	USR5INT, USR6INT, FPPEINT
	.word	0
	.long	SPURINT				// a vector no device sends

event::
CERRINT:
	push	@rr14,#^O_cerrint
	push	@rr14,#^S_cerrint
	jpr	GO_INT
CLOKINT:
	push	@rr14,#^O_clokint
	push	@rr14,#^S_clokint
	jpr	GO_INT
CTINT:
	push	@rr14,#^O_ctint
	push	@rr14,#^S_ctint
	jpr	GO_INT
CT1INT:
	push	@rr14,#^O_ct1int
	push	@rr14,#^S_ct1int
	jpr	GO_INT
CT3INT:
	push	@rr14,#^O_ct3int
	push	@rr14,#^S_ct3int
	jpr	GO_INT
FPPEINT:
	push	@rr14,#^O_fppeint
	push	@rr14,#^S_fppeint
	jpr	GO_INT
ICPINT:
	push	@rr14,#^O_icpint
	push	@rr14,#^S_icpint
	jpr	GO_INT
LPRINT:
	push	@rr14,#^O_lpr_int
	push	@rr14,#^S_lpr_int
	jpr	GO_INT
MDINT:
	push	@rr14,#^O_mdint
	push	@rr14,#^S_mdint
	jpr	GO_INT
MTINT:
	push	@rr14,#^O_mtint
	push	@rr14,#^S_mtint
	jpr	GO_INT
NMINT:
	push	@rr14,#^O_nmint
	push	@rr14,#^S_nmint
	jpr	GO_INT
NVINT:
	push	@rr14,#^O_nvint
	push	@rr14,#^S_nvint
	jpr	GO_INT
PRIVINS:
	push	@rr14,#^O_privins
	push	@rr14,#^S_privins
	jpr	GO_INT
PROFINT:
	push	@rr14,#^O_profint
	push	@rr14,#^S_profint
	jpr	GO_INT
SEGVIO:
	push	@rr14,#^O_segvio
	push	@rr14,#^S_segvio
	jpr	GO_INT
SIOEINT:
	push	@rr14,#^O_sioeint
	push	@rr14,#^S_sioeint
	jpr	GO_INT
SIORINT:
	push	@rr14,#^O_siorint
	push	@rr14,#^S_siorint
	jpr	GO_INT
SIOSINT:
	push	@rr14,#^O_siosint
	push	@rr14,#^S_siosint
	jpr	GO_INT
SIOXINT:
	push	@rr14,#^O_sioxint
	push	@rr14,#^S_sioxint
	jpr	GO_INT
SMDINT:
	push	@rr14,#^O_smdint
	push	@rr14,#^S_smdint
	jpr	GO_INT
SPURINT:
	push	@rr14,#^O_spurint
	push	@rr14,#^S_spurint
	jpr	GO_INT
STEPINT:
	push	@rr14,#^O_stepint
	push	@rr14,#^S_stepint
	jpr	GO_INT
SYSCALL:
	push	@rr14,#^O_syscall
	push	@rr14,#^S_syscall
	jpr	GO_INT
UNEXINT:
	push	@rr14,#^O_unexint
	push	@rr14,#^S_unexint
	jpr	GO_INT
UNIMINS:
	push	@rr14,#^O_unimins
	push	@rr14,#^S_unimins
	jpr	GO_INT
USR1INT:
	push	@rr14,#^O_usr1int
	push	@rr14,#^S_usr1int
	jpr	GO_INT
USR2INT:
	push	@rr14,#^O_usr2int
	push	@rr14,#^S_usr2int
	jpr	GO_INT
USR3INT:
	push	@rr14,#^O_usr3int
	push	@rr14,#^S_usr3int
	jpr	GO_INT
USR4INT:
	push	@rr14,#^O_usr4int
	push	@rr14,#^S_usr4int
	jpr	GO_INT
USR5INT:
	push	@rr14,#^O_usr5int
	push	@rr14,#^S_usr5int
	jpr	GO_INT
USR6INT:
	push	@rr14,#^O_usr6int
	push	@rr14,#^S_usr6int
	jpr	GO_INT
ZDINT:
	push	@rr14,#^O_zdint
	push	@rr14,#^S_zdint
	jpr	GO_INT

// the common way in: struct state on the system stack, the user's stack pointer in it
GO_INT:
	sub	r15,#%1C
	ldm	@rr14,r0,#14
	ldctl	r8,nspseg
	ex	r8,|_stkseg+S_NSPSEG|(r15)	// the segment of the routine
	ldctl	r9,nspoff
	ex	r9,|_stkseg+S_NSPOFF|(r15)	// and its offset
	ldl	rr6,rr14
	call	_evntent
	ldl	rr6,rr14
	call	@rr8
	ldl	rr6,rr14
	call	_evntret
	bit	|_stkseg+S_FCW|(r15),#0		// the program is traced: a step interrupt behind its next instruction
	jr	z,RLOAD
	di	vi,nvi
	testb	_hpcpu
	jr	nz,HPSTEP
	ld	r0,|_stkseg+S_FCW|(r15)
	and	r0,#%F8FC
	ld	|_stkseg+S_FCW|(r15),r0
	ldb	rl1,#%03
	outb	%FFA7,rl1
	ldb	rl1,#%00			// the vector
	outb	%FFA1,rl1
	ldb	rl1,#%C7
	outb	%FFA7,rl1
	ldb	rl1,#%11
	outb	%FFA7,rl1
	jr	RLOAD
HPSTEP:
	ldb	rl1,#%11
	outb	%FFA9,rl1
RLOAD:
	ld	r0,|_stkseg+S_NSPSEG|(r15)
	ldctl	nspseg,r0
	ld	r0,|_stkseg+S_NSPOFF|(r15)
	ldctl	nspoff,r0
	ldm	r0,@rr14,#14
	add	r15,#%20
	iret

// psap_i(): put the entries of the CTC (of the board or of the HPCPU) into the vector table
_psap_i::
	pushl	@rr14,rr2
	pushl	@rr14,rr4
	push	@rr14,r6
	xorb	rl6,rl6
	soutb	%01FC,rl6
	sinb	rh6,%0AFC			// the segment of the kernel code can be written meanwhile
	soutb	%0AFC,rl6
	lda	rr2,_psa
	add	r3,#%3C				// the vectors
	testb	_hpcpu
	jr	nz,HPVEC
	lda	rr4,STEPINT
	ldl	rr2(#12),rr4
	lda	rr4,PROFINT
	ldl	rr2(#28),rr4
	lda	rr4,CLOKINT
	ldl	rr2(#44),rr4
	jr	PSAEND
HPVEC:
	lda	rr4,CT3INT
	ldl	rr2(#16),rr4
	lda	rr4,CLOKINT
	ldl	rr2(#20),rr4
	lda	rr4,CT1INT
	ldl	rr2(#24),rr4
	lda	rr4,CERRINT
	ldl	rr2(#28),rr4
PSAEND:
	soutb	%0AFC,rh6
	pop	r6,@rr14
	popl	rr4,@rr14
	popl	rr2,@rr14
	ret
