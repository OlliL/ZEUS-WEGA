m MODULE
CONSTANT
  K := 5
TYPE
  PR ^R
  R RECORD [a BYTE b WORD n PR]
  PB ^BYTE
  A ARRAY [5 WORD]
  A2 ARRAY [3 4 BYTE]
EXTERNAL
  f0 PROCEDURE
  f1 PROCEDURE (WORD)
  f2 PROCEDURE (BYTE PB) RETURNS (WORD)
  f3 PROCEDURE RETURNS (WORD BYTE)
GLOBAL
  b c BYTE
  w v WORD
  i INTEGER
  s SHORT_INTEGER
  l LONG
  j LONG_INTEGER
  p PB
  q PR
  r R
  a A
  t A2

  main PROCEDURE (pv WORD) RETURNS (rv WORD)
  LOCAL
    lv WORD

  ENTRY
    w := w + 0 * v
    w := w + 1 * v
    w := w + 2 * v
    w := w + 3 * v
    w := w + 4 * v
    w := w + 5 * v
    w := w + 6 * v
    w := w + 7 * v
    w := w + 8 * v
    w := w + 9 * v
    w := w + 10 * v
    w := w + 11 * v
    w := w + 12 * v
    w := w + 13 * v
    w := w + 14 * v
    w := w + 15 * v
    w := w + 16 * v
    w := w + 17 * v
    w := w + 18 * v
    w := w + 19 * v
    w := w + 20 * v
    w := w + 21 * v
    w := w + 22 * v
    w := w + 23 * v
    w := w + 24 * v
    w := w + 25 * v
    w := w + 26 * v
    w := w + 27 * v
    w := w + 28 * v
    w := w + 29 * v
    w := w + 30 * v
    w := w + 31 * v
    w := w + 32 * v
    w := w + 33 * v
    w := w + 34 * v
    w := w + 35 * v
    w := w + 36 * v
    w := w + 37 * v
    w := w + 38 * v
    w := w + 39 * v
    w := w + 40 * v
    w := w + 41 * v
    w := w + 42 * v
    w := w + 43 * v
    w := w + 44 * v
    w := w + 45 * v
    w := w + 46 * v
    w := w + 47 * v
    w := w + 48 * v
    w := w + 49 * v
    w := w + 50 * v
    w := w + 51 * v
    w := w + 52 * v
    w := w + 53 * v
    w := w + 54 * v
    w := w + 55 * v
    w := w + 56 * v
    w := w + 57 * v
    w := w + 58 * v
    w := w + 59 * v
    w := w + 60 * v
    w := w + 61 * v
    w := w + 62 * v
    w := w + 63 * v
    w := w + 64 * v
    w := w + 65 * v
    w := w + 66 * v
    w := w + 67 * v
    w := w + 68 * v
    w := w + 69 * v
    w := w + 70 * v
    w := w + 71 * v
    w := w + 72 * v
    w := w + 73 * v
    w := w + 74 * v
    w := w + 75 * v
    w := w + 76 * v
    w := w + 77 * v
    w := w + 78 * v
    w := w + 79 * v
    w := w + 80 * v
    w := w + 81 * v
    w := w + 82 * v
    w := w + 83 * v
    w := w + 84 * v
    w := w + 85 * v
    w := w + 86 * v
    w := w + 87 * v
    w := w + 88 * v
    w := w + 89 * v
    w := w + 90 * v
    w := w + 91 * v
    w := w + 92 * v
    w := w + 93 * v
    w := w + 94 * v
    w := w + 95 * v
    w := w + 96 * v
    w := w + 97 * v
    w := w + 98 * v
    w := w + 99 * v
  END main

END m
