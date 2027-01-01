tmod module
$segmented
constant
  K := 0
  ACC := r5
  K3 := LNOT 4
type
  RC record [a1 byte a2 word a3 array [4 long]]
external
  ew word
  xs procedure
  el label
global
  w word
  b byte := ('a' LAND ((%12345678 >= %7FFF) > LNOT %(8)17))
  lg long
  x array [* byte] := 'a' 'b%41'
internal
  t array [8 word]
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
  entry
  lab: nop
  lp1: do
  exb rh3,|<<1>>5|(r2)
if gt then repeat from lp1 fi
od
  ldb rr12(r14),#+ 2
  bit gr[1 2](r2),r14
  addb rl7,rec.a2
  ld r11,rr12(r12)
  sub r4,@rr8
  add r10,#%12345678
  cp r11,#(LNOT SIZEOF w SHR ((7 <= 255) / 8))
  jp ov,$+2
  $1: nop
  mult rr8,rec.a2
  if r7
case #SEG w then
  andb rl5,#LNOT 8
fi
  bval (17 SHL + 2)
  fwd: ret
  end main
end tmod
