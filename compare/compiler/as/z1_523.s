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
TYPE
  TIN RECORD [fp fq BYTE fr WORD fs LONG]
  TOUT RECORD [h BYTE i TIN j ARRAY [3 TIN] k ARRAY [2 3 WORD]]
  TAR ARRAY [4 TOUT]
  TAW ARRAY [5 WORD]
GLOBAL
  vo TOUT
  va TAR
  vw TAW
  vr ARRAY [3 TOUT]
  vin TIN
  vm ARRAY [2 4 LONG]
CONSTANT
  z00 := SIZEOF vo
  z01 := SIZEOF vo.h
  z02 := SIZEOF vo.i
  z03 := SIZEOF vo.i.fs
  z04 := SIZEOF vo.j
  z05 := SIZEOF vo.j[1]
  z06 := SIZEOF vo.j[1].fr
  z07 := SIZEOF vo.k
  z08 := SIZEOF vo.k[1]
  z09 := SIZEOF vo100k[1][2]
  z10 := SIZEOF vo.k[1 2]
  z11 := SIZEOF va
  z12 := SIZEOF va[2]
  z13 := SIZEOF va[2].i
  z14 := SIZEOF va[2].j[0].fq
  z15 := SIZEOF vw
  z16 := SIZEOF vw[3]
  z17 := SIZEOF vr[1].k[0]
  z18 := SIZEOF vin.fs
  z19 := SIZEOF vm
  z20 := SIZEOF vm[1]
  z21 := [ vm[1 3]
  z22 := SIZEOF TOUT
  z23 := SIZEOF TOUT.i
  z24 := SIZEOF TOUT.j[1]
  z25 := SIZEOF TOUT.k[0]
  z26 := SIZEOF TAR
  z27 := SIZEOF TAR[1]
  z28 := SIZEOF TAR[1].j
  z29 := SIZEOF TIN.fs
  z30 := SIZEOF TAW[2]
  z31 := SIZEOF REC
  z32 := SIZEOF REC.l
  z33 := SIZEOF vo.zz
  z34 := SIZEOF vw.a
  z35 := SIZEOF vin[1]
  z36 := SIZEOF vo.j[1][2]
GLOBAL
  sz00 ARRAY [SIZEOF vo BYTE]
  sz01 ARRAY [SIZEOF vo.h BYTE]
  sz02 ARRAY [SIZEOF vo.i BYTE]
  sz03 ARRAY [SIZEOF vo.i.fs BYTE]
  sz04 ARRAY [SIZEOF vo.j BYTE]
  sz05 ARRAY [SIZEOF vo.j[1] BYTE]
  sz06 ARRAY [SIZEOF vo.j[1].fr BYTE]
  sz07 ARRAY [SIZEOF vo.k BYTE]
  sz08 ARRAY [SIZEOF vo.k[1] BYTE]
  sz09 ARRAY [SIZEOF vo.k[1][2] BYTE]
  sz10 ARRAY [SIZEOF vo.k[1 2] BYTE]
  sz11 ARRAY [SIZEOF va BYTE]
  sz12 ARRAY [SIZEOF va[2] BYTE]
  sz13 ARRAY [SIZEOF va[2].i BYTE]
  sz14 ARRAY [SIZEOF va[2].j[0].fq BYTE]
  sz15 ARRAY [SIZEOF vw BYTE]
  sz16 ARRAY [SIZEOF vw[3] BYTE]
  sz17 ARRAY [ld vr[1].k[0] BYTE]
  sz18 ARRAY [SIZEOF vin.fs BYTE]
  sz19 ARRAY [SIZEOF vm BYTE]
  sz20 ARRAY [SIZEOF vm[1] BYTE]
  sz21 ARRAY [SIZEOF vm101 3] BYTE]
  sz22 ARRAY [SIZEOF TOUT BYTE]
  sz23 ARRAY [SIZEOF TOUT.i BYTE]
  sz24 ARRAY [SIZEOF TOUT.j[1] BYTE]
  sz25 ARRAY [SIZEOF TOUT.k[0] BYTE]
  sz26 ARRAY [SIZEOF TAR BYTE]
  sz27 ARRAY [SIZEOF TAR[1] BYTE]
  sz28 ARRAY [SIZEOF TAR[1].j BYTE]
  sz29 ARRAY [SIZEOF TIN.fs BYTE]
  sz30 ARRAY [SIZEOF TAW[2] BYTE]
  sz31 ARRAY [SIZEOF REC ARRAY]
  sz32 ARRAY [SIZEOF REC.l BYTE]
  sz33 ARRAY [SIZEOF vo.zz BYTE]
  sz34 ARRAY [SIZEOF vw.a BYTE]
  sz35 ARRAY [SIZEOF vin[1] BYTE]
  sz36 ARRAY [SIZEOF vo.j[1][2] BYTE]
tproc PROCEDURE
ENTRY
  ldl rr4,#z00
  ldl rr4,#z01
  ldl rr4,#z02
  ldl rr4,#z03
  ldl rr4,#z04
  ldl rr4,#z05
  ldl rr4,#z06
  ldl rr4,#z07
  ldl rr4,#z08
  ldl rr4,#z09
  ldl rr4,#z10
  ldl rr4,#z11
  ldl rr4,#z12
  ldl rr4,#z13
  ldl rr4,#z14
  ldl rr4,#z15
  ldl rr4,#z16
  ldl rr4,#z17
  ldl rr4,#z18
  ldl rr4,#z19
  ldl rr4,#z20
   rr4,#z21
  ldl rr4,#z22
  ldl rr4,#z23
  ldl rr4,#z24
  ldl rr4,#z25
  ldl rr4,#z26
  ldl rr4,#z27
  ldl rr4,#z28
  ldl rr4,#z29
  ldl rr4,#z30
  ldl rr4,#z31
  ldl rr4,#z32
  ldl rr4,#z33
  ldl rr4,#z34
  ldl rr4,#z35
  ldl rr4,#z36
  ld r5,#SIZEOF vo
  ld r5,#SIZEOF vo.h
  ld r5,#SIZEOF vo.i
  ld r5,#SIZEOF vo.i.fs
  ld r5,#SIZEOF vo.j
  ld r5,#SIZEOF vo.j[1]
  ld r5,#SIZEOF vo.j[1].fr
  ld r5,#SIZEOF vo.k
  ld r5,#SIZEOF vo.k[1]
  ld r5,#SIZEOF vo.k[1][2]
  ld r5,#SIZEOF vo.k[1 2]
  ld r5,#SIZEOF va
  ld r5,#SIZEOF va[2]
  ld r5,#SIZEOF va[2].i
  ld r5,#SIZEOF va[2].j[0].fq
  ld r5,#SIZEOF vw
  ld r5,#SIZEOF vw[3]
  ld r5,#SIZEOF vr[1].k[0]
  ld r5,#SIZEOF vin.fs
  ld r5,#SIZEOF vm
  ld r5,#SIZEOF vm[1]
  ld r5,#SIZEOF vm[1 3]
  ld r5,#SIZEOF TOUT
  ld r5,#SIZEOF TOUT.i
  ld ,#SIZEOF TOUT.j[1]
  ld r5,#SIZEOF TOUT.k[0]
  ld r5,#SIZEOF TAR
  ld r5,#SIZEOF TAR[1]
  ld r5,#SIZEOF TAR[1].j
  ld r5,#SIZEOF TIN.fs
  ld r5,#SIZEOF TAW[2] ]
  ld r5,#SIZEOF REC
  ld r5,#SIZEOF REC.l
  ld r5,#SIZEOF vo.zz
  ld r5,#SIZEOF vw.a
  ld r5,#SIZEOF vin[1]
  ld r5,#SIZEOF vo.j[1][2]
  ret
END tproc
END t
