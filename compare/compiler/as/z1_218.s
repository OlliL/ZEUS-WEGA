tmod module
constant
  K := 5
  ACC := r5
  K3 := (4 LAND ((4 <> 2) <= LNOT 65536))
type
  RC record [a1 byte a2 word a3 array [4 long]]
external
  ew word
  xs procedure
  el label
global
  w word := + SIZEOF t
  b byte := 65535
  lg long := 7
  x array [* byte] := 'a' 'b%41'
internal
  t array [8 word]
  rec RC
  gr array [3 4 byte]
$even
  more array [5 byte]
  mw long := 0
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
  ldm ew(r11),r13,#65535
  trib @r15,@r10,r9
  com r15
  if pe then
fi
  sc #%8000
  ldb rl4,rh3
  ld r5,xs
  ldm gr[1 2],r14,#%(2)1011
  $1: nop
  ldir @r11,@r7,r14
  subb rl2,@r8
  setb rh3,r5
  lp1: do
  jpr nc,lab
if nov then exit fi
od
  ldd @r15,@r11,r3
  ld r7,x(r12)
  add r5,#0
  fwd: ret
  end main
end tmod
