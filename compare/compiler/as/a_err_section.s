t MODULE
CONSTANT
  K := 7
TYPE
  REC RECORD [a b BYTE w WORD]
EXTERNAL
  ext WORD
GLOBAL
  wv WORD
  arr ARRAY [4 WORD]
  arr2 ARRAY [2 3 BYTE]
  rec REC
GLOBAL
tproc PROCEDURE
ENTRY
  $SECTION wv
  $SECTION ext
  $SECTION K
  $SECTION tproc
  $SECTION s1
  $ABS fwdl
  $IF fwdl $THEN
  $FI
  $IF ext $THEN
  $FI
  $IF wv $THEN
  $FI
  $REL ext
  fwdl:
  ret
END tproc
END t
