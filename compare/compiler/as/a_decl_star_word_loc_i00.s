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
GLOBAL
tproc PROCEDURE
LOCAL
  var1 ARRAY [* WORD] := [1 2 3]
ENTRY
glab:
  ld r5,var1[1]
  ret
END tproc
END t
