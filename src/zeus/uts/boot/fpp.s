// fpp.s: try the instructions of the floating point board (the boot program of ZEUS 3.21).
// The floating point instructions stand as words: the comment beside each is its text.

.data
.byte	"@[$]fpp.s		Rev : 4.2	08/22/84 14:40:21"
.even
fpdata:
	.blkb	200

.code
// fppops(port): one instruction after the other, each time the next number out: its return value counts them
_fppops::
	ld	r6,#4
	lda	r5,fpdata
	dec	r15,#14
	ldm	@r15,r8,#7
	.word	%8E04, %8180	// fabs f0,f1
	inc	r6,#1
	out	@r7,r6
	.word	%8F08, %8884	// fabs f0,r8
	inc	r6,#1
	out	@r7,r6
	.word	%0F54, %8084	// fabs f0,@r5
	inc	r6,#1
	out	@r7,r6
	.word	%8E04, %4180	// fadd f0,f1
	inc	r6,#1
	out	@r7,r6
	.word	%8F08, %4884	// fadd f0,r8
	inc	r6,#1
	out	@r7,r6
	inc	r6,#1
	.word	%0F54, %4084	// fadd f0,@r5
	inc	r6,#1
	out	@r7,r6
	inc	r6,#1
	.word	%8E04, %0000	// fclr f0
	inc	r6,#1
	out	@r7,r6
	.word	%8E04, %4110	// fcp f0,f1
	inc	r6,#1
	out	@r7,r6
	.word	%8F08, %4814	// fcp f0,r8
	inc	r6,#1
	out	@r7,r6
	inc	r6,#1
	.word	%0F54, %4014	// fcp f0,@r5
	inc	r6,#1
	out	@r7,r6
	inc	r6,#1
	.word	%8E00, %4110	// fcpf f0,f1
	inc	r6,#1
	out	@r7,r6
	.word	%8E00, %4120	// fcpfx f0,f1
	inc	r6,#1
	out	@r7,r6
	.word	%8E04, %4120	// fcpx f0,f1
	inc	r6,#1
	out	@r7,r6
	.word	%8F08, %4824	// fcpx f0,r8
	inc	r6,#1
	out	@r7,r6
	inc	r6,#1
	.word	%0F54, %4024	// fcpx f0,@r5
	inc	r6,#1
	out	@r7,r6
	inc	r6,#1
	.word	%8E00, %0010	// fcpz f0
	inc	r6,#1
	out	@r7,r6
	.word	%8E00, %0020	// fcpzx f0
	inc	r6,#1
	out	@r7,r6
	.word	%8E04, %41A0	// fdiv f0,f1
	inc	r6,#1
	out	@r7,r6
	.word	%8F08, %48A4	// fdiv f0,r8
	inc	r6,#1
	out	@r7,r6
	inc	r6,#1
	.word	%0F54, %40A4	// fdiv f0,@r5
	inc	r6,#1
	out	@r7,r6
	inc	r6,#1
	.word	%8E04, %81D0	// fint f0,f1
	inc	r6,#1
	out	@r7,r6
	.word	%8F08, %88D4	// fint f0,r8
	inc	r6,#1
	out	@r7,r6
	inc	r6,#1
	.word	%0F54, %80D4	// fint f0,@r5
	inc	r6,#1
	out	@r7,r6
	inc	r6,#1
	.word	%8E04, %8100	// fld f0,f1
	inc	r6,#1
	out	@r7,r6
	.word	%8F08, %8804	// fld f0,r8
	inc	r6,#1
	out	@r7,r6
	.word	%0F54, %8004	// fld f0,@r5
	inc	r6,#1
	out	@r7,r6
	.word	%8F00, %8804	// fld r8,f0
	inc	r6,#1
	out	@r7,r6
	.word	%0F5C, %8004	// fld @r5,f0
	inc	r6,#1
	out	@r7,r6
	.word	%8F08, %8814	// fldbcd f0,r8
	inc	r6,#1
	out	@r7,r6
	.word	%0F54, %8014	// fldbcd f0,@r5
	inc	r6,#1
	out	@r7,r6
	.word	%8F00, %8814	// fldbcd r8,f0
	inc	r6,#1
	out	@r7,r6
	.word	%0F5C, %8014	// fldbcd @r5,f0
	inc	r6,#1
	out	@r7,r6
	.word	%8F58, %C801	// ?
	inc	r6,#1
	out	@r7,r6
	.word	%0F54, %C501	// ?
	inc	r6,#1
	out	@r7,r6
	.word	%8F50, %C801	// ?
	inc	r6,#1
	out	@r7,r6
	.word	%0F5C, %C501	// ?
	inc	r6,#1
	out	@r7,r6
	.word	%8E00, %C010	// ?
	inc	r6,#1
	out	@r7,r6
	.word	%8F08, %8821	// ?
	inc	r6,#1
	out	@r7,r6
	.word	%0F54, %8021	// fldil f0,@r5
	inc	r6,#1
	out	@r7,r6
	.word	%8F00, %8821	// ?
	inc	r6,#1
	out	@r7,r6
	.word	%0F5C, %8021	// fldil @r5,f0
	inc	r6,#1
	out	@r7,r6
	.word	%8F08, %8834	// ?
	inc	r6,#1
	out	@r7,r6
	.word	%0F54, %8034	// ?
	inc	r6,#1
	out	@r7,r6
	.word	%8F00, %8834	// ?
	inc	r6,#1
	out	@r7,r6
	.word	%0F5C, %8034	// ?
	inc	r6,#1
	out	@r7,r6
	.word	%8F00, %8841	// ?
	inc	r6,#1
	out	@r7,r6
	.word	%0F5C, %8041	// fldtl @r5,f0
	inc	r6,#1
	out	@r7,r6
	.word	%8E04, %41B0	// fmul f0,f1
	inc	r6,#1
	out	@r7,r6
	.word	%8F08, %48B4	// fmul f0,r8
	inc	r6,#1
	out	@r7,r6
	inc	r6,#1
	.word	%0F54, %40B4	// fmul f0,@r5
	inc	r6,#1
	out	@r7,r6
	inc	r6,#1
	.word	%8E04, %8190	// fneg f0,f1
	inc	r6,#1
	out	@r7,r6
	.word	%8F08, %8894	// fneg f0,r8
	inc	r6,#1
	out	@r7,r6
	.word	%0F54, %8094	// fneg f0,@r5
	inc	r6,#1
	out	@r7,r6
	.word	%8E00, %41C0	// fremstep f0,f1
	inc	r6,#1
	out	@r7,r6
	.word	%8E04, %C022	// ?
	inc	r6,#1
	out	@r7,r6
	.word	%8E04, %C032	// ?
	inc	r6,#1
	out	@r7,r6
	.word	%8E04, %C642	// ?
	inc	r6,#1
	out	@r7,r6
	.word	%8E04, %81C0	// fsqr f0,f1
	inc	r6,#1
	out	@r7,r6
	.word	%8F08, %88C4	// fsqr f0,r8
	inc	r6,#1
	out	@r7,r6
	inc	r6,#1
	.word	%0F54, %80C4	// fsqr f0,@r5
	inc	r6,#1
	out	@r7,r6
	inc	r6,#1
	.word	%8E04, %4190	// fsub f0,f1
	inc	r6,#1
	out	@r7,r6
	.word	%8F08, %4894	// fsub f0,r8
	inc	r6,#1
	out	@r7,r6
	inc	r6,#1
	.word	%0F54, %4094	// fsub f0,@r5
	inc	r6,#1
	out	@r7,r6
	inc	r6,#1
	ldm	r8,@r15,#7
	inc	r15,#14
	ld	r2,r6
	ret

// fppinit(port, value)
_fppinit::
	ldctl	r5,fcw
	.word	%8E04, %8080	// fabs f0,f0
	out	@r7,r6
	ldctl	fcw,r5
	ret

_fppwait::
	.word	%8E04, %8080	// fabs f0,f0
	nop
	nop
	nop
	nop
	nop
	nop
	nop
	ret

// fppexec(port, value, buffer): the instruction the C code has put into fppins
_fppexec::
	ldctl	r4,fcw
_fppins::
	.word	0, 0
	out	@r7,r6
	ldctl	fcw,r4
	ret

// switch the EPU instructions on (the bit EPA of the FCW)
_epaon::
	ldctl	r7,fcw
	ld	r2,r7
	set	r7,#13
	ldctl	fcw,r7
	ret
