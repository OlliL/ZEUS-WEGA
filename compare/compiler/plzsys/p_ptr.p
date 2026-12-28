p MODULE
TYPE
  PR ^R
  R RECORD [a BYTE b WORD c LONG n PR v ARRAY [4 WORD]]
  PB ^BYTE
  PW ^WORD
  PL ^LONG
  PPR ^PR
  A ARRAY [5 R]
  PA ^A
EXTERNAL
  er R
  ea A
  xf PROCEDURE (PR) RETURNS (PR)
GLOBAL
  g R
  ga A
  gp PR
  pb PB
  pw PW
  pl PL
  pp PPR
  pa PA
  w WORD
  i INTEGER
  b BYTE
  l LONG
  bb ARRAY [20 BYTE]
GLOBAL
  p0 PROCEDURE (q PR) RETURNS (r PR)
  LOCAL
    lr R
  ENTRY
    gp := #g
    gp := #er
    gp := #ga[0]
    gp := #ga[2]
    gp := #ga[w]
    gp := #lr
    gp := NIL
    gp := gp^.n
  END p0
  p1 PROCEDURE (q PR) RETURNS (r PR)
  LOCAL
    lr R
  ENTRY
    gp := gp^.n^.n
    gp := INC gp
    gp := DEC gp
    gp := INC INC gp
    gp := xf(gp)
    gp := xf(#lr)
    gp := xf(INC gp)
    gp := pp^
  END p1
  p2 PROCEDURE (q PR) RETURNS (r PR)
  LOCAL
    lr R
  ENTRY
    gp := #pp^^
    gp := #pa^[1]
    gp := #pa^[w]
    gp := PR pb
    gp := PR w
    gp := PR WORD pb
    w := WORD gp
    w := WORD #g
  END p2
  p3 PROCEDURE (q PR) RETURNS (r PR)
  LOCAL
    lr R
  ENTRY
    w := WORD #lr
    w := WORD INC gp
    pb := #g.a
    pb := #gp^.a
    pb := #bb[w]
    pb := #bb[3]
    pb := INC pb
    pb := DEC DEC DEC pb
  END p3
  p4 PROCEDURE (q PR) RETURNS (r PR)
  LOCAL
    lr R
  ENTRY
    pb := PB (WORD pb + 20)
    pb := PB #w
    pw := #gp^.v[2]
    pw := #gp^.v[w]
    pw := #g.b
    pw := PW #l
    pl := #g.c
    pl := #gp^.n^.c
  END p4
  p5 PROCEDURE (q PR) RETURNS (r PR)
  LOCAL
    lr R
  ENTRY
    pl^ := 1
    pw^ := w
    pb^ := b
    pw^ += 1
    pw^ -= w
    pb^ := pb^ + 1
    gp^.a := 1
    gp^.b := gp^.b + 1
  END p5
  p6 PROCEDURE (q PR) RETURNS (r PR)
  LOCAL
    lr R
  ENTRY
    gp^.c += 1
    gp^.n := gp
    gp^.n^.b := 5
    gp^.v[0] := 1
    gp^.v[w] := w
    ga[w].b := ga[i].b
    ga[w].v[i] := 3
    pa^[w].v[2] := pa^[1].v[w]
  END p6
  p7 PROCEDURE (q PR) RETURNS (r PR)
  LOCAL
    lr R
  ENTRY
    pp^^.b := 7
    g := gp^
    gp^ := g
    ga[1] := ga[2]
    ga[w] := gp^
    lr := g
    g := lr
    er := ea[w]
  END p7
  p8 PROCEDURE (q PR) RETURNS (r PR)
  LOCAL
    lr R
  ENTRY
    IF gp = NIL THEN w := 1 FI
    IF gp <> NIL THEN w := 1 FI
    IF gp = #g THEN w := 1 FI
    IF gp < q THEN w := 1 FI
    IF pb >= #bb[19] THEN w := 1 FI
    IF gp^.n = gp THEN w := 1 FI
    DO IF pb^ = 0 THEN EXIT FI pb := INC pb OD
    w := WORD pb - WORD #bb[0]
  END p8
  p9 PROCEDURE (q PR) RETURNS (r PR)
  LOCAL
    lr R
  ENTRY
    b := bb[pb^]
    b := bb[bb[b]]
    q := #lr
    q^.b := 1
    w := SIZEOF R
    w := SIZEOF g.v
    w := SIZEOF PR
  END p9
END p
