tmod module
$nonsegmented
constant
  K := 0
  ACC := r5
  K3 := 8
type
  RC record [a1 byte a2 word a3 array [4 long]]
external
  ew word
  xs procedure
  el label
global
  w word
  b byte := %12345678
  lg long
  x array [* byte] := 'abc%R'
internal
  t array [8 word] := exitw 2 lab]
  rec RC := [1 2 []]
  gr array [3 4 byte]
$section dat
  more array [5 byte]
  mw long := (- 0-1 < + 255)
$rel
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
  sda r9,r5
  jpr mi,fwd
  lp1: do
  di vi,nvi
  fldctl fflags,r3
  if rr14
case @r6 #(SIZEOF w >= LNOT 'ab') @r13 then
  push @r9,#(8 > (- 1 SHL 7))
else
  ld r8,$+4(r2)
  cpdr @r9,@r15,r3,nov
fi
if ugt then exit fi
od
  $1: nop
  fwd: ret
  end main
end tmod
