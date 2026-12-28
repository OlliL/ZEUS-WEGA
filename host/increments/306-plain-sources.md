# 306 ZEUS/WEGA 3.3: the sources written plainly again

## Status

open; after 304.

## Goal

What was written only for an old compiler or for the byte identity is written plainly again.

## Done when

- The odd forms the owner has chosen are plain; no comment names an old compiler any more.
- `/usr/src` gets the sources remote, local, getfile and putfile are built from, no copies.
- `make clean` leaves no made file behind.
- All corpora as recorded.

## Steps

1. [ ] The programs written in odd forms only for an old compiler (S-ODD-FORM): which are written plainly again (owner decides).
2. [ ] remote, local, getfile, putfile: one source again (owner 2026-12-25). For 3.21 `src/common/cmd/remote/usr.src/` holds copies of the four `.c` for `/usr/src`, because ZEUS delivers there another SCCS line
   than its programs have. In 3.3 byte identity no longer matters: the programs are built from the same files that `make install` puts into `/usr/src`; the copies go. The `Makefile` of `/usr/src` stays, no other file has it.
3. [ ] The comments that name old compilers.
4. [ ] `make clean` leaves some made files (vdef, egrep.c, expr.c and others; all in .gitignore).

## Decisions

- 2026-12-28 (owner): an increment of its own, until then steps 4 and 5 of 300.

## Log
