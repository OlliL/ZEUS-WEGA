m MODULE
INTERNAL
  depth WORD
GLOBAL
  fib PROCEDURE (n WORD) RETURNS (r WORD)
  ENTRY
    IF n < 2 THEN r := n ELSE r := fib(n - 1) + fib(n - 2) FI
  END fib
  ack PROCEDURE (m n WORD) RETURNS (r WORD)
  ENTRY
    IF m = 0 THEN r := n + 1 RETURN FI
    IF n = 0 THEN r := ack(m - 1, 1) ELSE r := ack(m - 1, ack(m, n - 1)) FI
  END ack
  none PROCEDURE
  ENTRY
  END none
  noentry PROCEDURE
  END noentry
  ret PROCEDURE
  ENTRY
    none
    RETURN
    noentry
  END ret
END m
