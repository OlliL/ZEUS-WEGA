foo:	nop
foo:	nop
ld := 5
ld:	nop
r1 := 3
x := undef
foo := 3
foo ::= foo
ld ::= 4
y := foo + foo
	.extern foo
z := z
.=undef
.= foo
. = . - 100
