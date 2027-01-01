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
CONSTANT
  x000 := dZ SHR 1
  x001 := dZ SHR 5
  x002 := dY SHR 1
  x003 := dY SHR 5
  x004 := (dZ + 2) SHR 1
  x005 := (dZ + 2) SHR 5
  x006 := (2 + dY) SHR 1
  x007 := (2 + dY) SHR 5
  x008 := (dZ - 2) SHR 1
  x009 := (dZ - 2) SHR 5
  x010 := (dZ - dY) SHR 1
  x011 := (dZ - dY) SHR 5
  x012 := (dY + 2 - dZ) SHR 1
  x013 := (dY + 2 - dZ) SHR 5
  x014 := 3 SHR 1
  x015 := 3 SHR 5
  x016 := xdat SHR 1
  x017 := xdat SHR 5
  x018 := (xdat + 1) SHR 1
  x019 := (xdat + 1) SHR 5
  x020 := dA SHR 1
  x021 := dA SHR 5
  x022 := (dA + 2) SHR 1
  x023 := (dA + 2) SHR 5
GLOBAL
  dA WORD
  dB ARRAY [3 WORD]
GLOBAL
tproc PROCEDURE
ENTRY
back:
  ldl rr4,#x000
  ldl rr4,#x001
  ldl rr4,#x002
  ldl rr4,#x003
  ldl rr4,#x004
  ldl rr4,#x005
  ldl rr4,#x006
  ldl rr4,#x007
  ldl rr4,#x008
  ldl rr4,#x009
  ldl rr4,#x010
  ldl rr4,#x011
  ldl rr4,#x012
  ldl rr4,#x013
  ldl rr4,#x014
  ldl rr4,#x015
  ldl rr4,#x016
  ldl rr4,#x017
  ldl rr4,#x018
  ldl rr4,#x019
  ldl rr4,#x020
  ldl rr4,#x021
  ldl rr4,#x022
  ldl rr4,#x023
fwd:
  ret
END tproc
GLOBAL
  dY WORD
  dZ WORD
END t
