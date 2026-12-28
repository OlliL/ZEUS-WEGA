m MODULE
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
GLOBAL
  p0 PROCEDURE (pv LONG, pp PT, pr PR, n WORD) RETURNS (r LONG)
  LOCAL
    lv lw LONG
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    r := gv * 0
    r := lv * 0
    r := ga[n] * 0
    r := gv * 1
    r := lv * 1
    r := ga[n] * 1
    r := gv * 2
    r := lv * 2
    r := ga[n] * 2
    r := gv * 3
    r := lv * 3
    r := ga[n] * 3
  END p0
  p1 PROCEDURE (pv LONG, pp PT, pr PR, n WORD) RETURNS (r LONG)
  LOCAL
    lv lw LONG
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    r := gv * 4
    r := lv * 4
    r := ga[n] * 4
    r := gv * 5
    r := lv * 5
    r := ga[n] * 5
    r := gv * 6
    r := lv * 6
    r := ga[n] * 6
    r := gv * 8
    r := lv * 8
    r := ga[n] * 8
  END p1
  p2 PROCEDURE (pv LONG, pp PT, pr PR, n WORD) RETURNS (r LONG)
  LOCAL
    lv lw LONG
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    r := gv * 10
    r := lv * 10
    r := ga[n] * 10
    r := gv * 16
    r := lv * 16
    r := ga[n] * 16
    r := gv * 32
    r := lv * 32
    r := ga[n] * 32
    r := gv * 64
    r := lv * 64
    r := ga[n] * 64
  END p2
  p3 PROCEDURE (pv LONG, pp PT, pr PR, n WORD) RETURNS (r LONG)
  LOCAL
    lv lw LONG
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    r := gv * 100
    r := lv * 100
    r := ga[n] * 100
    r := gv * 128
    r := lv * 128
    r := ga[n] * 128
    r := gv * 255
    r := lv * 255
    r := ga[n] * 255
    r := gv * 256
    r := lv * 256
    r := ga[n] * 256
  END p3
  p4 PROCEDURE (pv LONG, pp PT, pr PR, n WORD) RETURNS (r LONG)
  LOCAL
    lv lw LONG
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    r := gv * 1024
    r := lv * 1024
    r := ga[n] * 1024
    r := gv * 4096
    r := lv * 4096
    r := ga[n] * 4096
    r := gv * 16384
    r := lv * 16384
    r := ga[n] * 16384
    r := gv / 1
    r := lv / 1
    r := ga[n] / 1
  END p4
  p5 PROCEDURE (pv LONG, pp PT, pr PR, n WORD) RETURNS (r LONG)
  LOCAL
    lv lw LONG
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    r := gv / 2
    r := lv / 2
    r := ga[n] / 2
    r := gv / 3
    r := lv / 3
    r := ga[n] / 3
    r := gv / 4
    r := lv / 4
    r := ga[n] / 4
    r := gv / 5
    r := lv / 5
    r := ga[n] / 5
  END p5
  p6 PROCEDURE (pv LONG, pp PT, pr PR, n WORD) RETURNS (r LONG)
  LOCAL
    lv lw LONG
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    r := gv / 6
    r := lv / 6
    r := ga[n] / 6
    r := gv / 8
    r := lv / 8
    r := ga[n] / 8
    r := gv / 10
    r := lv / 10
    r := ga[n] / 10
    r := gv / 16
    r := lv / 16
    r := ga[n] / 16
  END p6
  p7 PROCEDURE (pv LONG, pp PT, pr PR, n WORD) RETURNS (r LONG)
  LOCAL
    lv lw LONG
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    r := gv / 32
    r := lv / 32
    r := ga[n] / 32
    r := gv / 64
    r := lv / 64
    r := ga[n] / 64
    r := gv / 100
    r := lv / 100
    r := ga[n] / 100
    r := gv / 128
    r := lv / 128
    r := ga[n] / 128
  END p7
  p8 PROCEDURE (pv LONG, pp PT, pr PR, n WORD) RETURNS (r LONG)
  LOCAL
    lv lw LONG
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    r := gv / 255
    r := lv / 255
    r := ga[n] / 255
    r := gv / 256
    r := lv / 256
    r := ga[n] / 256
    r := gv / 1024
    r := lv / 1024
    r := ga[n] / 1024
    r := gv / 4096
    r := lv / 4096
    r := ga[n] / 4096
  END p8
  p9 PROCEDURE (pv LONG, pp PT, pr PR, n WORD) RETURNS (r LONG)
  LOCAL
    lv lw LONG
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    r := gv / 16384
    r := lv / 16384
    r := ga[n] / 16384
    r := gv MOD 1
    r := lv MOD 1
    r := ga[n] MOD 1
    r := gv MOD 2
    r := lv MOD 2
    r := ga[n] MOD 2
    r := gv MOD 3
    r := lv MOD 3
    r := ga[n] MOD 3
  END p9
  p10 PROCEDURE (pv LONG, pp PT, pr PR, n WORD) RETURNS (r LONG)
  LOCAL
    lv lw LONG
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    r := gv MOD 4
    r := lv MOD 4
    r := ga[n] MOD 4
    r := gv MOD 5
    r := lv MOD 5
    r := ga[n] MOD 5
    r := gv MOD 6
    r := lv MOD 6
    r := ga[n] MOD 6
    r := gv MOD 8
    r := lv MOD 8
    r := ga[n] MOD 8
  END p10
  p11 PROCEDURE (pv LONG, pp PT, pr PR, n WORD) RETURNS (r LONG)
  LOCAL
    lv lw LONG
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    r := gv MOD 10
    r := lv MOD 10
    r := ga[n] MOD 10
    r := gv MOD 16
    r := lv MOD 16
    r := ga[n] MOD 16
    r := gv MOD 32
    r := lv MOD 32
    r := ga[n] MOD 32
    r := gv MOD 64
    r := lv MOD 64
    r := ga[n] MOD 64
  END p11
  p12 PROCEDURE (pv LONG, pp PT, pr PR, n WORD) RETURNS (r LONG)
  LOCAL
    lv lw LONG
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    r := gv MOD 100
    r := lv MOD 100
    r := ga[n] MOD 100
    r := gv MOD 128
    r := lv MOD 128
    r := ga[n] MOD 128
    r := gv MOD 255
    r := lv MOD 255
    r := ga[n] MOD 255
    r := gv MOD 256
    r := lv MOD 256
    r := ga[n] MOD 256
  END p12
  p13 PROCEDURE (pv LONG, pp PT, pr PR, n WORD) RETURNS (r LONG)
  LOCAL
    lv lw LONG
    la AT
    lr RT
    lp PT
    c BYTE
  ENTRY
    r := gv MOD 1024
    r := lv MOD 1024
    r := ga[n] MOD 1024
    r := gv MOD 4096
    r := lv MOD 4096
    r := ga[n] MOD 4096
    r := gv MOD 16384
    r := lv MOD 16384
    r := ga[n] MOD 16384
  END p13
END m
