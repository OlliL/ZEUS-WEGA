t MODULE
CONSTANT
  K := 7
  KN := -3
TYPE
  REC RECORD [a b BYTE w WORD l LONG]
EXTERNAL
  xdat WORD
GLOBAL
  other WORD
GLOBAL
tproc PROCEDURE
ENTRY
back:
  wval -0
  wval -1
  wval -5
  wval --5
  wval -%7F
  wval -%FF
  wval -%7FFF
  wval -%FFFF
  wval -%8000
  wval -%12345678
  wval -%FFFFFFFF
  wval -'A'
  wval -'AB'
  wval -K
  wval -KN
  wval -SIZEOF REC
  wval -back
  wval -fwd
  wval -xdat
  wval -other
  wval -33
  wval -16
  wval -32
  wval +0
  wval +1
  wval +5
  wval +-5
  wval +%7F
  wval +%FF
  wval +%7FFF
  wval +%FFFF
  wval +%8000
  wval +%12345678
  wval +%FFFFFFFF
  wval +'A'
  wval +'AB'
  wval +K
  wval +KN
  wval +SIZEOF REC
  wval +back
  wval +fwd
  wval +xdat
  wval +other
  wval +33
  wval +16
  wval +32
  wval LNOT 0
  wval LNOT 1
  wval LNOT 5
  wval LNOT -5
  wval LNOT %7F
  wval LNOT %FF
  wval LNOT %7FFF
  wval LNOT %FFFF
  wval LNOT %8000
  wval LNOT %12345678
  wval LNOT %FFFFFFFF
  wval LNOT 'A'
  wval LNOT 'AB'
  wval LNOT K
  wval LNOT KN
  wval LNOT SIZEOF REC
  wval LNOT back
  wval LNOT fwd
  wval LNOT xdat
  wval LNOT other
  wval LNOT 33
  wval LNOT 16
  wval LNOT 32
  wval - -0
  wval - -1
  wval - -5
  wval - --5
  wval - -%7F
  wval - -%FF
  wval - -%7FFF
  wval - -%FFFF
  wval - -%8000
  wval - -%12345678
  wval - -%FFFFFFFF
  wval - -'A'
  wval - -'AB'
  wval - -K
  wval - -KN
  wval - -SIZEOF REC
  wval - -back
  wval - -fwd
  wval - -xdat
  wval - -other
  wval - -33
  wval - -16
  wval - -32
  wval LNOT LNOT 0
  wval LNOT LNOT 1
  wval LNOT LNOT 5
  wval LNOT LNOT -5
  wval LNOT LNOT %7F
  wval LNOT LNOT %FF
  wval LNOT LNOT %7FFF
  wval LNOT LNOT %FFFF
  wval LNOT LNOT %8000
  wval LNOT LNOT %12345678
  wval LNOT LNOT %FFFFFFFF
  wval LNOT LNOT 'A'
  wval LNOT LNOT 'AB'
  wval LNOT LNOT K
  wval LNOT LNOT KN
  wval LNOT LNOT SIZEOF REC
  wval LNOT LNOT back
  wval LNOT LNOT fwd
  wval LNOT LNOT xdat
  wval LNOT LNOT other
  wval LNOT LNOT 33
  wval LNOT LNOT 16
  wval LNOT LNOT 32
  wval -(0)
  wval -(1)
  wval -(5)
  wval -(-5)
  wval -(%7F)
  wval -(%FF)
  wval -(%7FFF)
  wval -(%FFFF)
  wval -(%8000)
  wval -(%12345678)
  wval -(%FFFFFFFF)
  wval -('A')
  wval -('AB')
  wval -(K)
  wval -(KN)
  wval -(SIZEOF REC)
  wval -(back)
  wval -(fwd)
  wval -(xdat)
  wval -(other)
  wval -(33)
  wval -(16)
  wval -(32)
fwd:
  ret
END tproc
END t
