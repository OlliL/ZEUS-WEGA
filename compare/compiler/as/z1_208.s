tmod module
$nonsegmented
constant
  K := 0
  ACC := r5
  K3 := - 2
type
  RC record [a1 byte a2 word a3 array [4 long]]
external
  ew word
  xs procedure
  el label
global
  w word
  b byte := - 0-1
  lg long := %8000
  x array [* byte] := [1 2 3]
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
  local
    lw word := 3
    ll label
  entry
  lab: nop
  fcpz f1
  ld lab+2(r14),r13
  sub r6,#2
  mult rr8,@r12
  if rr4
case #2 #17 then
  ldb rl6,r8(r12)
  cpl rr0,@r6
  push @r3,@r6
case rr0 then
  and r11,sbr(r5)
fi
  if r0
case #SIZEOF t then
  ldir @r7,@r7,r12
  if r8
case @r7 @r14 #$+4 then
  if ult then
  com x
else
  srlb rh6,#1
fi
  ldk r3,#'ab'
case x #LNOT 256 $ then
  cpb rh6,@r10
case @r1 r3 #ew then
  dbjnz rl7,lab
else
  if r9
case r3 sbr r5 then
  fldiq f2,@r6
  nop
  ldl rr8,xs(r2)
fi
  dec @r1,#((2 <> SIZEOF t) * - %(8)17)
fi
  bval lab + 2
  if lt then
fi
  or r3,ew
  fldm @r3,f2,#3
  lp1: do
if nc then exit from lp1 fi
od
  sin r3,5
  add r14,r7
  ldrb lab,rl1
  ldb rl7,r10(#(+ 'a' / 65535))
  $liston $tty
  ldps t + %7FFF
  subl rr8,rr12
  ldk r8,#8
  ldrb lab,rl1
  lp2: do
  if c then
  negb x(r1)
fi
if ule then repeat from lp2 fi
od
  lp3: do
if le then exit from lp3 fi
od
  if r14
case xs #rec.a3[1] then
  lp4: do
  jp pl,lab
if lt then repeat fi
od
  inc r5
  sdl r6,r2
  ldl rr0,r1(#LNOT 8)
  if rr14 then
  jr mi,xs
  fmuls f1,rr2
else
fi
  div rr12,r6
  $if nodef
nop
$fi
  ldl rr10,r6(#- %12345678)
  jpr le,$+2
  sbcb rh2,@r2
  jp ne,$+4
  div rr6,@r4
  wval xs
  push @r4,@r14
  inc b(r11)
  tcc lt,r11
  ldl r7(r4),rr0
  push @r14,#+ 'ab'
  dec b(r11),#1
  ld r5,r11(#+ 65536)
  incb rl5,#1
  lp5: do
  fsettrap inv
  ldb t[3],rh3
if po then repeat fi
od
  $listoff
  ldctlb flags,rl3
  jp eq,$+2
  rrc r0,#1
  ret
  ldb ew,rh1
  if rh2
case rh4 @r13 then
  ldb rl6,w + 2(r12)
  ldm gr[1 2](r8),r3,#0
fi
  $listoff
  mult rr4,#2
  jpr pl,lab
  res @r5,r5
  ldm @r13,r6,#0-1
  ret
  dec gr[1 2]
  if po then
  call gr[1 2]
fi
  ldb rl1,rec.a2(r12)
  ldl rr12,r12(#65535)
  res b(r2),#4
fi
  if ne then
  cpb rh6,$+4(r15)
  $if K $then
nop
$else
wval 1
$fi
fi
  wval - %(2)1011
  adcb rh2,rh4
  lp6: do
  ld @r2,#8
  ldl @r13,rr12
if nov then exit fi
od
  dec lg(r6)
  lp7: do
if uge then exit from lp7 fi
od
  ldar r3,lab
  cpl rr4,gr[1 2](r5)
  ldl r8(r8),#K
  ld r3,@r7 r7
  if r10
case #+ 16 @r14 then
  ldm %1234(r7),r15,#255
case #65536 r11 #0-1 then
  ld r5,r15(#('ab' + - 'ab'))
  setb ew,r13
else
  cpi rh6,@r12,r8,le
fi
  setb b,#2
  cpirb rh4,@r9,r1,nz
  sc #0
  ldb @r6,rl5
  cp r12,#2
  call @r4
  ldb rl1,#0-1
  ld rec.a2(r13),r14
  cpsirb r0,@r8,r2,ugt
  ldk r7,#SIZEOF w
fi
  bval lab + 2
  ldl rr8,@r13
  adc r12,@r7
  $1: nop
  push @r2,#x
  tset @r13
  multl rq8,@r3
  if nz then
else
  dbjnz rl2,lab
  ld r1,%1234
  if rr14
case @r14 then
  sub r4,b(r7)
else
  ldl rr10,b(r4)
  $listoff
  djnz r6,lab
  $abs %40
  ldl w,rr0
  resb @r15,r9
  ldb rh7,@r1
  cpir rl0,@r15,r11,le
  mult rr14,@r14
  sdlb rl5,r7
  if rr14
case #t + 17 rr8 then
  ldb $(r5),rl2
  tset r0
else
  srl r0,#17
  fldd f3,@r4
  nop
fi
  add r4,fwd
  if r1
case @r14 #2 then
  multl rq0,@r11
case lab @r12 then
  nop
fi
  ldb rl5,#fwd
  $abs %40
  rrc r7,#0-1
  ldb rh0,xs
  cpirb r4,@r7,r5,z
  if mi then
  rlb rl4,#'ab'
  callr xs
fi
  lp8: do
  wval lg
  ldm $+4,r11,#'a'
  tset @r5
if eq then exit fi
od
  lp9: do
if le then exit fi
od
  fsettrap inv
  if r10
case @r13 then
  nop
  nop
else
  nop
fi
  jr le,lab
  resflg s,v
  ld r9,$+4
  if r3
case @r12 then
  nop
  ldctl fcw,r1
  ldb rh2,x
  nop
  ldm r3,sbr(r5),#K
  div rr8,#SIZEOF t
  mult rr4,xs(r4)
  sub r2,@r9
  halt
  sub r4,ew(r10)
  nop
  tsetb ew
  ldb rl5,fwd
  fsettrap inv
  jr c,lab
  fcpz f1
  ldl r3(r1),rr10
  tset @r10
  nop
  ldm @r14,r15,#65536
  nop
  jr gt,lab
  cpir r11,@r14,r5,c
  mult rr8,ew
  di vi,nvi
  incb rh6,#16
  subb rl5,t[3]
  ldb rl2,#0-1
  ldr r9,w
  rrl rr6,#15
  nop
  ldl gr[1 2](r1),rr6
  ldb rl2,rh7
  nop
  ld r2,@r6
  nop
  ldb rh1,w + 2
  ldb rl3,gr[1 2](r14)
  ldm lab+2(r15),r3,#'a'
  ldl rr0,r12(#(- 2 SHL (+ 65536 <> 15)))
case gr[1 2] then
  jr eq,lab
case w + 2 #2 lg then
  lval lab+2
else
  nop
fi
  subl rr2,x
  ldm r8,lab,#%8000
  ldl rr4,#%(2)1011
  cp r15,#%8000
  ldr r5,w
  ind @r12,@r8,r6
  if r8
case xs @r7 then
case ew - 4 then
  ldm rec.a3[1](r1),r14,#7
  ld r12,r8(r4)
else
  fsettrap inv
  sdlb rl5,r2
  clrb lab(r15)
fi
  neg r3
  if rr0
case sbr @r5 @r7 then
  ldm r13,t + 'ab',#K
  sbc r7,ew
  cp r12,$(r3)
case @r2 #0 @r3 then
  wval fwd - lab
case #((+ 'a' + (2 SHR 7)) * (LNOT 65536 > (65535 LOR %(2)1011))) rr12 b then
  nop
else
  fldbcd f1,@r6
  ldk r0,#SIZEOF w
fi
  jpr pl,lab
  ld r9,r5
  ld r6,b(r11)
  $page
fi
fi
  adc r8,@r14
  dab rl1
  cpdr @r15,@r1,r15,ge
  fwd: ret
  end main
end tmod
