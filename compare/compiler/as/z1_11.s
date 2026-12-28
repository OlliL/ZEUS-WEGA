tmod module
constant
  K := 0
  ACC := r5
  K3 := ((255 <= (16 < %(8)17)) * (- 'ab' = - %(8)17))
type
  RC record [a1 byte a2 word a3 array [4 long]]
external
  ew word
  xs procedure
  el label
global
  w word := %(8)17
  b byte
  lg long := 0-1
  x array [* byte] := 'abc%R'
internal
  t array [8 word] := [1 ? 3]
  rec RC := [1 2 [3 4]]
  gr array [3 4 byte]
$abs %100
  more array [3 byte]
  mw long := LNOT 'ab'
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
  bitb @r8,#8
  $1: nop
  if nc then
  sdab rl2,r7
  ldctlb flags,rl3
else
fi
  sub r15,$(r7)
  flds f3,@r9
  ld r5,rec.a2(r13)
  sda r3,r5
  fwd: ret
  end main
end tmod
