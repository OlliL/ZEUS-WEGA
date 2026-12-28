tmod module
$nonsegmented
constant
  K := 1
  ACC := r5
  K3 := (((65536 < 8) / LNOT K) - (K SHL LNOT 256))
type
  RC record [a1 byte a2 word a3 array [4 long]]
external
  ew word
  xs procedure
  el label
global
  w word
  b byte := 1
  lg long := (65535 < ((SIZEOF t + %(8)17) >= (4 SHR %7FFF)))
  x array [* byte] := [1 2 3]
internal
  t array [8 word] := [1 ? 3]
  rec RC
  gr array [3 4 byte]
$section dat
  more array [5 byte]
  mw long := (+ SIZEOF t = - %(2)1011)
$sdefault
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
  if nc then
  ldb rh3,@r15
fi
  sub r0,#b
  lp1: do
  slab rh0,#1
if nz then exit fi
od
  cpl rr8,lab+2
  bit fwd,r1
  $1: nop
  jp ult,lab
  push @r11,ew - 4
  ex r4,@r3
  lp2: do
if lt then exit from lp2 fi
od
  sll r15,#8
  $if nodef
nop
$fi
  fwd: ret
  end main
end tmod
