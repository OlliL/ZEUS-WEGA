t MODULE
GLOBAL
pp1 PROCEDURE
ENTRY
  nop
$DATA
$SECTION ds_b
  dv WORD
$SDEFAULT
  dw WORD := 2
$CODE
  ld r5,dv
  ret
END pp1
END t
