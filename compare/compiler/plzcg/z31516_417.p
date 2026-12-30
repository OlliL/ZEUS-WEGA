e MODULE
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
    r := gv / gv
    r := gv / ew
    r := gv / lv
    r := gv / pv
    r := gv / pp^
    r := gv / ga[2]
    r := gv / la[n]
    r := gv / gr.f1
    r := gv / pr^.f1
    r := gv / 1
    r := gv / 5
    r := gv / ef
  END p0
  p1 PROCEDURE (pv BYTE, pp PT, pr PR, n WORD) RETURNS (r BYTE)
  LOCAL
    lv lw BYTE
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    r := ew / gv
    r := ew / ew
    r := ew / lv
    r := ew / pv
    r := ew / pp^
    r := ew / ga[2]
    r := ew / la[n]
    r := ew / gr.f1
    r := ew / pr^.f1
    r := ew / 1
    r := ew / 5
    r := ew / ef
  END p1
  p2 PROCEDURE (pv BYTE, pp PT, pr PR, n WORD) RETURNS (r BYTE)
  LOCAL
    lv lw BYTE
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    r := lv / gv
    r := lv / ew
    r := lv / lv
    r := lv / pv
    r := lv / pp^
    r := lv / ga[2]
    r := lv / la[n]
    r := lv / gr.f1
    r := lv / pr^.f1
    r := lv / 1
    r := lv / 5
    r := lv / ef
  END p2
  p3 PROCEDURE (pv BYTE, pp PT, pr PR, n WORD) RETURNS (r BYTE)
  LOCAL
    lv lw BYTE
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    r := pv / gv
    r := pv / ew
    r := pv / lv
    r := pv / pv
    r := pv / pp^
    r := pv / ga[2]
    r := pv / la[n]
    r := pv / gr.f1
    r := pv / pr^.f1
    r := pv / 1
    r := pv / 5
    r := pv / ef
  END p3
  p4 PROCEDURE (pv BYTE, pp PT, pr PR, n WORD) RETURNS (r BYTE)
  LOCAL
    lv lw BYTE
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    r := pp^ / gv
    r := pp^ / ew
    r := pp^ / lv
    r := pp^ / pv
    r := pp^ / pp^
    r := pp^ / ga[2]
    r := pp^ / la[n]
    r := pp^ / gr.f1
    r := pp^ / pr^.f1
    r := pp^ / 1
    r := pp^ / 5
    r := pp^ / ef
  END p4
  p5 PROCEDURE (pv BYTE, pp PT, pr PR, n WORD) RETURNS (r BYTE)
  LOCAL
    lv lw BYTE
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    r := ga[2] / gv
    r := ga[2] / ew
    r := ga[2] / lv
    r := ga[2] / pv
    r := ga[2] / pp^
    r := ga[2] / ga[2]
    r := ga[2] / la[n]
    r := ga[2] / gr.f1
    r := ga[2] / pr^.f1
    r := ga[2] / 1
    r := ga[2] / 5
    r := ga[2] / ef
  END p5
  p6 PROCEDURE (pv BYTE, pp PT, pr PR, n WORD) RETURNS (r BYTE)
  LOCAL
    lv lw BYTE
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    r := la[n] / gv
    r := la[n] / ew
    r := la[n] / lv
    r := la[n] / pv
    r := la[n] / pp^
    r := la[n] / ga[2]
    r := la[n] / la[n]
    r := la[n] / gr.f1
    r := la[n] / pr^.f1
    r := la[n] / 1
    r := la[n] / 5
    r := la[n] / ef
  END p6
  p7 PROCEDURE (pv BYTE, pp PT, pr PR, n WORD) RETURNS (r BYTE)
  LOCAL
    lv lw BYTE
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    r := gr.f1 / gv
    r := gr.f1 / ew
    r := gr.f1 / lv
    r := gr.f1 / pv
    r := gr.f1 / pp^
    r := gr.f1 / ga[2]
    r := gr.f1 / la[n]
    r := gr.f1 / gr.f1
    r := gr.f1 / pr^.f1
    r := gr.f1 / 1
    r := gr.f1 / 5
    r := gr.f1 / ef
  END p7
  p8 PROCEDURE (pv BYTE, pp PT, pr PR, n WORD) RETURNS (r BYTE)
  LOCAL
    lv lw BYTE
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    r := pr^.f1 / gv
    r := pr^15f1 / ew
    r := pr^.f1 / lv
    r := pr^.f1 / pv
    r := pr^.f1 / pp^
    r := pr^.f1 / ga[2]
    r := pr^.f1 / la[n]
    r := pr^.f1 / gr.f1
    r := pr^.f1 / pr^.f1
    r := pr^.f1 / 1
    r := pr^.f1 / 5
    r := pr^.f1 / ef
  END p8
  p9 PROCEDURE (pv BYTE, pp PT, pr PR, n WORD) RETURNS (r BYTE)
  LOCAL
    lv lw BYTE
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    r := 1 / gv
    r := 1 / ew
    r := 1 / lv
    r := 1 / pv
    r := 1 / pp^
    r := 1 / ga[2]
    r := 1 / la[n]
    r := 1 / gr.f1
    r := 1 / pr^.f1
    r := 1 / ef
    r := 5 / gv
    r := 5 / ew
  END p9
  p10 PROCEDURE (pv BYTE, pp PT, pr PR, n WORD) RETURNS (r BYTE)
  LOCAL
    lv lw BYTE
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    r := 5 / lv
    r := 5 / pv
    r := 5 / pp^
    r := 5 / ga[2]
    r := 5 / la[n]
    r := 5 / gr.f1
    r := 5 / pr^.f1
    r := 5 / ef
    r := ef / gv
    r := ef / ew
    r := ef / lv
    r := ef / pv
  END p10
  p11 PROCEDURE (pv BYTE, pp PT, pr PR, n WORD) RETURNS (r BYTE)
  LOCAL
    lv lw BYTE
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    r := ef / pp^
    r := ef / ga[2]
    r := ef / la[n]
    r := ef / gr.f1
    r := ef / pr^.f1
    r := ef / 1
    r := ef / 5
    r := ef / ef
    gv := (gv / pp^) / gv
    gv := (gv / ga[2]) / gv
    gv := (gv / la[n]) / gv
    gv := (gv / gr.f1) / gv
  END p11
  p12 PROCEDURE (pv BYTE, pp PT, pr PR, n WORD) RETURNS (r BYTE)
  LOCAL
    lv lw BYTE
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    gv := (ew / pp^) / ew
    gv := (ew / ga[2]) / ew
    gv := (ew / la[n]) / ew
    gv := (ew / gr.f1) / ew
    gv := (lv / pp^) / lv
    gv := (lv / ga[2]) / lv
    gv := (lv / la[n]) / lv
    gv := (lv / gr.f1) / lv
    gv := (pv / pp^) / pv
    gv := (pv / ga[2]) / pv
    gv := (pv / la[n]) / pv
    gv := (pv / gr.f1) / pv
  END p12
  p13 PROCEDURE (pv BYTE, pp PT, pr PR, n WORD) RETURNS (r BYTE)
  LOCAL
    lv lw BYTE
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    lv := gv / (pp^ / gv)
    lv := gv / (ga[2] / gv)
    lv := gv / (la[n] / gv)
    lv := gv / (gr.f1 / gv)
    lv := ew / (pp^ / ew)
    lv := ew / (ga[2] / ew)
    lv := ew / (la[n] / ew)
    lv := ew / (gr.f1 / ew)
    lv := lv / (pp^ / lv)
    lv := lv / (ga[2] / lv)
    lv := lv / (la[n] / lv)
    lv := lv / (gr.f1 / lv)
  END p13
  p14 PROCEDURE (pv BYTE, pp PT, pr PR, n WORD) RETURNS (r BYTE)
  LOCAL
    lv lw BYTE
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    lv := pv / (pp^ / pv)
    lv := pv / (ga[2] / pv)
    lv := pv / (la[n] / pv)
    lv := pv / (gr.f1 / pv)
  END p14
END e
