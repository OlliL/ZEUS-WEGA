t MODULE
$SECTION d1
GLOBAL
  a WORD := 1
$ABS %200
  b WORD := 2
$REL
$SDEFAULT
  c WORD := 3
$IF 0 $THEN
  d WORD
$ELSE
  e WORD
$FI
$EVEN
  f BYTE
$LISTOFF
  g BYTE
$LISTON
  h WORD
tproc PROCEDURE
ENTRY
  ld r5,a
  ld r5,b
  ld r5,e
  ret
END tproc
END t
