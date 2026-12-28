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
    CASE 0 THEN v := 0
    CASE 1 THEN v := 1
    CASE 2 THEN v := 2
    CASE 3 THEN v := 3
    CASE 4 THEN v := 4
    CASE 5 THEN v := 5
    CASE 6 THEN v := 6
    CASE 7 THEN v := 7
    CASE 8 THEN v := 8
    CASE 9 THEN v := 9
    CASE 10 THEN v := 10
    CASE 11 THEN v := 11
    CASE 12 THEN v := 12
    CASE 13 THEN v := 13
    CASE 14 THEN v := 14
    CASE 15 THEN v := 15
    CASE 16 THEN v := 16
    CASE 17 THEN v := 17
    CASE 18 THEN v := 18
    CASE 19 THEN v := 19
    CASE 20 THEN v := 20
    CASE 21 THEN v := 21
    CASE 22 THEN v := 22
    CASE 23 THEN v := 23
    CASE 24 THEN v := 24
    CASE 25 THEN v := 25
    CASE 26 THEN v := 26
    CASE 27 THEN v := 27
    CASE 28 THEN v := 28
    CASE 29 THEN v := 29
    CASE 30 THEN v := 30
    CASE 31 THEN v := 31
    CASE 32 THEN v := 32
    CASE 33 THEN v := 33
    CASE 34 THEN v := 34
    CASE 35 THEN v := 35
    CASE 36 THEN v := 36
    CASE 37 THEN v := 37
    CASE 38 THEN v := 38
    CASE 39 THEN v := 39
    CASE 40 THEN v := 40
    CASE 41 THEN v := 41
    CASE 42 THEN v := 42
    CASE 43 THEN v := 43
    CASE 44 THEN v := 44
    CASE 45 THEN v := 45
    CASE 46 THEN v := 46
    CASE 47 THEN v := 47
    CASE 48 THEN v := 48
    CASE 49 THEN v := 49
    CASE 50 THEN v := 50
    CASE 51 THEN v := 51
    CASE 52 THEN v := 52
    CASE 53 THEN v := 53
    FI
  END main

END m
