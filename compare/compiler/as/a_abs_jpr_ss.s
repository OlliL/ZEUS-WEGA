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
$ABS %2000
  ab ARRAY [4 WORD]
$REL
$SECTION sd
  sv ARRAY [3 REC]
GLOBAL
tproc PROCEDURE
ENTRY
  $SEGMENTED
  jpr fw1
  ld r5,#1
  fw1: nop
  $ABS %1000
  jpr fw2
  ld r5,#2
  fw2: ld r5,arr[2]
  ld r5,rec.w
  ld r5,ab[1]
  ld r5,ab.w
  ld r5,#ab[1]
  lda r5,rec.w
  jpr fw1
  $REL
  jpr fw3
  ld r5,ab[3]
  fw3: nop
  ld r5,sv[1].w
  ld r5,|sv[2].w|
  ret
END tproc
END t
