f MODULE
EXTERNAL
  f PROCEDURE (WORD) RETURNS (WORD)
GLOBAL
  w0 w1 w2 w3 w4 w5 w6 w7 WORD
  l0 l1 l2 l3 LONG
  a ARRAY [9 9 WORD]
  p PROCEDURE (x WORD) RETURNS (r WORD)
  ENTRY
    r := w0 + (w1 + (w2 + (w3 + (w4 + (w5 + (w6 + w7))))))
    r := f(x) + f(w0 + (w1 + (w2 + (w3 + (w4 + (w5 + (w6 + w7)))))))
    r := (w0 + f(1)) * (w1 + f(2)) + (w2 - f(3)) * (w3 - f(4))
    l0 := (l0 + l1) * (l2 + l3) - (l1 * l2 + l3)
    a[w0 + f(1) w1 + f(2)] := a[w2 * 2 w3 + 1] + a[f(5) f(6)]
    r := a[a[x w1] a[w2 w3]]
  END p
END f
