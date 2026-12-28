tmod module
$segmented
constant
  K := 0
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
  b byte := (+ 0-1 - K)
  lg long := LNOT 65535
  x array [* byte] := [1 2 3]
internal
  t array [8 word] := [w 2 lab]
  rec RC := [1 2 [3 4]]
  gr array [3 4 byte]
$section bs_b
  more array [3 byte]
  mw long := LNOT 255
  sbr procedure
  entry
  $1: dec r2,#1
   jr nz,$1
   ret
  end sbr
global
   procedure
  entry
  lab: nop
  sbcb rh7,rec.a3[1](r12)
  main: do
  tset fwd(r14)
if c then repeat from lp1 fi
od
  otirb @rr8,@rr8,r15
  jp ov,$1
  decb rh0,#1
  ldb rl1,rh1
  clr r11
  if pe then
  cpi rh6,@rr10,r14,ule
else
fi
  negb w + 2(r13)
  ind @rec,@rr4,r10
  if pl then
  xor r4,b
  pop r4,@rr10
fi
  $1: nop
  mreq r4
  pop r2,@rr8
  ldd @rr4,@rr6,r11
  ldar rr4,lab
  add r12,#%(2)1011
  multl rq0,rr0
  fwd: ret
  end main
end tmod
