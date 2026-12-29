# prs against System III

`/usr/bin/prs` of WEGA against `cmd/sccs/src/prs.c` of System III. Measured 2026-12-05.

## WEGA's own

- The SCCS line `@[$]prs.c\t2.1  01/26/83 17:09:10 - 87wega3.2` in place of `SCCSID(@(#)prs\t5.1)`.
- `setret(Fjmp)` for `setjmp(Fjmp)` (WEGA's fatal.h: `ret_buf Fjmp`, libPW fatal: `longret`).
- printflags: byte-identical but for its tail: popt keeps the `_flsbuf` call of `putchar('\n')` behind the inline putc in the original (open, findings.json).
- Linked with comobj (`src/common/cmd/sccs/lib`, WEGA's changes in the head of its Makefile), libPW-v1.a (xalloc of System III) and libc-v4.a.

## ZEUS 3.21

The tree holds the version 2.2 of 05/29/84: scanspec fills the two characters in the order of the Z8000; ccvm, lib/comobj.a (rdmod.c of System III), the libPW of the system, libc-v22.a. printflags is exact. Byte-identical (2026-12-23).
