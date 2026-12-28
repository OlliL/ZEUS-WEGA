# 310 ZEUS/WEGA 3.3: the issues on GitHub

## Status

open (after 300). Planned 2026-12-25 (owner).

## Goal

As many as possible of the open issues of github.com/OlliL/ZEUS-WEGA are fixed for 3.3, in both systems (SRC-13). 2026-12-25: 694 open, 58 of them with `fixed-in-shipped` (most of these close with 300).

## Done when

- Every open issue is fixed and closed (ISS-3: on both systems, with its line in `CHANGELOG.md`) or has a word of the owner why it stays.

## Steps

1. [ ] The issues sorted: by area (`area:lib`, `kernel`, `toolchain`, `cmd`) and by weight (data lost, crash, wrong result, message, dead code); what is an oddity only and stays.
2. [ ] The libraries and the kernel first (one fix there mends many programs), then the tool chain, then the commands, package by package.
3. [ ] For each fix: the case in the corpus that shows it, the difference to the original marked with its issue (CORP-4), the changelog.
4. [ ] The boot of both systems in MAME, with the kernels as they are after the fixes (owner 2026-12-28; the native build in MAME: 350).

## Decisions

- 2026-12-28 (owner, for `zeus40`): issue #760 (`scc` stops at the assignment of a structure through a register pointer) is among the first to be fixed: `zeus40` then takes back its two ways around it in the network code (`in_control()`, `tcp_respond()`);
  so does `zeus33` with its own in `tty.c`.

## Log

- 2026-12-25: planned.
- 2026-12-27 (owner): the corpora are gone over once more behind the fixes, in an increment of its own (315).
