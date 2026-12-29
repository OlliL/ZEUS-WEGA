# 284 ZEUS 3.21 UPDATE: the libraries

## Status

done 2026-12-27 (planned 2026-12-26, owner).

## Goal

`malloc.o`, `libc.a`, `slibc.a`, `libscreen.a`, `slibscreen.a` of the update. Before the compiler: cparse, cas and sld of the update hold the new malloc.

## Done when

- The four archives and `malloc.o` byte-identical with the tape; the `slibc.a` with the new malloc as `INSTALL` leaves it.
- The programs linked with the libc of 3.21 are unchanged (`libc-v26.a`, `slibc-v16.a`).

## Read first

- `280-zeus-update.md`, Known; HOWTO_reconstruct.md, chapter 4; `210-zeus-compiler-libs.md`, step 4 (crypt, malloc of 3.21).

## Known

- See the table of 280.

## Steps

1. [x] `malloc.o`: the source from the binary (it has its symbols), the compiler measured.
2. [x] `crypt.c` and `Library.SC` of `libc.a`, `slibc.a`; the state of the tape and the installed one.
3. [x] `libscreen`: `io.c` 1.2, `scrn.c` with the measured compiler, the member headers.
4. [x] What changes for the user (`setkey`, `encrypt` are back) in `CHANGELOG.md`.

## Decisions

- 2026-12-27 (owner): the increments of the update are checked by `checkall.sh -b` only; one full run at the very end (292).
- Open: a new library for a program of the update (LIB-5), when one is needed.

## Not part of it

- The programs that link them: 286, 288.

## Log

- 2026-12-26: planned (280 divided, owner).
- 2026-12-27: crypt.c of WEGA 3.1 back; malloc.c with the changes of the update for SEG (sccvz); libscreen by ccvw, sccvw. libc.a, slibc.a, malloc.o, libscreen.a, slibscreen.a byte-identical with the root of the update,
  slibc-tape.a with the tape. ps, pstat, sld, ff, killall, crash, volcopy to slibc-v16 (the old malloc). No new library was needed (LIB-5). Facts: `host/KNOWLEDGE.md`.
- 2026-12-27: `checkall.sh -b`, `NAME=update`: 1831 identical with the update, 30 open, 0 failed. After it ps alone was changed (slibc-v16 for ZEUS only: it calls ctime) and proven alone: ZEUS identical.
  WEGA: ten files other than before, all meant (`expected-wega321.csv`): libc.a, slibc.a, libscreen.a, slibscreen.a, crypt.3, su (crypt), fse, gld, pburn, ps (malloc). The corpora: at the end (292).
