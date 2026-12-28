k := 5
	.word ^C 0, ^c k, ^C (k + 8), ^C (^C 4), ^C (-0), 2 + ^C 2
	.long ^C 1, ^C %0
	ld r2,#^C 5
later := %1234
	and r3,#^C k
	ld r--1,#^C (later - later2)
	ld r-1,#^C (later - later65535)
later2 := 8

