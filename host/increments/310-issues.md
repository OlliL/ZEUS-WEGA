# 310 ZEUS/WEGA 3.3: the issues on GitHub

## Status

in work since 2026-12-28: step 1.

## Goal

As many as possible of the open issues of github.com/OlliL/ZEUS-WEGA are fixed for 3.3, in both systems (SRC-13). 2026-12-25: 694 open, 58 of them with `fixed-in-shipped` (most of these close with 300).

## Done when

- Every open issue is fixed and closed (ISS-3: on both systems, with its line in `CHANGELOG.md`) or has a word of the owner why it stays.

## Steps

Order of the owner (2026-12-28): the compiler first, because a fix there can change every program; behind each of the steps 2 to 6 the full run (CHECK-4), then a pause: `zeus40` merges.

1. [ ] The issues sorted (742 open on 2026-12-28: toolchain 237, lib 54, kernel 30, cmd 421): what 300 to 308 have fixed already is closed (ISS-3); a list "stays as it is" (oddities, dead code) for the owner; the rest by weight (data lost,
   crash, wrong result, message).
2. [ ] The compiler and the tools.
   - 2a. What makes code: cparse, codgen, gopt, popt, cas, ld, sld; issue #760 is the first. Then `nativebuild` of both systems (the new compiler compiles itself).
   - 2b. The others: as, plz, nm, strip, yacc, lex, lint, ...
3. [ ] The libraries.
4. [ ] The kernel; at its end the boot of both systems in MAME (CHECK-13), from disks without a parent image (292, Log).
5. [ ] The commands that can lose data: tar, dump, restor, cpio, volcopy, doscopy, ...
6. [ ] The other commands, package by package; a part of its own, with its run and pause, when they are too many.

For each fix: the case in the corpus that shows it (CORP-4), the host copy (CC-11), the changelog.

## Decisions

- 2026-12-28 (owner, for `zeus40`): issue #760 (`scc` stops at the assignment of a structure through a register pointer) is among the first to be fixed: `zeus40` then takes back its two ways around it in the network code (`in_control()`, `tcp_respond()`);
  so does `zeus33` with its own in `tty.c`.

## Log

- 2026-12-25: planned.
- 2026-12-27 (owner): the corpora are gone over once more behind the fixes, in an increment of its own (315).
- 2026-12-28 (owner): the order of the steps, the runs and pauses between them; the sorting begun.
