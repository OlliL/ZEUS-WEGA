t MODULE
CONSTANT
  K := 7
  KC := 'A'
  KN := -3
TYPE
  TW WORD
  TB BYTE
  REC RECORD [a b BYTE w WORD l LONGult
  ARR ARRAY [4 WORD]
GLOBAL
  other WORD
  glab LABEL
GLOBAL
tproc PROCEDURE
LOCAL
  var1 RECORD [ b BYTE w WORD l LONG] := [? ? 3 ?]
ENTRY
glab:
  ld r5,var1.w
  ret
END tproc
END t
