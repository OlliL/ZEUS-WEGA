t MODULE
GLOBAL
pp1 PROCEDURE
ENTRY
  jpr l2
$ABS %1000
l1: nop
  jpr l1
l2: nop
$REL
  ret
END pp1
CONSTANT
  c1 := l1
  c2 := l2 - l1
  c3 := l2 + 4
GLOBAL
  da ARRAY [l2 - l1 BYTE]
  db WORD := l2
$ABS %2000
  dx WORD
$REL
CONSTANT
  c4 := dx
  c5 := dx - l1
GLOBAL
pp2 PROCEDURE
ENTRY
  ldl rr4,#c1
  ldl rr4,#c2
  ldl rr4,#c3
  ldl rr4,#c4
  ldl rr4,#c5
  ld r5,#SIZEOF da
  ret
END pp2
END t
