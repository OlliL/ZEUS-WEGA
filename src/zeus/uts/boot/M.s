// M.s: the start of the boot program (ZEUS 3.21) and its functions for ports, MMUs and segments. Nonsegmented; it is loaded into
// segment 0, finds the end of the memory and moves itself into the last 64k, as segment 63.
// Written from the program; the names of the C functions are those of its other modules, the rest is guessed.

STACK_MMU	:= %00F6;
DATA_MMU	:= %00FA;
CODE_MMU	:= %00FC;
MYSEG	:= %003F;		// this program
SRCSEG	:= %003E;		// the window to the memory it loads into
STACK	:= %F800;
SWITCH	:= %FFC1;		// the switches and the control register of the CPU board

.extern _main
.extern _printfv
.extern _psa
.extern _edata
.extern _end

.data
.byte	"@[$]M.s		Rev : 4.5	08/23/84 12:41:48"
.even
_codemmu::
	.word	CODE_MMU
_datammu::
	.word	DATA_MMU
_stakmmu::
	.word	STACK_MMU
_myseg::
	.word	MYSEG
_srcseg::
	.word	SRCSEG
_hisseg::
	.word	0
_currclk::
	.word	0
swreg:
	.word	0
_cputype::				// 1: an HPCPU
	.byte	0
hpcpu2:
	.byte	0
psarg1:
	.word	0
_manboot::				// 1: ask for the program
	.word	0
_fppon::
	.word	0
_physbase::
	.long	0
_isseg::
	.word	0
_entry::				// the second word is the first of ups: read before ups is written
	.word	0
ups:
	.word	0, 0, 0, 0
savesp:
	.word	0
tstin:
	.word	%C55C
tstout:
	.word	%C55C

.code
start:
	// the first boot program gives the switches of the CPU board in r7, two values for the program to load in r5 and r4
	ld	r0,#%4000
	ldctl	fcw,r0
	ld	r15,#STACK
	ld	swreg,r7
	bit	r7,#0
	jr	eq,nohpcpu
	incb	_cputype,#1
	bit	r7,#1
	jr	eq,nohpcpu
	ld	r0,#%1000
	ld	r1,#%0001
	lda	r2,hpcpu2
clear:					// the special ports 1, 3, ... %1FFF
	soutib	@r1,@r2,r0
	dec	r2,#1
	inc	r1,#2
	test	r0
	jr	ne,clear
	incb	hpcpu2,#1
nohpcpu:
	ld	psarg1,r5
	ld	_manboot,r4
	soutb	CODE_MMU+%1500,rl0
	soutb	DATA_MMU+%1500,rl0
	soutb	STACK_MMU+%1500,rl0
	ldk	r0,#0
	soutb	CODE_MMU+%2000,rl0
	soutb	DATA_MMU+%2000,rl0
	soutb	STACK_MMU+%2000,rl0
	push	@r15,#%FF00
	push	@r15,#%0000
	ldk	r7,#0
	ld	r6,r15
	calr	setmmus
	ldb	rl0,#%D1
	soutb	CODE_MMU,rl0
	inc	r0,#1
	soutb	DATA_MMU,rl0
	inc	r0,#1
	soutb	STACK_MMU,rl0
	ld	r0,#%000B
	testb	_cputype
	jr	eq,setscr
	testb	hpcpu2
	jr	eq,setscr
	or	r0,#%8000
setscr:
	out	SWITCH,r0
	ld	r10,#%03FE
size:					// find the end of the memory: write and read a word at every 256 bytes, from click %3FF
	inc	r10,#1
	ld	@r15,r10
	ld	r7,#SRCSEG
	ld	r6,r15
	calr	setmmus
	ld	r7,#SRCSEG
	ld	r6,#%0000
	ld	r5,#%0000
	lda	r4,tstin
	ld	r3,#%0002
	calr	_scopy
	ld	r7,#%0000
	lda	r6,tstout
	ld	r5,#SRCSEG
	ld	r4,#%0000
	ld	r3,#%0002
	calr	_scopy
	ld	r7,tstin
	ld	r6,tstout
	cp	r7,r6
	jr	eq,size
	sub	r10,#%0100			// this program goes into the last 64k: segment 63
	ldk	r0,#0
	ld	r1,r10
	slll	rr0,#8
	ldl	_physbase,rr0
	ld	@r15,r10
	ld	r7,#MYSEG
	ld	r6,r15
	calr	setmmus
	inc	r15,#4
	ld	r7,#MYSEG
	ldk	r6,#0
	ld	r5,r6
	ld	r4,r6
	lda	r3,_edata
	calr	_scopy
	lda	r0,_psa
	ldctl	psapoff,r0
	ld	r2,#MYSEG
	exb	rh2,rl2
	lda	r3,seg63
	ld	r0,#%C000
	ldctl	fcw,r0
	ld	r14,r2
	ldctl	psapseg,r2
	jp	@r2

seg63:
	ld	r0,#%4000
	ldctl	fcw,r0
	lda	r1,_edata			// clear the bss
	lda	r2,%0002(r1)
	lda	r0,_end
	sub	r0,r1
	resflg	c
	rrc	r0,#1
	clr	@r1
	dec	r0,#1
	ldir	@r2,@r1,r0
again:					// a program that ends comes back here through _ret
	ld	r0,#%0000
	ld	_currclk,r0
	ld	savesp,r15
	push	@r15,#%0000
	ld	r7,r15
	ldk	r6,#0
	call	_main
	inc	r15,#2
	xor	r0,r0
	ld	r1,r0
	ldl	rr2,_entry
	test	_isseg
	tcc	ne,r1
	rr	r1,#1
	or	r1,#%4000
	jr	c,segment
	ld	r2,#%0000
	exb	rh2,rl2
segment:
	ld	r4,#MYSEG
	exb	rh4,rl4
	lda	r5,ups				// the program status of the loaded program
	ldl	@r5,rr0
	ldl	%0004(r5),rr2
	push	@r15,#again
	push	@r15,r4
	push	@r15,#%4000
	push	@r15,#%0000
	ldl	rr8,rr4
	ld	r7,swreg
	ld	r5,psarg1
	ld	r4,_manboot
	ld	r3,_currclk
	ld	r2,_fppon
	ld	r0,#%C000
	ldctl	fcw,r0
	ldps	@r8

// back from _stop
__ret::
	ld	r15,savesp
	jr	again

// set segment r7 in the three MMUs: r6 the address of its descriptor
setmmus:
	ldl	rr8,rr6
	ld	r7,#CODE_MMU
	ld	r6,r9
	ld	r5,r8
	calr	_loadsd
	ld	r7,#DATA_MMU
	ld	r6,r9
	ld	r5,r8
	calr	_loadsd
	ld	r7,#STACK_MMU
	ld	r6,r9
	ld	r5,r8
	calr	_loadsd
	ret

// loadsd(mmu, segment, descriptor)
_loadsd::
	ldb	rh7,#%01
	dec	r15,#2
	ld	r1,r15
	ldb	@r1,rl6
	soutib	@r7,@r1,r0
	inc	r15,#2
	ldb	rh7,#%0B
	ldk	r2,#4
	sotirb	@r7,@r5,r2
	ret

// scopy(segment, offset, from segment, from offset, bytes)
_scopy::
	exb	rh7,rl7
	exb	rh5,rl5
	ex	r7,r6
	ex	r5,r4
	resflg	c
	rrc	r3,#1
	ldctl	r0,fcw
	ld	r1,#%C000
	ldctl	fcw,r1
	ldir	@r6,@r4,r3
	ldctl	fcw,r0
	ret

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
