a MODULE
TYPE
  PT ^WORD
  AT ARRAY [10 WORD]
  RT RECORD [f0 BYTE f1 WORD f2 WORD f3 AT]
  PR ^RT
  PA ^AT
EXTERNAL
  ev ew WORD
  ea AT
  er RT
  ep PT
  ef PROCEDURE RETURNS (WORD)
  eg PROCEDURE (WORD) RETURNS (WORD)
GLOBAL
  gv gw WORD
  ga AT
  gr RT
  gp PT
INTERNAL
  iv WORD
  k WORD
  kb BYTE
  ki INTEGER
GLOBAL
  p0 PROCEDURE (pv WORD, pp PT, pr PR, n WORD) RETURNS (r WORD)
  LOCAL
    lv lw WORD
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    gv := gv
    gv := lv
    gv := pp^
    gv := la[n]
    gv := 1
    gv := 0
    gv := 100
    gv := ef
    gv := eg(gv)
    gv := gv + 1
    gv := SIZEOF WORD
    ev := gv
    ev := lv
    ev := pp^
  END p0
  p1 PROCEDURE (pv WORD, pp PT, pr PR, n WORD) RETURNS (r WORD)
  LOCAL
    lv lw WORD
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    ev := la[n]
    ev := 1
    ev := 0
    ev := 100
    ev := ef
    ev := eg(gv)
    ev := gv + 1
    ev := SIZEOF WORD
    iv := gv
    iv := lv
    iv := pp^
    iv := la[n]
    iv := 1
    iv := 0
  END p1
  p2 PROCEDURE (pv WORD, pp PT, pr PR, n WORD) RETURNS (r WORD)
  LOCAL
    lv lw WORD
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    iv := 100
    iv := ef
    iv := eg(gv)
    iv := gv + 1
    iv := SIZEOF WORD
    lv := gv
    lv := lv
    lv := pp^
    lv := la[n]
    lv := 1
    lv := 0
    lv := 100
    lv := ef
    lv := eg(gv)
  END p2
  p3 PROCEDURE (pv WORD, pp PT, pr PR, n WORD) RETURNS (r WORD)
  LOCAL
    lv lw WORD
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    lv := gv + 1
    lv := SIZEOF WORD
    pv := gv
    pv := lv
    pv := pp^
    pv := la[n]
    pv := 1
    pv := 0
    pv := 100
    pv := ef
    pv := eg(gv)
    pv := gv + 1
    pv := SIZEOF WORD
    r := gv
  END p3
  p4 PROCEDURE (pv WORD, pp PT, pr PR, n WORD) RETURNS (r WORD)
  LOCAL
    lv lw WORD
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    r := lv
    r := pp^
    r := la[n]
    r := 1
    r := 0
    r := 100
    r := ef
    r := eg(gv)
    r := gv + 1
    r := SIZEOF WORD
    pp^ := gv
    pp^ := lv
    pp^ := pp^
    pp^ := la[n]
  END p4
  p5 PROCEDURE (pv WORD, pp PT, pr PR, n WORD) RETURNS (r WORD)
  LOCAL
    lv lw WORD
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    pp^ := 1
    pp^ := 0
    pp^ := 100
    pp^ := ef
    pp^ := eg(gv)
    pp^ := gv + 1
    pp^ := SIZEOF WORD
    gp^ := gv
    gp^ := lv
    gp^ := pp^
    gp^ := la[n]
    gp^ := 1
    gp^ := 0
    gp^ := 100
  END p5
  p6 PROCEDURE (pv WORD, pp PT, pr PR, n WORD) RETURNS (r WORD)
  LOCAL
    lv lw WORD
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    gp^ := ef
    gp^ := eg(gv)
    gp^ := gv + 1
    gp^ := SIZEOF WORD
    lp^ := gv
    lp^ := lv
    lp^ := pp^
    lp^ := la[n]
    lp^ := 1
    lp^ := 0
    lp^ := 100
    lp^ := ef
    lp^ := eg(gv)
    lp^ := gv + 1
  END p6
  p7 PROCEDURE (pv WORD, pp PT, pr PR, n WORD) RETURNS (r WORD)
  LOCAL
    lv lw WORD
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    lp^ := SIZEOF WORD
    pr^.f1 := gv
    pr^.f1 := lv
    pr^.f1 := pp^
    pr^.f1 := la[n]
    pr^.f1 := 1
    pr^.f1 := 0
    pr^.f1 := 100
    pr^.f1 := ef
    pr^.f1 := eg(gv)
    pr^.f1 := gv + 1
    pr^.f1 := SIZEOF WORD
    ga[0] := gv
    ga[0] := lv
  END p7
  p8 PROCEDURE (pv WORD, pp PT, pr PR, n WORD) RETURNS (r WORD)
  LOCAL
    lv lw WORD
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    ga[0] := pp^
    ga[0] := la[n]
    ga[0] := 1
    ga[0] := 0
    ga[0] := 100
    ga[0] := ef
    ga[0] := eg(gv)
    ga[0] := gv + 1
    ga[0] := SIZEOF WORD
    ga[3] := gv
    ga[3] := lv
    ga[3] := pp^
    ga[3] := la[n]
    ga[3] := 1
  END p8
  p9 PROCEDURE (pv WORD, pp PT, pr PR, n WORD) RETURNS (r WORD)
  LOCAL
    lv lw WORD
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    ga[3] := 0
    ga[3] := 100
    ga[3] := ef
    ga[3] := eg(gv)
    ga[3] := gv + 1
    ga[3] := SIZEOF WORD
    ea[2] := gv
    ea[2] := lv
    ea[2] := pp^
    ea[2] := la[n]
    ea[2] := 1
    ea[2] := 0
    ea[2] := 100
    ea[2] := ef
  END p9
  p10 PROCEDURE (pv WORD, pp PT, pr PR, n WORD) RETURNS (r WORD)
  LOCAL
    lv lw WORD
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    ea[2] := eg(gv)
    ea[2] := gv + 1
    ea[2] := SIZEOF WORD
    la[4] := gv
    la[4] := lv
    la[4] := pp^
    la[4] := la[n]
    la[4] := 1
    la[4] := 0
    la[4] := 100
    la[4] := ef
    la[4] := eg(gv)
    la[4] := gv + 1
    la[4] := SIZEOF WORD
  END p10
  p11 PROCEDURE (pv WORD, pp PT, pr PR, n WORD) RETURNS (r WORD)
  LOCAL
    lv lw WORD
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    ga[k] := gv
    ga[k] := lv
    ga[k] := pp^
    ga[k] := la[n]
    ga[k] := 1
    ga[k] := 0
    ga[k] := 100
    ga[k] := ef
    ga[k] := eg(gv)
    ga[k] := gv + 1
    ga[k] := SIZEOF WORD
    ga[n] := gv
    ga[n] := lv
    ga[n] := pp^
  END p11
  p12 PROCEDURE (pv WORD, pp PT, pr PR, n WORD) RETURNS (r WORD)
  LOCAL
    lv lw WORD
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    ga[n] := la[n]
    ga[n] := 1
    ga[n] := 0
    ga[n] := 100
    ga[n] := ef
    ga[n] := eg(gv)
    ga[n] := gv + 1
    ga[n] := SIZEOF WORD
    la[n] := gv
    la[n] := lv
    la[n] := pp^
    la[n] := la[n]
    la[n] := 1
    la[n] := 0
  END p12
  p13 PROCEDURE (pv WORD, pp PT, pr PR, n WORD) RETURNS (r WORD)
  LOCAL
    lv lw WORD
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    la[n] := 100
    la[n] := ef
    la[n] := eg(gv)
    la[n] := gv + 1
    la[n] := SIZEOF WORD
    ea[kb] := gv
    ea[kb] := lv
    ea[kb] := pp^
    ea[kb] := la[n]
    ea[kb] := 1
    ea[kb] := 0
    ea[kb] := 100
    ea[kb] := ef
    ea[kb] := eg(gv)
  END p13
  p14 PROCEDURE (pv WORD, pp PT, pr PR, n WORD) RETURNS (r WORD)
  LOCAL
    lv lw WORD
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    ea[kb] := gv + 1
    ea[kb] := SIZEOF WORD
    gr.f1 := gv
    gr.f1 := lv
    gr.f1 := pp^
    gr.f1 := la[n]
    gr.f1 := 1
    gr.f1 := 0
    gr.f1 := 100
    gr.f1 := ef
    gr.f1 := eg(gv)
    gr.f1 := gv + 1
    gr.f1 := SIZEOF WORD
    er.f1 := gv
  END p14
  p15 PROCEDURE (pv WORD, pp PT, pr PR, n WORD) RETURNS (r WORD)
  LOCAL
    lv lw WORD
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    er.f1 := lv
    er.f1 := pp^
    er.f1 := la[n]
    er.f1 := 1
    er.f1 := 0
    er.f1 := 100
    er.f1 := ef
    er.f1 := eg(gv)
    er.f1 := gv + 1
    er.f1 := SIZEOF WORD
    lr.f1 := gv
    lr.f1 := lv
    lr.f1 := pp^
    lr.f1 := la[n]
  END p15
  p16 PROCEDURE (pv WORD, pp PT, pr PR, n WORD) RETURNS (r WORD)
  LOCAL
    lv lw WORD
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    lr.f1 := 1
    lr.f1 := 0
    lr.f1 := 100
    lr.f1 := ef
    lr.f1 := eg(gv)
    lr.f1 := gv + 1
    lr.f1 := SIZEOF WORD
    lr.f3[2] := gv
    lr.f3[2] := lv
    lr.f3[2] := pp^
    lr.f3[2] := la[n]
    lr.f3[2] := 1
    lr.f3[2] := 0
    lr.f3[2] := 100
  END p16
  p17 PROCEDURE (pv WORD, pp PT, pr PR, n WORD) RETURNS (r WORD)
  LOCAL
    lv lw WORD
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    lr.f3[2] := ef
    lr.f3[2] := eg(gv)
    lr.f3[2] := gv + 1
    lr.f3[2] := SIZEOF WORD
    pr^.f3[n] := gv
    pr^.f3[n] := lv
    pr^.f3[n] := pp^
    pr^.f3[n] := la[n]
    pr^.f3[n] := 1
    pr^.f3[n] := 0
    pr^.f3[n] := 100
    pr^.f3[n] := ef
    pr^.f3[n] := eg(gv)
    pr^.f3[n] := gv + 1
  END p17
  p18 PROCEDURE (pv WORD, pp PT, pr PR, n WORD) RETURNS (r WORD)
  LOCAL
    lv lw WORD
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    pr^.f3[n] := SIZEOF WORD
  END p18
END a
