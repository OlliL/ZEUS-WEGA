t MODULE
EXTERNAL
ext PROCEDURE

  dat WORD := 5
GLOBAL
tproc PROCEDURE
ENTRY
	ld r5,#ä
	call ext
	ld r5,dat
	ret
END tproc
END t
