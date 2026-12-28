! bgetseq.s: member bgetseq.o of /usr/lib/libp.a (PLZ/ASM, Zilog 11/09/81), written from the member;
  the SCCS line as in ZEUS 3.21 !

Bgetseq MODULE

INTERNAL
sccsid ARRAY [* BYTE] := '@[$]bgetseq.s%T1.1 11/09/81 12:05:57 - Zilog, Inc.%00'

EXTERNAL
bstream PROCEDURE
_read PROCEDURE

GLOBAL
_BGETSEQ LABEL
_bgetseq PROCEDURE
ENTRY
_BGETSEQ:
	ld r3,#_read
	call bstream
	ret
END _bgetseq

END Bgetseq
