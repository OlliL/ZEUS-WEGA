	.seg
	.extern ext
lab:	.word 1
	ld r2,lab
	ld r2,|lab|
	ld r2,ext + 4
	ld r2,|ext + 4|
	ld r2,<<3>>%1234
	ld r2,|<<3>>%12|
	ldl rr2,#lab
	ldl rr2,#ext + 4
	ldl rr2,#%80001234
	ld r2,#^S lab
	ld r2,#^O lab
	ld r2,#^O ext
	ld r2,#^O <<3>>%1234
	.long lab, ext, ext + 4, <<5>>%10
	.addr lab
	.addr ext
	.addr <<5>>%10
	jp ext
	call lab
	ld r2,lab(r3)
	ld r2,ext(r3)
	lda rr2,ext
