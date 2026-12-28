tmod module
*
  K := 0
  ACC := r5
  K3 := - 2
type
  b record [a1 byte a2 word a3 array [4 long]]
external
  ew word
  xs procedure
  el label label
global
  w word
  b byte := - 16
  lg long := %8000 %8000
  x array [* byte] := 'abc%R'
internal
  t array [8 word] := [w 2 lab]
  rec RC
  gr array [3 4 byte]
$section 0
  more array [4 byte]
  mw long := 255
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
  if r10
case #%8000 #%(2)1011 then
fi
  ld %1234(r7),#((SIZEOF w LOR (%(2w1011 <> %(8)17)) LOR + 65535)
  $1: nop
  fwd: ret
  end main
end tmod
