s MODULE
TYPE
  A1 ARRAY [1 BYTE]
  P1 ^A1
  A2 ARRAY [2 BYTE]
  P2 ^A2
  A3 ARRAY [3 BYTE]
  P3 ^A3
  A4 ARRAY [4 BYTE]
  P4 ^A4
  A5 ARRAY [5 BYTE]
  P5 ^A5
  A6 ARRAY [6 BYTE]
  P6 ^A6
  A7 ARRAY [7 BYTE]
  P7 ^A7
  A8 ARRAY [8 BYTE]
  P8 ^A8
  A9 ARRAY [9 BYTE]
  P9 ^A9
  A10 ARRAY [10 BYTE]
  P10 ^A10
  A16 ARRAY [16 BYTE]
  P16 ^A16
  A17 ARRAY [17 BYTE]
  P17 ^A17
  A100 ARRAY [100 BYTE]
  P100 ^A100
  A1000 ARRAY [1000 BYTE]
  P1000 ^A1000
EXTERNAL
  f1 PROCEDURE (A1)
  g1 PROCEDURE (WORD A1 WORD)
  h1 PROCEDURE RETURNS (A1)
  e1 A1
  f2 PROCEDURE (A2)
  g2 PROCEDURE (WORD A2 WORD)
  h2 PROCEDURE RETURNS (A2)
  e2 A2
  f3 PROCEDURE (A3)
  g3 PROCEDURE (WORD A3 WORD)
  h3 PROCEDURE RETURNS (A3)
  e3 A3
  f4 PROCEDURE (A4)
  g4 PROCEDURE (WORD A4 WORD)
  h4 PROCEDURE RETURNS (A4)
  e4 A4
  f5 PROCEDURE (A5)
  g5 PROCEDURE (WORD A5 WORD)
  h5 PROCEDURE RETURNS (A5)
  e5 A5
  f6 PROCEDURE (A6)
  g6 PROCEDURE (WORD A6 WORD)
  h6 PROCEDURE RETURNS (A6)
  e6 A6
  f7 PROCEDURE (A7)
  g7 PROCEDURE (WORD A7 WORD)
  h7 PROCEDURE RETURNS (A7)
  e7 A7
  f8 PROCEDURE (A8)
  g8 PROCEDURE (WORD A8 WORD)
  h8 PROCEDURE RETURNS (A8)
  e8 A8
  f9 PROCEDURE (A9)
  g9 PROCEDURE (WORD A9 WORD)
  h9 PROCEDURE RETURNS (A9)
  e9 A9
  f10 PROCEDURE (A10)
  g10 PROCEDURE (WORD A10 WORD)
  h10 PROCEDURE RETURNS (A10)
  e10 A10
  f16 PROCEDURE (A16)
  g16 PROCEDURE (WORD A16 WORD)
  h16 PROCEDURE RETURNS (A16)
  e16 A16
  f17 PROCEDURE (A17)
  g17 PROCEDURE (WORD A17 WORD)
  h17 PROCEDURE RETURNS (A17)
  e17 A17
  f100 PROCEDURE (A100)
  g100 PROCEDURE (WORD A100 WORD)
  h100 PROCEDURE RETURNS (A100)
  e100 A100
  f1000 PROCEDURE (A1000)
  g1000 PROCEDURE (WORD A1000 WORD)
  h1000 PROCEDURE RETURNS (A1000)
  e1000 A1000
GLOBAL
  x1 y1 A1
  p1 P1
  t1 ARRAY [3 A1]
  x2 y2 A2
  p2 P2
  t2 ARRAY [3 A2]
  x3 y3 A3
  p3 P3
  t3 ARRAY [3 A3]
  x4 y4 A4
  p4 P4
  t4 ARRAY [3 A4]
  x5 y5 A5
  p5 P5
  t5 ARRAY [3 A5]
  x6 y6 A6
  p6 P6
  t6 ARRAY [3 A6]
  x7 y7 A7
  p7 P7
  t7 ARRAY [3 A7]
  x8 y8 A8
  p8 P8
  t8 ARRAY [3 A8]
  x9 y9 A9
  p9 P9
  t9 ARRAY [3 A9]
  x10 y10 A10
  p10 P10
  t10 ARRAY [3 A10]
  x16 y16 A16
  p16 P16
  t16 ARRAY [3 A16]
  x17 y17 A17
  p17 P17
  t17 ARRAY [3 A17]
  x100 y100 A100
  p100 P100
  t100 ARRAY [3 A100]
  x1000 y1000 A1000
  p1000 P1000
  t1000 ARRAY [3 A1000]
  w WORD
  c1 PROCEDURE (a A1) RETURNS (r A1)
  LOCAL
    l1 A1
  ENTRY
    x1 := y1
    x1 := l1
    l1 := p1^
    p1^ := e1
    t1[w] := x1
    x1 := t1[2]
    x1 := h1
    f1(x1)
    f1(l1)
    f1(p1^)
    f1(h1)
    g1(1, x1, w)
    g1(w, t1[w], 2)
    IF x1 = y1 THEN w := 1 FI
    IF x1 <> l1 THEN w := 1 FI
    IF p1^ = e1 THEN w := 1 FI
    r := x1
    l1 := a
  END c1
  c2 PROCEDURE (a A2) RETURNS (r A2)
  LOCAL
    l2 A2
  ENTRY
    x2 := y2
    x2 := l2
    l2 := p2^
    p2^ := e2
    t2[w] := x2
    x2 := t2[2]
    x2 := h2
    f2(x2)
    f2(l2)
    f2(p2^)
    f2(h2)
    g2(1, x2, w)
    g2(w, t2[w], 2)
    IF x2 = y2 THEN w := 1 FI
    IF x2 <> l2 THEN w := 1 FI
    IF p2^ = e2 THEN w := 1 FI
    r := x2
    l2 := a
  END c2
  c3 PROCEDURE (a A3) RETURNS (r A3)
  LOCAL
    l3 A3
  ENTRY
    x3 := y3
    x3 := l3
    l3 := p3^
    p3^ := e3
    t3[w] := x3
    x3 := t3[2]
    x3 := h3
    f3(x3)
    f3(l3)
    f3(p3^)
    f3(h3)
    g3(1, x3, w)
    g3(w, t3[w], 2)
    IF x3 = y3 THEN w := 1 FI
    IF x3 <> l3 THEN w := 1 FI
    IF p3^ = e3 THEN w := 1 FI
    r := x3
    l3 := a
  END c3
  c4 PROCEDURE (a A4) RETURNS (r A4)
  LOCAL
    l4 A4
  ENTRY
    x4 := y4
    x4 := l4
    l4 := p4^
    p4^ := e4
    t4[w] := x4
    x4 := t4[2]
    x4 := h4
    f4(x4)
    f4(l4)
    f4(p4^)
    f4(h4)
    g4(1, x4, w)
    g4(w, t4[w], 2)
    IF x4 = y4 THEN w := 1 FI
    IF x4 <> l4 THEN w := 1 FI
    IF p4^ = e4 THEN w := 1 FI
    r := x4
    l4 := a
  END c4
  c5 PROCEDURE (a A5) RETURNS (r A5)
  LOCAL
    l5 A5
  ENTRY
    x5 := y5
    x5 := l5
    l5 := p5^
    p5^ := e5
    t5[w] := x5
    x5 := t5[2]
    x5 := h5
    f5(x5)
    f5(l5)
    f5(p5^)
    f5(h5)
    g5(1, x5, w)
    g5(w, t5[w], 2)
    IF x5 = y5 THEN w := 1 FI
    IF x5 <> l5 THEN w := 1 FI
    IF p5^ = e5 THEN w := 1 FI
    r := x5
    l5 := a
  END c5
  c6 PROCEDURE (a A6) RETURNS (r A6)
  LOCAL
    l6 A6
  ENTRY
    x6 := y6
    x6 := l6
    l6 := p6^
    p6^ := e6
    t6[w] := x6
    x6 := t6[2]
    x6 := h6
    f6(x6)
    f6(l6)
    f6(p6^)
    f6(h6)
    g6(1, x6, w)
    g6(w, t6[w], 2)
    IF x6 = y6 THEN w := 1 FI
    IF x6 <> l6 THEN w := 1 FI
    IF p6^ = e6 THEN w := 1 FI
    r := x6
    l6 := a
  END c6
  c7 PROCEDURE (a A7) RETURNS (r A7)
  LOCAL
    l7 A7
  ENTRY
    x7 := y7
    x7 := l7
    l7 := p7^
    p7^ := e7
    t7[w] := x7
    x7 := t7[2]
    x7 := h7
    f7(x7)
    f7(l7)
    f7(p7^)
    f7(h7)
    g7(1, x7, w)
    g7(w, t7[w], 2)
    IF x7 = y7 THEN w := 1 FI
    IF x7 <> l7 THEN w := 1 FI
    IF p7^ = e7 THEN w := 1 FI
    r := x7
    l7 := a
  END c7
  c8 PROCEDURE (a A8) RETURNS (r A8)
  LOCAL
    l8 A8
  ENTRY
    x8 := y8
    x8 := l8
    l8 := p8^
    p8^ := e8
    t8[w] := x8
    x8 := t8[2]
    x8 := h8
    f8(x8)
    f8(l8)
    f8(p8^)
    f8(h8)
    g8(1, x8, w)
    g8(w, t8[w], 2)
    IF x8 = y8 THEN w := 1 FI
    IF x8 <> l8 THEN w := 1 FI
    IF p8^ = e8 THEN w := 1 FI
    r := x8
    l8 := a
  END c8
  c9 PROCEDURE (a A9) RETURNS (r A9)
  LOCAL
    l9 A9
  ENTRY
    x9 := y9
    x9 := l9
    l9 := p9^
    p9^ := e9
    t9[w] := x9
    x9 := t9[2]
    x9 := h9
    f9(x9)
    f9(l9)
    f9(p9^)
    f9(h9)
    g9(1, x9, w)
    g9(w, t9[w], 2)
    IF x9 = y9 THEN w := 1 FI
    IF x9 <> l9 THEN w := 1 FI
    IF p9^ = e9 THEN w := 1 FI
    r := x9
    l9 := a
  END c9
  c10 PROCEDURE (a A10) RETURNS (r A10)
  LOCAL
    l10 A10
  ENTRY
    x10 := y10
    x10 := l10
    l10 := p10^
    p10^ := e10
    t10[w] := x10
    x10 := t10[2]
    x10 := h10
    f10(x10)
    f10(l10)
    f10(p10^)
    f10(h10)
    g10(1, x10, w)
    g10(w, t10[w], 2)
    IF x10 = y10 THEN w := 1 FI
    IF x10 <> l10 THEN w := 1 FI
    IF p10^ = e10 THEN w := 1 FI
    r := x10
    l10 := a
  END c10
  c16 PROCEDURE (a A16) RETURNS (r A16)
  LOCAL
    l16 A16
  ENTRY
    x16 := y16
    x16 := l16
    l16 := p16^
    p16^ := e16
    t16[w] := x16
    x16 := t16[2]
    x16 := h16
    f16(x16)
    f16(l16)
    f16(p16^)
    f16(h16)
    g16(1, x16, w)
    g16(w, t16[w], 2)
    IF x16 = y16 THEN w := 1 FI
    IF x16 <> l16 THEN w := 1 FI
    IF p16^ = e16 THEN w := 1 FI
    r := x16
    l16 := a
  END c16
  c17 PROCEDURE (a A17) RETURNS (r A17)
  LOCAL
    l17 A17
  ENTRY
    x17 := y17
    x17 := l17
    l17 := p17^
    p17^ := e17
    t17[w] := x17
    x17 := t17[2]
    x17 := h17
    f17(x17)
    f17(l17)
    f17(p17^)
    f17(h17)
    g17(1, x17, w)
    g17(w, t17[w], 2)
    IF x17 = y17 THEN w := 1 FI
    IF x17 <> l17 THEN w := 1 FI
    IF p17^ = e17 THEN w := 1 FI
    r := x17
    l17 := a
  END c17
  c100 PROCEDURE (a A100) RETURNS (r A100)
  LOCAL
    l100 A100
  ENTRY
    x100 := y100
    x100 := l100
    l100 := p100^
    p100^ := e100
    t100[w] := x100
    x100 := t100[2]
    x100 := h100
    f100(x100)
    f100(l100)
    f100(p100^)
    f100(h100)
    g100(1, x100, w)
    g100(w, t100[w], 2)
    IF x100 = y100 THEN w := 1 FI
    IF x100 <> l100 THEN w := 1 FI
    IF p100^ = e100 THEN w := 1 FI
    r := x100
    l100 := a
  END c100
  c1000 PROCEDURE (a A1000) RETURNS (r A1000)
  LOCAL
    l1000 A1000
  ENTRY
    x1000 := y1000
    x1000 := l1000
    l1000 := p1000^
    p1000^ := e1000
    t1000[w] := x1000
    x1000 := t1000[2]
    x1000 := h1000
    f1000(x1000)
    f1000(l1000)
    f1000(p1000^)
    f1000(h1000)
    g1000(1, x1000, w)
    g1000(w, t1000[w], 2)
    IF x1000 = y1000 THEN w := 1 FI
    IF x1000 <> l1000 THEN w := 1 FI
    IF p1000^ = e1000 THEN w := 1 FI
    r := x1000
    l1000 := a
  END c1000
END s
