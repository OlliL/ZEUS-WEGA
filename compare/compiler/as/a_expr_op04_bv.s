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
  wval 0 MOD 0
  wval 0 MOD 1
  wval 0 MOD 5
  wval 0 MOD -5
  wval 0 MOD %7F
  wval 0 MOD %FF
  wval 0 MOD %7FFF
  wval 0 MOD %FFFF
  wval 0 MOD %8000
  wval 0 MOD %12345678
  wval 0 MOD %FFFFFFFF
  wval 0 MOD 'A'
  wval 0 MOD 'AB'
  wval 0 MOD K
  wval 0 MOD KN
  wval 0 MOD SIZEOF REC
  wval 0 MOD back
  wval 0 MOD fwd
  wval 0 MOD xdat
  wval 0 MOD other
  wval 0 MOD 33
  wval 0 MOD 16
  wval 0 MOD 32
  wval 1 MOD 0
  wval 1 MOD 1
  wval 1 MOD 5
  wval 1 MOD -5
  wval 1 MOD %7F
  wval 1 MOD %FF
  wval 1 MOD %7FFF
  wval 1 MOD %FFFF
  wval 1 MOD %8000
  wval 1 MOD %12345678
  wval 1 MOD %FFFFFFFF
  wval 1 MOD 'A'
  wval 1 MOD 'AB'
  wval 1 MOD K
  wval 1 MOD KN
  wval 1 MOD SIZEOF REC
  wval 1 MOD back
  wval 1 MOD fwd
  wval 1 MOD xdat
  wval 1 MOD other
  wval 1 MOD 33
  wval 1 MOD 16
  wval 1 MOD 32
  wval 5 MOD 0
  wval 5 MOD 1
  wval 5 MOD 5
  wval 5 MOD -5
  wval 5 MOD %7F
  wval 5 MOD %FF
  wval 5 MOD %7FFF
  wval 5 MOD %FFFF
  wval 5 MOD %8000
  wval 5 MOD %12345678
  wval 5 MOD %FFFFFFFF
  wval 5 MOD 'A'
  wval 5 MOD 'AB'
  wval 5 MOD K
  wval 5 MOD KN
  wval 5 MOD SIZEOF REC
  wval 5 MOD back
  wval 5 MOD fwd
  wval 5 MOD xdat
  wval 5 MOD other
  wval 5 MOD 33
  wval 5 MOD 16
  wval 5 MOD 32
  wval -5 MOD 0
  wval -5 MOD 1
  wval -5 MOD 5
  wval -5 MOD -5
  wval -5 MOD %7F
  wval -5 MOD %FF
  wval -5 MOD %7FFF
  wval -5 MOD %FFFF
  wval -5 MOD %8000
  wval -5 MOD %12345678
  wval -5 MOD %FFFFFFFF
  wval -5 MOD 'A'
  wval -5 MOD 'AB'
  wval -5 MOD K
  wval -5 MOD KN
  wval -5 MOD SIZEOF REC
  wval -5 MOD back
  wval -5 MOD fwd
  wval -5 MOD xdat
  wval -5 MOD other
  wval -5 MOD 33
  wval -5 MOD 16
  wval -5 MOD 32
  wval %7F MOD 0
  wval %7F MOD 1
  wval %7F MOD 5
  wval %7F MOD -5
  wval %7F MOD %7F
  wval %7F MOD %FF
  wval %7F MOD %7FFF
  wval %7F MOD %FFFF
  wval %7F MOD %8000
  wval %7F MOD %12345678
  wval %7F MOD %FFFFFFFF
  wval %7F MOD 'A'
  wval %7F MOD 'AB'
  wval %7F MOD K
  wval %7F MOD KN
  wval %7F MOD SIZEOF REC
  wval %7F MOD back
  wval %7F MOD fwd
  wval %7F MOD xdat
  wval %7F MOD other
  wval %7F MOD 33
  wval %7F MOD 16
  wval %7F MOD 32
  wval %FF MOD 0
  wval %FF MOD 1
  wval %FF MOD 5
  wval %FF MOD -5
  wval %FF MOD %7F
  wval %FF MOD %FF
  wval %FF MOD %7FFF
  wval %FF MOD %FFFF
  wval %FF MOD %8000
  wval %FF MOD %12345678
  wval %FF MOD %FFFFFFFF
  wval %FF MOD 'A'
  wval %FF MOD 'AB'
  wval %FF MOD K
  wval %FF MOD KN
  wval %FF MOD SIZEOF REC
  wval %FF MOD back
  wval %FF MOD fwd
  wval %FF MOD xdat
  wval %FF MOD other
  wval %FF MOD 33
  wval %FF MOD 16
  wval %FF MOD 32
  wval %7FFF MOD 0
  wval %7FFF MOD 1
  wval %7FFF MOD 5
  wval %7FFF MOD -5
  wval %7FFF MOD %7F
  wval %7FFF MOD %FF
  wval %7FFF MOD %7FFF
  wval %7FFF MOD %FFFF
  wval %7FFF MOD %8000
  wval %7FFF MOD %12345678
  wval %7FFF MOD %FFFFFFFF
  wval %7FFF MOD 'A'
  wval %7FFF MOD 'AB'
  wval %7FFF MOD K
  wval %7FFF MOD KN
  wval %7FFF MOD SIZEOF REC
  wval %7FFF MOD back
  wval %7FFF MOD fwd
  wval %7FFF MOD xdat
  wval %7FFF MOD other
  wval %7FFF MOD 33
  wval %7FFF MOD 16
  wval %7FFF MOD 32
  wval %FFFF MOD 0
  wval %FFFF MOD 1
  wval %FFFF MOD 5
  wval %FFFF MOD -5
  wval %FFFF MOD %7F
  wval %FFFF MOD %FF
  wval %FFFF MOD %7FFF
  wval %FFFF MOD %FFFF
  wval %FFFF MOD %8000
  wval %FFFF MOD %12345678
  wval %FFFF MOD %FFFFFFFF
  wval %FFFF MOD 'A'
  wval %FFFF MOD 'AB'
  wval %FFFF MOD K
  wval %FFFF MOD KN
  wval %FFFF MOD SIZEOF REC
  wval %FFFF MOD back
  wval %FFFF MOD fwd
  wval %FFFF MOD xdat
  wval %FFFF MOD other
  wval %FFFF MOD 33
  wval %FFFF MOD 16
  wval %FFFF MOD 32
  wval %8000 MOD 0
  wval %8000 MOD 1
  wval %8000 MOD 5
  wval %8000 MOD -5
  wval %8000 MOD %7F
  wval %8000 MOD %FF
  wval %8000 MOD %7FFF
  wval %8000 MOD %FFFF
  wval %8000 MOD %8000
  wval %8000 MOD %12345678
  wval %8000 MOD %FFFFFFFF
  wval %8000 MOD 'A'
  wval %8000 MOD 'AB'
  wval %8000 MOD K
  wval %8000 MOD KN
  wval %8000 MOD SIZEOF REC
  wval %8000 MOD back
  wval %8000 MOD fwd
  wval %8000 MOD xdat
  wval %8000 MOD other
  wval %8000 MOD 33
  wval %8000 MOD 16
  wval %8000 MOD 32
  wval %12345678 MOD 0
  wval %12345678 MOD 1
  wval %12345678 MOD 5
  wval %12345678 MOD -5
  wval %12345678 MOD %7F
  wval %12345678 MOD %FF
  wval %12345678 MOD %7FFF
  wval %12345678 MOD %FFFF
  wval %12345678 MOD %8000
  wval %12345678 MOD %12345678
  wval %12345678 MOD %FFFFFFFF
  wval %12345678 MOD 'A'
  wval %12345678 MOD 'AB'
  wval %12345678 MOD K
  wval %12345678 MOD KN
  wval %12345678 MOD SIZEOF REC
  wval %12345678 MOD back
  wval %12345678 MOD fwd
  wval %12345678 MOD xdat
  wval %12345678 MOD other
  wval %12345678 MOD 33
  wval %12345678 MOD 16
  wval %12345678 MOD 32
  wval %FFFFFFFF MOD 0
  wval %FFFFFFFF MOD 1
  wval %FFFFFFFF MOD 5
  wval %FFFFFFFF MOD -5
  wval %FFFFFFFF MOD %7F
  wval %FFFFFFFF MOD %FF
  wval %FFFFFFFF MOD %7FFF
  wval %FFFFFFFF MOD %FFFF
  wval %FFFFFFFF MOD %8000
  wval %FFFFFFFF MOD %12345678
  wval %FFFFFFFF MOD %FFFFFFFF
  wval %FFFFFFFF MOD 'A'
  wval %FFFFFFFF MOD 'AB'
  wval %FFFFFFFF MOD K
  wval %FFFFFFFF MOD KN
  wval %FFFFFFFF MOD SIZEOF REC
  wval %FFFFFFFF MOD back
  wval %FFFFFFFF MOD fwd
  wval %FFFFFFFF MOD xdat
  wval %FFFFFFFF MOD other
  wval %FFFFFFFF MOD 33
  wval %FFFFFFFF MOD 16
  wval %FFFFFFFF MOD 32
  wval 'A' MOD 0
  wval 'A' MOD 1
  wval 'A' MOD 5
  wval 'A' MOD -5
  wval 'A' MOD %7F
  wval 'A' MOD %FF
  wval 'A' MOD %7FFF
  wval 'A' MOD %FFFF
  wval 'A' MOD %8000
  wval 'A' MOD %12345678
  wval 'A' MOD %FFFFFFFF
  wval 'A' MOD 'A'
  wval 'A' MOD 'AB'
  wval 'A' MOD K
  wval 'A' MOD KN
  wval 'A' MOD SIZEOF REC
  wval 'A' MOD back
  wval 'A' MOD fwd
  wval 'A' MOD xdat
  wval 'A' MOD other
  wval 'A' MOD 33
  wval 'A' MOD 16
  wval 'A' MOD 32
  wval 'AB' MOD 0
  wval 'AB' MOD 1
  wval 'AB' MOD 5
  wval 'AB' MOD -5
  wval 'AB' MOD %7F
  wval 'AB' MOD %FF
  wval 'AB' MOD %7FFF
  wval 'AB' MOD %FFFF
  wval 'AB' MOD %8000
  wval 'AB' MOD %12345678
  wval 'AB' MOD %FFFFFFFF
  wval 'AB' MOD 'A'
  wval 'AB' MOD 'AB'
  wval 'AB' MOD K
  wval 'AB' MOD KN
  wval 'AB' MOD SIZEOF REC
  wval 'AB' MOD back
  wval 'AB' MOD fwd
  wval 'AB' MOD xdat
  wval 'AB' MOD other
  wval 'AB' MOD 33
  wval 'AB' MOD 16
  wval 'AB' MOD 32
  wval K MOD 0
  wval K MOD 1
  wval K MOD 5
  wval K MOD -5
  wval K MOD %7F
  wval K MOD %FF
  wval K MOD %7FFF
  wval K MOD %FFFF
  wval K MOD %8000
  wval K MOD %12345678
  wval K MOD %FFFFFFFF
  wval K MOD 'A'
  wval K MOD 'AB'
  wval K MOD K
  wval K MOD KN
  wval K MOD SIZEOF REC
  wval K MOD back
  wval K MOD fwd
  wval K MOD xdat
  wval K MOD other
  wval K MOD 33
  wval K MOD 16
  wval K MOD 32
  wval KN MOD 0
  wval KN MOD 1
  wval KN MOD 5
  wval KN MOD -5
  wval KN MOD %7F
  wval KN MOD %FF
  wval KN MOD %7FFF
  wval KN MOD %FFFF
  wval KN MOD %8000
  wval KN MOD %12345678
  wval KN MOD %FFFFFFFF
  wval KN MOD 'A'
  wval KN MOD 'AB'
  wval KN MOD K
  wval KN MOD KN
  wval KN MOD SIZEOF REC
  wval KN MOD back
  wval KN MOD fwd
  wval KN MOD xdat
  wval KN MOD other
  wval KN MOD 33
  wval KN MOD 16
  wval KN MOD 32
  wval SIZEOF REC MOD 0
  wval SIZEOF REC MOD 1
  wval SIZEOF REC MOD 5
  wval SIZEOF REC MOD -5
  wval SIZEOF REC MOD %7F
  wval SIZEOF REC MOD %FF
  wval SIZEOF REC MOD %7FFF
  wval SIZEOF REC MOD %FFFF
  wval SIZEOF REC MOD %8000
  wval SIZEOF REC MOD %12345678
  wval SIZEOF REC MOD %FFFFFFFF
  wval SIZEOF REC MOD 'A'
  wval SIZEOF REC MOD 'AB'
  wval SIZEOF REC MOD K
  wval SIZEOF REC MOD KN
  wval SIZEOF REC MOD SIZEOF REC
  wval SIZEOF REC MOD back
  wval SIZEOF REC MOD fwd
  wval SIZEOF REC MOD xdat
  wval SIZEOF REC MOD other
  wval SIZEOF REC MOD 33
  wval SIZEOF REC MOD 16
  wval SIZEOF REC MOD 32
  wval back MOD 0
  wval back MOD 1
  wval back MOD 5
  wval back MOD -5
  wval back MOD %7F
  wval back MOD %FF
  wval back MOD %7FFF
  wval back MOD %FFFF
  wval back MOD %8000
  wval back MOD %12345678
  wval back MOD %FFFFFFFF
  wval back MOD 'A'
  wval back MOD 'AB'
  wval back MOD K
  wval back MOD KN
  wval back MOD SIZEOF REC
  wval back MOD back
  wval back MOD fwd
  wval back MOD xdat
  wval back MOD other
  wval back MOD 33
  wval back MOD 16
  wval back MOD 32
  wval fwd MOD 0
  wval fwd MOD 1
  wval fwd MOD 5
  wval fwd MOD -5
  wval fwd MOD %7F
  wval fwd MOD %FF
  wval fwd MOD %7FFF
  wval fwd MOD %FFFF
  wval fwd MOD %8000
  wval fwd MOD %12345678
  wval fwd MOD %FFFFFFFF
  wval fwd MOD 'A'
  wval fwd MOD 'AB'
  wval fwd MOD K
  wval fwd MOD KN
  wval fwd MOD SIZEOF REC
  wval fwd MOD back
  wval fwd MOD fwd
  wval fwd MOD xdat
  wval fwd MOD other
  wval fwd MOD 33
  wval fwd MOD 16
  wval fwd MOD 32
  wval xdat MOD 0
  wval xdat MOD 1
  wval xdat MOD 5
  wval xdat MOD -5
  wval xdat MOD %7F
  wval xdat MOD %FF
  wval xdat MOD %7FFF
  wval xdat MOD %FFFF
  wval xdat MOD %8000
  wval xdat MOD %12345678
  wval xdat MOD %FFFFFFFF
  wval xdat MOD 'A'
  wval xdat MOD 'AB'
  wval xdat MOD K
  wval xdat MOD KN
  wval xdat MOD SIZEOF REC
  wval xdat MOD back
  wval xdat MOD fwd
  wval xdat MOD xdat
  wval xdat MOD other
  wval xdat MOD 33
  wval xdat MOD 16
  wval xdat MOD 32
  wval other MOD 0
  wval other MOD 1
  wval other MOD 5
  wval other MOD -5
  wval other MOD %7F
  wval other MOD %FF
  wval other MOD %7FFF
  wval other MOD %FFFF
  wval other MOD %8000
  wval other MOD %12345678
  wval other MOD %FFFFFFFF
  wval other MOD 'A'
  wval other MOD 'AB'
  wval other MOD K
  wval other MOD KN
  wval other MOD SIZEOF REC
  wval other MOD back
  wval other MOD fwd
  wval other MOD xdat
  wval other MOD other
  wval other MOD 33
  wval other MOD 16
  wval other MOD 32
  wval 33 MOD 0
  wval 33 MOD 1
  wval 33 MOD 5
  wval 33 MOD -5
  wval 33 MOD %7F
  wval 33 MOD %FF
  wval 33 MOD %7FFF
  wval 33 MOD %FFFF
  wval 33 MOD %8000
  wval 33 MOD %12345678
  wval 33 MOD %FFFFFFFF
  wval 33 MOD 'A'
  wval 33 MOD 'AB'
  wval 33 MOD K
  wval 33 MOD KN
  wval 33 MOD SIZEOF REC
  wval 33 MOD back
  wval 33 MOD fwd
  wval 33 MOD xdat
  wval 33 MOD other
  wval 33 MOD 33
  wval 33 MOD 16
  wval 33 MOD 32
  wval 16 MOD 0
  wval 16 MOD 1
  wval 16 MOD 5
  wval 16 MOD -5
  wval 16 MOD %7F
  wval 16 MOD %FF
  wval 16 MOD %7FFF
  wval 16 MOD %FFFF
  wval 16 MOD %8000
  wval 16 MOD %12345678
  wval 16 MOD %FFFFFFFF
  wval 16 MOD 'A'
  wval 16 MOD 'AB'
  wval 16 MOD K
  wval 16 MOD KN
  wval 16 MOD SIZEOF REC
  wval 16 MOD back
  wval 16 MOD fwd
  wval 16 MOD xdat
  wval 16 MOD other
  wval 16 MOD 33
  wval 16 MOD 16
  wval 16 MOD 32
  wval 32 MOD 0
  wval 32 MOD 1
  wval 32 MOD 5
  wval 32 MOD -5
  wval 32 MOD %7F
  wval 32 MOD %FF
  wval 32 MOD %7FFF
  wval 32 MOD %FFFF
  wval 32 MOD %8000
  wval 32 MOD %12345678
  wval 32 MOD %FFFFFFFF
  wval 32 MOD 'A'
  wval 32 MOD 'AB'
  wval 32 MOD K
  wval 32 MOD KN
  wval 32 MOD SIZEOF REC
  wval 32 MOD back
  wval 32 MOD fwd
  wval 32 MOD xdat
  wval 32 MOD other
  wval 32 MOD 33
  wval 32 MOD 16
  wval 32 MOD 32
fwd:
  ret
END tproc
END t
