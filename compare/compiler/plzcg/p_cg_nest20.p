m MODULE
EXTERNAL
  f PROCEDURE (WORD) RETURNS (WORD)
GLOBAL
  w WORD
  p PROCEDURE
  ENTRY
    w := f(f(f(f(f(f(f(f(f(f(f(f(f(f(f(f(f(f(f(f(w))))))))))))))))))))
  END p
END m
