c MODULE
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
  xb BYTE
  xs SHORT_INTEGER
  xw WORD
  xi INTEGER
  xl LONG
  xj LONG_INTEGER
GLOBAL
  p0 PROCEDURE (pv LONG, pp PT, pr PR, n WORD) RETURNS (r LONG)
  LOCAL
    lv lw LONG
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    xb := BYTE gv
    xb := BYTE ev
    xb := BYTE lv
    xb := BYTE pv
    xb := BYTE pp^
    xb := BYTE ga[3]
    xb := BYTE la[n]
    xb := BYTE gr.f1
    xb := BYTE pr^.f1
    xb := BYTE ef
    xb := BYTE eg(gv)
    xb := BYTE (gv + lv)
  END p0
  p1 PROCEDURE (pv LONG, pp PT, pr PR, n WORD) RETURNS (r LONG)
  LOCAL
    lv lw LONG
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    xb := BYTE (gv * 3)
    xb := BYTE 1
    xb := BYTE 200
    xb := BYTE (-1)
    xb := BYTE gv + BYTE lv
    xb := BYTE (BYTE pv)
    xs := SHORT_INTEGER gv
    xs := SHORT_INTEGER ev
    xs := SHORT_INTEGER lv
    xs := SHORT_INTEGER pv
    xs := SHORT_INTEGER pp^
    xs := SHORT_INTEGER ga[3]
  END p1
  p2 PROCEDURE (pv LONG, pp PT, pr PR, n WORD) RETURNS (r LONG)
  LOCAL
    lv lw LONG
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    xs := SHORT_INTEGER la[n]
    xs := SHORT_INTEGER gr.f1
    xs := SHORT_INTEGER pr^.f1
    xs := SHORT_INTEGER ef
    xs := SHORT_INTEGER eg(gv)
    xs := SHORT_INTEGER (gv + lv)
    xs := SHORT_INTEGER (gv * 3)
    xs := SHORT_INTEGER 1
    xs := SHORT_INTEGER 200
    xs := SHORT_INTEGER (-1)
    xs := SHORT_INTEGER gv + SHORT_INTEGER lv
    xs := SHORT_INTEGER (SHORT_INTEGER pv)
  END p2
  p3 PROCEDURE (pv LONG, pp PT, pr PR, n WORD) RETURNS (r LONG)
  LOCAL
    lv lw LONG
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    xw := WORD gv
    xw := WORD ev
    xw := WORD lv
    xw := WORD pv
    xw := WORD pp^
    xw := WORD ga[3]
    xw := WORD la[n]
    xw := WORD gr.f1
    xw := WORD pr^.f1
    xw := WORD ef
    xw := WORD eg(gv)
    xw := WORD (gv + lv)
  END p3
  p4 PROCEDURE (pv LONG, pp PT, pr PR, n WORD) RETURNS (r LONG)
  LOCAL
    lv lw LONG
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    xw := WORD (gv * 3)
    xw := WORD 1
    xw := WORD 200
    xw := WORD (-1)
    xw := WORD gv + WORD lv
    xw := WORD (WORD pv)
    xi := INTEGER gv
    xi := INTEGER ev
    xi := INTEGER lv
    xi := INTEGER pv
    xi := INTEGER pp^
    xi := INTEGER ga[3]
  END p4
  p5 PROCEDURE (pv LONG, pp PT, pr PR, n WORD) RETURNS (r LONG)
  LOCAL
    lv lw LONG
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    xi := INTEGER la[n]
    xi := INTEGER gr.f1
    xi := INTEGER pr^.f1
    xi := INTEGER ef
    xi := INTEGER eg(gv)
    xi := INTEGER (gv + lv)
    xi := INTEGER (gv * 3)
    xi := INTEGER 1
    xi := INTEGER 200
    xi := INTEGER (-1)
    xi := INTEGER gv + INTEGER lv
    xi := INTEGER (INTEGER pv)
  END p5
  p6 PROCEDURE (pv LONG, pp PT, pr PR, n WORD) RETURNS (r LONG)
  LOCAL
    lv lw LONG
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    xl := LONG gv
    xl := LONG ev
    xl := LONG lv
    xl := LONG pv
    xl := LONG pp^
    xl := LONG ga[3]
    xl := LONG la[n]
    xl := LONG gr.f1
    xl := LONG pr^.f1
    xl := LONG ef
    xl := LONG eg(gv)
    xl := LONG (gv + lv)
  END p6
  p7 PROCEDURE (pv LONG, pp PT, pr PR, n WORD) RETURNS (r LONG)
  LOCAL
    lv lw LONG
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    xl := LONG (gv * 3)
    xl := LONG 1
    xl := LONG 200
    xl := LONG (-1)
    xl := LONG gv + LONG lv
    xl := LONG (LONG pv)
    xj := LONG_INTEGER gv
    xj := LONG_INTEGER ev
    xj := LONG_INTEGER lv
    xj := LONG_INTEGER pv
    xj := LONG_INTEGER pp^
    xj := LONG_INTEGER ga[3]
  END p7
  p8 PROCEDURE (pv LONG, pp PT, pr PR, n WORD) RETURNS (r LONG)
  LOCAL
    lv lw LONG
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    xj := LONG_INTEGER la[n]
    xj := LONG_INTEGER gr.f1
    xj := LONG_INTEGER pr^.f1
    xj := LONG_INTEGER ef
    xj := LONG_INTEGER eg(gv)
    xj := LONG_INTEGER (gv + lv)
    xj := LONG_INTEGER (gv * 3)
    xj := LONG_INTEGER 1
    xj := LONG_INTEGER 200
    xj := LONG_INTEGER (-1)
    xj := LONG_INTEGER gv + LONG_INTEGER lv
    xj := LONG_INTEGER (LONG_INTEGER pv)
  END p8
  p9 PROCEDURE (pv LONG, pp PT, pr PR, n WORD) RETURNS (r LONG)
  LOCAL
    lv lw LONG
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    xb := BYTE (BYTE gv)
    xs := SHORT_INTEGER (BYTE gv)
    xw := WORD (BYTE gv)
    xi := INTEGER (BYTE gv)
    xl := LONG (BYTE gv)
    xj := LONG_INTEGER (BYTE gv)
    xb := BYTE (SHORT_INTEGER gv)
    xs := SHORT_INTEGER (SHORT_INTEGER gv)
    xw := WORD (SHORT_INTEGER gv)
    xi := INTEGER (SHORT_INTEGER gv)
    xl := LONG (SHORT_INTEGER gv)
    xj := LONG_INTEGER (SHORT_INTEGER gv)
  END p9
  p10 PROCEDURE (pv LONG, pp PT, pr PR, n WORD) RETURNS (r LONG)
  LOCAL
    lv lw LONG
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    xb := BYTE (WORD gv)
    xs := SHORT_INTEGER (WORD gv)
    xw := WORD (WORD gv)
    xi := INTEGER (WORD gv)
    xl := LONG (WORD gv)
    xj := LONG_INTEGER (WORD gv)
    xb := BYTE (INTEGER gv)
    xs := SHORT_INTEGER (INTEGER gv)
    xw := WORD (INTEGER gv)
    xi := INTEGER (INTEGER gv)
    xl := LONG (INTEGER gv)
    xj := LONG_INTEGER (INTEGER gv)
  END p10
  p11 PROCEDURE (pv LONG, pp PT, pr PR, n WORD) RETURNS (r LONG)
  LOCAL
    lv lw LONG
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    xb := BYTE (LONG gv)
    xs := SHORT_INTEGER (LONG gv)
    xw := WORD (LONG gv)
    xi := INTEGER (LONG gv)
    xl := LONG (LONG gv)
    xj := LONG_INTEGER (LONG gv)
    xb := BYTE (LONG_INTEGER gv)
    xs := SHORT_INTEGER (LONG_INTEGER gv)
    xw := WORD (LONG_INTEGER gv)
    xi := INTEGER (LONG_INTEGER gv)
    xl := LONG (LONG_INTEGER gv)
    xj := LONG_INTEGER (LONG_INTEGER gv)
  END p11
END c
