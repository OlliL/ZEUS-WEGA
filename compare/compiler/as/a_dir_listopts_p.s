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
  $LISTON $TTY
  ld r5,#1
  ldl rr4,#%12345678
  ld r99,#1
  lval %12345678
  bval 1
  wval 2
  nop
  $LISTOFF $TTY
  ld r5,#1
  ldl rr4,#%12345678
  ld r99,#1
  lval %12345678
  bval 1
  wval 2
  nop
  $LISTON $BEX
  ld r5,#1
  ldl rr4,#%12345678
  ld r99,#1
  lval %12345678
  bval 1
  wval 2
  nop
  $LISTOFF $BEX
  ld r5,#1
  ldl rr4,#%12345678
  ld r99,#1
  lval %12345678
  bval 1
  wval 2
  nop
  $LISTON $TTY $BEX
  ld r5,#1
  ldl rr4,#%12345678
  ld r99,#1
  lval %12345678
  bval 1
  wval 2
  nop
  $LISTOFF $BEX $TTY
  ld r5,#1
  ldl rr4,#%12345678
  ld r99,#1
  lval %12345678
  bval 1
  wval 2
  nop
  $LISTON
  ld r5,#1
  ldl rr4,#%12345678
  ld r99,#1
  lval %12345678
  bval 1
  wval 2
  nop
  $LISTOFF
  ld r5,#1
  ldl rr4,#%12345678
  ld r99,#1
  lval %12345678
  bval 1
  wval 2
  nop
  $LISTON $TTY $TTY
  ld r5,#1
  ldl rr4,#%12345678
  ld r99,#1
  lval %12345678
  bval 1
  wval 2
  nop
  $LISTON 5
  ld r5,#1
  ldl rr4,#%12345678
  ld r99,#1
  lval %12345678
  bval 1
  wval 2
  nop
  $LISTOFF $PAGE
  ld r5,#1
  ldl rr4,#%12345678
  ld r99,#1
  lval %12345678
  bval 1
  wval 2
  nop
  $TTY
  ld r5,#1
  ldl rr4,#%12345678
  ld r99,#1
  lval %12345678
  bval 1
  wval 2
  nop
  $BEX
  ld r5,#1
  ldl rr4,#%12345678
  ld r99,#1
  lval %12345678
  bval 1
  wval 2
  nop
  ret
END tproc
END t
