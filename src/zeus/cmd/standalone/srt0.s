// srt0.s: the start of the stand-alone programs of the installation tape (ZEUS 3.21) and their functions for ports. Nonsegmented;
// the boot program loads them (../../uts/boot/M.s, from which this is taken) and gives the switches of the CPU board in r7.
// Written from the program; the names savesp and sdr are guessed.

STACK_MMU	:= %00F6;
DATA_MMU	:= %00FA;
CODE_MMU	:= %00FC;
SWITCH	:= %FFC1;		// the switches of the CPU board

.extern _syscon
.extern _printfv
.extern _main
.extern _edata
.extern _end

.data
_bsbase::
	.long	0
_hpcpu::				// 1: an HPCPU
	.byte	0
__cache::				// 1: with its cache
	.byte	0
savesp:
	.word	0
sdr:					// a segment descriptor
	.word	0, 0

.code
start::
	ld	r0,#%4000
	ldctl	fcw,r0
	bit	r7,#0
	jr	eq,nohpcpu
	incb	_hpcpu,#1
	bit	r7,#1
	jr	eq,nohpcpu
	incb	__cache,#1
nohpcpu:
	ld	r0,#%0000
	soutb	CODE_MMU+%0100,rl0
	soutb	DATA_MMU+%0100,rl0
	lda	r3,sdr				// the descriptor of the code MMU with the limit %FF into both
	ld	r1,#CODE_MMU+%0B00
	ld	r2,r3
	ldk	r0,#4
	sinirb	@r2,@r1,r0
	ldb	rl4,#%FF
	ldb	%0002(r3),rl4
	ld	r2,r3
	ldk	r0,#4
	sotirb	@r1,@r2,r0
	ld	r1,#DATA_MMU+%0B00
	ld	r2,r3
	ldk	r0,#4
	sotirb	@r1,@r2,r0
	lda	r1,_edata			// clear the bss
	lda	r2,%0002(r1)
	lda	r0,_end
	sub	r0,r1
	resflg	c
	rrc	r0,#1
	clr	@r1
	dec	r0,#1
	ldir	@r2,@r1,r0
	ld	savesp,r15
	ldl	rr0,#%00000000
	ldl	_bsbase,rr0
	push	@r15,#%0000
	ld	r7,r15
	ldk	r6,#0
	call	_main
	inc	r15,#2
	ld	r0,#%C000			// back to the boot program
	ldctl	fcw,r0
	iret

// back from _stop
__ret::
	ld	r15,savesp
	ld	r0,#%C000
	ldctl	fcw,r0
	iret

_otirb::
	otirb	@r7,@r6,r5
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

// printf(format, ...): the arguments onto the stack for printfv
_printf::
	ex	r2,@r15
	push	@r15,r3
	push	@r15,r4
	push	@r15,r5
	push	@r15,r6
	ld	r6,r15
	push	@r15,r2
	call	_printfv
	ld	r2,@r15
	inc	r15,#12
	jp	@r2

// get_sysconf(): the switches into syscon
_get_sysconf::
	in	r7,SWITCH
	ld	_syscon,r7
	ret
