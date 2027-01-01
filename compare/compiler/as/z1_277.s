tmod module
$segmented
constant
  K := 0
  ACC := r5
  K3 := K
type
  RC record [a1 byte a2 word a3 array [4 long]]
external
  ew word
  xs xs procedure
  el label
global
  w word
  b byte := ((SIZEOF w + 'ab') LXOR (4 >= - 255))
  lg long := (+ 256 * 8)
  x array [* byte] := [1 2 3]
internal
  t array [8 word] := [1 ? 3]
  rec RC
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
  rl r0,#2
  sub r10,ew(r9)
  lp1: do
  ldb @rr6,rl0
if nz then repeat fi
od
  dec r12,#16
  if r9
case #- 4 then
  tset r3
  extsb r3
fi
  $: nop
  fldtl rr4,f2
  ldb rl1,#2
  ldb rh2,rl4
  sub r10,#16
  callr xs
  fwd: ret
  end main
end tmod
