tmod module
$nonsegmented
constant
  K := 0
  ACC := r5
  K3 := + 1
type
  RC record [a1 byte a2 word a3 array [4 long]]
external
  ew word
  xs procedure
  el label
global
  w word
  b byte := %7FFF
  lg long
  x array [* byte] := 'abc%R'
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
  local
    lw word := 3
    ll label
  entry
  lab: nop
  sdl r5,r14
  ldctl r2,nspoff
  ldl rr8,t + 16(r15)
  lddr @r7,@r11,r8
  jp @r9
  jpr le,lab
  otirb @r14,@r7,r9
  ldl r14(r10),#16
  test r1
  if mi then
  lp1: do
  trib @r14,@r1,r4
  $even
  cpir rh5,@r2,r4,eq
if pe then repeat fi
od
  jpr ge,fwd
fi
  cpsd rh6,@r6,r11,nz
  if ge then
  divl rq8,rr6
fi
  extsb r3
  $1: nop
  jr uge,lab
  ldl r12(#SIZEOF w),rr2
  mset
  resflg s,v
  if nc then
else
  jr mi,$1
fi
  if r13
case lg #((- SIZEOF t <> (%12345678 SHL 7)) * LNOT 8) #15 then
  adc r1,r10
case r8 then
case sbr @r2 then
else

  fwd: ret
  end main
end tmod
