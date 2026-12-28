t MODULE
$CODE
$LISTON $TTY
  nop
$ABS %100
  nop
$REL
$EVEN
  bval 1
$EVEN
  nop
$IF 1 $THEN
  nop
$ELSE
  halt
$FI
$DATA
END t
