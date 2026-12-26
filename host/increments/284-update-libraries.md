# 284 ZEUS 3.21 UPDATE: the libraries

## Status

open (after 282). Planned 2026-12-26 (owner).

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

1. [ ] `malloc.o`: the source from the binary (it has its symbols), the compiler measured.
2. [ ] `crypt.c` and `Library.SC` of `libc.a`, `slibc.a`; the state of the tape and the installed one.
3. [ ] `libscreen`: `io.c` 1.2, `scrn.c` with the measured compiler, the member headers.
4. [ ] What changes for the user (`setkey`, `encrypt` are back) in `CHANGELOG.md`.

## Decisions

- Open: a new library for a program of the update (LIB-5), when one is needed.

## Not part of it

- The programs that link them: 286, 288.

## Log

- 2026-12-26: planned (280 divided, owner).
