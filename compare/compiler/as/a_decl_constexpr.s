t MODULE
CONSTANT
  A := 1
  B := A + 1
  C := B * B SHL 2
  D := C / 0
  E := %FFFF + 1
  F := 'AB'
GLOBAL
  var1 ARRAY [6 WORD] := [A B C D E F]
END t
