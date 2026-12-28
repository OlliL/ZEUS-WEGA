k MODULE
CONSTANT
  A := 'a'
  AB := 'AB'
  Q := '%Q'
  N := -1
  M := -A
  P := (A + 1) * (A - 1)
  NN := NOT 0
  AA := ABS (-5)
  S1 := SIZEOF BYTE
  S2 := SIZEOF LONG * 2
  X := %ABCD
  Y := %abcd
  Z := A + AB MOD 7 AND 15 OR 16 XOR 3
TYPE
  T ARRAY [A S2 BYTE]
GLOBAL
  t T
  v ARRAY [SIZEOF T MOD 100 WORD]
  n WORD := SIZEOF t
  m WORD := SIZEOF v
END k
