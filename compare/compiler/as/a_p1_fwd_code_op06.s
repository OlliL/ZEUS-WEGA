t MODULE
CONSTANT
  K := 7
  KN := -3
TYPE
  REC RECORD [a b BYTE w WORD l LONG]
EXTERNAL
  xdat WORD
GLOBAL
  other WORD
GLOBAL
tproc PROCEDURE
ENTRY
back:
  ld r5,#(fwd SHR 1)
  ld r5,#(fwd SHR 5)
  ld r5,#(fwd2 SHR 1)
  ld r5,#(fwd2 SHR 5)
  ld r5,#((fwd + 2) SHR 1)
  ld r5,#((fwd + 2) SHR 5)
  ld r5,#((2 + fwd2) SHR 1)
  ld r5,#((2 + fwd2) SHR 5)
  ld r5,#((fwd - 2) SHR 1)
  ld r5,#((fwd - 2) SHR 5)
  ld r5,#((fwd - fwd2) SHR 1)
  ld r5,#((fwd - fwd2) SHR 5)
  ld r5,#((fwd2 + 2 - fwd) SHR 1)
  ld r5,#((fwd2 + 2 - fwd) SHR 5)
  ld r5,#(3 SHR 1)
  ld r5,#(3 SHR 5)
  ld r5,#(xdat SHR 1)
  ld r5,#(xdat SHR 5)
  ld r5,#((xdat + 1) SHR 1)
  ld r5,#((xdat + 1) SHR 5)
  ld r5,#(back SHR 1)
  ld r5,#(back SHR 5)
  ld r5,#((back + 2) SHR 1)
  ld r5,#((back + 2) SHR 5)
  fwd2: nop
fwd:
  ret
END tproc
END t
