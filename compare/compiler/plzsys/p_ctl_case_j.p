c MODULE
TYPE
  PT ^LONG_INTEGER
  AT ARRAY [10 LONG_INTEGER]
  RT RECORD [f0 BYTE f1 LONG_INTEGER f2 WORD f3 AT]
  PR ^RT
  PA ^AT
EXTERNAL
  ev ew LONG_INTEGER
  ea AT
  er RT
  ep PT
  ef PROCEDURE RETURNS (LONG_INTEGER)
  eg PROCEDURE (LONG_INTEGER) RETURNS (LONG_INTEGER)
GLOBAL
  gv gw LONG_INTEGER
  ga AT
  gr RT
  gp PT
INTERNAL
  iv LONG_INTEGER
  k WORD
  kb BYTE
  ki INTEGER
GLOBAL
  p0 PROCEDURE (pv LONG_INTEGER, pp PT, pr PR, n WORD) RETURNS (r LONG_INTEGER)
  LOCAL
    lv lw LONG_INTEGER
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    IF gv
    CASE 0 THEN c := 0
    ELSE c := 255
    FI
  END p0
  p1 PROCEDURE (pv LONG_INTEGER, pp PT, pr PR, n WORD) RETURNS (r LONG_INTEGER)
  LOCAL
    lv lw LONG_INTEGER
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    IF lv + 1
    CASE 0 THEN c := 1
    CASE 30000 29999 THEN c := 2
    FI
  END p1
  p2 PROCEDURE (pv LONG_INTEGER, pp PT, pr PR, n WORD) RETURNS (r LONG_INTEGER)
  LOCAL
    lv lw LONG_INTEGER
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    IF gv
    CASE 0 THEN c := 0
    CASE 7 THEN c := 1
    ELSE c := 255
    FI
  END p2
  p3 PROCEDURE (pv LONG_INTEGER, pp PT, pr PR, n WORD) RETURNS (r LONG_INTEGER)
  LOCAL
    lv lw LONG_INTEGER
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    IF lv + 1
    CASE 0 7 THEN c := 1
    CASE 30000 29999 THEN c := 2
    FI
  END p3
  p4 PROCEDURE (pv LONG_INTEGER, pp PT, pr PR, n WORD) RETURNS (r LONG_INTEGER)
  LOCAL
    lv lw LONG_INTEGER
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    IF gv
    CASE 0 THEN c := 0
    CASE 7 THEN c := 1
    CASE 14 THEN c := 2
    ELSE c := 255
    FI
  END p4
  p5 PROCEDURE (pv LONG_INTEGER, pp PT, pr PR, n WORD) RETURNS (r LONG_INTEGER)
  LOCAL
    lv lw LONG_INTEGER
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    IF lv + 1
    CASE 0 7 14 THEN c := 1
    CASE 30000 29999 THEN c := 2
    FI
  END p5
  p6 PROCEDURE (pv LONG_INTEGER, pp PT, pr PR, n WORD) RETURNS (r LONG_INTEGER)
  LOCAL
    lv lw LONG_INTEGER
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    IF gv
    CASE 0 THEN c := 0
    CASE 7 THEN c := 1
    CASE 14 THEN c := 2
    CASE 21 THEN c := 3
    CASE 28 THEN c := 4
    ELSE c := 255
    FI
  END p6
  p7 PROCEDURE (pv LONG_INTEGER, pp PT, pr PR, n WORD) RETURNS (r LONG_INTEGER)
  LOCAL
    lv lw LONG_INTEGER
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    IF lv + 1
    CASE 0 7 14 21 28 THEN c := 1
    CASE 30000 29999 THEN c := 2
    FI
  END p7
  p8 PROCEDURE (pv LONG_INTEGER, pp PT, pr PR, n WORD) RETURNS (r LONG_INTEGER)
  LOCAL
    lv lw LONG_INTEGER
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    IF gv
    CASE 0 THEN c := 0
    CASE 7 THEN c := 1
    CASE 14 THEN c := 2
    CASE 21 THEN c := 3
    CASE 28 THEN c := 4
    CASE 35 THEN c := 5
    CASE 42 THEN c := 6
    CASE 49 THEN c := 7
    CASE 56 THEN c := 8
    ELSE c := 255
    FI
  END p8
  p9 PROCEDURE (pv LONG_INTEGER, pp PT, pr PR, n WORD) RETURNS (r LONG_INTEGER)
  LOCAL
    lv lw LONG_INTEGER
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    IF lv + 1
    CASE 0 7 14 21 28 35 42 49 56 THEN c := 1
    CASE 30000 29999 THEN c := 2
    FI
  END p9
  p10 PROCEDURE (pv LONG_INTEGER, pp PT, pr PR, n WORD) RETURNS (r LONG_INTEGER)
  LOCAL
    lv lw LONG_INTEGER
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    IF gv
    CASE 0 THEN c := 0
    CASE 7 THEN c := 1
    CASE 14 THEN c := 2
    CASE 21 THEN c := 3
    CASE 28 THEN c := 4
    CASE 35 THEN c := 5
    CASE 42 THEN c := 6
    CASE 49 THEN c := 7
    CASE 56 THEN c := 8
    CASE 63 THEN c := 9
    CASE 70 THEN c := 10
    CASE 77 THEN c := 11
    CASE 84 THEN c := 12
    CASE 91 THEN c := 13
    ELSE c := 255
    FI
  END p10
  p11 PROCEDURE (pv LONG_INTEGER, pp PT, pr PR, n WORD) RETURNS (r LONG_INTEGER)
  LOCAL
    lv lw LONG_INTEGER
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    IF lv + 1
    CASE 0 7 14 21 28 35 42 49 56 63 70 77 84 91 THEN c := 1
    CASE 30000 29999 THEN c := 2
    FI
  END p11
  p12 PROCEDURE (pv LONG_INTEGER, pp PT, pr PR, n WORD) RETURNS (r LONG_INTEGER)
  LOCAL
    lv lw LONG_INTEGER
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    IF gv
    CASE 0 THEN c := 0
    CASE 7 THEN c := 1
    CASE 14 THEN c := 2
    CASE 21 THEN c := 3
    CASE 28 THEN c := 4
    CASE 35 THEN c := 5
    CASE 42 THEN c := 6
    CASE 49 THEN c := 7
    CASE 56 THEN c := 8
    CASE 63 THEN c := 9
    CASE 70 THEN c := 10
    CASE 77 THEN c := 11
    CASE 84 THEN c := 12
    CASE 91 THEN c := 13
    CASE 1 THEN c := 14
    ELSE c := 255
    FI
  END p12
  p13 PROCEDURE (pv LONG_INTEGER, pp PT, pr PR, n WORD) RETURNS (r LONG_INTEGER)
  LOCAL
    lv lw LONG_INTEGER
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    IF lv + 1
    CASE 0 7 14 21 28 35 42 49 56 63 70 77 84 91 1 THEN c := 1
    CASE 30000 29999 THEN c := 2
    FI
  END p13
  p14 PROCEDURE (pv LONG_INTEGER, pp PT, pr PR, n WORD) RETURNS (r LONG_INTEGER)
  LOCAL
    lv lw LONG_INTEGER
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    IF gv
    CASE 0 THEN c := 0
    CASE 7 THEN c := 1
    CASE 14 THEN c := 2
    CASE 21 THEN c := 3
    CASE 28 THEN c := 4
    CASE 35 THEN c := 5
    CASE 42 THEN c := 6
    CASE 49 THEN c := 7
    CASE 56 THEN c := 8
    CASE 63 THEN c := 9
    CASE 70 THEN c := 10
    CASE 77 THEN c := 11
    CASE 84 THEN c := 12
    CASE 91 THEN c := 13
    CASE 1 THEN c := 14
    CASE 8 THEN c := 15
    ELSE c := 255
    FI
  END p14
  p15 PROCEDURE (pv LONG_INTEGER, pp PT, pr PR, n WORD) RETURNS (r LONG_INTEGER)
  LOCAL
    lv lw LONG_INTEGER
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    IF lv + 1
    CASE 0 7 14 21 28 35 42 49 56 63 70 77 84 91 1 8 THEN c := 1
    CASE 30000 29999 THEN c := 2
    FI
  END p15
  p16 PROCEDURE (pv LONG_INTEGER, pp PT, pr PR, n WORD) RETURNS (r LONG_INTEGER)
  LOCAL
    lv lw LONG_INTEGER
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    IF gv
    CASE 0 THEN c := 0
    CASE 7 THEN c := 1
    CASE 14 THEN c := 2
    CASE 21 THEN c := 3
    CASE 28 THEN c := 4
    CASE 35 THEN c := 5
    CASE 42 THEN c := 6
    CASE 49 THEN c := 7
    CASE 56 THEN c := 8
    CASE 63 THEN c := 9
    CASE 70 THEN c := 10
    CASE 77 THEN c := 11
    CASE 84 THEN c := 12
    CASE 91 THEN c := 13
    CASE 1 THEN c := 14
    CASE 8 THEN c := 15
    CASE 15 THEN c := 16
    ELSE c := 255
    FI
  END p16
  p17 PROCEDURE (pv LONG_INTEGER, pp PT, pr PR, n WORD) RETURNS (r LONG_INTEGER)
  LOCAL
    lv lw LONG_INTEGER
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    IF lv + 1
    CASE 0 7 14 21 28 35 42 49 56 63 70 77 84 91 1 8 15 THEN c := 1
    CASE 30000 29999 THEN c := 2
    FI
  END p17
  p18 PROCEDURE (pv LONG_INTEGER, pp PT, pr PR, n WORD) RETURNS (r LONG_INTEGER)
  LOCAL
    lv lw LONG_INTEGER
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    IF gv
    CASE 0 THEN c := 0
    CASE 7 THEN c := 1
    CASE 14 THEN c := 2
    CASE 21 THEN c := 3
    CASE 28 THEN c := 4
    CASE 35 THEN c := 5
    CASE 42 THEN c := 6
    CASE 49 THEN c := 7
    CASE 56 THEN c := 8
    CASE 63 THEN c := 9
    CASE 70 THEN c := 10
    CASE 77 THEN c := 11
    CASE 84 THEN c := 12
    CASE 91 THEN c := 13
    CASE 1 THEN c := 14
    CASE 8 THEN c := 15
    CASE 15 THEN c := 16
    CASE 22 THEN c := 17
    CASE 29 THEN c := 18
    CASE 36 THEN c := 19
    CASE 43 THEN c := 20
    CASE 50 THEN c := 21
    CASE 57 THEN c := 22
    CASE 64 THEN c := 23
    CASE 71 THEN c := 24
    CASE 78 THEN c := 25
    CASE 85 THEN c := 26
    CASE 92 THEN c := 27
    CASE 2 THEN c := 28
    CASE 9 THEN c := 29
    ELSE c := 255
    FI
  END p18
  p19 PROCEDURE (pv LONG_INTEGER, pp PT, pr PR, n WORD) RETURNS (r LONG_INTEGER)
  LOCAL
    lv lw LONG_INTEGER
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    IF lv + 1
    CASE 0 7 14 21 28 35 42 49 56 63 70 77 84 91 1 8 15 22 29 36 43 50 57 64 71 78 85 92 2 9 THEN c := 1
    CASE 30000 29999 THEN c := 2
    FI
  END p19
  p20 PROCEDURE (pv LONG_INTEGER, pp PT, pr PR, n WORD) RETURNS (r LONG_INTEGER)
  LOCAL
    lv lw LONG_INTEGER
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    IF gv
    CASE 1 THEN
    CASE 2 THEN c := 1
    CASE 3 THEN
    ELSE
    FI
    c := 3
  END p20
  p21 PROCEDURE (pv LONG_INTEGER, pp PT, pr PR, n WORD) RETURNS (r LONG_INTEGER)
  LOCAL
    lv lw LONG_INTEGER
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    IF ef
    CASE 1 THEN IF lv
    CASE 1 THEN c := 1
    CASE 2 THEN c := 2
    FI
    CASE 2 THEN IF lv
    CASE 3 THEN c := 3
    FI
    FI
  END p21
  p22 PROCEDURE (pv LONG_INTEGER, pp PT, pr PR, n WORD) RETURNS (r LONG_INTEGER)
  LOCAL
    lv lw LONG_INTEGER
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    IF gv
    CASE (-1) (-2) (-100) THEN c := 1
    CASE 0 THEN c := 2
    FI
  END p22
END c
