! zsysdep.s: how the floating point emulator reaches the memory of the user (ZEUS 3.21, usr/sys/fpe/fpe.o), increment 250.
  Written from the object, which is zsysdep.o and zall.o linked with ld -r. !

sysdep module

$segmented

external
	_copyin procedure
	_copyout procedure
	_fuiword procedure
	_fuword procedure
	_nsseg procedure

global

internal
sysdepwstr	array [* byte] := '@[$]sysdep.s%09%09Rev : 1.2%0905/27/84 12:14:10%00'
global
_fpe	word := %0001
stareg	word := %0000
staevnt	word := %0020
stafcw	word := %0022
stapcsg	word := %0024

freecpu procedure
  entry
	ret
end freecpu

needcpu procedure
  entry
	ret
L_0004:
	ld	r1, stafcw
	ld	r1, rr8(r1)
	ret
end needcpu

gettext procedure
  entry
	calr	L_0004
	bit	r1, #15
	jr	ne, L_002e
	bit	r1, #14
	jr	ne, L_002a
	push	@rr14, #%0000
	ldl	rr4, rr14
	call	_fuiword
	pop	r3, @rr14
	ret
L_002a:
	ldb	rl2, #%FF
	ret
L_002e:
	bit	r1, #14
	jr	ne, L_0042
	push	@rr14, #%0000
	ldl	rr4, rr14
	call	_fuword
	pop	r3, @rr14
	ret
L_0042:
	ldb	rl2, #%FF
	ret
end gettext

getmem procedure
  entry
	calr	L_0004
	bit	r1, #15
	jr	ne, L_0064
	bit	r1, #14
	jr	ne, L_0060
	call	_nsseg
	ld	r6, r2
L_0058:
	call	_copyin
	ret
L_0060:
	ldb	rl2, #%FF
	ret
L_0064:
	bit	r1, #14
	jr	ne, L_006a
	jr	L_0058
L_006a:
	ldb	rl2, #%FF
	ret
end getmem

putmem procedure
  entry
	calr	L_0004
	bit	r1, #15
	jr	ne, L_0094
	bit	r1, #14
	jr	ne, L_0090
	ex	r4, r6
	ex	r5, r7
	call	_nsseg
	ex	r4, r6
	ex	r5, r7
	ld	r4, r2
L_0088:
	call	_copyout
	ret
L_0090:
	ldb	rl2, #%FF
	ret
L_0094:
	bit	r1, #14
	jr	ne, L_009a
	jr	L_0088
L_009a:
	ldb	rl2, #%FF
	ret
end putmem


end sysdep
