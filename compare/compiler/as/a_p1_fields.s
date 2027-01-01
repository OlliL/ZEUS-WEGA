t MODULE
TYPE
  TRR RECORD [fa BYTE fb WORD fc LONG fd ARRAY [3 WORD] fe BYTE]
  TRN RECORD [na BYTE nb TRR nc WORD]
GLOBAL
  rv TRR
  rn TRN
CONSTANT
  c1 := fb
  c2 := fc + 1
  c3 := fc - fb
  c4 := fe * 2
  c5 := nc - nb
  c6 := fd + SIZEOF TRR
GLOBAL
  af ARRAY [fc BYTE]
  ag ARRAY [fe - fa WORD]
pp1 PROCEDURE
LOCAL
  lr RECORD [ga BYTE gb LONG gc WORD]
ENTRY
  ldl rr4,#c1
  ldl rr4,#c2
  ldl rr4,#c3
  ldl rr4,#c4
  ldl rr4,#c5
  ldl rr4,#c6
  ld r5,#fc
  ld r5,#gb
  ld r5,#gc - ga
  ld r5,fb(r3)
  ld r5,rv(r3)
  ld r5,rv.fd[1]
  ld r5,#SIZEOF fc
  ld r5,#SIZEOF af
  ld r5,#SIZEOF ag
  ld r5,lr.gc
  ld r5,rn.nb.fc
  $IF fb $THEN
  nop
  $FI
  $IF fa $THEN
  nop
  $ELSE
  halt
  $FI
  ret
END pp1
END t
