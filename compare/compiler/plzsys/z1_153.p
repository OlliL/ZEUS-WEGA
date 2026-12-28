m0 MODULE
CONSTANT
  K0 := 0
  K1 := 6
  K2 := (300 + 2) * 2
TYPE
  R RECORD [fSHORT_INTEGER SHORT_INTEGER fWORD WORD fLONG LONG fBYTE BYTE fINTEGER INTEGER fLONG_INTEGER LONG_INTEGER nx ^R vBYTE ARRAY [6 BYTE] vWORD ARRAY [4 WORD] vLONG ARRAY [5 LONG] vSHORT_INTEGER ARRAY [4 SHORT_INTEGER] vINTEGER ARRAY [5 INTEGER] vLONG_INTEGER ARRAY [6 LONG_INTEGER]]
  PR ^R
  TBYTE ^BYTE
  ABYTE ARRAY [8 BYTE]
  TWORD ^WORD
  AWORD ARRAY [200 WORD]
  TLONG ^LONG
  ALONG ARRAY [200 LONG]
  TSHORT_INTEGER ^SHORT_INTEGER
  ASHORT_INTEGER ARRAY [5 SHORT_INTEGER]
  TINTEGER ^INTEGER
  AINTEGER ARRAY [8 INTEGER]
  TLONG_INTEGER ^LONG_INTEGER
  ALONG_INTEGER ARRAY [8 LONG_INTEGER]
EXTERNAL
  aBYTE ABYTE
  gBYTE ARRAY [4 5 BYTE]
  pBYTE TBYTE
  paBYTE ^ABYTE
  pfBYTE TBYTE
  el21 LONG
  el22 LONG
  ei42 INTEGER
  xr R
  xs PROCEDURE (WORD LONG)
  fr PROCEDURE (R) RETURNS (R)
  ptrs PROCEDURE (PR TBYTE TBYTE)
  many PROCEDURE (BYTE WORD LONG INTEGER LONG WORD BYTE R)
  two PROCEDURE (WORD BYTE) RETURNS (WORD LONG)
  sub PROCEDURE
  xfBYTE PROCEDURE (BYTE) RETURNS (BYTE)
  xfWORD PROCEDURE (WORD) RETURNS (WORD)
  xfLONG PROCEDURE (LONG) RETURNS (LONG)
  xfSHORT_INTEGER PROCEDURE (SHORT_INTEGER) RETURNS (SHORT_INTEGER)
  xfINTEGER PROCEDURE (INTEGER) RETURNS (INTEGER)
  xfLONG_INTEGER PROCEDURE (LONG_INTEGER) RETURNS (LONG_INTEGER)
GLOBAL
  gb00 BYTE
  gb02 BYTE
  bBYTE BYTE
  bWORD WORD
  aLONG ALONG
  gLONG ARRAY [4 5 LONG]
  pLONG TLONG
  paLONG ^ALONG
  pfLONG TLONG
  bLONG LONG
  bSHORT_INTEGER SHORT_INTEGER
  gi41 INTEGER
  aINTEGER AINTEGER
  gINTEGER ARRAY [4 5 INTEGER]
  pINTEGER TINTEGER
  paINTEGER ^AINTEGER
  pfINTEGER TINTEGER
  bINTEGER INTEGER
  gl50 LONG_INTEGER
  gl51 LONG_INTEGER
  aLONG_INTEGER ALONG_INTEGER
  gLONG_INTEGER ARRAY [4 5 LONG_INTEGER]
  pLONG_INTEGER TLONG_INTEGER
  paLONG_INTEGER ^ALONG_INTEGER
  pfLONG_INTEGER TLONG_INTEGER
  bLONG_INTEGER LONG_INTEGER
INTERNAL
  ib01 BYTE
  iw10 WORD
  iw11 WORD
  iw12 WORD
  aWORD AWORD
  gWORD ARRAY [4 5 WORD]
  pWORD TWORD
  paWORD ^AWORD
  pfWORD TWORD
  il20 LONG
  is30 SHORT_INTEGER
  aSHORT_INTEGER ASHORT_INTEGER
  gSHORT_INTEGER ARRAY [4 5 SHORT_INTEGER]
  pSHORT_INTEGER TSHORT_INTEGER
  paSHORT_INTEGER ^ASHORT_INTEGER
  pfSHORT_INTEGER TSHORT_INTEGER
  ii40 INTEGER
  r R
  ar ARRAY [4 R]
  pr PR
  k WORD
INTERNAL
  i0 ARRAY [2 ARRAY [3 WORD]] := [[1 2 3] [8]]
  i1 ARRAY [4 RECORD [x BYTE]] := [[1] ...]
  i2 ARRAY [* WORD] := [10 128 8]
  i3 RECORD [a BYTE b SHORT_INTEGER c ARRAY [2 WORD]] := [1 127 [3 4]]
  fnBYTE PROCEDURE (x BYTE) RETURNS (y BYTE)
    ENTRY
      y := x + 1
  END fnBYTE
  fnWORD PROCEDURE (x WORD) RETURNS (y WORD)
    ENTRY
      y := x + 1
  END fnWORD
  fnLONG PROCEDURE (x LONG) RETURNS (y LONG)
    ENTRY
      y := x + 1
  END fnLONG
  fnSHORT_INTEGER PROCEDURE (x SHORT_INTEGER) RETURNS (y SHORT_INTEGER)
    ENTRY
      y := x + 1
  END fnSHORT_INTEGER
  fnINTEGER PROCEDURE (x INTEGER) RETURNS (y INTEGER)
    ENTRY
      y := x + 1
  END fnINTEGER
  fnLONG_INTEGER PROCEDURE (x LONG_INTEGER) RETURNS (y LONG_INTEGER)
    ENTRY
      y := x + 1
  END fnLONG_INTEGER
GLOBAL
  main0 PROCEDURE (qWORD WORD qBYTE BYTE) RETURNS (res BYTE)
    LOCAL
      lBYTE zBYTE BYTE
      lWORD zWORD WORD
      lSHORT_INTEGER zSHORT_INTEGER SHORT_INTEGER
      lr R
      big ARRAY [300 BYTE]
    ENTRY
    pr^.nx^ := ar[1]
    L1 DO
      IF gSHORT_INTEGER[1 xfINTEGER(gINTEGER[0 3])]
        CASE 0 THEN
        CASE 6 THEN
        CASE 12 14 16 THEN
        IF ei42
          CASE 90 THEN
          ii40 := INTEGER (ABS K2)
          CASE 93 THEN
          CASE 96 THEN
          gSHORT_INTEGER[xfBYTE(gb00) 3] += ((SHORT_INTEGER (- aLONG[xr.fINTEGER]))) OR (xfSHORT_INTEGER(NOT ((zSHORT_INTEGER))))
          CASE 99 THEN
          CASE 102 103 104 THEN
          many(aBYTE[4] (zWORD - iw11) (xfLONG%80- (paLONG^[0] / el22))) (%80 OR (ei42 MOD ii40)) ((NOT (il20 MOD el21)) AND ((LONG gi41))) (NOT (WORD lr.vLONG[3])) (((BYTE r.fWORD)) MOD ((lBYTE / (gBYTE[3 lWORD])))) lr)
          CASE 105 106 107 THEN
          CASE 108 109 THEN
        FI
        ELSE
        IF xfWORD(gWORD[iw12 3])
          CASE 0 THEN
          CASE 3 THEN
          is30 -= fnSHORT_INTEGER(SHORT_INTEGER ((ABS r.vBYTE[3]) * ((gBYTE[gi41 zWORD]) MOD aBYTE[iw12])))
          ELSE
          ib01 -= (lr.vBYTE[zWORD] + ib01) - (SIZEOF WORD)
        FI
      FI
      lr := ar[1]
      IF lr <> lr THEN EXIT FI
    OD
    IF aINTEGER[gi41] XOR (ei42 - (ii40 / ei42)) = aINTEGER[3] OR (INTEGER (xfLONG_INTEGER(gl51))) THEN
      L2 DO
        xr := ar[K1]
        pINTEGER := #aINTEGER[k]
        IF pr^.fLONG_INTEGER = gl50 THEN EXIT FI
      OD
      IF NOT (1 - gb00) <= (xr.fBYTE) THEN
        many((BYTE 16) (xfWORD(16)) (xfLONG(el22)) (INTEGER zSHORT_INTEGER) %8000 (fnWORD(zWORD)) zBYTE lr)
      FI
    FI
    IF - (- ('a' * 255))
      CASE 40 THEN
      zWORD += aWORD[1]
      CASE 43 THEN
      CASE 46 47 THEN
      CASE 49 THEN
      el22 := il20 XOR (LONG aLONG_INTEGER[ii40])
      CASE 52 53 THEN
    FI
    ptrs(pr pBYTE #'text%R')
    IF WORD (+ 3)
      CASE 0 13 26 THEN
      CASE 39 THEN
      gLONG[1 + pWORD^] := LONG 100
      CASE 78 91 THEN
      CASE 117 2 THEN
      xs(15, (255))
      CASE 28 THEN
      IF ((2 + 3)) < (INTEGER (LONG pr^.nx^.fINTEGER)) * ii40 THEN
        many(((BYTE (aBYTE[paWORD^[0]] MOD (gBYTE[iw10 3]))) XOR (- ((gBYTE[3 0]) / lr.vBYTE[0]))) (ABS (+ (NOT aWORD[3]))) ((%FFFF)) 17 (((-1) - aLONG[r.fINTEGER]) OR el21) (WORD (((gWORD[pr^.vBYTE[K1] gb00]) AND iw12) XOR zWORD)) ((BYTE (aSHORT_INTEGER[3] + is30)) MOD (NOT xr.fBYTE)) lr)
        pr^ := pr^
      FI
      CASE 67 80 THEN
      IF pWORD <> pWORD ANDIF (lBYTE AND (zBYTE + paBYTE^[iw10])) + ((aBYTE[1] / res) - 16) >= ABS (lr.fBYTE OR (xfBYTE(lBYTE))) ANDIF (zSHORT_INTEGER <= ((pSHORT_INTEGER^ OR lSHORT_INTEGER) AND aSHORT_INTEGER[0]) / 0) THEN
        L3 DO
          lr := fr(pr^)
          IF 300 > ((ABS el22)) MOD aLONG[xr.fBYTE] THEN EXIT FI
        OD
        xr.fLONG_INTEGER := fnLONG_INTEGER(gl51)
      FI
    FI
    IF r <> pr^ THEN
    ELSE
      zWORD := iw11
    FI
  END main0
GLOBAL
  main1 PROCEDURE (qSHORT_INTEGER SHORT_INTEGER qBYTE BYTE) RETURNS (res BYTE)
    LOCAL
      lr R
    ENTRY
    pr^.vWORD[0] el22 := two(fnWORD((iw12 - (gWORD[K1 1])) AND (-2)) aBYTE[ABS iw11])
    L4 DO
      IF ((el21 + el22) OR (LONG aINTEGER[gi41])) < %8000 OR el21 THEN
      FI
      IF xfWORD(- ((gWORD[K1 iw10]) - pr^.vWORD[1])) > ((xfWORD(iw12)) - ((pr^.nx^.fWORD))) THEN EXIT FI
    OD
    IF 4 <= (((pr^.nx^.fWORD)) + iw10) THEN
    FI
    ar[r.vINTEGER[gb00] + ii40] := fr(r)
    xs(xfWORD(- (+ iw11)), (ABS pr^.nx^.fLONG))
    L5 DO
      IF (-2)
        CASE 1 2 THEN
        CASE 4 5 6 THEN
        ar[1].fWORD r.fLONG := two(fnWORD(ABS iw10) BYTE ii40)
        CASE 7 THEN
        CASE 10 THEN
        IF ei42
          CASE 0 THEN
        FI
        CASE 13 THEN
        r.vBYTE[K1] += res
        CASE 16 17 THEN
        pr^.vBYTE[+ ii40] -= qBYTE
        ELSE
        IF K1
          CASE 0 1 THEN
          paWORD^[1] el22 := two((((iw11)) AND (WORD aINTEGER[iw10])) / (-2) gb02)
          CASE 3 THEN
          gWORD[pr^.fWORD * r.vWORD[iw12] 3] il20 := two(-2 ((res XOR qBYTE) MOD qBYTE) AND (qBYTE AND (gb00 * res)))
          CASE 6 THEN
          r.fWORD el21 := two((iw12) ((gb02 + ar[1].fBYTE) - (lr.vBYTE[pr^.fWORD] AND ib01)) AND gb00)
          CASE 9 10 THEN
          CASE 12 13 14 THEN
          EXIT
        FI
      FI
      IF r = r THEN EXIT FI
    OD
    iw11 gLONG[gWORD[0 0] K1] := two(aWORD[gb00] (+ (ABS qBYTE)) AND gb02)
  END main1
GLOBAL
  main2 PROCEDURE (qLONG_INTEGER LONG_INTEGER)
    LOCAL
      lLONG_INTEGER zLONG_INTEGER LONG_INTEGER
      lr R
    ENTRY
    ii40 += fnINTEGER(NOT (INTEGER (WORD (gBYTE[K1 aINTEGER[iw10]]))))
    IF (+ gb02) <> gb02 THEN
      IF is30
        CASE 0 13 THEN
        CASE 39 52 THEN
        CASE 78 THEN
        IF ((il20 AND (LONG pBYTE^)) / (LONG ((gSHORT_INTEGER[1 K1]) + is30))) * 3
          CASE 90 THEN
          pr := PR #lr
          CASE 96 98 THEN
          pr := NIL
          CASE 102 104 106 THEN
          pBYTE := NIL
          CASE 108 110 112 THEN
          xr.fWORD := WORD pBYTE
          CASE 114 THEN
          aWORD[NOT ((gWORD[3 gb02]))] := WORD pr
          CASE 120 THEN
          CASE 126 THEN
          aINTEGER[(paINTEGER^[1] XOR (gINTEGER[paBYTE^[3] K1])) OR (INTEGER aWORD[K1])] := pr^.nx^.fINTEGER
          CASE 4 6 8 THEN
          ELSE
          lLONG_INTEGER -= %FFFF MOD lLONG_INTEGER
        FI
        CASE 117 2 15 THEN
        CASE 28 41 54 THEN
        L6: DO
          iw11 r.fLONG := two(%80 ib01)
          IF WORD (ABS (el21 OR el22)) = WORD r.vBYTE[aBYTE[1]] THEN EXIT FI
        OD
        CASE 67 THEN
        CASE 106 THEN
        CASE 17 THEN
        gBYTE[fnBYTE(pr^.fBYTE) (pr^.vINTEGER[gi41])] -= (BYTE (LONG ((iw12)))) AND (((gb02 * ib01) OR (xfBYTE(pr^.fBYTE))))
      FI
    ELSE
      pWORD := INC INC pWORD
    FI
    IF lr = pr^.nx^ ANDIF NOT (LONG_INTEGER gi41) >= (zLONG_INTEGER) THEN
    ELSE
      IF - (is30 / (ar[1].fSHORT_INTEGER + pr^.vSHORT_INTEGER[K1])) <= 4 THEN
        pr := PR #xr
        IF K0
          CASE 90 92 94 THEN
          CASE 96 98 100 THEN
          CASE 102 104 THEN
          CASE 108 THEN
          paWORD^[gb02] -= iw10
          CASE 114 THEN
          CASE 120 THEN
          pr^.fLONG_INTEGER -= fnLONG_INTEGER(gl50)
          CASE 126 THEN
          CASE 4 6 8 THEN
        FI
      FI
    FI
    IF (SIZEOF WORD) + el22 > (xr.fLONG XOR (NOT il20)) + el21 THEN
    FI
  END main2
END m0
