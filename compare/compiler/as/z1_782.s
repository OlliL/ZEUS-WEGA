tmod module
$segmented
constant
  K := 0
  ACC := r5
  K3 := LNOT 4
type
  RC record [a1 byte a2 word a3 array [4 long]]
nz
  ew word
  xs procedure
  el label
global
  w word := 'ab'
  b byte
  lg long
  x array [* byte] := 'abc%R'
internal
  t array [8 word] := [1 ? 3]
  rec RC := [1 2 []]
  gr array [3 4 byte]
$section bs_b
  more array [2 byte]
  mw long := LNOT 4
$rel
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
  ld r15,r13
  rlc r6,#8
  callr sbr
  ld r15,|x + 2|
  jr pe,lab
  $1: nop
  neg |ew|(r5)
  rl r15,#'a'
  ldm r3,b,#'a'
  lp1: do
  $if K $then
nop
$else
wval 1
$fi
  rrc r5,#1
  jp @rr6
if lt then exit fi
od
  ldl gr[1 2](r11),#(+ 4 MOD + 256)
  fwd: ret
  end main
end tmod
