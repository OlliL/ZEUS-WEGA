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
  $SECTION s00
  nop
  $SECTION s01
  nop
  $SECTION s02
  nop
  $SECTION s03
  nop
  $SECTION s04
  nop
  $SECTION s05
  nop
  $SECTION s06
  nop
  $SECTION s07
  nop
  $SECTION s08
  nop
  $SECTION s09
  nop
  $SECTION s10
  nop
  $SECTION s11
  nop
  $SECTION s12
  nop
  $SECTION s13
  nop
  $SECTION s14
  nop
  $SECTION s15
  nop
  ret
END tproc
END t
