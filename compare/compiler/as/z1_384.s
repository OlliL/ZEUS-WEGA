tmod module
constant
  K := 1
  ACC := r5
  K3 := 'ab'
type
  RC record [a1 byte a2 word a3 array [4 long]]
external
  ew word
  xs procedure
  el label
global
  w word := 1
  b byte
  lg long
  x array [* byte] := 'abc%R'
internal
  t array [8 word] := [w 2 lab]
  rec RC := [1 2 [3 4]]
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
  ldb rh2,@r2
  lp1: do
  andb rh7,@r2
if uge then repeat from lp1 fi
od
  resb $+4(r2),r1
  jp po,$1
  fldm @r14,f2,#3
  ldctl r2,nspoff
  fldm @r6,f2,#3
  $1: nop
  ldl fwd,#SIZEOF t
  ldm r12,gr[1 2](r15),#15
  ld r9,sbr(8)
  if c then
else
  jp z,fwd
fi
  dec @r3,#1
  fwd: ret
  end main
end tmod
