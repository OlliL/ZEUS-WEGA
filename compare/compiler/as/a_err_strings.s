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
  ld r5,#'%q'
  ld r5,#'%G1'
  ld r5,#'%(300)'
  ld r5,#'abc
  ld r5,#''
  ld r5,#'%%%'
  ld r5,#'%R%L%T%P%Q%%'
  ld r5,#'%41'
  ld r5,#'ABC'
  ret
END tproc
END t
