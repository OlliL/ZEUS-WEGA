abs1 := 5
	.code
L1:
	.line 5
	jpr eq,L1
	callr eq,L1
	jpr L1
	callr L1
	add r1,r2
	ld r1,L1(r2)
	ld r1,r2(#5)
	ld r1,rr2(#5)
	ld r1,r2(r3)
	ld r1,rr2(r3)
	ld r1,#5
	ld r1,@r2
	.extern a1,a2
	.comm 4,b1,b2
	.blkb 5
	.blkw 5
	.blkl 5
	.stabn 1,2,3,"ab"
	.stabn 1,2,3,L1
	.stabr 1,2,"ab"
	.stabp 1,2,3,4,"ab"
	.stabl 5
	.stabl 5,L1
	.byte 1,2
	.byte (3)1,2
	.byte "abc",(2)"de"
	.byte "a%41b%0ac","\b\f\n\r\t\0\\\101"
	.word 1,2
	.word (3)1,L1
	.word (2)ext
	.addr L1,ext
	.addr (3)L1,5
	.addr 5
	.long 1,2
	.long (3)1,L1
	.long 1.5,(2)2.5
gg:=5
gg::=5
ll:
ll::
	.=.+5
	.=5
	.=L1+4
	ld r1,|L1|
	ld r1,|L1+2|
	ld r1,^S L1
	ld r1,^O L1
	ld r1,^S(L1+2)
	ld r1,#^S L1
	ld r1,#^O L1
	ld r1,#^C 5
	ld r1,#1+2
	ld r1,#1-2
	ld r1,#4^<2
	ld r1,#400^>2
	ld r1,#5^&3
	ld r1,#5^|3
	ld r1,#5^X3
	ld r1,#5*3
	ld r1,#15/3
	ld r1,#-5
	ld r1,#+5
	ld r1,<<2>>%100
	ld r1,#(1+2)*3
	ld r1,#ext
	ld r1,#ext+2
	ld r1,#2+ext
	ld r1,#ext-2
	ld r1,#ext-ext
	ld r1,#L1-L1
	ld r1,#L1+L1
	ld r1,#2-ext
	ld r1,#ext*2
	ld r1,#2/0
	ld r1,#ext/2
	ld r1,#1.5+2
	ld r1,#1.5*2.5
	ldl rr2,#1.5
	ldl rr2,#-1.5
	ldl rr2,#%12345678
	ldl rr2,#%7fffffff+%7fffffff
	ldl rr2,#1^<31
	ldl rr2,#1^<32
	ldl rr2,#1^>32
	ldl rr2,#%80000000^>4
	ld r1,#ext^<2
	ld r1,#ext^&2
	ld r1,#^Cext
	ld r1,#-ext
	ld r1,"ab"
	ld r1,#'a'
	ldb rh1,#'%41'
	ldb rh1,#'\n'
	ld r1,rr0(#5)
	ld r1,r0(#5)
	ld r1,r0(r0)
	ld r1,rr0(r0)
	ld r1,L1(r0)
	ld r1,@r0
	ld r1,@rr0
	.even
	.odd
	.code
	.data
	.psec
	.csec
