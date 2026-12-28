tmod module
constant
  K := 1
  ACC := r5
  K3 := - 17
type
  RC record [a1 byte a2 word a3 array [4 long]]
external
  ew word
  xs procedure
  el label
global
  w lab
  b byte := 65536
  lg long
  x array [* byte] := [1 2 3]
internal
  t array [8 word] := [1 ? 3]
  rec RC := [1 2 []]
  gr array [3 4 byte]
  sbr procedure
  entry
  $1: dec r2,#1
   jr nz,$1
   ret
  end sbr
global
  main procedure
  entry
  lab: nop
  jp mi,$+2
  jr ule,$1
  jp pe,$+2
  $1: nop
  ld r3(r1),#LNOT %12345678
  add r13,lg
  fwd: ret
  end main
end tmod
