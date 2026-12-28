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
    IF w = 0 THEN v := 1 ELSE v := 2 FI
    IF w = 1 THEN v := 1 ELSE v := 2 FI
    IF w = 2 THEN v := 1 ELSE v := 2 FI
    IF w = 3 THEN v := 1 ELSE v := 2 FI
    IF w = 4 THEN v := 1 ELSE v := 2 FI
    IF w = 5 THEN v := 1 ELSE v := 2 FI
    IF w = 6 THEN v := 1 ELSE v := 2 FI
    IF w = 7 THEN v := 1 ELSE v := 2 FI
    IF w = 8 THEN v := 1 ELSE v := 2 FI
    IF w = 9 THEN v := 1 ELSE v := 2 FI
    IF w = 10 THEN v := 1 ELSE v := 2 FI
    IF w = 11 THEN v := 1 ELSE v := 2 FI
    IF w = 12 THEN v := 1 ELSE v := 2 FI
    IF w = 13 THEN v := 1 ELSE v := 2 FI
    IF w = 14 THEN v := 1 ELSE v := 2 FI
    IF w = 15 THEN v := 1 ELSE v := 2 FI
    IF w = 16 THEN v := 1 ELSE v := 2 FI
    IF w = 17 THEN v := 1 ELSE v := 2 FI
    IF w = 18 THEN v := 1 ELSE v := 2 FI
    IF w = 19 THEN v := 1 ELSE v := 2 FI
    IF w = 20 THEN v := 1 ELSE v := 2 FI
    IF w = 21 THEN v := 1 ELSE v := 2 FI
    IF w = 22 THEN v := 1 ELSE v := 2 FI
    IF w = 23 THEN v := 1 ELSE v := 2 FI
    IF w = 24 THEN v := 1 ELSE v := 2 FI
    IF w = 25 THEN v := 1 ELSE v := 2 FI
  END main

END m
