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
  ld r5,ext[1]
  ld r5,ext.a
  ld r5,#SIZEOF ext
  jp wv
  call arr
  jr ext
  djnz r3,ext
  calr wv
  ldr r5,ext
  callr wv
  ret
END tproc
END t
