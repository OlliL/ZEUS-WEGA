# 304 ZEUS/WEGA 3.3: tests for what no corpus reaches

## Status

active since 2026-12-28.

## Goal

The functions of the libraries no program uses get small test programs with a corpus (LIB-1), `taper` gets a corpus.

## Done when

- Every function of the libraries of `/lib` and `/usr/lib` is used by a program with a corpus or by a test program.
- `taper` has a corpus. Both are recorded (`expected.txt`) and stand in `compare/CORPORA`.

## Steps

1. [x] (2026-12-28) The list: every `ld`, `sld` line of the build replayed with the objects and archives of the tree (members no program of ZEUS or WEGA pulls in; "linked" does not say that a corpus reaches every line of a member).
   Nonsegmented:
   - `/lib/libc.a`: cuserid ctermid dial tmpfile tmpnam putw strout mcount bsearch lsearch mon ssignal tell strcspn execle getpgrp lock ulimit
   - `/lib/libl.a`: allprint main yyless yywrap
   - `/lib/libm.a`: fmod gamma hypot jn j0 j1 pow sin tan tanh sinh
   - `/lib/liby.a`: main yyerror
   - `/usr/lib/libPW.a`: anystr bal giveup patol regex userdir username verify xwrite clean
   - `/usr/lib/libacu.a`: getconfig get_acap bld_telno agetent agetchar agetflag agetnum agetstr
   - `/usr/lib/libcisam.a`: build
   - `/usr/lib/libcurses.a`: delch deleteln insch mvprintw mvscanw mvwin scanw getstr unctrl
   - `/usr/lib/libdm.a`: abs close getc getchar goodmagic lseek opencreat printf atoi cnvt length putc putchar read startup swab swap symscan readsym write defs drivers proto exit tabs chario
   - `/usr/lib/libmp.a`: pow gcd msqrt mdiv mout mult madd util
   - `/usr/lib/libp.a`: PLZ.IO.N bgetseq bputseq bstream LuTable Exit
   - only WEGA: `/lib/libc.a` syscon, `/usr/lib/libu8000.a` disasm
   Segmented: of `/lib/slibc.a` 81 members (WEGA 86), of the other `slib*.a` all, but for termcap in WEGA (fsen, fsepar, which have no corpus).
2. [ ] The test programs, their sources beside their corpus, compiled in the case with the compiler and the libraries of the system.
3. [ ] The corpus of taper.

## Decisions

- 2026-12-28 (owner): an increment of its own, until then the rest of step 3f of 300.

## Log
