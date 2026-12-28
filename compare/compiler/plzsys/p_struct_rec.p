s MODULE
TYPE
  P RECORD [x y INTEGER]
  S RECORD [fr to2 P c BYTE]
  T RECORD [a BYTE b WORD c BYTE d LONG e BYTE f ARRAY [3 BYTE] g WORD]
  U RECORD [s ARRAY [4 S] t T]
GLOBAL
  s1 s2 S
  t T
  u ARRAY [3 U]
  w WORD
  f PROCEDURE (s S, t T) RETURNS (r P)
  ENTRY
    s1 := s
    s1.fr := s.to2
    s1.fr.x := s.fr.y
    r := s.fr
    r.x := INTEGER t.b
  END f
  g PROCEDURE
  LOCAL
    p P
    v U
  ENTRY
    p := f(s1, t)
    s1 := s2
    s2.to2 := p
    t.a := 1
    t.b := 2
    t.c := t.a
    t.d := 3
    t.e := t.f[w]
    t.g := SIZEOF T
    u[w].s[2].fr.y := p.x
    v := u[1]
    u[w].t := v.t
    v.s[w].c := u[0].s[1].c
    v.t.f[2] := 9
  END g
END s
