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
  ld r5,|ext
  ld r5,|ext+2
  ld r5,|ext(r3)
  ld r5,#|ext
  ld r5,|ext|(r3)
  ld r5,<<3 5
  ld r5,<<3>5
  ld r5,<<3>>5
  ret
END tproc
END t
