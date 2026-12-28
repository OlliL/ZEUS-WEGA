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
    IF w
    CASE 1 2 THEN v := 0
    CASE 3 THEN v := 0
    FI
    IF w
    CASE 1 2 THEN v := 1
    CASE 3 THEN v := 0
    FI
    IF w
    CASE 1 2 THEN v := 2
    CASE 3 THEN v := 0
    FI
    IF w
    CASE 1 2 THEN v := 3
    CASE 3 THEN v := 0
    FI
    IF w
    CASE 1 2 THEN v := 4
    CASE 3 THEN v := 0
    FI
    IF w
    CASE 1 2 THEN v := 5
    CASE 3 THEN v := 0
    FI
    IF w
    CASE 1 2 THEN v := 6
    CASE 3 THEN v := 0
    FI
    IF w
    CASE 1 2 THEN v := 7
    CASE 3 THEN v := 0
    FI
    IF w
    CASE 1 2 THEN v := 8
    CASE 3 THEN v := 0
    FI
    IF w
    CASE 1 2 THEN v := 9
    CASE 3 THEN v := 0
    FI
  END main

END m
