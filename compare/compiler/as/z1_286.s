tmod module
$segmented
constant
  K := 0
  ACC := r5
  K3 := (+ 16 LXOR ((K < 0) LOR 2))
type
  RC record [a1 byte a2 word a3 array [4 long]]
external
  ew word
  xs procedure
  el label
global
  w word := (%(8)17 <= ((256 - 1) SHL (256 LXOR SIZEOF t)))
  b byte := 2
  lg long
  x array [* byte] := 'abc%R'
internal
  t array [8 word] := [w 2 lab]
  rec RC
  gr array [3 4 byte]
$section bs_b
  more array [5 byte]
  mw long := + 'ab'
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
  ldl rr14,rr10(r12)
  ld r1,rr14(#(((%8000 > 7) MOD + 15) <> + 256))
  ldr r5,w
  bval |x + 2|
  ld r8,|ew|(r4)
  inc @rr10,#17
  $if nodef
nop
$fi
  add r10,@rr14
  lp1: do
  cpsirb r12,@rr10,r14,ule
  lp2: do
  if c then
  jp ule,rec.a2
  jp z,$
else
  ldps $(r10)
  set @rr4,#9
  cpsd r2,@rr2,r4#pl
fi
  and r4,r8
  sdl r9,r2
if c then exit fi
od
if le then exit fi
od
  if pl then
else
  mreq r4
fi
  $1: nop
  if rh1
case rl1 @rr2 #OFFSET x then
  mreq r4
fi
  addb rh7,b
  ldl rr12,#SEG w
  tset |<<1>>5|(r5)
  srlb rh1,#1
  ld r1,<<3>>%1234
  ldb rr12(#- 0),rh7
  fwd: ret
  end main
end tmod
