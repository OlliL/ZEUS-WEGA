t MODULE
GLOBAL
pp1 PROCEDURE
ENTRY
  ld r5,dv
$DATA
  dv WORD := 1
  da ARRAY [3 BYTE] := [1 2 3]
$CODE
  ld r5,da[1]
$DATA
$DATA
  dw WORD
$CODE
  ret
END pp1
END t
