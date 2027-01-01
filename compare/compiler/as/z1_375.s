tmod module
$segmented
constant
  K := 5
  ACC := r5
  K3 := K
type
  RC record [a1 byte a2 word a3 array [4 long]]
external
  ew word
  xs procedure
  el label
global
  w word := 16
  b byte := + 'ab'
  lg long := 65535
  x array [* byte] := 'abc%R'
internal
  t array [8 word]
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
  local
    lw word := 3
    ll label
  entry
  lab: nop
  multl rq8,b
  clr w
  ldl rr12(r5),#+ %(2)1011
  sdlb rl3,r10
  $1: nop
  ldb rl5,#OFFSET x
  if eq then
  neg lg(r1)
  ldl rr10(r15),rr10
  nop
fi
  jpr nz,$+2
  djnz r6,lab
  jr ule,fwd
  jpr pl,$+2
  fwd: ret
  end main
end tmod
