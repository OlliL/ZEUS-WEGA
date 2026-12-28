tmod module
$segmented
constant
  K := 5
  ACC := r5
  K3 := (+ 'a' - %12345678)
type
  RC record [a1 byte a2 word a3 array [4 long]]
external
  ew word
  xs procedure
  el label
global
  w word := 1
  b byte := ((LNOT 2 < %7FFF) / 15)
  lg long
  x array [* byte] := 'a' 'b%41'
internal
  t array [8 word] := [w 2 lab]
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
  entry
  lab: nop
  jpr pl,fwd
  if c then
  $if nodef
nop
$fi
fi
  ldl rr8,|ew|
  lddr @rr14,@rr4,r3
  sub r2,b(r3)
  ldrb lab,rl1
  ldb rl7,rh3
  jp @rr4
  if r11
case r3 then
  mult rr10,@rr12
case #SEG w r4 #SEG w then
  rlc r5,#1
case #%7FFF #%7FFF then
  flds f4,@rr14
  sra r1,#8
  ldl rr14,#'ab'
else
  if gt then
  if rr2
case lab+2 then
case #lab w + 2 then
  ret
  subb rh7,#OFFSET x
fi
else
  if r7
case @rr10 fwd then
  jp ov,fwd
  nop
case #OFFSET x $ then
  ld r15,rr12(r10)
  nop
case @rr10 gr[1 2] #(SIZEOF w > 'ab') then
  nop
  sinir @rr6,@rr2,r4
  nop
else
  ldm <<3>>%1234,r12,#%12345678
  nop
fi
fi
fi
  jpr ov,lab
  lp1: do
  otirb @rr6,@rr12,r6
if nz then exit from lp1 fi
od
  bval fwd - lab
  $1: nop
  jpr z,gr[1 2]
  fcp f1,f2
  $listoff $bex
  ldk r8,#SIZEOF w
  lp2: do
  ldl rr4(r13),#SIZEOF w
  if rr2
case rr8 #LNOT SIZEOF t rr0 then
  ldb rr8(#255),rh6
fi
  ldl rr2,rr10(#%8000)
if lt then repeat fi
od
  cpdr @rr6,@rr14,r13,c
  ldm @rr6,r6,#'ab'
  fwd: ret
  end main
end tmod
