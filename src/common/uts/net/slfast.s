! slfast.s: the short way of the characters of a SLIP line (increment 410), PLZ/ASM.

  Receiving: a character goes from the interrupt straight into the packet, without event.s, siorint and slinput. What is not a
  character inside a packet (its end, too long, a wrong escape, a program that is traced) goes the usual way: siorint finds the
  character, fetched already, in slrgot. What comes while slinput is at work waits: on ZEUS in the queue of the serial driver,
  on WEGA in slq, which slkinput (ttynet.c) empties.

  Sending: the interrupt takes the next character straight from the output queue. The last one of a cblock, the counts at which
  the C code has something to wake (0 and ttlowat) and every special state of the line go the usual way.

  The vectors of receiver and transmitter point to _slrint and _slxint, not to SIORINT and SIOXINT; _siorin1 and _sioxin1 (the
  event.o of the network) are the usual ways. slfast() in ttynet.c fills the tables. !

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

! struct tty (sys/tty.h) !
	T_OUTQ	:= 20			! int: characters in the output queue !
	T_OUTCF	:= 22			! long: its first cblock !
	T_OFLAG	:= 40			! word !
	T_CFLAG	:= 42			! word !
	T_STATE	:= 48			! word: the lower half of t_state !
	BUSY	:= %0020		! a character is on its way !
	SPECIAL	:= %E161		! TTXOFF, TTXON, TTIOW, TTSTOP, OASLP, BUSY, TIMEOUT !
	CBAUD	:= %000F

! struct cblock !
	C_FIRST	:= 4			! byte: index of the first character; the byte behind it: index behind the last !
	C_DATA	:= 6

	FASTMAX	:= 880			! so many fit, whatever head stands before them (if_sl.c: SLMTU, SLHEAD, CLBYTES) !
	NSLQ	:= 256			! as in ttynet.c !

! the characters of SLIP !
	FEND	:= %C0			! end of the packet !
	FESC	:= %DB			! escape !
	TFEND	:= %DC			! after an escape: FEND !
	TFESC	:= %DD			! after an escape: FESC !

! SIO !
	RXRDY	:= 0			! bit of the state: a character is there !
	RESTX	:= %28			! command: no interrupt of the transmitter pending !
	RETINT	:= %38			! command: the interrupt is done !

! on the stack after the registers are saved !
	S_REGS	:= 16			! r0 to r7 !
	S_VEC	:= S_REGS		! the vector !
	S_FCW	:= S_REGS + 2		! the status of the program !

external
	_stkseg		procedure
	_siorin1	procedure
	_sioxin1	procedure
	_ttlowat	array [16 word]	! by the speed !
	_slfastv	array [32 long]	! struct slfast *, by the vector / 8 !
	_slrgot		word
$IF WEGA $THEN
	_rint		procedure
	_xint		procedure
	_koutb		procedure
	_slfast8	array [4 long]	! struct slfast *, the lines of the 8 bit board !
	_slbusy		word		! slinput is at work !
	_slq		array [1024 word]	! NSLQ times: the terminal (long), the character, a free word !
	_slqin		word
	_slqout		word
	_slqlost	word		! characters lost because slq was full !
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

! the interrupt of the transmitter !

_slxint procedure
  entry
	dec	sp, #S_REGS
	ldm	@rr14, r0, #8
	ld	r1, |_stkseg + S_VEC|(sp)
	and	r1, #%00F8
	srl	r1, #1
	ldl	rr2, _slfastv(r1)
	testl	rr2
	jr	z, xslow
	bit	|_stkseg + S_FCW|(sp), #0
	jr	nz, xslow
	calr	slnext
	jr	z, xslow
	ldb	rh0, #RESTX
	ld	r1, rr2(#SF_CTL)
	outb	@r1, rh0
	ld	r1, rr2(#SF_DATA)
	outb	@r1, rl0
	ld	r1, rr2(#SF_RETI)
	ldb	rl0, #RETINT
	outb	@r1, rl0
	ldm	r0, @rr14, #8
	inc	sp, #S_REGS
	iret

xslow:
	ldm	r0, @rr14, #8
	inc	sp, #S_REGS
	jp	_sioxin1
end _slxint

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

! slxin8(d): in place of xint for the lines of the 8 bit board, called by _kint. In: r7 the line !

_slxin8 procedure
  entry
	ld	r1, r7
	sll	r1, #2
	ldl	rr2, _slfast8(r1)
	testl	rr2
	jp	z, _xint
	push	@rr14, r7
	calr	slnext
	pop	r7, @rr14
	jp	z, _xint
	ld	r7, rr2(#SF_DATA)
	ldb	rl6, rl0
	jp	_koutb				! to the other board !
end _slxin8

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
	else
		inc	_slqlost, #1
	fi
	resflg	z
	ret
$FI
end slchar

! slnext: the next character to be sent.
  In:  rr2 struct slfast of the line
  Out: rl0 the character; Z: none, it is one for the C code, nothing is changed
  rr2 stays; r0, r1 and r4 to r7 are used !

slnext procedure
  entry
	ldl	rr4, rr2(#SF_TP)
	ld	r1, rr4(#T_STATE)
	and	r1, #SPECIAL
	cp	r1, #BUSY
	jr	nz, usual
	ld	r1, rr4(#T_OFLAG)		! OPOST: a character may mean a delay !
	test	r1
	jr	nz, usual
	ld	r1, rr4(#T_OUTQ)
	test	r1
	ret	z
	dec	r1, #1
	ld	r6, rr4(#T_CFLAG)
	and	r6, #CBAUD
	sll	r6, #1
	cp	r1, _ttlowat(r6)		! netproc is to be woken !
	ret	z
	ldl	rr6, rr4(#T_OUTCF)
	ld	r0, rr6(#C_FIRST)		! rh0: c_first, rl0: c_last !
	incb	rh0, #1
	cpb	rh0, rl0			! the last one: the cblock becomes free !
	ret	z
	ld	rr4(#T_OUTQ), r1
	ldb	rr6(#C_FIRST), rh0
	decb	rh0, #1
	ldb	rl0, rh0
	clrb	rh0
	add	r7, r0
	ldb	rl0, rr6(#C_DATA)
	resflg	z
	ret
usual:
	setflg	z
	ret
end slnext

end slfast_s
