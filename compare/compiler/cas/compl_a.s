k := 5
	.word ^C 1, ^c k, ^C (k + 1), ^C (^C 7), ^C (-1), 3 + ^C 4
	.long ^C 0, ^C %12345678
	ld r2,#^C 5
	and r3,#^C k
	ld r2,#^C (later - later2)
	.word ^C (later + later2)
	.long ^C (later - later2)
later := %1234
later2 := 9
