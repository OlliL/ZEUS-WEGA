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
  $SEGMENTED
  ld r5,|ext+%FF|
  ld r5,|ext+%100|
  ld r5,|ext+300|
  ld r5,|ext+%10000|
  ld r5,|ext-1|
  ldl rr4,|ext+%100|
  ret
END tproc
END t
