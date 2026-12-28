m0 MODULE
CONSTANT
  K0 := 0
  K1 := 1
  K2 := (300 + 70) * 2
TYPE
  R RECORD [fSHORT_INTEGER SHORT_INTEGER fINTEGER INTEGER fLONG_INTEGER LONG_INTEGER fLONG LONG fWORD WORD fBYTE BYTE nx ^R vBYTE ARRAY [6 BYTE] vWORD ARRAY [4 WORD] vLONG ARRAY [4 LONG] vSHORT_INTEGER ARRAY [4 SHORT_INTEGER] vINTEGER ARRAY [5 INTEGER] vLONG_INTEGER ARRAY [4 LONG_INTEGER]]
  PR ^R
  TBYTE ^BYTE
  ABYTE ARRAY [200 BYTE]
  TWORD ^WORD
  AWORD ARRAY [8 WORD]
  TLONG ^LONG
  ALONG ARRAY [8 LONG]
  TSHORT_INTEGER ^SHORT_INTEGER
  ASHORT_INTEGER ARRAY [200 SHORT_INTEGER]
  TINTEGER ^INTEGER
  AINTEGER ARRAY [8 INTEGER]
  TLONG_INTEGER ^LONG_INTEGER
  ALONG_INTEGER ARRAY [5 LONG_INTEGER]
EXTERNAL
  eb00 BYTE
  aBYTE ABYTE
  gBYTE ARRAY [4 5 BYTE]
  pBYTE TBYTE
  paBYTE ^ABYTE
  pfBYTE TBYTE
  ew10 WORD
  el22 LONG
  es31 SHORT_INTEGER
  ei42 INTEGER
  aINTEGER AINTEGER
  gINTEGER ARRAY [4 5 INTEGER]
  pINTEGER TINTEGER
  paINTEGER ^AINTEGER
  pfINTEGER TINTEGER
  el52 LONG_INTEGER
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
  bBYTE BYTE
  bWORD WORD
  gl20 LONG
  gl21 LONG
  aLONG ALONG
  gLONG ARRAY [4 5 LONG]
  pLONG TLONG
  paLONG ^ALONG
  pfLONG TLONG
  bLONG LONG
  aSHORT_INTEGER ASHORT_INTEGER
  gSHORT_INTEGER ARRAY [4 5 SHORT_INTEGER]
  pSHORT_INTEGER TSHORT_INTEGER
  paSHORT_INTEGER ^ASHORT_INTEGER
  pfSHORT_INTEGER TSHORT_INTEGER
  bSHORT_INTEGER SHORT_INTEGER
  gi40 INTEGER
  gi41 INTEGER
  bINTEGER INTEGER
  gl51 LONG_INTEGER
  bLONG_INTEGER LONG_INTEGER
INTERNAL
  iw11 WORD
  aWORD AWORD
  gWORD ARRAY [4 5 WORD]
  pWORD TWORD
  paWORD ^AWORD
  pfWORD TWORD
  is30 SHORT_INTEGER
  il50 LONG_INTEGER
  aLONG_INTEGER ALONG_INTEGER
  gLONG_INTEGER ARRAY [4 5 LONG_INTEGER]
  pLONG_INTEGER TLONG_INTEGER
  paLONG_INTEGER ^ALONG_INTEGER
  pfLONG_INTEGER TLONG_INTEGER
  r R
  ar ARRAY [4 R]
  pr PR
  k WORD
INTERNAL
  i0 ARRAY [2 3 WORD] := [1 2 3 4]
  i1 SHORT_INTEGER := ?
  i2 ARRAY [2 3 BYTE] := [1 2 3 4]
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
  main0 PROCEDURE
    LOCAL
      lr R
    ENTRY
    IF ((7 MOD (pr^.nx^.fWORD - iw11)) / (+ (iw11 OR ew10)) > pr^.vWORD[ei42]) THEN
      iw11 := WORD pBYTE
      L1: DO
        IF -1
          CASE 90 92 THEN
          CASE 96 THEN
          CASE 102 104 106 THEN
          es31 := K0 OR (SHORT_INTEGER (K2 - gl20))
          CASE 108 THEN
          ar[1].fWORD aLONG[K1] := two(aWORD[K1] aBYTE[3])
          CASE 114 116 118 THEN
          pr^.nx^.fWORD -= - (fnWORD(WORD (LONG_INTEGER ei42)))
          CASE 120 122 THEN
          ELSE
          eb00 -= BYTE ((+ (ew10 OR (gWORD[iw11 K1]))) XOR paWORD^[pr^.nx^.fBYTE])
        FI
        eb00 -= aBYTE[(BYTE ei42) AND 4]
        IF pLONG_INTEGER > NIL THEN EXIT FI
      OD
    FI
    gi40 := ((gINTEGER[1 1]) + (INTEGER (INTEGER lr.fINTEGER)))
    IF %80 AND 8 <= xfLONG_INTEGER((LONG_INTEGER aINTEGER[eb00])) THEN
      aLONG[100] += LONG %FF
    FI
    L2: DO
      ar[k] := r
      pr^.vLONG[1] -= (256 - K2)
      IF es31 <= (aSHORT_INTEGER[eb00] * is30) THEN EXIT FI
    OD
    gl20 := el22 MOD gl20
    ar[(gi41)] := pr^
    aLONG_INTEGER[16] -= 256
  END main0
GLOBAL
  main1 PROCEDURE (qSHORT_INTEGER SHORT_INTEGER qBYTE BYTE qLONG LONG qINTEGER INTEGER) RETURNS (res WORD)
    LOCAL
      lINTEGER zINTEGER INTEGER
      lr R
    ENTRY
    IF el52
      CASE 0 1 2 THEN
      CASE 3 THEN
      IF (xfLONG(256) < ((qLONG XOR r.vLONG[K1]) XOR ((pLONG^))) AND (- (qLONG * aLONG[r.fINTEGER]))) THEN
      FI
      CASE 6 7 THEN
      IF (SHORT_INTEGER (SHORT_INTEGER (gl20 - gl21))) * is30
        CASE 1 THEN
        CASE 4 5 THEN
        ei42 := 'ab'
        ELSE
        IF NOT ((+ (gBYTE[pINTEGER^ K1])) MOD (eb00 / r.fBYTE)) <> BYTE (fnINTEGER(+ zINTEGER)) THEN
          pr^.vBYTE[zINTEGER] := BYTE (((xr.fLONG * (gLONG[0 pr^.vWORD[1]])) MOD (el22 MOD (gLONG[1 qBYTE]))) * ((fnLONG(ar[1].fLONG)) - (aLONG[lr.fWORD] - (gLONG[K1 K1]))))
        FI
      FI
      CASE 9 10 THEN
      IF NOT (BYTE (NOT qBYTE)) <= BYTE (fnINTEGER(zINTEGER / pr^.nx^.fINTEGER)) THEN
      ELSE
      FI
      CASE 12 THEN
      CASE 15 THEN
      CASE 18 THEN
      IF BYTE ((ABS ei42)) <= BYTE ((is30 OR is30) - ((gSHORT_INTEGER[0 0]) / r.vSHORT_INTEGER[1])) THEN
        RETURN
      FI
      CASE 21 THEN
      IF 1
        CASE 1 2 THEN
        pr := #ar[k]
        CASE 4 5 6 THEN
        bSHORT_INTEGER := is30
        CASE 7 8 THEN
        IF qBYTE
          CASE 90 91 92 THEN
          ELSE
          aSHORT_INTEGER := aSHORT_INTEGER
        FI
        CASE 10 THEN
        CASE 13 THEN
        CASE 16 THEN
      FI
      ELSE
      IF ABS K0
        CASE 90 91 92 THEN
        L3: DO
          r.fWORD aLONG[0] := two(paWORD^[lr.vBYTE[qINTEGER]] BYTE (- ((is30))))
          lr.vWORD[3] := WORD pr
          ew10 gl20 := two(%FF xfBYTE(10))
          IF (WORD (NOT (fnSHORT_INTEGER(xr.fSHORT_INTEGER))) < ((ew10 + pr^.fWORD))) THEN EXIT FI
        OD
        CASE 93 94 THEN
        IF (gBYTE[res K1]) / (eb00 * (xfBYTE(aBYTE[eb00]))) < (BYTE %80) AND (BYTE K0) THEN
        FI
        CASE 96 97 THEN
        CASE 99 THEN
        CASE 102 THEN
        aLONG[fnINTEGER((gINTEGER[gWORD[lr.fINTEGER iw11] gINTEGER[3 K1]]))] := - ((gLONG[gBYTE[gi41 eb00] 1]) AND ((el22 / gl20)))
        ELSE
        IF LONG_INTEGER (xfWORD((pWORD^ / (gWORD[0 3]))))
          CASE 40 THEN
          CASE 43 THEN
          CASE 46 47 THEN
          CASE 49 THEN
          pLONG := #r.fLONG
          CASE 52 THEN
          gLONG_INTEGER[(gBYTE[3 qINTEGER]) - eb00 + qINTEGER] := ABS 256
          CASE 55 56 57 THEN
          aLONG_INTEGER := aLONG_INTEGER
          ELSE
          pLONG^ += gl21
        FI
      FI
    FI
    IF (aWORD[3] - ((gWORD[paBYTE^[ew10] 3]) AND iw11)) * iw11 < iw11 THEN
      iw11 := WORD #aLONG[1]
      many((gBYTE[1 pINTEGER^]) iw11 xr.fLONG r.vINTEGER[1] (xfLONG(100)) (WORD 2) (BYTE ((pLONG_INTEGER^ AND gl51))) lr)
    FI
    IF el52 < (gLONG_INTEGER[pr^.vBYTE[ar[1].fWORD] zINTEGER]) XOR (ABS (fnLONG_INTEGER(gLONG_INTEGER[aWORD[3] 0]))) THEN
      L4 DO
        RETURN
        L5 DO
          ew10 := WORD #aLONG[1]
          pr := PR #xr
          qSHORT_INTEGER += (xfSHORT_INTEGER(qSHORT_INTEGER))
          IF NOT (fnINTEGER(ei42)) = (INTEGER (aLONG_INTEGER[qINTEGER] AND il50)) - ((zINTEGER - (gINTEGER[gWORD[lr.fWORD K1] paINTEGER^[1]])) AND (gINTEGER[1 1])) THEN EXIT FI
        OD
        IF (LONG qLONG) + (NOT ((gLONG[3 gi40]))) > 1 * gl21 ANDIF xfSHORT_INTEGER((is30 OR (gSHORT_INTEGER[res eb00]))) > (7) THEN EXIT FI
      OD
      L6: DO
        ar[K1] := fr(r)
        ar[k] := pr^
        lINTEGER := ('a')
        IF gLONG_INTEGER[0 3] <= il50 THEN EXIT FI
      OD
    FI
    IF INTEGER ((aLONG_INTEGER[qBYTE] * aLONG_INTEGER[lr.fBYTE]) AND (gl51 AND el52)) <= (INTEGER (SHORT_INTEGER aLONG[0])) XOR gi40 THEN
      aLONG[paWORD^[ei42]] := (aLONG[aBYTE[0] / qBYTE]) + qLONG
    FI
    IF 0 AND (LONG ((BYTE gl51) * (NOT pr^.fBYTE)))
      CASE 0 1 2 THEN
      IF 4 <= fnLONG_INTEGER(el52) THEN
        aWORD[paWORD^[zINTEGER] - (ew10 * res)] := WORD pr
        IF (il50) = gLONG_INTEGER[K1 iw11] THEN
          pr := PR #xr
          xs('a', el22)
        FI
      FI
      CASE 3 THEN
      IF ew10 > aWORD[3] THEN
        ew10 := WORD #aLONG[1]
      FI
      CASE 6 7 8 THEN
      L7: DO
        gLONG_INTEGER[-1 (ew10)] := LONG_INTEGER (is30 MOD (es31 AND 15))
        IF 'ab' = aINTEGER[(iw11)] THEN EXIT FI
      OD
      CASE 9 THEN
      many((eb00 * (fnBYTE(qBYTE AND (gBYTE[iw11 gi41])))) 3 (aLONG[3] + gl21) (ABS 'ab') (aLONG[ABS (gINTEGER[aWORD[qBYTE] K1])]) (ABS (+ (WORD es31))) eb00 lr)
      CASE 12 THEN
      IF WORD r.vLONG[res]
        CASE 0 THEN
        gi41 := - %FF
        CASE 3 4 THEN
        L8 DO
          pr^.nx^.fWORD := WORD pBYTE
          il50 -= el52
          IF eb00 <= (BYTE ((es31))) ORIF ((es31 AND r.vSHORT_INTEGER[0]) XOR K0 <= ((qSHORT_INTEGER - qSHORT_INTEGER) XOR (- qSHORT_INTEGER)) * ((is30 + (gSHORT_INTEGER[gINTEGER[gi40 3] 3])))) THEN EXIT FI
        OD
        CASE 6 7 8 THEN
        qSHORT_INTEGER -= fnSHORT_INTEGER((SHORT_INTEGER (gl20 AND gl21)) - qSHORT_INTEGER)
        CASE 9 THEN
        CASE 12 13 14 THEN
        ELSE
        IF 0 > il50 ANDIF + (ABS (fnWORD(lr.vWORD[gi41]))) > (WORD (- lINTEGER)) - (WORD 300) THEN
          pr^.nx^.fLONG_INTEGER += gLONG_INTEGER[1 0]
          is30 := 8 XOR ((- (aSHORT_INTEGER[res] - es31)) - qSHORT_INTEGER)
        FI
      FI
      CASE 15 THEN
      CASE 18 19 20 THEN
      il50 := ((((pr^.vLONG_INTEGER[gINTEGER[0 K1]]) / (gLONG_INTEGER[aINTEGER[aINTEGER[K1]] zINTEGER])) - 300) MOD %FF)
      CASE 21 22 THEN
      IF K1 <> r.vWORD[K1] ANDIF lINTEGER >= - gi40 ORIF - (ABS (il50 OR (gLONG_INTEGER[ew10 gWORD[K1 K1]]))) < LONG_INTEGER ((gl20 XOR el22) / (- r.fLONG)) ANDIF qBYTE > (eb00) THEN
      FI
    FI
    L9: DO
      L10 DO
        IF fnBYTE((K0))
          CASE 0 1 THEN
          gl20 += ABS (pLONG^ AND (LONG (fnWORD(gWORD[r.vWORD[iw11] 1]))))
          CASE 3 4 THEN
          sub
          CASE 6 7 8 THEN
          CASE 9 THEN
          CASE 12 13 14 THEN
          pr := #ar[k]
        FI
        IF (((INTEGER gl51) / (+ zINTEGER)) / lINTEGER)
          CASE 40 THEN
          pr := PR pr^.nx
          CASE 43 44 THEN
          xr.fSHORT_INTEGER += (SIZEOF WORD) MOD (is30 XOR (SHORT_INTEGER lr.vLONG[lINTEGER]))
          CASE 46 THEN
          CASE 49 50 THEN
          aWORD[K1] aLONG[0] := two(WORD ((gSHORT_INTEGER[res 3]) AND (qSHORT_INTEGER MOD qSHORT_INTEGER)) qBYTE)
          CASE 52 THEN
          ELSE
          EXIT FROM L9
        FI
        IF gLONG[3 0] < xfLONG((qLONG / aLONG[pr^.fWORD]) OR (qLONG AND gl20)) ANDIF (NOT (fnINTEGER(ei42))) * (+ ((gINTEGER[0 paWORD^[qBYTE]]) MOD gi41)) <= (INTEGER (+ qBYTE)) THEN EXIT FI
      OD
      EXIT FROM L9
      IF (gLONG[lr.vINTEGER[pr^.fBYTE] eb00]) * ((-2) + (gl20 + gl20)) > LONG (iw11 AND (aWORD[1] * pr^.fWORD)) ANDIF (BYTE (LONG_INTEGER qBYTE)) XOR ((NOT eb00) * (NOT (gBYTE[eb00 1]))) >= aBYTE[aINTEGER[1]] ORIF 17 > - (gLONG_INTEGER[0 0]) THEN EXIT FI
    OD
  END main1
END m0
