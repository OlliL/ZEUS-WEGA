tmod module
$nonsegmented
constant
  K := 1
  ACC := r5
  K3 := ((- 2 <= LNOT %7FFF) = + %(8)17)
type
  RC record [a1 byte a2 word a3 array [4 long]]
external
  ew word
  xs procedure
  el label
global
  w word := 17
  b byte
  lg long
  x array [* byte] := el
internal
  t array [8 word] := [w 2 lab]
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
  local
    lw word := 3
    ll label
  entry
  lab: nop
  orb rl5,w
  ldb @r13,#+ 8
  ldr r3,w
  ldl @r4,rr0
  if pe then
  ld r11,%1234
fi
  cpsirb r10,@r3,r12,ne
  mset
  jp po,fwd
  $1: nop
  fldd f3,@r4
  sda r15,r11
  if mi then
  ld r15,$(r3)
  cpdr rh0,@r14,r4,lt
fi
  rrl rr2,#2
  srll rr0,#8
  fwd: ret
  end main
end tmod
