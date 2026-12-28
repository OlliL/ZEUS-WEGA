tmod module
$segmented
constant
  K := 1
  ACC := r5
  K3 := + 8
type
  RC record [a1 byte a2 word a3 array [4 long]]
external
  ew word
  xs procedure
  el label
global
  w word
  b byte := 65536
  lg long
  x array [* byte] := 'abc%R'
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
  dec @rr10
  com lg
  if nov then
  jr nz,$1
  ldl rr12(#- 7),rr12
  sc #0
fi
  if mi then
else
  jpr ugt,fwd
fi
  if ule then
  ldm r15,@rr10,#65535
fi
  jp c,$+2
  if po then
  bval 65536
fi
  if r1
case fwd r12 then
  pop @rr14,@rr8
case %1234 then
  lp1: do
  ld r10,@rr4
if nz then repeat fi
od
case r1 #%8000 r0 then
  ld r14,b(r13)
else
  sbc r6,@rr14
  ld r13,w
fi
  addl rr2,@rr6
  lp2: do
  lp3: do
  ld @rr10,r11
  bit r6,r5
  ldm r7,rec.a3[1](r12),#1
if ge then exit from lp2 fi
od
  wval $
  if r3
case r8 r13 then
case #65536 then
  mult rr0,|ew|(r6)
fi
  lp4: do
if pe then repeat fi
od
  sdl r6,r3
  ldb rl2,w + 2
  tsetb @rr10
  cpir @rr12,@rr4,r11,ult
  lp5: do
if ov then exit fi
od
  pop @rr14,@rr12
  subb rh0,t + 7
  cp r4,#SEG w
  ldm b,r14,#0-1
  subb rl0,rl1
  if rl1
case @rr8 then
  ldl rr10,rr0
case xs ew then
  rr r14,#8
  if rr12
case #SIZEOF w then
  nop
  div rr12,@rr8
case #65535 #|ew| then
  nop
case @rr2 rr2 then
  nop
  ex r11,@rr10
else
  jpr uge,lab
  push @rr12,#(((SIZEOF w LAND SIZEOF t) < 65536) >= - 256)
fi
  ld r3,w + 2
fi
  ld r7,#SEG w
  ldi @rr8,@rr2,r4
  ldrb lab,rl1
  lp6: do
if le then exit fi
od
  or r4,w(r10)
  com r6
  ei vi
  sll r5,#2
  ldctlb flags,rl3
  clr r13
  if rr4
case |ew| then
  sub r1,@rr2
case @rr12 then
case x lab+2 then
  ld r6,r11
  mult rr0,r9
  lp7: do
  bval fwd - lab
if po then exit from lp7 fi
od
else
  if gt then
  nop
  ldb rh4,rr10(#((0 + (1 MOD 16)) LAND LNOT 256))
  cpi @rr2,@rr10,r8,po
fi
fi
  jp ule,$1
  ldl rr10,|<<1>>5|(r11)
  ldl rr10,rr6(#(65535 >= multl %(2)1011))
  if nc then
  $sdefault
fi
  cpi rl7,@rr4,r2,pl
  if r13
case r2 #SEG w |<<1>>5| then
fi
  otirb @rr14,@rr6,r13
  call sbr
  if ov then
  di vi,nvi
fi
  test r13
  jr uge,lab
  lp8: do
  jpr c,lab
if nz then repeat fi
od
  sdl r12,r7
  if rr6
case #'a' ew then
  ldar rr8,lab
  if mi then
fi
case #65536 @rr6 #16 then
  sub r6,w(r9)
  if rr2
case #8 #OFFSET x then
  mult rr10,r12
  nop
case rr4 then
  ld r4,w + 2
case rr14 then
  addb rl1,@rr14
  or r0,@rr6
  mres
else
  fclr f5
  ldb ew - 4(r11),rl7
fi
fi
if nc then repeat fi
od
  ldctlb flags,rl3
  com r9
  $1: nop
  if rr0
case #SEG w @rr6 then
  multl rq8,#SEG w
  neg r2
case rr2 rr4 @rr2 then
case #OFFSET x #2 then
  bit @rr14,#0
  jr ule,gr[1 2]
  neg r7
else
  ldb rr10(r15),rh7
fi
  rl r5,#255
  pop lab,@rr8
  ldl w + 2,#4
  sdlb rl2,r8
  if rr8
case #|x + 2| x rr0 then
  andb rl0,@rr2
case #(LNOT 65535 * LNOT 65535) #(((256 = 'ab') = 7) - - 4) then
  if z then
  cp r10,%1234
  ldl rr0,rec.a3[1]
  ldk r13,#0-1
  fclr f5
  sub r0,#OFFSET x
  setflg c,z
  lval fwd - lab
  sbcb rh3,rh1
  inc w(r3)
  ldk r2,#17
  ldb rl6,<<3>>%1234
  add r15,@rr8
  ldl rr2,rr0
  res ew(r9),#1
  ldr r15,w
  jr ge,lab
  ld @rr14,r6
  addb rl3,rec.a2
  dbjnz rl6,lab
  ldl rr14,w + 2(r1)
  ldr r5,w
  fmuls f1,rr2
  if ge then
  adc r8,%1234
else
  cpir r3,@rr8,r4,lt
  addb rl0,t[3]
fi
  fsetmode rnz
  ldl rr0,rr8(#0-1)
  divl rq0,@rr12
  if nz then
else
fi
  push @rr2,t[3]
  srlb rl0,#2
  ld rr14(#%8000),r14
  jpr ult,lab
  test r0
  lp9: do
if gt then exit from lp9 fi
od
  rr r8,#1
  jr pe,fwd
  ld r0,r7
  if ne then
  comb @rr14
fi
  mult rr10,|<<1>>5|(r15)
  lp10: do
  nop
  nop
  ret
if nov then exit from lp10 fi
od
  ldctlb flags,rl3
else
  if rr0
case rr12 |w| then
  cpi @rr12,@rr8,r9,ult
case #lab @rr10 #2 then
  dbjnz rl2,lab
case #xs then
  nop
else
  ld r14,@rr8
  ldm @rr12,r4,#256
fi
fi
  lp11: do
  push @rr12,<<3>>%1234
if uge then repeat from lp11 fi
od
case #%8000 rr10 @rr12 then
else
  bitb @rr2,#9
  mres
fi
  fwd: ret
  end main
end tmod
