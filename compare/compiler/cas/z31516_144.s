/* Operand forms of jpr and callr that give an object: a label before and after the instruction, with a condition code, with an
 * offset (label+n, label-n), a register in indirect mode, a constant, the location counter, a symbol that is defined later or never
 * (extern), an equate, a global label, a label in the data and the bss section. What jpr turns into jp or jr (or leaves to the
 * second pass) depends on the kind of operand.
 */
	.code
La:
	jpr	La
	jpr	ne,Lb
	jpr	La+256
	jpr	Lb+6
	jpr	Lb-2
	jpr	@r5
	jpr	equ3
	jpr	100
	jpr	.
	jpr	.+10
	jpr	undef1
	jpr	z,undef2+4
	callr	La
	callr	.
	callr	Lb
	callr	La+2
	callr	undef1
	callr	Lb
	callr	@r5
Lb:
	jpr	Lb
equ1 := La
equ2 := Lb+4
	jr ~a
equ3 := 100
	jpr	equ1
	.bss
	jpr	eq,@r5
	callr	equ1
	callr	equ2
undef2:
	jpr	Lg
	.data
	.data
Ldat:
	.word	1
	.code
	jpr	Ldat
	callr	Ldat
	jpr	equ2
Lz:
	.blkw	0
	.code
	.code
	jpr	Lz
	callr	Lz
	jr ~a

	jpr	La
	callr	Lb
undef1:
Lg::



