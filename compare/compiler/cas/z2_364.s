foo::	nop
bar:	nop
	{
~a:	nop
	jr ~a
~c := 3
	ld r1,#~c
	{
~a:	nop
	jr ~a
	jr ~a
~b:	jr ~b
~b:	jr ~b
	}
~r := r5
	ld ~r,#1
	}
	{
~a:	jr ~a
	}
	nop

