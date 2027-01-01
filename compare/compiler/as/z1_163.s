tmod module
$segmented
constant
  K := 1
  ACC := r5
  K3 := 256
type
  RC record [a1 byte a2 word a3 array [4 long]]
external
  ew word
  xs procedure
  el label
global
  w word
  b byte
  lg long := 7
  x array [* byte] := 'a' 'b%41'
internal
  t array [8 word]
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
  lp1: do
  if rr10
case rr10 #%8000 then
  bitb @rr10,#7
  ldb rl5,w + 2
  ld rr2(r14),#(- 65535 LAND (+ 8 SHR 'ab'))
fi
if nc then repeat fi
od
  if ne then
  jpr nz,$+2
else
  ld @rr12,#((+ 2 LXOR %(2)1011) * 2)
fi
  decb rh2,#16
  lp2: do
  subl rr14,@rr12
  add r9,x(r9)
if ge then exit fi
od
  jpr ult,|ew|
  if nc then
  incb rh1
else
  cpi rh5,@rr6,r7,nz
  lp3: do
  di vi,nvi
if ge then repeat fi
od
fi
  ldb b,#(LNOT 15 SHL LNOT %(2)1011)
  set @rr14,r8
  ldl |ew|,rr0
  $1: nop
  fwd: ret
  end main
end tmod
