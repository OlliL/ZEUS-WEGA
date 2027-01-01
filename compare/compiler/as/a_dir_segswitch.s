t MODULE
CONSTANT
K := 7
EXTERNAL
ext WORD
GLOBAL
tproc PROCEDURE
ENTRY
	$SEGMENTED
	ld r5,ext
	call ext
	$NONSEGMENTED
	ld r5,ext
	call ext
END tproc
END t
