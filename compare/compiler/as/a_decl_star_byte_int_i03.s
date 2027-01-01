t MODULE
CONSTANT
  K := 7
  KC := 'A'
  KN := -3
TYPE
  TW WORD
  TB BYTE
  REC RECORD [a b BYTE w WORD l LONG]
  ARR ARRAY [4 WORD]
GLOBAL
  other WORD
  glab LABEL
INTERNAL
  var1 ARRAY [* BYTE] := ''
GLOBAL
tproc PROCEDURE
ENTRY
glab:
  ldb rl5,var1[1]
  ret
END tproc
END t
