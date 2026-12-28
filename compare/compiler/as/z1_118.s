tmod module
$segmented
constant
  K := 5
  ACC := r5
  K3 := ((4 LXOR 17) * 256)
type
  RC record [a1 byte a2 word a3 array [4 long]]
external
  ew word
  xs procedure
  el label
global
  w word
  b byte
  lg long
  x array [* byte] := 'abc%R'
internal
  t array [8 word] := [1 ? 3]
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
  local
    lw word := 3
    ll label
  entry
  lab: nop
  bitb rl3,r8
  ldl rr4,x(r12)
  if r10
case #OFFSET x then
  if rh4
case @rr6 then
  decb t[3](r6),#16
case #SEG w ew then
fi
  ld |w|,r1
  if r4
case gr[1 2] sbr then
  ldl rr0,rr14(r1)
fi
case r0 #2 r0 then
case #lab sbr #x then
  ldk r11,#0
fi
  jr gt,lab
  ret ult
  $1: nop
  ld @rr2,r8
  rrcl rr12,#8
  if r2
case #+ 15 r10 then
  ldm r7,<<3>>%1234(r5),#65536
  in r1,@r2
else
  div rr6,t + 'ab'(r5)
  ldk r14,#'ab'
  mult rr12,%1234(r15)
fi
  fwd: ret
  end main
end tmod
