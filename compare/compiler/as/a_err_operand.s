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
  ld r5,#
  ld r5,
  ld r5
  ld r5,@
  ld r5,@r0
  ld ,r5
  ld r5,r6,r7
  ld r5,#1,
  ld r5,(r3)
  ld r5,arr(r0)
  ld r5,r3(#2)
  ld r5,r3(r4)
  ld r5,rr3
  ldl rr3,rr4
  ld r16,r5
  ld r5,#K K
  ret
END tproc
END t
