m MODULE
EXTERNAL
  x0 PROCEDURE (WORD) RETURNS (WORD)
  x1 PROCEDURE (WORD) RETURNS (BYTE)
  x2 PROCEDURE (WORD) RETURNS (LONG)
  x3 PROCEDURE (WORD) RETURNS (WORD WORD)
  x4 PROCEDURE (WORD) RETURNS (BYTE BYTE)
  x5 PROCEDURE (WORD) RETURNS (WORD BYTE)
  x6 PROCEDURE (WORD) RETURNS (BYTE WORD)
  x7 PROCEDURE (WORD) RETURNS (WORD LONG)
  x8 PROCEDURE (WORD) RETURNS (LONG WORD)
  x9 PROCEDURE (WORD) RETURNS (LONG LONG)
  x10 PROCEDURE (WORD) RETURNS (WORD WORD WORD)
  x11 PROCEDURE (WORD) RETURNS (BYTE WORD LONG)
  x12 PROCEDURE (WORD) RETURNS (BYTE BYTE BYTE BYTE)
  x13 PROCEDURE (WORD) RETURNS (WORD WORD WORD WORD)
  x14 PROCEDURE (WORD) RETURNS (LONG LONG LONG)
  x15 PROCEDURE (WORD) RETURNS (BYTE WORD BYTE WORD BYTE WORD)
  x16 PROCEDURE (WORD) RETURNS (WORD WORD WORD WORD WORD WORD)
  x17 PROCEDURE (WORD) RETURNS (WORD WORD WORD WORD WORD WORD WORD WORD)
  x18 PROCEDURE (WORD) RETURNS (LONG WORD LONG WORD)
GLOBAL
  gb hb BYTE
  gs hs SHORT_INTEGER
  gw hw WORD
  gi hi INTEGER
  gl hl LONG
  gj hj LONG_INTEGER
  tb ARRAY [9 BYTE]
  ts ARRAY [9 SHORT_INTEGER]
  tw ARRAY [9 WORD]
  ti ARRAY [9 INTEGER]
  tl ARRAY [9 LONG]
  tj ARRAY [9 LONG_INTEGER]
  i WORD
  d0 PROCEDURE (n WORD) RETURNS (r0 WORD)
  ENTRY
    r0 := gw
  END d0
  d1 PROCEDURE (n WORD) RETURNS (r0 BYTE)
  ENTRY
    r0 := gb
  END d1
  d2 PROCEDURE (n WORD) RETURNS (r0 LONG)
  ENTRY
    r0 := gl
  END d2
  d3 PROCEDURE (n WORD) RETURNS (r0 WORD, r1 WORD)
  ENTRY
    r0 := gw
    r1 := gw
  END d3
  d4 PROCEDURE (n WORD) RETURNS (r0 BYTE, r1 BYTE)
  ENTRY
    r0 := gb
    r1 := gb
  END d4
  d5 PROCEDURE (n WORD) RETURNS (r0 WORD, r1 BYTE)
  ENTRY
    r0 := gw
    r1 := gb
  END d5
  d6 PROCEDURE (n WORD) RETURNS (r0 BYTE, r1 WORD)
  ENTRY
    r0 := gb
    r1 := gw
  END d6
  d7 PROCEDURE (n WORD) RETURNS (r0 WORD, r1 LONG)
  ENTRY
    r0 := gw
    r1 := gl
  END d7
  d8 PROCEDURE (n WORD) RETURNS (r0 LONG, r1 WORD)
  ENTRY
    r0 := gl
    r1 := gw
  END d8
  d9 PROCEDURE (n WORD) RETURNS (r0 LONG, r1 LONG)
  ENTRY
    r0 := gl
    r1 := gl
  END d9
  d10 PROCEDURE (n WORD) RETURNS (r0 WORD, r1 WORD, r2 WORD)
  ENTRY
    r0 := gw
    r1 := gw
    r2 := gw
  END d10
  d11 PROCEDURE (n WORD) RETURNS (r0 BYTE, r1 WORD, r2 LONG)
  ENTRY
    r0 := gb
    r1 := gw
    r2 := gl
  END d11
  d12 PROCEDURE (n WORD) RETURNS (r0 BYTE, r1 BYTE, r2 BYTE, r3 BYTE)
  ENTRY
    r0 := gb
    r1 := gb
    r2 := gb
    r3 := gb
  END d12
  d13 PROCEDURE (n WORD) RETURNS (r0 WORD, r1 WORD, r2 WORD, r3 WORD)
  ENTRY
    r0 := gw
    r1 := gw
    r2 := gw
    r3 := gw
  END d13
  d14 PROCEDURE (n WORD) RETURNS (r0 LONG, r1 LONG, r2 LONG)
  ENTRY
    r0 := gl
    r1 := gl
    r2 := gl
  END d14
  d15 PROCEDURE (n WORD) RETURNS (r0 BYTE, r1 WORD, r2 BYTE, r3 WORD, r4 BYTE, r5 WORD)
  ENTRY
    r0 := gb
    r1 := gw
    r2 := gb
    r3 := gw
    r4 := gb
    r5 := gw
  END d15
  d16 PROCEDURE (n WORD) RETURNS (r0 WORD, r1 WORD, r2 WORD, r3 WORD, r4 WORD, r5 WORD)
  ENTRY
    r0 := gw
    r1 := gw
    r2 := gw
    r3 := gw
    r4 := gw
    r5 := gw
  END d16
  d17 PROCEDURE (n WORD) RETURNS (r0 WORD, r1 WORD, r2 WORD, r3 WORD, r4 WORD, r5 WORD, r6 WORD, r7 WORD)
  ENTRY
    r0 := gw
    r1 := gw
    r2 := gw
    r3 := gw
    r4 := gw
    r5 := gw
    r6 := gw
    r7 := gw
  END d17
  d18 PROCEDURE (n WORD) RETURNS (r0 LONG, r1 WORD, r2 LONG, r3 WORD)
  ENTRY
    r0 := gl
    r1 := gw
    r2 := gl
    r3 := gw
  END d18
  u0 PROCEDURE
  LOCAL
    v0 WORD
  ENTRY
    v0 := x0(0)
    tw[0] := x0(0)
    tw[i] := x0(0)
    v0 := d0(i)
  END u0
  u1 PROCEDURE
  LOCAL
    v0 BYTE
  ENTRY
    v0 := x1(1)
    tb[0] := x1(1)
    tb[i] := x1(1)
    v0 := d1(i)
  END u1
  u2 PROCEDURE
  LOCAL
    v0 LONG
  ENTRY
    v0 := x2(2)
    tl[0] := x2(2)
    tl[i] := x2(2)
    v0 := d2(i)
  END u2
  u3 PROCEDURE
  LOCAL
    v0 WORD
    v1 WORD
  ENTRY
    v0, v1 := x3(3)
    tw[0], tw[1] := x3(3)
    tw[i], tw[i] := x3(3)
    v0, v1 := d3(i)
  END u3
  u4 PROCEDURE
  LOCAL
    v0 BYTE
    v1 BYTE
  ENTRY
    v0, v1 := x4(4)
    tb[0], tb[1] := x4(4)
    tb[i], tb[i] := x4(4)
    v0, v1 := d4(i)
  END u4
  u5 PROCEDURE
  LOCAL
    v0 WORD
    v1 BYTE
  ENTRY
    v0, v1 := x5(5)
    tw[0], tb[1] := x5(5)
    tw[i], tb[i] := x5(5)
    v0, v1 := d5(i)
  END u5
  u6 PROCEDURE
  LOCAL
    v0 BYTE
    v1 WORD
  ENTRY
    v0, v1 := x6(6)
    tb[0], tw[1] := x6(6)
    tb[i], tw[i] := x6(6)
    v0, v1 := d6(i)
  END u6
  u7 PROCEDURE
  LOCAL
    v0 WORD
    v1 LONG
  ENTRY
    v0, v1 := x7(7)
    tw[0], tl[1] := x7(7)
    tw[i], tl[i] := x7(7)
    v0, v1 := d7(i)
  END u7
  u8 PROCEDURE
  LOCAL
    v0 LONG
    v1 WORD
  ENTRY
    v0, v1 := x8(8)
    tl[0], tw[1] := x8(8)
    tl[i], tw[i] := x8(8)
    v0, v1 := d8(i)
  END u8
  u9 PROCEDURE
  LOCAL
    v0 LONG
    v1 LONG
  ENTRY
    v0, v1 := x9(9)
    tl[0], tl[1] := x9(9)
    tl[i], tl[i] := x9(9)
    v0, v1 := d9(i)
  END u9
  u10 PROCEDURE
  LOCAL
    v0 WORD
    v1 WORD
    v2 WORD
  ENTRY
    v0, v1, v2 := x10(10)
    tw[0], tw[1], tw[2] := x10(10)
    tw[i], tw[i], tw[i] := x10(10)
    v0, v1, v2 := d10(i)
  END u10
  u11 PROCEDURE
  LOCAL
    v0 BYTE
    v1 WORD
    v2 LONG
  ENTRY
    v0, v1, v2 := x11(11)
    tb[0], tw[1], tl[2] := x11(11)
    tb[i], tw[i], tl[i] := x11(11)
    v0, v1, v2 := d11(i)
  END u11
  u12 PROCEDURE
  LOCAL
    v0 BYTE
    v1 BYTE
    v2 BYTE
    v3 BYTE
  ENTRY
    v0, v1, v2, v3 := x12(12)
    tb[0], tb[1], tb[2], tb[3] := x12(12)
    tb[i], tb[i], tb[i], tb[i] := x12(12)
    v0, v1, v2, v3 := d12(i)
  END u12
  u13 PROCEDURE
  LOCAL
    v0 WORD
    v1 WORD
    v2 WORD
    v3 WORD
  ENTRY
    v0, v1, v2, v3 := x13(13)
    tw[0], tw[1], tw[2], tw[3] := x13(13)
    tw[i], tw[i], tw[i], tw[i] := x13(13)
    v0, v1, v2, v3 := d13(i)
  END u13
  u14 PROCEDURE
  LOCAL
    v0 LONG
    v1 LONG
    v2 LONG
  ENTRY
    v0, v1, v2 := x14(14)
    tl[0], tl[1], tl[2] := x14(14)
    tl[i], tl[i], tl[i] := x14(14)
    v0, v1, v2 := d14(i)
  END u14
  u15 PROCEDURE
  LOCAL
    v0 BYTE
    v1 WORD
    v2 BYTE
    v3 WORD
    v4 BYTE
    v5 WORD
  ENTRY
    v0, v1, v2, v3, v4, v5 := x15(15)
    tb[0], tw[1], tb[2], tw[3], tb[4], tw[5] := x15(15)
    tb[i], tw[i], tb[i], tw[i], tb[i], tw[i] := x15(15)
    v0, v1, v2, v3, v4, v5 := d15(i)
  END u15
  u16 PROCEDURE
  LOCAL
    v0 WORD
    v1 WORD
    v2 WORD
    v3 WORD
    v4 WORD
    v5 WORD
  ENTRY
    v0, v1, v2, v3, v4, v5 := x16(16)
    tw[0], tw[1], tw[2], tw[3], tw[4], tw[5] := x16(16)
    tw[i], tw[i], tw[i], tw[i], tw[i], tw[i] := x16(16)
    v0, v1, v2, v3, v4, v5 := d16(i)
  END u16
  u17 PROCEDURE
  LOCAL
    v0 WORD
    v1 WORD
    v2 WORD
    v3 WORD
    v4 WORD
    v5 WORD
    v6 WORD
    v7 WORD
  ENTRY
    v0, v1, v2, v3, v4, v5, v6, v7 := x17(17)
    tw[0], tw[1], tw[2], tw[3], tw[4], tw[5], tw[6], tw[7] := x17(17)
    tw[i], tw[i], tw[i], tw[i], tw[i], tw[i], tw[i], tw[i] := x17(17)
    v0, v1, v2, v3, v4, v5, v6, v7 := d17(i)
  END u17
  u18 PROCEDURE
  LOCAL
    v0 LONG
    v1 WORD
    v2 LONG
    v3 WORD
  ENTRY
    v0, v1, v2, v3 := x18(18)
    tl[0], tw[1], tl[2], tw[3] := x18(18)
    tl[i], tw[i], tl[i], tw[i] := x18(18)
    v0, v1, v2, v3 := d18(i)
  END u18
END m
