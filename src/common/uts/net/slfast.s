! slfast.s: the short way of a received character of a SLIP line (increment 410), PLZ/ASM.

  A character goes from the interrupt straight into the packet, without event.s, siorint and slinput. What is not a character
  inside a packet (its end, too long, a wrong escape, a program that is traced) goes the usual way: siorint finds the character,
  fetched already, in slrgot.

  The vector of the receiver points to _slrint, not to SIORINT; _siorin1 (the event.o of the network) is the usual way.
  slfast() in ttynet.c fills the tables. What comes while slinput is at work waits: on ZEUS in the queue of the serial driver,
  on WEGA in slq, which slkinput (ttynet.c) empties. !

slfast_s module

$segmented

constant
	WEGA	:= 0			! the Makefile makes it 1 for WEGA !

	sp	:= r15

! struct slfast (ttynet.c) !
	SF_SC	:= 0			! long: the end of struct sl_softc, from sc_flags on !
	SF_CTL	:= 4			! word: port of the state !
	SF_DATA	:= 6			! word: port of the character !
	SF_RETI	:= 8			! word: port of channel A, where the end of the interrupt is told !
	SF_TP	:= 10			! long: the terminal !

! struct sl_softc (if_sl.c), from sc_flags on !
	SC_FLAGS := 0			! word: 1, the character before was an escape; there is no other flag !
	SC_ILEN	:= 2			! word: characters in the packet !
	SC_MP	:= 8			! long: where the next one goes !

	FASTMAX	:= 880			! so many fit, whatever head stands before them (if_sl.c: SLMTU, SLHEAD, CLBYTES) !
	NSLQ	:= 64			! as in ttynet.c !

! the characters of SLIP !
	FEND	:= %C0			! end of the packet !
	FESC	:= %DB			! escape !
	TFEND	:= %DC			! after an escape: FEND !
	TFESC	:= %DD			! after an escape: FESC !

! SIO !
	RXRDY	:= 0			! bit of the state: a character is there !
	RETINT	:= %38			! command: the interrupt is done !

! on the stack after the registers are saved !
	S_REGS	:= 16			! r0 to r7 !
	S_VEC	:= S_REGS		! the vector !
	S_FCW	:= S_REGS + 2		! the status of the program !

external
	_stkseg		procedure
	_siorin1	procedure
	_slfastv	array [32 long]	! struct slfast *, by the vector / 8 !
	_slrgot		word
$IF WEGA $THEN
	_rint		procedure
	_slfast8	array [4 long]	! struct slfast *, the lines of the 8 bit board !
	_slbusy		word		! slinput is at work !
	_slq		array [256 word]	! NSLQ times: the terminal (long), the character, a free word !
	_slqin		word
	_slqout		word
$ELSE
	_sio_inproc	word		! sio_procin is at work !
	_ovrflag	long		! the next character has to carry an error !
	_brkpend	long
$FI

global

! the interrupt of the receiver !

_slrint procedure
  entry
	dec	sp, #S_REGS
	ldm	@rr14, r0, #8
	ld	r1, |_stkseg + S_VEC|(sp)	! 8 for each channel !
	and	r1, #%00F8
	srl	r1, #1
	ldl	rr2, _slfastv(r1)		! rr2: struct slfast of this line !
	testl	rr2
	jr	z, slow
	bit	|_stkseg + S_FCW|(sp), #0	! the program is traced !
	jr	nz, slow
$IF WEGA $THEN
$ELSE
	test	_sio_inproc			! the character has to wait behind the others !
	jr	nz, slow
	testl	_ovrflag
	jr	nz, slow
	testl	_brkpend
	jr	nz, slow
$FI
	ld	r1, rr2(#SF_CTL)
	inb	rl0, @r1
	bitb	rl0, #RXRDY
	if nz then
		ld	r1, rr2(#SF_DATA)
		inb	rl0, @r1
		calr	slchar
		jr	z, special
	fi
	ld	r1, rr2(#SF_RETI)
	ldb	rl0, #RETINT
	outb	@r1, rl0
	ldm	r0, @rr14, #8
	inc	sp, #S_REGS
	iret

special:
	ldb	rh0, #1				! slrgot: the character + %100 !
	ld	_slrgot, r0
slow:
	ldm	r0, @rr14, #8
	inc	sp, #S_REGS
	jp	_siorin1
end _slrint

$IF WEGA $THEN

! slrin8(d, c): in place of rint for the lines of the 8 bit board, called by _kint (koppel.s), which has the character already.
  In: r7 the line, rl6 the character !

_slrin8 procedure
  entry
	ld	r1, r7
	sll	r1, #2
	ldl	rr2, _slfast8(r1)
	testl	rr2
	jp	z, _rint
	ldb	rl0, rl6
	pushl	@rr14, rr6
	calr	slchar
	popl	rr6, @rr14
	ret	nz
	jp	_rint
end _slrin8

$FI

internal

! slchar: a character into the packet.
  In:  rr2 struct slfast of the line, rl0 the character
  Out: Z: not done, the character is one for slinput and still in rl0
  rr2 stays; r1 and r4 to r7 are used !

slchar procedure
  entry
$IF WEGA $THEN
	test	_slbusy
	jr	nz, keep
$FI
	ldl	rr4, @rr2			! SF_SC !
	test	@rr4				! SC_FLAGS !
	jr	nz, escaped
	cpb	rl0, #FEND
	ret	z
	cpb	rl0, #FESC
	jr	z, escape
	ld	r1, rr4(#SC_ILEN)
	cp	r1, #FASTMAX
	jr	nc, not_done
store:
	inc	r1, #1
	ld	rr4(#SC_ILEN), r1
	ldl	rr6, rr4(#SC_MP)
	ldb	@rr6, rl0
	inc	r7, #1
	ldl	rr4(#SC_MP), rr6
	resflg	z
	ret

escape:
	ld	@rr4, #1
	resflg	z
	ret

escaped:
	ld	r1, rr4(#SC_ILEN)
	cp	r1, #FASTMAX
	jr	nc, not_done
	if rl0
	case #TFEND then
		ldb	rl0, #FEND
	case #TFESC then
		ldb	rl0, #FESC
	else
		jr	not_done
	fi
	clr	@rr4
	jr	store

not_done:
	setflg	z
	ret

$IF WEGA $THEN
keep:						! into slq; when it is full the character is lost !
	ld	r4, _slqin
	ld	r1, r4
	inc	r1, #1
	and	r1, #NSLQ - 1
	cp	r1, _slqout
	if nz then
		ld	_slqin, r1
		sll	r4, #3
		ldl	rr6, rr2(#SF_TP)
		ldl	_slq(r4), rr6
		clrb	rh0
		ld	_slq + 4(r4), r0
	fi
	resflg	z
	ret
$FI
end slchar

end slfast_s
