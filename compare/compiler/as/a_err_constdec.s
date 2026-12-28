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
CONSTANT
  c1 := ext
  c2 := fwdl
  c3 WORD
  c4 :=
  c5 := wv
  K := 8
  c6 := c6 + 1
GLOBAL
tproc PROCEDURE
ENTRY

  ret
END tproc
END t
