t MODULE
CONSTANT
  K := 7
  KN := -3
TYPE
  REC RECORD [a b BYTE w WORD l LONG]
EXTERNAL
  xdat WORD
GLOBAL
  other WORD
CONSTANT
  c000 := 0
GLOBAL
  dA WORD
  dB ARRAY [3 WORD]
GLOBAL
tproc PROCEDURE
ENTRY
back:
  $IF 0 $THEN
  nop
  $ELSE
  ld r0,r0
  $FI
  $IF 1 $THEN
  nop
  $ELSE
  ld r0,r0
  $FI
  $IF 5 $THEN
  nop
  $ELSE
  ld r0,r0
  $FI
  $IF -5 $THEN
  nop
  $ELSE
  ld r0,r0
  $FI
  $IF %7F $THEN
  nop
  $ELSE
  ld r0,r0
  $FI
  $IF %FF $THEN
  nop
  $ELSE
  ld r0,r0
  $FI
  $IF %7FFF $THEN
  nop
  $ELSE
  ld r0,r0
  $FI
  $IF %FFFF $THEN
  nop
  $ELSE
  ld r0,r0
  $FI
  $IF %8000 $THEN
  nop
  $ELSE
  ld r0,r0
  $FI
  $IF %12345678 $THEN
  nop
  $ELSE
  ld r0,r0
  $FI
  $IF %FFFFFFFF $THEN
  nop
  $ELSE
  ld r0,r0
  $FI
  $IF 'A' $THEN
  nop
  $ELSE
  ld r0,r0
  $FI
  $IF 'AB' $THEN
  nop
  $ELSE
  ld r0,r0
  $FI
  $IF K $THEN
  nop
  $ELSE
  ld r0,r0
  $FI
  $IF KN $THEN
  nop
  $ELSE
  ld r0,r0
  $FI
  $IF SIZEOF REC $THEN
  nop
  $ELSE
  ld r0,r0
  $FI
  $IF xdat $THEN
  nop
  $ELSE
  ld r0,r0
  $FI
  $IF other $THEN
  nop
  $ELSE
  ld r0,r0
  $FI
  $IF 33 $THEN
  nop
  $ELSE
  ld r0,r0
  $FI
  $IF 16 $THEN
  nop
  $ELSE
  ld r0,r0
  $FI
  $IF 32 $THEN
  nop
  $ELSE
  ld r0,r0
  $FI
  $IF dA $THEN
  nop
  $ELSE
  ld r0,r0
  $FI
  $IF dB $THEN
  nop
  $ELSE
  ld r0,r0
  $FI
  $IF dZ $THEN
  nop
  $ELSE
  ld r0,r0
  $FI
  $IF SIZEOF dB $THEN
  nop
  $ELSE
  ld r0,r0
  $FI
  $IF 1 + 1 $THEN
  nop
  $ELSE
  ld r0,r0
  $FI
  $IF c000 $THEN
  nop
  $ELSE
  ld r0,r0
  $FI
fwd:
  ret
END tproc
GLOBAL
  dZ WORD
END t
