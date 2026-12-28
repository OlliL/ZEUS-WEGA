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
  ld r5,#(3+4
  ld r5,arr(r3
  ld r5,#((1)
  ld r5,#)
  ld r5,arr[1
  ld r5,arr[
  ld r5,#arr[]
  ld r5,rec.
  ld r5,rec.zz
  ld r5,wv[1]
  ld r5,arr[1 2]
  ld r5,arr2[1]
  ld r5,arr2[1 2 3]
  ld r5,rec[1]
  ld r5,arr.a
  ret
END tproc
END t
