# val against System III

`/usr/bin/val` of WEGA against `cmd/sccs/src/val.c` of System III. Measured 2026-12-05.

## WEGA's own

- The SCCS line `@[$]val.c\t2.1  01/26/83 17:13:39 - 87wega3.2` in place of `SCCSID(@(#)val\t5.1)`.
- The queue functions of val.c (addq, remq, setkeep) start at `pkt->p_q` (System III: `&pkt->p_q`): with an empty queue they follow the null pointer, and the head of the queue lives at address 0 (kept, issue #451).
- Linked with comobj (`src/common/cmd/sccs/lib`, WEGA's changes in the head of its Makefile), libPW-v1.a (xalloc of System III) and libc-v4.a.

## ZEUS 3.21 with its update

The tree holds the version 2.1 of 05/19/84 (3.21 without the update: 2.1 of 05/29/84, the same source); ccvw, lib/comobj.a (rdmod.c 5.5: its own what string, the help numbers co25, co26, issue #764), libPW-v3.a, libc-v27.a (_NFILE 20; tzset, issue #763), not stripped (ld -X). Byte-identical (2026-12-27).
