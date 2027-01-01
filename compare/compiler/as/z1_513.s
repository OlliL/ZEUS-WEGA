tmod module
constant
  K := 0
  ACC := r5
  K3 := LNOT 'a'
type
  RC record [a1 byte a2 word a3 array [4 long]]
external
  ew word
  xs procedure
  el label
global
  w word := ((SIZEOF w < ('a' / SIZEOF t)) / (+ 8 = SIZEOF t))
  b byte := 0
  lg long
  x array [* byte] := 'a' 'b%41'
internal
  t array [8 word] := [w 2 lab]
  rec RC
  gr array [3 4 byte]
$even
  more array [1 byte]
  mw long := %(8)17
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
  decb b,#1
  sbc r10,@r8
  flds f2,@r8
  sdl r5,r2
  sdll rr6,r5
  subb rl7,rl3
  jpr pl,lab
  ld r8,b
  ld @r7,r15
  sdal rr14,r2
  $1: nop
  $listoff $bex
  fwd: ret
  end main
end tmod
