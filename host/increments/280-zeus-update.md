# 280 ZEUS 3.21 UPDATE

## Status

open (after 270). Planned 2026-12-22 (increment 200).

## Goal

The tape "ZEUS 3.21 UPDATE" (`tmp/zeus321_upgrade`: `INSTALL`, `file-000.tar`, the directory `3.21.update`, 40 files) from the sources;
the tag `v3.21-update`.

## Done when

- Every file of the update exact; the update tape built and installed on ZEUS 3.21 in MAME.

## Read first

- `200-zeus-321.md`; `270-zeus-release.md`.

## Known

- The update brings another compiler (cc, scc, cpp, cparse, scparse, codgen, scodgen, popt, spopt, cas, sld) and libraries (libc,
  slibc, libcurses, libscreen and their segmented ones, malloc.o), SCCS (get, delta, prs, val), the `-me` macros, lp, sys1.o and md.o of
  the kernel. The compiler and libc of 3.21 become old versions then, as WEGA's in 205.

## Steps

1. [ ] The compiler and libc of 3.21 into `old/` (as 205); the update's compiler and libraries.
2. [ ] The other files of the update; the tape; the tag.

## Decisions

## Log

- 2026-12-22: planned.
