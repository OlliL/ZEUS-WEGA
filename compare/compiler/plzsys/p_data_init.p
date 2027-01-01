d MODULE
CONSTANT
  K := 3
  MASK := %FF
TYPE
  R RECORD [a BYTE b WORD c LONG]
  PB ^BYTE
  PR ^R
  N ARRAY [2 ARRAY [3 BYTE]]
EXTERNAL
  ex WORD
  er R
  ea ARRAY [5 R]
  ef PROCEDURE
GLOBAL
  gb0 BYTE
  gb1 BYTE := 1
  gb2 BYTE := K * 2 + 1
  gb3 gb4 gb5 BYTE := [1 2 3]
  gb6 gb7 BYTE := [5]
  gb8 gb9 BYTE := [? 7]
  gab ARRAY [5 BYTE] := [1 2 3 4 5]
  gbb ARRAY [5 BYTE] := [1 2]
  gcb ARRAY [50 BYTE] := [1 2 ...]
  gdb ARRAY [* BYTE] := [9 8 7]
  geb ARRAY [2 3 BYTE] := [1 2 3 4 5 6]
  gfb ARRAY [2 ARRAY [3 BYTE]] := [[1 2 3] [4 5 6]]
  ggb ARRAY [3 ARRAY [3 BYTE]] := [[1 ...] [2 ? 3] ...]
  ghb ARRAY [3 BYTE] := [0 ...]
  gs0 SHORT_INTEGER
  gs1 SHORT_INTEGER := 1
  gs2 SHORT_INTEGER := K * 2 + 1
  gs3 gs4 gs5 SHORT_INTEGER := [1 2 3]
  gs6 gs7 SHORT_INTEGER := [5]
  gs8 gs9 SHORT_INTEGER := [? 7]
  gas ARRAY [5 SHORT_INTEGER] := [1 2 3 4 5]
  gbs ARRAY [5 SHORT_INTEGER] := [1 2]
  gcs ARRAY [50 SHORT_INTEGER] := [1 2 ...]
  gds ARRAY [* SHORT_INTEGER] := [9 8 7]
  ges ARRAY [2 3 SHORT_INTEGER] := [1 2 3 4 5 6]
  gfs ARRAY [2 ARRAY [3 SHORT_INTEGER]] := [[1 2 3] [4 5 6]]
  ggs ARRAY [3 ARRAY [3 SHORT_INTEGER]] := [[1 ...] [2 ? 3] ...]
  ghs ARRAY [3 SHORT_INTEGER] := [0 ...]
  gw0 WORD
  gw1 WORD := 1
  gw2 WORD := K * 2 + 1
  gw3 gw4 gw5 WORD := [1 2 3]
  gw6 gw7 WORD := [5]
  gw8 gw9 WORD := [? 7]
  gaw ARRAY [5 WORD] := [1 2 3 4 5]
  gbw ARRAY [5 WORD] := [1 2]
  gcw ARRAY [50 WORD] := [1 2 ...]
  gdw ARRAY [* WORD] := [9 8 7]
  gew ARRAY [2 3 WORD] := [1 2 3 4 5 6]
  gfw ARRAY [2 ARRAY [3 WORD]] := [[1 2 3] [4 5 6]]
  ggw ARRAY [3 ARRAY [3 WORD]] := [[1 ...] [2 ? 3] ...]
  ghw ARRAY [3 WORD] := [0 ...]
  gi0 INTEGER
  gi1 INTEGER := 1
  gi2 INTEGER := K * 2 + 1
  gi3 gi4 gi5 INTEGER := [1 2 3]
  gi6 gi7 INTEGER := [5]
  gi8 gi9 INTEGER := [? 7]
  gai ARRAY [5 INTEGER] := [1 2 3 4 5]
  gbi ARRAY [5 INTEGER] := [1 2]
  gci ARRAY [50 INTEGER] := [1 2 ...]
  gdi ARRAY [* INTEGER] := [9 8 7]
  gei ARRAY [2 3 INTEGER] := [1 2 3 4 5 6]
  gfi ARRAY [2 ARRAY [3 INTEGER]] := [[1 2 3] [4 5 6]]
  ggi ARRAY [3 ARRAY [3 INTEGER]] := [[1 ...] [2 ? 3] ...]
  ghi ARRAY [3 INTEGER] := [0 ...]
  gl0 LONG
  gl1 LONG := 1
  gl2 LONG := K * 2 + 1
  gl3 gl4 gl5 LONG := [1 2 3]
  gl6 gl7 LONG := [5]
  gl8 gl9 LONG := [? 7]
  gal ARRAY [5 LONG] := [1 2 3 4 5]
  gbl ARRAY [5 LONG] := [1 2]
  gcl ARRAY [50 LONG] := [1 2 ...]
  gdl ARRAY [* LONG] := [9 8 7]
  gel ARRAY [2 3 LONG] := [1 2 3 4 5 6]
  gfl ARRAY [2 ARRAY [3 LONG]] := [[1 2 3] [4 5 6]]
  ggl ARRAY [3 ARRAY [3 LONG]] := [[1 ...] [2 ? 3] ...]
  ghl ARRAY [3 LONG] := [0 ...]
  gj0 LONG_INTEGER
  gj1 LONG_INTEGER := 1
  gj2 LONG_INTEGER := K * 2 + 1
  gj3 gj4 gj5 LONG_INTEGER := [1 2 3]
  gj6 gj7 LONG_INTEGER := [5]
  gj8 gj9 LONG_INTEGER := [? 7]
  gaj ARRAY [5 LONG_INTEGER] := [1 2 3 4 5]
  gbj ARRAY [5 LONG_INTEGER] := [1 2]
  gcj ARRAY [50 LONG_INTEGER] := [1 2 ...]
  gdj ARRAY [* LONG_INTEGER] := [9 8 7]
  gej ARRAY [2 3 LONG_INTEGER] := [1 2 3 4 5 6]
  gfj ARRAY [2 ARRAY [3 LONG_INTEGER]] := [[1 2 3] [4 5 6]]
  ggj ARRAY [3 ARRAY [3 LONG_INTEGER]] := [[1 ...] [2 ? 3] ...]
  ghj ARRAY [3 LONG_INTEGER] := [0 ...]
  gt1 ARRAY [* BYTE] := 'text'
  gt2 ARRAY [* BYTE] := 'a' 'bc' 'def%R%L%T%P%Q%%%00%fF'
  gr1 R := [1 2 3]
  gr2 R := [1]
  gr3 ARRAY [3 R] := [[1 2 3] [4 5 6]]
  gr4 ARRAY [4 R] := [[1 2 3] ...]
  gr5 gr6 R := [[1 2 3] [4 5 6]]
  gn1 gn2 N := [[[1 2 3] [4 5 6]] [[7 8 9] []]]
  gp1 PB := NIL
  gp2 PB := #'string'
  gp3 PR := #er
  gp4 PR := #gr1
  gp5 PR := #ea[2]
  gp6 PR := INC #ea[2]
  gp7 ARRAY [3 PR] := [#er NIL #gr3[1]]
  gp8 PB := #gt1[2]
  gp9 PB := PB #gr1
  gq1 PB := #gr1.a
  gq2 ARRAY [3 PB] := [#'one' #'two' #'three']
  gx ARRAY [4 WORD] := [%FFFF (-1) MASK 'AB']
INTERNAL
  ib0 BYTE
  ib1 BYTE := 1
  ib2 BYTE := K * 2 + 1
  ib3 ib4 ib5 BYTE := [1 2 3]
  ib6 ib7 BYTE := [5]
  ib8 ib9 BYTE := [? 7]
  iab ARRAY [5 BYTE] := [1 2 3 4 5]
  ibb ARRAY [5 BYTE] := [1 2]
  icb ARRAY [50 BYTE] := [1 2 ...]
  idb ARRAY [* BYTE] := [9 8 7]
  ieb ARRAY [2 3 BYTE] := [1 2 3 4 5 6]
  ifb ARRAY [2 ARRAY [3 BYTE]] := [[1 2 3] [4 5 6]]
  igb ARRAY [3 ARRAY [3 BYTE]] := [[1 ...] [2 ? 3] ...]
  ihb ARRAY [3 BYTE] := [0 ...]
  is0 SHORT_INTEGER
  is1 SHORT_INTEGER := 1
  is2 SHORT_INTEGER := K * 2 + 1
  is3 is4 is5 SHORT_INTEGER := [1 2 3]
  is6 is7 SHORT_INTEGER := [5]
  is8 is9 SHORT_INTEGER := [? 7]
  ias ARRAY [5 SHORT_INTEGER] := [1 2 3 4 5]
  ibs ARRAY [5 SHORT_INTEGER] := [1 2]
  ics ARRAY [50 SHORT_INTEGER] := [1 2 ...]
  ids ARRAY [* SHORT_INTEGER] := [9 8 7]
  ies ARRAY [2 3 SHORT_INTEGER] := [1 2 3 4 5 6]
  ifs ARRAY [2 ARRAY [3 SHORT_INTEGER]] := [[1 2 3] [4 5 6]]
  igs ARRAY [3 ARRAY [3 SHORT_INTEGER]] := [[1 ...] [2 ? 3] ...]
  ihs ARRAY [3 SHORT_INTEGER] := [0 ...]
  iw0 WORD
  iw1 WORD := 1
  iw2 WORD := K * 2 + 1
  iw3 iw4 iw5 WORD := [1 2 3]
  iw6 iw7 WORD := [5]
  iw8 iw9 WORD := [? 7]
  iaw ARRAY [5 WORD] := [1 2 3 4 5]
  ibw ARRAY [5 WORD] := [1 2]
  icw ARRAY [50 WORD] := [1 2 ...]
  idw ARRAY [* WORD] := [9 8 7]
  iew ARRAY [2 3 WORD] := [1 2 3 4 5 6]
  ifw ARRAY [2 ARRAY [3 WORD]] := [[1 2 3] [4 5 6]]
  igw ARRAY [3 ARRAY [3 WORD]] := [[1 ...] [2 ? 3] ...]
  ihw ARRAY [3 WORD] := [0 ...]
  ii0 INTEGER
  ii1 INTEGER := 1
  ii2 INTEGER := K * 2 + 1
  ii3 ii4 ii5 INTEGER := [1 2 3]
  ii6 ii7 INTEGER := [5]
  ii8 ii9 INTEGER := [? 7]
  iai ARRAY [5 INTEGER] := [1 2 3 4 5]
  ibi ARRAY [5 INTEGER] := [1 2]
  ici ARRAY [50 INTEGER] := [1 2 ...]
  idi ARRAY [* INTEGER] := [9 8 7]
  iei ARRAY [2 3 INTEGER] := [1 2 3 4 5 6]
  ifi ARRAY [2 ARRAY [3 INTEGER]] := [[1 2 3] [4 5 6]]
  igi ARRAY [3 ARRAY [3 INTEGER]] := [[1 ...] [2 ? 3] ...]
  ihi ARRAY [3 INTEGER] := [0 ...]
  il0 LONG
  il1 LONG := 1
  il2 LONG := K * 2 + 1
  il3 il4 il5 LONG := [1 2 3]
  il6 il7 LONG := [5]
  il8 il9 LONG := [? 7]
  ial ARRAY [5 LONG] := [1 2 3 4 5]
  ibl ARRAY [5 LONG] := [1 2]
  icl ARRAY [50 LONG] := [1 2 ...]
  idl ARRAY [* LONG] := [9 8 7]
  iel ARRAY [2 3 LONG] := [1 2 3 4 5 6]
  ifl ARRAY [2 ARRAY [3 LONG]] := [[1 2 3] [4 5 6]]
  igl ARRAY [3 ARRAY [3 LONG]] := [[1 ...] [2 ? 3] ...]
  ihl ARRAY [3 LONG] := [0 ...]
  ij0 LONG_INTEGER
  ij1 LONG_INTEGER := 1
  ij2 LONG_INTEGER := K * 2 + 1
  ij3 ij4 ij5 LONG_INTEGER := [1 2 3]
  ij6 ij7 LONG_INTEGER := [5]
  ij8 ij9 LONG_INTEGER := [? 7]
  iaj ARRAY [5 LONG_INTEGER] := [1 2 3 4 5]
  ibj ARRAY [5 LONG_INTEGER] := [1 2]
  icj ARRAY [50 LONG_INTEGER] := [1 2 ...]
  idj ARRAY [* LONG_INTEGER] := [9 8 7]
  iej ARRAY [2 3 LONG_INTEGER] := [1 2 3 4 5 6]
  ifj ARRAY [2 ARRAY [3 LONG_INTEGER]] := [[1 2 3] [4 5 6]]
  igj ARRAY [3 ARRAY [3 LONG_INTEGER]] := [[1 ...] [2 ? 3] ...]
  ihj ARRAY [3 LONG_INTEGER] := [0 ...]
  it1 ARRAY [* BYTE] := 'text'
  it2 ARRAY [* BYTE] := 'a' 'bc' 'def%R%L%T%P%Q%%%00%fF'
  ir1 R := [1 2 3]
  ir2 R := [1]
  ir3 ARRAY [3 R] := [[1 2 3] [4 5 6]]
  ir4 ARRAY [4 R] := [[1 2 3] ...]
  ir5 ir6 R := [[1 2 3] [4 5 6]]
  in1 in2 N := [[[1 2 3] [4 5 6]] [[7 8 9] []]]
  ip1 PB := NIL
  ip2 PB := #'string'
  ip3 PR := #er
  ip4 PR := #ir1
  ip5 PR := #ea[2]
  ip6 PR := INC #ea[2]
  ip7 ARRAY [3 PR] := [#er NIL #ir3[1]]
  ip8 PB := #it1[2]
  ip9 PB := PB #ir1
  iq1 PB := #ir1.a
  iq2 ARRAY [3 PB] := [#'one' #'two' #'three']
  ix ARRAY [4 WORD] := [%FFFF (-1) MASK 'AB']
END d
