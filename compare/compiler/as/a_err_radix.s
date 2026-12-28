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
  ld r5,#%(17)10
  ld r5,#%(2)102
  ld r5,#%(1)0
  ld r5,#%(0)0
  ld r5,#%(16)FF
  ld r5,#%(8)777
  ld r5,#%(36)Z
  ld r5,#%()1
  ld r5,#%(2
  ld r5,#%G
  ret
END tproc
END t
