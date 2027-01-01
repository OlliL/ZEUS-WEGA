! bputseq.s: member bputseq.o of /usr/lib/libp.a (PLZ/ASM, Zilog 11/09/81), written from the member;
  the SCCS line as in ZEUS 3.21 !

Bputseq MODULE

INTERNAL
sccsid ARRAY [* BYTE] := '@[$]bputseq.s%T1.1 11/09/81 12:06:00 - Zilog, Inc.%00'

EXTERNAL
bstream PROCEDURE
_write PROCEDURE

GLOBAL
_BPUTSEQ LABEL
_bputseq PROCEDURE
ENTRY
_BPUTSEQ:
	ld r3,#_write
	call bstream
	ret
END _bputseq

END Bputseq
