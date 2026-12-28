t MODULE
CONSTANT
K := 7
EXTERNAL
ext WORD
GLOBAL
tproc PROCEDURE
ENTRY
	$IF 1 $THEN
	nop
	$ELSE
	inc r3
	$FI
	$IF 0 $THEN
	nop
	$ELSE
	inc r3
	$FI
	$IF K = 7 $THEN
	$IF K > 8 $THEN
	nop
	$FI
	$FI
	$IF 0 $THEN
	$IF 1 $THEN
	nop
	$ELSE
	nop
	$FI
	$FI
END tproc
END t
