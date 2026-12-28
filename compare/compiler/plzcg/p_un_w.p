u MODULE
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
    r := -gv
    r := -ev
    r := -iv
    r := -lv
    r := -pv
    r := -r
    r := -pp^
    r := -gp^
    r := -lp^
    r := -pr^.f1
    r := -ga[0]
    r := -ga[3]
  END p0
  p1 PROCEDURE (pv WORD, pp PT, pr PR, n WORD) RETURNS (r WORD)
  LOCAL
    lv lw WORD
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    r := -ea[2]
    r := -la[4]
    r := -ga[k]
    r := -ga[n]
    r := -la[n]
    r := -ea[kb]
    r := -gr.f1
    r := -er.f1
    r := -ef
    r := NOT gv
    r := NOT ev
    r := NOT iv
  END p1
  p2 PROCEDURE (pv WORD, pp PT, pr PR, n WORD) RETURNS (r WORD)
  LOCAL
    lv lw WORD
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    r := NOT lv
    r := NOT pv
    r := NOT r
    r := NOT pp^
    r := NOT gp^
    r := NOT lp^
    r := NOT pr^.f1
    r := NOT ga[0]
    r := NOT ga[3]
    r := NOT ea[2]
    r := NOT la[4]
    r := NOT ga[k]
  END p2
  p3 PROCEDURE (pv WORD, pp PT, pr PR, n WORD) RETURNS (r WORD)
  LOCAL
    lv lw WORD
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    r := NOT ga[n]
    r := NOT la[n]
    r := NOT ea[kb]
    r := NOT gr.f1
    r := NOT er.f1
    r := NOT ef
    r := -(-gv)
    r := -(-ev)
    r := -(-iv)
    r := -(-lv)
    r := -(-pv)
    r := -(-r)
  END p3
  p4 PROCEDURE (pv WORD, pp PT, pr PR, n WORD) RETURNS (r WORD)
  LOCAL
    lv lw WORD
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    r := -(-pp^)
    r := -(-gp^)
    r := -(-lp^)
    r := -(-pr^.f1)
    r := -(-ga[0])
    r := -(-ga[3])
    r := -(-ea[2])
    r := -(-la[4])
    r := -(-ga[k])
    r := -(-ga[n])
    r := -(-la[n])
    r := -(-ea[kb])
  END p4
  p5 PROCEDURE (pv WORD, pp PT, pr PR, n WORD) RETURNS (r WORD)
  LOCAL
    lv lw WORD
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    r := -(-gr.f1)
    r := -(-er.f1)
    r := -(-ef)
    r := NOT NOT gv
    r := NOT NOT ev
    r := NOT NOT iv
    r := NOT NOT lv
    r := NOT NOT pv
    r := NOT NOT r
    r := NOT NOT pp^
    r := NOT NOT gp^
    r := NOT NOT lp^
  END p5
  p6 PROCEDURE (pv WORD, pp PT, pr PR, n WORD) RETURNS (r WORD)
  LOCAL
    lv lw WORD
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    r := NOT NOT pr^.f1
    r := NOT NOT ga[0]
    r := NOT NOT ga[3]
    r := NOT NOT ea[2]
    r := NOT NOT la[4]
    r := NOT NOT ga[k]
    r := NOT NOT ga[n]
    r := NOT NOT la[n]
    r := NOT NOT ea[kb]
    r := NOT NOT gr.f1
    r := NOT NOT er.f1
    r := NOT NOT ef
  END p6
  p7 PROCEDURE (pv WORD, pp PT, pr PR, n WORD) RETURNS (r WORD)
  LOCAL
    lv lw WORD
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    r := -(gv + lv)
    r := NOT (gv AND 15) OR lv
    r := (gv + lv) * (pv - ew)
    r := ((gv + lv) * (pv - ew)) / (ev + 1)
    r := gv * lv + pv * ew
    r := gv - (lv - (pv - (ew - 1)))
    r := ga[n] + ga[k] * la[n]
    r := ef + ef
    r := ef * ef - ef
    r := eg(gv + 1) + eg(lv)
    r := gv + lv + pv + ew + iv + r
    r := eg(eg(eg(gv)))
  END p7
  p8 PROCEDURE (pv WORD, pp PT, pr PR, n WORD) RETURNS (r WORD)
  LOCAL
    lv lw WORD
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    r := (gv AND 1) + (lv OR 2) XOR pv
    r := gv + (lv + (pv + (ew + (iv + (gv + (lv + pv))))))
    r := pp^ + gp^ + lp^ + pr^.f1
  END p8
END u
