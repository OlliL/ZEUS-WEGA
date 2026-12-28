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
  s1 ARRAY [3 BYTE] := 'abcdef'
  s2 ARRAY [3 WORD] := 'ab'
  s3 WORD := 'abc'
  s4 BYTE := 'ab'
  s5 ARRAY [2 REC] := 'ab'
  s6 LONG := 'abcde'
GLOBAL
tproc PROCEDURE
ENTRY

  ret
END tproc
END t
