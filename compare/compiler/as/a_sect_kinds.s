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
$SECTION gd_p
  gv WORD := 3
$SECTION gb_b
  gb WORD
GLOBAL
tproc PROCEDURE
ENTRY
  $SECTION sx_p
  ld r5,#1
  wval 2
  $SECTION sy_P
  ld r5,#1
  wval 2
  $SECTION sz_b
  ld r5,#1
  wval 2
  $SECTION sw_B
  ld r5,#1
  wval 2
  $SECTION s_x
  ld r5,#1
  wval 2
  $SECTION _p
  ld r5,#1
  wval 2
  $SECTION _b
  ld r5,#1
  wval 2
  $SECTION p_
  ld r5,#1
  wval 2
  $SECTION sp
  ld r5,#1
  wval 2
  $SECTION sec_pp
  ld r5,#1
  wval 2
  $SECTION long_section_name_p
  ld r5,#1
  wval 2
  ret
END tproc
END t
