# admin against System III

`/usr/bin/admin` of WEGA against `cmd/sccs/src/admin.c` of System III. Measured 2026-12-05.

## WEGA's own

- The SCCS line `@[$]admin.c\t2.1 01/26/83 16:39:31 - 87wega3.2 ` in place of `SCCSID(@(#)admin\t5.1)`.
- `setret(Fjmp)` for `setjmp(Fjmp)` (WEGA's fatal.h: `ret_buf Fjmp`, libPW fatal: `longret`).
- Linked with comobj (`src/common/cmd/sccs/lib`, WEGA's changes in the head of its Makefile), libPW-v1.a (xalloc of System III) and libc-v4.a.

## ZEUS 3.21

The tree holds the version 2.3 of 05/29/84: `-a` enters a name once and takes it out of the old list; ccvm, lib/comobj.a, the libPW of the system, libc-v22.a. Byte-identical (2026-12-23).
