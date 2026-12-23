! Exit.s: member Exit.o of /usr/lib/libp.a (PLZ/ASM, Zilog 11/09/81), written from the member;
  the SCCS line as in ZEUS 3.21 !

Exit MODULE

EXTERNAL
_exit PROCEDURE

INTERNAL
sccsid ARRAY [* BYTE] := '@[$]Exit.s%T1.1 11/09/81 12:05:50 - Zilog, Inc.%00'

GLOBAL
_Exit PROCEDURE
ENTRY
	call _exit
END _Exit

END Exit
