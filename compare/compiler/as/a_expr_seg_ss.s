t MODULE
$SEGMENTED
CONSTANT
  K := 7
  KN := -3
TYPE
  REC RECORD [a b BYTE w WORD l LONG]
EXTERNAL
  xdat WORD
GLOBAL
  other WORD
GLOBAL
tproc PROCEDURE
ENTRY
back:
  ldl rr4,#SEG back
  ld r5,#OFFSET back
  ldb rl5,#SEG back
  ld r5,#SEG back
  ldl rr4,#back
  ld r5,back
  ld r5,<<5>>back
  ld r5,|back|
  ldl rr4,#SEG fwd
  ld r5,#OFFSET fwd
  ldb rl5,#SEG fwd
  ld r5,#SEG fwd
  ldl rr4,#fwd
  ld r5,fwd
  ld r5,<<5>>fwd
  ld r5,|fwd|
  ldl rr4,#SEG xdat
  ld r5,#OFFSET xdat
  ldb rl5,#SEG xdat
  ld r5,#SEG xdat
  ldl rr4,#xdat
  ld r5,xdat
  ld r5,<<5>>xdat
  ld r5,|xdat|
  ldl rr4,#SEG other
  ld r5,#OFFSET other
  ldb rl5,#SEG other
  ld r5,#SEG other
  ldl rr4,#other
  ld r5,other
  ld r5,<<5>>other
  ld r5,|other|
  ldl rr4,#SEG %12345678
  ld r5,#OFFSET %12345678
  ldb rl5,#SEG %12345678
  ld r5,#SEG %12345678
  ldl rr4,#%12345678
  ld r5,%12345678
  ld r5,<<5>>%12345678
  ld r5,|%12345678|
  ldl rr4,#SEG 5
  ld r5,#OFFSET 5
  ldb rl5,#SEG 5
  ld r5,#SEG 5
  ldl rr4,#5
  ld r5,5
  ld r5,<<5>>5
  ld r5,|5|
fwd:
  ret
END tproc
END t
