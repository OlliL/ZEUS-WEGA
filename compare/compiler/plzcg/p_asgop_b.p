a MODULE
TYPE
  PT ^BYTE
  AT ARRAY [10 BYTE]
  RT RECORD [f0 BYTE f1 BYTE f2 WORD f3 AT]
  PR ^RT
  PA ^AT
EXTERNAL
  ev ew BYTE
  ea AT
  er RT
  ep PT
  ef PROCEDURE RETURNS (BYTE)
  eg PROCEDURE (BYTE) RETURNS (BYTE)
GLOBAL
  gv gw BYTE
  ga AT
  gr RT
  gp PT
INTERNAL
  iv BYTE
  k WORD
  kb BYTE
  ki INTEGER
GLOBAL
  p0 PROCEDURE (pv BYTE, pp PT, pr PR, n WORD) RETURNS (r BYTE)
  LOCAL
    lv lw BYTE
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    gv += 1
    gv += 2
    gv += 16
    gv += 17
    gv += 0
    gv += gv
    gv += lv
    gv += pp^
    gv += ef
    gv += gv + lv
    ev += 1
    ev += 2
    ev += 16
    ev += 17
  END p0
  p1 PROCEDURE (pv BYTE, pp PT, pr PR, n WORD) RETURNS (r BYTE)
  LOCAL
    lv lw BYTE
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    ev += 0
    ev += gv
    ev += lv
    ev += pp^
    ev += ef
    ev += gv + lv
    iv += 1
    iv += 2
    iv += 16
    iv += 17
    iv += 0
    iv += gv
    iv += lv
    iv += pp^
  END p1
  p2 PROCEDURE (pv BYTE, pp PT, pr PR, n WORD) RETURNS (r BYTE)
  LOCAL
    lv lw BYTE
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    iv += ef
    iv += gv + lv
    lv += 1
    lv += 2
    lv += 16
    lv += 17
    lv += 0
    lv += gv
    lv += lv
    lv += pp^
    lv += ef
    lv += gv + lv
    pv += 1
    pv += 2
  END p2
  p3 PROCEDURE (pv BYTE, pp PT, pr PR, n WORD) RETURNS (r BYTE)
  LOCAL
    lv lw BYTE
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    pv += 16
    pv += 17
    pv += 0
    pv += gv
    pv += lv
    pv += pp^
    pv += ef
    pv += gv + lv
    r += 1
    r += 2
    r += 16
    r += 17
    r += 0
    r += gv
  END p3
  p4 PROCEDURE (pv BYTE, pp PT, pr PR, n WORD) RETURNS (r BYTE)
  LOCAL
    lv lw BYTE
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    r += lv
    r += pp^
    r += ef
    r += gv + lv
    pp^ += 1
    pp^ += 2
    pp^ += 16
    pp^ += 17
    pp^ += 0
    pp^ += gv
    pp^ += lv
    pp^ += pp^
    pp^ += ef
    pp^ += gv + lv
  END p4
  p5 PROCEDURE (pv BYTE, pp PT, pr PR, n WORD) RETURNS (r BYTE)
  LOCAL
    lv lw BYTE
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    gp^ += 1
    gp^ += 2
    gp^ += 16
    gp^ += 17
    gp^ += 0
    gp^ += gv
    gp^ += lv
    gp^ += pp^
    gp^ += ef
    gp^ += gv + lv
    lp^ += 1
    lp^ += 2
    lp^ += 16
    lp^ += 17
  END p5
  p6 PROCEDURE (pv BYTE, pp PT, pr PR, n WORD) RETURNS (r BYTE)
  LOCAL
    lv lw BYTE
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    lp^ += 0
    lp^ += gv
    lp^ += lv
    lp^ += pp^
    lp^ += ef
    lp^ += gv + lv
    pr^.f1 += 1
    pr^.f1 += 2
    pr^.f1 += 16
    pr^.f1 += 17
    pr^.f1 += 0
    pr^.f1 += gv
    pr^.f1 += lv
    pr^.f1 += pp^
  END p6
  p7 PROCEDURE (pv BYTE, pp PT, pr PR, n WORD) RETURNS (r BYTE)
  LOCAL
    lv lw BYTE
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    pr^.f1 += ef
    pr^.f1 += gv + lv
    ga[0] += 1
    ga[0] += 2
    ga[0] += 16
    ga[0] += 17
    ga[0] += 0
    ga[0] += gv
    ga[0] += lv
    ga[0] += pp^
    ga[0] += ef
    ga[0] += gv + lv
    ga[3] += 1
    ga[3] += 2
  END p7
  p8 PROCEDURE (pv BYTE, pp PT, pr PR, n WORD) RETURNS (r BYTE)
  LOCAL
    lv lw BYTE
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    ga[3] += 16
    ga[3] += 17
    ga[3] += 0
    ga[3] += gv
    ga[3] += lv
    ga[3] += pp^
    ga[3] += ef
    ga[3] += gv + lv
    ea[2] += 1
    ea[2] += 2
    ea[2] += 16
    ea[2] += 17
    ea[2] += 0
    ea[2] += gv
  END p8
  p9 PROCEDURE (pv BYTE, pp PT, pr PR, n WORD) RETURNS (r BYTE)
  LOCAL
    lv lw BYTE
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    ea[2] += lv
    ea[2] += pp^
    ea[2] += ef
    ea[2] += gv + lv
    la[4] += 1
    la[4] += 2
    la[4] += 16
    la[4] += 17
    la[4] += 0
    la[4] += gv
    la[4] += lv
    la[4] += pp^
    la[4] += ef
    la[4] += gv + lv
  END p9
  p10 PROCEDURE (pv BYTE, pp PT, pr PR, n WORD) RETURNS (r BYTE)
  LOCAL
    lv lw BYTE
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    ga[k] += 1
    ga[k] += 2
    ga[k] += 16
    ga[k] += 17
    ga[k] += 0
    ga[k] += gv
    ga[k] += lv
    ga[k] += pp^
    ga[k] += ef
    ga[k] += gv + lv
    ga[n] += 1
    ga[n] += 2
    ga[n] += 16
    ga[n] += 17
  END p10
  p11 PROCEDURE (pv BYTE, pp PT, pr PR, n WORD) RETURNS (r BYTE)
  LOCAL
    lv lw BYTE
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    ga[n] += 0
    ga[n] += gv
    ga[n] += lv
    ga[n] += pp^
    ga[n] += ef
    ga[n] += gv + lv
    la[n] += 1
    la[n] += 2
    la[n] += 16
    la[n] += 17
    la[n] += 0
    la[n] += gv
    la[n] += lv
    la[n] += pp^
  END p11
  p12 PROCEDURE (pv BYTE, pp PT, pr PR, n WORD) RETURNS (r BYTE)
  LOCAL
    lv lw BYTE
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    la[n] += ef
    la[n] += gv + lv
    ea[kb] += 1
    ea[kb] += 2
    ea[kb] += 16
    ea[kb] += 17
    ea[kb] += 0
    ea[kb] += gv
    ea[kb] += lv
    ea[kb] += pp^
    ea[kb] += ef
    ea[kb] += gv + lv
    gr.f1 += 1
    gr.f1 += 2
  END p12
  p13 PROCEDURE (pv BYTE, pp PT, pr PR, n WORD) RETURNS (r BYTE)
  LOCAL
    lv lw BYTE
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    gr.f1 += 16
    gr.f1 += 17
    gr.f1 += 0
    gr.f1 += gv
    gr.f1 += lv
    gr.f1 += pp^
    gr.f1 += ef
    gr.f1 += gv + lv
    er.f1 += 1
    er.f1 += 2
    er.f1 += 16
    er.f1 += 17
    er.f1 += 0
    er.f1 += gv
  END p13
  p14 PROCEDURE (pv BYTE, pp PT, pr PR, n WORD) RETURNS (r BYTE)
  LOCAL
    lv lw BYTE
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    er.f1 += lv
    er.f1 += pp^
    er.f1 += ef
    er.f1 += gv + lv
    lr.f1 += 1
    lr.f1 += 2
    lr.f1 += 16
    lr.f1 += 17
    lr.f1 += 0
    lr.f1 += gv
    lr.f1 += lv
    lr.f1 += pp^
    lr.f1 += ef
    lr.f1 += gv + lv
  END p14
  p15 PROCEDURE (pv BYTE, pp PT, pr PR, n WORD) RETURNS (r BYTE)
  LOCAL
    lv lw BYTE
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    lr.f3[2] += 1
    lr.f3[2] += 2
    lr.f3[2] += 16
    lr.f3[2] += 17
    lr.f3[2] += 0
    lr.f3[2] += gv
    lr.f3[2] += lv
    lr.f3[2] += pp^
    lr.f3[2] += ef
    lr.f3[2] += gv + lv
    pr^.f3[n] += 1
    pr^.f3[n] += 2
    pr^.f3[n] += 16
    pr^.f3[n] += 17
  END p15
  p16 PROCEDURE (pv BYTE, pp PT, pr PR, n WORD) RETURNS (r BYTE)
  LOCAL
    lv lw BYTE
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    pr^.f3[n] += 0
    pr^.f3[n] += gv
    pr^.f3[n] += lv
    pr^.f3[n] += pp^
    pr^.f3[n] += ef
    pr^.f3[n] += gv + lv
    gv -= 1
    gv -= 2
    gv -= 16
    gv -= 17
    gv -= 0
    gv -= gv
    gv -= lv
    gv -= pp^
  END p16
  p17 PROCEDURE (pv BYTE, pp PT, pr PR, n WORD) RETURNS (r BYTE)
  LOCAL
    lv lw BYTE
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    gv -= ef
    gv -= gv + lv
    ev -= 1
    ev -= 2
    ev -= 16
    ev -= 17
    ev -= 0
    ev -= gv
    ev -= lv
    ev -= pp^
    ev -= ef
    ev -= gv + lv
    iv -= 1
    iv -= 2
  END p17
  p18 PROCEDURE (pv BYTE, pp PT, pr PR, n WORD) RETURNS (r BYTE)
  LOCAL
    lv lw BYTE
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    iv -= 16
    iv -= 17
    iv -= 0
    iv -= gv
    iv -= lv
    iv -= pp^
    iv -= ef
    iv -= gv + lv
    lv -= 1
    lv -= 2
    lv -= 16
    lv -= 17
    lv -= 0
    lv -= gv
  END p18
  p19 PROCEDURE (pv BYTE, pp PT, pr PR, n WORD) RETURNS (r BYTE)
  LOCAL
    lv lw BYTE
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    lv -= lv
    lv -= pp^
    lv -= ef
    lv -= gv + lv
    pv -= 1
    pv -= 2
    pv -= 16
    pv -= 17
    pv -= 0
    pv -= gv
    pv -= lv
    pv -= pp^
    pv -= ef
    pv -= gv + lv
  END p19
  p20 PROCEDURE (pv BYTE, pp PT, pr PR, n WORD) RETURNS (r BYTE)
  LOCAL
    lv lw BYTE
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    r -= 1
    r -= 2
    r -= 16
    r -= 17
    r -= 0
    r -= gv
    r -= lv
    r -= pp^
    r -= ef
    r -= gv + lv
    pp^ -= 1
    pp^ -= 2
    pp^ -= 16
    pp^ -= 17
  END p20
  p21 PROCEDURE (pv BYTE, pp PT, pr PR, n WORD) RETURNS (r BYTE)
  LOCAL
    lv lw BYTE
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    pp^ -= 0
    pp^ -= gv
    pp^ -= lv
    pp^ -= pp^
    pp^ -= ef
    pp^ -= gv + lv
    gp^ -= 1
    gp^ -= 2
    gp^ -= 16
    gp^ -= 17
    gp^ -= 0
    gp^ -= gv
    gp^ -= lv
    gp^ -= pp^
  END p21
  p22 PROCEDURE (pv BYTE, pp PT, pr PR, n WORD) RETURNS (r BYTE)
  LOCAL
    lv lw BYTE
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    gp^ -= ef
    gp^ -= gv + lv
    lp^ -= 1
    lp^ -= 2
    lp^ -= 16
    lp^ -= 17
    lp^ -= 0
    lp^ -= gv
    lp^ -= lv
    lp^ -= pp^
    lp^ -= ef
    lp^ -= gv + lv
    pr^.f1 -= 1
    pr^.f1 -= 2
  END p22
  p23 PROCEDURE (pv BYTE, pp PT, pr PR, n WORD) RETURNS (r BYTE)
  LOCAL
    lv lw BYTE
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    pr^.f1 -= 16
    pr^.f1 -= 17
    pr^.f1 -= 0
    pr^.f1 -= gv
    pr^.f1 -= lv
    pr^.f1 -= pp^
    pr^.f1 -= ef
    pr^.f1 -= gv + lv
    ga[0] -= 1
    ga[0] -= 2
    ga[0] -= 16
    ga[0] -= 17
    ga[0] -= 0
    ga[0] -= gv
  END p23
  p24 PROCEDURE (pv BYTE, pp PT, pr PR, n WORD) RETURNS (r BYTE)
  LOCAL
    lv lw BYTE
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    ga[0] -= lv
    ga[0] -= pp^
    ga[0] -= ef
    ga[0] -= gv + lv
    ga[3] -= 1
    ga[3] -= 2
    ga[3] -= 16
    ga[3] -= 17
    ga[3] -= 0
    ga[3] -= gv
    ga[3] -= lv
    ga[3] -= pp^
    ga[3] -= ef
    ga[3] -= gv + lv
  END p24
  p25 PROCEDURE (pv BYTE, pp PT, pr PR, n WORD) RETURNS (r BYTE)
  LOCAL
    lv lw BYTE
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    ea[2] -= 1
    ea[2] -= 2
    ea[2] -= 16
    ea[2] -= 17
    ea[2] -= 0
    ea[2] -= gv
    ea[2] -= lv
    ea[2] -= pp^
    ea[2] -= ef
    ea[2] -= gv + lv
    la[4] -= 1
    la[4] -= 2
    la[4] -= 16
    la[4] -= 17
  END p25
  p26 PROCEDURE (pv BYTE, pp PT, pr PR, n WORD) RETURNS (r BYTE)
  LOCAL
    lv lw BYTE
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    la[4] -= 0
    la[4] -= gv
    la[4] -= lv
    la[4] -= pp^
    la[4] -= ef
    la[4] -= gv + lv
    ga[k] -= 1
    ga[k] -= 2
    ga[k] -= 16
    ga[k] -= 17
    ga[k] -= 0
    ga[k] -= gv
    ga[k] -= lv
    ga[k] -= pp^
  END p26
  p27 PROCEDURE (pv BYTE, pp PT, pr PR, n WORD) RETURNS (r BYTE)
  LOCAL
    lv lw BYTE
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    ga[k] -= ef
    ga[k] -= gv + lv
    ga[n] -= 1
    ga[n] -= 2
    ga[n] -= 16
    ga[n] -= 17
    ga[n] -= 0
    ga[n] -= gv
    ga[n] -= lv
    ga[n] -= pp^
    ga[n] -= ef
    ga[n] -= gv + lv
    la[n] -= 1
    la[n] -= 2
  END p27
  p28 PROCEDURE (pv BYTE, pp PT, pr PR, n WORD) RETURNS (r BYTE)
  LOCAL
    lv lw BYTE
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    la[n] -= 16
    la[n] -= 17
    la[n] -= 0
    la[n] -= gv
    la[n] -= lv
    la[n] -= pp^
    la[n] -= ef
    la[n] -= gv + lv
    ea[kb] -= 1
    ea[kb] -= 2
    ea[kb] -= 16
    ea[kb] -= 17
    ea[kb] -= 0
    ea[kb] -= gv
  END p28
  p29 PROCEDURE (pv BYTE, pp PT, pr PR, n WORD) RETURNS (r BYTE)
  LOCAL
    lv lw BYTE
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    ea[kb] -= lv
    ea[kb] -= pp^
    ea[kb] -= ef
    ea[kb] -= gv + lv
    gr.f1 -= 1
    gr.f1 -= 2
    gr.f1 -= 16
    gr.f1 -= 17
    gr.f1 -= 0
    gr.f1 -= gv
    gr.f1 -= lv
    gr.f1 -= pp^
    gr.f1 -= ef
    gr.f1 -= gv + lv
  END p29
  p30 PROCEDURE (pv BYTE, pp PT, pr PR, n WORD) RETURNS (r BYTE)
  LOCAL
    lv lw BYTE
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    er.f1 -= 1
    er.f1 -= 2
    er.f1 -= 16
    er.f1 -= 17
    er.f1 -= 0
    er.f1 -= gv
    er.f1 -= lv
    er.f1 -= pp^
    er.f1 -= ef
    er.f1 -= gv + lv
    lr.f1 -= 1
    lr.f1 -= 2
    lr.f1 -= 16
    lr.f1 -= 17
  END p30
  p31 PROCEDURE (pv BYTE, pp PT, pr PR, n WORD) RETURNS (r BYTE)
  LOCAL
    lv lw BYTE
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    lr.f1 -= 0
    lr.f1 -= gv
    lr.f1 -= lv
    lr.f1 -= pp^
    lr.f1 -= ef
    lr.f1 -= gv + lv
    lr.f3[2] -= 1
    lr.f3[2] -= 2
    lr.f3[2] -= 16
    lr.f3[2] -= 17
    lr.f3[2] -= 0
    lr.f3[2] -= gv
    lr.f3[2] -= lv
    lr.f3[2] -= pp^
  END p31
  p32 PROCEDURE (pv BYTE, pp PT, pr PR, n WORD) RETURNS (r BYTE)
  LOCAL
    lv lw BYTE
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    lr.f3[2] -= ef
    lr.f3[2] -= gv + lv
    pr^.f3[n] -= 1
    pr^.f3[n] -= 2
    pr^.f3[n] -= 16
    pr^.f3[n] -= 17
    pr^.f3[n] -= 0
    pr^.f3[n] -= gv
    pr^.f3[n] -= lv
    pr^.f3[n] -= pp^
    pr^.f3[n] -= ef
    pr^.f3[n] -= gv + lv
  END p32
END a
