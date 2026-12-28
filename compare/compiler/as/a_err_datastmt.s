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
  bval 1
  wval 2
  lval 3
GLOBAL
tproc PROCEDURE
ENTRY

  ret
END tproc
END t
