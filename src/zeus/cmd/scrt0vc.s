! the start-up file of volcopy: that of ../../common/lib/libc/seg/csu/scrt0.s with the copyright of 3.21 (the wval: COPR. 1981 ZILOG INC.)
  and its own time !

scrt0 module

$segmented

internal
foo		word
sccs		array [* byte] := '@[$]scrt0.s%09%09Rev : 3.21%0908/22/84 00:05:18%00'

external
_stkseg		procedure
_environ	long
__callex	procedure
_exit		procedure
_main		procedure

global

start procedure
	entry
		jr	l1
		wval	%434F
		wval	%5052
		wval	%2E20
		wval	%3139
		wval	%3831
		wval	%205A
		wval	%494C
		wval	%4F47
		wval	%2049
		wval	%4E43
		wval	%2E00
l1:
		dec	r15,#4
		ld	r7,|_stkseg+4|(r15)
		lda	rr4,|_stkseg+6|(r15)
		ldl	rr2,@rr4
		sub	r3,#2
		clr	@rr2
		add	r3,#2
		ld	r8,r7
		inc	r8,#1
		sla	r8,#2
		ldl	rr2,rr4
		add	r3,r8
		ldl	_environ,rr2
		ldl	rr8,|_stkseg|(r15)
		inc	r15,#4
		call	_main
		ld	r7,r2
		call	__callex
		sc	#1
end start
end scrt0
