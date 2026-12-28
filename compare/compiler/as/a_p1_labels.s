t MODULE
CONSTANT
  K := 7
  KN := -3
TYPE
  REC RECORD [a b BYTE w WORD l LONG]
EXTERNAL
  xdat WORD
GLOBAL
  other WORD
CONSTANT
  l00 := dB - dA
  l01 := dA - dB
  l02 := dZ - dA
  l03 := dA + 2
  l04 := dB - 2
  l05 := dA - xdat
  l06 := xdat - dA
  l07 := xdat - xdat
  l08 := dA + dB
  l09 := dA * 2
  l10 := dA - other
  l11 := other - dA
  l12 := dZ - dB + 1
  l13 := (dB - dA) * 3
  l14 := dA = dA
  l15 := dA < dB
  l16 := SIZEOF dB - 2
GLOBAL
  dA WORD
  dB ARRAY [3 WORD]
GLOBAL
tproc PROCEDURE
ENTRY
back:
  ldl rr4,#l00
  ldl rr4,#l01
  ldl rr4,#l02
  ldl rr4,#l03
  ldl rr4,#l04
  ldl rr4,#l05
  ldl rr4,#l06
  ldl rr4,#l07
  ldl rr4,#l08
  ldl rr4,#l09
  ldl rr4,#l10
  ldl rr4,#l11
  ldl rr4,#l12
  ldl rr4,#l13
  ldl rr4,#l14
  ldl rr4,#l15
  ldl rr4,#l16
  ld r5,l00
  ld r5,l01
  ld r5,l02
  ld r5,l03
  ld r5,l04
  ld r5,l05
  ld r5,l06
  ld r5,l07
  ld r5,l08
  ld r5,l09
  ld r5,l10
  ld r5,l11
  ld r5,l12
  ld r5,l13
  ld r5,l14
  ld r5,l15
  ld r5,l16
fwd:
  ret
END tproc
GLOBAL
  dZ WORD
END t
