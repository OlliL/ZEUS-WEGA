t MODULE
CONSTANT
K := 7
EXTERNAL
ext WORD
GLOBAL
tproc PROCEDURE
ENTRY
	bval 1
	bval %FF
	bval -1
	bval 256
	wval 1
	wval %FFFF
	wval -1
	wval %10000
	lval 1
	lval %FFFFFFFF
	lval -1
	bval K
	wval ext
	lval ext
	wval fwd
	lval :=
	bval ]
	fwd:
END tproc
END t
