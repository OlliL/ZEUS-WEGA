n MODULE
TYPE
  PT ^LONG
  AT ARRAY [10 LONG]
  RT RECORD [f0 BYTE f1 LONG f2 WORD f3 AT]
  PR ^RT
  PA ^AT
EXTERNAL
  ev ew LONG
  ea AT
  er RT
  ep PT
  ef PROCEDURE RETURNS (LONG)
  eg PROCEDURE (LONG) RETURNS (LONG)
GLOBAL
  gv gw LONG
  ga AT
  gr RT
  gp PT
INTERNAL
  iv LONG
  k WORD
  kb BYTE
  ki INTEGER
EXTERNAL
  f1 PROCEDURE (LONG)
  f2 PROCEDURE (LONG LONG)
  f3 PROCEDURE (LONG LONG LONG)
  f4 PROCEDURE (LONG LONG LONG LONG)
  f5 PROCEDURE (LONG LONG LONG LONG LONG)
  f6 PROCEDURE (LONG LONG LONG LONG LONG LONG)
  f7 PROCEDURE (LONG LONG LONG LONG LONG LONG LONG)
  f8 PROCEDURE (LONG LONG LONG LONG LONG LONG LONG LONG)
  f9 PROCEDURE (LONG LONG LONG LONG LONG LONG LONG LONG LONG)
  f10 PROCEDURE (LONG LONG LONG LONG LONG LONG LONG LONG LONG LONG)
GLOBAL
  p0 PROCEDURE (pv LONG, pp PT, pr PR, n WORD) RETURNS (r LONG)
  LOCAL
    lv lw LONG
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    f1(1)
    f1(gv)
    f1(lv)
    f1(pv)
    f1(pp^)
    f1(ef)
    f1(eg(gv))
    f2(1, 1)
    f2(gv, gv)
    f2(lv, gv)
  END p0
  p1 PROCEDURE (pv LONG, pp PT, pr PR, n WORD) RETURNS (r LONG)
  LOCAL
    lv lw LONG
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    f2(pv, 2)
    f2(pp^, ga[k])
    f2(ef, gv)
    f2(eg(gv), ef)
    f3(1, 1, 1)
    f3(gv, gv, gv)
    f3(lv, gv, lv)
    f3(pv, 2, gv + 1)
    f3(pp^, ga[k], (-gv))
    f3(ef, gv, ef)
  END p1
  p2 PROCEDURE (pv LONG, pp PT, pr PR, n WORD) RETURNS (r LONG)
  LOCAL
    lv lw LONG
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    f3(eg(gv), ef, lv + gv)
    f4(1, 1, 1, 1)
    f4(gv, gv, gv, gv)
    f4(lv, gv, lv, gv)
    f4(pv, 2, gv + 1, pv)
    f4(pp^, ga[k], (-gv), pp^)
    f4(ef, gv, ef, gv)
    f4(eg(gv), ef, lv + gv, eg(gv))
    f5(1, 1, 1, 1, 1)
    f5(gv, gv, gv, gv, gv)
  END p2
  p3 PROCEDURE (pv LONG, pp PT, pr PR, n WORD) RETURNS (r LONG)
  LOCAL
    lv lw LONG
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    f5(lv, gv, lv, gv, lv)
    f5(pv, 2, gv + 1, pv, 2)
    f5(pp^, ga[k], (-gv), pp^, ga[k])
    f5(ef, gv, ef, gv, ef)
    f5(eg(gv), ef, lv + gv, eg(gv), ef)
    f6(1, 1, 1, 1, 1, 1)
    f6(gv, gv, gv, gv, gv, gv)
    f6(lv, gv, lv, gv, lv, gv)
    f6(pv, 2, gv + 1, pv, 2, gv + 1)
    f6(pp^, ga[k], (-gv), pp^, ga[k], (-gv))
  END p3
  p4 PROCEDURE (pv LONG, pp PT, pr PR, n WORD) RETURNS (r LONG)
  LOCAL
    lv lw LONG
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    f6(ef, gv, ef, gv, ef, gv)
    f6(eg(gv), ef, lv + gv, eg(gv), ef, lv + gv)
    f7(1, 1, 1, 1, 1, 1, 1)
    f7(gv, gv, gv, gv, gv, gv, gv)
    f7(lv, gv, lv, gv, lv, gv, lv)
    f8(1, 1, 1, 1, 1, 1, 1, 1)
    f8(gv, gv, gv, gv, gv, gv, gv, gv)
    f8(lv, gv, lv, gv, lv, gv, lv, gv)
    f9(1, 1, 1, 1, 1, 1, 1, 1, 1)
    f9(gv, gv, gv, gv, gv, gv, gv, gv, gv)
  END p4
  p5 PROCEDURE (pv LONG, pp PT, pr PR, n WORD) RETURNS (r LONG)
  LOCAL
    lv lw LONG
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    f9(lv, gv, lv, gv, lv, gv, lv, gv, lv)
    f10(1, 1, 1, 1, 1, 1, 1, 1, 1, 1)
    f10(gv, gv, gv, gv, gv, gv, gv, gv, gv, gv)
    f10(lv, gv, lv, gv, lv, gv, lv, gv, lv, gv)
  END p5
END n
