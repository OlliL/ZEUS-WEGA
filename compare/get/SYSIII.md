# get against System III

`/usr/bin/get` of WEGA against `cmd/sccs/src/get.c` of System III. Measured 2026-12-05.

## WEGA's own

- The SCCS line `@[$]get.c\t2.3  07/22/83 14:08:45 - 87wega3.2` in place of `SCCSID(@(#)get\t5.1)`.
- `setret(Fjmp)` for `setjmp(Fjmp)` (WEGA's fatal.h: `ret_buf Fjmp`, libPW fatal: `longret`).
- `if (HADE && HADN) fatal("e not allowed with n (ge23)")` behind the test of -e with -m.
- With -g: `if (HADL) gen_lfile(&gpkt)` in front of `fclose(gpkt.p_iop)` (System III writes the l-file only in the child that writes the g-file).
- Linked with the shipped libPW (xalloc with `printf("out of space \n")`) and libc-v9.a: a command of 07/83.
- comobj: `src/common/cmd/sccs/lib`, WEGA's changes in the head of its Makefile.

## ZEUS 3.21 with its update

The tree holds the version 2.3 of 05/24/84 (3.21 without the update: 2.3 of 06/01/84, the same source); ccvw, lib/comobj.a (rdmod.c 5.5: its own what string, the help numbers co25, co26, issue #764), libPW-v3.a, libc-v27.a (_NFILE 20; tzset, issue #763), not stripped (ld -X). Byte-identical (2026-12-27).
